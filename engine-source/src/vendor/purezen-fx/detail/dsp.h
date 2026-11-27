// detail/dsp.h — shared DSP primitives for Pure Zen effects.
// Header-only, C++17, allocation-free on the audio thread.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies. Original code; not affiliated with Roland.

#ifndef PUREZEN_FX_DETAIL_DSP_H
#define PUREZEN_FX_DETAIL_DSP_H

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

#if defined(__SSE__) || defined(__x86_64__) || defined(_M_X64) || defined(__i386__)
#  include <xmmintrin.h>
#  if defined(PUREZEN_HAS_PMMINTRIN) || defined(__SSE3__) || defined(__SSE2__)
#    include <pmmintrin.h>
#  endif
#endif

namespace purezen {
namespace fx {
namespace detail {

// ---------------------------------------------------------------------------
// Constants and scalar helpers
// ---------------------------------------------------------------------------
constexpr float kPi     = 3.14159265358979323846f;
constexpr float kTwoPi  = 6.28318530717958647692f;
constexpr float kHalfPi = 1.57079632679489661923f;
constexpr float kSqrt2  = 1.41421356237309504880f;
constexpr float kInvSqrt2 = 0.70710678118654752440f;
constexpr double kMaxSampleRate = 192000.0;
constexpr double kMinSampleRate = 8000.0;

template <typename T>
constexpr T clamp(T v, T lo, T hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}
template <typename T>
constexpr T lerp(T a, T b, T t) {
    return a + (b - a) * t;
}
template <typename T>
constexpr T sq(T v) { return v * v; }

inline float clampf(float v, float lo, float hi) { return clamp(v, lo, hi); }

inline float mapLin(float n, float lo, float hi) {
    return lo + (hi - lo) * clampf(n, 0.0f, 1.0f);
}
inline float mapLog(float n, float lo, float hi) {
    n = clampf(n, 0.0f, 1.0f);
    lo = (lo <= 1.0e-12f) ? 1.0e-12f : lo;
    hi = (hi <= lo) ? lo * 1.0001f : hi;
    return lo * std::pow(hi / lo, n);
}
// 0 → lo, 0.5 → 0, 1 → hi  (lo typically negative)
inline float mapBipolar(float n, float lo, float hi) {
    n = clampf(n, 0.0f, 1.0f);
    if (n < 0.5f) return lo * (1.0f - 2.0f * n);
    return hi * (2.0f * n - 1.0f);
}
inline int mapDiscrete(float n, int count) {
    if (count <= 1) return 0;
    int i = (int)std::floor(clampf(n, 0.0f, 1.0f) * (float)count);
    return (i >= count) ? (count - 1) : (i < 0 ? 0 : i);
}

inline float dbToGain(float db) { return std::pow(10.0f, db * 0.05f); }
inline float gainToDb(float gain, float floorDb = -120.0f) {
    return gain > 1.0e-8f ? 20.0f * std::log10(gain) : floorDb;
}

inline float msToSamples(float ms, double sr) { return ms * 0.001f * (float)sr; }

inline float onePoleCoeff(float ms, double sr) {
    if (ms <= 0.0f) return 1.0f;
    const float n = ms * 0.001f * (float)sr;
    return n <= 1.0f ? 1.0f : (1.0f - std::exp(-1.0f / n));
}

inline float flushDenorm(float x) {
    return (std::fabs(x) < 1.0e-20f) ? 0.0f : x;
}
inline float sanitize(float x) { return std::isfinite(x) ? x : 0.0f; }

inline double clampSr(double sr) {
    if (!(sr > 0.0) || !std::isfinite(sr)) return 44100.0;
    return clamp(sr, kMinSampleRate, kMaxSampleRate);
}

// Buffer length for a maximum time at the design sample rate (192 kHz),
// plus a margin for interpolation and modulation.
inline int designSamples(float maxSeconds, int margin = 32) {
    const int n = (int)std::ceil((double)maxSeconds * kMaxSampleRate) + margin;
    return n < 16 ? 16 : n;
}

inline int nextPow2(int n) {
    int s = 16;
    while (s < n) {
        if (s >= (1 << 24)) return s;
        s <<= 1;
    }
    return s;
}

// Fast tanh (Padé), |err| ~ 1e-3 in [-3,3], clamps to ±1.
inline float fastTanh(float x) {
    if (x > 4.97f) return 1.0f;
    if (x < -4.97f) return -1.0f;
    const float x2 = x * x;
    const float a = x * (135135.0f + x2 * (17325.0f + x2 * (378.0f + x2)));
    const float b = 135135.0f + x2 * (62370.0f + x2 * (3150.0f + x2 * 28.0f));
    return a / b;
}
inline float softClip(float x) {
    if (x >= 1.5f) return 1.0f;
    if (x <= -1.5f) return -1.0f;
    return x - (4.0f / 27.0f) * x * x * x;
}
// Hard ceiling at -0.3 dBFS. Already-safe samples are unchanged.
inline float safetyClip(float x) {
    constexpr float kCeil = 0.966f; // 10^(-0.3/20)
    return clampf(x, -kCeil, kCeil);
}
// Bounded wavefolder, period-4 triangle.
inline float waveFold(float x) {
    // Map into a triangle over [-1, 1].
    x = x + 1.0f;
    x = x - 4.0f * std::floor(x * 0.25f);
    if (x < 0.0f) x += 4.0f;
    if (x < 2.0f) return x - 1.0f;
    return 3.0f - x;
}

inline float wrap01(float p) {
    return p - std::floor(p);
}

// Parabolic sine for LFO, phase in [0,1). ~1% THD, fine for modulation.
inline float fastSin01(float phase) {
    float x = 1.0f - 2.0f * wrap01(phase);
    return 4.0f * x * (1.0f - std::fabs(x));
}

inline float sineHz(float phase /*0..1*/) {
    return std::sin(kTwoPi * wrap01(phase));
}

inline void equalPower(float mix, float& dry, float& wet) {
    mix = clampf(mix, 0.0f, 1.0f);
    const float t = mix * kHalfPi;
    dry = std::cos(t);
    wet = std::sin(t);
}

// ---------------------------------------------------------------------------
// Denormal flush (FTZ/DAZ) — RAII, cheap, restores previous mode.
// ---------------------------------------------------------------------------
struct NoDenormalsScope {
#if defined(__SSE__) || defined(__x86_64__) || defined(_M_X64) || defined(__i386__)
    unsigned old_;
    NoDenormalsScope() noexcept {
        old_ = _mm_getcsr();
        _mm_setcsr(old_ | 0x8040u); // FZ | DAZ
    }
    ~NoDenormalsScope() noexcept { _mm_setcsr(old_); }
#elif defined(__aarch64__)
    std::uint64_t old_;
    NoDenormalsScope() noexcept {
        std::uint64_t x;
        __asm__ __volatile__("mrs %0, fpcr" : "=r"(x));
        old_ = x;
        x |= (1ull << 24); // FZ
        x |= (1ull << 19); // FZ16
        __asm__ __volatile__("msr fpcr, %0" ::"r"(x));
    }
    ~NoDenormalsScope() noexcept {
        __asm__ __volatile__("msr fpcr, %0" ::"r"(old_));
    }
#elif defined(__ARM_NEON) || (defined(__arm__) && defined(__VFP_FP__))
    std::uint32_t old_;
    NoDenormalsScope() noexcept {
        std::uint32_t x;
        __asm__ __volatile__("vmrs %0, fpscr" : "=r"(x));
        old_ = x;
        x |= (1u << 24);
        __asm__ __volatile__("vmsr fpscr, %0" ::"r"(x));
    }
    ~NoDenormalsScope() noexcept {
        __asm__ __volatile__("vmsr fpscr, %0" ::"r"(old_));
    }
#else
    NoDenormalsScope() noexcept = default;
    ~NoDenormalsScope() noexcept = default;
#endif
    NoDenormalsScope(const NoDenormalsScope&) = delete;
    NoDenormalsScope& operator=(const NoDenormalsScope&) = delete;
};

// ---------------------------------------------------------------------------
// One-pole smoother (15 ms default). Snap when close to avoid denormals.
// ---------------------------------------------------------------------------
struct Smoother {
    void setTime(float ms, double sr) { coeff_ = onePoleCoeff(ms, sr); }
    void setTarget(float t) { target_ = t; }
    void snap(float v) { value_ = target_ = v; }
    float process() {
        value_ += coeff_ * (target_ - value_);
        if (std::fabs(target_ - value_) < 1.0e-7f) value_ = target_;
        return value_;
    }
    float process(int n) {
        // Advance n samples in closed form: v' = t + (v-t)*(1-c)^n
        if (n <= 0) return value_;
        if (n == 1) return process();
        const float a = std::pow(1.0f - coeff_, (float)n);
        value_ = target_ + (value_ - target_) * a;
        if (std::fabs(target_ - value_) < 1.0e-7f) value_ = target_;
        return value_;
    }
    float value() const { return value_; }
    float target() const { return target_; }
    bool isSmoothing() const { return value_ != target_; }

