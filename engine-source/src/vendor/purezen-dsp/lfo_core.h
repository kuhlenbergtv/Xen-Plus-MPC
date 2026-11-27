#ifndef PUREZEN_DSP_LFO_CORE_H
#define PUREZEN_DSP_LFO_CORE_H

// LfoCore — fade in/out, offset, rate keyfollow, tempo sync, per-step
// editor data with curves, and key / free / random trigger. Wraps StepLfo
// so existing shapes and the 16-step editor stay in one place. Original
// names. SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies. Not affiliated with Roland.

#include "detail.h"
#include "step_lfo.h"

namespace purezen {
namespace dsp {

struct LfoCore {
    enum Trigger : int { kFree = 0, kKey = 1, kRandom = 2 };

    static constexpr int kMaxSteps = StepLfo::kMaxSteps;

    void prepare(double sampleRate) {
        sr_ = (float)clampSr(sampleRate);
        lfo_.prepare(sr_);
        applyRate_();
        reset();
    }

    void reset() {
        lfo_.reset();
        fade_g_ = (fade_in_sec_ > 1.0e-5f) ? 0.0f : 1.0f;
        fade_inc_ = 0.0f;
        fading_out_ = false;
    }

    // Rate: 0..1023 via lfoHz, optional tempo sync. bpm is used when sync is on.
    void setRate(float r0123, bool sync, float bpm = 120.0f) {
        sync_ = sync;
        bpm_ = (bpm > 1.0f && std::isfinite(bpm)) ? bpm : 120.0f;
        r0123_ = clampf(sanitize(r0123), 0.0f, 1023.0f);
        base_hz_ = lfoHz(r0123_, sync_, bpm_);
        applyRate_();
    }
    void setRateHz(float hz) {
        sync_ = false;
        r0123_ = 0.0f;
        base_hz_ = clampf(sanitize(hz), 0.0f, 80.0f);
        applyRate_();
    }
    void setBpm(float bpm) {
        bpm_ = (bpm > 1.0f && std::isfinite(bpm)) ? bpm : 120.0f;
        if (sync_) {
            base_hz_ = lfoHz(r0123_, true, bpm_);
            applyRate_();
        }
    }
    bool tempoSync() const { return sync_; }
    float rateHz() const { return lfo_.rateHz(); }
    float baseRateHz() const { return base_hz_; }

    // Rate keyfollow: −100..+100, relative to C4. +100 doubles the rate
    // one octave above C4 (and halves it one octave below).
    void setKeyfollow(int midiNote, float kfM100) {
        midi_ = clampf((float)midiNote, 0.0f, 127.0f);
        keyfollow_ = clampf(sanitize(kfM100), -100.0f, 100.0f);
        applyRate_();
    }
    float keyfollow() const { return keyfollow_; }

    // Offset added after fade. −100..100 or −1..1 (same rule as StepLfo).
    void setOffset(float off) {
        float o = sanitize(off);
        if (std::fabs(o) > 1.0f) o *= 0.01f;
        offset_ = clampf(o, -1.0f, 1.0f);
    }
    float offset() const { return offset_; }

    // Fade-in / fade-out times, 0..1023 via envSec (or setFade*Sec).
    void setFadeIn(float t0123) { fade_in_sec_ = envSec(clampf(sanitize(t0123), 0.0f, 1023.0f)); }
    void setFadeOut(float t0123) { fade_out_sec_ = envSec(clampf(sanitize(t0123), 0.0f, 1023.0f)); }
    void setFadeInSec(float sec) { fade_in_sec_ = clampf(sanitize(sec), 0.0f, 16.0f); }
    void setFadeOutSec(float sec) { fade_out_sec_ = clampf(sanitize(sec), 0.0f, 16.0f); }
    float fadeInSec() const { return fade_in_sec_; }
    float fadeOutSec() const { return fade_out_sec_; }
    float fadeGain() const { return fade_g_; }

    void setTriggerMode(int mode) { trig_ = (Trigger)clamp(mode, 0, 2); }
    Trigger triggerMode() const { return trig_; }

    void setSmooth(float amount01, int curve = 0) { lfo_.setSmooth(amount01, curve); }

