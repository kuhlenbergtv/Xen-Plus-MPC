// Phase Lattice — multi-stage allpass phaser.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies.

#ifndef PUREZEN_FX_PHASE_LATTICE_H
#define PUREZEN_FX_PHASE_LATTICE_H

#include "detail/dsp.h"

namespace purezen {
namespace fx {

struct PhaseLattice {
    static constexpr const char* kName = "Phase Lattice";
    static constexpr int kNumParams = 8;
    enum Param {
        kRate = 0,
        kDepth,
        kCenter,
        kFeedback,
        kStages,
        kSpread,
        kColor,
        kMix
    };
    static constexpr int kMaxStages = 12;
    static constexpr const char* kStageNames[] = {"4", "6", "8", "12"};

    static constexpr detail::ParamInfo kTable[kNumParams] = {
        {"Rate",     0.35f, detail::ParamInfo::Scale::Log,      0.05f, 12.0f,  "Hz", nullptr, 0},
        {"Depth",    0.70f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
        {"Center",   0.40f, detail::ParamInfo::Scale::Log,      200.0f,4000.0f,"Hz", nullptr, 0},
        {"Feedback", 0.42f, detail::ParamInfo::Scale::Lin,      0.0f,  95.0f,  "%",  nullptr, 0},
        {"Stages",   0.55f, detail::ParamInfo::Scale::Discrete, 0.0f,  3.0f,   "",   kStageNames, 4},
        {"Spread",   0.50f, detail::ParamInfo::Scale::Lin,      0.0f,  180.0f, "deg",nullptr, 0},
        {"Color",    0.45f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
        {"Mix",      0.50f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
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

    PhaseLattice() { setDefaults(); }

    void setDefaults() {
        for (int i = 0; i < kNumParams; ++i) {
            target_[i] = kTable[i].defaultNorm;
            sm_[i].snap(target_[i]);
        }
    }

    void prepare(double sampleRate, int maxBlock) {
        sr_ = detail::clampSr(sampleRate);
        (void)maxBlock;
        lfo_.setSampleRate(sr_);
        for (int i = 0; i < kNumParams; ++i) {
            sm_[i].setTime(18.0f, sr_);
            sm_[i].snap(target_[i]);
        }
        reset();
    }

    void reset() {
        for (int s = 0; s < kMaxStages; ++s) {
            apL_[s].reset();
            apR_[s].reset();
        }
        fbL_ = fbR_ = 0.0f;
        lfo_.reset(0.0f);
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

        const float rate = detail::physicalValue(kTable[kRate], sm_[kRate].value());
        lfo_.setRate(rate);
        // Advance smoothers toward their targets over the block (per-sample below).

        const int stagesIdx = detail::mapDiscrete(target_[kStages], 4);
        static constexpr int kStageCount[4] = {4, 6, 8, 12};
        const int stages = kStageCount[stagesIdx];

        float depth = 0, center = 0, fbC = 0, spread = 0, color = 0, fbPad = 1;
        float mixD = 1, mixW = 0, mid = 0.5f * (float)(stages - 1);

        for (int i = 0; i < n; ++i) {
            bool moving = false;
            auto tick = [&](int id) {
                sm_[id].process();
                if (sm_[id].isSmoothing()) moving = true;
            };
            tick(kDepth); tick(kCenter); tick(kFeedback);
            tick(kSpread); tick(kColor); tick(kMix);
            const bool refresh = (i == 0) | moving;
            if (refresh) {
                depth = detail::physicalValue(kTable[kDepth], sm_[kDepth].value()) * 0.01f;
                center = detail::physicalValue(kTable[kCenter], sm_[kCenter].value());
                const float fb = detail::physicalValue(kTable[kFeedback], sm_[kFeedback].value()) * 0.01f;
                fbC = detail::clampf(fb, 0.0f, 0.95f);
                // Average compensation for the 1/(1-fb) resonant boost so
                // mid-mix factory presets stay within ~±3 dB LUFS of dry.
                fbPad = 1.0f / (1.0f + 1.4f * fbC);
                spread = detail::physicalValue(kTable[kSpread], sm_[kSpread].value()) / 180.0f;
                color = detail::physicalValue(kTable[kColor], sm_[kColor].value()) * 0.01f;
                const float mix = detail::physicalValue(kTable[kMix], sm_[kMix].value()) * 0.01f;
                detail::equalPower(mix, mixD, mixW);
            }

            const float lfoL = lfo_.process(detail::Lfo::Sine);
            const float lfoR = detail::fastSin01(lfo_.phase() - lfo_.inc_ + spread * 0.5f);

            // ±2 octaves at full depth.
            const float fcL = center * std::pow(2.0f, lfoL * depth * 2.0f);
            const float fcR = center * std::pow(2.0f, lfoR * depth * 2.0f);
            const float aL0 = detail::allpassCoeff(fcL, sr_);
            const float aR0 = detail::allpassCoeff(fcR, sr_);

            const float dryL = L[i];
            const float dryR = R[i];
            float xL = dryL + fbC * fbL_;
            float xR = dryR + fbC * fbR_;

            for (int s = 0; s < stages; ++s) {
                const float skew = color * 0.12f * ((float)s - mid);
                const float aL = detail::clampf(aL0 + skew, -0.99f, 0.99f);
                const float aR = detail::clampf(aR0 - skew, -0.99f, 0.99f);
                xL = apL_[s].process(xL, aL);
                xR = apR_[s].process(xR, aR);
            }
            fbL_ = detail::flushDenorm(xL);
            fbR_ = detail::flushDenorm(xR);

            xL *= fbPad;
            xR *= fbPad;
            detail::mixEqualPowerGains(dryL, dryR, xL, xR, mixD, mixW, L[i], R[i]);
            L[i] = detail::safetyClip(L[i]);
            R[i] = detail::safetyClip(R[i]);
        }
        // Snap leftover unused-stage state already sits idle.
    }

private:
    double sr_ = 44100.0;
    float target_[kNumParams] {};
    detail::Smoother sm_[kNumParams];
    detail::Allpass1 apL_[kMaxStages], apR_[kMaxStages];
    detail::Lfo lfo_;
    float fbL_ = 0.0f, fbR_ = 0.0f;
};

} // namespace fx
} // namespace purezen

#endif
