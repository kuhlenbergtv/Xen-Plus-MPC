#ifndef PUREZEN_DSP_ENV4_H
#define PUREZEN_DSP_ENV4_H

// Env4 — four-stage envelope (pitch L0–L4, amp/filter L1–L3).
// Times T1–T4 use the engine's 0..1023 → envSec mapping (~1.5 ms .. 13.5 s).
// Original algorithm. SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies. Not affiliated with Roland.

#include "detail.h"

namespace purezen {
namespace dsp {

struct Env4 {
    enum Stage : int {
        kT1 = 0,
        kT2 = 1,
        kT3 = 2,
        kSustain = 3,
        kT4 = 4,
        kKill = 5,
        kIdle = 6
    };

    enum Style : int { kAmp = 0, kFilter = 1, kPitch = 2 };

    Env4() { reset(); }

    void prepare(double sampleRate) {
        sr_ = (float)clampSr(sampleRate);
        // Default kill fade: 8 ms, always in the required 5–10 ms window.
        setKillMs(8.0f);
        if (stage_ == kIdle && !prepared_) {
            level_ = 0.0f;
        }
        prepared_ = true;
    }

    void setKillMs(float ms) {
        ms = clampf(sanitize(ms), 5.0f, 10.0f);
        kill_n_ = std::max(1, (int)std::lround((double)ms * 0.001 * (double)sr_));
        kill_ms_ = ms;
    }
    float killMs() const { return kill_ms_; }
    int   killSamples() const { return kill_n_; }

    void reset() {
        stage_ = kIdle;
        level_ = 0.0f;
        held_ = false;
        oneshot_ = false;
        legato_ = false;
        adsr_ = false;
        pitch_like_ = false;
        raw_t1_ = 8;
        raw_t2_ = 200;
        raw_t3_ = 250;
        raw_t4_ = 250;
        raw_l0_ = 0;
        raw_l1_ = 1023;
        raw_l2_ = 800;
        raw_l3_ = 900;
        raw_l4_ = 0;
        vel01_ = 1.0f;
        relVel01_ = 0.5f;
        velCurve_ = 0; // FIXED
        levelSens_ = 0;
        t1VelSens_ = 0;
        t4VelSens_ = 0;
        timeKf_ = 0;
        midi_ = 60;
        levelMul_ = 1.0f;
        t1Scale_ = 1.0f;
        t24Scale_ = 1.0f;
        t4VelScale_ = 1.0f;
        n1_ = n2_ = n3_ = n4_ = 1;
        l0_ = l1_ = l2_ = l3_ = l4_ = 0;
        peak_ = 1.0f;
        seg_i_ = 0;
        seg_n_ = 1;
        inv_n_ = 1.0f;
        seg_start_ = 0;
        seg_target_ = 0;
        // prepared_ and sr_ are intentionally left alone.
    }

    // Full 4-stage setup. Safe to call at control rate (live Attack/Release macros).
    // Times are 0..1023. Pitch levels are -511..+511 (L0–L4). Amp/filter levels
    // are 0..1023 (L1–L3); L0 and L4 are forced to 0.
    void setup(float t1, float t2, float t3, float t4,
               float l0, float l1, float l2, float l3, float l4,
               bool adsr, bool pitchLike) {
        raw_t1_ = sanitize(t1);
        raw_t2_ = sanitize(t2);
        raw_t3_ = sanitize(t3);
        raw_t4_ = sanitize(t4);
        raw_l0_ = sanitize(l0);
        raw_l1_ = sanitize(l1);
        raw_l2_ = sanitize(l2);
        raw_l3_ = sanitize(l3);
        raw_l4_ = sanitize(l4);
        adsr_ = adsr;
        pitch_like_ = pitchLike;
        recompute();
        if (stage_ <= kT3 || stage_ == kT4) retargetCurrent();
        else if (stage_ == kSustain) level_ = l3_;
    }

