#ifndef PUREZEN_DSP_DRUM_KIT_H
#define PUREZEN_DSP_DRUM_KIT_H

// DrumKit — per-key drum voice layer: up to four wave layers, velocity
// crossfade, mute-group choke, one-shot, and output / compressor-bus
// routing metadata. Sample playback goes through SampleView so this
// plugs into the existing bank. Original names.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies. Not affiliated with Roland.

#include "detail.h"
#include "env4.h"
#include "slope_filter.h"
#include "partial_eq.h"

namespace purezen {
namespace dsp {

// A non-owning view of one wave. The bank keeps the storage; we only read it.
struct SampleView {
    const float* data = nullptr; // mono frames (use the first channel if stereo)
    int   frames     = 0;
    int   channels   = 1;        // 1 = packed mono; >1 is interleaved, we read ch 0
    float rootHz     = 440.0f;
    float sampleRate = 44100.0f;
    int   loopStart  = 0;        // loopEnd <= loopStart means no loop (one-shot wave)
    int   loopEnd    = 0;
    bool  looped() const { return loopEnd > loopStart + 1 && data && frames > 2; }
};

// Function-pointer lookup: return true and fill `out` if the wave exists.
// Called from noteOn only, never from the per-sample path.
using SampleLookup = bool (*)(void* ctx, int waveId, int midi, int vel, SampleView& out);

struct DrumLayer {
    bool  on      = false;
    int   waveId  = -1;
    float gainDb  = 0.0f;     // -18..+12
    int   coarse  = 0;        // semitones
    float fine    = 0.0f;     // cents, -50..+50
    float level   = 127.0f;   // 0..127
    float pan     = 0.0f;     // -64..+63
    int   vlo     = 1;        // 1..127
    int   vhi     = 127;
    int   vFadeLo = 0;        // inward fade widths, velocity units
    int   vFadeHi = 0;
};

enum class DrumAssign : int { Multi = 0, Single = 1 };

struct DrumKey {
    DrumLayer layer[4];
    float level     = 127.0f; // 0..127
    float pan       = 0.0f;   // -64..+63
    int   keyOffset = 0;      // -24..+24 semitones
    float fine      = 0.0f;   // -50..+50 cents
    float decay     = 400.0f; // 0..1023, envSec-mapped
    int   muteGroup = 0;      // 0 = off, 1..31
    int   output    = 0;      // routing metadata, 0 = main
    int   compBus   = 0;      // 0 = none, 1..6
    bool  oneshot   = true;
    DrumAssign assign = DrumAssign::Multi;

    // Per-key TVF / envelope / EQ. All default off, so existing DrumKit
    // tests and a key that never sets these keep the original path.
    int   fltType  = 0;      // 0 = off, 1 = LPF, 2 = BPF, 3 = HPF
    int   fltSlope = 0;      // 0 = 12 dB, 1 = 18 dB, 2 = 24 dB
    int   fltTopo  = 0;      // 0 = SVF, 1 = ladder
    float cutoff   = 1023.0f; // 0..1023, cutoffHz mapping
    float reso     = 0.0f;    // 0..1023
    float fltDepth = 0.0f;    // filter-env depth, −63..+63
    float fltT1 = 0.0f, fltT2 = 0.0f, fltT3 = 0.0f, fltT4 = 200.0f;
    float fltL1 = 1023.0f, fltL2 = 1023.0f, fltL3 = 0.0f;
    bool  eqOn     = false;
    float eqLoHz = 250.0f,  eqLoDb = 0.0f;
    float eqMidHz = 1000.0f, eqMidQ = 1.0f, eqMidDb = 0.0f;
    float eqHiHz = 4000.0f,  eqHiDb = 0.0f;
    float atkOff = 0.0f, decOff = 0.0f, relOff = 0.0f;       // −100..+100
    float cutoffOff = 0.0f, resoOff = 0.0f;                  // −100..+100
};

struct DrumKit {
    static constexpr int kMidiLo     = 21;  // A0
    static constexpr int kMidiHi     = 108; // C8
    static constexpr int kNumKeys    = kMidiHi - kMidiLo + 1; // 88
    static constexpr int kMaxVoices  = 32;
    static constexpr int kMaxLayers  = 4;
    static constexpr int kMuteGroups = 31;
    static constexpr int kNumBuses   = 6;

