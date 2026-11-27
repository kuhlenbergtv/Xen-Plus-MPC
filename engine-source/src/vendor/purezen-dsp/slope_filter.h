#ifndef PUREZEN_DSP_SLOPE_FILTER_H
#define PUREZEN_DSP_SLOPE_FILTER_H

// SlopeFilter — cutoff-tracking 12/18/24 dB slopes, SVF or ladder, plus a
// separate one-pole HPF. Coefficients are computed in set() (control rate);
// process() is adds and muls only. Original algorithm.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies. Not affiliated with Roland.

#include "detail.h"

namespace purezen {
namespace dsp {

struct SlopeFilter {
    enum Slope : int { k12 = 0, k18 = 1, k24 = 2 };
    enum Topology : int { kSvf = 0, kLadder = 1 };
    enum Mode : int { kLPF = 0, kBPF = 1, kHPF = 2, kPeak = 3 };

    enum Quality : int { kFull = 0, kEco = 1 };

    SlopeFilter() { reset(); }

    void prepare(double sampleRate) {
        sr_ = (float)clampSr(sampleRate);
        nyq_ = 0.48f * sr_;
        reset();
    }

    void reset() {
        ic1_ = ic2_ = 0;
        jc1_ = jc2_ = 0;
        lp1_ = hp1_ = 0;
        y1_ = y2_ = y3_ = y4_ = 0;
        hpf_z_ = 0;
        // Leave coefficients as-is if already set; otherwise a pass-through LPF.
        if (g_ == 0.0f && a1_ == 0.0f) {
            set(1000.0f, 0.0f, k12, kSvf, 0.0f);
        }
    }

    void setQuality(Quality q) { quality_ = q; }
    Quality quality() const { return quality_; }

    // Call at control rate (every kCtrl samples). No allocation.
    // cutoffHz and hpfHz are in Hz. reso01 is 0..1 (0 = Butterworth, ~1 = high).
    // hpfHz <= 20 disables the separate HPF stage.
    void set(float cutoffHz, float reso01, int slope, int topology, float hpfHz) {
        const float sr = sr_ > 0.0f ? sr_ : 44100.0f;
        const float ny = 0.48f * sr;
        fc_ = clampf(sanitize(cutoffHz), 20.0f, ny);
        reso_ = clampf(sanitize(reso01), 0.0f, 1.0f);
        slope_ = (Slope)clamp(slope, 0, 2);
        topo_ = (Topology)clamp(topology, 0, 1);
        hpf_hz_ = sanitize(hpfHz);

        // Separate HPF: g = 1-exp(-2 π f / sr), computed here (not per sample).
        if (hpf_hz_ > 20.0f) {
            hpf_g_ = onePoleG(hpf_hz_, sr);
            hpf_on_ = true;
        } else {
            hpf_g_ = 0.0f;
            hpf_on_ = false;
        }

        // Tracking one-pole for the 18 dB SVF path — SAME cutoff as the SVF.
        g1_ = onePoleG(fc_, sr);

        // TPT / linear-trapezoidal SVF (Simper). tan() only here, at control rate.
        const float w = clampf(kPi * fc_ / sr, 0.0f, 1.51f); // 0.48*π ≈ 1.508
        const float g = std::tan(w);
        // reso 0 → Q = 1/√2 (Butterworth). reso 1 → Q ≈ 25, just shy of oscillation.
        const float q = 0.70710678f * std::pow(25.0f / 0.70710678f, reso_);
        const float k = 1.0f / clampf(q, 0.05f, 40.0f);
        k_ = k;
        const float den = 1.0f + g * (g + k);
        a1_ = 1.0f / den;
        a2_ = g * a1_;
        a3_ = g * a2_;

        // Second SVF for 24 dB: same g, slightly lower Q so the cascade is stable
        // at high resonance, and a tiny cutoff offset as in engine.h.
        const float fc2 = std::min(ny, fc_ * 1.02f);
        const float g2 = std::tan(clampf(kPi * fc2 / sr, 0.0f, 1.51f));
        const float q2 = std::max(0.5f, q * 0.72f);
        const float k2 = 1.0f / q2;
        k2_ = k2;
        const float den2 = 1.0f + g2 * (g2 + k2);
        b1_ = 1.0f / den2;
        b2_ = g2 * b1_;
        b3_ = g2 * b2_;

        // Ladder: four one-poles at g = 1-exp(-2 π fc / sr), same formula.
        g_ = g1_;
        // Feedback amount. Reduced near Nyquist so high reso stays bounded.
        const float nyShrink = 1.0f - 0.45f * (fc_ / ny) * (fc_ / ny);
        reso_k_ = reso_ * 3.55f * clampf(nyShrink, 0.35f, 1.0f);
        // Mild DC gain compensation so a resonant ladder doesn't collapse.
        ladder_comp_ = 1.0f + 0.35f * reso_k_;
    }

