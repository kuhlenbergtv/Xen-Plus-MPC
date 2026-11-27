// Tape Echo — stereo delay with wow, flutter, tone and optional ping-pong.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies.

#ifndef PUREZEN_FX_TAPE_ECHO_H
#define PUREZEN_FX_TAPE_ECHO_H

#include "detail/dsp.h"

namespace purezen {
namespace fx {

struct TapeEcho {
    static constexpr const char* kName = "Tape Echo";
    static constexpr int kNumParams = 8;
    enum Param { kTime = 0, kFeedback, kWow, kFlutter, kTone, kMode, kDrive, kMix };
    static constexpr const char* kModeNames[] = {"Mono", "Ping-Pong"};

    static constexpr detail::ParamInfo kTable[kNumParams] = {
        {"Time",     0.45f, detail::ParamInfo::Scale::Log,      8.0f,  800.0f, "ms", nullptr, 0},
        {"Feedback", 0.40f, detail::ParamInfo::Scale::Lin,      0.0f,  95.0f,  "%",  nullptr, 0},
        {"Wow",      0.20f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
        {"Flutter",  0.15f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
        {"Tone",     0.55f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
        {"Mode",     0.00f, detail::ParamInfo::Scale::Discrete, 0.0f,  1.0f,   "",   kModeNames, 2},
        {"Drive",    0.15f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
        {"Mix",      0.40f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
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

    TapeEcho() { setDefaults(); }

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
        wow_.setSampleRate(sr_);
        flutter_.setSampleRate(sr_);
        for (int i = 0; i < kNumParams; ++i) {
            sm_[i].setTime(25.0f, sr_);
            sm_[i].snap(target_[i]);
        }
        reset();
    }

    void reset() {
        dlyL_.reset();
        dlyR_.reset();
        wow_.reset(0.0f);
        flutter_.reset(0.3f);
        lpL_ = lpR_ = 0.0f;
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
        const float shortMax = detail::msToSamples(80.0f, sr_);
        wow_.setRate(0.55f);
        flutter_.setRate(11.0f);

        float timeMs = 0, fbC = 0, wowAmt = 0, flutAmt = 0, drive = 0, dGain = 1;
        float lpC = 0, mixD = 1, mixW = 0;
        bool driveOn = false;

        for (int i = 0; i < n; ++i) {
            const bool refresh = (i == 0) | detail::tickSmoothers(sm_, kNumParams);
            if (refresh) {
                timeMs = detail::physicalValue(kTable[kTime], sm_[kTime].value());
                const float fb = detail::physicalValue(kTable[kFeedback], sm_[kFeedback].value()) * 0.01f;
                fbC = detail::clampf(fb, 0.0f, 0.95f);
                wowAmt = detail::physicalValue(kTable[kWow], sm_[kWow].value()) * 0.01f;
                flutAmt = detail::physicalValue(kTable[kFlutter], sm_[kFlutter].value()) * 0.01f;
                const float tone = detail::physicalValue(kTable[kTone], sm_[kTone].value()) * 0.01f;
                drive = detail::physicalValue(kTable[kDrive], sm_[kDrive].value()) * 0.01f;
                driveOn = (drive > 1.0e-4f);
                dGain = 1.0f + drive * 2.0f;
                const float mix = detail::physicalValue(kTable[kMix], sm_[kMix].value()) * 0.01f;
                const float cutoff = 400.0f + tone * 9000.0f;
                lpC = 1.0f - std::exp(-6.2831853f * cutoff / (float)sr_);
                detail::equalPower(mix, mixD, mixW);
            }

            const float wow = wow_.process(detail::Lfo::Shape::Sine, 0.5f);
            const float flut = flutter_.process(detail::Lfo::Shape::Sine, 0.5f);
            const float mod = 1.0f + wowAmt * 0.012f * wow + flutAmt * 0.004f * flut;

            float delayS = detail::msToSamples(timeMs, sr_) * mod;
            delayS = detail::clampf(delayS, 4.0f, maxD);

            const float dryL = L[i], dryR = R[i];
            // Multi-head tape: a short slap (≤ 80 ms) plus the main Time
            // head. Feedback is taken from the main head only, so the
            // combined wet gain cannot make the loop run away.
            float shortS = delayS * 0.25f;
            shortS = detail::clampf(shortS, 8.0f, std::min(shortMax, maxD));
            const float mainL = dlyL_.readHermite(delayS);
            const float mainR = dlyR_.readHermite(delayS);
            const float slapL = dlyL_.readHermite(shortS);
            const float slapR = dlyR_.readHermite(shortS);

            lpL_ += lpC * (mainL - lpL_);
            lpR_ += lpC * (mainR - lpR_);
            lpL_ = detail::flushDenorm(lpL_);
            lpR_ = detail::flushDenorm(lpR_);
            float fbL = lpL_;
            float fbR = lpR_;

            if (driveOn) {
                fbL = detail::fastTanh(fbL * dGain);
                fbR = detail::fastTanh(fbR * dGain);
            }

            float inL, inR;
            if (mode == 1) {
                inL = dryL + fbC * fbR;
                inR = dryR + fbC * fbL;
            } else {
                inL = dryL + fbC * fbL;
                inR = dryR + fbC * fbR;
            }
            dlyL_.write(detail::sanitize(inL));
            dlyR_.write(detail::sanitize(inR));

            const float wetL = 0.45f * slapL + 0.80f * mainL;
            const float wetR = 0.45f * slapR + 0.80f * mainR;
            detail::mixEqualPowerGains(dryL, dryR, wetL, wetR, mixD, mixW, L[i], R[i]);
        }
    }

private:
    static constexpr float kMaxDelaySec = 2.0f;

    double sr_ = 44100.0;
    float target_[kNumParams] {};
    detail::Smoother sm_[kNumParams];
    detail::DelayLine dlyL_, dlyR_;
    detail::Lfo wow_, flutter_;
    float lpL_ = 0, lpR_ = 0;
};

} // namespace fx
} // namespace purezen

#endif