    float value_ = 0.0f, target_ = 0.0f, coeff_ = 1.0f;
};

// ---------------------------------------------------------------------------
// Delay line — allocate in prepare() only. Power-of-two wrap.
// ---------------------------------------------------------------------------
struct DelayLine {
    void prepare(int maxDelaySamples) {
        const int need = maxDelaySamples + 8;
        const int size = nextPow2(need);
        buf_.assign((std::size_t)size, 0.0f);
        mask_ = size - 1;
        maxDelay_ = maxDelaySamples;
        w_ = 0;
        ap_ = 0.0f;
    }
    int maxDelay() const { return maxDelay_; }
    bool isPrepared() const { return !buf_.empty(); }

    void reset() {
        if (!buf_.empty()) std::memset(buf_.data(), 0, buf_.size() * sizeof(float));
        w_ = 0;
        ap_ = 0.0f;
    }

    void write(float x) {
        buf_[(std::size_t)(w_ & mask_)] = x;
        w_ = (w_ + 1) & mask_;
    }

    float readInt(int delaySamples) const {
        delaySamples = clamp(delaySamples, 1, maxDelay_);
        return buf_[(std::size_t)((w_ - delaySamples) & mask_)];
    }

    float readLinear(float delaySamples) const {
        delaySamples = clampf(delaySamples, 1.0f, (float)maxDelay_);
        const int d = (int)delaySamples;
        const float f = delaySamples - (float)d;
        const int i0 = (w_ - d) & mask_;
        const int i1 = (i0 - 1) & mask_;
        const float a = buf_[(std::size_t)i0];
        const float b = buf_[(std::size_t)i1];
        return a + f * (b - a);
    }

