#ifndef PUREZEN_DSP_DRUM_VOICE_H
#define PUREZEN_DSP_DRUM_VOICE_H

// DrumVoice — DrumKit plus per-key filter / envelope / EQ (fields on
// DrumKey) and six Level Press compressor buses (KitComp). Include path
// for LevelPress is relative so dsp_test's -I../dsp still resolves it.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies. Not affiliated with Roland.

#include "drum_kit.h"
#include "../fx/level_press.h"
#include <cstring>

namespace purezen {
namespace dsp {

struct KitComp {
    static constexpr int kNumBuses = DrumKit::kNumBuses;

    void prepare(double sampleRate, int maxBlock) {
        sr_ = clampSr(sampleRate);
        for (int i = 0; i < kNumBuses; ++i) {
            bus_[i].prepare(sr_, maxBlock);
            enabled_[i] = false;
        }
    }

    void reset() {
        for (int i = 0; i < kNumBuses; ++i) bus_[i].reset();
    }

    void setEnabled(int i, bool on) {
        if (i >= 0 && i < kNumBuses) enabled_[i] = on;
    }
    bool enabled(int i) const {
        return i >= 0 && i < kNumBuses && enabled_[i];
    }

    fx::LevelPress&       bus(int i)       { return bus_[clamp(i, 0, kNumBuses - 1)]; }
    const fx::LevelPress& bus(int i) const { return bus_[clamp(i, 0, kNumBuses - 1)]; }

    // Compress each enabled bus in place. Disabled buses are left dry.
    void processBuses(float* const* busL, float* const* busR, int n) {
        if (!busL || !busR || n <= 0) return;
        for (int i = 0; i < kNumBuses; ++i) {
            if (!enabled_[i] || !busL[i] || !busR[i]) continue;
            bus_[i].process(busL[i], busR[i], n);
        }
    }

    // Sum every non-null bus into main L/R. Call after processBuses.
    void mixTo(float* L, float* R, float* const* busL, float* const* busR,
               int n, float gain = 1.0f) {
        if (!L || !R || !busL || !busR || n <= 0) return;
        const float g = clampf(sanitize(gain), 0.0f, 8.0f);
        for (int i = 0; i < n; ++i) {
            float sl = 0.0f, sr = 0.0f;
            for (int b = 0; b < kNumBuses; ++b) {
                if (!busL[b] || !busR[b]) continue;
                sl += busL[b][i];
                sr += busR[b][i];
            }
            L[i] += sl * g;
            R[i] += sr * g;
        }
    }

private:
    double sr_ = 44100.0;
    fx::LevelPress bus_[kNumBuses];
    bool enabled_[kNumBuses] {};
};

// Drop-in voice layer: owns a DrumKit and six comps, with internal bus
// buffers (no allocation in process). Voices with compBus 1–6 are mixed
// through KitComp and not written to main first, so they are not doubled.
struct DrumVoice {
    static constexpr int kMaxBlock = 2048;
    static constexpr int kNumBuses = KitComp::kNumBuses;

    DrumKit kit;
    KitComp comps;

    void prepare(double sampleRate, int maxBlock = 512) {
        kit.prepare(sampleRate, maxBlock);
        comps.prepare(sampleRate, maxBlock);
        max_n_ = clamp(maxBlock, 16, kMaxBlock);
    }

    void setLookup(SampleLookup fn, void* ctx = nullptr) { kit.setLookup(fn, ctx); }
    void setQuality(DrumKit::Quality q) { kit.setQuality(q); }
    void reset() { kit.reset(); comps.reset(); }
    void resetKeys() { kit.resetKeys(); }

    DrumKey&       key(int midi)       { return kit.key(midi); }
    const DrumKey& key(int midi) const { return kit.key(midi); }

    int  noteOn(int midi, int vel) { return kit.noteOn(midi, vel); }
    void noteOff(int midi) { kit.noteOff(midi); }
    void chokeGroup(int g, int exceptSlot = -1) { kit.chokeGroup(g, exceptSlot); }
    void chokeKey(int midi, int exceptSlot = -1) { kit.chokeKey(midi, exceptSlot); }
    void allSoundOff() { kit.allSoundOff(); }
    void allNotesOff() { kit.allNotesOff(); }

    int   activeVoices() const { return kit.activeVoices(); }
    bool  voiceActive(int s) const { return kit.voiceActive(s); }
    int   voiceCompBus(int s) const { return kit.voiceCompBus(s); }
    float voiceEnv(int s) const { return kit.voiceEnv(s); }

    void setBusEnabled(int i, bool on) { comps.setEnabled(i, on); }
    fx::LevelPress& bus(int i) { return comps.bus(i); }

    void process(float* L, float* R, int n) {
        if (!L || !R || n <= 0) return;
        int off = 0;
        while (off < n) {
            const int m = std::min(n - off, max_n_);
            processChunk_(L + off, R + off, m);
            off += m;
        }
    }

private:
    void processChunk_(float* L, float* R, int n) {
        float* bL[kNumBuses];
        float* bR[kNumBuses];
        for (int b = 0; b < kNumBuses; ++b) {
            std::memset(busL_[b], 0, (std::size_t)n * sizeof(float));
            std::memset(busR_[b], 0, (std::size_t)n * sizeof(float));
            bL[b] = busL_[b];
            bR[b] = busR_[b];
        }
        kit.process(L, R, n, bL, bR, /*writeMainForBussed*/false);
        comps.processBuses(bL, bR, n);
        comps.mixTo(L, R, bL, bR, n, 1.0f);
    }

    int max_n_ = 512;
    float busL_[kNumBuses][kMaxBlock] {};
    float busR_[kNumBuses][kMaxBlock] {};
};

} // namespace dsp
} // namespace purezen

#endif // PUREZEN_DSP_DRUM_VOICE_H
