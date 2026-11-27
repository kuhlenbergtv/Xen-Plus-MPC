#ifndef PUREZEN_DSP_VCF_MODELS_H
#define PUREZEN_DSP_VCF_MODELS_H

// JunctionVcf — analogue-modelled lowpass, distinct from SlopeFilter's
// delayed-feedback ladder. Four TPT one-pole stages with per-stage
// nonlinearity and a zero-delay feedback solve; a slight even-harmonic
// asymmetry gives it a transistor/diode-junction character. Resonance
// compensation keeps the passband up; Full and Eco paths. Full skips
// the unused second Newton iteration when resonance is 0 (bit-identical).
// Stable at
// resonance 1 up to 0.48·sr at 44.1 / 48 / 96 kHz, and self-oscillates
// at mid-range cutoffs. Original algorithm and original name ("Junction").
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies. Not affiliated with Roland.

#include "detail.h"

namespace purezen {
namespace dsp {

struct JunctionVcf {
    enum Slope   : int { k12 = 0, k18 = 1, k24 = 2 };
    enum Quality : int { kFull = 0, kEco = 1 };

    JunctionVcf() { reset(); }

    void prepare(double sampleRate) {
        sr_  = (float)clampSr(sampleRate);
        nyq_ = 0.48f * sr_;
        reset();
    }

    void reset() {
        s1_ = s2_ = s3_ = s4_ = 0;
        y4_ = 0;
        if (g_ == 0.0f) set(1000.0f, 0.0f, k24);
    }

    void setQuality(Quality q) { quality_ = q; }
    Quality quality() const { return quality_; }

    // Call at control rate. cutoffHz in Hz, reso01 in 0..1
    // (0 = no resonance, 1 = self-oscillation at mid cutoffs).
    // tan() only here.
    void set(float cutoffHz, float reso01, int slope) {
        const float sr = sr_ > 0.0f ? sr_ : 44100.0f;
        const float ny = 0.48f * sr;
        fc_    = clampf(sanitize(cutoffHz), 20.0f, ny);
        reso_  = clampf(sanitize(reso01), 0.0f, 1.0f);
        slope_ = (Slope)clamp(slope, 0, 2);

        // TPT g = tan(π fc/sr). Clamped so 0.48·sr stays finite
        // (tan(0.48 π) ≈ 15.89).
        const float w = clampf(kPi * fc_ / sr, 0.0f, 1.51f);
        g_     = std::tan(w);
        g_     = clampf(g_, 0.0f, 16.0f);
        G_     = g_ / (1.0f + g_);
        inv1g_ = 1.0f / (1.0f + g_);

        // Linear  n-pole ladder self-oscillates at k = 2^{n/2}.
        // A little over 1 so tanh stages still take off, then shrink
        // near Nyquist so a high-cutoff note stays bounded.
        const int poles = (slope_ == k12) ? 2 : (slope_ == k18 ? 3 : 4);
        const float kOsc = std::pow(2.0f, 0.5f * (float)poles);
        const float ratio = fc_ / ny;
        const float nyShrink = clampf(1.0f - 0.55f * ratio * ratio, 0.22f, 1.0f);
        k_ = reso_ * kOsc * 1.12f * nyShrink;

        // Passband compensation: u = x(1 + comp·k) − k·y. comp = 1
        // keeps DC gain at 1; a touch under that leaves a mild analogue
        // bass-loss at high resonance.
        comp_ = 0.92f;

        // Mild extra drive at high resonance helps self-osc take off
        // through the saturators, without running away.
        drive_ = 1.0f + 0.35f * reso_;

        // Pole count and G powers are constant between set() calls.
        poles_ = (slope_ == k12) ? 2 : (slope_ == k18 ? 3 : 4);
        G2_ = G_ * G_;
        G3_ = G2_ * G_;
        G4_ = G3_ * G_;
    }

    void setCutoff(float hz, float reso01) { set(hz, reso01, (int)slope_); }