    // 4-point cubic Hermite. delaySamples >= 2, <= maxDelay-2.
    float readHermite(float delaySamples) const {
        const float lo = 2.0f;
        const float hi = (float)maxDelay_ - 2.0f;
        delaySamples = clampf(delaySamples, lo, hi > lo ? hi : lo);
        const int d = (int)delaySamples;
        const float f = delaySamples - (float)d;
        const int i0 = (w_ - d) & mask_;
        const float ym1 = buf_[(std::size_t)((i0 + 1) & mask_)];
        const float y0  = buf_[(std::size_t)i0];
        const float y1  = buf_[(std::size_t)((i0 - 1) & mask_)];
        const float y2  = buf_[(std::size_t)((i0 - 2) & mask_)];
        const float c0 = y0;
        const float c1 = 0.5f * (y1 - ym1);
        const float c2 = ym1 - 2.5f * y0 + 2.0f * y1 - 0.5f * y2;
        const float c3 = 0.5f * (y2 - ym1) + 1.5f * (y0 - y1);
        return ((c3 * f + c2) * f + c1) * f + c0;
    }

    // First-order allpass interpolation. Call once per sample per instance.
    float readAllpass(float delaySamples) {
        if (delaySamples < 1.0f) delaySamples = 1.0f;
        if (delaySamples > (float)maxDelay_ - 1.0f) delaySamples = (float)maxDelay_ - 1.0f;
        int d = (int)delaySamples;
        float f = delaySamples - (float)d;
        if (f < 0.1f) {
            f += 1.0f;
            --d;
            if (d < 1) { d = 1; f = 0.1f; }
        }
        const float eta = (1.0f - f) / (1.0f + f);
        const int i0 = (w_ - d) & mask_;
        const int i1 = (i0 - 1) & mask_;
        const float y = buf_[(std::size_t)i1] + eta * (buf_[(std::size_t)i0] - ap_);
        ap_ = flushDenorm(y);
        return ap_;
    }

