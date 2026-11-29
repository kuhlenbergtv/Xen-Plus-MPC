#pragma once
// Fourfold engine: up to four partials per tone, VA / PCM / multi-saw / noise,
// filter, envelopes, two LFOs, structure (off/sync/ring/x-mod), unison,
// portamento, a four-slot matrix, and the v0.1 FX seam (chorus, delay, reverb).
// No allocation, locks or I/O in process().
#include "tone.h"
#include "bank.h"
#include "fx.h"
#include "dsp/svf.h"
#include "dsp/math.h"
#include "dsp/smoother.h"
#include "vendor/purezen-dsp/purezen_dsp.h"
#include <cmath>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#include <cstdint>
#include <chrono>

namespace purezen {

// Final output shaper. NaN/Inf must not pass through (comparisons with NaN
// are all false, so a bare clamp would let them through).
inline float softClip(float x) {
    if (!std::isfinite(x)) return 0.0f;
    if (x > 1.5f) x = 1.5f;
    else if (x < -1.5f) x = -1.5f;
    return x - (x * x * x) * (1.0f / 6.75f);
}

inline float envSec(float t /*0-1023*/) {
    t = mpc::dsp::clamp(t, 0.0f, 1023.0f);
    return 0.0015f * std::pow(9000.0f, t / 1023.0f); // ~1.5 ms .. ~13.5 s
}
inline float cutoffHz(float c) {
    c = mpc::dsp::clamp(c, 0.0f, 1023.0f);
    return 20.0f * std::pow(1000.0f, c / 1023.0f);
}
inline float lfoHz(float r, bool sync, float bpm) {
    r = mpc::dsp::clamp(r, 0.0f, 1023.0f);
    if (!sync) return 0.05f * std::pow(400.0f, r / 1023.0f); // 0.05 .. 20 Hz
    // synced: map to note divisions in beats
    static const float beats[] = {
        1.0f/24, 1.0f/16, 1.0f/12, 1.0f/8, 1.0f/6, 1.0f/4,
        1.0f/3, 0.5f, 2.0f/3, 1.0f, 1.5f, 2.0f, 3.0f, 4.0f
    };
    int i = (int)std::lround(r / 1023.0f * 13.0f);
    i = mpc::dsp::clamp(i, 0, 13);
    float bps = std::max(1.0f, bpm) / 60.0f;
    return bps / beats[i];
}
inline float sin01(float p); // defined below
inline float lfoRateKf(float hz, float kf, int midi) {
    if (kf == 0.0f) return hz;
    return hz * std::pow(2.0f, (kf * 0.01f) * ((float)midi - 60.0f) / 12.0f);
}
inline float bendUpOf(const ToneParams& tp) {
    return (tp.bend_up < 0.0f) ? tp.bend_r : tp.bend_up;
}
inline float bendDnOf(const ToneParams& tp) {
    return (tp.bend_dn < 0.0f) ? tp.bend_r : tp.bend_dn;
}
// FxmPcm color law (bank is int16; FxmPcm wants float SampleView).
// Color 1..4 match FxmPcm::colorRatio_ / colorMod_. Used only when fxm_on.
inline float fxmColorRatio(int c) {
    switch (c) {
        case 1: return 1.50f;
        case 2: return 2.00f;
        case 3: return 3.00f;
        default: return 2.732f;
    }
}
inline float fxmColorMod(int c, float ph) {
    switch (c) {
        case 1: return sin01(ph);
        case 2: return 0.70f * sin01(ph) + 0.30f * sin01(mpc::dsp::wrapPhase(ph + ph));
        case 3: {
            float s = sin01(ph);
            s += 0.33f * sin01(mpc::dsp::wrapPhase(ph * 3.0f));
            s += 0.20f * sin01(mpc::dsp::wrapPhase(ph * 5.0f));
            return mpc::dsp::clamp(s * 0.70f, -1.0f, 1.0f);
        }
        default: {
            float s = sin01(ph);
            s += 0.55f * sin01(mpc::dsp::wrapPhase(ph * 1.41421356f));
            s += 0.25f * sin01(mpc::dsp::wrapPhase(ph * 2.732f));
            s = mpc::dsp::clamp(s, -1.2f, 1.2f);
            if (s > 1.0f) s = 2.0f - s;
            if (s < -1.0f) s = -2.0f - s;
            return mpc::dsp::clamp(s, -1.0f, 1.0f);
        }
    }
}
inline float polyblep(float t, float dt) {
    if (dt <= 1.0e-6f) return 0.0f;
    if (t < dt) { float x = t / dt; return x + x - x * x - 1.0f; }
    if (t > 1.0f - dt) { float x = (t - 1.0f) / dt; return x * x + x + x + 1.0f; }
    return 0.0f;
}
// Correct cheap sine: Bhaskara on [-pi, pi] mapped from [0,1).
inline float sin01(float p) {
    p = mpc::dsp::wrapPhase(p);
    float z = 2.0f * p - 1.0f;             // -1..1 == -pi..pi /pi
    // sin(pi z) ≈ 4z(1-z^2? )  — Bhaskara: 16x(pi-x)/(5pi^2 - 4x(pi-x)) for 0..pi
    if (p <= 0.5f) {
        float x = p * 2.0f;                // 0..1 = 0..pi
        return 16.0f * x * (1.0f - x) / (5.0f - 4.0f * x * (1.0f - x));
    } else {
        float x = (p - 0.5f) * 2.0f;
        return -16.0f * x * (1.0f - x) / (5.0f - 4.0f * x * (1.0f - x));
    }
}

// Map the plugin's append-only mx_src / mx_dst indices onto ModMatrix
// enums. The two lists are not the same — index 7 in the plugin is
// "LFO Rate"; in ModMatrix index 7 is kXmod.
inline int mapMxSrc(int s) {
    using M = dsp::ModMatrix;
    switch (s) {
        case kMxMod:      return M::kModWheel;
        case kMxBend:     return M::kPitchBend;
        case kMxVel:      return M::kVelocity;
        case kMxKey:      return M::kKey;
        case kMxLfo1:     return M::kLfo1;
        case kMxLfo2:     return M::kLfo2;
        case kMxFltEnv:   return M::kFilterEnv;
        case kMxAmpEnv:   return M::kAmpEnv;
        case kMxExpr:     return M::kCc4;          // Express = CC11
        case kMxAft:      return M::kAftertouch;
        case kMxPolyAft:  return M::kPolyAftertouch;
        case kMxCc1:      return M::kCc1;
        case kMxCc2:      return M::kCc2;
        case kMxCc3:      return M::kCc3;
        case kMxStepLfo:  return M::kStepLfo;
        case kMxPitEnv:   return M::kPitchEnv;
        case kMxRand:     return M::kRandomNote;
        default:          return M::kOff;
    }
}
inline int mapMxDst(int d) {
    using M = dsp::ModMatrix;
    switch (d) {
        case kMxDstPitch:    return M::kPitch;
        case kMxDstCut:      return M::kCutoff;
        case kMxDstReso:     return M::kResonance;
        case kMxDstAmp:      return M::kLevel;
        case kMxDstPan:      return M::kPan;
        case kMxDstPw:       return M::kPw;
        case kMxDstLfoRate:  return M::kLfo1Rate;
        case kMxDstXmod:     return M::kXmod;
        case kMxDstLfo2Rate: return M::kLfo2Rate;
        case kMxDstLfo1Dep:  return M::kLfo1Depth;
        case kMxDstLfo2Dep:  return M::kLfo2Depth;
        case kMxDstEnvA:     return M::kEnvAttack;
        case kMxDstEnvD:     return M::kEnvDecay;
        case kMxDstEnvR:     return M::kEnvRelease;
        case kMxDstStruct:   return M::kStructure;
        case kMxDstEqLo:     return M::kEqLow;
        case kMxDstEqMid:    return M::kEqMid;
        case kMxDstEqHi:     return M::kEqHigh;
        default:             return M::kNone;
    }
}

// Factory step-LFO patterns. Pattern 0 is the 16-step up-down installed
// by Lfo::prepare (the v0.5 intended table). Curve is applied to every step.
inline void applyStepPattern(dsp::StepLfo& st, int pat, int crv, int len) {
    pat = mpc::dsp::clamp(pat, 0, 9);
    crv = mpc::dsp::clamp(crv, 0, 36);
    len = mpc::dsp::clamp(len, 1, 16);
    float v[16];
    int   c[16];
    for (int i = 0; i < 16; i++) c[i] = crv;
    switch (pat) {
        case 0: { // 16-step up-down (v0.5 intended)
            static const float k[16] = {
                -1.f,-0.75f,-0.5f,-0.25f,0.f,0.25f,0.5f,0.75f,
                1.f,0.75f,0.5f,0.25f,0.f,-0.25f,-0.5f,-0.75f
            };
            int n = (len != 16 && pat == 0) ? len : 16;
            if (len == 16 || len <= 0) n = 16;
            // Default programs: len=16. If user shortens, take first n of the table
            // but for up-down keep a scaled copy.
            if (len == 16) { st.setSteps(k, 16, c); }
            else {
                for (int i = 0; i < len; i++)
                    v[i] = k[(int)std::lround((float)i * 15.f / std::max(1, len-1))];
                st.setSteps(v, len, c);
            }
            break;
        }
        case 1: { // original 8-step
            static const float k[8] = { -1, -0.5f, 0, 0.5f, 1, 0.5f, 0, -0.5f };
            st.setSteps(k, 8, c);
            break;
        }
        case 2: // ramp up
            for (int i = 0; i < len; i++) v[i] = -1.f + 2.f * (float)i / std::max(1, len-1);
            st.setSteps(v, len, c); break;
        case 3: // ramp down
            for (int i = 0; i < len; i++) v[i] =  1.f - 2.f * (float)i / std::max(1, len-1);
            st.setSteps(v, len, c); break;
        case 4: { // pyramid
            int mid = len / 2;
            for (int i = 0; i < len; i++) {
                float x = (i <= mid) ? (float)i / std::max(1, mid)
                                     : (float)(len-1-i) / std::max(1, len-1-mid);
                v[i] = x * 2.f - 1.f;
            }
            st.setSteps(v, len, c); break;
        }
        case 5: // gate
            for (int i = 0; i < len; i++) v[i] = ((i % 4) < 2) ? 1.f : -1.f;
            st.setSteps(v, len, c); break;
        case 6: // pulse
            for (int i = 0; i < len; i++) v[i] = (i == 0) ? 1.f : -1.f;
            st.setSteps(v, len, c); break;
        case 7: // alternate
            for (int i = 0; i < len; i++) v[i] = (i & 1) ? 1.f : -1.f;
            st.setSteps(v, len, c); break;
        case 8: // stairs 4 levels
            for (int i = 0; i < len; i++) v[i] = -1.f + 2.f * (float)((i * 4) / len) / 3.f;
            st.setSteps(v, len, c); break;
        default: // zigzag
            for (int i = 0; i < len; i++) {
                int ph = i % 4;
                v[i] = (ph == 0) ? -1.f : (ph == 1) ? 0.f : (ph == 2) ? 1.f : 0.f;
            }
            st.setSteps(v, len, c); break;
    }
}


// ---------- LFO -----------------------------------------------------------
struct Lfo {
    float phase = 0, value = 0, sh = 0, hold = 0;
    uint32_t rng = 1;
    dsp::StepLfo step;
    void prepare(float sr) {
        step.prepare(sr);
        // 16-step up-down (the previous 8-step pattern, interpolated once).
        static const float kPat[16] = {
            -1.f, -0.75f, -0.5f, -0.25f, 0.f, 0.25f, 0.5f, 0.75f,
            1.f, 0.75f, 0.5f, 0.25f, 0.f, -0.25f, -0.5f, -0.75f
        };
        static const int kCur[16] = {
            1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 // linear
        };
        step.setSteps(kPat, 16, kCur);
    }
    float tick(int shape, float hz, float sr, bool keytrig_unused, int period = 1) {
        (void)keytrig_unused;
        float dt = hz / std::max(1.0f, sr) * (float)std::max(1, period);
        float prev = phase;
        phase = mpc::dsp::wrapPhase(phase + dt);
        bool wrap = phase < prev;
        switch (shape) {
            case kLfoSine:    value = sin01(phase); break;
            case kLfoTri:     value = (phase < 0.5f) ? (4.f*phase - 1.f) : (3.f - 4.f*phase); break;
            case kLfoSawUp:   value = 2.f*phase - 1.f; break;
            case kLfoSawDn:   value = 1.f - 2.f*phase; break;
            case kLfoSqr:     value = (phase < 0.5f) ? 1.f : -1.f; break;
            case kLfoRandom:  // smooth random (cheap one-pole toward a hold)
                if (wrap) { rng = rng * 1664525u + 1013904223u; hold = ((int)(rng >> 16) / 32768.f) - 1.f; }
                value += 0.02f * (hold - value);
                break;
            case kLfoTrap: {
                if (phase < 0.15f) value = -1.f + phase / 0.15f * 2.f;
                else if (phase < 0.5f) value = 1.f;
                else if (phase < 0.65f) value = 1.f - (phase-0.5f)/0.15f * 2.f;
                else value = -1.f;
                break;
            }
            case kLfoSH:
                if (wrap) { rng = rng * 1664525u + 1013904223u; sh = ((int)(rng >> 16) / 32768.f) - 1.f; }
                value = sh; break;
            case kLfoChaos: {
                // NiNi's ChaosGen: logistic map that cannot collapse to a 2-cycle.
                step.setRateHz(std::max(0.01f, hz));
                step.tickN(std::max(1, period));
                value = step.chaosValue();
                break;
            }
            case kLfoVarSine: {
                float s = sin01(phase);
                value = (phase < 0.5f) ? s : s * 0.4f;
                break;
            }
            case kLfoStep: {
                step.setRateHz(std::max(0.01f, hz));
                value = step.tickN(std::max(1, period));
                break;
            }
            default: value = sin01(phase); break;
        }
        return value;
    }
    void retrig() { phase = 0; hold = 0.314159f; step.trigger(rng); }
};

// ---------- oscillator ----------------------------------------------------
struct Osc {
    float phase = 0, phase2 = 0, fxm_ph = 0;
    double pcm_pos = 0;
    const WaveView* wave = nullptr;
    const WaveView* waveR = nullptr; // second group for dual-mono L/R (bank is mono)
    double pcm_pos_r = 0;
    uint8_t wave_root = 60;
    uint32_t rng = 2222;
    bool finished = false;
    float last = 0;
    float gain_lin = 0.5f;
    float root_hz = 261.63f;
    dsp::MultiSaw ssaw;
    int   ssaw_wave = 0; // 0 = stack, else MultiSaw::Wave for Tri2/Tri3/Sine2
    bool  use_ssaw = false;