    float process(float x) {
        x = sanitize(x);

        const float G     = G_;
        const float k     = k_;
        const float inv1g = inv1g_;
        // Linear state contribution S_i = (1-G) s_i = s_i /(1+g).
        const float S1    = s1_ * inv1g;
        const float S2    = s2_ * inv1g;
        const float S3    = s3_ * inv1g;
        const float S4    = s4_ * inv1g;
        const float xcomp = x * (1.0f + comp_ * k);

        // G powers and pole count come from set() (control rate).
        const int   poles = poles_;
        const float G2 = G2_, G3 = G3_, G4 = G4_;

        float Sh, Gn;
        if (poles == 2) {
            Sh = G * S1 + S2;
            Gn = G2;
        } else if (poles == 3) {
            Sh = G2 * S1 + G * S2 + S3;
            Gn = G3;
        } else {
            Sh = G3 * S1 + G2 * S2 + G * S3 + S4;
            Gn = G4;
        }
        const float den = 1.0f + k * Gn;
        float u = (xcomp - k * Sh) / (den > 1.0e-8f ? den : 1.0f);

        // Per-stage: y = s + G·sat(drive·(in − s)). At DC, in = s and
        // sat(0) = 0, so y = s = in — unity DC gain at any resonance
        // compensation, and the same small-signal G as the linear TPT.
        //
        // Full used to always take two Newton iterations. The second
        // iteration's Jacobian and u-update were never applied to the
        // output (y is taken from the last forward pass). When k == 0
        // the first update is exactly 0, so the second pass is a no-op:
        // one iteration is bit-identical and about half the tanh work.
        // Eco is unchanged (one iteration, cheap sat).
        const bool full = (quality_ == kFull);
        const int  iters = (full && k > 1.0e-8f) ? 2 : 1;
        const float drv = drive_;

        float y1 = 0, y2 = 0, y3 = 0, y4 = 0;
        for (int it = 0; it < iters; ++it) {
            float t, d0, d1, d2, d3;
            sat(drv * (u  - s1_), full, t, d0);
            y1 = s1_ + G * t;
            sat(drv * (y1 - s2_), full, t, d1);
            y2 = s2_ + G * t;
            sat(drv * (y2 - s3_), full, t, d2);
            y3 = s3_ + G * t;
            sat(drv * (y3 - s4_), full, t, d3);
            y4 = s4_ + G * t;

            const float yOut = (poles == 2) ? y2 : (poles == 3 ? y3 : y4);
            const float f    = u - xcomp + k * yOut;

            // dy_i / d(in_i) = G * sat'(drv·(in−s)) * drv
            float dy = G * d0 * drv;               // dy1/du
            if (poles >= 2) dy = G * d1 * drv * dy;
            if (poles >= 3) dy = G * d2 * drv * dy;
            if (poles >= 4) dy = G * d3 * drv * dy;
            const float fp = 1.0f + k * dy;
            if (std::fabs(fp) > 1.0e-8f) {
                float du = f / fp;
                du = clampf(du, -8.0f, 8.0f);
                u -= du;
            }
        }

        s1_ = flushDenorm(2.0f * y1 - s1_);
        s2_ = flushDenorm(2.0f * y2 - s2_);
        s3_ = flushDenorm(2.0f * y3 - s3_);
        s4_ = flushDenorm(2.0f * y4 - s4_);

        if (!std::isfinite(s1_) || !std::isfinite(s4_) ||
            std::fabs(s1_) > 32.0f || std::fabs(s4_) > 32.0f) {
            s1_ = s2_ = s3_ = s4_ = 0;
            y4_ = 0;
            return 0.0f;
        }

        const float y = (poles == 2) ? y2 : (poles == 3 ? y3 : y4);
        y4_ = y;
        return sanitize(y);
    }

    void processBlock(float* buf, int n) {
        if (!buf || n <= 0) return;
        NoDenormalsScope scope;
        for (int i = 0; i < n; ++i) buf[i] = process(buf[i]);
    }

    float cutoff()    const { return fc_; }
    float resonance() const { return reso_; }
    int   slope()     const { return (int)slope_; }
    // Feedback k, for tests.
    float feedbackK() const { return k_; }

private:
    // Full: slightly asymmetric sat (even harmonics) plus its derivative.
    // Eco: cheap rational clip, symmetric, and its derivative.
    static void sat(float x, bool full, float& y, float& dy) {
        if (full) {
            const float t = fastTanh(x);
            // Mild 2nd-order term: a junction-diode lean, still bounded.
            y  = t + 0.12f * t * t;
            const float dt = 1.0f - t * t;          // sech² for Padé tanh ≈
            dy = dt + 0.24f * t * dt;
        } else {
            const float a = 1.0f + std::fabs(x);
            y  = x / a;
            dy = 1.0f / (a * a);
        }
    }

    float sr_ = 44100.0f, nyq_ = 20000.0f;
    float fc_ = 1000.0f, reso_ = 0.0f;
    Slope   slope_   = k24;
    Quality quality_ = kFull;

    float g_ = 0, G_ = 0, inv1g_ = 1;
    float G2_ = 0, G3_ = 0, G4_ = 0;
    int   poles_ = 4;
    float k_ = 0, comp_ = 0.92f, drive_ = 1;
    float s1_ = 0, s2_ = 0, s3_ = 0, s4_ = 0;
    float y4_ = 0;
};

} // namespace dsp
} // namespace purezen

#endif // PUREZEN_DSP_VCF_MODELS_H
