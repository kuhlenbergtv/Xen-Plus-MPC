// Edge Drive — overdrive / distortion with four characters.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies.

#ifndef PUREZEN_FX_EDGE_DRIVE_H
#define PUREZEN_FX_EDGE_DRIVE_H

#include "detail/dsp.h"

namespace purezen {
namespace fx {

struct EdgeDrive {
    static constexpr const char* kName = "Edge Drive";
    static constexpr int kNumParams = 8;
    enum Param {
        kDrive = 0,
        kTone,
        kMode,
        kTight,
        kPresence,
        kOutput,
        kMix,
        kBias
    };
    static constexpr const char* kModeNames[] = {"Warm", "Tube", "Clip", "Fold"};

    static constexpr detail::ParamInfo kTable[kNumParams] = {
        {"Drive",     0.40f, detail::ParamInfo::Scale::Lin,      0.0f,  48.0f,  "dB", nullptr, 0},
        {"Tone",      0.65f, detail::ParamInfo::Scale::Log,      400.0f,14000.0f,"Hz", nullptr, 0},
        {"Mode",      0.12f, detail::ParamInfo::Scale::Discrete, 0.0f,  3.0f,   "",   kModeNames, 4},
        {"Tight",     0.25f, detail::ParamInfo::Scale::Log,      20.0f, 500.0f, "Hz", nullptr, 0},
        {"Presence",  0.25f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
        {"Output",    0.667f,detail::ParamInfo::Scale::Lin,      -24.0f,12.0f,  "dB", nullptr, 0},
        {"Mix",       1.00f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
        {"Bias",      0.00f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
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

    EdgeDrive() { setDefaults(); }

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
            sm_[i].setTime(12.0f, sr_);
            sm_[i].snap(target_[i]);
        }
        reset();
    }

    void reset() {
        tightL_.reset();
        tightR_.reset();
        toneL_.reset();
        toneR_.reset();
        presL_.reset();
        presR_.reset();
        dcL_.reset();
        dcR_.reset();
        for (int i = 0; i < kNumParams; ++i) sm_[i].snap(target_[i]);
        lastTone_ = lastPres_ = lastTight_ = -1.0f;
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

        const int mode = detail::mapDiscrete(target_[kMode], 4);

        float driveDb = 0, toneHz = 0, tightHz = 0, pres = 0, outDb = 0, bias = 0;
        float drive = 1, outG = 1, b = 0, biasOff = 0, mixD = 1, mixW = 0;
        float tubePos = 1, tubeNeg = 1, foldG = 1;

        for (int i = 0; i < n; ++i) {
            bool moving = false;
            auto tick = [&](int id) {
                sm_[id].process();
                if (sm_[id].isSmoothing()) moving = true;
            };
            tick(kDrive); tick(kTone); tick(kTight); tick(kPresence);
            tick(kOutput); tick(kMix); tick(kBias);
            const bool refresh = (i == 0) | moving;
            if (refresh) {
                driveDb = detail::physicalValue(kTable[kDrive], sm_[kDrive].value());
                toneHz = detail::physicalValue(kTable[kTone], sm_[kTone].value());
                tightHz = detail::physicalValue(kTable[kTight], sm_[kTight].value());
                pres = detail::physicalValue(kTable[kPresence], sm_[kPresence].value()) * 0.01f;
                outDb = detail::physicalValue(kTable[kOutput], sm_[kOutput].value());
                const float mix = detail::physicalValue(kTable[kMix], sm_[kMix].value()) * 0.01f;
                bias = detail::physicalValue(kTable[kBias], sm_[kBias].value()) * 0.01f;
                drive = detail::dbToGain(driveDb);
                outG = detail::dbToGain(outDb);
                b = bias * 0.35f;
                biasOff = detail::fastTanh(b);
                tubePos = 1.0f + bias * 0.6f;
                tubeNeg = 1.0f - bias * 0.35f;
                foldG = 1.0f + driveDb / 24.0f;
                detail::equalPower(mix, mixD, mixW);
            }

            if (std::fabs(tightHz - lastTight_) > 0.3f) {
                tightL_.setCutoff(tightHz, sr_);
                tightR_.setCutoff(tightHz, sr_);
                lastTight_ = tightHz;
            }
            if (std::fabs(toneHz - lastTone_) > 2.0f) {
                const auto lp = detail::BiquadCoeffs::lowpass(sr_, toneHz, 0.7071f);
                toneL_.setCoeffs(lp);
                toneR_.setCoeffs(lp);
                lastTone_ = toneHz;
            }
            if (std::fabs(pres - lastPres_) > 0.002f) {
                // Presence: high shelf at 4.5 kHz, 0..+8 dB.
                const auto hs = detail::BiquadCoeffs::highShelf(sr_, 4500.0f, 0.7071f, pres * 8.0f);
                presL_.setCoeffs(hs);
                presR_.setCoeffs(hs);
                lastPres_ = pres;
            }

            auto sat = [&](float x) -> float {
                x = x * drive + b;
                float y;
                switch (mode) {
                    case 1: { // Tube: asymmetric tanh, DC removed by later blocker.
                        if (x >= 0.0f) y = detail::fastTanh(x * tubePos);
                        else y = detail::fastTanh(x * tubeNeg);
                        break;
                    }
                    case 2: // Clip
                        y = detail::softClip(x * 0.85f);
                        break;
                    case 3: { // Fold
                        y = detail::waveFold(x * 0.5f * foldG);
                        break;
                    }
                    default: // Warm
                        y = detail::fastTanh(x);
                        break;
                }
                return y - biasOff; // cancel static bias offset
            };

            const float dryL = L[i];
            const float dryR = R[i];
            float xL = tightL_.process(dryL);
            float xR = tightR_.process(dryR);
            xL = sat(xL);
            xR = sat(xR);
            xL = dcL_.process(xL);
            xR = dcR_.process(xR);
            xL = toneL_.process(xL);
            xR = toneR_.process(xR);
            xL = presL_.process(xL) * outG;
            xR = presR_.process(xR) * outG;

            detail::mixEqualPowerGains(dryL, dryR, xL, xR, mixD, mixW, L[i], R[i]);
            L[i] = detail::safetyClip(L[i]);
            R[i] = detail::safetyClip(R[i]);
        }
    }

private:
    double sr_ = 44100.0;
    float target_[kNumParams] {};
    detail::Smoother sm_[kNumParams];
    detail::OnePoleHP tightL_, tightR_;
    detail::Biquad toneL_, toneR_, presL_, presR_;
    detail::DCBlocker dcL_, dcR_;
    float lastTone_ = -1.0f, lastPres_ = -1.0f, lastTight_ = -1.0f;
};

} // namespace fx
} // namespace purezen

#endif
