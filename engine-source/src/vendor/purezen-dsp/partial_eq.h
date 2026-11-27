#ifndef PUREZEN_DSP_PARTIAL_EQ_H
#define PUREZEN_DSP_PARTIAL_EQ_H

// PartialEq — per-partial 3-band EQ (low shelf, mid peak, high shelf).
// Gains ±24 dB (SPEC 6.3; typical use ±15). Frequencies 20–16,000 Hz;
// mid Q 0.5–16.0. Coefficients are computed in set() (control rate);
// process() is adds and muls only, with a bypass fast path. Cheap enough
// for every partial. Original algorithm.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies. Not affiliated with Roland.

#include "detail.h"

namespace purezen {
namespace dsp {

struct PartialEq {
    static constexpr float kMinHz  = 20.0f;
    static constexpr float kMaxHz  = 16000.0f;
    static constexpr float kMinQ   = 0.5f;
    static constexpr float kMaxQ   = 16.0f;
    static constexpr float kMaxDb  = 24.0f; // SPEC 6.3; task typical ±15
    static constexpr float kBypassDb = 0.05f;

    PartialEq() { reset(); }

    void prepare(double sampleRate) {
        sr_ = (float)clampSr(sampleRate);
        nyq_ = 0.48f * sr_;
        set(on_, low_hz_, low_db_, mid_hz_, mid_q_, mid_db_, high_hz_, high_db_);
    }

    void reset() {
        lo_.reset();
        mid_.reset();
        hi_.reset();
    }

    void setOn(bool on) {
        on_ = on;
        recomputeBypass();
    }
    bool on() const { return on_; }
    bool bypassed() const { return bypass_; }

    // Call at control rate (every kCtrl samples). No allocation.
    // Gains in dB, clamped to ±24. Mid Q in 0.5..16. Frequencies in Hz,
    // clamped to 20..16,000 and to 0.48·sr.
    void set(bool on,
             float lowHz,  float lowDb,
             float midHz,  float midQ, float midDb,
             float highHz, float highDb) {
        on_ = on;
        const float sr = sr_ > 0.0f ? sr_ : 44100.0f;
        const float ny = 0.48f * sr;
        const float hi = std::min(kMaxHz, ny);

        low_hz_  = clampf(sanitize(lowHz),  kMinHz, hi);
        mid_hz_  = clampf(sanitize(midHz),  kMinHz, hi);
        high_hz_ = clampf(sanitize(highHz), kMinHz, hi);
        mid_q_   = clampf(sanitize(midQ),   kMinQ,  kMaxQ);
        low_db_  = clampf(sanitize(lowDb),  -kMaxDb, kMaxDb);
        mid_db_  = clampf(sanitize(midDb),  -kMaxDb, kMaxDb);
        high_db_ = clampf(sanitize(highDb), -kMaxDb, kMaxDb);

        // Shelf Q is fixed Butterworth (S = 1 in the RBJ cookbook). Mid uses mid_q_.
        const float shelfQ = 0.70710678f;
        lowOn_  = std::fabs(low_db_)  >= kBypassDb;
        midOn_  = std::fabs(mid_db_)  >= kBypassDb;
        highOn_ = std::fabs(high_db_) >= kBypassDb;

        if (lowOn_)  lo_.set(lowShelf (sr, low_hz_,  shelfQ, low_db_));
        else         lo_.identity();
        if (midOn_)  mid_.set(peak    (sr, mid_hz_,  mid_q_, mid_db_));
        else         mid_.identity();
        if (highOn_) hi_.set(highShelf(sr, high_hz_, shelfQ, high_db_));
        else         hi_.identity();

        recomputeBypass();
    }

    // Convenience: keep current on/off, update gains only (engine matrix → EQ).
    void setGains(float lowDb, float midDb, float highDb) {
        set(on_, low_hz_, lowDb, mid_hz_, mid_q_, midDb, high_hz_, highDb);
    }

    // Copy coefficients (not z-state) from a sibling that was just set()
    // with the same arguments. Use for L/R pairs so sin/pow run once.
    void copyCoeffsFrom(const PartialEq& o) {
        sr_ = o.sr_; nyq_ = o.nyq_;
        on_ = o.on_; bypass_ = o.bypass_;
        lowOn_ = o.lowOn_; midOn_ = o.midOn_; highOn_ = o.highOn_;
        low_hz_ = o.low_hz_; mid_hz_ = o.mid_hz_; high_hz_ = o.high_hz_;
        mid_q_ = o.mid_q_;
        low_db_ = o.low_db_; mid_db_ = o.mid_db_; high_db_ = o.high_db_;
        lo_.c = o.lo_.c;
        mid_.c = o.mid_.c;
        hi_.c = o.hi_.c;
    }

    float process(float x) {
        x = sanitize(x);
        if (bypass_) return x;
        if (lowOn_)  x = lo_.process(x);
        if (midOn_)  x = mid_.process(x);
        if (highOn_) x = hi_.process(x);
        return sanitize(x);
    }

    void processBlock(float* buf, int n) {
        if (!buf || n <= 0) return;
        if (bypass_) return;
        NoDenormalsScope scope;
        for (int i = 0; i < n; ++i) buf[i] = process(buf[i]);
    }

    // Cascade magnitude in dB at hz — for tests and a cheap visualiser.
    // Computed from the current coefficients (no audio). Bypass is 0 dB.
    float magnitudeDb(float hz) const {
        if (bypass_ || !(hz > 0.0f) || !(sr_ > 0.0f)) return 0.0f;
        const float ny = 0.48f * sr_;
        hz = clampf(sanitize(hz), 1.0f, ny);
        float db = 0.0f;
        if (lowOn_)  db += lo_.magDb(hz, sr_);
        if (midOn_)  db += mid_.magDb(hz, sr_);
        if (highOn_) db += hi_.magDb(hz, sr_);
        return db;
    }

