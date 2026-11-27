#pragma once
// ---------------------------------------------------------------------------
// Insert-FX + reverb + MFX seam for Pure Zen.
//
// Engine call sites only use the types and methods below. The fuller
// effects library (vendored at src/vendor/purezen-fx, commit 253bdda) is
// wrapped by MfxSlot (commit 2b329b4, pack 3). The v0.1 chorus, delay and hall/room/plate stay:
//   InsertFx::prepare, reset, set, process (and process-block overload)
//   ReverbFx::prepare, reset, set, process (and process-block overload)
//   MfxSlot::prepare, reset, set, process  (block, in-place)
//
// Insert: Off, Chorus, Delay
// Reverb: Off, Hall, Room, Plate
// MFX (two slots): Off + fifteen vendor effects (Phase Lattice … Gate Bloom)
// ---------------------------------------------------------------------------
#include "dsp/delay_line.h"
#include "dsp/math.h"
#include "dsp/onepole.h"
#include "dsp/biquad.h"
#include <cmath>
#include <algorithm>
#include <vector>
#include <string>
#include <cstring>

namespace purezen {
namespace fx {

enum class InsertType : int { Off = 0, Chorus, Delay, kCount };
enum class ReverbType : int { Off = 0, Hall, Room, Plate, kCount };

inline const char* insertName(int t) {
    switch (t) {
        case 1: return "Chorus";
        case 2: return "Delay";
        default: return "Off";
    }
}
inline const char* reverbName(int t) {
    switch (t) {
        case 1: return "Hall";
        case 2: return "Room";
        case 3: return "Plate";
        default: return "Off";
    }
}

// p1 = rate / time, p2 = depth / feedback, p3 = mix, p4 = tone / damping.
struct InsertFx {
    // Size delay lines for 96 kHz so a later setSampleRate() never allocates.
    void prepare(double sr, int /*maxBlock*/) {
        sr_ = (float)sr;
        const int maxd = (int)(96000.0 * 2.0) + 8;
        if (!prepared_ || dl_[0].maxDelay() < maxd) {
            for (int i = 0; i < 4; i++)
                dl_[i].prepare(maxd);
        }
        for (int i = 0; i < 4; i++) dl_[i].reset();
        lfo_ = 0;
        lp_ = 0;
        prepared_ = true;
    }
    // Coefficient-only; no allocation. Safe on the audio thread.
    void setSampleRate(double sr) { sr_ = (float)sr; }
    void reset() {
        for (int i = 0; i < 4; i++) dl_[i].reset();
        lfo_ = 0; lp_ = 0;
    }
    void set(int type, float p1, float p2, float p3, float p4, float bpm) {
        type_ = (InsertType)mpc::dsp::clamp(type, 0, (int)InsertType::kCount - 1);
        p1_ = p1; p2_ = p2; p3_ = p3; p4_ = p4; bpm_ = (bpm > 1.0f) ? bpm : 120.0f;
    }
    void process(float& l, float& r) {
        if (!prepared_ || type_ == InsertType::Off) return;
        const float mix = mpc::dsp::clamp(p3_ / 127.0f, 0.0f, 1.0f);
        if (type_ == InsertType::Chorus) processChorus(l, r, mix);
        else processDelay(l, r, mix);
    }
    void process(float* L, float* R, int n) {
        if (!prepared_ || type_ == InsertType::Off || n <= 0) return;
        for (int i = 0; i < n; i++) process(L[i], R[i]);
    }