    float process(float x, float delaySamples) {
        write(x);
        return readLinear(delaySamples);
    }

    std::vector<float> buf_;
    int mask_ = 0, maxDelay_ = 0, w_ = 0;
    float ap_ = 0.0f;
};

// Schroeder allpass (nested delay). g in (-1, 1).
struct AllpassDelay {
    void prepare(int maxDelaySamples) { dl_.prepare(maxDelaySamples); }
    void reset() { dl_.reset(); }
    float process(float x, int delay, float g) {
        const float z = dl_.readInt(delay);
        const float y = z - g * x;
        dl_.write(flushDenorm(x + g * y));
        return y;
    }
    float processMod(float x, float delay, float g) {
        const float z = dl_.readLinear(delay);
        const float y = z - g * x;
        dl_.write(flushDenorm(x + g * y));
        return y;
    }
    DelayLine dl_;
};

// ---------------------------------------------------------------------------
// Filters
// ---------------------------------------------------------------------------
struct OnePoleLP {
    void setCutoff(float hz, double sr) {
        const float nyq = 0.49f * (float)sr;
        hz = clampf(hz, 1.0f, nyq);
        const float x = kTwoPi * hz / (float)sr;
        a_ = 1.0f - std::exp(-x);
        a_ = clampf(a_, 0.0f, 1.0f);
    }
    void setCoeff(float a) { a_ = clampf(a, 0.0f, 1.0f); }
    void reset(float v = 0.0f) { z_ = v; }
    float process(float x) {
        z_ += a_ * (x - z_);
        z_ = flushDenorm(z_);
        return z_;
    }
    float last() const { return z_; }
    float a_ = 1.0f, z_ = 0.0f;
};

struct OnePoleHP {
    void setCutoff(float hz, double sr) { lp_.setCutoff(hz, sr); }
    void reset() { lp_.reset(); }
    float process(float x) { return x - lp_.process(x); }
    OnePoleLP lp_;
};

struct DCBlocker {
    void prepare(double sr, float cutoffHz = 12.0f) {
        r_ = 1.0f - (kTwoPi * cutoffHz / (float)sr);
        r_ = clampf(r_, 0.0f, 0.99999f);
    }
    void reset() { x1_ = y1_ = 0.0f; }
    float process(float x) {
        const float y = x - x1_ + r_ * y1_;
        x1_ = x;
        y1_ = flushDenorm(y);
        return y1_;
    }
    float r_ = 0.9986f, x1_ = 0.0f, y1_ = 0.0f;
};

struct BiquadCoeffs {
    float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f;

    static BiquadCoeffs identity() { return BiquadCoeffs(); }

