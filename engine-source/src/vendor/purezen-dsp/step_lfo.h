#ifndef PUREZEN_DSP_STEP_LFO_H
#define PUREZEN_DSP_STEP_LFO_H

// StepLfo — a 16-step programmable LFO, plus a Chaos generator that does
// not collapse. Original algorithm. SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies. Not affiliated with Roland.

#include "detail.h"

namespace purezen {
namespace dsp {

// Logistic-map chaos. r ≈ 3.99, x0 in (0,1) and not 0.5. A period-2 or
// divergence kicks the state so 64 ticks yield well over 50 distinct values
// (the previous engine collapsed to a 2-cycle — review item 6).
struct ChaosGen {
    void trigger(std::uint32_t seed = 0) {
        // Map the seed into (0,1), staying clear of 0, 1 and 0.5.
        std::uint32_t s = seed ? seed : 0x9E3779B9u;
        s = s * 1664525u + 1013904223u;
        float x = ((s >> 8) & 0xFFFFu) / 65535.0f;
        x = clampf(x, 0.013f, 0.987f);
        if (std::fabs(x - 0.5f) < 0.04f) x = 0.314159265f;
        x_ = x;
        prev_ = 0.0f;
        prev2_ = 1.0f;
        ticks_ = 0;
    }

    // One logistic iteration. Returns -1..1.
    float tick() {
        // r = 3.99: chaotic, numerically kinder than r = 4 (which can hit 0).
        float x = 3.99f * x_ * (1.0f - x_);
        ++ticks_;
        // Kick if we leave the open interval, sit on 0.5, or enter a 2-cycle.
        const bool bad = (x <= 1.0e-5f) || (x >= 1.0f - 1.0e-5f)
                      || (std::fabs(x - 0.5f) < 1.0e-5f)
                      || (std::fabs(x - prev2_) < 1.0e-7f)
                      || (std::fabs(x - x_) < 1.0e-8f)
                      || !std::isfinite(x);
        if (bad) {
            // A deterministic nudge that depends on the tick count so we
            // don't fall back into the same orbit.
            const float nudge = 0.173f + 0.011f * (float)(ticks_ & 31);
            x = wrapPhase(x_ + nudge);
            if (x < 0.02f || x > 0.98f || std::fabs(x - 0.5f) < 0.04f)
                x = 0.314159265f;
        }
        prev2_ = prev_;
        prev_ = x_;
        x_ = x;
        return x_ * 2.0f - 1.0f;
    }

    float value() const { return x_ * 2.0f - 1.0f; }
    float state() const { return x_; }

private:
    float x_ = 0.314159265f;
    float prev_ = 0.0f, prev2_ = 1.0f;
    int   ticks_ = 0;
};

// Interpolation curves 0–36 (37 shapes): hold, linear, exponential-ish,
// charging, delayed, stairs, sine, overshoot, and variants. Polynomials
// only — no per-sample exp().
inline float stepCurve(int curve, float t) {
    t = clampf(t, 0.0f, 1.0f);
    curve = clamp(curve, 0, 36);
    switch (curve) {
        case  0: return 1.0f;                                          // hold (square)
        case  1: return t;                                             // linear
        case  2: return t * t;                                         // ease-in quad
        case  3: { const float u = 1.0f - t; return 1.0f - u * u; }    // ease-out
        case  4: return t * t * t;                                     // ease-in cubic
        case  5: { const float u = 1.0f - t; return 1.0f - u * u * u; }
        case  6: return t * t * (3.0f - 2.0f * t);                     // smoothstep
        case  7: return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f); // smootherstep
        case  8: return t < 0.50f ? 0.0f : 1.0f;                       // delayed half
        case  9: return t < 0.25f ? 0.0f : 1.0f;
        case 10: return t < 0.75f ? 0.0f : 1.0f;
        case 11: { const float u = 1.0f - t; const float uu = u * u; return 1.0f - uu * uu; } // charging
        case 12: { const float tt = t * t; return tt * tt; }           // late charge
        case 13: return t < 0.5f ? (2.0f * t) : 1.0f;                  // early linear, then hold
        case 14: return t < 0.5f ? 0.0f : (2.0f * t - 1.0f);           // hold, then linear
        case 15: { // 2-stair
            if (t < 0.5f) return 0.0f;
            return 1.0f;
        }
        case 16: { // 3-stair
            if (t < 1.0f / 3.0f) return 0.0f;
            if (t < 2.0f / 3.0f) return 0.5f;
            return 1.0f;
        }
        case 17: { // 4-stair
            return (float)((int)(t * 4.0f) >= 4 ? 3 : (int)(t * 4.0f)) / 3.0f;
        }
        case 18: { // sine (Bhaskara on 0..½ cycle)
            return 0.5f - 0.5f * sin01(0.25f + 0.5f * (1.0f - t));
        }
        case 19: return 0.5f - 0.5f * sin01(0.25f + 0.5f * t);         // cosine fall
        case 20: { // S: slow-fast-slow (already smoothstep-ish, tighter)
            const float s = t * t * (3.0f - 2.0f * t);
            return s * s;
        }
        case 21: { // mild overshoot then settle
            const float u = 1.0f - t;
            return 1.0f + 0.18f * u * t * 4.0f - u * u * u;
        }
        case 22: { // undershoot then rise
            return t * t * (1.15f - 0.15f * t) - 0.08f * (1.0f - t) * t * 4.0f;
        }
        case 23: return 1.0f - t;                                      // reverse linear
        case 24: { const float u = 1.0f - t; return u * u; }           // reverse ease
        case 25: return (t < 0.5f) ? (t * 2.0f) : (2.0f - 2.0f * t);  // up-down
        case 26: return (t < 0.5f) ? (1.0f - 2.0f * t) : (2.0f * t - 1.0f); // down-up
        case 27: return clampf(t * 1.4f, 0.0f, 1.0f);                  // fast then clip
        case 28: return clampf(t * 0.7f, 0.0f, 1.0f);                  // never quite arrives
        case 29: return (t * t) * (3.0f - 2.0f * t);                   // smoothstep alias (phase-shifted family)
        case 30: { // pulse: 0, 1, 0
            if (t < 0.15f) return t / 0.15f;
            if (t < 0.85f) return 1.0f;
            return (1.0f - t) / 0.15f;
        }
        case 31: return (t < 0.1f) ? 0.0f : ((t > 0.9f) ? 1.0f : ((t - 0.1f) / 0.8f));
        case 32: return t * t * (2.0f - t);                            // charging variant
        case 33: { const float u = 1.0f - t; return 1.0f - u * u * (2.0f - u); }
        case 34: return 0.5f + 0.5f * (2.0f * t - 1.0f) * (2.0f * t - 1.0f) * (2.0f * t - 1.0f); // cubic around mid
        case 35: return std::fabs(2.0f * t - 1.0f);                    // V
        case 36: return 1.0f - std::fabs(2.0f * t - 1.0f);             // inverted V (tent)
        default: return t;
    }
}

struct StepLfo {
    static constexpr int kMaxSteps = 16;