    enum Quality : int { kFull = 0, kEco = 1 };

    DrumKit() { resetKeys(); }

    void prepare(double sampleRate, int /*maxBlock*/ = 512) {
        sr_ = (float)clampSr(sampleRate);
        for (int v = 0; v < kMaxVoices; ++v) {
            voices_[v].env.prepare(sr_);
            voices_[v].env.setKillMs(8.0f);
            voices_[v].fltEnv.prepare(sr_);
            voices_[v].fltL.prepare(sr_);
            voices_[v].fltR.prepare(sr_);
            voices_[v].eqL.prepare(sr_);
            voices_[v].eqR.prepare(sr_);
        }
    }

    void setLookup(SampleLookup fn, void* ctx = nullptr) {
        lookup_ = fn;
        lookupCtx_ = ctx;
    }
    void setQuality(Quality q) { quality_ = q; }
    Quality quality() const { return quality_; }

    void reset() {
        for (int v = 0; v < kMaxVoices; ++v) voices_[v].clear();
    }
    void resetKeys() {
        for (int k = 0; k < kNumKeys; ++k) keys_[k] = DrumKey{};
        reset();
    }

    static int keyIndex(int midi) { return midi - kMidiLo; }
    static bool inRange(int midi) { return midi >= kMidiLo && midi <= kMidiHi; }

    DrumKey&       key(int midi)       { return keys_[clamp(keyIndex(midi), 0, kNumKeys - 1)]; }
    const DrumKey& key(int midi) const { return keys_[clamp(keyIndex(midi), 0, kNumKeys - 1)]; }

    // Velocity gain for one layer, including inward crossfades. 0 if silent.
    static float layerVelGain(const DrumLayer& ly, int vel) {
        if (!ly.on) return 0.0f;
        vel = clamp(vel, 1, 127);
        if (vel < ly.vlo || vel > ly.vhi) return 0.0f;
        float g = 1.0f;
        if (ly.vFadeLo > 0) {
            const int a = ly.vlo;
            const int b = ly.vlo + ly.vFadeLo;
            if (vel < b) g *= clampf((float)(vel - a) / (float)std::max(1, b - a), 0.0f, 1.0f);
        }
        if (ly.vFadeHi > 0) {
            const int b = ly.vhi;
            const int a = ly.vhi - ly.vFadeHi;
            if (vel > a) g *= clampf((float)(b - vel) / (float)std::max(1, b - a), 0.0f, 1.0f);
        }
        g *= clampf(ly.level, 0.0f, 127.0f) / 127.0f;
        g *= dbToGain(clampf(ly.gainDb, -24.0f, 24.0f));
        return g;
    }

