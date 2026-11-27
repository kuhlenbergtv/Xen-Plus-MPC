#ifndef PUREZEN_DSP_FXM_PCM_H
#define PUREZEN_DSP_FXM_PCM_H

// FxmPcm — PCM oscillator with four distinct FXM colour spectra, stereo
// L/R wave views, and a PCM-sync slave reset. Sample storage stays in the
// bank; this only reads SampleView. Original names.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies. Not affiliated with Roland.

#include "detail.h"
#include "drum_kit.h"

namespace purezen {
namespace dsp {

struct FxmPcm {
    enum Quality : int { kFull = 0, kEco = 1 };

    void prepare(double sampleRate) {
        sr_ = (float)clampSr(sampleRate);
        reset();
    }

    void setQuality(Quality q) { quality_ = q; }
    Quality quality() const { return quality_; }

    // Non-owning views. An empty right view plays the left wave in both
    // channels (mono). The engine can expose these to a wave view.
    void setWaveL(SampleView w) { waveL_ = w; }
    void setWaveR(SampleView w) { waveR_ = w; }
    SampleView waveL() const { return waveL_; }
    SampleView waveR() const { return waveR_; }
    bool stereo() const { return waveR_.data && waveR_.frames > 1; }

    // Playback pitch in Hz. If <= 0, play the wave at its recorded root.
    void setPitchHz(float hz) { pitch_hz_ = sanitize(hz); }
    void setGain(float g) { gain_ = clampf(sanitize(g), 0.0f, 4.0f); }

    // FXM: colour 1–4, depth 0–16. Colour 1 is a mild 1.5× sine; 2 is
    // brighter even harmonics; 3 is odd/square-like; 4 is inharmonic.
    void setFxm(bool on, int color, float depth) {
        fxm_on_ = on;
        color_ = clamp(color, 1, 4);
        depth_ = clampf(sanitize(depth), 0.0f, 16.0f);
    }
    int   color() const { return color_; }
    float depth() const { return depth_; }
    bool  fxmOn() const { return fxm_on_; }

    void noteOn() {
        pos_ = 0.0;
        fxm_ph_ = 0.0f;
        active_ = true;
        finished_ = false;
        updateStep_();
    }

    // PCM-sync slave: snap playback (and the FXM phase) to the loop start,
    // or to 0 for a one-shot wave. Call when the master oscillator wraps.
    void syncReset() {
        const SampleView& w = waveL_;
        if (w.looped()) pos_ = (double)w.loopStart;
        else            pos_ = 0.0;
        fxm_ph_ = 0.0f;
        if (w.data && w.frames > 1) {
            active_ = true;
            finished_ = false;
        }
        updateStep_();
    }

    void reset() {
        pos_ = 0.0;
        fxm_ph_ = 0.0f;
        base_step_ = 1.0;
        active_ = false;
        finished_ = true;
        lastL_ = lastR_ = 0.0f;
    }

    void tick(float& outL, float& outR) {
        if (!active_ || !waveL_.data || waveL_.frames < 2) {
            active_ = false;
            finished_ = true;
            outL = outR = 0.0f;
            lastL_ = lastR_ = 0.0f;
            return;
        }

        double step = base_step_;
        if (fxm_on_ && depth_ > 0.0f) {
            const float mod = colorMod_(color_, fxm_ph_);
            const float amt = 0.0125f * depth_;
            step *= (double)(1.0f + amt * mod);
            if (!(step > 0.0) || !std::isfinite((float)step)) step = base_step_;
            const float playHz = playHz_();
            const float ratio = colorRatio_(color_);
            fxm_ph_ = wrapPhase(fxm_ph_ + ratio * playHz / (sr_ > 0.0f ? sr_ : 44100.0f));
        }

        const bool eco = (quality_ == kEco);
        float sL = read_(waveL_, pos_, eco, /*stopOnEnd*/true);
        float sR;
        if (stereo()) {
            // Shared phase, independent wave. End-of-wave is driven by L.
            sR = read_(waveR_, pos_, eco, /*stopOnEnd*/false);
        } else {
            sR = sL;
        }
        pos_ += step;
        sL = sanitize(sL * gain_);
        sR = sanitize(sR * gain_);
        outL = lastL_ = sL;
        outR = lastR_ = sR;
        if (finished_) active_ = false;
    }