    static void common(double sr, float hz, float q, float& c, float& s, float& alpha) {
        const float nyq = 0.49f * (float)sr;
        hz = clampf(hz, 1.0f, nyq);
        q = (q < 0.025f) ? 0.025f : q;
        const float w = kTwoPi * hz / (float)sr;
        c = std::cos(w);
        s = std::sin(w);
        alpha = s / (2.0f * q);
    }
    static BiquadCoeffs normalise(float b0, float b1, float b2, float a0, float a1, float a2) {
        BiquadCoeffs k;
        const float inv = 1.0f / a0;
        k.b0 = b0 * inv;
        k.b1 = b1 * inv;
        k.b2 = b2 * inv;
        k.a1 = a1 * inv;
        k.a2 = a2 * inv;
        return k;
    }
    static BiquadCoeffs lowpass(double sr, float hz, float q = 0.7071f) {
        float c, s, alpha;
        common(sr, hz, q, c, s, alpha);
        return normalise((1.0f - c) * 0.5f, 1.0f - c, (1.0f - c) * 0.5f,
                         1.0f + alpha, -2.0f * c, 1.0f - alpha);
    }
    static BiquadCoeffs highpass(double sr, float hz, float q = 0.7071f) {
        float c, s, alpha;
        common(sr, hz, q, c, s, alpha);
        return normalise((1.0f + c) * 0.5f, -(1.0f + c), (1.0f + c) * 0.5f,
                         1.0f + alpha, -2.0f * c, 1.0f - alpha);
    }
    static BiquadCoeffs peak(double sr, float hz, float q, float gainDb) {
        float c, s, alpha;
        common(sr, hz, q, c, s, alpha);
        const float A = std::pow(10.0f, gainDb / 40.0f);
        return normalise(1.0f + alpha * A, -2.0f * c, 1.0f - alpha * A,
                         1.0f + alpha / A, -2.0f * c, 1.0f - alpha / A);
    }
    static BiquadCoeffs lowShelf(double sr, float hz, float q, float gainDb) {
        float c, s, alpha;
        common(sr, hz, q, c, s, alpha);
        const float A = std::pow(10.0f, gainDb / 40.0f);
        const float sa = 2.0f * std::sqrt(A) * alpha;
        return normalise(A * ((A + 1.0f) - (A - 1.0f) * c + sa),
                         2.0f * A * ((A - 1.0f) - (A + 1.0f) * c),
                         A * ((A + 1.0f) - (A - 1.0f) * c - sa),
                         (A + 1.0f) + (A - 1.0f) * c + sa,
                         -2.0f * ((A - 1.0f) + (A + 1.0f) * c),
                         (A + 1.0f) + (A - 1.0f) * c - sa);
    }
    static BiquadCoeffs highShelf(double sr, float hz, float q, float gainDb) {
        float c, s, alpha;
        common(sr, hz, q, c, s, alpha);
        const float A = std::pow(10.0f, gainDb / 40.0f);
        const float sa = 2.0f * std::sqrt(A) * alpha;
        return normalise(A * ((A + 1.0f) + (A - 1.0f) * c + sa),
                         -2.0f * A * ((A - 1.0f) + (A + 1.0f) * c),
                         A * ((A + 1.0f) + (A - 1.0f) * c - sa),
                         (A + 1.0f) - (A - 1.0f) * c + sa,
                         2.0f * ((A - 1.0f) - (A + 1.0f) * c),
                         (A + 1.0f) - (A - 1.0f) * c - sa);
    }
    // Tilt: low shelf at pivot with +g, high shelf with -g, approximated as one peak? 
    // Provided as two-filter helper elsewhere.
};

struct Biquad {
    void setCoeffs(const BiquadCoeffs& c) { c_ = c; }
    const BiquadCoeffs& coeffs() const { return c_; }
    void reset() { z1_ = z2_ = 0.0f; }
    float process(float x) {
        const float y = c_.b0 * x + z1_;
        z1_ = flushDenorm(c_.b1 * x - c_.a1 * y + z2_);
        z2_ = flushDenorm(c_.b2 * x - c_.a2 * y);
        return y;
    }
    BiquadCoeffs c_;
    float z1_ = 0.0f, z2_ = 0.0f;
};

// First-order allpass used by the phaser. Coefficient a in (-1, 1).
struct Allpass1 {
    void reset() { x1_ = y1_ = 0.0f; }
    float process(float x, float a) {
        // y = a*x + x1 - a*y1
        const float y = a * (x - y1_) + x1_;
        x1_ = x;
        y1_ = flushDenorm(y);
        return y1_;
    }
    float x1_ = 0.0f, y1_ = 0.0f;
};

// Map cutoff (Hz) to a first-order allpass coefficient.
inline float allpassCoeff(float hz, double sr) {
    const float nyq = 0.45f * (float)sr;
    hz = clampf(hz, 10.0f, nyq);
    const float t = std::tan(kPi * hz / (float)sr);
    return (1.0f - t) / (1.0f + t);
}

// ---------------------------------------------------------------------------
// LFO (bipolar -1..1). Shapes used by several effects.
// ---------------------------------------------------------------------------
struct Lfo {
    enum Shape { Sine = 0, Triangle, Square, Ramp, Trapezoid, kNumShapes };

    void setSampleRate(double sr) { sr_ = (float)clampSr(sr); }
    void setRate(float hz) {
        hz_ = hz;
        inc_ = clampf(hz / sr_, 0.0f, 0.5f);
    }
    void setPhase(float p) { phase_ = wrap01(p); }
    void reset(float p = 0.0f) { phase_ = wrap01(p); last_ = 0.0f; }
    float phase() const { return phase_; }