    InsertType type_ = InsertType::Off;
    bool prepared_ = false;

private:
    void processChorus(float& l, float& r, float mix) {
        // Two modulated voices per side, 7–18 ms, no feedback.
        const float rate = 0.15f + (p1_ / 1023.0f) * 3.5f;          // Hz
        const float depth = 0.3f + (p2_ / 127.0f) * 6.0f;           // ms
        const float dt = rate / sr_;
        lfo_ = mpc::dsp::wrapPhase(lfo_ + dt);
        const float s1 = std::sin(lfo_ * mpc::dsp::kTwoPi);
        const float s2 = std::sin((lfo_ + 0.25f) * mpc::dsp::kTwoPi);
        const float base = 0.009f * sr_;                            // 9 ms
        const float dms = depth * 0.001f * sr_;
        float d0 = base + dms * (0.5f + 0.5f * s1);
        float d1 = base * 1.17f + dms * (0.5f + 0.5f * s2);
        float d2 = base * 1.31f + dms * (0.5f + 0.5f * (-s1));
        float d3 = base * 0.89f + dms * (0.5f + 0.5f * (-s2));
        d0 = mpc::dsp::clamp(d0, 2.0f, (float)dl_[0].maxDelay() - 2);
        d1 = mpc::dsp::clamp(d1, 2.0f, (float)dl_[1].maxDelay() - 2);
        d2 = mpc::dsp::clamp(d2, 2.0f, (float)dl_[2].maxDelay() - 2);
        d3 = mpc::dsp::clamp(d3, 2.0f, (float)dl_[3].maxDelay() - 2);
        float cL = 0.6f * dl_[0].readLinear(d0) + 0.4f * dl_[1].readLinear(d1);
        float cR = 0.6f * dl_[2].readLinear(d2) + 0.4f * dl_[3].readLinear(d3);
        dl_[0].write(l); dl_[1].write(l); dl_[2].write(r); dl_[3].write(r);
        l = l * (1.0f - mix) + cL * mix;
        r = r * (1.0f - mix) + cR * mix;
    }
    void processDelay(float& l, float& r, float mix) {
        // Tempo-synced delay. p1 (0–1023) maps to 1/8 beat .. 1 beat at the
        // host BPM, with feedback (p2) and a damping tone (p4).
        const float beats = 0.125f + (p1_ / 1023.0f) * 0.875f;      // 1/8 to 1 beat
        float samples = beats * (60.0f / bpm_) * sr_;
        samples = mpc::dsp::clamp(samples, 4.0f, (float)dl_[0].maxDelay() - 2);
        const float fb = mpc::dsp::clamp(p2_ / 140.0f, 0.0f, 0.85f);
        const float damp = mpc::dsp::clamp(p4_ / 127.0f, 0.0f, 0.95f);
        float wL = dl_[0].readLinear(samples);
        float wR = dl_[1].readLinear(samples * 1.005f + 3.0f);      // slight stereo
        lp_ = lp_ + (1.0f - damp) * (((wL + wR) * 0.5f) - lp_);
        // ping-pong-ish write
        dl_[0].write(l + (wR * 0.6f + lp_ * 0.4f) * fb);
        dl_[1].write(r + (wL * 0.6f + lp_ * 0.4f) * fb);
        l = l * (1.0f - mix) + wL * mix;
        r = r * (1.0f - mix) + wR * mix;
    }