    float lowHz()  const { return low_hz_; }
    float midHz()  const { return mid_hz_; }
    float highHz() const { return high_hz_; }
    float lowDb()  const { return low_db_; }
    float midDb()  const { return mid_db_; }
    float highDb() const { return high_db_; }
    float midQ()   const { return mid_q_; }

private:
    void recomputeBypass() {
        bypass_ = !on_ || (!lowOn_ && !midOn_ && !highOn_);
    }

    struct Coefs {
        float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0;
    };
    struct Stage {
        Coefs c;
        float z1 = 0, z2 = 0;
        void reset() { z1 = z2 = 0; }
        void identity() { c = Coefs(); }
        void set(const Coefs& k) { c = k; }
        float process(float x) {
            // Transposed direct form II — same layout as the FX Biquad.
            const float y = c.b0 * x + z1;
            z1 = flushDenorm(c.b1 * x - c.a1 * y + z2);
            z2 = flushDenorm(c.b2 * x - c.a2 * y);
            return y;
        }
        float magDb(float hz, float sr) const {
            const float w  = kTwoPi * hz / sr;
            const float cw = std::cos(w), sw = std::sin(w);
            const float c2 = 2.0f * cw * cw - 1.0f; // cos(2w)
            const float s2 = 2.0f * sw * cw;        // sin(2w)
            const float nr = c.b0 + c.b1 * cw + c.b2 * c2;
            const float ni =        -c.b1 * sw - c.b2 * s2;
            const float dr = 1.0f  + c.a1 * cw + c.a2 * c2;
            const float di =        -c.a1 * sw - c.a2 * s2;
            const float n2 = nr * nr + ni * ni;
            const float d2 = dr * dr + di * di;
            if (!(d2 > 1.0e-30f) || !(n2 > 0.0f)) return 0.0f;
            return 10.0f * std::log10(n2 / d2);
        }
    };

    static void rbjCommon(float sr, float hz, float q,
                          float& c, float& s, float& alpha) {
        hz = clampf(hz, 1.0f, 0.49f * sr);
        q  = std::max(0.025f, q);
        const float w = kTwoPi * hz / sr;
        c = std::cos(w);
        s = std::sin(w);
        alpha = s / (2.0f * q);
    }
    static Coefs normalise(float b0, float b1, float b2,
                           float a0, float a1, float a2) {
        Coefs k;
        const float inv = 1.0f / a0;
        k.b0 = b0 * inv; k.b1 = b1 * inv; k.b2 = b2 * inv;
        k.a1 = a1 * inv; k.a2 = a2 * inv;
        return k;
    }
    // RBJ cookbook, S = 1 shelves and peaking EQ. tan/sin/pow only here.
    static Coefs peak(float sr, float hz, float q, float gainDb) {
        float c, s, alpha;
        rbjCommon(sr, hz, q, c, s, alpha);
        const float A = std::pow(10.0f, gainDb / 40.0f);
        return normalise(1.0f + alpha * A, -2.0f * c, 1.0f - alpha * A,
                         1.0f + alpha / A, -2.0f * c, 1.0f - alpha / A);
    }
    static Coefs lowShelf(float sr, float hz, float q, float gainDb) {
        float c, s, alpha;
        rbjCommon(sr, hz, q, c, s, alpha);
        const float A  = std::pow(10.0f, gainDb / 40.0f);
        const float sa = 2.0f * std::sqrt(A) * alpha;
        return normalise(A * ((A + 1.0f) - (A - 1.0f) * c + sa),
                         2.0f * A * ((A - 1.0f) - (A + 1.0f) * c),
                         A * ((A + 1.0f) - (A - 1.0f) * c - sa),
                         (A + 1.0f) + (A - 1.0f) * c + sa,
                         -2.0f * ((A - 1.0f) + (A + 1.0f) * c),
                         (A + 1.0f) + (A - 1.0f) * c - sa);
    }
    static Coefs highShelf(float sr, float hz, float q, float gainDb) {
        float c, s, alpha;
        rbjCommon(sr, hz, q, c, s, alpha);
        const float A  = std::pow(10.0f, gainDb / 40.0f);
        const float sa = 2.0f * std::sqrt(A) * alpha;
        return normalise(A * ((A + 1.0f) + (A - 1.0f) * c + sa),
                         -2.0f * A * ((A - 1.0f) + (A + 1.0f) * c),
                         A * ((A + 1.0f) + (A - 1.0f) * c - sa),
                         (A + 1.0f) - (A - 1.0f) * c + sa,
                         2.0f * ((A - 1.0f) - (A + 1.0f) * c),
                         (A + 1.0f) - (A - 1.0f) * c - sa);
    }

    float sr_ = 44100.0f, nyq_ = 20000.0f;
    bool  on_ = true, bypass_ = true;
    bool  lowOn_ = false, midOn_ = false, highOn_ = false;
    float low_hz_ = 250.0f, mid_hz_ = 1000.0f, high_hz_ = 4000.0f;
    float mid_q_ = 1.0f;
    float low_db_ = 0, mid_db_ = 0, high_db_ = 0;
    Stage lo_, mid_, hi_;
};

} // namespace dsp
} // namespace purezen

#endif // PUREZEN_DSP_PARTIAL_EQ_H