    void prepare(float sr) { ssaw.prepare(sr); }

    void trigger(const PartialParams& pp, int midi, int vel, float /*sr*/) {
        phase = phase2 = fxm_ph = 0;
        pcm_pos = 0; pcm_pos_r = 0; finished = false; last = 0;
        rng ^= (uint32_t)(midi * 97 + vel * 13 + 1);
        ssaw.noteOn(rng);
        wave = nullptr; waveR = nullptr; wave_root = 60;
        root_hz = 261.63f;
        gain_lin = mpc::dsp::dbToGain(mpc::dsp::clamp(pp.gain_db, -18.f, 12.f)) * 0.5f;
        if (pp.osc_type == kOscPCM || pp.osc_type == kOscPcmSync) {
            auto& b = shared_bank();
            // v1.2.8: user waves extend the group range past the
            // factory groups and stay reachable if the factory bank
            // is missing. With no user files this is exactly the
            // old condition and clamp.
            if (b.loaded || b.has_user_waves()) {
                const int gmax = kNumWaveGroups + user::count() - 1;
                int g = mpc::dsp::clamp(pp.pcm_wave, 0, gmax);
                wave = b.find(g, midi, vel);
                if (wave) { wave_root = wave->root; root_hz = mpc::dsp::midiToHz((float)wave_root); }
                // pcm_wave_r: 0 = Off. Bank waves are mono; R is a second
                // group (dual-mono), not a true stereo file.
                if (pp.pcm_wave_r > 0) {
                    int gr = mpc::dsp::clamp(pp.pcm_wave_r - 1, 0, gmax);
                    waveR = b.find(gr, midi, vel);
                }
            }
        }
    }

    // Match vendored FxmPcm::syncReset (fxm_pcm.h): snap PCM playback to
    // the loop start (or 0 for a one-shot) and zero the FXM phase. The
    // bank is int16 WaveView; FxmPcm::SampleView wants float*, so the
    // same five-line law is applied to L and R rather than instantiating
    // the class. Called from Structure Sync when the master wraps.
    void syncReset() {
        phase = 0;
        fxm_ph = 0;
        auto snap = [](const WaveView* w, double& pos) {
            if (w && w->looped()) pos = (double)w->loop_start;
            else pos = 0.0;
        };
        snap(wave, pcm_pos);
        snap(waveR, pcm_pos_r);
        if (wave && wave->data && wave->frames > 1)
            finished = false;
        if (use_ssaw) ssaw.reset();
    }

    // Returns the oscillator sample in roughly -1..1. `wrapped` is set when
    // the primary phase (or PCM loop) wraps — used for Structure Sync.
    float render(float freq, float sr, const PartialParams& pp, float pw_mod, bool& wrapped, bool cheap = false) {
        wrapped = false;
        if (finished) return 0;
        const int ot = pp.osc_type;
        if ((ot == kOscPCM || ot == kOscPcmSync) && wave && wave->data) {
            return renderPcm(freq, sr, pp, wrapped);
        }
        if (ot == kOscNoise) return renderNoise();
        if (ot == kOscMultiSaw || use_ssaw) {
            float s = ssaw.tick();
            if (pp.inv && ot != kOscMultiSaw) { /* invert already via setInvert */ }
            // wrapped from primary phase for Structure Sync
            float prev = phase;
            float dt = mpc::dsp::clamp(freq / sr, 1.0e-6f, 0.49f);
            phase = mpc::dsp::wrapPhase(phase + dt);
            if (phase < prev) wrapped = true;
            return s * gain_lin;
        }
        return renderVa(freq, sr, pp, pw_mod, wrapped, cheap);
    }

    float renderVa(float freq, float sr, const PartialParams& pp, float pw_mod, bool& wrapped, bool cheap = false) {
        float dt = mpc::dsp::clamp(freq / sr, 1.0e-6f, 0.49f);
        float prev = phase;
        phase = mpc::dsp::wrapPhase(phase + dt);
        if (phase < prev) wrapped = true;
        float pw = mpc::dsp::clamp((pp.pw + pw_mod) / 127.0f, 0.03f, 0.97f);
        float s = 0;
        // Unison side voices: skip PolyBLEP. Detune masks residual aliasing
        // and this is a large part of a 4-note pad's cost.
        const bool pb = !cheap;
        switch (pp.va_wave) {
            case kSaw:
                s = 2.f * phase - 1.f - (pb ? polyblep(phase, dt) : 0.f);
                break;
            case kRamp:
                s = 1.f - 2.f * phase + (pb ? polyblep(phase, dt) : 0.f);
                break;
            case kSquare: {
                s = (phase < pw) ? 1.f : -1.f;
                if (pb) {
                    s += polyblep(phase, dt);
                    float t2 = mpc::dsp::wrapPhase(phase - pw);
                    s -= polyblep(t2, dt);
                }
                // DC-free PWM: a pulse of width pw has mean (2*pw-1).
                // At pw=0.5 this is a no-op; at pw=0.25 it removes a -0.5 bias.
                s -= (2.f * pw - 1.f);
                break;
            }
            case kTri: {
                // integrated square (leaky) for a cheap anti-aliased triangle
                float sq = (phase < 0.5f) ? 1.f : -1.f;
                if (pb) {
                    sq += polyblep(phase, dt);
                    sq -= polyblep(mpc::dsp::wrapPhase(phase - 0.5f), dt);
                }
                last += 2.0f * dt * 2.0f * (sq - last * 0.15f); // leaky
                s = mpc::dsp::clamp(last, -1.2f, 1.2f);
                break;
            }
            case kSine:
                s = sin01(phase);
                break;
            case kMovSaw: {
                // two saws, second slowly wanders (JUNO-style moving saw, original impl)
                phase2 = mpc::dsp::wrapPhase(phase2 + dt * (1.0f + 0.004f * sin01(fxm_ph)));
                fxm_ph = mpc::dsp::wrapPhase(fxm_ph + 0.8f / sr);
                float a = 2.f * phase  - 1.f - polyblep(phase,  dt);
                float b = 2.f * phase2 - 1.f - polyblep(phase2, dt);
                s = 0.6f * a + 0.4f * b;
                break;
            }
            case kTri2: {
                float t = (phase < 0.5f) ? (4.f*phase - 1.f) : (3.f - 4.f*phase);
                s = 2.f * std::fabs(t) - 1.f; // folded
                break;
            }
            case kTri3: {
                float t = (phase < 0.5f) ? (4.f*phase - 1.f) : (3.f - 4.f*phase);
                s = t + 0.3f * sin01(phase * 3.f);
                break;
            }
            case kSine2:
                s = sin01(phase) + 0.35f * sin01(mpc::dsp::wrapPhase(phase * 2.f));
                break;
            default:
                s = 2.f * phase - 1.f - polyblep(phase, dt);
                break;
        }
        if (pp.inv) s = -s;
        return s * gain_lin;
    }

    float renderNoise() {
        rng = rng * 1664525u + 1013904223u;
        float s = ((int)(rng >> 16) / 32768.f) - 1.f;
        return s * 0.4f;
    }

    static float readWave(const WaveView* w, double pos) {
        if (!w || !w->data || w->frames < 2) return 0;
        if (pos < 0) pos = 0;
        size_t i0 = (size_t)pos;
        if (i0 >= w->frames - 1) i0 = (size_t)w->frames - 2;
        float frac = (float)(pos - (double)i0);
        float a = w->at(i0), b = w->at(i0 + 1);
        return a + (b - a) * frac;
    }
    static void advancePcm(const WaveView* w, double& pos, double step, bool& wrapped, bool& fin) {
        if (!w || !w->data || w->frames < 2) { fin = true; return; }
        pos += step;
        const double frames = (double)w->frames;
        if (w->looped()) {
            double ls = (double)w->loop_start;
            double le = (double)std::min(w->loop_end, w->frames);
            if (le <= ls + 8) le = frames;
            if (pos >= le) {
                double span = le - ls;
                if (span > 1.0) {
                    pos = ls + std::fmod(pos - ls, span);
                    wrapped = true;
                }
            }
        } else if (pos >= frames - 1.0) {
            fin = true;
        }
        if (pos < 0) pos = 0;
    }
    float renderPcm(float freq, float sr, const PartialParams& pp, bool& wrapped) {
        if (!wave || !wave->data || wave->frames < 2) { finished = true; return 0; }
        double step = (double)freq / std::max(1.0, (double)root_hz) * (44100.0 / (double)sr);
        if (pp.fxm_on) {
            // Real FXM colors 1–4 (FxmPcm law). Default fxm_on=false keeps
            // the historical 1.5× sine wobble below, so old programs match.
            const int col = mpc::dsp::clamp(pp.fxm_color, 0, 3) + 1;
            fxm_ph = mpc::dsp::wrapPhase(fxm_ph + freq * fxmColorRatio(col) / sr);
            step *= 1.0 + 0.0125 * (double)pp.fxm_dep * (double)fxmColorMod(col, fxm_ph);
        } else if (pp.fxm_dep > 0.01f) {
            fxm_ph = mpc::dsp::wrapPhase(fxm_ph + freq * 1.5f / sr);
            step *= 1.0 + 0.02 * (double)pp.fxm_dep * (double)sin01(fxm_ph);
        }
        bool finL = false, finR = false;
        bool wr = false, wrR = false;
        advancePcm(wave, pcm_pos, step, wr, finL);
        wrapped = wr;
        float sL = readWave(wave, pcm_pos);
        float sR = sL;
        if (waveR && waveR->data && waveR->frames >= 2) {
            advancePcm(waveR, pcm_pos_r, step, wrR, finR);
            sR = readWave(waveR, pcm_pos_r);
            last = 0.5f * (sL + sR);
        } else {
            finR = finL;
            last = sL;
        }
        if (finL && finR) { finished = true; return 0; }
        float s = (waveR && waveR->data) ? 0.5f * (sL + sR) : sL;
        if (pp.inv) s = -s;
        return s * (gain_lin * 2.f); // PCM was not *0.5; gain_lin includes 0.5
    }
};

// WaveView has no sr_or — I referenced a fictional method. Don't call it.

// ---------- filter wrapper (NiNi SlopeFilter: selectable 12/18/24, tracking 18) --
struct Filt {
    dsp::SlopeFilter sf;
    dsp::JunctionVcf junc;
    int type = kFltLPF;
    float sr = 44100, nyq = 20000;
    float dry_mix = 0; // for LPF2 / LPF3 / Open character
    bool  use_junc = false;
    bool  hpf_on = false;
    float hpf_g = 0, hpf_z = 0;

    void prepare(float s) {
        sr = s; nyq = 0.48f * s;
        sf.prepare(s);
        junc.prepare(s);
    }
    void setSampleRate(float s) { prepare(s); }
    void reset() { sf.reset(); junc.reset(); hpf_z = 0; }

