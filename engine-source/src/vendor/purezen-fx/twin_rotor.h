// Twin Rotor — rotating horn + drum cabinet (Doppler and amplitude).
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies.

#ifndef PUREZEN_FX_TWIN_ROTOR_H
#define PUREZEN_FX_TWIN_ROTOR_H

#include "detail/dsp.h"

namespace purezen {
namespace fx {

struct TwinRotor {
    static constexpr const char* kName = "Twin Rotor";
    static constexpr int kNumParams = 8;
    enum Param {
        kSpeed = 0,
        kRamp,
        kBalance,
        kDrive,
        kWidth,
        kDistance,
        kCrossover,
        kMix
    };

    static constexpr detail::ParamInfo kTable[kNumParams] = {
        {"Speed",     0.00f, detail::ParamInfo::Scale::Lin, 0.0f,   100.0f, "%",  nullptr, 0},
        {"Ramp",      0.45f, detail::ParamInfo::Scale::Log, 0.20f,  5.0f,   "s",  nullptr, 0},
        {"Balance",   0.55f, detail::ParamInfo::Scale::Lin, 0.0f,   100.0f, "%",  nullptr, 0},
        {"Drive",     0.18f, detail::ParamInfo::Scale::Lin, 0.0f,   100.0f, "%",  nullptr, 0},
        {"Width",     0.70f, detail::ParamInfo::Scale::Lin, 0.0f,   100.0f, "%",  nullptr, 0},
        {"Distance",  0.50f, detail::ParamInfo::Scale::Lin, 0.0f,   100.0f, "%",  nullptr, 0},
        {"Crossover", 0.602f,detail::ParamInfo::Scale::Log, 200.0f, 2000.0f,"Hz", nullptr, 0},
        {"Mix",       1.00f, detail::ParamInfo::Scale::Lin, 0.0f,   100.0f, "%",  nullptr, 0},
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
        // Speed: show Slow / Fast with a mid blend as horn Hz.
        if (id == kSpeed) {
            const float s = detail::clampf(norm, 0.0f, 1.0f);
            if (s < 0.05f) return std::snprintf(out, (std::size_t)maxLen, "Slow");
            if (s > 0.95f) return std::snprintf(out, (std::size_t)maxLen, "Fast");
            const float hz = detail::lerp(0.80f, 6.70f, s);
            return std::snprintf(out, (std::size_t)maxLen, "%.2f Hz", (double)hz);
        }
        return detail::formatParam(kTable[id], norm, out, maxLen);
    }

    TwinRotor() { setDefaults(); }

    void setDefaults() {
        for (int i = 0; i < kNumParams; ++i) {
            target_[i] = kTable[i].defaultNorm;
            sm_[i].snap(target_[i]);
        }
    }

    void prepare(double sampleRate, int maxBlock) {
        sr_ = detail::clampSr(sampleRate);
        (void)maxBlock;
        const int maxD = detail::designSamples(0.012f, 64);
        hornDL_.prepare(maxD);
        drumDL_.prepare(maxD);
        dcL_.prepare(sr_, 12.0f);
        dcR_.prepare(sr_, 12.0f);
        for (int i = 0; i < kNumParams; ++i) {
            sm_[i].setTime(20.0f, sr_);
            sm_[i].snap(target_[i]);
        }
        // Speeds themselves use a dedicated inertia (Ramp), not the 20 ms smoother.
        hornHz_ = kHornSlow;
        drumHz_ = kDrumSlow;
        reset();
    }