    // Also expose a cutoff-only update that keeps slope / topology / HPF.
    void setCutoff(float hz, float reso01) {
        set(hz, reso01, (int)slope_, (int)topo_, hpf_on_ ? hpf_hz_ : 0.0f);
    }

    // Copy coefficients (not filter state) from a sibling that was just set()
    // with the same arguments. Use for L/R pairs so tan/pow run once.
    void copyCoeffsFrom(const SlopeFilter& o) {
        sr_ = o.sr_; nyq_ = o.nyq_;
        fc_ = o.fc_; reso_ = o.reso_; hpf_hz_ = o.hpf_hz_;
        slope_ = o.slope_; topo_ = o.topo_; mode_ = o.mode_;
        quality_ = o.quality_;
        k_ = o.k_; a1_ = o.a1_; a2_ = o.a2_; a3_ = o.a3_;
        k2_ = o.k2_; b1_ = o.b1_; b2_ = o.b2_; b3_ = o.b3_;
        g1_ = o.g1_; g_ = o.g_; reso_k_ = o.reso_k_; ladder_comp_ = o.ladder_comp_;
        hpf_on_ = o.hpf_on_; hpf_g_ = o.hpf_g_;
    }

    float process(float x) {
        x = sanitize(x);

        if (hpf_on_) {
            hpf_z_ += hpf_g_ * (x - hpf_z_);
            hpf_z_ = flushDenorm(hpf_z_);
            x = x - hpf_z_;
        }

        if (topo_ == kLadder) return processLadder(x);
        return processSvf(x);
    }

    void processBlock(float* buf, int n) {
        if (!buf || n <= 0) return;
        NoDenormalsScope scope;
        for (int i = 0; i < n; ++i) buf[i] = process(buf[i]);
    }

