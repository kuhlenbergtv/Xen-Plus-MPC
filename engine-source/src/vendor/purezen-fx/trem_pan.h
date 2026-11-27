// Trem Pan — tremolo, auto-pan, and circular motion.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies.

#ifndef PUREZEN_FX_TREM_PAN_H
#define PUREZEN_FX_TREM_PAN_H

#include "detail/dsp.h"

namespace purezen {
namespace fx {

struct TremPan {
    static constexpr const char* kName = "Trem Pan";
    static constexpr int kNumParams = 7;
    enum Param {
        kMode = 0,
        kRate,
        kDepth,
        kShape,
        kSymmetry,
        kPhase,
        kMix
    };
    static constexpr const char* kModeNames[] = {"Tremolo", "Auto-Pan", "Circle"};
    static constexpr const char* kShapeNames[] = {"Sine", "Tri", "Square", "Ramp", "Trap"};

    static constexpr detail::ParamInfo kTable[kNumParams] = {
        {"Mode",     0.00f, detail::ParamInfo::Scale::Discrete, 0.0f,  2.0f,  "",   kModeNames, 3},
        {"Rate",     0.70f, detail::ParamInfo::Scale::Log,      0.10f, 20.0f, "Hz", nullptr, 0},
        {"Depth",    0.50f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f,"%",  nullptr, 0},
        {"Shape",    0.00f, detail::ParamInfo::Scale::Discrete, 0.0f,  4.0f,  "",   kShapeNames, 5},
        {"Symmetry", 0.50f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f,"%",  nullptr, 0},
        {"Phase",    0.00f, detail::ParamInfo::Scale::Lin,      0.0f,  360.0f,"deg",nullptr, 0},
        {"Mix",      1.00f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f,"%",  nullptr, 0},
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

    TremPan() { setDefaults(); }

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
            sm_[i].setTime(15.0f, sr_);
            sm_[i].snap(target_[i]);
        }
        reset();
    }

    void reset() {
        const float ph = detail::physicalValue(kTable[kPhase], target_[kPhase]) / 360.0f;
        lfo_.reset(ph);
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

        const int mode = detail::mapDiscrete(target_[kMode], 3);
        const int shapeI = detail::mapDiscrete(target_[kShape], 5);
        const auto shape = (detail::Lfo::Shape)shapeI;

        const float rate = detail::physicalValue(kTable[kRate], sm_[kRate].value());
        lfo_.setRate(rate);

        for (int i = 0; i < n; ++i) {
            const float depth = detail::physicalValue(kTable[kDepth], sm_[kDepth].process()) * 0.01f;
            const float sym = detail::physicalValue(kTable[kSymmetry], sm_[kSymmetry].process()) * 0.01f;
            const float mix = detail::physicalValue(kTable[kMix], sm_[kMix].process()) * 0.01f;
            sm_[kRate].process();
            sm_[kPhase].process();
            sm_[kMode].process();
            sm_[kShape].process();

            const float m = lfo_.process(shape, sym);           // -1..1
            const float mq = detail::fastSin01(lfo_.phase() - lfo_.inc_ + 0.25f); // quadrature

            const float dryL = L[i];
            const float dryR = R[i];
            float wL = dryL, wR = dryR;

            if (mode == 0) {
                // Tremolo: unipolar gain, same on both channels.
                const float g = 1.0f - depth * 0.5f * (1.0f - m);
                wL = dryL * g;
                wR = dryR * g;
            } else if (mode == 1) {
                // Auto-pan: equal-power, opposite channels.
                const float pan = detail::clampf(m * depth, -1.0f, 1.0f);
                float gL, gR;
                detail::equalPower((pan + 1.0f) * 0.5f, gL, gR);
                wL = dryL * gL * detail::kSqrt2; // restore centre gain
                wR = dryR * gR * detail::kSqrt2;
            } else {
                // Circle: quadrature pan + a little opposite tremolo on the radius.
                const float pan = detail::clampf(m * depth, -1.0f, 1.0f);
                const float rad = 1.0f - depth * 0.25f * (1.0f - mq);
                float gL, gR;
                detail::equalPower((pan + 1.0f) * 0.5f, gL, gR);
                wL = dryL * gL * detail::kSqrt2 * rad;
                wR = dryR * gR * detail::kSqrt2 * rad;
            }

            detail::mixEqualPower(dryL, dryR, wL, wR, mix, L[i], R[i]);
        }
    }

private:
    double sr_ = 44100.0;
    float target_[kNumParams] {};
    detail::Smoother sm_[kNumParams];
    detail::Lfo lfo_;
};

} // namespace fx
} // namespace purezen

#endif
