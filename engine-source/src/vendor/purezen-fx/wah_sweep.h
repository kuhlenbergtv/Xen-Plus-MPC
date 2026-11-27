// Wah Sweep — LFO, envelope, or manual resonant bandpass sweep.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies.

#ifndef PUREZEN_FX_WAH_SWEEP_H
#define PUREZEN_FX_WAH_SWEEP_H

#include "detail/dsp.h"

namespace purezen {
namespace fx {

struct WahSweep {
    static constexpr const char* kName = "Wah Sweep";
    static constexpr int kNumParams = 8;
    enum Param { kMode = 0, kRate, kDepth, kCenter, kResonance, kSweep, kDrive, kMix };
    static constexpr const char* kModeNames[] = {"LFO", "Env", "Manual"};

    static constexpr detail::ParamInfo kTable[kNumParams] = {
        {"Mode",      0.00f, detail::ParamInfo::Scale::Discrete, 0.0f,  2.0f,    "",   kModeNames, 3},
        {"Rate",      0.55f, detail::ParamInfo::Scale::Log,      0.05f, 12.0f,   "Hz", nullptr, 0},
        {"Depth",     0.70f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f,  "%",  nullptr, 0},
        {"Center",    0.45f, detail::ParamInfo::Scale::Log,      200.0f,2000.0f, "Hz", nullptr, 0},
        {"Resonance", 0.55f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f,  "%",  nullptr, 0},
        {"Sweep",     0.60f, detail::ParamInfo::Scale::Lin,      6.0f,  36.0f,   "st", nullptr, 0},
        {"Drive",     0.15f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f,  "%",  nullptr, 0},
        {"Mix",       1.00f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f,  "%",  nullptr, 0},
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

    WahSweep() { setDefaults(); }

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
        lfo_.reset(0.0f);
        ic1L_ = ic2L_ = ic1R_ = ic2R_ = 0.0f;
        env_ = 0.0f;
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
        const float rate = detail::physicalValue(kTable[kRate], sm_[kRate].value());
        lfo_.setRate(rate);
        const float envC = detail::onePoleCoeff(detail::clampf(1000.0f / std::max(rate, 0.05f), 2.0f, 80.0f), sr_);

        float depth = 0, center = 0, reso01 = 0, sweepSt = 0, drive = 0, dGain = 1;
        float Q = 1, k = 1, makeup = 1, mixD = 1, mixW = 0;
        bool driveOn = false;
        float g = 0, a1 = 0, a2 = 0, a3 = 0; // reused when sweep is settled (Manual)

        for (int i = 0; i < n; ++i) {
            const bool refresh = (i == 0) | detail::tickSmoothers(sm_, kNumParams);
            if (refresh) {
                depth = detail::physicalValue(kTable[kDepth], sm_[kDepth].value()) * 0.01f;
                center = detail::physicalValue(kTable[kCenter], sm_[kCenter].value());
                reso01 = detail::physicalValue(kTable[kResonance], sm_[kResonance].value()) * 0.01f;
                sweepSt = detail::physicalValue(kTable[kSweep], sm_[kSweep].value());
                drive = detail::physicalValue(kTable[kDrive], sm_[kDrive].value()) * 0.01f;
                const float mix = detail::physicalValue(kTable[kMix], sm_[kMix].value()) * 0.01f;
                driveOn = (drive > 1.0e-4f);
                dGain = 1.0f + drive * 3.0f;
                Q = 0.6f + reso01 * 7.4f;
                k = 1.0f / Q;
                // 0.70 keeps factory wahs within ~±3 dB LUFS of dry.
                makeup = 0.65f / (0.35f + 0.65f * Q / 8.0f);
                detail::equalPower(mix, mixD, mixW);
            }

            float sweep = 0.0f;
            if (mode == 0) {
                sweep = lfo_.process(detail::Lfo::Shape::Sine, 0.5f);
            } else if (mode == 1) {
                const float det = 0.5f * (std::fabs(L[i]) + std::fabs(R[i]));
                env_ += envC * (det - env_);
                env_ = detail::flushDenorm(env_);
                sweep = detail::clampf(env_ * 2.0f - 0.2f, -1.0f, 1.0f);
            } else {
                lfo_.process(detail::Lfo::Shape::Sine, 0.5f);
                sweep = 0.0f;
            }

            // Manual (mode 2) has a fixed sweep of 0, so the TPT coeffs
            // only need a refresh when the settled parameters move.
            if (refresh || mode != 2) {
                const float oct = (sweep * depth * sweepSt) / 12.0f;
                float hz = center * std::pow(2.0f, oct);
                const float ny = 0.38f * (float)sr_;
                hz = detail::clampf(hz, 40.0f, ny);

                // Cheap tan(π f / sr) for TPT g; Q from resonance (0.6 .. 8).
                const float w = hz / (float)sr_;
                g = w * 3.14159265f * (1.0f + 3.29f * w * w);
                a1 = 1.0f / (1.0f + g * (g + k));
                a2 = g * a1;
                a3 = g * a2;
            }

            const float dryL = L[i], dryR = R[i];
            float xL = dryL, xR = dryR;
            if (driveOn) {
                xL = detail::fastTanh(xL * dGain);
                xR = detail::fastTanh(xR * dGain);
            }

            auto svf = [&](float x, float& ic1, float& ic2) {
                const float v3 = x - ic2;
                const float v1 = a1 * ic1 + a2 * v3;
                const float v2 = ic2 + a2 * ic1 + a3 * v3;
                ic1 = detail::flushDenorm(2.0f * v1 - ic1);
                ic2 = detail::flushDenorm(2.0f * v2 - ic2);
                return v1; // bandpass
            };
            float wL = svf(xL, ic1L_, ic2L_);
            float wR = svf(xR, ic1R_, ic2R_);
            // Bandpass already rises with Q; a light makeup plus a soft
            // clip keeps a resonant sweep from slamming the mix bus.
            wL = detail::fastTanh(wL * makeup);
            wR = detail::fastTanh(wR * makeup);

            detail::mixEqualPowerGains(dryL, dryR, wL, wR, mixD, mixW, L[i], R[i]);
            L[i] = detail::safetyClip(L[i]);
            R[i] = detail::safetyClip(R[i]);
        }
    }

private:
    double sr_ = 44100.0;
    float target_[kNumParams] {};
    detail::Smoother sm_[kNumParams];
    detail::Lfo lfo_;
    float ic1L_ = 0, ic2L_ = 0, ic1R_ = 0, ic2R_ = 0;
    float env_ = 0;
};

} // namespace fx
} // namespace purezen

#endif
