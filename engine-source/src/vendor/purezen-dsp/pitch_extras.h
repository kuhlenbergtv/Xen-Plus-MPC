#ifndef PUREZEN_DSP_PITCH_EXTRAS_H
#define PUREZEN_DSP_PITCH_EXTRAS_H

// Pitch extras — stretch-tune curves, random pitch depth, stereo detune,
// soft-pedal (CC67) level and brightness, and pitch-bend Catch / Last
// modes. All control-rate, no allocation. Covers SPEC 5.4.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies. Not affiliated with Roland.

#include "detail.h"

namespace purezen {
namespace dsp {

// ---------------------------------------------------------------------------
// Stretch tune. Curve 0 is off (0 cents). Curves 1–3 are odd functions
// of (note − 60) that flatten the bass and sharpen the treble:
//
//   x     = (midi − 60) / 48          // −1 at MIDI 12, +1 at MIDI 108
//   cents = a x^3 + b x
//
//   curve 1 (mild):   a =  6, b = 2     → C8 = +8 ¢,  C1 ≈ −4.03 ¢
//   curve 2 (medium): a = 12, b = 4     → C8 = +16 ¢, C1 ≈ −8.06 ¢
//   curve 3 (strong): a = 24, b = 8     → C8 = +32 ¢, C1 ≈ −16.13 ¢
//
// C4 (MIDI 60) is always 0. Values are exact (same polynomial the tests
// use). midi may be fractional (portamento, pitch envelope).
// ---------------------------------------------------------------------------
inline float stretchCents(float midi, int curve) {
    curve = clamp(curve, 0, 3);
    if (curve <= 0) return 0.0f;
    midi = sanitize(midi);
    const float x = (midi - 60.0f) / 48.0f;
    // Depths 1, 2, 4 (not 1, 2, 3) so curve 3 is a true "strong" step.
    const float s = (float)(1 << (curve - 1));
    const float a = 6.0f * s;
    const float b = 2.0f * s;
    return (a * x * x + b) * x;
}

// ---------------------------------------------------------------------------
// Random pitch depth, 0..1200 cents, rolled per note. Uniform in
// [−depth, +depth], deterministic given the seed, 0 when depth is 0.
// ---------------------------------------------------------------------------
struct RandomPitch {
    void setDepth(float cents) {
        depth_ = clampf(sanitize(cents), 0.0f, 1200.0f);
    }
    float depth() const { return depth_; }

    // Same seed and depth → same cents. Result is always in [−depth, +depth].
    float noteOn(std::uint32_t seed) {
        if (depth_ <= 0.0f) {
            last_ = 0.0f;
            return 0.0f;
        }
        std::uint32_t x = seed * 1664525u + 1013904223u;
        x ^= x >> 13;
        x *= 1274126177u;
        // 0..1 exclusive of 1, then map to [−1, 1].
        const float u01 = (float)(x >> 8) * (1.0f / 16777216.0f); // 24-bit
        const float bipolar = u01 * 2.0f - 1.0f;
        last_ = clampf(bipolar, -1.0f, 1.0f) * depth_;
        return last_;
    }
    float last() const { return last_; }

private:
    float depth_ = 0;
    float last_  = 0;
};

// ---------------------------------------------------------------------------
// Stereo detune helper. cents in −50..+50 (SPEC 5.4). Left gets −cents/2,
// right gets +cents/2, so the centre pitch is unchanged.
// ---------------------------------------------------------------------------
inline void stereoDetune(float cents, float& leftCents, float& rightCents) {
    cents = clampf(sanitize(cents), -50.0f, 50.0f);
    leftCents  = -0.5f * cents;
    rightCents =  0.5f * cents;
}

// ---------------------------------------------------------------------------
// Soft pedal, CC 67. Level sense 0..100 (SPEC 5.4). Continuous CC (0..1)
// scales both a level gain and a brightness (cutoff) scaler:
//
//   levelGain   = 1 − 0.50 · (sense/100) · cc     // −6 dB at max
//   brightness  = 1 − 0.35 · (sense/100) · cc     // cutoff ×0.65 at max
// ---------------------------------------------------------------------------
struct SoftPedal {
    void setSense(float sense0to100) {
        sense_ = clampf(sanitize(sense0to100), 0.0f, 100.0f);
        recompute();
    }
    void setCc(float cc01) {
        cc_ = clampf(sanitize(cc01), 0.0f, 1.0f);
        recompute();
    }
    // MIDI 0..127 convenience.
    void setCcInt(int cc) { setCc((float)clamp(cc, 0, 127) / 127.0f); }