    mpc::dsp::DelayLine dl_[4];
    float sr_ = 44100, p1_ = 200, p2_ = 40, p3_ = 40, p4_ = 60, bpm_ = 120;
    float lfo_ = 0, lp_ = 0;
};

// Freeverb-style 8-comb + 4-allpass stereo hall / room / plate.
struct ReverbFx {
    void prepare(double sr, int /*maxBlock*/) {
        sr_ = (float)sr;
        // Allocate for 96 kHz once; setLength_ picks the actual-rate taps.
        const float alloc = (float)(96000.0 / 44100.0);
        const int combL[] = { 1116, 1188, 1277, 1356, 1422, 1491, 1557, 1617 };
        const int combR[] = { 1139, 1211, 1300, 1379, 1445, 1514, 1580, 1640 };
        const int apL[]   = { 556, 441, 341, 225 };
        const int apR[]   = { 579, 464, 364, 248 };
        if (!prepared_) {
            for (int i = 0; i < 8; i++) {
                cl_[i].prepare((int)(combL[i] * alloc) + 8);
                cr_[i].prepare((int)(combR[i] * alloc) + 8);
            }
            for (int i = 0; i < 4; i++) {
                al_[i].prepare((int)(apL[i] * alloc) + 8);
                ar_[i].prepare((int)(apR[i] * alloc) + 8);
            }
        }
        setLength_(sr);
        reset();
        prepared_ = true;
    }
    // Coefficient-only; no allocation. Safe on the audio thread.
    void setSampleRate(double sr) {
        sr_ = (float)sr;
        if (prepared_) setLength_(sr);
    }
    void reset() {
        for (int i = 0; i < 8; i++) { cl_[i].reset(); cr_[i].reset(); fL_[i] = fR_[i] = 0; }
        for (int i = 0; i < 4; i++) { al_[i].reset(); ar_[i].reset(); }
    }
    void set(int type, float time /*0-1023*/, float damp /*0-127*/, float send /*0-127*/) {
        type_ = (ReverbType)mpc::dsp::clamp(type, 0, (int)ReverbType::kCount - 1);
        send_ = mpc::dsp::clamp(send / 127.0f, 0.0f, 1.0f);
        // Feedback from time: room shorter than hall, plate mid with more diffusion.
        float t = mpc::dsp::clamp(time / 1023.0f, 0.0f, 1.0f);
        if (type_ == ReverbType::Room)      fb_ = 0.70f + t * 0.18f;
        else if (type_ == ReverbType::Plate) fb_ = 0.76f + t * 0.16f;
        else                                 fb_ = 0.78f + t * 0.19f; // Hall
        damp_ = mpc::dsp::clamp(damp / 127.0f, 0.05f, 0.95f);
        wet_ = (type_ == ReverbType::Plate) ? 0.32f : 0.28f;
    }
    void process(float& l, float& r) {
        if (!prepared_ || type_ == ReverbType::Off || send_ <= 0.0001f) return;
        const float in = (l + r) * 0.5f * send_;
        float sl = 0, sr_ = 0;
        for (int i = 0; i < 8; i++) {
            float xL = cl_[i].readInt(std::max(1, cLenL_[i]));
            float xR = cr_[i].readInt(std::max(1, cLenR_[i]));
            fL_[i] = xL * (1.0f - damp_) + fL_[i] * damp_;
            fR_[i] = xR * (1.0f - damp_) + fR_[i] * damp_;
            cl_[i].write(in + fL_[i] * fb_);
            cr_[i].write(in + fR_[i] * fb_);
            sl += fL_[i]; sr_ += fR_[i];
        }
        sl *= 0.125f; sr_ *= 0.125f;
        const float apf = 0.5f;
        for (int i = 0; i < 4; i++) {
            float dL = al_[i].readInt(std::max(1, aLenL_[i]));
            float yL = -sl + dL;
            al_[i].write(sl + dL * apf);
            sl = yL * (1.0f - 0.15f * (i == 0 ? 0 : 1)) + sl * 0.0f;
            sl = yL;
            float dR = ar_[i].readInt(std::max(1, aLenR_[i]));
            float yR = -sr_ + dR;
            ar_[i].write(sr_ + dR * apf);
            sr_ = yR;
        }
        l += sl * wet_;
        r += sr_ * wet_;
    }
    void process(float* L, float* R, int n) {
        if (!prepared_ || type_ == ReverbType::Off || send_ <= 0.0001f || n <= 0) return;
        for (int i = 0; i < n; i++) process(L[i], R[i]);
    }

    ReverbType type_ = ReverbType::Hall;
    bool prepared_ = false;
private:
    void setLength_(double sr) {
        const float scale = (float)(sr / 44100.0);
        const int combL[] = { 1116, 1188, 1277, 1356, 1422, 1491, 1557, 1617 };
        const int combR[] = { 1139, 1211, 1300, 1379, 1445, 1514, 1580, 1640 };
        const int apL[]   = { 556, 441, 341, 225 };
        const int apR[]   = { 579, 464, 364, 248 };
        auto fit = [](int want, int maxd) {
            int v = want;
            if (maxd > 2 && v > maxd - 2) v = maxd - 2;
            return std::max(1, v);
        };
        for (int i = 0; i < 8; i++) {
            cLenL_[i] = fit((int)(combL[i] * scale), cl_[i].maxDelay());
            cLenR_[i] = fit((int)(combR[i] * scale), cr_[i].maxDelay());
        }
        for (int i = 0; i < 4; i++) {
            aLenL_[i] = fit((int)(apL[i] * scale), al_[i].maxDelay());
            aLenR_[i] = fit((int)(apR[i] * scale), ar_[i].maxDelay());
        }
    }
    mpc::dsp::DelayLine cl_[8], cr_[8], al_[4], ar_[4];
    int cLenL_[8]{}, cLenR_[8]{}, aLenL_[4]{}, aLenR_[4]{};
    float fL_[8]{}, fR_[8]{};
    float sr_ = 44100, fb_ = 0.84f, damp_ = 0.4f, send_ = 0.2f, wet_ = 0.28f;
};


} // namespace fx
} // namespace purezen

// Vendored NiNi FX library (read-only copy of /workspace/purezen-engine @ da322ea).
#include "vendor/purezen-fx/purezen_fx.h"
#include "vendor/purezen-fx/presets.h"

namespace purezen {
namespace fx {

// One multi-effects slot. Type 0 is Off; types 1..10 follow EffectId order
// (Phase Lattice … Bloom Chamber). Shared parameters are normalised 0..1.
// set() and process() must run on the same thread (the audio thread).
struct MfxSlot {
    static constexpr int kMaxP = 11; // Tone Bands has 11; others have fewer.

