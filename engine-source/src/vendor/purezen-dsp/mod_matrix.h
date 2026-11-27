#ifndef PUREZEN_DSP_MOD_MATRIX_H
#define PUREZEN_DSP_MOD_MATRIX_H

// ModMatrix — up to 8 slots (default 4), each with one source and up to
// four destinations at depth −63..+63. Evaluated at control rate into a
// flat destination array. No allocation. Covers SPEC 5.8.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies. Not affiliated with Roland.

#include "detail.h"

namespace purezen {
namespace dsp {

struct ModMatrix {
    static constexpr int kMaxSlots     = 8;
    static constexpr int kDestsPerSlot = 4;
    static constexpr int kDefaultSlots = 4;
    static constexpr int kNumCc        = 4;
    static constexpr float kDepthMax   = 63.0f;

    // Sources. Values are typically 0..1 (velocity, aftertouch, CC, mod
    // wheel, amp/filter envelopes) or −1..1 (key, pitch bend, LFOs,
    // pitch envelope, random-per-note, step LFO). evaluate() clamps each
    // to −1..1 before scaling.
    enum Source : int {
        kOff = 0,
        kVelocity,
        kKey,
        kAftertouch,      // channel aftertouch
        kPolyAftertouch,
        kModWheel,
        kPitchBend,
        kCc1,             // general / system-control 1–4, assignable CC numbers
        kCc2,
        kCc3,
        kCc4,
        kLfo1,
        kLfo2,
        kStepLfo,         // step-LFO position or value, as the engine provides
        kPitchEnv,
        kFilterEnv,
        kAmpEnv,
        kRandomNote,      // rolled in noteOn(seed)
        kSrcCount
    };

    // Destinations. evaluate() writes a flat array of −1..1 amounts
    // (sum of src · depth/63, then clamped). Helpers convert to units.
    enum Dest : int {
        kNone = 0,
        kPitch,           // helpers: pitchSemitones() = dest * 12
        kCutoff,
        kResonance,
        kLevel,
        kPan,
        kPw,
        kXmod,            // X-mod / FXM depth (one destination)
        kLfo1Rate,
        kLfo2Rate,
        kLfo1Depth,
        kLfo2Depth,
        kEnvAttack,       // helpers: attackScale() = 2^dest  (×0.5 .. ×2)
        kEnvDecay,
        kEnvRelease,
        kStructure,
        kEqLow,           // helpers: eqLowDb() = dest * 15
        kEqMid,
        kEqHigh,
        kDestCount
    };

    struct SourceFrame {
        float velocity       = 0;
        float key            = 0;
        float aftertouch     = 0;
        float polyAftertouch = 0;
        float modWheel       = 0;
        float pitchBend      = 0;
        float cc[kNumCc]     = {};
        float lfo1           = 0;
        float lfo2           = 0;
        float stepLfo        = 0;
        float pitchEnv       = 0;
        float filterEnv      = 0;
        float ampEnv         = 0;
        float randomNote     = 0;
    };

    ModMatrix() { clear(); }

    void clear() {
        nSlots_ = kDefaultSlots;
        for (int i = 0; i < kMaxSlots; ++i) {
            slots_[i].src = kOff;
            for (int d = 0; d < kDestsPerSlot; ++d) {
                slots_[i].dest[d]  = kNone;
                slots_[i].depth[d] = 0;
            }
        }
        for (int i = 0; i < kSrcCount;  ++i) src_[i]  = 0;
        for (int i = 0; i < kDestCount; ++i) dest_[i] = 0;
        // Default CC assignments: 1 (mod is also its own source), 71, 74, 11.
        ccNum_[0] = 1;
        ccNum_[1] = 71;
        ccNum_[2] = 74;
        ccNum_[3] = 11;
        rand_ = 0;
    }

    // 1..8 slots are evaluated; the rest are ignored. Default 4 (SPEC 5.8).
    void setSlotCount(int n) { nSlots_ = clamp(n, 1, kMaxSlots); }
    int  slotCount() const { return nSlots_; }

    void setSource(int slot, int src) {
        if (slot < 0 || slot >= kMaxSlots) return;
        slots_[slot].src = clamp(src, 0, kSrcCount - 1);
    }

    // destIndex is 0..3. depth is −63..+63 (clamped). dest 0 / depth 0 is off.
    void setDest(int slot, int destIndex, int dest, float depth) {
        if (slot < 0 || slot >= kMaxSlots) return;
        if (destIndex < 0 || destIndex >= kDestsPerSlot) return;
        slots_[slot].dest[destIndex]  = clamp(dest, 0, kDestCount - 1);
        slots_[slot].depth[destIndex] = clampf(sanitize(depth), -kDepthMax, kDepthMax);
    }

    int   source(int slot) const {
        return (slot >= 0 && slot < kMaxSlots) ? slots_[slot].src : 0;
    }
    int   destId(int slot, int destIndex) const {
        if (slot < 0 || slot >= kMaxSlots || destIndex < 0 || destIndex >= kDestsPerSlot)
            return 0;
        return slots_[slot].dest[destIndex];
    }
    float depth(int slot, int destIndex) const {
        if (slot < 0 || slot >= kMaxSlots || destIndex < 0 || destIndex >= kDestsPerSlot)
            return 0;
        return slots_[slot].depth[destIndex];
    }

    // Assignable MIDI CC numbers for kCc1..kCc4 (0..127).
    void setCcNumber(int which, int cc) {
        if (which < 0 || which >= kNumCc) return;
        ccNum_[which] = clamp(cc, 0, 127);
    }
    int  ccNumber(int which) const {
        return (which >= 0 && which < kNumCc) ? ccNum_[which] : 0;
    }
    // Route an incoming CC to the matching general-CC source, if any.
    void applyCc(int cc, float value01) {
        const float v = clampf(sanitize(value01), 0.0f, 1.0f);
        for (int i = 0; i < kNumCc; ++i)
            if (ccNum_[i] == cc) src_[kCc1 + i] = v;
    }