    StepLfo() { reset(); }

    void prepare(double sampleRate) {
        sr_ = (float)clampSr(sampleRate);
    }

    void reset() {
        phase_ = 0.0f;
        value_ = 0.0f;
        raw_ = 0.0f;
        fade_g_ = 1.0f;
        fade_inc_ = 0.0f;
        smooth_z_ = 0.0f;
        prev_step_ = 0;
        for (int i = 0; i < kMaxSteps; ++i) {
            step_[i] = 0.0f;
            curve_[i] = 0;
        }
        // A default 8-step up-down so a freshly constructed LFO still moves.
        static const float kDef[8] = { -1, -0.5f, 0, 0.5f, 1, 0.5f, 0, -0.5f };
        for (int i = 0; i < 8; ++i) step_[i] = kDef[i];
        length_ = 8;
        chaos_.trigger(1);
    }

    // values[i] in -1..1, length 1..16. curves may be null (all holds).
    void setSteps(const float* values, int length, const int* curves = nullptr) {
        length_ = clamp(length, 1, kMaxSteps);
        for (int i = 0; i < length_; ++i) {
            step_[i] = clampf(values ? sanitize(values[i]) : 0.0f, -1.0f, 1.0f);
            curve_[i] = curves ? clamp(curves[i], 0, 36) : 0;
        }
    }

    void setStep(int i, float value, int curve = 0) {
        if (i < 0 || i >= kMaxSteps) return;
        step_[i] = clampf(sanitize(value), -1.0f, 1.0f);
        curve_[i] = clamp(curve, 0, 36);
    }
    void setLength(int n) { length_ = clamp(n, 1, kMaxSteps); }

    int   length() const { return length_; }
    float stepValue(int i) const {
        return (i >= 0 && i < length_) ? step_[i] : 0.0f;
    }
    int stepCurveAt(int i) const {
        return (i >= 0 && i < length_) ? curve_[i] : 0;
    }

    void setRateHz(float hz) {
        hz_ = clampf(sanitize(hz), 0.0f, 40.0f);
    }
    // 0..1023 rate, optional tempo sync. Uses the same mapping as engine.h.
    void setRate(float r0123, bool sync, float bpm = 120.0f) {
        hz_ = lfoHz(r0123, sync, bpm);
    }
    float rateHz() const { return hz_; }

    // Smoothing 0..1 on top of the per-step curve. 0 = follow the curve
    // exactly; 1 ≈ a half-step time-constant. smoothCurve picks the one-pole
    // shape (0 = linear-ish short, 1 = heavier). Kept as an amount only in
    // practice — the curve argument is reserved and currently scales the TC.
    void setSmooth(float amount01, int /*smoothCurve*/ = 0) {
        smooth_ = clampf(sanitize(amount01), 0.0f, 1.0f);
    }
    float smooth() const { return smooth_; }

