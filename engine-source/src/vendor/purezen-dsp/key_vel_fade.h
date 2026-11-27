#ifndef PUREZEN_DSP_KEY_VEL_FADE_H
#define PUREZEN_DSP_KEY_VEL_FADE_H

// KeyVelFade — key-range and velocity-range crossfades (SPEC 5.1).
// PhaseLock  — phase-lock and note-on phase reset across partials (SPEC 5.3).
// PartialDelay — delayed start / hold / key-off modes, with optional
//                tempo-sync (SPEC 5.3). Times 0..1023 use envSec; synced
//                times use note values 1/64T–2.
// Original algorithms. SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies. Not affiliated with Roland.

#include "detail.h"

namespace purezen {
namespace dsp {

// ---------------------------------------------------------------------------
// Key / velocity range with inward fade widths. Linear ramps, same shape
// as DrumKit::layerVelGain, so overlapping partials crossfade consistently.
// ---------------------------------------------------------------------------
struct KeyVelFade {
    void setKey(int lo, int hi, int fadeLo, int fadeHi) {
        keyLo_    = clamp(lo, 0, 127);
        keyHi_    = clamp(hi, 0, 127);
        if (keyHi_ < keyLo_) { int t = keyLo_; keyLo_ = keyHi_; keyHi_ = t; }
        keyFadeLo_ = clamp(fadeLo, 0, 127);
        keyFadeHi_ = clamp(fadeHi, 0, 127);
    }
    void setVel(int lo, int hi, int fadeLo, int fadeHi) {
        velLo_    = clamp(lo, 1, 127);
        velHi_    = clamp(hi, 1, 127);
        if (velHi_ < velLo_) { int t = velLo_; velLo_ = velHi_; velHi_ = t; }
        velFadeLo_ = clamp(fadeLo, 0, 127);
        velFadeHi_ = clamp(fadeHi, 0, 127);
    }

    int keyLo()    const { return keyLo_; }
    int keyHi()    const { return keyHi_; }
    int velLo()    const { return velLo_; }
    int velHi()    const { return velHi_; }
    int keyFadeLo() const { return keyFadeLo_; }
    int keyFadeHi() const { return keyFadeHi_; }
    int velFadeLo() const { return velFadeLo_; }
    int velFadeHi() const { return velFadeHi_; }

    float keyGain(int midi) const {
        if (midi < keyLo_ || midi > keyHi_) return 0.0f;
        float g = 1.0f;
        if (keyFadeLo_ > 0) {
            const int a = keyLo_;
            const int b = keyLo_ + keyFadeLo_;
            if (midi < b)
                g *= clampf((float)(midi - a) / (float)std::max(1, b - a), 0.0f, 1.0f);
        }
        if (keyFadeHi_ > 0) {
            const int b = keyHi_;
            const int a = keyHi_ - keyFadeHi_;
            if (midi > a)
                g *= clampf((float)(b - midi) / (float)std::max(1, b - a), 0.0f, 1.0f);
        }
        return g;
    }

    float velGain(int vel) const {
        vel = clamp(vel, 1, 127);
        if (vel < velLo_ || vel > velHi_) return 0.0f;
        float g = 1.0f;
        if (velFadeLo_ > 0) {
            const int a = velLo_;
            const int b = velLo_ + velFadeLo_;
            if (vel < b)
                g *= clampf((float)(vel - a) / (float)std::max(1, b - a), 0.0f, 1.0f);
        }
        if (velFadeHi_ > 0) {
            const int b = velHi_;
            const int a = velHi_ - velFadeHi_;
            if (vel > a)
                g *= clampf((float)(b - vel) / (float)std::max(1, b - a), 0.0f, 1.0f);
        }
        return g;
    }

    // Per-note gain: product of the two curves. 0 outside either range.
    float gain(int midi, int vel) const { return keyGain(midi) * velGain(vel); }
    bool  inRange(int midi, int vel) const { return gain(midi, vel) > 0.0f; }

private:
    int keyLo_ = 0,  keyHi_ = 127, keyFadeLo_ = 0, keyFadeHi_ = 0;
    int velLo_ = 1,  velHi_ = 127, velFadeLo_ = 0, velFadeHi_ = 0;
};

// ---------------------------------------------------------------------------
// Phase-lock and note-on phase reset for up to 4 (or more) partials.
// ---------------------------------------------------------------------------
struct PhaseLock {
    static constexpr int kMaxPartials = 4;