    // Roll a deterministic random-per-note in (−1, 1]. Same seed → same value.
    void noteOn(std::uint32_t seed) {
        std::uint32_t x = seed * 1664525u + 1013904223u;
        x ^= x >> 16;
        const float u = ((int)(x >> 16) / 32768.0f) - 1.0f; // ≈ −1..1
        rand_ = clampf(u, -1.0f, 1.0f);
        src_[kRandomNote] = rand_;
    }
    float randomNote() const { return rand_; }
    void  setRandom(float bipolar) {
        rand_ = clampf(sanitize(bipolar), -1.0f, 1.0f);
        src_[kRandomNote] = rand_;
    }

    void set(int src, float value) {
        if (src <= 0 || src >= kSrcCount) return;
        src_[src] = sanitize(value);
    }

    void setAll(const SourceFrame& f) {
        src_[kVelocity]       = sanitize(f.velocity);
        src_[kKey]            = sanitize(f.key);
        src_[kAftertouch]     = sanitize(f.aftertouch);
        src_[kPolyAftertouch] = sanitize(f.polyAftertouch);
        src_[kModWheel]       = sanitize(f.modWheel);
        src_[kPitchBend]      = sanitize(f.pitchBend);
        src_[kCc1]            = sanitize(f.cc[0]);
        src_[kCc2]            = sanitize(f.cc[1]);
        src_[kCc3]            = sanitize(f.cc[2]);
        src_[kCc4]            = sanitize(f.cc[3]);
        src_[kLfo1]           = sanitize(f.lfo1);
        src_[kLfo2]           = sanitize(f.lfo2);
        src_[kStepLfo]        = sanitize(f.stepLfo);
        src_[kPitchEnv]       = sanitize(f.pitchEnv);
        src_[kFilterEnv]      = sanitize(f.filterEnv);
        src_[kAmpEnv]         = sanitize(f.ampEnv);
        src_[kRandomNote]     = sanitize(f.randomNote);
        // Keep the last noteOn() roll if the frame left random at 0 and we
        // already have one — the engine can set it explicitly either way.
    }

    // Control rate. Fills dest_[1..kDestCount-1] with clamped −1..1 amounts.
    void evaluate() {
        for (int i = 0; i < kDestCount; ++i) dest_[i] = 0.0f;
        const int n = nSlots_;
        for (int s = 0; s < n; ++s) {
            const int src = slots_[s].src;
            if (src <= 0 || src >= kSrcCount) continue;
            const float x = clampf(src_[src], -1.0f, 1.0f);
            if (x == 0.0f) continue;
            for (int d = 0; d < kDestsPerSlot; ++d) {
                const int dest = slots_[s].dest[d];
                if (dest <= 0 || dest >= kDestCount) continue;
                const float depth = slots_[s].depth[d];
                if (depth == 0.0f) continue;
                dest_[dest] += x * (depth / kDepthMax);
            }
        }
        for (int i = 1; i < kDestCount; ++i)
            dest_[i] = clampf(flushDenorm(dest_[i]), -1.0f, 1.0f);
    }

    float        dest(int d) const {
        return (d > 0 && d < kDestCount) ? dest_[d] : 0.0f;
    }
    const float* dests() const { return dest_; }
    float        sourceValue(int src) const {
        return (src > 0 && src < kSrcCount) ? src_[src] : 0.0f;
    }

    // Unit helpers — all from the last evaluate().
    float pitchSemitones() const { return dest_[kPitch] * 12.0f; }
    float eqLowDb()        const { return dest_[kEqLow] * 15.0f; }
    float eqMidDb()        const { return dest_[kEqMid] * 15.0f; }
    float eqHighDb()       const { return dest_[kEqHigh] * 15.0f; }
    float attackScale()    const { return std::exp2(dest_[kEnvAttack]); }
    float decayScale()     const { return std::exp2(dest_[kEnvDecay]); }
    float releaseScale()   const { return std::exp2(dest_[kEnvRelease]); }
    // LFO rate multiplier: 2^(dest * 2) → ×0.25 .. ×4, matching engine.h's
    // clamp to ±2 octaves on the previous one-dest LFO-rate path.
    float lfo1RateMul()    const { return std::exp2(dest_[kLfo1Rate] * 2.0f); }
    float lfo2RateMul()    const { return std::exp2(dest_[kLfo2Rate] * 2.0f); }

    bool usesSource(int src) const {
        if (src <= 0 || src >= kSrcCount) return false;
        for (int s = 0; s < nSlots_; ++s)
            if (slots_[s].src == src) return true;
        return false;
    }
    bool usesDest(int d) const {
        if (d <= 0 || d >= kDestCount) return false;
        for (int s = 0; s < nSlots_; ++s)
            for (int i = 0; i < kDestsPerSlot; ++i)
                if (slots_[s].dest[i] == d && slots_[s].depth[i] != 0.0f)
                    return true;
        return false;
    }

private:
    struct Slot {
        int   src = kOff;
        int   dest[kDestsPerSlot]  = {};
        float depth[kDestsPerSlot] = {};
    };
    Slot  slots_[kMaxSlots];
    int   nSlots_ = kDefaultSlots;
    int   ccNum_[kNumCc] = {1, 71, 74, 11};
    float src_[kSrcCount]   = {};
    float dest_[kDestCount] = {};
    float rand_ = 0;
};

} // namespace dsp
} // namespace purezen

#endif // PUREZEN_DSP_MOD_MATRIX_H