    static const std::vector<std::string>& typeNames() {
        static const std::vector<std::string> v{
            "Off", "Phase Lattice", "Comb Sweep", "Twin Rotor", "Edge Drive",
            "Level Press", "Tone Bands", "Trem Pan", "Carrier Ring",
            "Quant Crush", "Bloom Chamber",
            "Wah Sweep", "Slice Gate", "Tape Echo", "Pitch Shift", "Gate Bloom"
        };
        return v;
    }
    static int numParamsFor(int type) {
        if (type <= 0) return 0;
        return effectNumParams((EffectId)(type - 1));
    }
    static const char* paramNameFor(int type, int id) {
        if (type <= 0) return "";
        const EffectId e = (EffectId)(type - 1);
        switch (e) {
            case EffectId::PhaseLattice: return PhaseLattice::paramName(id);
            case EffectId::CombSweep:    return CombSweep::paramName(id);
            case EffectId::TwinRotor:    return TwinRotor::paramName(id);
            case EffectId::EdgeDrive:    return EdgeDrive::paramName(id);
            case EffectId::LevelPress:   return LevelPress::paramName(id);
            case EffectId::ToneBands:    return ToneBands::paramName(id);
            case EffectId::TremPan:      return TremPan::paramName(id);
            case EffectId::CarrierRing:  return CarrierRing::paramName(id);
            case EffectId::QuantCrush:   return QuantCrush::paramName(id);
            case EffectId::BloomChamber: return BloomChamber::paramName(id);
            case EffectId::WahSweep:     return WahSweep::paramName(id);
            case EffectId::SliceGate:    return SliceGate::paramName(id);
            case EffectId::TapeEcho:     return TapeEcho::paramName(id);
            case EffectId::PitchShift:   return PitchShift::paramName(id);
            case EffectId::GateBloom:    return GateBloom::paramName(id);
            default: return "";
        }
    }
    static int formatDisplay(int type, int id, float norm, char* out, int maxLen) {
        if (type <= 0 || id < 0) {
            if (out && maxLen > 0) { out[0] = '-'; if (maxLen > 1) { out[1] = '-'; out[2] = 0; } }
            return 2;
        }
        const EffectId e = (EffectId)(type - 1);
        switch (e) {
            case EffectId::PhaseLattice: return PhaseLattice::formatDisplay(id, norm, out, maxLen);
            case EffectId::CombSweep:    return CombSweep::formatDisplay(id, norm, out, maxLen);
            case EffectId::TwinRotor:    return TwinRotor::formatDisplay(id, norm, out, maxLen);
            case EffectId::EdgeDrive:    return EdgeDrive::formatDisplay(id, norm, out, maxLen);
            case EffectId::LevelPress:   return LevelPress::formatDisplay(id, norm, out, maxLen);
            case EffectId::ToneBands:    return ToneBands::formatDisplay(id, norm, out, maxLen);
            case EffectId::TremPan:      return TremPan::formatDisplay(id, norm, out, maxLen);
            case EffectId::CarrierRing:  return CarrierRing::formatDisplay(id, norm, out, maxLen);
            case EffectId::QuantCrush:   return QuantCrush::formatDisplay(id, norm, out, maxLen);
            case EffectId::BloomChamber: return BloomChamber::formatDisplay(id, norm, out, maxLen);
            case EffectId::WahSweep:     return WahSweep::formatDisplay(id, norm, out, maxLen);
            case EffectId::SliceGate:    return SliceGate::formatDisplay(id, norm, out, maxLen);
            case EffectId::TapeEcho:     return TapeEcho::formatDisplay(id, norm, out, maxLen);
            case EffectId::PitchShift:   return PitchShift::formatDisplay(id, norm, out, maxLen);
            case EffectId::GateBloom:    return GateBloom::formatDisplay(id, norm, out, maxLen);
            default: return 0;
        }
    }
    static float paramDefault(int type, int id) {
        if (type <= 0) return 0.5f;
        const EffectId e = (EffectId)(type - 1);
        switch (e) {
            case EffectId::PhaseLattice: return PhaseLattice::paramDefault(id);
            case EffectId::CombSweep:    return CombSweep::paramDefault(id);
            case EffectId::TwinRotor:    return TwinRotor::paramDefault(id);
            case EffectId::EdgeDrive:    return EdgeDrive::paramDefault(id);
            case EffectId::LevelPress:   return LevelPress::paramDefault(id);
            case EffectId::ToneBands:    return ToneBands::paramDefault(id);
            case EffectId::TremPan:      return TremPan::paramDefault(id);
            case EffectId::CarrierRing:  return CarrierRing::paramDefault(id);
            case EffectId::QuantCrush:   return QuantCrush::paramDefault(id);
            case EffectId::BloomChamber: return BloomChamber::paramDefault(id);
            case EffectId::WahSweep:     return WahSweep::paramDefault(id);
            case EffectId::SliceGate:    return SliceGate::paramDefault(id);
            case EffectId::TapeEcho:     return TapeEcho::paramDefault(id);
            case EffectId::PitchShift:   return PitchShift::paramDefault(id);
            case EffectId::GateBloom:    return GateBloom::paramDefault(id);
            default: return 0.5f;
        }
    }

