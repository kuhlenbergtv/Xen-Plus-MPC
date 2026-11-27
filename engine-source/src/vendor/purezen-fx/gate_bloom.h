// Gate Bloom — gated reverb bloom: a short FDN whose output is opened
// by a threshold, held, then shut. Type picks Gate, Bloom, or Spray.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies.

#ifndef PUREZEN_FX_GATE_BLOOM_H
#define PUREZEN_FX_GATE_BLOOM_H

#include "detail/dsp.h"

namespace purezen {
namespace fx {

struct GateBloom {
    static constexpr const char* kName = "Gate Bloom";
    static constexpr int kNumParams = 8;
    enum Param { kType = 0, kTime, kPredelay, kThreshold, kHold, kSize, kTone, kMix };
    static constexpr const char* kTypeNames[] = {"Gate", "Bloom", "Spray"};

    static constexpr detail::ParamInfo kTable[kNumParams] = {
        {"Type",      0.00f, detail::ParamInfo::Scale::Discrete, 0.0f,  2.0f,   "",   kTypeNames, 3},
        {"Time",      0.40f, detail::ParamInfo::Scale::Log,      0.08f, 1.80f,  "s",  nullptr, 0},
        {"Predelay",  0.10f, detail::ParamInfo::Scale::Lin,      0.0f,  80.0f,  "ms", nullptr, 0},
        {"Threshold", 0.35f, detail::ParamInfo::Scale::Lin,      -60.0f,0.0f,   "dB", nullptr, 0},
        {"Hold",      0.40f, detail::ParamInfo::Scale::Log,      10.0f, 400.0f, "ms", nullptr, 0},
        {"Size",      0.50f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
        {"Tone",      0.55f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
        {"Mix",       0.35f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f, "%",  nullptr, 0},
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

    GateBloom() { setDefaults(); }

    void setDefaults() {
        for (int i = 0; i < kNumParams; ++i) {
            target_[i] = kTable[i].defaultNorm;
            sm_[i].snap(target_[i]);
        }
    }

    void prepare(double sampleRate, int maxBlock) {
        sr_ = detail::clampSr(sampleRate);
        (void)maxBlock;
        pre_.prepare(detail::designSamples(0.10f, 32));
        for (int i = 0; i < kLines; ++i) {
            line_[i].prepare(detail::designSamples(kMaxLineSec, 32));
        }
        for (int i = 0; i < kNumParams; ++i) {
            sm_[i].setTime(20.0f, sr_);
            sm_[i].snap(target_[i]);
        }
        reset();
    }

    void reset() {
        pre_.reset();
        for (int i = 0; i < kLines; ++i) {
            line_[i].reset();
            lp_[i] = 0.0f;
        }
        env_ = 0.0f;
        gate_ = 0.0f;
        holdS_ = 0;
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

        const int type = detail::mapDiscrete(target_[kType], 3);
        const float maxPre = (float)pre_.maxDelay() - 2.0f;
        const float maxLine = (float)line_[0].maxDelay() - 4.0f;

        // Base loop times (ms) at Size=50%, scaled by size and sample rate.
        const float baseMs[kLines] = { 17.3f, 22.1f, 29.7f, 37.1f };
        const float envC = detail::onePoleCoeff(3.0f, sr_);
        const float atkMs = (type == 0) ? 2.0f : (type == 1) ? 6.0f : 10.0f;
        const float relMs = (type == 0) ? 12.0f : (type == 1) ? 40.0f : 80.0f;
        const float atkC = detail::onePoleCoeff(atkMs, sr_);
        const float relC = detail::onePoleCoeff(relMs, sr_);

        float timeS = 0, preS = 1, threshDb = 0, holdSamp = 0, scale = 1;
        float lpC = 0, mixD = 1, mixW = 0, dly[kLines], fbc[kLines];

        for (int i = 0; i < n; ++i) {
            const bool refresh = (i == 0) | detail::tickSmoothers(sm_, kNumParams);
            if (refresh) {
                timeS = detail::physicalValue(kTable[kTime], sm_[kTime].value());
                const float preMs = detail::physicalValue(kTable[kPredelay], sm_[kPredelay].value());
                threshDb = detail::physicalValue(kTable[kThreshold], sm_[kThreshold].value());
                const float holdMs = detail::physicalValue(kTable[kHold], sm_[kHold].value());
                const float size = detail::physicalValue(kTable[kSize], sm_[kSize].value()) * 0.01f;
                const float tone = detail::physicalValue(kTable[kTone], sm_[kTone].value()) * 0.01f;
                const float mix = detail::physicalValue(kTable[kMix], sm_[kMix].value()) * 0.01f;
                holdSamp = detail::msToSamples(holdMs, sr_);
                preS = detail::clampf(detail::msToSamples(preMs, sr_), 1.0f, maxPre);
                scale = 0.55f + size * 0.90f;
                const float cutoff = 800.0f + tone * 10000.0f;
                lpC = 1.0f - std::exp(-6.2831853f * cutoff / (float)sr_);
                detail::equalPower(mix, mixD, mixW);
                for (int k = 0; k < kLines; ++k) {
                    dly[k] = detail::clampf(detail::msToSamples(baseMs[k] * scale, sr_), 8.0f, maxLine);
                    const float fb = std::pow(0.001f, dly[k] / (timeS * (float)sr_ + 1.0f));
                    fbc[k] = detail::clampf(fb, 0.0f, 0.97f);
                }
            }

            const float dryL = L[i], dryR = R[i];
            const float det = std::max(std::fabs(dryL), std::fabs(dryR));
            const float detDb = detail::gainToDb(det, -120.0f);

            // Follow slightly so we don't chatter.
            env_ += envC * (detDb - env_);
            env_ = detail::flushDenorm(env_);

            if (env_ >= threshDb) holdS_ = (int)holdSamp;
            const float targetG = (holdS_ > 0) ? 1.0f : 0.0f;
            if (holdS_ > 0) --holdS_;

            // Gate closes faster than it opens; Bloom/Spray are softer.
            const float gC = (targetG > gate_) ? atkC : relC;
            gate_ += gC * (targetG - gate_);
            gate_ = detail::flushDenorm(detail::clampf(gate_, 0.0f, 1.0f));

            pre_.write(0.5f * (dryL + dryR));
            float inj = pre_.readHermite(preS);
            if (type == 1) inj = detail::fastTanh(inj * 1.4f);
            if (type == 2) inj = detail::fastTanh(inj * 1.8f) * 0.85f;

            float y[kLines];
            for (int k = 0; k < kLines; ++k) {
                float s = line_[k].readHermite(dly[k]);
                lp_[k] += lpC * (s - lp_[k]);
                lp_[k] = detail::flushDenorm(lp_[k]);
                y[k] = lp_[k];
                line_[k].write(detail::sanitize(inj * 0.25f + fbc[k] * y[k]));
            }
            // 4-point Hadamard on the reads for diffusion.
            const float a = y[0] + y[1];
            const float b = y[2] + y[3];
            const float c = y[0] - y[1];
            const float d = y[2] - y[3];
            float wetL = 0.5f * (a + c);
            float wetR = 0.5f * (b + d);
            if (type == 2) {
                wetL = 0.5f * (a + d);
                wetR = 0.5f * (b + c);
            }
            wetL *= gate_;
            wetR *= gate_;

            detail::mixEqualPowerGains(dryL, dryR, wetL, wetR, mixD, mixW, L[i], R[i]);
        }
    }

private:
    static constexpr int kLines = 4;
    static constexpr float kMaxLineSec = 0.12f;

    double sr_ = 44100.0;
    float target_[kNumParams] {};
    detail::Smoother sm_[kNumParams];
    detail::DelayLine pre_;
    detail::DelayLine line_[kLines];
    float lp_[kLines] {};
    float env_ = 0, gate_ = 0;
    int holdS_ = 0;
};

} // namespace fx
} // namespace purezen

#endif