    void setEnabled(bool on)     { locked_ = on; }
    void setResetOnNote(bool on) { reset_  = on; }
    void setResetPhase(float p)  { resetPhase_ = wrapPhase(sanitize(p)); }
    bool enabled()     const { return locked_; }
    bool resetOnNote() const { return reset_; }
    float resetPhase() const { return resetPhase_; }

    // Fill phases[0..n). n is clamped to kMaxPartials if you pass a
    // larger count; the engine typically has four partials.
    //
    //   locked + reset     : every partial gets resetPhase_ (default 0)
    //   locked + free-run  : every partial gets phases[0] (shared)
    //   unlocked + reset   : every partial gets a per-partial reset
    //                        (resetPhase_, or a seeded random if randomize)
    //   unlocked + free-run: phases are left as the caller passed them
    void noteOn(float* phases, int n, std::uint32_t seed = 0, bool randomize = false) {
        if (!phases || n <= 0) return;
        n = clamp(n, 1, 32);
        if (locked_) {
            const float p = reset_ ? resetPhase_
                                   : wrapPhase(sanitize(phases[0]));
            for (int i = 0; i < n; ++i) phases[i] = p;
            shared_ = p;
            return;
        }
        if (reset_) {
            if (randomize) {
                std::uint32_t x = seed * 1664525u + 1013904223u;
                for (int i = 0; i < n; ++i) {
                    x = x * 1664525u + 1013904223u;
                    phases[i] = (float)(x >> 16) / 65536.0f;
                }
            } else {
                for (int i = 0; i < n; ++i) phases[i] = resetPhase_;
            }
            shared_ = phases[0];
            return;
        }
        // Free-running, unlocked: leave phases alone.
        shared_ = wrapPhase(sanitize(phases[0]));
    }

    float sharedPhase() const { return shared_; }

private:
    bool  locked_ = false;
    bool  reset_  = true;
    float resetPhase_ = 0;
    float shared_ = 0;
};

// ---------------------------------------------------------------------------
// Partial delay. Modes:
//   Normal        — silent until Delay after note-on; a note-off during
//                   the wait cancels the sound.
//   Hold          — like Normal, but a note-off during the wait does not
//                   cancel: the delayed attack still happens (guitar-noise
//                   / arpeggio-like stagger). heldThrough() is true if the
//                   key was already released when the sound started, so
//                   the envelope can go straight to release.
//   KeyOffNormal  — silent while held; Delay is measured from note-off,
//                   then the sound starts (key-off sample).
//   KeyOffDecay   — sounds from note-on; after note-off, stays at sustain
//                   for Delay, then enterDecay() becomes true so the
//                   envelope can start T4.
// Tempo-sync uses note values 1/64T–2; free times use envSec(0..1023).
// ---------------------------------------------------------------------------
struct PartialDelay {
    enum Mode : int {
        kNormal = 0,
        kHold = 1,
        kKeyOffNormal = 2,
        kKeyOffDecay = 3
    };

    void prepare(double sampleRate) {
        sr_ = (float)clampSr(sampleRate);
        set(mode_, time_, sync_, bpm_);
    }

    void reset() {
        remain_    = 0;
        sounding_  = false;
        pending_   = false;
        started_   = false;
        released_  = false;
        decayDue_  = false;
        heldThrough_ = false;
        event_     = false;
    }

    // time1023 is 0..1023. When tempoSync is on, it picks a note value
    // 1/64T–2 from a 15-entry table; bpm is in beats per minute.
    void set(int mode, float time1023, bool tempoSync, float bpm) {
        mode_ = (Mode)clamp(mode, 0, 3);
        time_ = clampf(sanitize(time1023), 0.0f, 1023.0f);
        sync_ = tempoSync;
        bpm_  = std::max(1.0f, sanitize(bpm));
        const float sr = sr_ > 0.0f ? sr_ : 44100.0f;
        const float sec = sync_ ? delaySecSync(time_, bpm_) : envSec(time_);
        const int n = (int)std::lround((double)sec * (double)sr);
        delayN_ = n < 0 ? 0 : n;
    }
    void setTimeSec(float sec) {
        sync_ = false;
        const float sr = sr_ > 0.0f ? sr_ : 44100.0f;
        sec = std::max(0.0f, sanitize(sec));
        const int n = (int)std::lround((double)sec * (double)sr);
        delayN_ = n < 0 ? 0 : n;
    }