    // May allocate — call only from Plugin::prepare(), never from process().
    void prepare(double sr, int maxBlock) {
        sr_ = sr;
        phase.prepare(sr, maxBlock);
        comb.prepare(sr, maxBlock);
        rotor.prepare(sr, maxBlock);
        drive.prepare(sr, maxBlock);
        press.prepare(sr, maxBlock);
        bands.prepare(sr, maxBlock);
        trem.prepare(sr, maxBlock);
        ring.prepare(sr, maxBlock);
        crush.prepare(sr, maxBlock);
        bloom.prepare(sr, maxBlock);
        wah.prepare(sr, maxBlock);
        slice.prepare(sr, maxBlock);
        tape.prepare(sr, maxBlock);
        pshift.prepare(sr, maxBlock);
        gbloom.prepare(sr, maxBlock);
        prepared_ = true;
    }
    // Reported-lookahead SR only; vendor state is left alone. Audio-thread safe.
    void setSampleRate(double sr) { sr_ = sr; }
    void reset() {
        // Return every effect to its default parameter targets and a
        // silent delay state. The next set() then smooths from those
        // defaults to the new program — the same path a fresh engine
        // takes — so a back-to-back bank pass matches an isolated
        // render. Snapping to the *previous* program's targets (the
        // old reset) left Analog Horns and Brass Ensemble 6–9 dB
        // hotter; snapping to the *new* program's targets changed
        // isolated levels of MFX programs.
        auto prime = [&](int type, auto& fx) {
            const int np = numParamsFor(type);
            for (int i = 0; i < np; ++i)
                fx.setParam(i, paramDefault(type, i));
            fx.reset();
        };
        prime(1, phase);  prime(2, comb);   prime(3, rotor);
        prime(4, drive);  prime(5, press);  prime(6, bands);
        prime(7, trem);   prime(8, ring);   prime(9, crush);
        prime(10, bloom); prime(11, wah);   prime(12, slice);
        prime(13, tape);  prime(14, pshift); prime(15, gbloom);
        lp_dL_ = lp_dR_ = 0.f;
    }
    // type 0 = Off, 1..15 = effects. p[] is 0..1, length kMaxP.
    void set(int type, bool on, const float* p) {
        const int nt = mpc::dsp::clamp(type, 0, (int)EffectId::kCount);
        if (nt != type_ && nt > 0)
            resetOne(nt);
        type_ = nt;
        on_ = on && nt > 0;
        if (!on_ || !p) return;
        const int np = numParamsFor(type_);
        switch ((EffectId)(type_ - 1)) {
            case EffectId::PhaseLattice: for (int i=0;i<np;i++) phase.setParam(i, p[i]); break;
            case EffectId::CombSweep:    for (int i=0;i<np;i++) comb.setParam(i, p[i]); break;
            case EffectId::TwinRotor:    for (int i=0;i<np;i++) rotor.setParam(i, p[i]); break;
            case EffectId::EdgeDrive:    for (int i=0;i<np;i++) drive.setParam(i, p[i]); break;
            case EffectId::LevelPress:   for (int i=0;i<np;i++) press.setParam(i, p[i]); break;
            case EffectId::ToneBands:    for (int i=0;i<np;i++) bands.setParam(i, p[i]); break;
            case EffectId::TremPan:      for (int i=0;i<np;i++) trem.setParam(i, p[i]); break;
            case EffectId::CarrierRing:  for (int i=0;i<np;i++) ring.setParam(i, p[i]); break;
            case EffectId::QuantCrush:   for (int i=0;i<np;i++) crush.setParam(i, p[i]); break;
            case EffectId::BloomChamber: for (int i=0;i<np;i++) bloom.setParam(i, p[i]); break;
            case EffectId::WahSweep:     for (int i=0;i<np;i++) wah.setParam(i, p[i]); break;
            case EffectId::SliceGate:    for (int i=0;i<np;i++) slice.setParam(i, p[i]); break;
            case EffectId::TapeEcho:     for (int i=0;i<np;i++) tape.setParam(i, p[i]); break;
            case EffectId::PitchShift:   for (int i=0;i<np;i++) pshift.setParam(i, p[i]); break;
            case EffectId::GateBloom:    for (int i=0;i<np;i++) gbloom.setParam(i, p[i]); break;
            default: break;
        }
    }
    void setBpm(float bpm) {
        slice.setBpm(bpm);
    }
    void process(float* L, float* R, int n) {
        if (!prepared_ || !on_ || type_ <= 0 || n <= 0) return;
        switch ((EffectId)(type_ - 1)) {
            case EffectId::PhaseLattice: phase.process(L, R, n); break;
            case EffectId::CombSweep:    comb.process(L, R, n); break;
            case EffectId::TwinRotor:    rotor.process(L, R, n); break;
            case EffectId::EdgeDrive:    drive.process(L, R, n); break;
            case EffectId::LevelPress: {
                press.process(L, R, n);
                // Vendor DelayLine::readInt(d) returns the sample written
                // d-1 steps ago (1 sample short). Compensate so the path
                // is exactly lround(sr*0.001) samples.
                for (int i = 0; i < n; ++i) {
                    const float a = L[i], b = R[i];
                    L[i] = lp_dL_;
                    R[i] = lp_dR_;
                    lp_dL_ = a;
                    lp_dR_ = b;
                }
                break;
            }
            case EffectId::ToneBands:    bands.process(L, R, n); break;
            case EffectId::TremPan:      trem.process(L, R, n); break;
            case EffectId::CarrierRing:  ring.process(L, R, n); break;
            case EffectId::QuantCrush:   crush.process(L, R, n); break;
            case EffectId::BloomChamber: bloom.process(L, R, n); break;
            case EffectId::WahSweep:     wah.process(L, R, n); break;
            case EffectId::SliceGate:    slice.process(L, R, n); break;
            case EffectId::TapeEcho:     tape.process(L, R, n); break;
            case EffectId::PitchShift:   pshift.process(L, R, n); break;
            case EffectId::GateBloom:    gbloom.process(L, R, n); break;
            default: break;
        }
    }
    // Level Press adds a fixed 1 ms lookahead on the wet (and aligned dry) path.
    int lookaheadSamples() const {
        if (!on_ || type_ != (int)EffectId::LevelPress + 1) return 0;
        return (int)std::lround(sr_ * 0.001);
    }
    int type() const { return type_; }
    bool on() const { return on_; }

