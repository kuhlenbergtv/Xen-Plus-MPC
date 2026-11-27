#ifndef PUREZEN_DSP_AMP_SPACE_H
#define PUREZEN_DSP_AMP_SPACE_H

// AmpSpace — random / alternate / keyfollow pan, plus a level bias.
// HoldFlags — damper-free, redamper, and receive flags for bend / expr /
// hold / redamper. Both are control-rate / note-on only. Original names.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies. Not affiliated with Roland.

#include "detail.h"

namespace purezen {
namespace dsp {

struct AmpSpace {
    enum PanMode : int { kFixed = 0, kRandom = 1, kAlternate = 2, kKeyfollow = 3 };

    void reset() {
        mode_ = kFixed;
        base_ = 0.0f;
        rand_depth_ = 0.0f;
        keyfollow_ = 0.0f;
        bias_db_ = 0.0f;
        bias_pos_ = 0.0f;
        pan_ = 0.0f;
        alt_ = 1.0f;
        gL_ = gR_ = 0.70710678f;
        bias_g_ = 1.0f;
    }

    void setMode(int mode) { mode_ = (PanMode)clamp(mode, 0, 3); }
    PanMode mode() const { return mode_; }

    // Base pan, −64..+63 (same units as DrumKey / tone pan).
    void setPan(float panM64) { base_ = clampf(sanitize(panM64), -64.0f, 63.0f); }

    // Random depth, 0..100: at 100 a note can land anywhere from hard L to R.
    void setRandomDepth(float depth0100) {
        rand_depth_ = clampf(sanitize(depth0100), 0.0f, 100.0f);
    }

    // Pan keyfollow, −100..+100. +100 is hard-right two octaves above C4.
    void setKeyfollow(float kfM100) {
        keyfollow_ = clampf(sanitize(kfM100), -100.0f, 100.0f);
    }

    // Level bias in −100..+100 (±12 dB) and an extra pan shift −64..+63.
    void setBias(float levelM100, float posM64) {
        const float lv = clampf(sanitize(levelM100), -100.0f, 100.0f);
        bias_db_ = lv * 0.12f;
        bias_pos_ = clampf(sanitize(posM64), -64.0f, 63.0f);
        bias_g_ = dbToGain(bias_db_);
    }

    // Call on note-on (control rate). `seed` is used only in random mode.
    void noteOn(int midi, std::uint32_t seed = 1u) {
        float p = base_ / 63.0f; // −1..1 roughly
        if (mode_ == kRandom) {
            std::uint32_t x = seed ? seed : 1u;
            x *= 0x9E3779B9u;
            x ^= x << 13;
            x ^= x >> 17;
            x ^= x << 5;
            x *= 0x85EBCA6Bu;
            const float u = (float)(x >> 8) * (1.0f / 16777216.0f); // 0..1
            p += (u * 2.0f - 1.0f) * (rand_depth_ * 0.01f);
        } else if (mode_ == kAlternate) {
            p *= alt_;
            alt_ = -alt_;
        } else if (mode_ == kKeyfollow) {
            const float kf = keyfollow_ * 0.01f;
            p += clampf(((float)midi - 60.0f) / 24.0f * kf, -1.0f, 1.0f);
        }
        p += bias_pos_ / 63.0f;
        pan_ = clampf(p, -1.0f, 1.0f);
        const float ang = (pan_ + 1.0f) * 0.25f * kPi;
        gL_ = std::cos(ang);
        gR_ = std::sin(ang);
        bias_g_ = dbToGain(bias_db_);
    }

    float pan() const { return pan_; }          // −1..1 after noteOn
    float gainL() const { return gL_ * bias_g_; }
    float gainR() const { return gR_ * bias_g_; }
    float biasGain() const { return bias_g_; }

    void apply(float& L, float& R) const {
        const float inL = L, inR = R;
        L = inL * gainL();
        R = inR * gainR();
    }

private:
    PanMode mode_ = kFixed;
    float base_ = 0.0f;
    float rand_depth_ = 0.0f;
    float keyfollow_ = 0.0f;
    float bias_db_ = 0.0f;
    float bias_pos_ = 0.0f;
    float pan_ = 0.0f;
    float alt_ = 1.0f;
    float gL_ = 0.70710678f, gR_ = 0.70710678f;
    float bias_g_ = 1.0f;
};

struct HoldFlags {
    void reset() {
        recv_bend_ = recv_expr_ = recv_hold_ = true;
        recv_redamper_ = true;
        damper_free_ = false;
        sustain_ = false;
        gate_ = false;
        held_ = false;
        releasing_ = false;
        redamper_fired_ = false;
    }

    void setRecvBend(bool v) { recv_bend_ = v; }
    void setRecvExpr(bool v) { recv_expr_ = v; }
    void setRecvHold(bool v) { recv_hold_ = v; }
    void setRecvRedamper(bool v) { recv_redamper_ = v; }
    void setDamperFree(bool v) { damper_free_ = v; }

    bool recvBend() const { return recv_bend_; }
    bool recvExpr() const { return recv_expr_; }
    bool recvHold() const { return recv_hold_; }
    bool recvRedamper() const { return recv_redamper_; }
    bool damperFree() const { return damper_free_; }

    void noteOn() {
        gate_ = true;
        held_ = shouldHold();
        releasing_ = false;
        redamper_fired_ = false;
    }

    // Note-off: stay in sustain when hold is received, the pedal is down,
    // and this partial is not damper-free. Otherwise enter release.
    void noteOff() {
        gate_ = false;
        if (shouldHold()) {
            held_ = true;
            releasing_ = false;
        } else {
            held_ = false;
            releasing_ = true;
        }
    }

    // CC64 (or the engine's hold line). A rising edge during release, with
    // redamper received and damper-free off, catches the voice back into hold.
    void setSustain(bool on) {
        const bool was = sustain_;
        sustain_ = on;
        if (on && !was && releasing_ && !gate_ && canRedamper_()) {
            held_ = true;
            releasing_ = false;
            redamper_fired_ = true;
        }
        if (!on && was) {
            redamper_fired_ = false;
            if (!gate_ && held_) {
                held_ = false;
                releasing_ = true;
            }
        }
    }

    bool sustain() const { return sustain_; }
    bool gate() const { return gate_; }
    bool held() const { return held_; }
    bool releasing() const { return releasing_ && !held_; }
    bool shouldRelease() const { return !gate_ && !held_; }
    bool shouldHold() const { return recv_hold_ && !damper_free_ && sustain_; }
    bool redamperFired() const { return redamper_fired_; }

    // Engine: after applying a rising-edge redamper, clear the one-shot flag
    // (or just test it once per CC).
    void clearRedamperFired() { redamper_fired_ = false; }

private:
    bool canRedamper_() const {
        return recv_redamper_ && recv_hold_ && !damper_free_;
    }

    bool recv_bend_ = true, recv_expr_ = true, recv_hold_ = true;
    bool recv_redamper_ = true;
    bool damper_free_ = false;
    bool sustain_ = false;
    bool gate_ = false, held_ = false, releasing_ = false;
    bool redamper_fired_ = false;
};

} // namespace dsp
} // namespace purezen

#endif // PUREZEN_DSP_AMP_SPACE_H