    // Synced delay time in seconds. 15 note values, 1/64T through 2 whole
    // notes. Public so tests (and the engine) can predict the timing.
    static float delaySecSync(float t1023, float bpm) {
        t1023 = clampf(t1023, 0.0f, 1023.0f);
        // Beats (quarter notes): 1/64T, 1/64, 1/32T, 1/32, 1/16T, 1/16,
        // 1/8T, 1/8, 1/4T, 1/4, 1/4., 1/2, 1/2., 1, 2.
        static const float beats[] = {
            1.0f / 24, 1.0f / 16, 1.0f / 12, 1.0f / 8,  1.0f / 6,
            1.0f / 4,  1.0f / 3,  0.5f,      2.0f / 3,  1.0f,
            1.5f,      2.0f,      3.0f,      4.0f,      8.0f
        };
        int i = (int)std::lround(t1023 / 1023.0f * 14.0f);
        i = clamp(i, 0, 14);
        const float bps = std::max(1.0f, sanitize(bpm)) / 60.0f;
        return beats[i] / bps;
    }

    void noteOn() {
        released_    = false;
        decayDue_    = false;
        started_     = false;
        heldThrough_ = false;
        event_       = false;
        if (mode_ == kKeyOffNormal) {
            sounding_ = false;
            pending_  = false;
            remain_   = 0;
        } else if (mode_ == kKeyOffDecay) {
            sounding_ = true;
            pending_  = false;
            remain_   = 0;
            started_  = true;
        } else {
            remain_   = delayN_;
            sounding_ = (remain_ <= 0);
            pending_  = !sounding_;
            started_  = sounding_;
        }
    }

    void noteOff() {
        released_ = true;
        if (mode_ == kNormal) {
            if (pending_) {
                pending_  = false;
                sounding_ = false;
                remain_   = 0;
            }
        } else if (mode_ == kHold) {
            if (pending_) heldThrough_ = true;
        } else if (mode_ == kKeyOffNormal) {
            remain_   = delayN_;
            pending_  = remain_ > 0;
            sounding_ = (remain_ <= 0);
            started_  = sounding_;
            if (sounding_) event_ = true;
        } else if (mode_ == kKeyOffDecay) {
            remain_  = delayN_;
            pending_ = remain_ > 0;
            if (remain_ <= 0) {
                decayDue_ = true;
                pending_  = false;
                event_    = true;
            }
        }
    }

    // One sample. Returns true on the sample the delayed event fires
    // (sound starts, or key-off-decay becomes due).
    bool tick() {
        event_ = false;
        if (remain_ <= 0) return false;
        --remain_;
        if (remain_ != 0) return false;
        fire();
        return true;
    }

    void tickN(int n) {
        event_ = false;
        if (n <= 0 || remain_ <= 0) return;
        if (n >= remain_) {
            remain_ = 0;
            fire();
        } else {
            remain_ -= n;
        }
    }

    bool  sounding()     const { return sounding_; }
    bool  pending()      const { return pending_; }
    bool  started()      const { return started_; }
    bool  released()     const { return released_; }
    bool  enterDecay()   const { return decayDue_; }
    bool  heldThrough()  const { return heldThrough_; }
    bool  event()        const { return event_; }
    int   delaySamples() const { return delayN_; }
    int   remaining()    const { return remain_; }
    int   mode()         const { return (int)mode_; }

    // Consume the decay-due flag after the engine has started T4.
    void clearDecay() { decayDue_ = false; }

private:
    void fire() {
        event_   = true;
        pending_ = false;
        if (mode_ == kNormal || mode_ == kHold) {
            sounding_ = true;
            started_  = true;
            if (released_ && mode_ == kHold) heldThrough_ = true;
        } else if (mode_ == kKeyOffNormal && released_) {
            sounding_ = true;
            started_  = true;
        } else if (mode_ == kKeyOffDecay && released_) {
            decayDue_ = true;
        }
    }

    float sr_   = 44100.0f;
    float time_ = 0;
    float bpm_  = 120.0f;
    Mode  mode_ = kNormal;
    bool  sync_ = false;
    int   delayN_ = 0;
    int   remain_ = 0;
    bool  sounding_ = false;
    bool  pending_  = false;
    bool  started_  = false;
    bool  released_ = false;
    bool  decayDue_ = false;
    bool  heldThrough_ = false;
    bool  event_    = false;
};

} // namespace dsp
} // namespace purezen

#endif // PUREZEN_DSP_KEY_VEL_FADE_H