    // Convenience: map a,d,s,r (the current tone.h fields) onto a 4-stage
    // envelope. When adsr is on, T2 is ignored and only L3 is sustain — same
    // as the full setup. When adsr is off, T2 uses `d` and T3 is a short
    // settle to L3 (s), so a 4-param program still has a defined shape.
    void setupAdsr(float a, float d, float s, float r, bool adsr, bool pitchLike) {
        if (adsr) {
            if (pitchLike) setup(a, d, d, r, 0.f, 511.f, 511.f, s, 0.f, true, true);
            else           setup(a, d, d, r, 0.f, 1023.f, 1023.f, s, 0.f, true, false);
        } else {
            if (pitchLike) setup(a, d, std::max(0.f, d * 0.35f), r, 0.f, s, s * 0.5f, s, 0.f, false, true);
            else           setup(a, d, std::max(0.f, d * 0.35f), r, 0.f, 1023.f, (1023.f + s) * 0.5f, s, 0.f, false, false);
        }
    }

    // Velocity and keyfollow. Applied at the next recompute (also called here).
    // vel01 and releaseVel01 are 0..1. curve: 0 = FIXED, 1–7. Sens and KF: -100..100.
    void setVelocity(float vel01, int curve, float levelSens,
                     float t1VelSens, float t4VelSens, float releaseVel01 = 0.5f) {
        vel01_ = clampf(sanitize(vel01), 0.0f, 1.0f);
        relVel01_ = clampf(sanitize(releaseVel01), 0.0f, 1.0f);
        velCurve_ = clamp(curve, 0, 7);
        levelSens_ = clampf(sanitize(levelSens), -100.0f, 100.0f);
        t1VelSens_ = clampf(sanitize(t1VelSens), -100.0f, 100.0f);
        t4VelSens_ = clampf(sanitize(t4VelSens), -100.0f, 100.0f);
        recompute();
        if (stage_ <= kT3 || stage_ == kT4) retargetCurrent();
    }

    // Time keyfollow applies to T2–T4 (not T1), relative to C4 (MIDI 60).
    // +100 halves times two octaves above C4; -100 inverts.
    void setKeyfollow(int midiNote, float timeKf) {
        midi_ = clamp(midiNote, 0, 127);
        timeKf_ = clampf(sanitize(timeKf), -100.0f, 100.0f);
        recompute();
        if (stage_ <= kT3 || stage_ == kT4) retargetCurrent();
    }

    void setOneshot(bool on) { oneshot_ = on; }
    void setLegatoHold(bool on) { legato_ = on; }
    bool oneshot() const { return oneshot_; }
    bool legatoHold() const { return legato_; }

    // Click-free retrigger from the current level (or from L0 if idle + pitch).
    // With legato hold on and the envelope still held (T1–Sustain), this is a
    // no-op so a mono legato note keeps its amplitude. If the previous note
    // is already releasing, we retrigger from the current level — that is
    // what review item 4 asked for (do not re-hold a near-zero sustain).
    void trigger() {
        if (legato_ && held_ && stage_ <= kSustain) return;
        held_ = true;
        const float start = startLevel(true);
        level_ = start;
        beginSegment(kT1, attackTarget(), n1_);
    }

    // Start from L0 (pitch) or 0 (amp/filter), ignoring current level.
    void triggerHard() {
        held_ = true;
        level_ = startLevel(false);
        beginSegment(kT1, attackTarget(), n1_);
    }

    void release() {
        if (!held_ && (stage_ == kT4 || stage_ == kKill || stage_ == kIdle)) return;
        held_ = false;
        if (oneshot_) return; // one-shot ignores note-off; it will enter T4 itself
        if (stage_ == kKill || stage_ == kIdle) return;
        beginSegment(kT4, releaseTarget(), n4_);
    }

    // Fast 5–10 ms fade to 0 for voice steal / CC120 (All Sound Off).
    void kill() {
        held_ = false;
        if (stage_ == kIdle && std::fabs(level_) < 1.0e-6f) {
            level_ = 0.0f;
            return;
        }
        beginSegment(kKill, 0.0f, kill_n_);
    }

    // Immediate silence. Prefer kill() to avoid a click.
    void forceOff() {
        held_ = false;
        level_ = 0.0f;
        stage_ = kIdle;
        seg_i_ = seg_n_ = 1;
    }