    // Advance one sample, return bipolar. `sym` 0..1 is pulse-width / symmetry (0.5 = even).
    float process(Shape shape, float sym = 0.5f) {
        const float p = phase_;
        float y;
        const float s = clampf(sym, 0.05f, 0.95f);
        switch (shape) {
            case Triangle: {
                // Asymmetric triangle: rise over s, fall over 1-s.
                if (p < s) y = (s > 1.0e-6f) ? (2.0f * (p / s) - 1.0f) : -1.0f;
                else y = (1.0f - s > 1.0e-6f) ? (1.0f - 2.0f * ((p - s) / (1.0f - s))) : 1.0f;
                break;
            }
            case Square:
                y = (p < s) ? 1.0f : -1.0f;
                break;
            case Ramp:
                y = 2.0f * p - 1.0f;
                break;
            case Trapezoid: {
                // Rise, hold, fall, hold. Rise/fall width from symmetry.
                const float edge = (1.0f - s) * 0.25f + 0.02f;
                if (p < edge) y = -1.0f + 2.0f * (p / edge);
                else if (p < 0.5f) y = 1.0f;
                else if (p < 0.5f + edge) y = 1.0f - 2.0f * ((p - 0.5f) / edge);
                else y = -1.0f;
                break;
            }
            case Sine:
            default:
                y = fastSin01(p);
                // Soft PW: phase distortion.
                if (std::fabs(s - 0.5f) > 0.01f) {
                    const float pw = wrap01(p + (s - 0.5f) * 0.25f * y);
                    y = fastSin01(pw);
                }
                break;
        }
        phase_ += inc_;
        if (phase_ >= 1.0f) phase_ -= std::floor(phase_);
        last_ = y;
        return y;
    }
    float last() const { return last_; }