    // Note-on. Looks up samples, applies choke / SINGLE assign, starts a voice.
    // Returns the voice index, or -1 if nothing sounded.
    int noteOn(int midi, int vel) {
        if (!inRange(midi)) return -1;
        vel = clamp(vel, 1, 127);
        const DrumKey& k = key(midi);

        if (k.assign == DrumAssign::Single) chokeKey(midi);
        if (k.muteGroup > 0) chokeGroup(k.muteGroup);

        int slot = alloc();
        if (slot < 0) return -1;
        Voice& v = voices_[slot];
        v.clear();
        v.active = true;
        v.midi = (std::uint8_t)midi;
        v.vel  = (std::uint8_t)vel;
        v.muteGroup = (std::uint8_t)clamp(k.muteGroup, 0, kMuteGroups);
        v.compBus   = (std::uint8_t)clamp(k.compBus, 0, kNumBuses);
        v.output    = (std::uint8_t)std::max(0, k.output);
        v.oneshot   = k.oneshot;
        v.age       = 0;

        const float keyLevel = clampf(k.level, 0.0f, 127.0f) / 127.0f;
        const float keyPan   = clampf(k.pan / 63.0f, -1.0f, 1.0f);
        v.level = keyLevel;
        {
            const float ang = (keyPan + 1.0f) * 0.25f * kPi;
            v.panL = std::cos(ang);
            v.panR = std::sin(ang);
        }

        const float tuneRatio = centsToRatio(
            (float)clamp(k.keyOffset, -24, 24) * 100.0f + clampf(k.fine, -50.0f, 50.0f));

        int started = 0;
        for (int li = 0; li < kMaxLayers; ++li) {
            LayerPlay& lp = v.ly[li];
            lp.on = false;
            const DrumLayer& src = k.layer[li];
            const float vg = layerVelGain(src, vel);
            if (vg <= 1.0e-8f) continue;

            SampleView w;
            if (!lookup_ || !lookup_(lookupCtx_, src.waveId, midi, vel, w) || !w.data || w.frames < 2)
                continue;

            const float layerTune = centsToRatio((float)src.coarse * 100.0f + src.fine);
            const float root = (w.rootHz > 1.0f) ? w.rootHz : 440.0f;
            const float srcSr = (w.sampleRate > 1.0f) ? w.sampleRate : 44100.0f;
            // Drums don't track MIDI pitch; keyOffset / coarse / fine set the rate.
            lp.step = (double)(tuneRatio * layerTune) * ((double)srcSr / (double)sr_);
            (void)root; // reserved: a future "pitched drum" path can use midiToHz(midi)/root
            if (!(lp.step > 0.0) || !std::isfinite((float)lp.step)) lp.step = srcSr / (double)sr_;

            lp.data      = w.data;
            lp.frames    = w.frames;
            lp.channels  = std::max(1, w.channels);
            lp.pos       = 0.0;
            lp.looped    = w.looped();
            lp.loopStart = w.loopStart;
            lp.loopEnd   = w.loopEnd;
            lp.gain      = vg;
            const float pan = clampf(src.pan / 63.0f, -1.0f, 1.0f);
            const float ang = (pan + 1.0f) * 0.25f * kPi;
            lp.gL = std::cos(ang);
            lp.gR = std::sin(ang);
            lp.on = true;
            ++started;
        }
        if (started == 0) {
            v.active = false;
            return -1;
        }

        v.env.prepare(sr_);
        v.env.setKillMs(8.0f);
        v.env.setOneshot(k.oneshot);
        v.env.setLegatoHold(false);
        // Instant-ish attack, decay = T4, no sustain (oneshot) so the sound
        // ends with the envelope. T3 is a very short settle.
        const float decOff = clampf(k.decOff, -100.0f, 100.0f);
        const float relOff = clampf(k.relOff, -100.0f, 100.0f);
        const float atkOff = clampf(k.atkOff, -100.0f, 100.0f);
        float t1 = 0.0f;
        if (atkOff > 0.0f) t1 = clampf(atkOff * 2.0f, 0.0f, 1023.0f);
        float t4 = clampf(k.decay, 0.0f, 1023.0f);
        if (decOff != 0.0f)
            t4 = clampf(t4 * std::pow(2.0f, decOff * 0.01f), 0.0f, 1023.0f);
        if (!k.oneshot && relOff != 0.0f)
            t4 = clampf(t4 * std::pow(2.0f, relOff * 0.01f), 0.0f, 1023.0f);
        v.env.setup(t1, /*t2*/0.f, /*t3*/0.f, t4,
                    0.f, 1023.f, 1023.f, 1023.f, 0.f,
                    /*adsr*/true, /*pitch*/false);
        v.env.setOneshot(true);
        v.env.triggerHard();

        v.useFlt = (k.fltType > 0);
        v.useEq  = k.eqOn;
        v.fltType  = clamp(k.fltType, 0, 3);
        v.fltSlope = clamp(k.fltSlope, 0, 2);
        v.fltTopo  = clamp(k.fltTopo, 0, 1);
        v.cutoff   = clampf(k.cutoff, 0.0f, 1023.0f);
        v.reso     = clampf(k.reso, 0.0f, 1023.0f);
        v.fltDepth = clampf(k.fltDepth, -63.0f, 63.0f);
        v.cutoffOff = clampf(k.cutoffOff, -100.0f, 100.0f) * 2.0f; // ±200 units
        v.resoOff   = clampf(k.resoOff, -100.0f, 100.0f) * 10.23f;
        if (v.useFlt) {
            v.fltL.reset();
            v.fltR.reset();
            v.fltEnv.setup(k.fltT1, k.fltT2, k.fltT3, k.fltT4,
                           0.f, k.fltL1, k.fltL2, k.fltL3, 0.f,
                           /*adsr*/true, /*pitch*/false);
            v.fltEnv.setOneshot(true);
            v.fltEnv.triggerHard();
            const float cU = clampf(v.cutoff + v.cutoffOff, 0.0f, 1023.0f);
            const float rU = clampf((v.reso + v.resoOff) * (1.0f / 1023.0f), 0.0f, 1.0f);
            const float hz = cutoffHz(cU);
            v.fltL.set(hz, rU, v.fltSlope, v.fltTopo, 0.0f);
            v.fltL.setMode(v.fltType - 1);
            v.fltR.copyCoeffsFrom(v.fltL);
        }
        if (v.useEq) {
            v.eqL.reset();
            v.eqR.reset();
            v.eqL.set(true, k.eqLoHz, k.eqLoDb, k.eqMidHz, k.eqMidQ, k.eqMidDb,
                      k.eqHiHz, k.eqHiDb);
            v.eqR.copyCoeffsFrom(v.eqL);
        }
        return slot;
    }

