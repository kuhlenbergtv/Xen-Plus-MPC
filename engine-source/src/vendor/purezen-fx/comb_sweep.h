// Comb Sweep — modulated short-delay flanger with optional through-zero.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies.

#ifndef PUREZEN_FX_COMB_SWEEP_H
#define PUREZEN_FX_COMB_SWEEP_H

#include "detail/dsp.h"

namespace purezen {
namespace fx {

struct CombSweep {
    static constexpr const char* kName = "Comb Sweep";
    static constexpr int kNumParams = 8;
    enum Param {
        kRate = 0,
        kDepth,
        kManual,
        kFeedback,
        kSpread,
        kThruZero,
        kTone,
        kMix
    };

    static constexpr detail::ParamInfo kTable[kNumParams] = {
        {"Rate",     0.32f, detail::ParamInfo::Scale::Log,     0.05f, 10.0f, "Hz", nullptr, 0},
        {"Depth",    0.55f, detail::ParamInfo::Scale::Lin,     0.0f,  100.0f,"%",  nullptr, 0},
        {"Manual",   0.59f, detail::ParamInfo::Scale::Log,     0.20f, 10.0f, "ms", nullptr, 0},
        {"Feedback", 0.68f, detail::ParamInfo::Scale::Bipolar, -95.0f,95.0f, "%",  nullptr, 0},
        {"Spread",   0.50f, detail::ParamInfo::Scale::Lin,     0.0f,  180.0f,"deg",nullptr, 0},
        {"ThruZero", 0.00f, detail::ParamInfo::Scale::Lin,     0.0f,  100.0f,"%",  nullptr, 0},
        {"Tone",     0.35f, detail::ParamInfo::Scale::Lin,     0.0f,  100.0f,"%",  nullptr, 0},
        {"Mix",      0.50f, detail::ParamInfo::Scale::Lin,     0.0f,  100.0f,"%",  nullptr, 0},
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

    CombSweep() { setDefaults(); }

    void setDefaults() {
        for (int i = 0; i < kNumParams; ++i) {
            target_[i] = kTable[i].defaultNorm;
            sm_[i].snap(target_[i]);
        }
    }

    void prepare(double sampleRate, int maxBlock) {
        sr_ = detail::clampSr(sampleRate);
        (void)maxBlock;
        // 10 ms manual + 10 ms depth + thru-zero + interpolation margin.
        const int maxD = detail::designSamples(0.025f, 64);
        dlL_.prepare(maxD);
        dlR_.prepare(maxD);
        dryL_.prepare(maxD);
        dryR_.prepare(maxD);
        lfo_.setSampleRate(sr_);
        for (int i = 0; i < kNumParams; ++i) {
            // Delay-time params get a slightly longer glide to avoid swoop clicks.
            sm_[i].setTime((i == kManual || i == kDepth) ? 25.0f : 15.0f, sr_);
            sm_[i].snap(target_[i]);
        }
        reset();
    }

    void reset() {
        dlL_.reset();
        dlR_.reset();
        dryL_.reset();
        dryR_.reset();
        dampL_.reset();
        dampR_.reset();
        lfo_.reset(0.0f);
        lastDampHz_ = -1.0f;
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

        float depth = 0, manualMs = 0, fb = 0, spread = 0, thru = 0;
        float mixD = 1, mixW = 0, dryS = 2, minD = 2.0f;
        const float maxD = (float)dlL_.maxDelay() - 2.0f;

        for (int i = 0; i < n; ++i) {
            bool moving = false;
            auto tick = [&](int id) {
                sm_[id].process();
                if (sm_[id].isSmoothing()) moving = true;
            };
            tick(kDepth); tick(kManual); tick(kFeedback); tick(kSpread);
            tick(kThruZero); tick(kTone); tick(kMix);
            const bool refresh = (i == 0) | moving;
            if (refresh) {
                depth = detail::physicalValue(kTable[kDepth], sm_[kDepth].value()) * 0.01f;
                manualMs = detail::physicalValue(kTable[kManual], sm_[kManual].value());
                const float fbPct = detail::physicalValue(kTable[kFeedback], sm_[kFeedback].value());
                fb = detail::clampf(fbPct * 0.01f, -0.95f, 0.95f);
                spread = detail::physicalValue(kTable[kSpread], sm_[kSpread].value()) / 180.0f;
                thru = detail::physicalValue(kTable[kThruZero], sm_[kThruZero].value()) * 0.01f;
                const float tone = detail::physicalValue(kTable[kTone], sm_[kTone].value()) * 0.01f;
                const float mix = detail::physicalValue(kTable[kMix], sm_[kMix].value()) * 0.01f;
                detail::equalPower(mix, mixD, mixW);
                const float dryMs = thru * manualMs;
                dryS = detail::clampf(detail::msToSamples(dryMs <= 0.0f ? 0.05f : dryMs, sr_),
                                      minD, maxD);
                const float dampHz = detail::mapLog(1.0f - tone, 800.0f, 16000.0f);
                if (std::fabs(dampHz - lastDampHz_) > 1.0f) {
                    dampL_.setCutoff(dampHz, sr_);
                    dampR_.setCutoff(dampHz, sr_);
                    lastDampHz_ = dampHz;
                }
            }

            const float lfoL = lfo_.process(detail::Lfo::Sine);
            const float lfoR = detail::fastSin01(lfo_.phase() - lfo_.inc_ + spread * 0.5f);

            // Depth swings ± almost the whole manual delay.
            const float swingMs = depth * manualMs * 0.95f;
            const float wetMsL = manualMs + swingMs * lfoL;
            const float wetMsR = manualMs + swingMs * lfoR;
            const float wetSL = detail::clampf(detail::msToSamples(wetMsL, sr_), minD, maxD);
            const float wetSR = detail::clampf(detail::msToSamples(wetMsR, sr_), minD, maxD);

            const float inL = L[i];
            const float inR = R[i];

            const float tapL = dlL_.readHermite(wetSL);
            const float tapR = dlR_.readHermite(wetSR);
            const float fbL = dampL_.process(tapL);
            const float fbR = dampR_.process(tapR);
            dlL_.write(detail::flushDenorm(inL + fb * fbL));
            dlR_.write(detail::flushDenorm(inR + fb * fbR));

            float dL = inL, dR = inR;
            if (thru > 1.0e-4f) {
                dryL_.write(inL);
                dryR_.write(inR);
                const float a = thru;
                dL = inL * (1.0f - a) + dryL_.readHermite(dryS) * a;
                dR = inR * (1.0f - a) + dryR_.readHermite(dryS) * a;
            }

            detail::mixEqualPowerGains(dL, dR, tapL, tapR, mixD, mixW, L[i], R[i]);
            L[i] = detail::safetyClip(L[i]);
            R[i] = detail::safetyClip(R[i]);
        }
    }

private:
    double sr_ = 44100.0;
    float target_[kNumParams] {};
    detail::Smoother sm_[kNumParams];
    detail::DelayLine dlL_, dlR_, dryL_, dryR_;
    detail::OnePoleLP dampL_, dampR_;
    detail::Lfo lfo_;
    float lastDampHz_ = -1.0f;
};

} // namespace fx
} // namespace purezen

#endif