    PhaseLattice phase;
    CombSweep    comb;
    TwinRotor    rotor;
    EdgeDrive    drive;
    LevelPress   press;
    ToneBands    bands;
    TremPan      trem;
    CarrierRing  ring;
    QuantCrush   crush;
    BloomChamber bloom;
    WahSweep     wah;
    SliceGate    slice;
    TapeEcho     tape;
    PitchShift   pshift;
    GateBloom    gbloom;

private:
    void resetOne(int type) {
        switch ((EffectId)(type - 1)) {
            case EffectId::PhaseLattice: phase.reset(); break;
            case EffectId::CombSweep:    comb.reset(); break;
            case EffectId::TwinRotor:    rotor.reset(); break;
            case EffectId::EdgeDrive:    drive.reset(); break;
            case EffectId::LevelPress:   press.reset(); lp_dL_ = lp_dR_ = 0.f; break;
            case EffectId::ToneBands:    bands.reset(); break;
            case EffectId::TremPan:      trem.reset(); break;
            case EffectId::CarrierRing:  ring.reset(); break;
            case EffectId::QuantCrush:   crush.reset(); break;
            case EffectId::BloomChamber: bloom.reset(); break;
            case EffectId::WahSweep:     wah.reset(); break;
            case EffectId::SliceGate:    slice.reset(); break;
            case EffectId::TapeEcho:     tape.reset(); break;
            case EffectId::PitchShift:   pshift.reset(); break;
            case EffectId::GateBloom:    gbloom.reset(); break;
            default: break;
        }
    }
    int    type_ = 0;
    bool   on_ = false;
    bool   prepared_ = false;
    double sr_ = 44100.0;
    float  lp_dL_ = 0.f, lp_dR_ = 0.f; // 1-sample Level Press compensation
};

} // namespace fx
} // namespace purezen