    void noteOff(int midi) {
        for (int i = 0; i < kMaxVoices; ++i) {
            Voice& v = voices_[i];
            if (v.active && (int)v.midi == midi && !v.oneshot) v.env.release();
        }
    }

    // Begin a 5–10 ms kill fade on every sounding voice in the group
    // (except `exceptSlot`, used so a new note is not immediately choked).
    void chokeGroup(int group, int exceptSlot = -1) {
        if (group <= 0) return;
        for (int i = 0; i < kMaxVoices; ++i) {
            Voice& v = voices_[i];
            if (!v.active || (int)v.muteGroup != group || i == exceptSlot) continue;
            v.env.kill();
        }
    }
    void chokeKey(int midi, int exceptSlot = -1) {
        for (int i = 0; i < kMaxVoices; ++i) {
            Voice& v = voices_[i];
            if (!v.active || (int)v.midi != midi || i == exceptSlot) continue;
            v.env.kill();
        }
    }

    // CC120-style: short fade on every voice.
    void allSoundOff() {
        for (int i = 0; i < kMaxVoices; ++i)
            if (voices_[i].active) voices_[i].env.kill();
    }
    void allNotesOff() {
        for (int i = 0; i < kMaxVoices; ++i)
            if (voices_[i].active) voices_[i].env.release();
    }

