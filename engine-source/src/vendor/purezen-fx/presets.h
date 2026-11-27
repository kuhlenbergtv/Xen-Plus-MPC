// presets.h - factory effect presets for Pure Zen's two effect slots.
//
// Each preset targets one effect and lists every parameter as a normalised
// 0..1 value in that effect's parameter order (see fx/README.md). Names are
// original. Apply with applyPreset(); it only calls setParam, so it is safe
// on the audio thread.
//
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies.

#ifndef PUREZEN_FX_PRESETS_H
#define PUREZEN_FX_PRESETS_H

#include "purezen_fx.h"

namespace purezen {
namespace fx {

struct FxPreset {
    const char* name;
    const char* category;
    EffectId effect;
    float values[12];
};

// clang-format off
inline constexpr FxPreset kFxPresets[] = {
    // ---- Phase Lattice: Rate Depth Center Feedback Stages Spread Color Mix
    {"Slow Drift Phase",   "Modulation", EffectId::PhaseLattice, {0.18f,0.75f,0.40f,0.35f,0.55f,0.50f,0.40f,0.50f}},
    {"Liquid Keys",        "Modulation", EffectId::PhaseLattice, {0.30f,0.60f,0.45f,0.25f,0.20f,0.70f,0.35f,0.45f}},
    {"Jet Lattice",        "Modulation", EffectId::PhaseLattice, {0.22f,0.90f,0.55f,0.70f,1.00f,0.40f,0.70f,0.42f}},
    {"Pulse Swirl",        "Modulation", EffectId::PhaseLattice, {0.62f,0.65f,0.35f,0.50f,0.55f,1.00f,0.50f,0.50f}},
    {"Wide Glass Phase",   "Modulation", EffectId::PhaseLattice, {0.12f,0.50f,0.60f,0.20f,0.20f,1.00f,0.25f,0.40f}},
    // ---- Comb Sweep: Rate Depth Manual Feedback Spread ThruZero Tone Mix
    {"Silver Sweep",       "Modulation", EffectId::CombSweep,    {0.25f,0.55f,0.55f,0.70f,0.50f,0.00f,0.35f,0.50f}},
    {"Metal Sky",          "Modulation", EffectId::CombSweep,    {0.15f,0.80f,0.40f,0.95f,0.60f,0.00f,0.65f,0.55f}},
    {"Tape Kiss",          "Modulation", EffectId::CombSweep,    {0.18f,0.60f,0.65f,0.55f,0.30f,1.00f,0.25f,0.50f}},
    {"Hollow Tube",        "Modulation", EffectId::CombSweep,    {0.30f,0.45f,0.45f,0.10f,0.50f,0.00f,0.40f,0.50f}},
    {"Doubler Shimmer",    "Modulation", EffectId::CombSweep,    {0.40f,0.25f,0.85f,0.50f,1.00f,0.00f,0.30f,0.35f}},
    // ---- Twin Rotor: Speed Ramp Balance Drive Width Distance Crossover Mix
    {"Parlor Rotor Slow",  "Organ",      EffectId::TwinRotor,    {0.00f,0.45f,0.55f,0.18f,0.70f,0.50f,0.60f,1.00f}},
    {"Parlor Rotor Fast",  "Organ",      EffectId::TwinRotor,    {1.00f,0.45f,0.55f,0.18f,0.70f,0.50f,0.60f,1.00f}},
    {"Gritty Cabinet",     "Organ",      EffectId::TwinRotor,    {0.00f,0.55f,0.50f,0.58f,0.80f,0.35f,0.55f,1.00f}},
    {"Distant Spin",       "Organ",      EffectId::TwinRotor,    {1.00f,0.70f,0.60f,0.10f,0.90f,0.90f,0.65f,1.00f}},
    {"Soft Wobble",        "Organ",      EffectId::TwinRotor,    {0.00f,0.30f,0.70f,0.05f,0.55f,0.40f,0.60f,0.60f}},
    // ---- Edge Drive: Drive Tone Mode Tight Presence Output Mix Bias
    {"Warm Glue",          "Drive",      EffectId::EdgeDrive,    {0.20f,0.70f,0.00f,0.20f,0.20f,0.54f,1.00f,0.00f}},
    {"Tube Crunch",        "Drive",      EffectId::EdgeDrive,    {0.45f,0.60f,0.35f,0.30f,0.35f,0.35f,1.00f,0.15f}},
    {"Hot Lead",           "Drive",      EffectId::EdgeDrive,    {0.70f,0.55f,0.65f,0.45f,0.50f,0.30f,1.00f,0.05f}},
    {"Folded Bass",        "Drive",      EffectId::EdgeDrive,    {0.40f,0.45f,1.00f,0.15f,0.10f,0.42f,0.70f,0.10f}},
    {"Parallel Grit",      "Drive",      EffectId::EdgeDrive,    {0.60f,0.65f,0.65f,0.35f,0.40f,0.33f,0.35f,0.00f}},
    {"Broken Radio",       "Drive",      EffectId::EdgeDrive,    {0.80f,0.30f,1.00f,0.70f,0.80f,0.61f,1.00f,0.40f}},
    // ---- Level Press: Threshold Ratio Attack Release Knee Gain Detect Mix
    {"Gentle Level",       "Dynamics",   EffectId::LevelPress,   {0.75f,0.25f,0.70f,0.50f,0.40f,0.40f,1.00f,1.00f}},
    {"Punch Press",        "Dynamics",   EffectId::LevelPress,   {0.62f,0.55f,0.75f,0.35f,0.15f,0.52f,0.00f,1.00f}},
    {"Squash Pad",         "Dynamics",   EffectId::LevelPress,   {0.45f,0.80f,0.40f,0.60f,0.30f,0.72f,1.00f,1.00f}},
    {"New York Blend",     "Dynamics",   EffectId::LevelPress,   {0.40f,0.85f,0.50f,0.40f,0.20f,0.60f,0.00f,0.45f}},
    {"Brickwall",          "Dynamics",   EffectId::LevelPress,   {0.92f,1.00f,0.10f,0.30f,0.05f,0.33f,0.00f,1.00f}},
    // ---- Tone Bands: LoF LoG M1F M1G M1Q M2F M2G M2Q HiF HiG Out
    {"Air Lift",           "EQ",         EffectId::ToneBands,    {0.40f,0.50f,0.40f,0.50f,0.20f,0.45f,0.50f,0.20f,0.70f,0.60f,0.48f}},
    {"Warm Body",          "EQ",         EffectId::ToneBands,    {0.45f,0.58f,0.35f,0.54f,0.15f,0.55f,0.47f,0.25f,0.55f,0.46f,0.48f}},
    {"Telephone",          "EQ",         EffectId::ToneBands,    {0.85f,0.10f,0.55f,0.62f,0.35f,0.45f,0.55f,0.30f,0.15f,0.10f,0.56f}},
    {"Mud Cut",            "EQ",         EffectId::ToneBands,    {0.40f,0.50f,0.30f,0.42f,0.30f,0.45f,0.50f,0.20f,0.55f,0.52f,0.50f}},
    {"Bright Pluck",       "EQ",         EffectId::ToneBands,    {0.50f,0.46f,0.40f,0.50f,0.20f,0.60f,0.57f,0.20f,0.65f,0.57f,0.48f}},
    {"Scooped",            "EQ",         EffectId::ToneBands,    {0.40f,0.56f,0.45f,0.40f,0.10f,0.45f,0.50f,0.20f,0.55f,0.56f,0.50f}},
    // ---- Trem Pan: Mode Rate Depth Shape Symmetry Phase Mix
    {"Vintage Trem",       "Motion",     EffectId::TremPan,      {0.00f,0.65f,0.55f,0.00f,0.50f,0.00f,1.00f}},
    {"Chop Gate",          "Motion",     EffectId::TremPan,      {0.00f,0.75f,1.00f,0.50f,0.45f,0.00f,1.00f}},
    {"Lazy Pan",           "Motion",     EffectId::TremPan,      {0.50f,0.35f,0.70f,0.00f,0.50f,0.00f,1.00f}},
    {"Orbit",              "Motion",     EffectId::TremPan,      {1.00f,0.45f,0.80f,0.00f,0.50f,0.00f,1.00f}},
    {"Stutter Pan",        "Motion",     EffectId::TremPan,      {0.50f,0.70f,0.90f,1.00f,0.50f,0.25f,1.00f}},
    // ---- Carrier Ring: Freq Fine Amount Wave Tone Follow Width
    {"Bell Ring",          "Lo-Fi",      EffectId::CarrierRing,  {0.62f,0.50f,0.45f,0.00f,0.80f,0.00f,0.20f}},
    {"Robot Voice",        "Lo-Fi",      EffectId::CarrierRing,  {0.55f,0.50f,0.85f,0.33f,0.60f,0.30f,0.00f}},
    {"Tremble Ring",       "Lo-Fi",      EffectId::CarrierRing,  {0.22f,0.50f,0.70f,0.00f,0.85f,0.00f,0.40f}},
    {"Alien Follow",       "Lo-Fi",      EffectId::CarrierRing,  {0.48f,0.55f,0.60f,1.00f,0.55f,0.80f,0.50f}},
    // ---- Quant Crush: Bits Rate Mix Filter Drive Dither Mode
    {"Twelve Bit Grit",    "Lo-Fi",      EffectId::QuantCrush,   {0.71f,0.80f,1.00f,0.60f,0.10f,0.20f,0.00f}},
    {"Toy Sampler",        "Lo-Fi",      EffectId::QuantCrush,   {0.43f,0.55f,1.00f,0.40f,0.15f,0.00f,0.00f}},
    {"Console Dust",       "Lo-Fi",      EffectId::QuantCrush,   {0.30f,0.45f,0.60f,0.30f,0.25f,0.00f,0.00f}},
    {"Smooth Decimate",    "Lo-Fi",      EffectId::QuantCrush,   {0.85f,0.40f,0.70f,0.70f,0.00f,0.30f,1.00f}},
    {"Shatter",            "Lo-Fi",      EffectId::QuantCrush,   {0.10f,0.25f,1.00f,0.20f,0.40f,0.00f,0.00f}},
    // ---- Bloom Chamber: Type Time Predelay Damp LowDamp Size Diffuse Spread Tone Mix
    {"Bright Plate",       "Reverb",     EffectId::BloomChamber, {0.00f,0.50f,0.08f,0.25f,0.20f,0.45f,0.85f,0.85f,0.60f,0.28f}},
    {"Vocal Plate",        "Reverb",     EffectId::BloomChamber, {0.00f,0.55f,0.15f,0.40f,0.30f,0.50f,0.80f,0.80f,0.50f,0.25f}},
    {"Small Room",         "Reverb",     EffectId::BloomChamber, {1.00f,0.25f,0.03f,0.50f,0.25f,0.15f,0.70f,0.60f,0.45f,0.22f}},
    {"Concert Hall",       "Reverb",     EffectId::BloomChamber, {1.00f,0.62f,0.12f,0.45f,0.20f,0.75f,0.85f,0.90f,0.50f,0.30f}},
    {"Dark Cathedral",     "Reverb",     EffectId::BloomChamber, {1.00f,0.80f,0.25f,0.70f,0.15f,1.00f,0.90f,1.00f,0.30f,0.38f}},
    {"Endless Bloom",      "Reverb",     EffectId::BloomChamber, {1.00f,1.00f,0.20f,0.55f,0.30f,0.90f,1.00f,1.00f,0.50f,0.45f}},
    {"Snap Plate",         "Reverb",     EffectId::BloomChamber, {0.00f,0.30f,0.00f,0.30f,0.40f,0.30f,0.75f,0.70f,0.55f,0.20f}},
    {"Ambient Wash",       "Reverb",     EffectId::BloomChamber, {1.00f,0.75f,0.35f,0.60f,0.25f,0.85f,0.95f,1.00f,0.45f,0.55f}},
    // ---- Wah Sweep: Mode Rate Depth Center Resonance Sweep Drive Mix
    {"Pedal Wah",          "Motion",     EffectId::WahSweep,     {0.00f,0.55f,0.75f,0.40f,0.60f,0.70f,0.10f,0.85f}},
    {"Auto Wah",           "Motion",     EffectId::WahSweep,     {0.50f,0.50f,0.80f,0.45f,0.55f,0.65f,0.20f,0.90f}},
    {"Parked Wah",         "Motion",     EffectId::WahSweep,     {1.00f,0.40f,0.00f,0.50f,0.70f,0.50f,0.15f,0.80f}},
    // ---- Slice Gate: Sync Rate Duty Attack Release Pattern Shape Mix
    {"Eighth Chop",        "Motion",     EffectId::SliceGate,    {1.00f,0.50f,0.55f,0.20f,0.25f,0.00f,0.00f,1.00f}},
    {"Sixteenth Gate",     "Motion",     EffectId::SliceGate,    {1.00f,0.20f,0.50f,0.15f,0.20f,0.50f,0.50f,1.00f}},
    {"Ramp Slice",         "Motion",     EffectId::SliceGate,    {0.00f,0.60f,0.70f,0.30f,0.30f,0.00f,1.00f,0.90f}},
    // ---- Tape Echo: Time Feedback Wow Flutter Tone Mode Drive Mix
    {"Warm Slap",          "Echo",       EffectId::TapeEcho,     {0.25f,0.25f,0.15f,0.10f,0.45f,0.00f,0.10f,0.35f}},
    {"Ping Pong Tape",     "Echo",       EffectId::TapeEcho,     {0.50f,0.45f,0.25f,0.20f,0.50f,1.00f,0.15f,0.40f}},
    {"Wobbly Echo",        "Echo",       EffectId::TapeEcho,     {0.40f,0.55f,0.70f,0.50f,0.40f,0.00f,0.25f,0.40f}},
    // ---- Pitch Shift: Semitone Fine Grain Feedback Mode Width Mix
    {"Octave Up",          "Lo-Fi",      EffectId::PitchShift,   {1.00f,0.50f,0.45f,0.00f,0.50f,0.30f,0.70f}},
    {"Detune Soft",        "Lo-Fi",      EffectId::PitchShift,   {0.50f,0.62f,0.50f,0.00f,0.00f,0.40f,0.50f}},
    {"Fifth Recirc",       "Lo-Fi",      EffectId::PitchShift,   {0.79f,0.50f,0.40f,0.25f,0.50f,0.20f,0.55f}},
    // ---- Gate Bloom: Type Time Predelay Threshold Hold Size Tone Mix
    {"Snare Gate",         "Reverb",     EffectId::GateBloom,    {0.00f,0.25f,0.05f,0.40f,0.35f,0.40f,0.60f,0.40f}},
    {"Bloom Hit",          "Reverb",     EffectId::GateBloom,    {0.50f,0.45f,0.12f,0.35f,0.50f,0.55f,0.50f,0.45f}},
    {"Spray Wash",         "Reverb",     EffectId::GateBloom,    {1.00f,0.55f,0.20f,0.30f,0.55f,0.70f,0.45f,0.40f}},
};
// clang-format on

inline constexpr int kNumFxPresets = int(sizeof(kFxPresets) / sizeof(kFxPresets[0]));

// Calls setParam for every parameter of the preset's effect on fx.
// Fx must be the struct matching preset.effect.
template <typename Fx>
inline void applyPreset(Fx& fx, const FxPreset& p) {
    for (int i = 0; i < Fx::kNumParams; ++i) fx.setParam(i, p.values[i]);
}

} // namespace fx
} // namespace purezen

#endif // PUREZEN_FX_PRESETS_H
