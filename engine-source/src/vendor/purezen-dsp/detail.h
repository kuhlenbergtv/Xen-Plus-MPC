#ifndef PUREZEN_DSP_DETAIL_H
#define PUREZEN_DSP_DETAIL_H

// Shared DSP primitives for Pure Zen engine modules.
// Header-only, C++17, allocation-free on the audio thread.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies. Original code; not affiliated with Roland.

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

#if defined(__SSE__) || defined(__x86_64__) || defined(_M_X64) || defined(__i386__)
#  include <xmmintrin.h>
#  if defined(__SSE3__) || defined(__SSE2__)
#    include <pmmintrin.h>
#  endif
#endif

namespace purezen {
namespace dsp {
namespace detail {

constexpr float kPi      = 3.14159265358979323846f;
constexpr float kTwoPi   = 6.28318530717958647692f;
constexpr float kHalfPi  = 1.57079632679489661923f;
constexpr int   kCtrl    = 16; // control-rate period, matches engine.h
constexpr double kMinSr  = 8000.0;
constexpr double kMaxSr  = 192000.0;

template <typename T>
constexpr T clamp(T v, T lo, T hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}
template <typename T>
constexpr T lerp(T a, T b, T t) {
    return a + (b - a) * t;
}
inline float clampf(float v, float lo, float hi) { return clamp(v, lo, hi); }

inline float flushDenorm(float x) {
    return (std::fabs(x) < 1.0e-20f) ? 0.0f : x;
}
inline float sanitize(float x) { return std::isfinite(x) ? x : 0.0f; }

inline double clampSr(double sr) {
    if (!(sr > 0.0) || !std::isfinite(sr)) return 44100.0;
    return clamp(sr, kMinSr, kMaxSr);
}

// Matches purezen::envSec in engine.h exactly: ~1.5 ms .. ~13.5 s.
inline float envSec(float t /*0-1023*/) {
    t = clampf(t, 0.0f, 1023.0f);
    return 0.0015f * std::pow(9000.0f, t / 1023.0f);
}
// Matches engine.h: 20 Hz .. 20 kHz over 0..1023.
inline float cutoffHz(float c /*0-1023*/) {
    c = clampf(c, 0.0f, 1023.0f);
    return 20.0f * std::pow(1000.0f, c / 1023.0f);
}

// Free-running LFO rate: 0.05 .. 20 Hz. Matches engine.h lfoHz(..., false, ...).
inline float lfoHzFree(float r /*0-1023*/) {
    r = clampf(r, 0.0f, 1023.0f);
    return 0.05f * std::pow(400.0f, r / 1023.0f);
}

// Tempo-synced LFO rate. Same note-division table as engine.h.
inline float lfoHzSync(float r /*0-1023*/, float bpm) {
    r = clampf(r, 0.0f, 1023.0f);
    static const float beats[] = {
        1.0f / 24, 1.0f / 16, 1.0f / 12, 1.0f / 8,  1.0f / 6, 1.0f / 4,
        1.0f / 3,  0.5f,      2.0f / 3,  1.0f,      1.5f,     2.0f,
        3.0f,      4.0f
    };
    int i = (int)std::lround(r / 1023.0f * 13.0f);
    i = clamp(i, 0, 13);
    const float bps = std::max(1.0f, sanitize(bpm)) / 60.0f;
    return bps / beats[i];
}

inline float lfoHz(float r, bool sync, float bpm) {
    return sync ? lfoHzSync(r, bpm) : lfoHzFree(r);
}

// PolyBLEP residual. Same formula as engine.h.
inline float polyblep(float t, float dt) {
    if (dt <= 1.0e-6f) return 0.0f;
    if (t < dt) {
        float x = t / dt;
        return x + x - x * x - 1.0f;
    }
    if (t > 1.0f - dt) {
        float x = (t - 1.0f) / dt;
        return x * x + x + x + 1.0f;
    }
    return 0.0f;
}

// Cheap sine from a unit-interval phase. Bhaskara, same idea as engine.h sin01.
// Bhaskara sine, phase already wrapped to [0, 1). Same formula as sin01.
inline float sin01Wrapped(float p) {
    if (p <= 0.5f) {
        float x = p * 2.0f;
        return 16.0f * x * (1.0f - x) / (5.0f - 4.0f * x * (1.0f - x));
    }
    float x = (p - 0.5f) * 2.0f;
    return -16.0f * x * (1.0f - x) / (5.0f - 4.0f * x * (1.0f - x));
}

inline float sin01(float p) {
    p -= std::floor(p);
    return sin01Wrapped(p);
}

inline float wrapPhase(float p) {
    if (p >= 0.0f && p < 1.0f) return p;
    if (p >= 1.0f && p < 2.0f) return p - 1.0f;
    if (p < 0.0f && p >= -1.0f) return p + 1.0f;
    p -= std::floor(p);
    return (p >= 1.0f) ? 0.0f : p;
}

inline float dbToGain(float db) { return std::pow(10.0f, db * 0.05f); }

inline float midiToHz(float n, float a4 = 440.0f) {
    return a4 * std::pow(2.0f, (n - 69.0f) / 12.0f);
}
inline float centsToRatio(float cents) {
    return std::pow(2.0f, cents / 1200.0f);
}

// Padé tanh, |err| ~ 1e-3 in [-3,3]. No libc call.
inline float fastTanh(float x) {
    if (x > 4.97f) return 1.0f;
    if (x < -4.97f) return -1.0f;
    const float x2 = x * x;
    const float a = x * (135135.0f + x2 * (17325.0f + x2 * (378.0f + x2)));
    const float b = 135135.0f + x2 * (62370.0f + x2 * (3150.0f + x2 * 28.0f));
    return a / b;
}

inline float onePoleG(float hz, double sr) {
    const float ny = 0.48f * (float)sr;
    hz = clampf(sanitize(hz), 0.0f, ny);
    if (hz <= 0.0f) return 0.0f;
    const float g = 1.0f - std::exp(-kTwoPi * hz / (float)sr);
    return clampf(g, 0.0f, 1.0f);
}

// Samples for a 0..1023 time, after a scale (velocity / keyfollow). At least 1.
inline int envSamples(float t1023, float scale, double sr) {
    const float sec = envSec(t1023) * std::max(0.0f, scale);
    const int n = (int)std::lround((double)sec * sr);
    return n < 1 ? 1 : n;
}

// Velocity curves: 0 = FIXED (ignore velocity, treat as 1), 1–7 as described
// in dsp/README.md. Input and output in 0..1.
inline float velCurve(int curve, float vel01) {
    const float v = clampf(sanitize(vel01), 0.0f, 1.0f);
    switch (curve) {
        case 0:  return 1.0f;                          // FIXED
        case 1:  return v;                             // linear
        case 2:  return v * v;                         // soft
        case 3:  return std::sqrt(v);                  // hard
        case 4:  return v * v * v;                     // very soft
        case 5:  return std::pow(v, 0.35f);            // very hard
        case 6:  return clampf((v - 0.30f) / 0.70f, 0.0f, 1.0f); // late
        case 7:  return 1.0f - (1.0f - v) * (1.0f - v) * (1.0f - v); // early
        default: return v;
    }
}

// Denormal flush (FTZ/DAZ) — RAII, restores previous mode.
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

} // namespace detail

// Re-export the helpers most modules want at dsp::.
using detail::clamp;
using detail::clampf;
using detail::lerp;
using detail::flushDenorm;
using detail::sanitize;
using detail::clampSr;
using detail::envSec;
using detail::cutoffHz;
using detail::lfoHz;
using detail::lfoHzFree;
using detail::lfoHzSync;
using detail::polyblep;
using detail::sin01;
using detail::sin01Wrapped;
using detail::wrapPhase;
using detail::dbToGain;
using detail::midiToHz;
using detail::centsToRatio;
using detail::fastTanh;
using detail::onePoleG;
using detail::envSamples;
using detail::velCurve;
using detail::NoDenormalsScope;
using detail::kPi;
using detail::kTwoPi;
using detail::kCtrl;

} // namespace dsp
} // namespace purezen

#endif // PUREZEN_DSP_DETAIL_H
