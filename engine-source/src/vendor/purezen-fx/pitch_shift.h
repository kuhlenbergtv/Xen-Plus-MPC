// Pitch Shift — two-grain delay shifter with fine tune and recirculation.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies.

#ifndef PUREZEN_FX_PITCH_SHIFT_H
#define PUREZEN_FX_PITCH_SHIFT_H

#include "detail/dsp.h"

namespace purezen {
namespace fx {

struct PitchShift {
    static constexpr const char* kName = "Pitch Shift";
    static constexpr int kNumParams = 7;
    enum Param { kSemitone = 0, kFine, kGrain, kFeedback, kMode, kWidth, kMix };
    static constexpr const char* kModeNames[] = {"Tight", "Smooth"};

    static constexpr detail::ParamInfo kTable[kNumParams] = {
        {"Semitone", 0.50f, detail::ParamInfo::Scale::Lin,      -12.0f, 12.0f,  "st", nullptr, 0},
        {"Fine",     0.50f, detail::ParamInfo::Scale::Lin,      -100.0f,100.0f, "ct", nullptr, 0},
        {"Grain",    0.45f, detail::ParamInfo::Scale::Lin,      20.0f,  80.0f,  "ms", nullptr, 0},
        {"Feedback", 0.00f, detail::ParamInfo::Scale::Lin,      0.0f,   80.0f,  "%",  nullptr, 0},
        {"Mode",     0.00f, detail::ParamInfo::Scale::Discrete, 0.0f,   1.0f,   "",   kModeNames, 2},
        {"Width",    0.30f, detail::ParamInfo::Scale::Lin,      0.0f,   100.0f, "%",  nullptr, 0},
        {"Mix",      1.00f, detail::ParamInfo::Scale::Lin,      0.0f,   100.0f, "%",  nullptr, 0},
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

    PitchShift() { setDefaults(); }

    void setDefaults() {
        for (int i = 0; i < kNumParams; ++i) {
            target_[i] = kTable[i].defaultNorm;
            sm_[i].snap(target_[i]);
        }
    }

    void prepare(double sampleRate, int maxBlock) {
        sr_ = detail::clampSr(sampleRate);
        (void)maxBlock;
        const int maxD = detail::designSamples(kMaxDelaySec, 64);
        dlyL_.prepare(maxD);
        dlyR_.prepare(maxD);
        for (int i = 0; i < kNumParams; ++i) {
            sm_[i].setTime(20.0f, sr_);
            sm_[i].snap(target_[i]);
        }
        reset();
    }

    void reset() {
        dlyL_.reset();
        dlyR_.reset();
        ph_ = 0.0f;
        lastL_ = lastR_ = 0.0f;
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
        const float maxD = (float)dlyL_.maxDelay() - 4.0f;

        float ratio = 1, win = 32, fbC = 0, spread = 0, mixD = 1, mixW = 0;

        for (int i = 0; i < n; ++i) {
            const bool refresh = (i == 0) | detail::tickSmoothers(sm_, kNumParams);
            if (refresh) {
                const float st = detail::physicalValue(kTable[kSemitone], sm_[kSemitone].value());
                const float fine = detail::physicalValue(kTable[kFine], sm_[kFine].value());
                const float grainMs = detail::physicalValue(kTable[kGrain], sm_[kGrain].value());
                const float fb = detail::physicalValue(kTable[kFeedback], sm_[kFeedback].value()) * 0.01f;
                const float width = detail::physicalValue(kTable[kWidth], sm_[kWidth].value()) * 0.01f;
                const float mix = detail::physicalValue(kTable[kMix], sm_[kMix].value()) * 0.01f;
                const float cents = st * 100.0f + fine;
                // 2^(cents/1200), clamped to a musical window.
                ratio = detail::clampf(std::pow(2.0f, cents / 1200.0f), 0.5f, 2.0f);
                win = detail::clampf(detail::msToSamples(grainMs, sr_), 32.0f, maxD * 0.5f);
                fbC = detail::clampf(fb, 0.0f, 0.80f) * 0.98f;
                spread = width * 0.15f * win;
                detail::equalPower(mix, mixD, mixW);
            }

            const float dryL = L[i], dryR = R[i];
            dlyL_.write(detail::sanitize(dryL + fbC * lastL_));
            dlyR_.write(detail::sanitize(dryR + fbC * lastR_));

            // Two Hann grains, 180° apart. Smooth mode adds a third at 90°.
            // sin²(π p) = 0.5 − 0.5 cos(2π p).
            auto winFn = [](float p) -> float {
                float x = p;
                if (x >= 1.0f) x -= 1.0f;
                if (x < 0.0f) x += 1.0f;
                const float s = detail::fastSin01(x * 0.5f);
                return s * s;
            };

            auto wrap01 = [](float p) {
                if (p >= 1.0f) p -= 1.0f;
                if (p < 0.0f) p += 1.0f;
                return p;
            };
            const float p0 = wrap01(ph_);
            const float p1 = wrap01(ph_ + 0.5f);
            const float p2 = wrap01(ph_ + 0.25f);

            auto tap = [&](detail::DelayLine& d, float p, float extra) {
                float dly = p * win + extra;
                dly = detail::clampf(dly, 2.0f, maxD);
                return d.readHermite(dly) * winFn(p);
            };

            float wL = tap(dlyL_, p0, 0.0f) + tap(dlyL_, p1, 0.0f);
            float wR = tap(dlyR_, p0, spread) + tap(dlyR_, p1, spread);
            if (mode == 1) {
                wL += tap(dlyL_, p2, 0.0f);
                wR += tap(dlyR_, p2, spread);
                wL *= 0.75f;
                wR *= 0.75f;
            }

            // Advance the grain phase so a ratio of 1 holds a constant delay.
            ph_ += (1.0f - ratio) / win;
            ph_ = wrap01(ph_);

            lastL_ = detail::flushDenorm(detail::sanitize(wL));
            lastR_ = detail::flushDenorm(detail::sanitize(wR));
            detail::mixEqualPowerGains(dryL, dryR, lastL_, lastR_, mixD, mixW, L[i], R[i]);
        }
    }

private:
    static constexpr float kMaxDelaySec = 0.16f;

    double sr_ = 44100.0;
    float target_[kNumParams] {};
    detail::Smoother sm_[kNumParams];
    detail::DelayLine dlyL_, dlyR_;
    float ph_ = 0.0f;
    float lastL_ = 0, lastR_ = 0;
};

} // namespace fx
} // namespace purezen

#endif