    float cutoff() const { return fc_; }
    float resonance() const { return reso_; }
    int   slope() const { return (int)slope_; }
    int   topology() const { return (int)topo_; }
    // One-pole g used by the 18 dB path — equals 1-exp(-2π fc/sr). For tests.
    float trackingG() const { return g1_; }
    bool  hpfOn() const { return hpf_on_; }

private:
    float processSvf(float x) {
        // First 12 dB TPT SVF.
        const float v3 = x - ic2_;
        const float v1 = a1_ * ic1_ + a2_ * v3;
        const float v2 = ic2_ + a2_ * ic1_ + a3_ * v3;
        ic1_ = flushDenorm(2.0f * v1 - ic1_);
        ic2_ = flushDenorm(2.0f * v2 - ic2_);
        const float lp = v2;
        const float bp = v1;
        const float hp = x - k_ * v1 - v2;

        float y = lp;
        switch (modeOf()) {
            case kBPF:  y = bp; break;
            case kHPF:  y = hp; break;
            case kPeak: y = lp - hp; break;
            default:    y = lp; break;
        }

        if (slope_ == k18) {
            // 12 dB SVF + cutoff-tracking one-pole. This is the review-item-8 fix:
            // the previous engine used a fixed g = 0.5 (~4.9 kHz) that ignored fc.
            if (modeOf() == kHPF) {
                hp1_ += g1_ * (y - hp1_);
                hp1_ = flushDenorm(hp1_);
                y = y - hp1_;
            } else if (modeOf() == kBPF) {
                // Keep 12 dB for bandpass — a third pole would un-balance it.
            } else {
                lp1_ += g1_ * (y - lp1_);
                lp1_ = flushDenorm(lp1_);
                y = lp1_;
            }
        } else if (slope_ == k24) {
            const float w3 = y - jc2_;
            const float w1 = b1_ * jc1_ + b2_ * w3;
            const float w2 = jc2_ + b2_ * jc1_ + b3_ * w3;
            jc1_ = flushDenorm(2.0f * w1 - jc1_);
            jc2_ = flushDenorm(2.0f * w2 - jc2_);
            const float lp2 = w2;
            const float bp2 = w1;
            const float hp2 = y - k2_ * w1 - w2;
            switch (modeOf()) {
                case kBPF:  y = bp2; break;
                case kHPF:  y = hp2; break;
                case kPeak: y = lp2 - hp2; break;
                default:    y = lp2; break;
            }
        }
        return sanitize(y);
    }

    static float cheapSat(float x) {
        // Rational clip, bounded to (-1, 1). A few muls, no tanh. Eco path.
        return x / (1.0f + std::fabs(x));
    }

    float processLadder(float x) {
        const bool full = (quality_ == kFull);
        const float fb = full ? fastTanh(y4_) : cheapSat(y4_);
        float u = x - reso_k_ * fb;
        u = full ? fastTanh(u) : cheapSat(u);
        y1_ += g_ * (u  - y1_);
        y2_ += g_ * (y1_ - y2_);
        y3_ += g_ * (y2_ - y3_);
        y4_ += g_ * (y3_ - y4_);
        y1_ = flushDenorm(y1_);
        y2_ = flushDenorm(y2_);
        y3_ = flushDenorm(y3_);
        y4_ = flushDenorm(y4_);
        float y = y4_;
        if (slope_ == k12) y = y2_;
        else if (slope_ == k18) y = y3_;
        y *= ladder_comp_;
        return sanitize(y);
    }

    Mode modeOf() const { return mode_; }

public:
    // Mode is a process-time switch (LPF/BPF/HPF/Peak) independent of slope.
    void setMode(int mode) { mode_ = (Mode)clamp(mode, 0, 3); }
    int  mode() const { return (int)mode_; }

private:
    float sr_ = 44100.0f, nyq_ = 20000.0f;
    float fc_ = 1000.0f, reso_ = 0.0f, hpf_hz_ = 0.0f;
    Slope slope_ = k12;
    Topology topo_ = kSvf;
    Mode mode_ = kLPF;
    Quality quality_ = kFull;

    // SVF 1
    float k_ = 1.414f, a1_ = 0, a2_ = 0, a3_ = 0;
    float ic1_ = 0, ic2_ = 0;
    // SVF 2 (24 dB)
    float k2_ = 1.414f, b1_ = 0, b2_ = 0, b3_ = 0;
    float jc1_ = 0, jc2_ = 0;
    // 18 dB tracking one-pole
    float g1_ = 0.5f, lp1_ = 0, hp1_ = 0;
    // Ladder
    float g_ = 0, reso_k_ = 0, ladder_comp_ = 1;
    float y1_ = 0, y2_ = 0, y3_ = 0, y4_ = 0;
    // Separate HPF
    bool  hpf_on_ = false;
    float hpf_g_ = 0, hpf_z_ = 0;
};

} // namespace dsp
} // namespace purezen

#endif // PUREZEN_DSP_SLOPE_FILTER_H
