// purezen_fx.h — umbrella header for the Pure Zen effects library.
//
// Header-only, C++17. Include this single file from the plugin (or include
// an individual effect header). Every effect is a struct with the same
// interface:
//
//   void prepare(double sampleRate, int maxBlock);
//   void reset();
//   void setParam(int id, float value);          // value in [0, 1], smoothed
//   void process(float* L, float* R, int n);     // in place, no alloc/locks/I/O
//
//   static int         numParams();
//   static const char* name();
//   static const char* paramName(int id);
//   static float       paramDefault(int id);
//   static int         formatDisplay(int id, float norm, char* out, int maxLen);
//   static const detail::ParamInfo* paramTable();
//
// Buffers are allocated in prepare(), sized for a maximum of 192 kHz.
// process() is allocation-free. Parameters are one-pole smoothed to avoid
// zipper noise. Denormals are flushed (FTZ/DAZ plus feedback-path offsets).
//
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies. Original algorithms and names.
// Not affiliated with Roland, BOSS, or any other manufacturer.

#ifndef PUREZEN_FX_H
#define PUREZEN_FX_H

#include "phase_lattice.h"
#include "comb_sweep.h"
#include "twin_rotor.h"
#include "edge_drive.h"
#include "level_press.h"
#include "tone_bands.h"
#include "trem_pan.h"
#include "carrier_ring.h"
#include "quant_crush.h"
#include "bloom_chamber.h"
#include "wah_sweep.h"
#include "slice_gate.h"
#include "tape_echo.h"
#include "pitch_shift.h"
#include "gate_bloom.h"

namespace purezen {
namespace fx {

enum class EffectId {
    PhaseLattice = 0,
    CombSweep,
    TwinRotor,
    EdgeDrive,
    LevelPress,
    ToneBands,
    TremPan,
    CarrierRing,
    QuantCrush,
    BloomChamber,
    WahSweep,
    SliceGate,
    TapeEcho,
    PitchShift,
    GateBloom,
    kCount
};

inline const char* effectName(EffectId id) {
    switch (id) {
        case EffectId::PhaseLattice: return PhaseLattice::kName;
        case EffectId::CombSweep:    return CombSweep::kName;
        case EffectId::TwinRotor:    return TwinRotor::kName;
        case EffectId::EdgeDrive:    return EdgeDrive::kName;
        case EffectId::LevelPress:   return LevelPress::kName;
        case EffectId::ToneBands:    return ToneBands::kName;
        case EffectId::TremPan:      return TremPan::kName;
        case EffectId::CarrierRing:  return CarrierRing::kName;
        case EffectId::QuantCrush:   return QuantCrush::kName;
        case EffectId::BloomChamber: return BloomChamber::kName;
        case EffectId::WahSweep:     return WahSweep::kName;
        case EffectId::SliceGate:    return SliceGate::kName;
        case EffectId::TapeEcho:     return TapeEcho::kName;
        case EffectId::PitchShift:   return PitchShift::kName;
        case EffectId::GateBloom:    return GateBloom::kName;
        default: return "";
    }
}

inline int effectNumParams(EffectId id) {
    switch (id) {
        case EffectId::PhaseLattice: return PhaseLattice::kNumParams;
        case EffectId::CombSweep:    return CombSweep::kNumParams;
        case EffectId::TwinRotor:    return TwinRotor::kNumParams;
        case EffectId::EdgeDrive:    return EdgeDrive::kNumParams;
        case EffectId::LevelPress:   return LevelPress::kNumParams;
        case EffectId::ToneBands:    return ToneBands::kNumParams;
        case EffectId::TremPan:      return TremPan::kNumParams;
        case EffectId::CarrierRing:  return CarrierRing::kNumParams;
        case EffectId::QuantCrush:   return QuantCrush::kNumParams;
        case EffectId::BloomChamber: return BloomChamber::kNumParams;
        case EffectId::WahSweep:     return WahSweep::kNumParams;
        case EffectId::SliceGate:    return SliceGate::kNumParams;
        case EffectId::TapeEcho:     return TapeEcho::kNumParams;
        case EffectId::PitchShift:   return PitchShift::kNumParams;
        case EffectId::GateBloom:    return GateBloom::kNumParams;
        default: return 0;
    }
}

} // namespace fx
} // namespace purezen

#endif // PUREZEN_FX_H