    void set(int t, int sl, float hz, float reso01, float hpfHz = 0.f, bool eco = false) {
        type = t;
        hz = mpc::dsp::clamp(hz, 20.0f, nyq);
        reso01 = mpc::dsp::clamp(reso01, 0.0f, 0.97f);
        dry_mix = 0;
        use_junc = false;
        hpf_on = false;
        if (t == kFltOff) return;
        int mode = dsp::SlopeFilter::kLPF;
        int topo = dsp::SlopeFilter::kSvf;
        int slope = mpc::dsp::clamp(sl, 0, 2);
        if (t == kFltBPF)       mode = dsp::SlopeFilter::kBPF;
        else if (t == kFltHPF)  mode = dsp::SlopeFilter::kHPF;
        else if (t == kFltPeak) mode = dsp::SlopeFilter::kPeak;
        else if (t == kFltLadder) {
            topo = dsp::SlopeFilter::kLadder;
        } else if (t == kFltCascade) {
            // Honour slope (was forced to 24 dB). Factory Cascade
            // programs now set slope = 2 so they keep that sound.
        } else if (t == kFltLPF2) {
            reso01 = 0; dry_mix = 0.15f; // slope honoured
        } else if (t == kFltLPF3) {
            reso01 = 0; dry_mix = 0.25f;
        } else if (t == kFltOpen) {
            reso01 = 0; dry_mix = 0.15f;
        } else if (t == kFltJunction) {
            use_junc = true;
            junc.setQuality(eco ? dsp::JunctionVcf::kEco : dsp::JunctionVcf::kFull);
            junc.set(hz, reso01, slope);
            if (hpfHz > 20.f) {
                hpf_on = true;
                const float wc = 2.f * mpc::dsp::kPi * mpc::dsp::clamp(hpfHz, 20.f, nyq) / sr;
                hpf_g = wc / (1.f + wc);
            }
            return;
        }
        sf.setQuality(eco ? dsp::SlopeFilter::kEco : dsp::SlopeFilter::kFull);
        sf.setMode(mode);
        sf.set(hz, reso01, slope, topo, hpfHz);
    }

    float process(float x) {
        if (type == kFltOff) return x;
        if (hpf_on) {
            hpf_z += hpf_g * (x - hpf_z);
            x = x - hpf_z;
        }
        float y = use_junc ? junc.process(x) : sf.process(x);
        if (dry_mix > 0.f) y = y * (1.f - dry_mix) + x * dry_mix;
        return y;
    }
};

// ---------- one sounding partial ------------------------------------------
struct PartialVoice {
    bool  active = false, held = false;
    uint8_t note = 0, partial = 0, uni = 0;
    float vel = 0, age = 0;
    uint32_t delay = 0;
    float pan_l = 0.707f, pan_r = 0.707f;
    float porta = 0;          // current note (floating) for glide
    float analog_n = 0, analog_l = 0;
    uint32_t arng = 1;
    Osc   osc;
    dsp::Env4 amp, flt, pit;
    Lfo   lfo1, lfo2;
    Filt  filt;
    int   filt_ctr = 0;
    float last_amp = 0;
    // Control-rate state (updated every kCtrl samples, interpolated in between)
    float c_freq = 440, c_gain = 0, c_gain_d = 0, c_pw = 0, c_l1 = 0;
    float c_mx_cut = 0, c_mx_reso = 0, c_mx_lfor = 0, vel_scale = 1;
    float osc_gain_cached = 0.5f;
    bool  need_lfo2 = false;
    float hpf_z = 0, base_pan = 0;
    float steal_g = 1;
    bool  steal_fading = false;
    // Last amp-env inputs. setupAdsr is only safe as a one-shot mid-segment
    // retarget (Attack/Release macros). Calling it every control period
    // restarts the 4th-power segment and stalls decay and release at the peak.
    float env_a_ = -1.f, env_d_ = -1.f, env_s_ = -1.f, env_r_ = -1.f;
    bool  env_adsr_ = false;
    dsp::PartialEq     eq;
    bool  eq_set_ok_ = false;
    bool  eq_on_c_ = false;
    float eq_lo_hz_c_ = 0, eq_lo_db_c_ = 0;
    float eq_mid_hz_c_ = 0, eq_mid_q_c_ = 0, eq_mid_db_c_ = 0;
    float eq_hi_hz_c_ = 0, eq_hi_db_c_ = 0;
    int   eq_set_count = 0;
    dsp::PartialDelay  pdly;
    dsp::ModMatrix     mx;
    dsp::RandomPitch   rp;
    float fade_g = 1.f, rand_cents = 0, ssaw_pm_ = 0;
    bool  use_pdly = false;
    bool  env_ext_ = false;
    int   slot_ = 0;
    float env_ascl_ = 1, env_dscl_ = 1, env_rscl_ = 1;
    float c_mx_struct = 0, c_mx_xmod = 0, c_mx_lfo1d = 0, c_mx_lfo2d = 0;
    // v0.8 LFO fade / AmpSpace / HoldFlags / MFX-mod accumulators.
    float lfo1_fg_ = 1.f, lfo1_finc_ = 0.f, lfo1_off_ = 0.f, lfo1_fout_sec_ = 0.f;
    float lfo2_fg_ = 1.f, lfo2_finc_ = 0.f, lfo2_off_ = 0.f, lfo2_fout_sec_ = 0.f;
    float lfo_sr_ = 44100.f;
    bool  use_space_ = false;
    dsp::AmpSpace   space_;
    dsp::HoldFlags  holdf_;
    dsp::LfoCore    lfo1c_, lfo2c_;
    float mfx_mod[2][8] {};

    void prepare(float sr) {
        // Host calls Engine::prepare, never setSampleRate, on first
        // activate. Every module that stores sr (Env4, MultiSaw, StepLfo,
        // SlopeFilter, and the v0.6 batch) must be prepared here or
        // envelopes run at the 44.1 default, MultiSaw is sharp, and the
        // step LFO stays on its 8-step table.
        filt.prepare(sr);
        eq.prepare(sr);
        pdly.prepare(sr);
        amp.prepare(sr);
        flt.prepare(sr);
        pit.prepare(sr);
        osc.prepare(sr);
        lfo1.prepare(sr);
        lfo2.prepare(sr);
        lfo1c_.prepare(sr);
        lfo2c_.prepare(sr);
        lfo_sr_ = sr;
    }

    void start(const ToneParams& t, int pi, uint8_t n, float v, int u,
               float sr, float current_glide, uint32_t delay_s,
               float fade = 1.f, int slot = 0) {
        const auto& pp = t.p[pi];
        active = true; held = true; note = n; partial = (uint8_t)pi; uni = (uint8_t)u;
        vel = v; age = 0; delay = delay_s;
        fade_g = mpc::dsp::clamp(fade, 0.f, 1.f);
        slot_ = slot;
        ssaw_pm_ = 0;
        porta = (current_glide > 0) ? current_glide : (float)n;
        analog_n = analog_l = 0;
        arng = 1u + n * 17u + (uint32_t)pi * 9u + (uint32_t)u;
        osc.trigger(pp, n, (int)std::lround(v * 127.f), sr);
        // Honour PCM/amp one-shot (v0.5 forced this off). Default is
        // still false, so existing programs are unchanged.
        amp.setOneshot(pp.oneshot);
        flt.setOneshot(false);
        pit.setOneshot(false);
        amp.setLegatoHold(t.legato);
        flt.setLegatoHold(t.legato);
        pit.setLegatoHold(t.legato);
        env_a_ = mpc::dsp::clamp(pp.amp_a + t.attack_mac, 0.f, 1023.f);
        env_d_ = pp.amp_d; env_s_ = pp.amp_s;
        env_r_ = mpc::dsp::clamp(pp.amp_r + t.release_mac, 0.f, 1023.f);
        env_adsr_ = t.adsr_sw;
        amp.setupAdsr(env_a_, env_d_, env_s_, env_r_, env_adsr_, false);
        flt.setupAdsr(pp.flt_a, pp.flt_d, pp.flt_s, pp.flt_r, t.adsr_sw, false);
        pit.setupAdsr(pp.pit_a, pp.pit_d, pp.pit_s, pp.pit_r, t.adsr_sw, true);
        amp.setVelocity(v, pp.amp_vel_crv, 0, pp.amp_t1_vs, pp.amp_t4_vs);
        amp.setKeyfollow(n, pp.amp_time_kf);
        flt.setKeyfollow(n, pp.amp_time_kf);
        pit.setKeyfollow(n, pp.amp_time_kf);
        flt.setVelocity(v, pp.amp_vel_crv, 0, 0, 0);
        pit.setVelocity(v, pp.amp_vel_crv, 0, 0, 0);
        env_ext_ = pp.env_ext;
        if (pp.env_ext) {
            amp.setup(pp.amp_t1, pp.amp_t2, pp.amp_t3, pp.amp_t4,
                      0.f, pp.amp_l1, pp.amp_l2, pp.amp_l3, 0.f,
                      t.adsr_sw, false);
            flt.setup(pp.flt_t1, pp.flt_t2, pp.flt_t3, pp.flt_t4,
                      0.f, pp.flt_l1, pp.flt_l2, pp.flt_l3, 0.f,
                      t.adsr_sw, false);
            pit.setup(pp.pit_t1, pp.pit_t2, pp.pit_t3, pp.pit_t4,
                      pp.pit_l0, pp.pit_l1, pp.pit_l2, pp.pit_l3, pp.pit_l4,
                      t.adsr_sw, true);
        }
        // Fresh voice: start from 0. Click-free retrigger (from current
        // level) is trigger(), used when a slot is reused mid-release.
        if (amp.sounding()) { amp.trigger(); flt.trigger(); pit.trigger(); }
        else { amp.triggerHard(); flt.triggerHard(); pit.triggerHard(); }
        steal_fading = false; steal_g = 1.f; hpf_z = 0; c_mx_lfor = 0;
        // LFO trigger: trig==0 is Legacy (use lfo1_keytrig) so old programs match.
        auto trigLfo = [&](int mode, bool legacyKey, struct Lfo& lf, dsp::LfoCore& core, dsp::StepLfo& step) {
            if (mode <= 0) {
                if (legacyKey) lf.retrig();
                core.setTriggerMode(legacyKey ? dsp::LfoCore::kKey : dsp::LfoCore::kFree);
                if (legacyKey) core.trigger(arng);
                return;
            }
            const int m = mpc::dsp::clamp(mode - 1, 0, 2);
            core.setTriggerMode(m);
            core.trigger(arng);
            if (m == dsp::LfoCore::kKey) lf.retrig();
            else if (m == dsp::LfoCore::kRandom) {
                lf.retrig();
                std::uint32_t x = arng ? arng : 1u;
                x ^= x << 13; x ^= x >> 17; x ^= x << 5;
                float ph = (float)(x >> 8) * (1.0f / 16777216.0f);
                lf.phase = ph;
                step.setPhase(ph);
            }
            // kFree: leave running phase alone
        };
        trigLfo(pp.lfo1_trig, pp.lfo1_keytrig, lfo1, lfo1c_, lfo1.step);
        trigLfo(pp.lfo2_trig, false,           lfo2, lfo2c_, lfo2.step);
        // Fade: only arms when fade-in > 0. Defaults keep fade gain at 1.
        auto armFade = [&](float fin, float fout, float off, float& fg, float& finc, float& offout, float& foutsec) {
            offout = off;
            foutsec = (fout > 0.f) ? envSec(fout) : 0.f;
            finc = 0.f;
            if (fin > 0.f) {
                fg = 0.f;
                const float sec = envSec(fin);
                finc = (sec > 1.0e-5f && lfo_sr_ > 0.f) ? (1.f / (sec * lfo_sr_)) : 1.f;
            } else {
                fg = 1.f;
            }
        };
        armFade(pp.lfo1_fade_in, pp.lfo1_fade_out, pp.lfo1_offset, lfo1_fg_, lfo1_finc_, lfo1_off_, lfo1_fout_sec_);
        armFade(pp.lfo2_fade_in, pp.lfo2_fade_out, pp.lfo2_offset, lfo2_fg_, lfo2_finc_, lfo2_off_, lfo2_fout_sec_);
        lfo1c_.setRate(pp.lfo1_rate, pp.lfo1_sync, 120.f);
        lfo1c_.setKeyfollow(n, pp.lfo1_rate_kf);
        lfo1c_.setOffset(pp.lfo1_offset);
        lfo1c_.setFadeIn(pp.lfo1_fade_in);
        lfo1c_.setFadeOut(pp.lfo1_fade_out);
        lfo2c_.setRate(pp.lfo2_rate, pp.lfo2_sync, 120.f);
        lfo2c_.setKeyfollow(n, pp.lfo2_rate_kf);
        lfo2c_.setOffset(pp.lfo2_offset);
        lfo2c_.setFadeIn(pp.lfo2_fade_in);
        lfo2c_.setFadeOut(pp.lfo2_fade_out);
        memset(mfx_mod, 0, sizeof(mfx_mod));
        filt.reset();
        filt_ctr = 0;
        c_gain = c_gain_d = 0;
        osc.gain_lin = mpc::dsp::dbToGain(mpc::dsp::clamp(pp.gain_db, -18.f, 12.f)) * 0.5f;
        // Velocity scale once at note-on (was std::pow every sample).
        vel_scale = (pp.amp_vs >= 0)
            ? std::pow(std::max(0.001f, vel), 0.4f + 0.8f * (pp.amp_vs / 100.f))
            : (1.0f - (1.0f - vel) * (pp.amp_vs / -100.f));
        need_lfo2 = (std::fabs(pp.pwm) > 0.5f) || (std::fabs(pp.lfo2_pw) > 0.5f)
                 || (t.mx_src[0]==kMxLfo2) || (t.mx_src[1]==kMxLfo2)
                 || (t.mx_src[2]==kMxLfo2) || (t.mx_src[3]==kMxLfo2)
                 || pp.lfo2_sync || (pp.lfo2_fade_in > 0.f) || (pp.lfo2_offset != 0.f)
                 || (pp.lfo2_rate_kf != 0.f);
        // pan: partial pan + unison spread + tone pan later
        float pan = pp.amp_pan / 63.0f;
        if (t.unison && t.unison_sz > 1) {
            pan += ((float)u / (float)(t.unison_sz - 1) - 0.5f) * 1.2f;
        }
        pan = mpc::dsp::clamp(pan, -1.f, 1.f);
        base_pan = pan;
        use_space_ = (pp.pan_mode != 0) || (pp.bias_lvl != 0.f) || (pp.bias_pos != 0.f);
        if (use_space_) {
            space_.setMode(pp.pan_mode);
            space_.setPan(pp.amp_pan);
            space_.setRandomDepth(pp.pan_rand);
            space_.setKeyfollow(pp.pan_kf);
            space_.setBias(pp.bias_lvl, pp.bias_pos);
            space_.noteOn(n, arng);
            pan_l = space_.gainL();
            pan_r = space_.gainR();
        } else {
            float ang = (pan + 1.f) * 0.25f * mpc::dsp::kPi;
            pan_l = std::cos(ang);
            pan_r = std::sin(ang);
        }

        if (pp.step_custom) {
            int len = mpc::dsp::clamp(pp.step_len, 1, 16);
            lfo1.step.setSteps(pp.step_v, len, pp.step_c);
            lfo2.step.setSteps(pp.step_v, len, pp.step_c);
            lfo1c_.setSteps(pp.step_v, len, pp.step_c);
            lfo2c_.setSteps(pp.step_v, len, pp.step_c);
        } else {
            applyStepPattern(lfo1.step, pp.step_pat, pp.step_crv, pp.step_len);
            applyStepPattern(lfo2.step, pp.step_pat, pp.step_crv, pp.step_len);
        }
        holdf_.reset();
        holdf_.setRecvBend(pp.recv_bend);
        holdf_.setRecvExpr(pp.recv_expr);
        holdf_.setRecvHold(pp.recv_hold);
        holdf_.setRecvRedamper(pp.recv_redamper);
        holdf_.setDamperFree(pp.damper_free);
        holdf_.noteOn();
        rp.setDepth(pp.rand_pit);
        rand_cents = rp.noteOn(arng);
        mx.clear();
        mx.setSlotCount(4);
        mx.setCcNumber(0, t.mx_cc[0]);
        mx.setCcNumber(1, t.mx_cc[1]);
        mx.setCcNumber(2, t.mx_cc[2]);
        mx.setCcNumber(3, 11);
        mx.noteOn(arng);
        eq.reset();
        eq.prepare(sr);
        eq_set_ok_ = false;
        eq_set_count = 0;
        // PartialDelay: only used when the mode is not the legacy Normal
        // un-synced path (that path keeps the 0.15*envSec delay so
        // existing programs sound the same).
        use_pdly = (pp.delay_mode != 0) || pp.delay_sync;
        if (use_pdly) {
            pdly.prepare(sr);
            pdly.set(pp.delay_mode, pp.delay_t, pp.delay_sync, 120.f);
            pdly.noteOn();
            delay = 0;
        }
    }

