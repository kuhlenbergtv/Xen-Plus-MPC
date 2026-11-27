#ifndef PUREZEN_DSP_MULTISAW_H
#define PUREZEN_DSP_MULTISAW_H

// MultiSaw — a stack of 3–9 (default 7) bandlimited detuned saws, plus
// bandlimited Tri 2 / Tri 3 / Sine 2 variants. Original algorithm and
// original names. SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies. Not affiliated with Roland.

#include "detail.h"

namespace purezen {
namespace dsp {

struct MultiSaw {
    static constexpr int kMin = 3;
    static constexpr int kMax = 9;
    static constexpr int kDefault = 7;

    enum Wave : int { kSaw = 0, kTri2 = 1, kTri3 = 2, kSine2 = 3 };
    enum Quality : int { kFull = 0, kEco = 1 };

    MultiSaw() { reset(); }

    void prepare(double sampleRate) {
        sr_ = (float)clampSr(sampleRate);
        nyq_ = 0.48f * sr_;
        recomputeDt();
    }

    void reset() {
        for (int i = 0; i < kMax; ++i) {
            phase_[i] = 0.0f;
            dt_[i] = 0.0f;
            integ_[i] = 0.0f;
        }
        // Keep count / detune / mix / freq; just clear audio state.
    }

    // Seeded free-running phases at note-on. Each oscillator gets a distinct
    // phase in [0,1) so a zero-detune stack does not cancel itself.
    void noteOn(std::uint32_t seed) {
        std::uint32_t s = seed ? seed : 0xA341u;
        for (int i = 0; i < kMax; ++i) {
            s = s * 1664525u + 1013904223u;
            phase_[i] = (float)(s >> 8) * (1.0f / 16777216.0f);
            integ_[i] = 0.0f;
        }
        recomputeDt();
    }

    void setCount(int n) {
        n = clamp(n, 1, kMax);
        if (n != count_) {
            count_ = n;
            recomputeDt();
        }
    }
    int count() const { return count_; }

    // Detune 0..127 (same units as PartialParams::ssaw_det). Mix 0..1
    // (0 = centre-heavy, 1 = sides-heavy). Both applied at control rate.
    void setDetune(float d0127) {
        detune_ = clampf(sanitize(d0127), 0.0f, 127.0f);
        recomputeDt();
    }
    void setMix(float mix01) {
        mix_ = clampf(sanitize(mix01), 0.0f, 1.0f);
        recomputeDt();
    }
    void setFreq(float hz) {
        freq_ = clampf(sanitize(hz), 1.0f, nyq_ > 0.f ? nyq_ : 20000.f);
        recomputeDt();
    }
    void setWave(int wave) {
        wave_ = (Wave)clamp(wave, 0, 3);
    }
    void setQuality(Quality q) { quality_ = q; }
    void setInvert(bool inv) { invert_ = inv; }

    float detune() const { return detune_; }
    float mix() const { return mix_; }
    float freq() const { return freq_; }
    int   wave() const { return (int)wave_; }
    Quality quality() const { return quality_; }

    float tick() {
        float acc;
        switch (wave_) {
            case kTri2:  acc = (quality_ == kFull) ? tickTri2Full_() : tickTri2Eco_(); break;
            case kTri3:  acc = (quality_ == kFull) ? tickTri3Full_() : tickTri3Eco_(); break;
            case kSine2: acc = tickSine2_(); break;
            case kSaw:
            default:     acc = (quality_ == kFull) ? tickSawFull_() : tickSawEco_(); break;
        }
        if (invert_) acc = -acc;
        return sanitize(flushDenorm(acc));
    }

    void render(float* out, int n) {
        if (!out || n <= 0) return;
        NoDenormalsScope scope;
        for (int i = 0; i < n; ++i) out[i] = tick();
    }