    float sense()      const { return sense_; }
    float cc()         const { return cc_; }
    float levelGain()  const { return level_; }
    float brightness() const { return bright_; }
    // Level in dB (0 at rest, down to −6 at max sense and CC).
    float levelDb()    const {
        return (level_ > 1.0e-8f) ? 20.0f * std::log10(level_) : -120.0f;
    }

private:
    void recompute() {
        const float a = (sense_ / 100.0f) * cc_;
        level_  = 1.0f - 0.50f * a;
        bright_ = 1.0f - 0.35f * a;
    }
    float sense_  = 0;
    float cc_     = 0;
    float level_  = 1;
    float bright_ = 1;
};

// ---------------------------------------------------------------------------
// Pitch bend, with Normal, Catch, Last, and Catch+Last modes (SPEC 5.4).
//
//   Normal    — every voice follows the wheel immediately.
//   Catch     — a new note starts at centre (0) and only follows the
//               wheel once the wheel passes through centre.
//   Last      — only the most recently noteOn()'d voice follows the
//               wheel; earlier voices freeze at the value they had when
//               they lost "last" status.
//   CatchLast — Last, and the last voice also uses Catch.
//
// Range: up/down 0..48 semitones, fine up/down 0..100 cents. Fixed 32
// voice slots, no allocation. Wheel is −1..1.
// ---------------------------------------------------------------------------
struct PitchBend {
    enum Mode : int { kNormal = 0, kCatch = 1, kLast = 2, kCatchLast = 3 };
    static constexpr int kMaxVoices = 32;

    PitchBend() { reset(); }

    void reset() {
        mode_   = kNormal;
        up_     = 2.0f;
        down_   = 2.0f;
        wheel_  = 0;
        prev_   = 0;
        lastId_ = -1;
        for (int i = 0; i < kMaxVoices; ++i) {
            v_[i].active = false;
            v_[i].caught = true;
            v_[i].applied = 0;
        }
    }

    void setMode(int mode) { mode_ = (Mode)clamp(mode, 0, 3); }
    int  mode() const { return (int)mode_; }

    void setRange(float upSemi, float downSemi,
                  float fineUpCents = 0.0f, float fineDownCents = 0.0f) {
        up_   = clampf(sanitize(upSemi),   0.0f, 48.0f)
              + clampf(sanitize(fineUpCents),   0.0f, 100.0f) / 100.0f;
        down_ = clampf(sanitize(downSemi), 0.0f, 48.0f)
              + clampf(sanitize(fineDownCents), 0.0f, 100.0f) / 100.0f;
        // Re-apply to voices that are currently following, so a live
        // range change is heard. Frozen (Last) voices stay frozen.
        for (int i = 0; i < kMaxVoices; ++i) {
            if (!v_[i].active) continue;
            if (isFollowing(i) && v_[i].caught)
                v_[i].applied = wheelToSemi(wheel_);
        }
    }

    // Call when the wheel moves. bipolar is −1..1.
    void setWheel(float bipolar) {
        prev_  = wheel_;
        wheel_ = clampf(sanitize(bipolar), -1.0f, 1.0f);
        const bool crossed = (prev_ * wheel_ <= 0.0f) || (std::fabs(wheel_) < 1.0e-5f);
        for (int i = 0; i < kMaxVoices; ++i) {
            if (!v_[i].active) continue;
            if (!isFollowing(i)) continue;
            if (!v_[i].caught && crossed) v_[i].caught = true;
            if (v_[i].caught) v_[i].applied = wheelToSemi(wheel_);
        }
    }
    float wheel() const { return wheel_; }

    // Mark voiceId as the last-played note. In Catch modes the voice
    // starts at 0 unless the wheel is already at centre.
    void noteOn(int voiceId) {
        if (voiceId < 0 || voiceId >= kMaxVoices) return;
        // The previous last-voice freezes at its current applied value.
        lastId_ = voiceId;
        Voice& v = v_[voiceId];
        v.active = true;
        const bool catchMode = (mode_ == kCatch || mode_ == kCatchLast);
        if (catchMode) {
            v.caught  = (std::fabs(wheel_) < 1.0e-5f);
            v.applied = v.caught ? wheelToSemi(wheel_) : 0.0f;
        } else {
            v.caught  = true;
            v.applied = isFollowing(voiceId) ? wheelToSemi(wheel_) : 0.0f;
        }
    }

    void noteOff(int voiceId) {
        if (voiceId < 0 || voiceId >= kMaxVoices) return;
        v_[voiceId].active = false;
        // lastId_ stays: "last" is last-started, even after release,
        // until a newer noteOn.
    }

    // Applied bend in semitones for this voice (signed: up positive).
    float semitones(int voiceId) const {
        if (voiceId < 0 || voiceId >= kMaxVoices) return 0.0f;
        return v_[voiceId].applied;
    }

    bool  caught(int voiceId) const {
        if (voiceId < 0 || voiceId >= kMaxVoices) return true;
        return v_[voiceId].caught;
    }
    int   lastVoice() const { return lastId_; }
    float rangeUp()   const { return up_; }
    float rangeDown() const { return down_; }

private:
    bool isFollowing(int id) const {
        if (mode_ == kNormal || mode_ == kCatch) return true;
        return id == lastId_; // Last / CatchLast
    }
    float wheelToSemi(float w) const {
        return (w >= 0.0f) ? w * up_ : w * down_;
    }

    struct Voice {
        bool  active  = false;
        bool  caught  = true;
        float applied = 0;
    };

    Mode  mode_   = kNormal;
    float up_     = 2, down_ = 2;
    float wheel_  = 0, prev_ = 0;
    int   lastId_ = -1;
    Voice v_[kMaxVoices];
};

} // namespace dsp
} // namespace purezen

#endif // PUREZEN_DSP_PITCH_EXTRAS_H