    void release() {
        held = false;
        amp.release(); flt.release(); pit.release();
        holdf_.noteOff();
        auto startFout = [&](float foutsec, float& fg, float& finc) {
            if (foutsec > 1.0e-5f && lfo_sr_ > 0.f && fg > 0.f)
                finc = -fg / (foutsec * lfo_sr_);
        };
        startFout(lfo1_fout_sec_, lfo1_fg_, lfo1_finc_);
        startFout(lfo2_fout_sec_, lfo2_fg_, lfo2_finc_);
        lfo1c_.release();
        lfo2c_.release();
    }
    void forceOff() {
        active = false; held = false; steal_fading = false; steal_g = 0;
        amp.forceOff();
        // Restore default seeds so the first note of a new program
        // matches a fresh Engine (MultiSaw / noise / Sine2 peaks
        // otherwise wander by a dB after a previous program).
        osc.rng = 2222;
        lfo1.rng = 1;
        lfo2.rng = 1;
        arng = 1;
    }
    void beginStealFade() {
        if (!active || steal_fading) return;
        held = false;
        steal_fading = true;
        steal_g = 1.f;
        amp.kill(); // Env4 8 ms fade (voice steal / CC120)
        flt.kill();
        pit.kill();
    }

    // Control-rate: LFO, envelopes, matrix, pitch, filter coeffs. `period` is
    // the number of audio samples until the next update (typically 16).
    void updateCtrl(const ToneParams& t, float sr, float bpm,
                    float bend_semi, float bend_wh, float mod, float expr,
                    float aft, float poly_aft, const float* cc3,
                    float soft_g, float soft_br, int period) {
        const auto& pp = t.p[partial];
        if (!active) return;
        period = std::max(1, period);

        if (use_pdly) {
            pdly.set(pp.delay_mode, pp.delay_t, pp.delay_sync, bpm);
            pdly.tickN(period);
            if (pdly.enterDecay()) { amp.release(); flt.release(); pit.release(); pdly.clearDecay(); }
            if (pdly.heldThrough() && !held) { amp.release(); flt.release(); pit.release(); }
        }

        // PLAY Attack/Release macros offset the amp envelope times live.
        // Call setupAdsr only when those inputs change — a per-period call
        // retargets the 4th-power segment and stalls decay and release.
        const float aa = mpc::dsp::clamp(pp.amp_a + t.attack_mac, 0.f, 1023.f);
        const float ar = mpc::dsp::clamp(pp.amp_r + t.release_mac, 0.f, 1023.f);
        if (!pp.env_ext) {
            if (aa != env_a_ || pp.amp_d != env_d_ || pp.amp_s != env_s_
                || ar != env_r_ || t.adsr_sw != env_adsr_ || env_ext_) {
                amp.setupAdsr(aa, pp.amp_d, pp.amp_s, ar, t.adsr_sw, false);
                env_a_ = aa; env_d_ = pp.amp_d; env_s_ = pp.amp_s;
                env_r_ = ar; env_adsr_ = t.adsr_sw; env_ext_ = false;
            }
        } else if (!env_ext_ || t.adsr_sw != env_adsr_) {
            amp.setup(pp.amp_t1, pp.amp_t2, pp.amp_t3, pp.amp_t4,
                      0.f, pp.amp_l1, pp.amp_l2, pp.amp_l3, 0.f,
                      t.adsr_sw, false);
            env_adsr_ = t.adsr_sw; env_ext_ = true;
        }
        amp.tickN(period);
        flt.tickN(period);
        pit.tickN(period);
        // Apply last period's LFO-rate matrix (one control-period delay).
        const float rate_mul = std::pow(2.0f, mpc::dsp::clamp(c_mx_lfor, -2.f, 2.f));
        const float hz1 = lfoRateKf(lfoHz(pp.lfo1_rate, pp.lfo1_sync, bpm) * rate_mul,
                                    pp.lfo1_rate_kf, note);
        float l1 = lfo1.tick(pp.lfo1_shape, hz1, sr, false, period);
        float l2 = 0;
        if (need_lfo2) {
            // lfo2_sync default false is the historical hard-coded off.
            const float hz2 = lfoRateKf(lfoHz(pp.lfo2_rate, pp.lfo2_sync, bpm) * rate_mul,
                                        pp.lfo2_rate_kf, note);
            l2 = lfo2.tick(pp.lfo2_shape, hz2, sr, false, period);
        }
        auto postLfo = [&](float raw, float& fg, float finc, float off) -> float {
            if (finc != 0.f) {
                fg += finc * (float)period;
                if (fg > 1.f) { fg = 1.f; }
                if (fg < 0.f) { fg = 0.f; }
            }
            if (fg == 1.f && off == 0.f) return raw;
            float o = off;
            if (std::fabs(o) > 1.f) o *= 0.01f;
            return raw * fg + o;
        };
        l1 = postLfo(l1, lfo1_fg_, lfo1_finc_, lfo1_off_);
        if (need_lfo2) l2 = postLfo(l2, lfo2_fg_, lfo2_finc_, lfo2_off_);
        c_l1 = l1;
        float ae = amp.value();
        float fe = flt.value();
        float pe = pit.value();

        // ModMatrix drop-in: dest 0 is the existing mx_dst/mx_sens;
        // dests 1-3 are append-only and default Off, so existing programs
        // evaluate identically (same units: pitch*12, cut*400, reso*200, ...).
        mx.setSlotCount(4);
        mx.setCcNumber(0, t.mx_cc[0]);
        mx.setCcNumber(1, t.mx_cc[1]);
        mx.setCcNumber(2, t.mx_cc[2]);
        mx.setCcNumber(3, 11);
        for (int s = 0; s < 4; s++) {
            mx.setSource(s, mapMxSrc(t.mx_src[s]));
            mx.setDest(s, 0, mapMxDst(t.mx_dst[s]),  t.mx_sens[s]);
            mx.setDest(s, 1, mapMxDst(t.mx_dst2[s]), t.mx_sens2[s]);
            mx.setDest(s, 2, mapMxDst(t.mx_dst3[s]), t.mx_sens3[s]);
            mx.setDest(s, 3, mapMxDst(t.mx_dst4[s]), t.mx_sens4[s]);
        }
        dsp::ModMatrix::SourceFrame fr;
        fr.velocity       = vel;
        fr.key            = (note - 60) / 64.0f;
        fr.aftertouch     = aft;
        fr.polyAftertouch = poly_aft;
        fr.modWheel       = mod;
        fr.pitchBend      = bend_wh;
        fr.cc[0] = cc3 ? cc3[0] : 0;
        fr.cc[1] = cc3 ? cc3[1] : 0;
        fr.cc[2] = cc3 ? cc3[2] : 0;
        fr.cc[3] = expr;
        fr.lfo1      = l1;
        fr.lfo2      = l2;
        fr.stepLfo   = (pp.lfo1_shape == kLfoStep) ? l1 : 0;
        fr.pitchEnv  = pe;
        fr.filterEnv = fe;
        fr.ampEnv    = ae;
        fr.randomNote = mx.randomNote();
        mx.setAll(fr);
        mx.evaluate();
        // FX-modulation dests are not in ModMatrix; apply as 0..1 offsets
        // to MFX P1..P8. Defaults (no such dest) leave mfx_mod at 0.
        memset(mfx_mod, 0, sizeof(mfx_mod));
        auto srcVal = [&](int s) -> float {
            switch (s) {
                case kMxMod:     return fr.modWheel;
                case kMxBend:    return fr.pitchBend;
                case kMxVel:     return fr.velocity;
                case kMxKey:     return fr.key;
                case kMxLfo1:    return l1;
                case kMxLfo2:    return l2;
                case kMxFltEnv:  return fe;
                case kMxAmpEnv:  return ae;
                case kMxExpr:    return fr.cc[3];
                case kMxAft:     return fr.aftertouch;
                case kMxPolyAft: return fr.polyAftertouch;
                case kMxCc1:     return fr.cc[0];
                case kMxCc2:     return fr.cc[1];
                case kMxCc3:     return fr.cc[2];
                case kMxStepLfo: return fr.stepLfo;
                case kMxPitEnv:  return pe;
                case kMxRand:  return fr.randomNote;
                default: return 0.f;
            }
        };
        auto accMfx = [&](int dst, float sens, float src) {
            if (!isMfxDest(dst) || sens == 0.f) return;
            int sl = mfxDestSlot(dst);
            int pr = mfxDestParam(dst);
            if (pr < 0 || pr >= 8) return;
            mfx_mod[sl][pr] += src * (sens / 63.f);
        };
        for (int s = 0; s < 4; s++) {
            const float sv = srcVal(t.mx_src[s]);
            accMfx(t.mx_dst[s],  t.mx_sens[s],  sv);
            accMfx(t.mx_dst2[s], t.mx_sens2[s], sv);
            accMfx(t.mx_dst3[s], t.mx_sens3[s], sv);
            accMfx(t.mx_dst4[s], t.mx_sens4[s], sv);
        }
        // fe/ae used above — they are assigned just before this block.
        const float mx_pitch = mx.pitchSemitones();
        const float mx_pw    = mx.dest(dsp::ModMatrix::kPw) * 63.f;
        const float mx_amp   = mx.dest(dsp::ModMatrix::kLevel);
        const float mx_pan   = mx.dest(dsp::ModMatrix::kPan);
        c_mx_cut   = mx.dest(dsp::ModMatrix::kCutoff)    * 400.f;
        c_mx_reso  = mx.dest(dsp::ModMatrix::kResonance) * 200.f;
        c_mx_lfor  = mx.dest(dsp::ModMatrix::kLfo1Rate);
        c_mx_struct = mx.dest(dsp::ModMatrix::kStructure);
        c_mx_xmod   = mx.dest(dsp::ModMatrix::kXmod);
        c_mx_lfo1d  = mx.dest(dsp::ModMatrix::kLfo1Depth);
        c_mx_lfo2d  = mx.dest(dsp::ModMatrix::kLfo2Depth);
        {
            float lfoPan = (pp.lfo1_pan != 0.f) ? (l1 * pp.lfo1_pan * 0.01f) : 0.f;
            float pan0 = use_space_ ? space_.pan() : base_pan;
            float pan = mpc::dsp::clamp(pan0 + mx_pan + lfoPan, -1.f, 1.f);
            if (use_space_ && pp.bias_lvl == 0.f && pp.pan_mode != 0) {
                // Equal-power from the (possibly modulated) pan; bias already in space_ gains.
                float ang = (pan + 1.f) * 0.25f * mpc::dsp::kPi;
                pan_l = std::cos(ang) * space_.biasGain();
                pan_r = std::sin(ang) * space_.biasGain();
            } else if (use_space_ && mx_pan == 0.f && lfoPan == 0.f) {
                pan_l = space_.gainL();
                pan_r = space_.gainR();
            } else {
                float ang = (pan + 1.f) * 0.25f * mpc::dsp::kPi;
                pan_l = std::cos(ang);
                pan_r = std::sin(ang);
            }
        }

        if (t.analog > 0.5f) {
            arng = arng * 1664525u + 1013904223u;
            float nse = ((int)(arng >> 16) / 32768.f) - 1.f;
            analog_n += (0.0002f + 0.0015f * t.analog / 127.f) * (float)period * (nse - analog_n);
            analog_l += 0.0004f * (float)period * (nse * 0.3f - analog_l);
        }

        float uni_cents = 0;
        if (t.unison && t.unison_sz > 1) {
            float span = t.uni_det;
            float pos = ((float)uni / (float)(t.unison_sz - 1) - 0.5f) * 2.f;
            uni_cents = pos * span;
        }
        const float lfo1d = 1.f + c_mx_lfo1d;
        const float bsemi = pp.recv_bend ? bend_semi : 0.f;
        const float expr_g = pp.recv_expr ? 1.f : 1.f; // expression applied at engine; flag used in Engine
        (void)expr_g;
        float vib_cents = l1 * (pp.lfo1_pitch * 0.5f + t.vibrato * 0.35f + mod * 30.f) * lfo1d;
        float pit_cents = pe * pp.pit_depth * 2.0f;
        float pstep = (pp.lfo1_pstep != 0.f) ? (l1 * pp.lfo1_pstep) : 0.f; // -72..72 st
        float Ld = 0, Rd = 0;
        dsp::stereoDetune(t.stereo_det, Ld, Rd);
        float st_cents = 0;
        if (t.stereo_det > 0.5f)
            st_cents = (base_pan < 0.f) ? Ld : Rd;
        float kf_st = (pp.pit_kf != 0.f) ? (pp.pit_kf * (float)(note - 60) / 100.f) : 0.f;
        float note_p = porta + (float)pp.coarse + (float)pp.oct * 12.f + pp.fine / 100.f
                     + bsemi
                     + vib_cents / 100.f + pit_cents / 100.f + uni_cents / 100.f
                     + analog_n * (t.analog / 127.f) * 0.3f
                     + mx_pitch
                     + dsp::stretchCents(porta, t.stretch) / 100.f
                     + rand_cents / 100.f
                     + st_cents / 100.f
                     + kf_st
                     + pstep;
        c_freq = mpc::dsp::midiToHz(note_p, t.tune);
        c_pw = (pp.pwm + pp.lfo2_pw) * l2 + mx_pw;

        float gain = (pp.amp_level / 127.f) * (t.tone_level / 127.f) * ae * vel_scale;
        gain *= mpc::dsp::clamp(1.0f + mx_amp + analog_l, 0.0f, 2.0f);
        gain *= 1.0f + l1 * (pp.lfo1_amp / 100.f) * lfo1d;
        gain *= fade_g * soft_g;
        if (osc.finished && ae < 0.001f) { active = false; }
        // Oneshot envelopes go idle without note-off; free the slot even
        // if the key is still held, so Close Kit cannot exhaust voices.
        if (amp.idle() && (!held || amp.oneshot())) {
            active = false;
            held = false;
        }
        last_amp = gain;
        // Interpolate gain across the control period.
        c_gain_d = (gain - c_gain) / (float)period;

        // Filter coeffs at control rate (same cadence as the old every-16 path).
        float cut = pp.cutoff + t.cutoff_mac + fe * pp.flt_depth * (1023.f/63.f)
                  + (note - 60) * (pp.flt_kf / 200.f) * 24.f
                  + vel * pp.flt_vs * 2.f
                  + l1 * (pp.lfo1_filt / 100.f) * 200.f * lfo1d
                  + c_mx_cut;
        float reso_vs = (pp.reso_vs != 0.f) ? (vel * pp.reso_vs * 2.f) : 0.f;
        float reso = mpc::dsp::clamp((pp.reso + t.reso_mac + c_mx_reso + reso_vs) / 1023.f, 0.f, 0.97f);
        float cut_hz = cutoffHz(cut) * soft_br;
        // Junction Full is ~4.5x Ladder: Eco on Quality=Eco, unison sides,
        // and Heavy voice-limit programs.
        const bool junc = (pp.flt_type == kFltJunction);
        const bool eco_f = (t.quality >= 1) || (uni > 0) || (junc && t.voice_lim >= 2);
        filt.set(pp.flt_type, pp.flt_slope, cut_hz, reso,
                 (pp.hpf > 0.5f) ? cutoffHz(pp.hpf) : 0.f, eco_f);
        // Per-partial EQ: only rebuild the three biquads when a gain,
        // frequency, Q, or the on flag actually changes. Same inputs
        // give the same coefficients, so skipping is bit-exact with v0.6.
        {
            const bool  eon = pp.eq_on;
            const float loh = pp.eq_lo_hz,  lod = pp.eq_lo_db  + mx.eqLowDb();
            const float midh= pp.eq_mid_hz, midq= pp.eq_mid_q, midd = pp.eq_mid_db + mx.eqMidDb();
            const float hih = pp.eq_hi_hz,  hid = pp.eq_hi_db  + mx.eqHighDb();
            if (!eq_set_ok_
                || eon  != eq_on_c_
                || loh  != eq_lo_hz_c_  || lod  != eq_lo_db_c_
                || midh != eq_mid_hz_c_ || midq != eq_mid_q_c_ || midd != eq_mid_db_c_
                || hih  != eq_hi_hz_c_  || hid  != eq_hi_db_c_) {
                eq.set(eon, loh, lod, midh, midq, midd, hih, hid);
                eq_set_ok_ = true;
                eq_on_c_ = eon;
                eq_lo_hz_c_ = loh; eq_lo_db_c_ = lod;
                eq_mid_hz_c_ = midh; eq_mid_q_c_ = midq; eq_mid_db_c_ = midd;
                eq_hi_hz_c_ = hih; eq_hi_db_c_ = hid;
                eq_set_count++;
            }
        }
        osc.gain_lin = mpc::dsp::dbToGain(mpc::dsp::clamp(pp.gain_db, -18.f, 12.f)) * 0.5f;

        // MultiSaw / bandlimited Tri2, Tri3, Sine2 at control rate.
        const bool cheap = (uni > 0) || (t.quality >= 1);
        osc.use_ssaw = false;
        if (pp.osc_type == kOscMultiSaw) {
            osc.use_ssaw = true;
            osc.ssaw.setCount(mpc::dsp::clamp(pp.ssaw_n, 1, 9));
            osc.ssaw.setDetune(pp.ssaw_det);
            osc.ssaw.setMix(mpc::dsp::clamp(pp.ssaw_mix, 0.f, 1.f));
            osc.ssaw.setWave(dsp::MultiSaw::kSaw);
            osc.ssaw.setQuality(cheap ? dsp::MultiSaw::kEco : dsp::MultiSaw::kFull);
            osc.ssaw.setFreq(c_freq);
            osc.ssaw.setInvert(pp.inv);
        } else if (pp.osc_type == kOscVA) {
            int vw = pp.va_wave;
            if (vw == kTri2 || vw == kTri3 || vw == kSine2) {
                osc.use_ssaw = true;
                osc.ssaw.setCount(1);
                osc.ssaw.setWave(vw == kTri2 ? dsp::MultiSaw::kTri2
                                 : vw == kTri3 ? dsp::MultiSaw::kTri3
                                 : dsp::MultiSaw::kSine2);
                // Tri2 Full is ~12× a single saw; use Eco on unison sides
                // and whenever Quality is Eco. Heavy programs should pick Eco.
                bool eco_tri = cheap;
                osc.ssaw.setQuality(eco_tri ? dsp::MultiSaw::kEco : dsp::MultiSaw::kFull);
                osc.ssaw.setFreq(c_freq);
                osc.ssaw.setInvert(pp.inv);
            }
        }
    }