    float lastL() const { return lastL_; }
    float lastR() const { return lastR_; }
    double position() const { return pos_; }
    bool   finished() const { return finished_ || !active_; }
    bool   active() const { return active_; }

private:
    static float colorRatio_(int c) {
        switch (c) {
            case 1: return 1.50f;
            case 2: return 2.00f;
            case 3: return 3.00f;
            default: return 2.732f;
        }
    }

    static float colorMod_(int c, float ph) {
        switch (c) {
            case 1:
                return sin01(ph);
            case 2:
                return 0.70f * sin01(ph) + 0.30f * sin01(wrapPhase(ph + ph));
            case 3: {
                float s = sin01(ph);
                s += 0.33f * sin01(wrapPhase(ph * 3.0f));
                s += 0.20f * sin01(wrapPhase(ph * 5.0f));
                return clampf(s * 0.70f, -1.0f, 1.0f);
            }
            default: {
                float s = sin01(ph);
                s += 0.55f * sin01(wrapPhase(ph * 1.41421356f));
                s += 0.25f * sin01(wrapPhase(ph * 2.732f));
                s = clampf(s, -1.2f, 1.2f);
                if (s > 1.0f) s = 2.0f - s;
                if (s < -1.0f) s = -2.0f - s;
                return clampf(s, -1.0f, 1.0f);
            }
        }
    }

    float playHz_() const {
        const float root = (waveL_.rootHz > 1.0f) ? waveL_.rootHz : 440.0f;
        if (pitch_hz_ > 1.0f && std::isfinite(pitch_hz_)) return pitch_hz_;
        return root;
    }

    void updateStep_() {
        const SampleView& w = waveL_;
        const float root = (w.rootHz > 1.0f) ? w.rootHz : 440.0f;
        const float srcSr = (w.sampleRate > 1.0f) ? w.sampleRate : 44100.0f;
        const float hz = playHz_();
        base_step_ = (double)(hz / root) * ((double)srcSr / (double)sr_);
        if (!(base_step_ > 0.0) || !std::isfinite((float)base_step_))
            base_step_ = (double)srcSr / (double)sr_;
    }

    static float interpolate_(const SampleView& w, double pos, bool eco) {
        if (!w.data || w.frames < 2) return 0.0f;
        const int ch = std::max(1, w.channels);
        const int last = w.frames - 1;
        if (pos < 0.0) pos = 0.0;
        const int i0 = (int)pos;
        if (i0 >= last) return w.data[(std::size_t)last * (std::size_t)ch];
        if (eco) return w.data[(std::size_t)i0 * (std::size_t)ch];
        const int i1 = i0 + 1;
        const float frac = (float)(pos - (double)i0);
        const float a = w.data[(std::size_t)i0 * (std::size_t)ch];
        const float b = w.data[(std::size_t)i1 * (std::size_t)ch];
        return a + (b - a) * frac;
    }

    float read_(const SampleView& w, double pos, bool eco, bool stopOnEnd) {
        if (!w.data || w.frames < 2) return 0.0f;
        const int last = w.frames - 1;
        if (w.looped()) {
            const double ls = (double)w.loopStart;
            const double le = (double)std::min(w.loopEnd, w.frames);
            if (pos >= le && le > ls + 1.0)
                pos = ls + std::fmod(pos - ls, le - ls);
        } else if (pos >= (double)last) {
            if (stopOnEnd) {
                finished_ = true;
                active_ = false;
            }
            return w.data[(std::size_t)last * (std::size_t)std::max(1, w.channels)];
        }
        return interpolate_(w, pos, eco);
    }

    float      sr_ = 44100.0f;
    Quality    quality_ = kFull;
    SampleView waveL_{}, waveR_{};
    float      pitch_hz_ = 0.0f;
    float      gain_ = 1.0f;
    bool       fxm_on_ = false;
    int        color_ = 1;
    float      depth_ = 0.0f;
    double     pos_ = 0.0;
    double     base_step_ = 1.0;
    float      fxm_ph_ = 0.0f;
    float      lastL_ = 0.0f, lastR_ = 0.0f;
    bool       active_ = false;
    bool       finished_ = true;
};

} // namespace dsp
} // namespace purezen

#endif // PUREZEN_DSP_FXM_PCM_H