    // A single PolyBLEP saw at the same frequency, for CPU / aliasing baselines.
    // Independent of the stack; uses phase_[0] only if you want — this is a
    // free function-style helper kept here so tests share the same polyblep.
    static float tickSingleSaw(float& phase, float freq, float sr, bool blep) {
        const float dt = clampf(freq / sr, 1.0e-6f, 0.49f);
        phase += dt;
        if (phase >= 1.0f) phase -= 1.0f;
        if (phase < 0.0f) phase += 1.0f;
        float s = 2.0f * phase - 1.0f;
        if (blep) s -= polyblep(phase, dt);
        return s;
    }

private:
    void recomputeDt() {
        const float sr = sr_ > 0.0f ? sr_ : 44100.0f;
        const float ny = 0.48f * sr;
        // Detune curve: slow at first, then opens up. At 127 the outer pair
        // is about ±50 cents — a musical stack, not a chorus-wide smear.
        const float x = detune_ / 127.0f;
        const float span = (0.35f * x + 0.65f * x * x) * 50.0f; // cents

        const int n = count_;
        const int pairs = (n - 1) / 2;
        const bool extra = ((n - 1) & 1) != 0; // even count: one unpaired side

        ratio_[0] = 1.0f;
        // Pair spacing, slightly asymmetric so the stack doesn't sound "digital".
        static const float kPair[4] = { 0.22f, 0.51f, 1.00f, 1.38f };
        static const float kAsym[4] = { 1.018f, 0.987f, 1.011f, 0.993f };
        int idx = 1;
        for (int p = 0; p < pairs; ++p) {
            const float c = span * kPair[clamp(p, 0, 3)];
            ratio_[idx++] = centsToRatio( c * kAsym[p]);
            ratio_[idx++] = centsToRatio(-c);
        }
        if (extra && idx < n) {
            ratio_[idx++] = centsToRatio(span * 0.73f * 1.03f);
        }
        for (int i = 0; i < n; ++i) {
            const float f = clampf(freq_ * ratio_[i], 1.0f, ny);
            dt_[i] = clampf(f / sr, 1.0e-6f, 0.49f);
            dt2_[i] = clampf(dt_[i] + dt_[i], 1.0e-6f, 0.49f);
            // Flags use the unclamped oscillator frequency so the tick
            // paths match the previous per-sample nyquist checks exactly.
            const float fRaw = freq_ * ratio_[i];
            over1_[i] = (fRaw >= ny);
            over2_[i] = (2.0f * fRaw >= ny);
            under3_[i] = (3.0f * fRaw < ny);
        }

        // Mix curve: 0 = centre loud, sides quiet; 1 = sides take over.
        // Gains are then normalised so a unity saw stays near ±1.
        const float m = mix_;
        const float centre = 1.0f - 0.55f * m;
        const float side   = 0.18f + 0.92f * m;
        gain_[0] = centre;
        for (int i = 1; i < n; ++i) gain_[i] = side;
        float sum = 0.0f;
        for (int i = 0; i < n; ++i) sum += gain_[i] * gain_[i];
        const float norm = (sum > 1.0e-8f) ? 1.0f / std::sqrt(sum) : 1.0f;
        for (int i = 0; i < n; ++i) gain_[i] *= norm;
    }

    float sr_ = 44100.0f, nyq_ = 20000.0f;
    float freq_ = 440.0f;
    float detune_ = 16.0f;
    float mix_ = 0.55f;
    int   count_ = kDefault;
    Wave  wave_ = kSaw;
    Quality quality_ = kFull;
    bool  invert_ = false;

    static inline float stepPhase_(float& phase, float dt) {
        float p = phase + dt;
        if (p >= 1.0f) p -= 1.0f;
        if (p < 0.0f) p += 1.0f;
        phase = p;
        return p;
    }