    // Audio-rate oscillator only. Structure runs on this sample, then applyFiltPan.
    float renderOsc(const ToneParams& t, float sr, bool& wrapped) {
        wrapped = false;
        if (!active) return 0;
        if (use_pdly && !pdly.sounding()) { c_gain += c_gain_d; return 0; }
        if (delay > 0) { delay--; c_gain += c_gain_d; return 0; }
        const float g0 = c_gain, g1 = c_gain + c_gain_d;
        c_gain += c_gain_d;
        if (steal_fading) {
            steal_g -= 1.0f / (sr * 0.008f); // ~8 ms fade
            if (steal_g <= 0.0f) { forceOff(); return 0; }
        }
        if (g0 < 1.0e-5f && g1 < 1.0e-5f && !held && !steal_fading) {
            if (amp.idle()) active = false;
            return 0;
        }
        const auto& pp = t.p[partial];
        const bool cheap = (uni > 0);
        // MultiSaw X-Mod: 1-sample delayed PM, equivalent to phase += pm
        // (freq += pm*sr for one tick). Vendored MultiSaw keeps phase_ private.
        if (osc.use_ssaw && ssaw_pm_ != 0.f) {
            const float f0 = osc.ssaw.freq();
            osc.ssaw.setFreq(f0 + ssaw_pm_ * sr);
            float s = osc.render(c_freq, sr, pp, c_pw, wrapped, cheap);
            osc.ssaw.setFreq(f0);
            ssaw_pm_ = 0.f;
            return s;
        }
        return osc.render(c_freq, sr, pp, c_pw, wrapped, cheap);
    }

    // HPF (hpf param) + VCF + pan + stereo width, after structure has run.
    void applyFiltPan(const ToneParams& t, float sr, float osc_s, float& ol, float& or_) {
        ol = or_ = 0;
        if (!active) return;
        const auto& pp = t.p[partial];
        float x = osc_s;
        // HPF is inside SlopeFilter::set / process (coeff at control rate).
        float y = filt.process(x);
        if (!eq.bypassed()) y = eq.process(y);
        y *= c_gain * 0.85f;
        if (steal_fading) y *= std::max(0.0f, steal_g);
        ol = y * pan_l;
        or_ = y * pan_r;
        if (pp.amp_width > 0.5f) {
            const float mid = 0.5f * (ol + or_);
            const float side = 0.5f * (ol - or_);
            const float w = 1.0f + pp.amp_width / 100.0f; // 0 = unchanged, 100 = 2x side
            ol = mid + side * w;
            or_ = mid - side * w;
        }
        (void)sr;
    }

};

// ---------- engine --------------------------------------------------------
struct Engine {
    ToneParams params;
    float sr = 44100, bpm = 120;
    float bend = 0, mod = 0, expr = 1;
    float aftertouch = 0, poly_at[128] = {}, cc_val[3] = {};
    dsp::SoftPedal  soft;
    dsp::PitchBend  pbend;
    dsp::PhaseLock  plock;
    fx::LevelPress  kit_press;
    float kit_busL_[6][512] = {}, kit_busR_[6][512] = {};
    bool  kit_press_ok_ = false;
    dsp::KitComp    kit_comps_;
    bool  kit_comps_ok_ = false;
    bool  sustain = false;
    bool  ready = false;
    bool  bank_ok = false;
    std::string bank_err;
    int   held_count = 0;
    float last_freq_note = 60;   // for porto
    uint8_t last_note = 60;
    static constexpr int kMaxV = 32;
    PartialVoice voices[kMaxV];
    fx::InsertFx insert;
    fx::ReverbFx reverb;
    fx::MfxSlot  mfx1, mfx2;
    mpc::dsp::Smoother vol;
    bool snap_vol_ = false;
    bool prepared = false;
    static constexpr int kCtrl = 16; // control-rate period, samples
    int    max_block_ = 512;
    float  cpu_budget_ = 0.85f;
    int    last_shed_ = 0;
    double last_block_cpu_ = 0;

    static int levelPressLookahead(float srate) {
        return (int)std::lround((double)srate * 0.001);
    }
    // From current params so the host sees a change on the same buffer,
    // not one buffer after MfxSlot::set() runs inside process().
    int latencySamples() const {
        const int one = levelPressLookahead(sr);
        int n = 0;
        if (params.mfx1_sw && params.mfx1_type == (int)fx::EffectId::LevelPress + 1) n += one;
        if (params.mfx2_sw && params.mfx2_type == (int)fx::EffectId::LevelPress + 1) n += one;
        return n;
    }

    bool is_ready() const { return ready; }
    bool bank_loaded() const { return bank_ok; }
    bool keep_across_program_change() const { return held_count > 0 || anySounding(); }
    bool anySounding() const {
        for (int i = 0; i < kMaxV; i++) if (voices[i].active) return true;
        // Kit voices count even after kit_id has been cleared on a program
        // change, so a ringing closed-hat is not dropped mid-tail.
        if (kit.activeVoices() > 0) return true;
        return false;
    }

    void load_bank(const std::string& path) {
        bank_ok = ensure_bank_loaded(path, bank_err);
        if (bank_ok) cacheKitWaves();
    }

