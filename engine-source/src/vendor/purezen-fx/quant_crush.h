// Quant Crush — bit-depth and sample-rate reduction (lo-fi).
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies.

#ifndef PUREZEN_FX_QUANT_CRUSH_H
#define PUREZEN_FX_QUANT_CRUSH_H

#include "detail/dsp.h"

namespace purezen {
namespace fx {

struct QuantCrush {
    static constexpr const char* kName = "Quant Crush";
    static constexpr int kNumParams = 7;
    enum Param {
        kBits = 0,
        kRate,
        kMix,
        kFilter,
        kDrive,
        kDither,
        kMode
    };
    static constexpr const char* kModeNames[] = {"Hold", "Lerp"};

    static constexpr detail::ParamInfo kTable[kNumParams] = {
        {"Bits",   0.57f, detail::ParamInfo::Scale::Lin,      2.0f,  16.0f,  "bit",nullptr, 0},
        {"Rate",   1.00f, detail::ParamInfo::Scale::Log,      200.0f,20000.0f,"Hz", nullptr, 0},
        {"Mix",    1.00f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
        {"Filter", 0.50f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
        {"Drive",  0.00f, detail::ParamInfo::Scale::Lin,      0.0f,  24.0f,  "dB", nullptr, 0},
        {"Dither", 0.00f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
        {"Mode",   0.00f, detail::ParamInfo::Scale::Discrete, 0.0f,  1.0f,   "",   kModeNames, 2},
    };

    static const char* name() { return kName; }
    static int numParams() { return kNumParams; }
    static const detail::ParamInfo* paramTable() { return kTable; }
    static const char* paramName(int id) {
        return ((unsigned)id < (unsigned)kNumParams) ? kTable[id].name : "";
    }
    static float paramDefault(int id) {
        return ((unsigned)id < (unsigned)kNumParams) ? kTable[id].defaultNorm : 0.0f;
    }
    static int formatDisplay(int id, float norm, char* out, int maxLen) {
        if ((unsigned)id >= (unsigned)kNumParams)
            return std::snprintf(out ? out : (char*)"", maxLen > 0 ? (std::size_t)maxLen : 0, "?");
        if (id == kBits) {
            const float v = detail::physicalValue(kTable[id], detail::clampf(norm, 0.0f, 1.0f));
            return std::snprintf(out, (std::size_t)maxLen, "%.1f bit", (double)v);
        }
        if (id == kRate) {
            const float n = detail::clampf(norm, 0.0f, 1.0f);
            if (n >= 0.999f) return std::snprintf(out, (std::size_t)maxLen, "Full");
            return detail::formatParam(kTable[id], norm, out, maxLen);
        }
        return detail::formatParam(kTable[id], norm, out, maxLen);
    }

    QuantCrush() { setDefaults(); }

    void setDefaults() {
        for (int i = 0; i < kNumParams; ++i) {
            target_[i] = kTable[i].defaultNorm;
            sm_[i].snap(target_[i]);
        }
    }

    void prepare(double sampleRate, int maxBlock) {
        sr_ = detail::clampSr(sampleRate);
        (void)maxBlock;
        for (int i = 0; i < kNumParams; ++i) {
            sm_[i].setTime(15.0f, sr_);
            sm_[i].snap(target_[i]);
        }
        reset();
    }

    void reset() {
        accL_ = accR_ = 0.0f;
        heldL_ = heldR_ = 0.0f;
        prevL_ = prevR_ = 0.0f;
        aaL_.reset();
        aaR_.reset();
        recL_.reset();
        recR_.reset();
        lastCut_ = -1.0f;
        rng_ = 0xA341316Cu;
        for (int i = 0; i < kNumParams; ++i) sm_[i].snap(target_[i]);
    }

    void setParam(int id, float value) {
        if ((unsigned)id >= (unsigned)kNumParams) return;
        target_[id] = detail::clampf(value, 0.0f, 1.0f);
        sm_[id].setTarget(target_[id]);
    }

    void process(float* L, float* R, int n) {
        if (!L || !R || n <= 0) return;
        detail::NoDenormalsScope ftz;
        (void)ftz;

        const int mode = detail::mapDiscrete(target_[kMode], 2);

        float bits = 8, levels = 128, dither = 0, filt = 0, drive = 1, inc = 1;
        float mixD = 1, mixW = 0;

        for (int i = 0; i < n; ++i) {
            const bool refresh = (i == 0) | detail::tickSmoothers(sm_, kNumParams);
            if (refresh) {
                bits = detail::clampf(detail::physicalValue(kTable[kBits], sm_[kBits].value()), 2.0f, 16.0f);
                // Rate: 200 Hz .. native sample rate. The table's 20 kHz top is a
                // display convention; a fully-open knob means no decimation (inc = 1).
                const float rateN = sm_[kRate].value();
                float rate;
                if (rateN >= 0.999f) rate = (float)sr_;
                else rate = detail::mapLog(rateN, 200.0f, (float)sr_);
                rate = detail::clampf(rate, 50.0f, (float)sr_);
                const float mix = detail::physicalValue(kTable[kMix], sm_[kMix].value()) * 0.01f;
                filt = detail::physicalValue(kTable[kFilter], sm_[kFilter].value()) * 0.01f;
                drive = detail::dbToGain(detail::physicalValue(kTable[kDrive], sm_[kDrive].value()));
                dither = detail::physicalValue(kTable[kDither], sm_[kDither].value()) * 0.01f;
                levels = std::pow(2.0f, bits - 1.0f);
                inc = rate / (float)sr_;
                detail::equalPower(mix, mixD, mixW);
                const float cut = detail::clampf(0.45f * rate, 80.0f, 0.49f * (float)sr_);
                if (std::fabs(cut - lastCut_) > 2.0f) {
                    aaL_.setCutoff(cut, sr_);
                    aaR_.setCutoff(cut, sr_);
                    recL_.setCutoff(cut, sr_);
                    recR_.setCutoff(cut, sr_);
                    lastCut_ = cut;
                }
            }

            const float dryL = L[i];
            const float dryR = R[i];
            float xL = dryL * drive;
            float xR = dryR * drive;

            // Pre-filter (anti-alias), blended by Filter.
            const float fL = aaL_.process(xL);
            const float fR = aaR_.process(xR);
            xL = xL + filt * (fL - xL);
            xR = xR + filt * (fR - xR);

            // Sample-rate reduction: phase accumulator, hold or lerp.
            accL_ += inc;
            accR_ += inc;
            if (accL_ >= 1.0f) {
                accL_ -= std::floor(accL_);
                prevL_ = heldL_;
                heldL_ = quantize(xL, bits, dither, levels);
            }
            if (accR_ >= 1.0f) {
                accR_ -= std::floor(accR_);
                prevR_ = heldR_;
                heldR_ = quantize(xR, bits, dither, levels);
            }
            float yL = (mode == 1) ? (prevL_ + (heldL_ - prevL_) * accL_) : heldL_;
            float yR = (mode == 1) ? (prevR_ + (heldR_ - prevR_) * accR_) : heldR_;

            // Reconstruction filter, blended.
            const float rL = recL_.process(yL);
            const float rR = recR_.process(yR);
            yL = yL + filt * (rL - yL);
            yR = yR + filt * (rR - yR);

            // Compensate drive a little so 0 dB dry/wet is comparable.
            yL /= drive;
            yR /= drive;

            detail::mixEqualPowerGains(dryL, dryR, yL, yR, mixD, mixW, L[i], R[i]);
        }
    }

private:
    float tpdf() {
        rng_ = rng_ * 1664525u + 1013904223u;
        const float a = (float)((rng_ >> 8) & 0x00FFFFFFu) * (1.0f / 16777216.0f) - 0.5f;
        rng_ = rng_ * 1664525u + 1013904223u;
        const float b = (float)((rng_ >> 8) & 0x00FFFFFFu) * (1.0f / 16777216.0f) - 0.5f;
        return a + b;
    }

    float quantize(float x, float /*bits*/, float ditherAmt, float levels) {
        const float lsb = (levels > 0.0f) ? (1.0f / levels) : 1.0f;
        if (ditherAmt > 1.0e-6f) x += tpdf() * lsb * ditherAmt;
        float y = std::floor(x * levels + 0.5f) / levels;
        return detail::clampf(y, -1.0f, 1.0f);
    }

    double sr_ = 44100.0;
    float target_[kNumParams] {};
    detail::Smoother sm_[kNumParams];
    detail::OnePoleLP aaL_, aaR_, recL_, recR_;
    float accL_ = 0.0f, accR_ = 0.0f;
    float heldL_ = 0.0f, heldR_ = 0.0f;
    float prevL_ = 0.0f, prevR_ = 0.0f;
    float lastCut_ = -1.0f;
    std::uint32_t rng_ = 0xA341316Cu;
};

} // namespace fx
} // namespace purezen

#endif