    float tickSawFull_() {
        const int n = count_;
        float acc = 0.0f;
        for (int i = 0; i < n; ++i) {
            const float p = stepPhase_(phase_[i], dt_[i]);
            acc += (2.0f * p - 1.0f - polyblep(p, dt_[i])) * gain_[i];
        }
        return acc;
    }
    float tickSawEco_() {
        const int n = count_;
        float acc = 0.0f;
        for (int i = 0; i < n; ++i) {
            const float p = stepPhase_(phase_[i], dt_[i]);
            acc += (2.0f * p - 1.0f) * gain_[i];
        }
        return acc;
    }
    float tickTri2Full_() {
        const int n = count_;
        float acc = 0.0f;
        for (int i = 0; i < n; ++i) {
            const float p = stepPhase_(phase_[i], dt_[i]);
            float s;
            if (over2_[i]) {
                s = over1_[i] ? 0.0f : sin01Wrapped(p);
            } else {
                const float p2 = wrapPhase(p + p);
                const float dt2 = dt2_[i];
                float sq = (p2 < 0.5f) ? 1.0f : -1.0f;
                sq += polyblep(p2, dt2);
                sq -= polyblep(wrapPhase(p2 - 0.5f), dt2);
                integ_[i] += 4.0f * dt2 * (sq - integ_[i] * 0.15f);
                integ_[i] = clampf(flushDenorm(integ_[i]), -1.2f, 1.2f);
                s = integ_[i];
            }
            acc += s * gain_[i];
        }
        return acc;
    }
    float tickTri2Eco_() {
        const int n = count_;
        float acc = 0.0f;
        for (int i = 0; i < n; ++i) {
            const float p = stepPhase_(phase_[i], dt_[i]);
            float s;
            if (over2_[i]) {
                s = over1_[i] ? 0.0f : sin01Wrapped(p);
            } else {
                const float t = (p < 0.5f) ? (4.0f * p - 1.0f) : (3.0f - 4.0f * p);
                s = 2.0f * std::fabs(t) - 1.0f;
            }
            acc += s * gain_[i];
        }
        return acc;
    }
    float tickTri3Full_() {
        const int n = count_;
        float acc = 0.0f;
        for (int i = 0; i < n; ++i) {
            const float p = stepPhase_(phase_[i], dt_[i]);
            const float dt = dt_[i];
            float sq = (p < 0.5f) ? 1.0f : -1.0f;
            sq += polyblep(p, dt);
            sq -= polyblep(wrapPhase(p - 0.5f), dt);
            integ_[i] += 4.0f * dt * (sq - integ_[i] * 0.15f);
            integ_[i] = clampf(flushDenorm(integ_[i]), -1.2f, 1.2f);
            float s = integ_[i];
            if (under3_[i])
                s += 0.30f * sin01Wrapped(wrapPhase(p * 3.0f));
            acc += s * gain_[i];
        }
        return acc;
    }
    float tickTri3Eco_() {
        const int n = count_;
        float acc = 0.0f;
        for (int i = 0; i < n; ++i) {
            const float p = stepPhase_(phase_[i], dt_[i]);
            const float t = (p < 0.5f) ? (4.0f * p - 1.0f) : (3.0f - 4.0f * p);
            acc += (t + 0.30f * sin01Wrapped(wrapPhase(p * 3.0f))) * gain_[i];
        }
        return acc;
    }
    float tickSine2_() {
        const int n = count_;
        float acc = 0.0f;
        for (int i = 0; i < n; ++i) {
            const float p = stepPhase_(phase_[i], dt_[i]);
            float s = 0.0f;
            if (!over1_[i]) {
                s = sin01Wrapped(p);
                if (!over2_[i]) s += 0.35f * sin01Wrapped(wrapPhase(p + p));
            }
            acc += s * gain_[i];
        }
        return acc;
    }

    float phase_[kMax] {};
    float dt_[kMax] {};
    float dt2_[kMax] {};
    float ratio_[kMax] {};
    float gain_[kMax] {};
    float integ_[kMax] {};
    bool  over1_[kMax] {};
    bool  over2_[kMax] {};
    bool  under3_[kMax] {};
};

} // namespace dsp
} // namespace purezen

#endif // PUREZEN_DSP_MULTISAW_H
