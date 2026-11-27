// Slice Gate — tempo-syncable amplitude slicer with duty, attack and pattern.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies.

#ifndef PUREZEN_FX_SLICE_GATE_H
#define PUREZEN_FX_SLICE_GATE_H

#include "detail/dsp.h"

namespace purezen {
namespace fx {

struct SliceGate {
    static constexpr const char* kName = "Slice Gate";
    static constexpr int kNumParams = 8;
    enum Param { kSync = 0, kRate, kDuty, kAttack, kRelease, kPattern, kShape, kMix };
    static constexpr const char* kSyncNames[] = {"Free", "Sync"};
    static constexpr const char* kPatternNames[] = {"All", "Offbeat", "16th", "Accent"};
    static constexpr const char* kShapeNames[] = {"Smooth", "Tight", "Ramp"};

    static constexpr detail::ParamInfo kTable[kNumParams] = {
        {"Sync",    0.00f, detail::ParamInfo::Scale::Discrete, 0.0f,  1.0f,   "",   kSyncNames, 2},
        {"Rate",    0.55f, detail::ParamInfo::Scale::Log,      0.25f, 16.0f,  "Hz", nullptr, 0},
        {"Duty",    0.60f, detail::ParamInfo::Scale::Lin,      5.0f,  95.0f,  "%",  nullptr, 0},
        {"Attack",  0.25f, detail::ParamInfo::Scale::Log,      0.20f, 40.0f,  "ms", nullptr, 0},
        {"Release", 0.30f, detail::ParamInfo::Scale::Log,      0.20f, 80.0f,  "ms", nullptr, 0},
        {"Pattern", 0.00f, detail::ParamInfo::Scale::Discrete, 0.0f,  3.0f,   "",   kPatternNames, 4},
        {"Shape",   0.00f, detail::ParamInfo::Scale::Discrete, 0.0f,  2.0f,   "",   kShapeNames, 3},
        {"Mix",     1.00f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
    };

    // Note-division table used when Sync is on, matching the LFO sync set.
    static constexpr float kDivBeats[8] = {
        0.25f, 1.0f/3.0f, 0.5f, 2.0f/3.0f, 1.0f, 2.0f, 4.0f, 8.0f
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

    SliceGate() { setDefaults(); }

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
            sm_[i].setTime(12.0f, sr_);
            sm_[i].snap(target_[i]);
        }
        reset();
    }

    void reset() {
        phase_ = 0.0f;
        gain_ = 1.0f;
        for (int i = 0; i < kNumParams; ++i) sm_[i].snap(target_[i]);
    }

    // Engine wiring: tempo in BPM. Used only when Sync is on. Default 120.
    void setBpm(float bpm) {
        bpm_ = (bpm > 1.0f && std::isfinite(bpm)) ? bpm : 120.0f;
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

        const int sync = detail::mapDiscrete(target_[kSync], 2);
        const int pattern = detail::mapDiscrete(target_[kPattern], 4);
        const int shape = detail::mapDiscrete(target_[kShape], 3);

        float hz;
        if (sync) {
            const int div = detail::clamp((int)(target_[kRate] * 7.999f), 0, 7);
            const float beats = kDivBeats[div];
            hz = (bpm_ / 60.0f) / beats;
        } else {
            hz = detail::physicalValue(kTable[kRate], sm_[kRate].value());
        }
        hz = detail::clampf(hz, 0.05f, 40.0f);
        const float inc = hz / (float)sr_;

        float duty = 0.5f, atkC = 0, relC = 0, mixD = 1, mixW = 0;

        for (int i = 0; i < n; ++i) {
            const bool refresh = (i == 0) | detail::tickSmoothers(sm_, kNumParams);
            if (refresh) {
                duty = detail::physicalValue(kTable[kDuty], sm_[kDuty].value()) * 0.01f;
                const float atkMs = detail::physicalValue(kTable[kAttack], sm_[kAttack].value());
                const float relMs = detail::physicalValue(kTable[kRelease], sm_[kRelease].value());
                const float mix = detail::physicalValue(kTable[kMix], sm_[kMix].value()) * 0.01f;
                atkC = detail::onePoleCoeff(shape == 1 ? atkMs * 0.35f : atkMs, sr_);
                relC = detail::onePoleCoeff(shape == 1 ? relMs * 0.35f : relMs, sr_);
                detail::equalPower(mix, mixD, mixW);
            }

            const float prev = phase_;
            phase_ += inc;
            if (phase_ >= 1.0f) phase_ -= (float)(int)phase_;
            if (phase_ < 0.0f) phase_ = 0.0f;

            // 16 slices per cycle; pattern decides which are open.
            const int slice = detail::clamp((int)(phase_ * 16.0f), 0, 15);
            bool open = (phase_ < duty);
            if (pattern == 1) {          // offbeat: even 8ths closed
                if ((slice & 2) == 0) open = false;
            } else if (pattern == 2) {   // 16th chop: every other 16th
                if (slice & 1) open = false;
            } else if (pattern == 3) {   // accent: odd quarters quieter (half)
                // handled as a target scale below
            }
            float target = open ? 1.0f : 0.0f;
            if (pattern == 3 && (slice & 4) != 0) target *= 0.45f;

            if (shape == 2) {
                // Ramp: rising through the open portion, closed otherwise.
                if (open && duty > 1.0e-4f) target = phase_ / duty;
                else target = 0.0f;
            }

            const float c = (target > gain_) ? atkC : relC;
            gain_ += c * (target - gain_);
            gain_ = detail::flushDenorm(detail::clampf(gain_, 0.0f, 1.0f));

            const float dryL = L[i], dryR = R[i];
            const float wL = dryL * gain_;
            const float wR = dryR * gain_;
            detail::mixEqualPowerGains(dryL, dryR, wL, wR, mixD, mixW, L[i], R[i]);
            (void)prev;
        }
    }

private:
    double sr_ = 44100.0;
    float bpm_ = 120.0f;
    float target_[kNumParams] {};
    detail::Smoother sm_[kNumParams];
    float phase_ = 0.0f;
    float gain_ = 1.0f;
};

} // namespace fx
} // namespace purezen

#endif