    // Mix into main L/R. If busL/busR are non-null (each an array of 6
    // pointers), voices with a compressor-bus index also write there.
    // writeMainForBussed=false skips the main mix for bussed voices so a
    // KitComp can compress the bus and mix it back without doubling.
    void process(float* L, float* R, int n,
                 float* const* busL = nullptr, float* const* busR = nullptr,
                 bool writeMainForBussed = true) {
        if (!L || !R || n <= 0) return;
        NoDenormalsScope scope;
        const bool eco = (quality_ == kEco);
        for (int vi = 0; vi < kMaxVoices; ++vi) {
            Voice& v = voices_[vi];
            if (!v.active) continue;
            const int bus = (int)v.compBus - 1;
            const bool writeBus = (bus >= 0 && bus < kNumBuses && busL && busR
                                   && busL[bus] && busR[bus]);
            for (int i = 0; i < n; ++i) {
                float sl = 0.0f, sr_ = 0.0f;
                bool any = false;
                for (int li = 0; li < kMaxLayers; ++li) {
                    LayerPlay& lp = v.ly[li];
                    if (!lp.on) continue;
                    const float s = tickLayer(lp, eco);
                    if (lp.on) any = true;
                    sl += s * lp.gL * lp.gain;
                    sr_ += s * lp.gR * lp.gain;
                }
                const float e = v.env.tick() * v.level;
                sl *= e;
                sr_ *= e;
                if (v.useFlt) {
                    if ((i & (kCtrl - 1)) == 0) {
                        const float ev = v.fltEnv.tickN(kCtrl);
                        const float cU = clampf(v.cutoff + v.cutoffOff
                                                + ev * v.fltDepth * (1023.0f / 63.0f),
                                                0.0f, 1023.0f);
                        const float rU = clampf((v.reso + v.resoOff) * (1.0f / 1023.0f),
                                                0.0f, 1.0f);
                        const float hz = cutoffHz(cU);
                        v.fltL.set(hz, rU, v.fltSlope, v.fltTopo, 0.0f);
                        v.fltL.setMode(v.fltType - 1);
                        v.fltR.copyCoeffsFrom(v.fltL);
                    }
                    sl  = v.fltL.process(sl);
                    sr_ = v.fltR.process(sr_);
                }
                if (v.useEq) {
                    sl  = v.eqL.process(sl);
                    sr_ = v.eqR.process(sr_);
                }
                sl = sanitize(flushDenorm(sl));
                sr_ = sanitize(flushDenorm(sr_));
                if (!writeBus || writeMainForBussed) {
                    L[i] += sl * v.panL;
                    R[i] += sr_ * v.panR;
                }
                if (writeBus) {
                    busL[bus][i] += sl * v.panL;
                    busR[bus][i] += sr_ * v.panR;
                }
                if (!any && v.env.idle()) {
                    v.active = false;
                    break;
                }
            }
            v.age += n;
            if (v.env.idle()) v.active = false;
        }
    }

    int  activeVoices() const {
        int n = 0;
        for (int i = 0; i < kMaxVoices; ++i) if (voices_[i].active) ++n;
        return n;
    }
    bool voiceActive(int slot) const {
        return slot >= 0 && slot < kMaxVoices && voices_[slot].active;
    }
    int  voiceMuteGroup(int slot) const {
        return voiceActive(slot) ? (int)voices_[slot].muteGroup : 0;
    }
    int  voiceCompBus(int slot) const {
        return voiceActive(slot) ? (int)voices_[slot].compBus : 0;
    }
    int  voiceOutput(int slot) const {
        return voiceActive(slot) ? (int)voices_[slot].output : 0;
    }
    // Envelope value, for choke-timing tests.
    float voiceEnv(int slot) const {
        return (slot >= 0 && slot < kMaxVoices) ? voices_[slot].env.value() : 0.0f;
    }
    int voiceKillSamples(int slot) const {
        return (slot >= 0 && slot < kMaxVoices) ? voices_[slot].env.killSamples() : 0;
    }

private:
    struct LayerPlay {
        bool         on = false;
        const float* data = nullptr;
        int          frames = 0, channels = 1;
        double       pos = 0, step = 1;
        bool         looped = false;
        int          loopStart = 0, loopEnd = 0;
        float        gain = 0, gL = 0.707f, gR = 0.707f;