    int prepare_count = 0; // tests: process() must not increment this
    dsp::DrumKit kit;
    int kit_loaded_ = 0;
    // Float copies of drum-group waves for DrumKit (which wants float*).
    // Filled in load_bank / prepare, never in process().
    struct KitWave {
        std::vector<float> pcm;
        float rootHz = 261.63f;
        int loopStart = 0, loopEnd = 0, group = -1, root = 60;
    };
    std::vector<KitWave> kit_waves_;

    static bool kitLookup(void* ctx, int waveId, int midi, int vel, dsp::SampleView& out) {
        auto* e = static_cast<Engine*>(ctx);
        if (!e || waveId < 0) return false;
        auto& b = shared_bank();
        if (!b.loaded) return false;
        // waveId is a wave-group id. Find the closest root for this key/vel.
        const WaveView* w = b.find(waveId, midi, vel);
        if (!w || !w->data || w->frames < 2) return false;
        // Locate a cached float copy (matched by data pointer / group+root).
        for (auto& kw : e->kit_waves_) {
            if (kw.group == (int)w->group && kw.root == (int)w->root && (int)kw.pcm.size() == (int)w->frames) {
                out.data = kw.pcm.data();
                out.frames = (int)kw.pcm.size();
                out.channels = 1;
                out.rootHz = kw.rootHz;
                out.sampleRate = 44100.0f;
                out.loopStart = kw.loopStart;
                out.loopEnd = kw.loopEnd;
                return true;
            }
        }
        return false;
    }

    void cacheKitWaves() {
        kit_waves_.clear();
        auto& b = shared_bank();
        if (!b.loaded) return;
        // Percussion groups: BassDrum..Timpani (21-27), Gong (49), KitXtra (50).
        auto want = [](int g) {
            return (g >= 21 && g <= 27) || g == 49 || g == 50;
        };
        kit_waves_.reserve(64);
        for (uint32_t i = 0; i < b.count; i++) {
            const WaveView& w = b.waves[i];
            if (!want((int)w.group) || !w.data || w.frames < 2) continue;
            KitWave kw;
            kw.pcm.resize(w.frames);
            for (uint32_t k = 0; k < w.frames; k++) kw.pcm[k] = w.at(k);
            kw.rootHz = mpc::dsp::midiToHz((float)w.root);
            kw.loopStart = (int)w.loop_start;
            kw.loopEnd = (int)w.loop_end;
            kw.group = (int)w.group;
            kw.root = (int)w.root;
            kit_waves_.push_back(std::move(kw));
        }
    }

    void loadKit(int id) {
        // In-place configuration; no allocation of the kit itself (prepare did that).
        // Reset every key's first layer off, then fill the chosen kit.
        for (int k = 21; k <= 108; k++) {
            auto& key = kit.key(k);
            key.layer[0].on = false;
            key.layer[1].on = false;
            key.layer[2].on = false;
            key.layer[3].on = false;
            key.muteGroup = 0;
            key.oneshot = true;
            key.assign = dsp::DrumAssign::Single;
            key.decay = 500;
            key.compBus = 0;
            key.fltType = 0; key.fltSlope = 0; key.fltTopo = 0;
            key.cutoff = 1023.f; key.reso = 0; key.fltDepth = 0;
            key.eqOn = false; key.eqLoDb = 0; key.eqMidDb = 0; key.eqHiDb = 0;
            key.atkOff = 0; key.decOff = 0; key.relOff = 0;
            key.level = 127; key.pan = 0;
        }
        auto setLayer = [&](int midi, int group, int layer, float gain, int vlo=1, int vhi=127) {
            auto& key = kit.key(midi);
            auto& L = key.layer[layer];
            L.on = true;
            L.waveId = group;
            L.gainDb = gain;
            L.vlo = vlo;
            L.vhi = vhi;
        };
        if (id == 1) {
            // Acoustic kit, GM-ish: C1 kick, D1 snare, F#1 closed, A#1 open,
            // G#1 pedal, toms on F1/A1/C2, cymbal E2, conga G2.
            setLayer(36, 21 /*BassDrum*/, 0, 6.f); kit.key(36).compBus = 1;
            setLayer(35, 21, 0, 3.f); kit.key(35).compBus = 1;
            setLayer(38, 22 /*Snare*/, 0, 6.f); kit.key(38).compBus = 3;
            setLayer(40, 22, 0, 4.f); kit.key(40).compBus = 3;
            // Closed/pedal hats: the Hat wave peaks at ~11 ms and is itself
            // quiet (−42 dBFS). A decay of 250 is only 14 ms, so the
            // 4th-power envelope has already collapsed. Lengthen and boost.
            setLayer(42, 23 /*Hat*/, 0, 18.f); kit.key(42).muteGroup = 1; kit.key(42).decay = 620;
            kit.key(42).compBus = 2;
            setLayer(44, 23, 0, 14.f); kit.key(44).muteGroup = 1; kit.key(44).decay = 550;
            kit.key(44).compBus = 2;
            setLayer(46, 23, 0, 6.f); kit.key(46).muteGroup = 1; kit.key(46).decay = 700;
            kit.key(46).compBus = 2;
            setLayer(43, 24 /*Tom*/, 0, 4.f);
            setLayer(45, 24, 0, 4.f);
            setLayer(47, 24, 0, 4.f);
            setLayer(48, 24, 0, 3.f);
            setLayer(50, 24, 0, 3.f);
            setLayer(49, 25 /*Cymbal*/, 0, 2.f); kit.key(49).decay = 800;
            setLayer(51, 25, 0, 1.f); kit.key(51).decay = 800;
            setLayer(37, 50 /*KitXtra*/, 0, 3.f);
            setLayer(39, 50, 0, 3.f);
            setLayer(54, 49 /*Gong*/, 0, 0.f); kit.key(54).decay = 900;
        } else if (id == 2) {
            // Percussion: conga, timpani, gong, kit extras across a wider range.
            setLayer(60, 26 /*Conga*/, 0, 6.f);
            setLayer(62, 26, 0, 5.f);
            setLayer(64, 26, 0, 5.f);
            setLayer(65, 27 /*Timpani*/, 0, 6.f);
            setLayer(67, 27, 0, 6.f);
            setLayer(69, 27, 0, 6.f);
            setLayer(72, 49 /*Gong*/, 0, 2.f); kit.key(72).decay = 900;
            setLayer(74, 50 /*KitXtra*/, 0, 4.f);
            setLayer(76, 50, 0, 4.f);
            setLayer(55, 25 /*Cymbal*/, 0, 1.f); kit.key(55).decay = 850;
        } else if (id == 3) {
            // Hats and metals: closed/open/pedal hats with choke group 1,
            // cymbals and gong, a few xtras. MULTI on metals so rolls layer.
            setLayer(42, 23, 0, 18.f); kit.key(42).muteGroup = 1; kit.key(42).decay = 620;
            kit.key(42).compBus = 2;
            setLayer(44, 23, 0, 14.f); kit.key(44).muteGroup = 1; kit.key(44).decay = 550;
            kit.key(44).compBus = 2;
            setLayer(46, 23, 0, 6.f); kit.key(46).muteGroup = 1; kit.key(46).decay = 750;
            kit.key(46).compBus = 2;
            // velocity layers on closed hat
            kit.key(42).layer[0].vlo = 1; kit.key(42).layer[0].vhi = 90;
            setLayer(42, 23, 1, 20.f, 91, 127);
            setLayer(49, 25, 0, 3.f); kit.key(49).decay = 850; kit.key(49).assign = dsp::DrumAssign::Multi;
            setLayer(51, 25, 0, 2.f); kit.key(51).decay = 850; kit.key(51).assign = dsp::DrumAssign::Multi;
            setLayer(54, 49, 0, 1.f); kit.key(54).decay = 950; kit.key(54).assign = dsp::DrumAssign::Multi;
            setLayer(37, 50, 0, 4.f);
            setLayer(39, 50, 0, 4.f);
            // C3 and the nearby chord notes so middle-C playing and the
            // factory silent-check (48/52/55) produce sound on this kit.
            setLayer(48, 25 /*Cymbal*/, 0, 3.f); kit.key(48).decay = 800;
            kit.key(48).assign = dsp::DrumAssign::Multi;
            setLayer(52, 50, 0, 3.f);
            setLayer(55, 49, 0, 1.f); kit.key(55).decay = 900;
            kit.key(55).assign = dsp::DrumAssign::Multi;
        } else if (id == 4) {
            // Studio kit: acoustic map plus per-key TVF / EQ and six buses.
            setLayer(36, 21, 0, 6.f); kit.key(36).compBus = 1;
            setLayer(35, 21, 0, 3.f); kit.key(35).compBus = 1;
            setLayer(38, 22, 0, 6.f); kit.key(38).compBus = 2;
            setLayer(40, 22, 0, 4.f); kit.key(40).compBus = 2;
            setLayer(42, 23, 0, 18.f); kit.key(42).muteGroup = 1; kit.key(42).decay = 620;
            kit.key(42).compBus = 3;
            setLayer(44, 23, 0, 14.f); kit.key(44).muteGroup = 1; kit.key(44).decay = 550;
            kit.key(44).compBus = 3;
            setLayer(46, 23, 0, 6.f); kit.key(46).muteGroup = 1; kit.key(46).decay = 700;
            kit.key(46).compBus = 3;
            setLayer(43, 24, 0, 4.f); kit.key(43).compBus = 4;
            setLayer(45, 24, 0, 4.f); kit.key(45).compBus = 4;
            setLayer(47, 24, 0, 4.f); kit.key(47).compBus = 4;
            setLayer(48, 24, 0, 3.f); kit.key(48).compBus = 4;
            setLayer(50, 24, 0, 3.f); kit.key(50).compBus = 4;
            setLayer(49, 25, 0, 2.f); kit.key(49).decay = 800; kit.key(49).compBus = 5;
            setLayer(51, 25, 0, 1.f); kit.key(51).decay = 800; kit.key(51).compBus = 5;
            setLayer(37, 50, 0, 3.f); kit.key(37).compBus = 6;
            setLayer(39, 50, 0, 3.f); kit.key(39).compBus = 6;
            setLayer(54, 49, 0, 0.f); kit.key(54).decay = 900; kit.key(54).compBus = 6;
            auto& kick = kit.key(36);
            kick.fltType = 1; kick.fltSlope = 0; kick.cutoff = 720; kick.reso = 80;
            kick.eqOn = true; kick.eqLoDb = 3.5f; kick.eqMidDb = 0; kick.eqHiDb = -1.5f;
            auto& sn = kit.key(38);
            sn.fltType = 2; sn.fltSlope = 0; sn.cutoff = 580; sn.reso = 120;
            sn.eqOn = true; sn.eqLoDb = -1.f; sn.eqMidDb = 2.5f; sn.eqHiDb = 1.5f;
            auto& hat = kit.key(42);
            hat.fltType = 3; hat.fltSlope = 0; hat.cutoff = 400; hat.eqOn = true;
            hat.eqLoDb = -6.f; hat.eqHiDb = 2.f;
        }
        applyKitUserKeys();
        kit_loaded_ = id;
    }

    void applyKitUserKeys() {
        for (int k = 0; k < 88; k++) {
            const auto& s = params.kit_keys[k];
            if (!s.user) continue;
            auto& key = kit.key(21 + k);
            key.level     = s.level;
            key.pan       = s.pan;
            key.fine      = s.fine;
            key.decay     = s.decay;
            key.keyOffset = s.keyOffset;
            key.muteGroup = s.muteGroup;
            key.output    = s.output;
            key.compBus   = s.compBus;
            key.oneshot   = s.oneshot;
            key.assign    = (s.assign == 1) ? dsp::DrumAssign::Single : dsp::DrumAssign::Multi;
            key.fltType   = s.fltType;
            key.fltSlope  = s.fltSlope;
            key.cutoff    = s.cutoff;
            key.reso      = s.reso;
            key.fltDepth  = s.fltDepth;
            key.eqOn      = s.eqOn;
            key.eqLoDb    = s.eqLoDb;
            key.eqMidDb   = s.eqMidDb;
            key.eqHiDb    = s.eqHiDb;
            key.atkOff    = s.atkOff;
            key.decOff    = s.decOff;
            key.relOff    = s.relOff;
            if (s.wave > 0) {
                key.layer[0].on = true;
                key.layer[0].waveId = s.wave - 1;
                key.layer[0].gainDb = s.gain_db;
            }
        }
    }

    bool sixCompsOn() const {
        for (int i = 0; i < 6; i++) if (params.kcomp[i].on) return true;
        return false;
    }
    void setupKitComps() {
        for (int i = 0; i < 6; i++) {
            const auto& c = params.kcomp[i];
            kit_comps_.setEnabled(i, c.on);
            if (!c.on) continue;
            auto& lp = kit_comps_.bus(i);
            lp.setParam(fx::LevelPress::kThreshold, c.thresh);
            lp.setParam(fx::LevelPress::kRatio,     c.ratio);
            lp.setParam(fx::LevelPress::kAttack,    c.atk);
            lp.setParam(fx::LevelPress::kRelease,   c.rel);
            lp.setParam(fx::LevelPress::kKnee,      c.knee);
            lp.setParam(fx::LevelPress::kGain,      c.gain);
            lp.setParam(fx::LevelPress::kMix,       c.mix);
        }
    }