    float tick() {
        if (stage_ == kIdle) return 0.0f;
        if (stage_ == kSustain) return level_;

        ++seg_i_;
        const float t = (float)seg_i_ * inv_n_;
        if (stage_ == kKill) {
            // Linear fade — predictable "within kill time" cut.
            const float u = 1.0f - t;
            level_ = seg_start_ * u;
        } else {
            // 4th-power ease-out: exponential-ish, exact at both ends,
            // no per-sample exp(). Fast at the start, settles on the target.
            const float u = 1.0f - t;
            const float uu = u * u;
            const float shaped = 1.0f - uu * uu;
            level_ = seg_start_ + (seg_target_ - seg_start_) * shaped;
        }
        if (!std::isfinite(level_)) {
            forceOff();
            return 0.0f;
        }
        level_ = flushDenorm(level_);
        if (seg_i_ >= seg_n_) {
            level_ = seg_target_;
            advance();
        }
        return level_;
    }

    // Advance n samples. Identical to n calls of tick(); used at kCtrl = 16.
    float tickN(int n) {
        if (n <= 0) return level_;
        for (int i = 0; i < n; ++i) tick();
        return level_;
    }

    float value() const { return level_; }
    int   stage() const { return stage_; }
    bool  idle() const { return stage_ == kIdle && std::fabs(level_) <= 1.0e-4f; }
    bool  sounding() const { return !idle(); }
    bool  held() const { return held_; }
    bool  pitchLike() const { return pitch_like_; }
    bool  adsr() const { return adsr_; }

    // Exposed for tests / integration: computed stage lengths in samples.
    int samplesT1() const { return n1_; }
    int samplesT2() const { return adsr_ ? 0 : n2_; }
    int samplesT3() const { return n3_; }
    int samplesT4() const { return n4_; }
    float levelL0() const { return l0_; }
    float levelL1() const { return l1_; }
    float levelL2() const { return l2_; }
    float levelL3() const { return l3_; }
    float levelL4() const { return l4_; }
    float peak() const { return peak_; }
    float sampleRate() const { return sr_; }

private:
    float startLevel(bool fromCurrent) const {
        if (fromCurrent && stage_ != kIdle) return level_;
        return pitch_like_ ? l0_ : 0.0f;
    }
    float attackTarget() const { return adsr_ ? peak_ : l1_; }
    float releaseTarget() const { return pitch_like_ ? l4_ : 0.0f; }

    void beginSegment(int st, float target, int n) {
        stage_ = st;
        seg_start_ = level_;
        seg_target_ = target;
        seg_n_ = std::max(1, n);
        seg_i_ = 0;
        inv_n_ = 1.0f / (float)seg_n_;
    }

    void retargetCurrent() {
        if (stage_ == kT1) {
            const float prog = (float)seg_i_ / (float)std::max(1, seg_n_);
            const int left = std::max(1, (int)std::lround((1.0f - prog) * (float)n1_));
            beginSegment(kT1, attackTarget(), left);
        } else if (stage_ == kT2 && !adsr_) {
            const float prog = (float)seg_i_ / (float)std::max(1, seg_n_);
            const int left = std::max(1, (int)std::lround((1.0f - prog) * (float)n2_));
            beginSegment(kT2, l2_, left);
        } else if (stage_ == kT3) {
            const float prog = (float)seg_i_ / (float)std::max(1, seg_n_);
            const int left = std::max(1, (int)std::lround((1.0f - prog) * (float)n3_));
            beginSegment(kT3, l3_, left);
        } else if (stage_ == kT4) {
            const float prog = (float)seg_i_ / (float)std::max(1, seg_n_);
            const int left = std::max(1, (int)std::lround((1.0f - prog) * (float)n4_));
            beginSegment(kT4, releaseTarget(), left);
        }
    }

    void advance() {
        switch (stage_) {
            case kT1:
                if (adsr_) beginSegment(kT3, l3_, n3_);
                else       beginSegment(kT2, l2_, n2_);
                break;
            case kT2:
                beginSegment(kT3, l3_, n3_);
                break;
            case kT3:
                if (oneshot_ || !held_) beginSegment(kT4, releaseTarget(), n4_);
                else {
                    stage_ = kSustain;
                    level_ = l3_;
                    seg_i_ = 0;
                    seg_n_ = 1;
                }
                break;
            case kT4:
            case kKill:
                level_ = (stage_ == kKill) ? 0.0f : (pitch_like_ ? l4_ : 0.0f);
                if (stage_ == kKill) level_ = 0.0f;
                stage_ = kIdle;
                held_ = false;
                break;
            default:
                stage_ = kIdle;
                break;
        }
    }