    float sr_ = 44100.0f, hz_ = 1.0f, inc_ = 1.0f / 44100.0f;
    float phase_ = 0.0f, last_ = 0.0f;
};

// ---------------------------------------------------------------------------
// Parameter table + display formatting (no allocation).
// ---------------------------------------------------------------------------
struct ParamInfo {
    const char* name;
    float defaultNorm;          // 0..1
    enum class Scale : std::uint8_t { Lin, Log, Bipolar, Discrete } scale;
    float minVal, maxVal;       // physical range (bipolar: lo, hi)
    const char* unit;           // "Hz", "ms", "dB", "%", "s", ":1", "" 
    const char* const* choices; // Discrete only
    int nChoices;
};

inline int formatNumber(char* out, int maxLen, float v, const char* unit, int decimals) {
    if (!out || maxLen <= 0) return 0;
    if (decimals <= 0) return std::snprintf(out, (std::size_t)maxLen, "%.0f%s", (double)v, unit);
    if (decimals == 1) return std::snprintf(out, (std::size_t)maxLen, "%.1f%s", (double)v, unit);
    return std::snprintf(out, (std::size_t)maxLen, "%.2f%s", (double)v, unit);
}

inline float physicalValue(const ParamInfo& p, float n) {
    n = clampf(n, 0.0f, 1.0f);
    switch (p.scale) {
        case ParamInfo::Scale::Log:      return mapLog(n, p.minVal, p.maxVal);
        case ParamInfo::Scale::Bipolar:  return mapBipolar(n, p.minVal, p.maxVal);
        case ParamInfo::Scale::Discrete: return (float)mapDiscrete(n, p.nChoices);
        case ParamInfo::Scale::Lin:
        default:                         return mapLin(n, p.minVal, p.maxVal);
    }
}

// Writes a short display string (fits 8–12 characters in typical cases).
// Returns the number of characters that would have been written (snprintf).
inline int formatParam(const ParamInfo& p, float n, char* out, int maxLen) {
    if (!out || maxLen <= 0) return 0;
    n = clampf(n, 0.0f, 1.0f);
    if (p.scale == ParamInfo::Scale::Discrete) {
        const int i = mapDiscrete(n, p.nChoices);
        const char* s = (p.choices && i >= 0 && i < p.nChoices) ? p.choices[i] : "?";
        return std::snprintf(out, (std::size_t)maxLen, "%s", s);
    }
    const float v = physicalValue(p, n);
    const char* u = p.unit ? p.unit : "";
    // Compact unit join: "Hz","ms","s","%" get a leading space; "dB" too; ":1" suffixes the number.
    if (u[0] == ':' ) {
        // Ratio. If max and n~1, the caller may override as "Lim".
        if (p.maxVal >= 20.0f && n >= 0.999f)
            return std::snprintf(out, (std::size_t)maxLen, "Lim");
        int d = (v >= 10.0f) ? 0 : 1;
        if (d == 0) return std::snprintf(out, (std::size_t)maxLen, "%.0f:1", (double)v);
        return std::snprintf(out, (std::size_t)maxLen, "%.1f:1", (double)v);
    }
    int dec = 1;
    const float av = std::fabs(v);
    if (std::strcmp(u, "Hz") == 0) {
        if (av >= 100.0f) dec = 0;
        else if (av >= 10.0f) dec = 1;
        else dec = 2;
        if (dec == 0) return std::snprintf(out, (std::size_t)maxLen, "%.0f Hz", (double)v);
        if (dec == 1) return std::snprintf(out, (std::size_t)maxLen, "%.1f Hz", (double)v);
        return std::snprintf(out, (std::size_t)maxLen, "%.2f Hz", (double)v);
    }
    if (std::strcmp(u, "ms") == 0) {
        dec = (av >= 10.0f) ? 0 : 1;
        if (dec == 0) return std::snprintf(out, (std::size_t)maxLen, "%.0f ms", (double)v);
        return std::snprintf(out, (std::size_t)maxLen, "%.1f ms", (double)v);
    }
    if (std::strcmp(u, "s") == 0) {
        return std::snprintf(out, (std::size_t)maxLen, "%.2f s", (double)v);
    }
    if (std::strcmp(u, "dB") == 0) {
        return std::snprintf(out, (std::size_t)maxLen, "%+.1fdB", (double)v);
    }
    if (std::strcmp(u, "%") == 0) {
        return std::snprintf(out, (std::size_t)maxLen, "%.0f%%", (double)v);
    }
    if (std::strcmp(u, "ct") == 0) {
        return std::snprintf(out, (std::size_t)maxLen, "%+.0fct", (double)v);
    }
    if (u[0] == '\0') {
        dec = (av >= 10.0f) ? 1 : 2;
        if (dec == 1) return std::snprintf(out, (std::size_t)maxLen, "%.1f", (double)v);
        return std::snprintf(out, (std::size_t)maxLen, "%.2f", (double)v);
    }
    return std::snprintf(out, (std::size_t)maxLen, "%.1f %s", (double)v, u);
}

// Shared mix / equal-power dry-wet of one sample pair.
inline void mixEqualPower(float dryL, float dryR, float wetL, float wetR,
                          float mix01, float& outL, float& outR) {
    float d, w;
    equalPower(mix01, d, w);
    outL = dryL * d + wetL * w;
    outR = dryR * d + wetR * w;
}

// Same mix with precomputed equal-power gains (use when mix is settled).
inline void mixEqualPowerGains(float dryL, float dryR, float wetL, float wetR,
                               float dryG, float wetG, float& outL, float& outR) {
    outL = dryL * dryG + wetL * wetG;
    outR = dryR * dryG + wetR * wetG;
}

// Advance every smoother one sample. Returns true if any is still moving,
// so the caller can skip expensive mappings when parameters have settled.
inline bool tickSmoothers(Smoother* sm, int n) {
    bool moving = false;
    for (int i = 0; i < n; ++i) {
        sm[i].process();
        if (sm[i].isSmoothing()) moving = true;
    }
    return moving;
}

// 8-point Hadamard (in-place, unnormalised then * 1/sqrt(8)).
inline void hadamard8(float* x) {
    // Fast Walsh–Hadamard, 3 stages.
    for (int len = 1; len < 8; len <<= 1) {
        for (int i = 0; i < 8; i += len << 1) {
            for (int j = 0; j < len; ++j) {
                const float a = x[i + j];
                const float b = x[i + j + len];
                x[i + j] = a + b;
                x[i + j + len] = a - b;
            }
        }
    }
    constexpr float s = 0.3535533905932737622f; // 1/sqrt(8)
    for (int i = 0; i < 8; ++i) x[i] *= s;
}

} // namespace detail
} // namespace fx
} // namespace purezen

#endif // PUREZEN_FX_DETAIL_DSP_H