    void reset() {
        hornDL_.reset();
        drumDL_.reset();
        for (int c = 0; c < 2; ++c) {
            for (int s = 0; s < 2; ++s) {
                xoverLp_[c][s].reset();
                xoverHp_[c][s].reset();
            }
        }
        dcL_.reset();
        dcR_.reset();
        hornPh_ = 0.0f;
        drumPh_ = 0.25f; // start offset so they aren't locked
        hornHz_ = detail::lerp(kHornSlow, kHornFast, target_[kSpeed]);
        drumHz_ = detail::lerp(kDrumSlow, kDrumFast, target_[kSpeed]);
        for (int i = 0; i < kNumParams; ++i) sm_[i].snap(target_[i]);
        xoverHz_ = -1.0f;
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

        float speed = 0, cHorn = 0, cDrum = 0, dGain = 1, invSat = 1;
        float angle = 0, base = 0, hornDepth = 0, drumDepth = 0, maxD = 0;
        float gD = 1, gH = 0, mixD = 1, mixW = 0, xoHz = 0;

        for (int i = 0; i < n; ++i) {
            const bool refresh = (i == 0) | detail::tickSmoothers(sm_, kNumParams);
            if (refresh) {
                speed = sm_[kSpeed].value();
                const float rampS = detail::physicalValue(kTable[kRamp], sm_[kRamp].value());
                const float bal = detail::physicalValue(kTable[kBalance], sm_[kBalance].value()) * 0.01f;
                const float drive = detail::physicalValue(kTable[kDrive], sm_[kDrive].value()) * 0.01f;
                const float width = detail::physicalValue(kTable[kWidth], sm_[kWidth].value()) * 0.01f;
                const float dist = detail::physicalValue(kTable[kDistance], sm_[kDistance].value()) * 0.01f;
                xoHz = detail::physicalValue(kTable[kCrossover], sm_[kCrossover].value());
                const float mix = detail::physicalValue(kTable[kMix], sm_[kMix].value()) * 0.01f;
                cHorn = detail::onePoleCoeff(rampS * 1000.0f * 0.55f, sr_);
                cDrum = detail::onePoleCoeff(rampS * 1000.0f * 1.15f, sr_);
                dGain = 1.0f + drive * 8.0f;
                invSat = 1.0f / detail::fastTanh(dGain);
                angle = width * detail::kPi * 0.5f;
                base = detail::msToSamples(2.0f, sr_);
                hornDepth = dist * detail::msToSamples(1.8f, sr_);
                drumDepth = dist * detail::msToSamples(1.1f, sr_);
                maxD = (float)hornDL_.maxDelay() - 2.0f;
                detail::equalPower(bal, gD, gH);
                detail::equalPower(mix, mixD, mixW);
            }

            if (std::fabs(xoHz - xoverHz_) > 0.5f) {
                setCrossover(xoHz);
                xoverHz_ = xoHz;
            }

            // Horn accelerates about twice as fast as the drum.
            const float tgtHorn = detail::lerp(kHornSlow, kHornFast, speed);
            const float tgtDrum = detail::lerp(kDrumSlow, kDrumFast, speed);
            hornHz_ += cHorn * (tgtHorn - hornHz_);
            drumHz_ += cDrum * (tgtDrum - drumHz_);

            hornPh_ = detail::wrap01(hornPh_ + hornHz_ / (float)sr_);
            drumPh_ = detail::wrap01(drumPh_ + drumHz_ / (float)sr_);

            // Drive (pre-cabinet), then DC-block.
            float inL = detail::fastTanh(L[i] * dGain) * invSat;
            float inR = detail::fastTanh(R[i] * dGain) * invSat;
            // Mono cabinet feed (sum), typical of a rotary speaker.
            const float mono = 0.5f * (inL + inR);

            // LR4 crossover (two cascaded 2nd-order Butterworth), applied to mono.
            // We run two identical paths by feeding the same mono through L coeffs
            // stored on channel 0; channel 1 is unused for the split itself.
            float lo = xoverLp_[0][0].process(mono);
            lo = xoverLp_[0][1].process(lo);
            float hi = xoverHp_[0][0].process(mono);
            hi = xoverHp_[0][1].process(hi);

            hornDL_.write(hi);
            drumDL_.write(lo);

            // Virtual mics at ±angle. Width 0 = coincident, 1 = 180°.
            auto rotor = [&](detail::DelayLine& dl, float ph, float depthS, float dir,
                             float& oL, float& oR) {
                const float thL = detail::kTwoPi * ph - angle;
                const float thR = detail::kTwoPi * ph + angle;
                const float dL = detail::clampf(base + depthS * (0.5f + 0.5f * std::cos(thL)), 2.0f, maxD);
                const float dR = detail::clampf(base + depthS * (0.5f + 0.5f * std::cos(thR)), 2.0f, maxD);
                const float amL = 0.2f + 0.8f * (0.5f + 0.5f * (dir * std::cos(thL)));
                const float amR = 0.2f + 0.8f * (0.5f + 0.5f * (dir * std::cos(thR)));
                oL = dl.readHermite(dL) * amL;
                oR = dl.readHermite(dR) * amR;
            };

            float hL, hR, dL, dR;
            rotor(hornDL_, hornPh_, hornDepth, 0.85f, hL, hR);
            rotor(drumDL_, drumPh_, drumDepth, 0.40f, dL, dR);

            // Balance: 0 = drum only, 1 = horn only. Equal-power.
            float wetL = gD * dL + gH * hL;
            float wetR = gD * dR + gH * hR;
            wetL = dcL_.process(wetL);
            wetR = dcR_.process(wetR);

            detail::mixEqualPowerGains(L[i], R[i], wetL, wetR, mixD, mixW, L[i], R[i]);
        }
    }

private:
    void setCrossover(float hz) {
        const auto lp = detail::BiquadCoeffs::lowpass(sr_, hz, 0.7071f);
        const auto hp = detail::BiquadCoeffs::highpass(sr_, hz, 0.7071f);
        for (int c = 0; c < 2; ++c)
            for (int s = 0; s < 2; ++s) {
                xoverLp_[c][s].setCoeffs(lp);
                xoverHp_[c][s].setCoeffs(hp);
            }
    }

    static constexpr float kHornSlow = 0.80f;
    static constexpr float kHornFast = 6.70f;
    static constexpr float kDrumSlow = 0.67f;
    static constexpr float kDrumFast = 5.50f;

    double sr_ = 44100.0;
    float target_[kNumParams] {};
    detail::Smoother sm_[kNumParams];
    detail::DelayLine hornDL_, drumDL_;
    detail::Biquad xoverLp_[2][2], xoverHp_[2][2];
    detail::DCBlocker dcL_, dcR_;
    float hornPh_ = 0.0f, drumPh_ = 0.25f;
    float hornHz_ = kHornSlow, drumHz_ = kDrumSlow;
    float xoverHz_ = -1.0f;
};

} // namespace fx
} // namespace purezen

#endif