    void prepare(float sampleRate, int maxBlock) {
        ++prepare_count;
        sr = sampleRate;
        if (maxBlock > max_block_) max_block_ = maxBlock;
        for (int i = 0; i < kMaxV; i++) voices[i].prepare(sr);
        insert.prepare(sampleRate, max_block_);
        reverb.prepare(sampleRate, max_block_);
        mfx1.prepare(sampleRate, max_block_);
        mfx2.prepare(sampleRate, max_block_);
        kit.prepare(sampleRate, max_block_);
        kit.setLookup(&Engine::kitLookup, this);
        if (kit_waves_.empty()) cacheKitWaves();
        kit_press.prepare(sampleRate, max_block_);
        kit_press_ok_ = true;
        kit_comps_.prepare(sampleRate, max_block_);
        kit_comps_ok_ = true;
        vol.setTime(15.0f, sampleRate);
        vol.snap(mpc::dsp::dbToGain(params.volume_db));
        prepared = true;
        ready = true;
    }
    // Mid-stream SR change: coefficients only, no allocation, no voice reset.
    void setSampleRate(float sampleRate) {
        sr = sampleRate;
        for (int i = 0; i < kMaxV; i++) {
            // Full Voice::prepare: Env4, MultiSaw, StepLfo, EQ, Junction,
            // PartialDelay. Env4 updates sr without resetting a sounding env.
            voices[i].prepare(sr);
        }
        insert.setSampleRate(sampleRate);
        reverb.setSampleRate(sampleRate);
        mfx1.setSampleRate(sampleRate);
        mfx2.setSampleRate(sampleRate);
        kit.prepare(sampleRate, max_block_);
        vol.setTime(15.0f, sampleRate);
    }
    // frac of realtime (n/sr seconds) a block may take before we shed
    // released voices. 0 disables the safety net. Default 0.85.
    void setCpuBudget(float frac) { cpu_budget_ = std::max(0.0f, frac); }
    int  lastShed() const { return last_shed_; }
    double lastBlockCpu() const { return last_block_cpu_; }

    void reset() {
        for (int i = 0; i < kMaxV; i++) voices[i].forceOff();
        kit.reset();
        kit_comps_.reset();
        if (kit_press_ok_) kit_press.reset();
        insert.reset();
        reverb.reset();
        mfx1.reset();
        mfx2.reset();
        pbend.reset();
        held_count = 0;
        sustain = false;
        // Snap the 15 ms volume smoother and flag set_params so a
        // program change never plays the first milliseconds at the
        // previous program's gain, even when the two volumes are
        // within 1 dB. Live Volume-knob moves still glide (they go
        // through set_params without this flag).
        vol.snap(mpc::dsp::dbToGain(mpc::dsp::clamp(params.volume_db, -24.f, 12.f)));
        snap_vol_ = true;
        // do not zero bend/mod — host will send current; but at rest they are 0
    }

    void set_params(const ToneParams& t) {
        const int kid = t.kit_id;
        const float old_vol = params.volume_db;
        params = t;
        if (kid != kit_loaded_) {
            if (kid > 0) loadKit(kid);
            else kit_loaded_ = 0;
        } else if (kid > 0) {
            applyKitUserKeys();
        }
        pbend.setMode(t.bend_mode);
        pbend.setRange(bendUpOf(t), bendDnOf(t), t.fine_up, t.fine_dn);
        soft.setSense(t.soft_sens);
        plock.setEnabled(t.phase_lock);
        plock.setResetOnNote(t.phase_reset);
        // A program change can jump 10 dB or more. The 15 ms volume
        // smoother would otherwise play the first note at the previous
        // program's volume — that spike is what made Analog Horns look
        // like −5 dBFS in a back-to-back program loop. Snap on a jump
        // of 1 dB or more; small Volume-knob moves still glide.
        {
            const float nv = mpc::dsp::clamp(params.volume_db, -24.f, 12.f);
            if (snap_vol_ || std::fabs(nv - old_vol) >= 1.f)
                vol.snap(mpc::dsp::dbToGain(nv));
            snap_vol_ = false;
        }
    }
    void set_pitch_bend(float b) {
        bend = mpc::dsp::clamp(b, -1.f, 1.f);
        pbend.setRange(bendUpOf(params), bendDnOf(params), params.fine_up, params.fine_dn);
        pbend.setMode(params.bend_mode);
        pbend.setWheel(bend);
    }
    void set_mod_wheel(float m)  { mod  = mpc::dsp::clamp(m,  0.f, 1.f); }
    void set_expression(float e) { expr = mpc::dsp::clamp(e,  0.f, 1.f); }
    void set_aftertouch(float a) { aftertouch = mpc::dsp::clamp(a, 0.f, 1.f); }
    void set_poly_at(int note, float a) {
        note = mpc::dsp::clamp(note, 0, 127);
        poly_at[note] = mpc::dsp::clamp(a, 0.f, 1.f);
    }
    void set_cc(int cc, float v01) {
        v01 = mpc::dsp::clamp(v01, 0.f, 1.f);
        if (cc == 67) soft.setCc(v01);
        if (cc == params.mx_cc[0]) cc_val[0] = v01;
        if (cc == params.mx_cc[1]) cc_val[1] = v01;
        if (cc == params.mx_cc[2]) cc_val[2] = v01;
    }
    void set_sustain(bool s) {
        const bool rising = s && !sustain;
        sustain = s;
        if (!s) {
            for (int i = 0; i < kMaxV; i++)
                if (voices[i].active && !voices[i].held) voices[i].release();
        } else if (rising) {
            for (int i = 0; i < kMaxV; i++) {
                if (!voices[i].active || voices[i].held) continue;
                const auto& pp = params.p[voices[i].partial];
                if (!pp.recv_redamper) continue;
                voices[i].holdf_.setSustain(true);
                if (voices[i].holdf_.redamperFired()) {
                    voices[i].amp.trigger();
                    voices[i].held = true;
                    voices[i].holdf_.clearRedamperFired();
                }
            }
        }
    }
    void set_tempo(float b) { bpm = (b > 1.f) ? b : 120.f; }

    int activePartials() const {
        int n = 0; for (int i = 0; i < 4; i++) if (params.p[i].on) n++;
        return std::max(1, n);
    }
    // Junction Full is ~4.5× Ladder (~17 µs/voice). Eight Junction
    // Full voices is 4.80% desktop; cap at 4 when Quality is Full so
    // Junction Pad stays near 2.4%. Eco keeps the programmed limit.
    int effectiveVoiceCap() const {
        int cap = std::min(voiceCap(params.voice_lim), kMaxV);
        if (params.quality < 1) {
            for (int i = 0; i < 4; i++) {
                if (params.p[i].on && params.p[i].flt_type == kFltJunction) {
                    cap = std::min(cap, 4);
                    break;
                }
            }
        }
        if (params.slope24_lim) {
            for (int i = 0; i < 4; i++) {
                if (params.p[i].on && params.p[i].flt_slope == 2) {
                    cap = std::max(4, (cap * 3) / 4);
                    break;
                }
            }
        }
        return cap;
    }

    // Cap-counted voices: active and not in a steal/CC120 fade.
    int soundingPartials() const {
        int n = 0;
        for (int i = 0; i < kMaxV; i++)
            if (voices[i].active && !voices[i].steal_fading) n++;
        return n;
    }

    int allocSlot(float new_vel) {
        (void)new_vel;
        const int cap = effectiveVoiceCap();
        // Under the cap, hand out a free slot. At or over the cap, fade a
        // victim first (unison voices each count). Fading voices live in
        // the leftover slots up to kMaxV and do not count toward the cap.
        if (soundingPartials() >= cap) {
            int best = -1;
            if (params.prio == 1) {
                // loudest priority = steal quietest
                float lo = 1e9f;
                for (int i = 0; i < kMaxV; i++) {
                    if (!voices[i].active || voices[i].steal_fading) continue;
                    if (!voices[i].held && voices[i].last_amp < lo) {
                        lo = voices[i].last_amp; best = i;
                    }
                }
                if (best < 0) {
                    for (int i = 0; i < kMaxV; i++) {
                        if (!voices[i].active || voices[i].steal_fading) continue;
                        if (voices[i].last_amp < lo) { lo = voices[i].last_amp; best = i; }
                    }
                }
            } else {
                // last = steal oldest
                float oldest = -1.f;
                for (int i = 0; i < kMaxV; i++) {
                    if (!voices[i].active || voices[i].steal_fading) continue;
                    if (!voices[i].held && voices[i].age > oldest) {
                        oldest = voices[i].age; best = i;
                    }
                }
                if (best < 0) {
                    for (int i = 0; i < kMaxV; i++) {
                        if (!voices[i].active || voices[i].steal_fading) continue;
                        if (voices[i].age > oldest) { oldest = voices[i].age; best = i; }
                    }
                }
            }
            if (best >= 0) voices[best].beginStealFade();
        }
        for (int i = 0; i < kMaxV; i++)
            if (!voices[i].active) return i;
        // Every slot is taken (cap + fades). Hard-take the most-faded.
        int hard = 0;
        float fg = 2.f;
        for (int i = 0; i < kMaxV; i++) {
            if (voices[i].steal_fading && voices[i].steal_g < fg) {
                fg = voices[i].steal_g; hard = i;
            } else if (!voices[i].held && voices[i].age >= voices[hard].age) {
                hard = i;
            }
        }
        voices[hard].forceOff();
        return hard;
    }

    void note_on(uint8_t n, float v) {
        if (v <= 0.f) { note_off(n); return; }
        v = mpc::dsp::clamp(v, 0.f, 1.f);
        if (params.kit_id > 0) {
            if (kit_loaded_ != params.kit_id) loadKit(params.kit_id);
            kit.noteOn((int)n, (int)std::lround(v * 127.f));
            last_note = n; last_freq_note = (float)n;
            held_count = 1;
            return;
        }
        // Eco (quality==1): drop unison sides and cap at two partials.
        const bool eco = params.quality >= 1;
        int uni = (!eco && params.unison) ? mpc::dsp::clamp(params.unison_sz, 2, 8) : 1;
        if (params.pcm_uni_cap && uni > 1) {
            for (int i = 0; i < 4; i++) {
                if (params.p[i].on && (params.p[i].osc_type == kOscPCM
                                    || params.p[i].osc_type == kOscPcmSync)) {
                    uni = 1; break;
                }
            }
        }
        const int max_parts = eco ? 2 : 4;
        int parts_used = 0;
        const bool mono = params.mode != 0;
        float glide_from = last_freq_note;
        if (mono) {
            bool anyHeld = false;
            for (int i = 0; i < kMaxV; i++) {
                if (voices[i].active && voices[i].held) {
                    anyHeld = true;
                    glide_from = (params.porto_start == 1) ? last_freq_note : voices[i].porta;
                }
            }
            // True legato only while a voice is still held. A new note
            // arriving during release retriggers, otherwise it would
            // re-hold a near-zero envelope and come out silent.
            if (params.legato && anyHeld) {
                const int interval = params.legato_int;
                const int dist = std::abs((int)n - (int)last_note);
                if (interval <= 0 || dist <= interval) {
                    for (int i = 0; i < kMaxV; i++) if (voices[i].active && voices[i].held) {
                        voices[i].note = n;
                        voices[i].held = true;
                    }
                    last_note = n; last_freq_note = (float)n;
                    held_count = 1;
                    return;
                }
            }
            for (int i = 0; i < kMaxV; i++) if (voices[i].active) voices[i].release();
        }

        int started[32];
        int nStarted = 0;
        for (int p = 0; p < 4; p++) {
            const auto& pp = params.p[p];
            if (!pp.on) continue;
            dsp::KeyVelFade fade;
            fade.setKey(pp.klo, pp.khi, pp.kfade_lo, pp.kfade_hi);
            fade.setVel(pp.vlo, pp.vhi, pp.vfade_lo, pp.vfade_hi);
            int vel127 = (int)std::lround(v * 127.f);
            if (vel127 < 1) vel127 = 1;
            float fg = fade.gain((int)n, vel127);
            if (fg <= 0.f) continue;
            if (parts_used >= max_parts) continue;
            ++parts_used;
            uint32_t del = 0;
            // Legacy Normal un-synced delay keeps the historical 0.15*envSec
            // scale so existing programs sound the same. Other modes use
            // PartialDelay (full envSec / tempo-sync).
            if (pp.delay_mode == 0 && !pp.delay_sync && pp.delay_t > 1.f)
                del = (uint32_t)(envSec(pp.delay_t) * sr * 0.15f);
            for (int u = 0; u < uni; u++) {
                // allocSlot steals (with a fade) when at the cap; call it once.
                int sl = allocSlot(v);
                float gfrom = (params.porto && (mono || params.legato)) ? glide_from : (float)n;
                voices[sl].start(params, p, n, v, u, sr, params.porto ? gfrom : (float)n,
                                 del, fg, sl);
                pbend.setMode(params.bend_mode);
                pbend.setRange(bendUpOf(params), bendDnOf(params), params.fine_up, params.fine_dn);
                pbend.noteOn(sl);
                if (nStarted < 32) started[nStarted++] = sl;
            }
        }
        // Phase lock across the partials started for this note.
        if (nStarted > 0) {
            float ph[4] = {};
            int nph = nStarted < 4 ? nStarted : 4;
            for (int i = 0; i < nph; i++) ph[i] = voices[started[i]].osc.phase;
            plock.setEnabled(params.phase_lock);
            plock.setResetOnNote(params.phase_reset);
            plock.noteOn(ph, nph, (std::uint32_t)n * 97u + 1u);
            for (int i = 0; i < nph; i++) voices[started[i]].osc.phase = ph[i];
        }
        last_note = n;
        last_freq_note = (float)n;
        recountHeld();
    }