    // Per-step editor: values in −1..1, curves 0..36 (same table as StepLfo).
    void setSteps(const float* values, int length, const int* curves = nullptr) {
        lfo_.setSteps(values, length, curves);
    }
    void setStep(int i, float value, int curve = 0) { lfo_.setStep(i, value, curve); }
    void setLength(int n) { lfo_.setLength(n); }
    int   length() const { return lfo_.length(); }
    float stepValue(int i) const { return lfo_.stepValue(i); }
    int   stepCurveAt(int i) const { return lfo_.stepCurveAt(i); }

    StepLfo&       editor()       { return lfo_; }
    const StepLfo& editor() const { return lfo_; }

    // Note-on. Restarts fade-in. Phase follows the trigger mode:
    //   kFree   — leave the running phase alone
    //   kKey    — reset phase to 0
    //   kRandom — set phase from `seed`
    void trigger(std::uint32_t seed = 1u) {
        if (trig_ == kKey) {
            lfo_.setKeyTrigger(true);
            lfo_.trigger(seed);
        } else if (trig_ == kRandom) {
            lfo_.setKeyTrigger(false);
            lfo_.trigger(seed ? seed : 1u);
            // Scramble the unit-interval phase from the seed.
            std::uint32_t x = seed ? seed : 1u;
            x ^= x << 13;
            x ^= x >> 17;
            x ^= x << 5;
            lfo_.setPhase((float)(x >> 8) * (1.0f / 16777216.0f));
        } else {
            lfo_.setKeyTrigger(false);
            lfo_.trigger(0);
        }
        startFadeIn_();
    }

    // Note-off. Starts fade-out when fade-out time is > 0; otherwise the
    // LFO keeps running at full gain (engine can still stop modulating).
    void release() {
        if (fade_out_sec_ > 1.0e-5f && sr_ > 0.0f && fade_g_ > 0.0f) {
            fading_out_ = true;
            fade_inc_ = -fade_g_ / (fade_out_sec_ * sr_);
        }
    }

    float tick() {
        const float raw = lfo_.tick();
        if (fade_inc_ != 0.0f) {
            fade_g_ += fade_inc_;
            if (fade_inc_ > 0.0f && fade_g_ >= 1.0f) {
                fade_g_ = 1.0f;
                fade_inc_ = 0.0f;
            } else if (fade_inc_ < 0.0f && fade_g_ <= 0.0f) {
                fade_g_ = 0.0f;
                fade_inc_ = 0.0f;
                fading_out_ = false;
            }
        }
        const float y = raw * fade_g_ + offset_;
        value_ = clampf(sanitize(y), -2.0f, 2.0f);
        return value_;
    }

    float tickN(int n) {
        float y = 0.0f;
        for (int i = 0; i < n; ++i) y = tick();
        return y;
    }

    float value() const { return value_; }
    bool  fadingOut() const { return fading_out_; }

private:
    void applyRate_() {
        const float kf = keyfollow_ * 0.01f;
        float hz = base_hz_;
        if (std::fabs(kf) > 1.0e-6f)
            hz *= centsToRatio((midi_ - 60.0f) * 100.0f * kf);
        if (!(hz >= 0.0f) || !std::isfinite(hz)) hz = 0.0f;
        lfo_.setRateHz(hz);
    }

    void startFadeIn_() {
        fading_out_ = false;
        if (fade_in_sec_ > 1.0e-5f && sr_ > 0.0f) {
            fade_g_ = 0.0f;
            fade_inc_ = 1.0f / (fade_in_sec_ * sr_);
        } else {
            fade_g_ = 1.0f;
            fade_inc_ = 0.0f;
        }
    }

    StepLfo lfo_;
    float sr_ = 44100.0f;
    float base_hz_ = 1.0f;
    float r0123_ = 0.0f;
    float bpm_ = 120.0f;
    float midi_ = 60.0f;
    float keyfollow_ = 0.0f;
    float offset_ = 0.0f;
    float fade_in_sec_ = 0.0f, fade_out_sec_ = 0.0f;
    float fade_g_ = 1.0f, fade_inc_ = 0.0f;
    float value_ = 0.0f;
    bool  sync_ = false;
    bool  fading_out_ = false;
    Trigger trig_ = kKey;
};

} // namespace dsp
} // namespace purezen

#endif // PUREZEN_DSP_LFO_CORE_H
