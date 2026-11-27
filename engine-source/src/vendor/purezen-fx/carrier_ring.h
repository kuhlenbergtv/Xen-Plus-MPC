// Carrier Ring — ring modulator (amplitude multiply by a carrier oscillator).
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies.

#ifndef PUREZEN_FX_CARRIER_RING_H
#define PUREZEN_FX_CARRIER_RING_H

#include "detail/dsp.h"

namespace purezen {
namespace fx {

struct CarrierRing {
    static constexpr const char* kName = "Carrier Ring";
    static constexpr int kNumParams = 7;
    enum Param {
        kFreq = 0,
        kFine,
        kAmount,
        kWave,
        kTone,
        kFollow,
        kWidth
    };
    static constexpr const char* kWaveNames[] = {"Sine", "Tri", "Square", "Saw"};

    static constexpr detail::ParamInfo kTable[kNumParams] = {
        {"Freq",   0.677f,detail::ParamInfo::Scale::Log,      1.0f,   8000.0f,"Hz", nullptr, 0},
        {"Fine",   0.50f, detail::ParamInfo::Scale::Lin,      -100.0f,100.0f, "ct", nullptr, 0},
        {"Amount", 0.50f, detail::ParamInfo::Scale::Lin,      0.0f,   100.0f, "%",  nullptr, 0},
        {"Wave",   0.00f, detail::ParamInfo::Scale::Discrete, 0.0f,   3.0f,   "",   kWaveNames, 4},
        {"Tone",   0.80f, detail::ParamInfo::Scale::Log,      200.0f, 16000.0f,"Hz", nullptr, 0},
        {"Follow", 0.00f, detail::ParamInfo::Scale::Lin,      0.0f,   100.0f, "%",  nullptr, 0},
        {"Width",  0.00f, detail::ParamInfo::Scale::Lin,      0.0f,   100.0f, "%",  nullptr, 0},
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
        return detail::formatParam(kTable[id], norm, out, maxLen);
    }

    CarrierRing() { setDefaults(); }

    void setDefaults() {
        for (int i = 0; i < kNumParams; ++i) {
            target_[i] = kTable[i].defaultNorm;
            sm_[i].snap(target_[i]);
        }
    }

    void prepare(double sampleRate, int maxBlock) {
        sr_ = detail::clampSr(sampleRate);
        (void)maxBlock;
        dcL_.prepare(sr_, 10.0f);
        dcR_.prepare(sr_, 10.0f);
        for (int i = 0; i < kNumParams; ++i) {
            sm_[i].setTime(15.0f, sr_);
            sm_[i].snap(target_[i]);
        }
        reset();
    }

    void reset() {
        phaseL_ = 0.0f;
        phaseR_ = 0.0f;
        env_ = 0.0f;
        toneL_.reset();
        toneR_.reset();
        dcL_.reset();
        dcR_.reset();
        lastTone_ = -1.0f;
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

        const int wave = detail::mapDiscrete(target_[kWave], 4);
        const float envC = detail::onePoleCoeff(8.0f, sr_);

        float baseHz = 0, fine = 0, follow = 0, width = 0, amt = 0;
        float staticHz = 0, mixD = 1, mixW = 0, toneHz = 0;

        for (int i = 0; i < n; ++i) {
            const bool refresh = (i == 0) | detail::tickSmoothers(sm_, kNumParams);
            if (refresh) {
                baseHz = detail::physicalValue(kTable[kFreq], sm_[kFreq].value());
                fine = detail::physicalValue(kTable[kFine], sm_[kFine].value());
                amt = detail::physicalValue(kTable[kAmount], sm_[kAmount].value()) * 0.01f;
                toneHz = detail::physicalValue(kTable[kTone], sm_[kTone].value());
                follow = detail::physicalValue(kTable[kFollow], sm_[kFollow].value()) * 0.01f;
                width = detail::physicalValue(kTable[kWidth], sm_[kWidth].value()) * 0.01f;
                staticHz = baseHz * std::pow(2.0f, fine / 1200.0f);
                detail::equalPower(amt, mixD, mixW);
            }

            if (std::fabs(toneHz - lastTone_) > 2.0f) {
                toneL_.setCutoff(toneHz, sr_);
                toneR_.setCutoff(toneHz, sr_);
                lastTone_ = toneHz;
            }

            const float dryL = L[i];
            const float dryR = R[i];
            const float peak = std::max(std::fabs(dryL), std::fabs(dryR));
            env_ += envC * (peak - env_);
            env_ = detail::flushDenorm(env_);

            // Follow: envelope shifts the carrier up to +2 octaves.
            const float hz = (follow > 1.0e-8f)
                ? staticHz * std::pow(2.0f, follow * 2.0f * env_)
                : staticHz;
            const float hzL = hz;
            const float hzR = hz * (1.0f + width * 0.03f); // up to +3%
            const float incL = detail::clampf(hzL / (float)sr_, 0.0f, 0.499f);
            const float incR = detail::clampf(hzR / (float)sr_, 0.0f, 0.499f);

            auto osc = [&](float p) {
                switch (wave) {
                    case 1: return p < 0.5f ? (4.0f * p - 1.0f) : (3.0f - 4.0f * p);
                    case 2: return p < 0.5f ? 1.0f : -1.0f;
                    case 3: return 1.0f - 2.0f * p;
                    default: return std::sin(detail::kTwoPi * p);
                }
            };

            const float cL = osc(phaseL_);
            const float cR = osc(phaseR_);
            phaseL_ = detail::wrap01(phaseL_ + incL);
            phaseR_ = detail::wrap01(phaseR_ + incR);

            float wL = dcL_.process(toneL_.process(dryL * cL));
            float wR = dcR_.process(toneR_.process(dryR * cR));

            // Amount is a dry/wet mix (50% is classic AM-ish blend, 100% is pure ring).
            detail::mixEqualPowerGains(dryL, dryR, wL, wR, mixD, mixW, L[i], R[i]);
        }
    }

private:
    double sr_ = 44100.0;
    float target_[kNumParams] {};
    detail::Smoother sm_[kNumParams];
    detail::OnePoleLP toneL_, toneR_;
    detail::DCBlocker dcL_, dcR_;
    float phaseL_ = 0.0f, phaseR_ = 0.0f, env_ = 0.0f;
    float lastTone_ = -1.0f;
};

} // namespace fx
} // namespace purezen

#endif