    void recompute() {
        const float vc = velCurve(velCurve_, vel01_);
        // Level sens: +100 → 0 at vel 0, full at vel 1. 0 → no change.
        if (levelSens_ >= 0.0f) {
            levelMul_ = 1.0f + (levelSens_ / 100.0f) * (vc - 1.0f);
        } else {
            levelMul_ = 1.0f + (-levelSens_ / 100.0f) * ((1.0f - vc) - 1.0f);
        }
        levelMul_ = clampf(levelMul_, 0.0f, 2.0f);

        // T1 vel: +100 halves T1 at vel=1, doubles it at vel=0.
        t1Scale_ = std::pow(2.0f, -(t1VelSens_ / 100.0f) * (vc - 0.5f) * 2.0f);

        // Time KF on T2–T4: +100 halves times at MIDI 84 (two octaves above C4).
        const float kf = std::pow(2.0f, -(timeKf_ / 100.0f) * ((float)midi_ - 60.0f) / 24.0f);
        t24Scale_ = kf;

        // T4 also takes release velocity: +100 halves T4 at relVel=1.
        const float rvc = velCurve(velCurve_ == 0 ? 0 : 1, relVel01_);
        t4VelScale_ = std::pow(2.0f, -(t4VelSens_ / 100.0f) * (rvc - 0.5f) * 2.0f);

        const float sr = sr_ > 0.0f ? sr_ : 44100.0f;
        n1_ = envSamples(raw_t1_, t1Scale_, sr);
        n2_ = envSamples(raw_t2_, t24Scale_, sr);
        n3_ = envSamples(raw_t3_, t24Scale_, sr);
        n4_ = envSamples(raw_t4_, t24Scale_ * t4VelScale_, sr);

        if (pitch_like_) {
            auto pn = [this](float l) {
                return clampf(l / 511.0f, -1.0f, 1.0f) * levelMul_;
            };
            l0_ = pn(raw_l0_);
            l1_ = pn(raw_l1_);
            l2_ = pn(raw_l2_);
            l3_ = pn(raw_l3_);
            l4_ = pn(raw_l4_);
            peak_ = levelMul_; // ADSR attack peak is +1, scaled; negatives ignored
            if (adsr_) {
                l3_ = std::max(0.0f, l3_);
                l1_ = peak_;
                l2_ = peak_;
                l4_ = 0.0f;
                n2_ = 0;
            }
        } else {
            auto an = [this](float l) {
                return clampf(l / 1023.0f, 0.0f, 1.0f) * levelMul_;
            };
            l0_ = 0.0f;
            l1_ = an(raw_l1_);
            l2_ = an(raw_l2_);
            l3_ = an(raw_l3_);
            l4_ = 0.0f;
            peak_ = levelMul_;
            if (adsr_) {
                l1_ = peak_;
                l2_ = peak_;
                n2_ = 0;
            }
        }
    }

    float sr_ = 44100.0f;
    float kill_ms_ = 8.0f;
    int   kill_n_ = 353;
    bool  prepared_ = false;

    int   stage_ = kIdle;
    float level_ = 0;
    bool  held_ = false;
    bool  oneshot_ = false;
    bool  legato_ = false;
    bool  adsr_ = false;
    bool  pitch_like_ = false;

    float raw_t1_, raw_t2_, raw_t3_, raw_t4_;
    float raw_l0_, raw_l1_, raw_l2_, raw_l3_, raw_l4_;

    float vel01_, relVel01_, levelSens_, t1VelSens_, t4VelSens_, timeKf_;
    int   velCurve_, midi_;
    float levelMul_, t1Scale_, t24Scale_, t4VelScale_;

    int   n1_, n2_, n3_, n4_;
    float l0_, l1_, l2_, l3_, l4_, peak_;

    int   seg_i_, seg_n_;
    float inv_n_, seg_start_, seg_target_;
};

} // namespace dsp
} // namespace purezen

#endif // PUREZEN_DSP_ENV4_H
