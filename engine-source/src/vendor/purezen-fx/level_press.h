// Level Press — stereo-linked compressor / limiter with short lookahead.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies.

#ifndef PUREZEN_FX_LEVEL_PRESS_H
#define PUREZEN_FX_LEVEL_PRESS_H

#include "detail/dsp.h"

namespace purezen {
namespace fx {

struct LevelPress {
    static constexpr const char* kName = "Level Press";
    static constexpr int kNumParams = 8;
    enum Param {
        kThreshold = 0,
        kRatio,
        kAttack,
        kRelease,
        kKnee,
        kGain,
        kDetect,
        kMix
    };
    static constexpr const char* kDetectNames[] = {"Peak", "RMS"};

    static constexpr detail::ParamInfo kTable[kNumParams] = {
        {"Threshold", 0.70f, detail::ParamInfo::Scale::Lin,      -60.0f, 0.0f,  "dB", nullptr, 0},
        {"Ratio",     0.50f, detail::ParamInfo::Scale::Log,      1.0f,   20.0f, ":1", nullptr, 0},
        {"Attack",    0.667f,detail::ParamInfo::Scale::Log,      0.10f,  100.0f,"ms", nullptr, 0},
        {"Release",   0.451f,detail::ParamInfo::Scale::Log,      10.0f,  1000.0f,"ms", nullptr, 0},
        {"Knee",      0.20f, detail::ParamInfo::Scale::Lin,      0.0f,   30.0f, "dB", nullptr, 0},
        {"Gain",      12.0f/36.0f,detail::ParamInfo::Scale::Lin, -12.0f, 24.0f, "dB", nullptr, 0},
        {"Detect",    0.00f, detail::ParamInfo::Scale::Discrete, 0.0f,   1.0f,  "",   kDetectNames, 2},
        {"Mix",       1.00f, detail::ParamInfo::Scale::Lin,      0.0f,   100.0f,"%",  nullptr, 0},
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

    LevelPress() { setDefaults(); }

    void setDefaults() {
        for (int i = 0; i < kNumParams; ++i) {
            target_[i] = kTable[i].defaultNorm;
            sm_[i].snap(target_[i]);
        }
    }

    void prepare(double sampleRate, int maxBlock) {
        sr_ = detail::clampSr(sampleRate);
        (void)maxBlock;
        const int maxD = detail::designSamples(kLookaheadSec + 0.002f, 32);
        dlyL_.prepare(maxD);
        dlyR_.prepare(maxD);
        for (int i = 0; i < kNumParams; ++i) {
            sm_[i].setTime(15.0f, sr_);
            sm_[i].snap(target_[i]);
        }
        reset();
    }

    void reset() {
        dlyL_.reset();
        dlyR_.reset();
        envDb_ = 0.0f;
        rmsM_ = 0.0f;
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

        const int detect = detail::mapDiscrete(target_[kDetect], 2);
        const float lookS = detail::clampf(detail::msToSamples(kLookaheadSec * 1000.0f, sr_),
                                           1.0f, (float)dlyL_.maxDelay() - 1.0f);
        const int lookI = (int)lookS;

        // RMS window ~ 10 ms.
        const float rmsC = detail::onePoleCoeff(10.0f, sr_);

        float thresh = 0, invR = 1, atkC = 0, relC = 0, knee = 0, half = 0;
        float makeup = 1, mix = 0;
        bool softKnee = false;

        for (int i = 0; i < n; ++i) {
            // Detect is read from the target, not the smoother (unchanged).
            bool moving = false;
            auto tick = [&](int id) {
                sm_[id].process();
                if (sm_[id].isSmoothing()) moving = true;
            };
            tick(kThreshold); tick(kRatio); tick(kAttack); tick(kRelease);
            tick(kKnee); tick(kGain); tick(kMix);
            const bool refresh = (i == 0) | moving;
            if (refresh) {
                thresh = detail::physicalValue(kTable[kThreshold], sm_[kThreshold].value());
                float ratio = detail::physicalValue(kTable[kRatio], sm_[kRatio].value());
                const float atkMs = detail::physicalValue(kTable[kAttack], sm_[kAttack].value());
                const float relMs = detail::physicalValue(kTable[kRelease], sm_[kRelease].value());
                knee = detail::physicalValue(kTable[kKnee], sm_[kKnee].value());
                makeup = detail::dbToGain(detail::physicalValue(kTable[kGain], sm_[kGain].value()));
                mix = detail::physicalValue(kTable[kMix], sm_[kMix].value()) * 0.01f;
                const bool limit = (target_[kRatio] >= 0.999f) || (sm_[kRatio].value() >= 0.999f);
                if (limit) ratio = 1000.0f;
                invR = 1.0f / ratio;
                atkC = detail::onePoleCoeff(limit ? 0.05f : atkMs, sr_);
                relC = detail::onePoleCoeff(relMs, sr_);
                half = 0.5f * knee;
                softKnee = (knee > 1.0e-4f);
            }

            const float inL = L[i];
            const float inR = R[i];
            dlyL_.write(inL);
            dlyR_.write(inR);

            const float peak = std::max(std::fabs(inL), std::fabs(inR));
            float det = peak;
            if (detect == 1) {
                rmsM_ += rmsC * (peak * peak - rmsM_);
                rmsM_ = detail::flushDenorm(rmsM_);
                det = std::sqrt(std::max(rmsM_, 0.0f));
            }
            const float levDb = detail::gainToDb(det, -120.0f);

            // Soft-knee gain computer. grDb is ≤ 0.
            const float over = levDb - thresh;
            float grDb = 0.0f;
            if (softKnee && over > -half && over < half) {
                grDb = (invR - 1.0f) * detail::sq(over + half) / (2.0f * knee);
            } else if (over >= half) {
                grDb = (invR - 1.0f) * over;
            }

            // Ballistics on GR (dB). More-negative GR uses attack.
            if (grDb < envDb_) envDb_ += atkC * (grDb - envDb_);
            else envDb_ += relC * (grDb - envDb_);
            envDb_ = detail::flushDenorm(envDb_);
            if (envDb_ > 0.0f) envDb_ = 0.0f;

            const float g = detail::dbToGain(envDb_) * makeup;
            const float delayedL = dlyL_.readInt(lookI);
            const float delayedR = dlyR_.readInt(lookI);
            const float wetL = delayedL * g;
            const float wetR = delayedR * g;

            // Parallel mix, dry aligned with the lookahead delay.
            L[i] = delayedL * (1.0f - mix) + wetL * mix;
            R[i] = delayedR * (1.0f - mix) + wetR * mix;
        }
    }

private:
    static constexpr float kLookaheadSec = 0.001f; // 1 ms

    double sr_ = 44100.0;
    float target_[kNumParams] {};
    detail::Smoother sm_[kNumParams];
    detail::DelayLine dlyL_, dlyR_;
    float envDb_ = 0.0f;
    float rmsM_ = 0.0f;
};

} // namespace fx
} // namespace purezen

#endif