    void note_off(uint8_t n) {
        if (params.kit_id > 0) {
            kit.noteOff((int)n);
            recountHeld();
            return;
        }
        for (int i = 0; i < kMaxV; i++) {
            if (voices[i].active && voices[i].note == n) {
                voices[i].held = false;
                if (voices[i].use_pdly) {
                    voices[i].pdly.noteOff();
                    const int md = voices[i].pdly.mode();
                    // KeyOffDecay / Hold-pending / KeyOffNormal: don't
                    // release the envelope at raw note-off.
                    if (md == dsp::PartialDelay::kKeyOffDecay
                        || md == dsp::PartialDelay::kKeyOffNormal
                        || (md == dsp::PartialDelay::kHold && voices[i].pdly.pending())) {
                        continue;
                    }
                }
                const auto& pp = params.p[voices[i].partial];
                voices[i].holdf_.setSustain(sustain);
                voices[i].holdf_.noteOff();
                if (pp.damper_free || !pp.recv_hold || !sustain)
                    voices[i].release();
            }
        }
        recountHeld();
    }
    void all_notes_off() {
        if (params.kit_id > 0) kit.allNotesOff();
        for (int i = 0; i < kMaxV; i++) if (voices[i].active) {
            voices[i].held = false;
            voices[i].release();
        }
        sustain = false;
        held_count = 0;
    }
    // CC120 All Sound Off: immediate kill with a short fade (not a release).
    void all_sound_off() {
        if (params.kit_id > 0) kit.allSoundOff();
        for (int i = 0; i < kMaxV; i++) if (voices[i].active)
            voices[i].beginStealFade();
        sustain = false;
        held_count = 0;
    }
    void recountHeld() {
        int h = 0;
        bool seen[128] = {};
        for (int i = 0; i < kMaxV; i++) if (voices[i].active && voices[i].held) {
            if (!seen[voices[i].note]) { seen[voices[i].note] = true; h++; }
        }
        held_count = h;
    }

    void shedOldestReleased(int count = 2) {
        int shed = 0;
        for (int k = 0; k < count; k++) {
            int best = -1; float oldest = -1.f;
            for (int i = 0; i < kMaxV; i++) {
                if (!voices[i].active || voices[i].held || voices[i].steal_fading) continue;
                if (voices[i].age > oldest) { oldest = voices[i].age; best = i; }
            }
            if (best < 0) break;
            voices[best].beginStealFade();
            ++shed;
        }
        last_shed_ = shed;
    }

    void process(float* L, float* R, int n) {
        if (!prepared) { for (int i = 0; i < n; i++) { if (L) L[i] = 0; if (R) R[i] = 0; } return; }
        if (n <= 0) return;
        const auto t0 = std::chrono::steady_clock::now();
        vol.setTarget(mpc::dsp::dbToGain(mpc::dsp::clamp(params.volume_db, -24.f, 12.f)));

        insert.set(params.fx_sw ? params.fx_type : 0,
                   params.fx_p1, params.fx_p2, params.fx_p3, params.fx_p4, bpm);
        reverb.set(params.rev_sw ? params.rev_type : 0,
                   params.rev_time, params.rev_damp, params.rev_send);
        {
            float p1[11], p2[11];
            for (int i = 0; i < 11; i++) {
                p1[i] = params.mfx1_p[i];
                p2[i] = params.mfx2_p[i];
            }
            for (int v = 0; v < kMaxV; v++) {
                if (!voices[v].active) continue;
                for (int i = 0; i < 8; i++) {
                    p1[i] += voices[v].mfx_mod[0][i];
                    p2[i] += voices[v].mfx_mod[1][i];
                }
            }
            for (int i = 0; i < 11; i++) {
                p1[i] = mpc::dsp::clamp(p1[i], 0.f, 1.f);
                p2[i] = mpc::dsp::clamp(p2[i], 0.f, 1.f);
            }
            mfx1.set(params.mfx1_type, params.mfx1_sw, p1);
            mfx2.set(params.mfx2_type, params.mfx2_sw, p2);
            mfx1.setBpm(bpm);
            mfx2.setBpm(bpm);
        }

        if (params.kit_id > 0) {
            // DrumKit::process ADDS into the buffers — zero them first.
            if (L) std::memset(L, 0, (size_t)n * sizeof(float));
            if (R) std::memset(R, 0, (size_t)n * sizeof(float));
            kit.setQuality(params.quality >= 1 ? dsp::DrumKit::kEco : dsp::DrumKit::kFull);
            if (sixCompsOn() && kit_comps_ok_ && n <= 512) {
                float* bL[6], *bR[6];
                for (int b = 0; b < 6; b++) {
                    std::memset(kit_busL_[b], 0, (size_t)n * sizeof(float));
                    std::memset(kit_busR_[b], 0, (size_t)n * sizeof(float));
                    bL[b] = kit_busL_[b];
                    bR[b] = kit_busR_[b];
                }
                kit.process(L, R, n, bL, bR, /*writeMainForBussed*/false);
                setupKitComps();
                kit_comps_.processBuses(bL, bR, n);
                kit_comps_.mixTo(L, R, bL, bR, n, 1.f);
            } else if (params.kit_comp > 0.001f && kit_press_ok_ && n <= 512) {
                float* bL[6], *bR[6];
                for (int b = 0; b < 6; b++) {
                    std::memset(kit_busL_[b], 0, (size_t)n * sizeof(float));
                    std::memset(kit_busR_[b], 0, (size_t)n * sizeof(float));
                    bL[b] = kit_busL_[b];
                    bR[b] = kit_busR_[b];
                }
                kit.process(L, R, n, bL, bR);
                kit_press.setParam(fx::LevelPress::kMix, params.kit_comp);
                for (int b = 0; b < 6; b++) {
                    kit_press.process(bL[b], bR[b], n);
                    for (int i = 0; i < n; i++) {
                        if (L) L[i] += bL[b][i] * params.kit_comp;
                        if (R) R[i] += bR[b][i] * params.kit_comp;
                    }
                }
            } else {
                kit.process(L, R, n);
            }
        } else {

        const float porto_sec = envSec(params.porto_t) * ((params.porto_ty == 1) ? 1.f : 0.5f);
        const float porto_c = (params.porto && porto_sec > 0.0005f)
            ? (1.f - std::exp(-1.f / (porto_sec * sr))) : 1.f;

        const bool do_struct = (params.struct12 != kStrOff && (params.struct12_dep + params.struct12_dep2) > 0.1f)
                            || (params.struct34 != kStrOff && (params.struct34_dep + params.struct34_dep2) > 0.1f);
        const float tpan = params.tone_pan / 63.f;
        const bool do_pan = std::fabs(tpan) > 0.01f;

        // Compact active-voice list once per block; cull after each chunk.
        int act[kMaxV], nAct = 0;
        for (int v = 0; v < kMaxV; v++) if (voices[v].active) act[nAct++] = v;

        int i = 0;
        while (i < n) {
            const int chunk = std::min(kCtrl, n - i);
            // Porta (cheap) then control-rate update
            if (params.porto) {
                for (int a = 0; a < nAct; a++) {
                    auto& vc = voices[act[a]];
                    for (int s = 0; s < chunk; s++)
                        vc.porta += porto_c * ((float)vc.note - vc.porta);
                }
            } else {
                for (int a = 0; a < nAct; a++)
                    voices[act[a]].porta = (float)voices[act[a]].note;
            }
            for (int a = 0; a < nAct; a++) {
                auto& vc = voices[act[a]];
                vc.age += (float)chunk / sr;
                const float bsemi = pbend.semitones(act[a]);
                const float paft = poly_at[mpc::dsp::clamp((int)vc.note, 0, 127)];
                vc.updateCtrl(params, sr, bpm, bsemi, bend, mod, expr,
                              aftertouch, paft, cc_val,
                              soft.levelGain(), soft.brightness(), chunk);
            }
            // Rebuild list if some went idle in updateCtrl (oneshot
            // voices may have just freed themselves while still held).
            int w = 0;
            for (int a = 0; a < nAct; a++) if (voices[act[a]].active) act[w++] = act[a];
            nAct = w;
            recountHeld();

            for (int s = 0; s < chunk; s++) {
                float accL = 0, accR = 0;
                // Oscillators first, then structure, then filter and pan.
                float osc_s[kMaxV];
                bool  wrap[kMaxV];
                for (int a = 0; a < nAct; a++) {
                    int v = act[a];
                    osc_s[v] = voices[v].renderOsc(params, sr, wrap[v]);
                }
                if (do_struct) {
                    auto applyStruct = [&](int pa, int pb, int mode, float dep) {
                        if (mode == kStrOff || dep <= 0.1f) return;
                        const float d = dep / 127.f;
                        for (int a = 0; a < nAct; a++) {
                            int va = act[a];
                            if (voices[va].partial != (uint8_t)pa) continue;
                            for (int b = 0; b < nAct; b++) {
                                int vb = act[b];
                                if (voices[vb].partial != (uint8_t)pb) continue;
                                if (voices[va].note != voices[vb].note || voices[va].uni != voices[vb].uni) continue;
                                if (mode == kStrRing) {
                                    osc_s[vb] = osc_s[vb] * (1.f - d) + osc_s[va] * osc_s[vb] * 2.f * d;
                                } else if (mode == kStrXmod) {
                                    // Pitch / FM cross-modulation (1-sample delayed
                                    // phase modulation). Depth is scaled so typical
                                    // Structure Dep values stay musical, without the
                                    // amplitude pumping of the old AM path.
                                    const float pm = d * osc_s[va] * 0.28f; // cycles
                                    auto& o = voices[vb].osc;
                                    o.phase  = mpc::dsp::wrapPhase(o.phase  + pm);
                                    o.phase2 = mpc::dsp::wrapPhase(o.phase2 + pm);
                                    o.fxm_ph = mpc::dsp::wrapPhase(o.fxm_ph + pm);
                                    if (o.wave)
                                        o.pcm_pos += (double)pm * (double)std::max(1.0f, sr)
                                                   / std::max(1.0, (double)o.root_hz);
                                    // MultiSaw (and Tri2/Tri3/Sine2) keeps its
                                    // own phases; apply as 1-sample delayed FM
                                    // on the next tick (equiv. to phase += pm).
                                    if (o.use_ssaw)
                                        voices[vb].ssaw_pm_ += pm;
                                } else if (mode == kStrSync) {
                                    if (wrap[va])
                                        voices[vb].osc.syncReset();
                                }
                            }
                        }
                    };
                    applyStruct(0, 1, params.struct12, params.struct12_dep + params.struct12_dep2);
                    applyStruct(2, 3, params.struct34, params.struct34_dep + params.struct34_dep2);
                }
                for (int a = 0; a < nAct; a++) {
                    float ol, or_;
                    voices[act[a]].applyFiltPan(params, sr, osc_s[act[a]], ol, or_);
                    accL += ol; accR += or_;
                }

                float tl = accL, tr = accR;
                if (do_pan) {
                    float ang = (tpan + 1.f) * 0.25f * mpc::dsp::kPi;
                    tl = accL * std::cos(ang) * 1.1f;
                    tr = accR * std::sin(ang) * 1.1f;
                }
                if (L) L[i + s] = tl;
                if (R) R[i + s] = tr;
            }
            // Cull voices that finished during the chunk
            w = 0;
            for (int a = 0; a < nAct; a++) if (voices[act[a]].active) act[w++] = act[a];
            nAct = w;
            i += chunk;
        }

        }

        // FX chain on the finished dry block: insert → MFX1 → MFX2 → reverb → volume.
        if (params.fx_sw && params.fx_type > 0) insert.process(L, R, n);
        mfx1.process(L, R, n);
        mfx2.process(L, R, n);
        if (params.rev_sw && params.rev_type > 0) reverb.process(L, R, n);

        for (int s = 0; s < n; s++) {
            float g = vol.process();
            float tl = (L ? L[s] : 0) * g;
            float tr = (R ? R[s] : 0) * g;
            if (L) L[s] = softClip(tl);
            if (R) R[s] = softClip(tr);
        }
        const auto t1 = std::chrono::steady_clock::now();
        const double elapsed = std::chrono::duration<double>(t1 - t0).count();
        const double allowed = (double)n / (double)std::max(1.0f, sr);
        last_block_cpu_ = (allowed > 0.0) ? (elapsed / allowed) : 0.0;
        last_shed_ = 0;
        // If this block overran the budget, fade the oldest released voices
        // so the next block is cheaper. Held notes are left alone.
        if (cpu_budget_ > 0.0f && elapsed > cpu_budget_ * allowed)
            shedOldestReleased(2);
    }

    void tick(float& l, float& r) { process(&l, &r, 1); }
};

} // namespace purezen