        void stop() { on = false; data = nullptr; }
    };

    struct Voice {
        bool active = false;
        bool oneshot = true;
        std::uint8_t midi = 0, vel = 0, muteGroup = 0, compBus = 0, output = 0;
        float level = 1, panL = 0.707f, panR = 0.707f;
        int   age = 0;
        Env4  env;
        LayerPlay ly[kMaxLayers];

        bool useFlt = false, useEq = false;
        int   fltType = 0, fltSlope = 0, fltTopo = 0;
        float cutoff = 1023.0f, reso = 0.0f, fltDepth = 0.0f;
        float cutoffOff = 0.0f, resoOff = 0.0f;
        Env4        fltEnv;
        SlopeFilter fltL, fltR;
        PartialEq   eqL, eqR;

        void clear() {
            active = false;
            oneshot = true;
            midi = vel = muteGroup = compBus = output = 0;
            level = 1;
            panL = panR = 0.707f;
            age = 0;
            env.forceOff();
            fltEnv.forceOff();
            useFlt = useEq = false;
            fltType = fltSlope = fltTopo = 0;
            cutoff = 1023.0f;
            reso = fltDepth = cutoffOff = resoOff = 0.0f;
            fltL.reset();
            fltR.reset();
            eqL.reset();
            eqR.reset();
            for (int i = 0; i < kMaxLayers; ++i) ly[i] = LayerPlay{};
        }
    };

    int alloc() {
        for (int i = 0; i < kMaxVoices; ++i)
            if (!voices_[i].active) return i;
        // Steal the oldest already-killing voice, else the oldest overall.
        int best = 0, bestAge = -1;
        for (int i = 0; i < kMaxVoices; ++i) {
            if (voices_[i].env.stage() == Env4::kKill && voices_[i].age > bestAge) {
                best = i; bestAge = voices_[i].age;
            }
        }
        if (bestAge < 0) {
            for (int i = 0; i < kMaxVoices; ++i) {
                if (voices_[i].age > bestAge) { best = i; bestAge = voices_[i].age; }
            }
        }
        voices_[best].env.forceOff();
        voices_[best].active = false;
        return best;
    }

    static float tickLayer(LayerPlay& lp, bool eco) {
        if (!lp.data || lp.frames < 2) { lp.stop(); return 0.0f; }
        const int ch = std::max(1, lp.channels);
        const int last = lp.frames - 1;
        double pos = lp.pos;
        if (lp.looped) {
            const double ls = (double)lp.loopStart;
            const double le = (double)std::min(lp.loopEnd, lp.frames);
            if (pos >= le && le > ls + 1.0) pos = ls + std::fmod(pos - ls, le - ls);
        } else if (pos >= (double)last) {
            lp.stop();
            return 0.0f;
        }
        if (pos < 0.0) pos = 0.0;
        const int i0 = (int)pos;
        if (i0 >= last) {
            lp.pos = pos + lp.step;
            if (!lp.looped) { lp.stop(); }
            return lp.data[(std::size_t)last * (std::size_t)ch];
        }
        float s;
        if (eco) {
            s = lp.data[(std::size_t)i0 * (std::size_t)ch];
        } else {
            const int i1 = i0 + 1;
            const float frac = (float)(pos - (double)i0);
            const float a = lp.data[(std::size_t)i0 * (std::size_t)ch];
            const float b = lp.data[(std::size_t)i1 * (std::size_t)ch];
            s = a + (b - a) * frac;
        }
        lp.pos = pos + lp.step;
        return s;
    }

    float        sr_ = 44100.0f;
    Quality      quality_ = kFull;
    SampleLookup lookup_ = nullptr;
    void*        lookupCtx_ = nullptr;
    DrumKey      keys_[kNumKeys] {};
    Voice        voices_[kMaxVoices];
};

} // namespace dsp
} // namespace purezen

#endif // PUREZEN_DSP_DRUM_KIT_H