    // Fade-in time, 0..1023 via envSec (or setFadeSec). Starts at trigger().
    void setFade(float t0123) { fade_sec_ = envSec(t0123); }
    void setFadeSec(float sec) { fade_sec_ = clampf(sanitize(sec), 0.0f, 16.0f); }
    float fadeSec() const { return fade_sec_; }

    // Offset added after fade, input -100..100 or -1..1 (values with |x|>1
    // are treated as the -100..100 range and divided by 100).
    void setOffset(float off) {
        float o = sanitize(off);
        if (std::fabs(o) > 1.0f) o *= 0.01f;
        offset_ = clampf(o, -1.0f, 1.0f);
    }
    float offset() const { return offset_; }

    void setKeyTrigger(bool on) { keytrig_ = on; }
    bool keyTrigger() const { return keytrig_; }

    // Key-on. Restarts phase if key-trigger is on, always restarts the fade,
    // and re-seeds chaos from the given seed (0 keeps the current orbit).
    void trigger(std::uint32_t seed = 0) {
        if (keytrig_) {
            phase_ = 0.0f;
            prev_step_ = 0;
            smooth_z_ = step_[0];
        }
        if (fade_sec_ > 1.0e-5f && sr_ > 0.0f) {
            fade_g_ = 0.0f;
            fade_inc_ = 1.0f / (fade_sec_ * sr_);
        } else {
            fade_g_ = 1.0f;
            fade_inc_ = 0.0f;
        }
        if (seed) chaos_.trigger(seed);
    }

    // Unit-interval phase, for random-trigger and hard sync.
    void setPhase(float p01) {
        phase_ = wrapPhase(sanitize(p01));
        prev_step_ = 0;
    }

    // Advance one sample (or, via tickN, a control-rate group).
    float tick() {
        const float sr = sr_ > 0.0f ? sr_ : 44100.0f;
        const float dt = hz_ / sr;
        const float prev = phase_;
        phase_ = wrapPhase(phase_ + dt);
        const bool wrap = phase_ < prev;

        const int len = std::max(1, length_);
        float idxF = phase_ * (float)len;
        int idx = (int)idxF;
        if (idx >= len) idx = 0;
        if (idx < 0) idx = 0;
        const float frac = idxF - (float)(int)idxF;
        const int prevIdx = (idx == 0) ? (len - 1) : (idx - 1);
        const float a = step_[prevIdx];
        const float b = step_[idx];
        const float c = stepCurve(curve_[idx], frac);
        raw_ = a + (b - a) * c;

        // Additional one-pole smoothing. Coeff from amount, computed with
        // a cheap approximation of 1-exp(-x) ≈ x/(1+x) so we stay transcendental-free.
        if (smooth_ > 1.0e-5f) {
            const float stepsPerSec = hz_ * (float)len;
            // At smooth=1, TC is half a step; at 0, snap.
            const float tc = (0.5f * smooth_) / std::max(0.1f, stepsPerSec);
            const float x = 1.0f / std::max(1.0f, tc * sr);
            const float coeff = x / (1.0f + x);
            smooth_z_ += coeff * (raw_ - smooth_z_);
            smooth_z_ = flushDenorm(smooth_z_);
            raw_ = smooth_z_;
        } else {
            smooth_z_ = raw_;
        }

        if (fade_inc_ > 0.0f && fade_g_ < 1.0f) {
            fade_g_ += fade_inc_;
            if (fade_g_ >= 1.0f) {
                fade_g_ = 1.0f;
                fade_inc_ = 0.0f;
            }
        }

        if (wrap) chaos_.tick();

        value_ = sanitize(raw_ * fade_g_ + offset_);
        return value_;
    }

    float tickN(int n) {
        if (n <= 0) return value_;
        for (int i = 0; i < n; ++i) tick();
        return value_;
    }

    float value() const { return value_; }
    float phase() const { return phase_; }
    int   currentStep() const {
        int idx = (int)(phase_ * (float)std::max(1, length_));
        if (idx >= length_) idx = 0;
        return idx < 0 ? 0 : idx;
    }

    ChaosGen& chaos() { return chaos_; }
    const ChaosGen& chaos() const { return chaos_; }
    // Convenience: current chaos value, advanced on each cycle wrap of this LFO.
    float chaosValue() const { return chaos_.value(); }

private:
    float sr_ = 44100.0f;
    float hz_ = 1.0f;
    float phase_ = 0.0f;
    float value_ = 0.0f, raw_ = 0.0f;
    float fade_g_ = 1.0f, fade_inc_ = 0.0f, fade_sec_ = 0.0f;
    float offset_ = 0.0f;
    float smooth_ = 0.0f, smooth_z_ = 0.0f;
    bool  keytrig_ = true;
    int   length_ = 8;
    int   prev_step_ = 0;
    float step_[kMaxSteps] {};
    int   curve_[kMaxSteps] {};
    ChaosGen chaos_;
};

} // namespace dsp
} // namespace purezen

#endif // PUREZEN_DSP_STEP_LFO_H
