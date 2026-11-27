#pragma once
// Xenology v1.2.6 -- Zen-Plus 500 conversion (Wallace's SFZ bank, Nov 26 2026).
// 500 factory programs converted from the Zen-Plus-500-Preset-Bank SFZ set:
// one PCM partial per program on the preset's timbre group (bank groups
// 82-91, appended in v1.2.6). Table values are SFZ-native (seconds, dB, Hz,
// cents) and converted with the engine's own unit curves (engine.h:
// envSec / cutoffHz / lfoHz inverses; sustain dB -> 0..1023 level; resonance
// dB -> Q -> reso01 -> 0..1023).
//
// REQUIRED COMPANION CHANGES in the v1.2.3 source (not in this file):
//   waves.h:   append group names 82..91:
//              ZPAirChoir ZPAnaLead ZPBell ZPFelt ZPMetal ZPBass808 ZPStr
//              ZPVelvet ZPPad ZPMallet   (kNumWaveGroups 82 -> 92)
//   catalog.h: append kWaveGroupCats 82..91 = 13,3,14,1,11,4,6,18,2,8
//   presets.h: factory() -- after the makeFactoryV120 block, append
//              makeFactoryZP500() the same way (category fixups identical).
//   bank:      groups 82-91 must be packed (see bank-rebuild zp500 tooling).
//
// Category rule: the engine's 20 categories are instrument families and the
// bank's genre folders (Trap / R&B / Trap Soul) have no engine equivalent,
// so each program takes its TIMBRE family's category; stored order keeps
// Wallace's 10 folder blocks of 50. See CONVERSION-NOTES.md (v1.2.6).
// Unmapped SFZ data: lfo1_freq/lfo1_depth (158 presets) carry no target
// opcode in the source SFZ (inert there too) and are NOT mapped.
// ampeg_sustain is dB in the source (SFZ spec says percent): mapped as dB.
#include "tone.h"
#include <cmath>
#include <vector>

// (included inside namespace purezen from presets.h, like presets_v120.h)

struct ZP500Row {
    const char* name;
    int   cat;        // engine category index (catalog.h)
    int   group;      // bank wave group 82..91
    float atk, dec;   // amp envelope, seconds
    float sus_db;     // amp sustain, dB (source wart: SFZ spec says percent)
    float rel;        // amp release, seconds
    float cut_hz;     // filter cutoff, Hz (fil_type=lpf_2p in all 500)
    float reso_db;    // filter resonance, dB (SFZ spec unit)
    float tune_c;     // tune, cents
    float vol_db;     // volume, dB
};

inline float zpEnvFromSec(float sec) {          // inverse of envSec()
    sec = sec < 0.0015f ? 0.0015f : (sec > 13.5f ? 13.5f : sec);
    return 1023.f * std::log(sec / 0.0015f) / std::log(9000.f);
}
inline float zpCutFromHz(float hz) {            // inverse of cutoffHz()
    hz = hz < 20.f ? 20.f : (hz > 20000.f ? 20000.f : hz);
    return 1023.f * std::log(hz / 20.f) / std::log(1000.f);
}
inline float zpSusFromDb(float db) {            // dB -> 0..1023 level
    float v = 1023.f * std::pow(10.f, db / 20.f);
    return v < 0.f ? 0.f : (v > 1023.f ? 1023.f : v);
}
inline float zpResoFromDb(float db) {           // dB -> Q -> reso01 -> 0..1023
    float q = std::pow(10.f, db / 20.f);
    float r = std::log(q / 0.70710678f) / std::log(25.f / 0.70710678f) * 1023.f;
    return r < 0.f ? 0.f : (r > 992.f ? 992.f : r);
}

inline const ZP500Row kZP500[500] = {
    {"Clean Knock Bass", 11, 86, 0.02, 0.63, -1.4, 0.42, 322, 1.05, 0.9, -3.7},  // Bass & 808 / Metal_Perc
    {"Clean Long 808", 4, 87, 0.031, 0.2, -3.3, 0.57, 2240, 0.73, 2.4, -1.6},  // Bass & 808 / Round_Bass
    {"Clean Pluck Bass", 8, 91, 0.024, 0.54, -2.4, 0.41, 2388, 1.28, 2, -2.4},  // Bass & 808 / Wood_Mallet
    {"Clean Saw Bass", 3, 83, 0.016, 0.6, -2.6, 0.5, 2881, 0.62, 1.3, -2.1},  // Bass & 808 / Analog_Lead
    {"Clean Sine 808", 4, 87, 0.013, 0.49, -3.4, 0.25, 849, 0.4, -1.4, -1.1},  // Bass & 808 / Round_Bass
    {"Deep Knock Bass", 11, 86, 0.018, 0.22, -2.2, 0.53, 2439, 0.33, -3.3, -1.8},  // Bass & 808 / Metal_Perc
    {"Deep Long 808", 4, 87, 0.024, 0.23, -4.7, 0.45, 2824, 1.28, -0.5, -3.7},  // Bass & 808 / Round_Bass
    {"Deep Pluck Bass", 8, 91, 0.031, 0.54, -2.1, 0.38, 1389, 1.17, -2.6, -5.8},  // Bass & 808 / Wood_Mallet
    {"Deep Saw Bass", 3, 83, 0.027, 0.61, -2.4, 0.13, 1262, 0.64, -1.7, -1.4},  // Bass & 808 / Analog_Lead
    {"Deep Sine 808", 4, 87, 0.02, 0.42, -2.2, 0.19, 557, 0.54, 3, -5.7},  // Bass & 808 / Round_Bass
    {"Glide Knock Bass", 11, 86, 0.031, 0.27, -4.2, 0.18, 2220, 0.77, 0.5, -0.7},  // Bass & 808 / Metal_Perc
    {"Glide Long 808", 4, 87, 0.024, 0.6, -1.5, 0.28, 3047, 0.69, -2.9, -4.3},  // Bass & 808 / Round_Bass
    {"Glide Pluck Bass", 8, 91, 0.02, 0.36, -1.6, 0.29, 251, 0.98, 0, -1.2},  // Bass & 808 / Wood_Mallet
    {"Glide Saw Bass", 3, 83, 0.035, 0.44, -1.7, 0.34, 1293, 1.28, -2.1, -2.7},  // Bass & 808 / Analog_Lead
    {"Glide Sine 808", 4, 87, 0.023, 0.43, -4.7, 0.48, 2206, 0.41, 3.6, -1},  // Bass & 808 / Round_Bass
    {"Heavy Knock Bass", 11, 86, 0.003, 0.25, -4.2, 0.35, 1964, 0.15, 0.5, -1.2},  // Bass & 808 / Metal_Perc
    {"Heavy Long 808", 4, 87, 0.026, 0.44, -1.4, 0.58, 3083, 1.01, 2.4, -1.6},  // Bass & 808 / Round_Bass
    {"Heavy Pluck Bass", 8, 91, 0.021, 0.38, -4.7, 0.41, 494, 0.25, -4, -2.4},  // Bass & 808 / Wood_Mallet
    {"Heavy Saw Bass", 3, 83, 0.012, 0.52, -4.4, 0.19, 1448, 0.24, 1.8, -3.5},  // Bass & 808 / Analog_Lead
    {"Heavy Sine 808", 4, 87, 0.011, 0.63, -2.5, 0.42, 1916, 0.76, -3.5, -3.3},  // Bass & 808 / Round_Bass
    {"Round Knock Bass", 11, 86, 0.013, 0.25, -4.8, 0.22, 2731, 0.21, 3.5, -3},  // Bass & 808 / Metal_Perc
    {"Round Long 808", 4, 87, 0.025, 0.55, -2.2, 0.14, 2281, 0.64, 2.8, -6.9},  // Bass & 808 / Round_Bass
    {"Round Pluck Bass", 8, 91, 0.034, 0.5, -3.8, 0.09, 691, 1.06, -1.3, -5.4},  // Bass & 808 / Wood_Mallet
    {"Round Saw Bass", 3, 83, 0.004, 0.18, -4.9, 0.11, 2077, 0.36, 0.8, -6},  // Bass & 808 / Analog_Lead
    {"Round Sine 808", 4, 87, 0.027, 0.52, -4.6, 0.63, 1065, 0.3, 0.6, -6.9},  // Bass & 808 / Round_Bass
    {"Rubber Knock Bass", 11, 86, 0.007, 0.5, -1.9, 0.11, 1423, 0.3, -0.1, -3.9},  // Bass & 808 / Metal_Perc
    {"Rubber Long 808", 4, 87, 0.002, 0.2, -2.9, 0.09, 1609, 1.19, -2.5, -0.6},  // Bass & 808 / Round_Bass
    {"Rubber Pluck Bass", 8, 91, 0.007, 0.61, -1.5, 0.45, 1931, 0.83, -0.9, -0.9},  // Bass & 808 / Wood_Mallet
    {"Rubber Saw Bass", 3, 83, 0.034, 0.52, -4.2, 0.15, 718, 1.32, -0.6, -3.4},  // Bass & 808 / Analog_Lead
    {"Rubber Sine 808", 4, 87, 0.012, 0.27, -4.5, 0.36, 1055, 1.06, 2, -1.3},  // Bass & 808 / Round_Bass
    {"Saturated Knock Bass", 11, 86, 0.021, 0.36, -2.1, 0.26, 2182, 0.32, -1.7, -5.9},  // Bass & 808 / Metal_Perc
    {"Saturated Long 808", 4, 87, 0.021, 0.57, -1.4, 0.27, 2888, 0.9, 2.5, -2.1},  // Bass & 808 / Round_Bass
    {"Saturated Pluck Bass", 8, 91, 0.008, 0.57, -1.8, 0.55, 1694, 1.01, 2.6, -5.2},  // Bass & 808 / Wood_Mallet
    {"Saturated Saw Bass", 3, 83, 0.006, 0.16, -2.6, 0.52, 2738, 0.28, 3.5, -4},  // Bass & 808 / Analog_Lead
    {"Saturated Sine 808", 4, 87, 0.003, 0.56, -1.5, 0.21, 3174, 1.05, -3.2, -0.8},  // Bass & 808 / Round_Bass
    {"Short Knock Bass", 11, 86, 0.031, 0.19, -2.5, 0.62, 2155, 0.4, -1.4, -5.5},  // Bass & 808 / Metal_Perc
    {"Short Long 808", 4, 87, 0.012, 0.66, -2.6, 0.58, 3152, 0.56, -2.5, -5.2},  // Bass & 808 / Round_Bass
    {"Short Pluck Bass", 8, 91, 0.035, 0.23, -3.7, 0.2, 2831, 0.31, -2.8, -3.9},  // Bass & 808 / Wood_Mallet
    {"Short Saw Bass", 3, 83, 0.011, 0.21, -4.3, 0.21, 672, 1.01, 2.6, -6.7},  // Bass & 808 / Analog_Lead
    {"Short Sine 808", 4, 87, 0.015, 0.53, -1.2, 0.34, 1294, 0.34, 3, -0.2},  // Bass & 808 / Round_Bass
    {"Subby Knock Bass", 11, 86, 0.013, 0.33, -4.3, 0.26, 1855, 0.89, 1.3, -6.7},  // Bass & 808 / Metal_Perc
    {"Subby Long 808", 4, 87, 0.029, 0.62, -3.4, 0.16, 2739, 0.29, 3.6, -4.9},  // Bass & 808 / Round_Bass
    {"Subby Pluck Bass", 8, 91, 0.023, 0.23, -4.8, 0.57, 424, 0.63, 2.3, -3.8},  // Bass & 808 / Wood_Mallet
    {"Subby Saw Bass", 3, 83, 0.012, 0.29, -3.1, 0.43, 2771, 0.69, 1.3, -2.7},  // Bass & 808 / Analog_Lead
    {"Subby Sine 808", 4, 87, 0.018, 0.64, -1.3, 0.2, 1612, 0.44, -0.1, -2.6},  // Bass & 808 / Round_Bass
    {"Wide Knock Bass", 11, 86, 0.017, 0.3, -4.8, 0.29, 1251, 0.72, 0.4, -1.3},  // Bass & 808 / Metal_Perc
    {"Wide Long 808", 4, 87, 0.024, 0.68, -2.3, 0.3, 3076, 0.85, 3.9, -2.6},  // Bass & 808 / Round_Bass
    {"Wide Pluck Bass", 8, 91, 0.015, 0.33, -3.9, 0.5, 2861, 0.74, 0.6, -6.7},  // Bass & 808 / Wood_Mallet
    {"Wide Saw Bass", 3, 83, 0.034, 0.34, -3.5, 0.57, 2728, 0.24, 2.2, -2.4},  // Bass & 808 / Analog_Lead
    {"Wide Sine 808", 4, 87, 0.033, 0.55, -2.4, 0.39, 298, 1.28, -0, -0.6},  // Bass & 808 / Round_Bass
    {"Brittle Bell", 14, 84, 0.108, 0.53, -4, 1.03, 6054, 0.27, -1.7, -2.6},  // Bells & Plucks / Crystal_Bell
    {"Brittle Chime", 11, 86, 0.112, 0.3, -5.3, 0.46, 11785, 0.54, -3.5, -3.8},  // Bells & Plucks / Metal_Perc
    {"Brittle Mallet", 8, 91, 0.058, 0.91, -2.6, 0.25, 13518, 0.62, -0.9, -2.3},  // Bells & Plucks / Wood_Mallet
    {"Brittle Piano Pluck", 1, 85, 0.028, 1.1, -2.7, 0.9, 4754, 0.37, -3.3, -0.8},  // Bells & Plucks / Felt_Piano
    {"Brittle Tine Pluck", 18, 89, 0.115, 1.05, -5.9, 0.83, 5886, 1.24, -3.1, -0.9},  // Bells & Plucks / Velvet_EP
    {"Celestial Bell", 14, 84, 0.03, 0.57, -4.8, 0.77, 13719, 0.22, -0.7, -0.9},  // Bells & Plucks / Crystal_Bell
    {"Celestial Chime", 11, 86, 0.138, 0.55, -2.6, 0.58, 10556, 0.52, -0.8, -5.9},  // Bells & Plucks / Metal_Perc
    {"Celestial Mallet", 8, 91, 0.036, 0.84, -3.1, 1.36, 2116, 1.05, -3.5, -3.3},  // Bells & Plucks / Wood_Mallet
    {"Celestial Piano Pluck", 1, 85, 0.156, 0.62, -3.6, 1.39, 13652, 0.49, -3.1, -4.9},  // Bells & Plucks / Felt_Piano
    {"Celestial Tine Pluck", 18, 89, 0.008, 0.74, -3, 0.39, 7064, 1.27, -1.3, -1.5},  // Bells & Plucks / Velvet_EP
    {"Crystal Bell", 14, 84, 0.091, 0.71, -3.3, 0.55, 4113, 0.39, -1.5, -1.1},  // Bells & Plucks / Crystal_Bell
    {"Crystal Chime", 11, 86, 0.031, 0.57, -5, 0.92, 5426, 1.3, -1.4, -4},  // Bells & Plucks / Metal_Perc
    {"Crystal Mallet", 8, 91, 0.147, 0.3, -4.1, 0.3, 3879, 0.74, -2.5, -0.7},  // Bells & Plucks / Wood_Mallet
    {"Crystal Piano Pluck", 1, 85, 0.101, 0.23, -5.1, 0.88, 8839, 1.04, 0.1, -2.5},  // Bells & Plucks / Felt_Piano
    {"Crystal Tine Pluck", 18, 89, 0.063, 0.75, -1.7, 0.51, 3251, 1.11, 1.7, -0.6},  // Bells & Plucks / Velvet_EP
    {"Frosted Bell", 14, 84, 0.048, 0.81, -3.8, 1.1, 9882, 0.99, 3.9, -3.2},  // Bells & Plucks / Crystal_Bell
    {"Frosted Chime", 11, 86, 0.071, 0.78, -5.6, 0.51, 10294, 1.14, 3.2, -2},  // Bells & Plucks / Metal_Perc
    {"Frosted Mallet", 8, 91, 0.057, 0.47, -2.2, 0.94, 13866, 0.22, 1.6, -2.2},  // Bells & Plucks / Wood_Mallet
    {"Frosted Piano Pluck", 1, 85, 0.055, 0.77, -2.6, 1.06, 1514, 0.78, -1, -6.2},  // Bells & Plucks / Felt_Piano
    {"Frosted Tine Pluck", 18, 89, 0.133, 0.39, -2.4, 1.04, 5260, 0.47, 2.6, -5.4},  // Bells & Plucks / Velvet_EP
    {"Metal Bell", 14, 84, 0.058, 0.43, -4.9, 0.54, 9825, 0.39, 3.1, -6.6},  // Bells & Plucks / Crystal_Bell
    {"Metal Chime", 11, 86, 0.141, 1.06, -1.1, 0.76, 5582, 1.06, 3.5, -0.3},  // Bells & Plucks / Metal_Perc
    {"Metal Mallet", 8, 91, 0.053, 0.38, -3, 1.17, 8530, 0.91, 0.8, -1.3},  // Bells & Plucks / Wood_Mallet
    {"Metal Piano Pluck", 1, 85, 0.112, 0.93, -3.1, 1.1, 11404, 0.47, -4, -3.5},  // Bells & Plucks / Felt_Piano
    {"Metal Tine Pluck", 18, 89, 0.139, 0.63, -4, 0.56, 13430, 0.3, -3.6, -1.7},  // Bells & Plucks / Velvet_EP
    {"Round Bell", 14, 84, 0.115, 0.76, -2.8, 0.68, 12478, 0.2, -0.4, -6.4},  // Bells & Plucks / Crystal_Bell
    {"Round Chime", 11, 86, 0.033, 0.78, -1.7, 0.82, 10118, 1.25, -0.8, -2.1},  // Bells & Plucks / Metal_Perc
    {"Round Mallet", 8, 91, 0.085, 0.69, -1.6, 1.18, 13507, 0.29, 2.3, -5.8},  // Bells & Plucks / Wood_Mallet
    {"Round Piano Pluck", 1, 85, 0.045, 0.27, -5.8, 0.84, 2626, 0.53, 3.1, -0.1},  // Bells & Plucks / Felt_Piano
    {"Round Tine Pluck", 18, 89, 0.156, 0.21, -2.8, 0.99, 4873, 0.6, -1.1, -6.3},  // Bells & Plucks / Velvet_EP
    {"Shimmer Bell", 14, 84, 0.048, 0.42, -3.3, 0.58, 8322, 0.49, 3.1, -2.1},  // Bells & Plucks / Crystal_Bell
    {"Shimmer Chime", 11, 86, 0.018, 0.64, -4.6, 0.48, 11711, 0.89, 1.6, -4.5},  // Bells & Plucks / Metal_Perc
    {"Shimmer Mallet", 8, 91, 0.113, 0.79, -1.8, 0.64, 5010, 0.84, -1.4, -6},  // Bells & Plucks / Wood_Mallet
    {"Shimmer Piano Pluck", 1, 85, 0.094, 0.52, -1.1, 0.39, 1920, 0.59, -2.3, -5},  // Bells & Plucks / Felt_Piano
    {"Shimmer Tine Pluck", 18, 89, 0.086, 1.09, -1.8, 1.26, 7404, 0.77, -2.2, -3.8},  // Bells & Plucks / Velvet_EP
    {"Spark Bell", 14, 84, 0.133, 0.49, -3.8, 0.69, 10901, 0.53, -3.3, -1.1},  // Bells & Plucks / Crystal_Bell
    {"Spark Chime", 11, 86, 0.056, 0.86, -5.6, 0.2, 5096, 0.33, -0.6, -0.5},  // Bells & Plucks / Metal_Perc
    {"Spark Mallet", 8, 91, 0.137, 0.46, -5.8, 0.74, 10862, 0.45, 3.3, -5.6},  // Bells & Plucks / Wood_Mallet
    {"Spark Piano Pluck", 1, 85, 0.133, 0.98, -3.8, 1.38, 6756, 1.03, 2, -4.6},  // Bells & Plucks / Felt_Piano
    {"Spark Tine Pluck", 18, 89, 0.01, 0.74, -2.6, 0.58, 10309, 1.13, 0.4, -2.8},  // Bells & Plucks / Velvet_EP
    {"Tiny Bell", 14, 84, 0.03, 0.25, -5.4, 0.51, 13285, 0.97, -0.7, -5.4},  // Bells & Plucks / Crystal_Bell
    {"Tiny Chime", 11, 86, 0.072, 0.65, -1.7, 0.19, 12344, 0.87, 1.9, -2},  // Bells & Plucks / Metal_Perc
    {"Tiny Mallet", 8, 91, 0.03, 0.9, -2.3, 1.34, 10027, 1.11, 0.9, -5.8},  // Bells & Plucks / Wood_Mallet
    {"Tiny Piano Pluck", 1, 85, 0.076, 0.72, -5.4, 0.44, 5857, 0.54, 1.7, -0.2},  // Bells & Plucks / Felt_Piano
    {"Tiny Tine Pluck", 18, 89, 0.044, 0.39, -1.8, 0.22, 10654, 1.14, -2.6, -0.8},  // Bells & Plucks / Velvet_EP
    {"Wood Bell", 14, 84, 0.01, 0.38, -3.2, 1.35, 2677, 0.16, -0.9, -2.1},  // Bells & Plucks / Crystal_Bell
    {"Wood Chime", 11, 86, 0.044, 0.2, -3.3, 0.42, 10797, 0.45, 2.8, -5.4},  // Bells & Plucks / Metal_Perc
    {"Wood Mallet", 8, 91, 0.119, 1.09, -1.5, 0.19, 2798, 0.82, 2.3, -0.1},  // Bells & Plucks / Wood_Mallet
    {"Wood Piano Pluck", 1, 85, 0.007, 0.77, -5, 1.25, 7205, 0.85, -1.1, -6.3},  // Bells & Plucks / Felt_Piano
    {"Wood Tine Pluck", 18, 89, 0.112, 0.61, -4, 0.23, 8794, 0.7, 1.4, -2.8},  // Bells & Plucks / Velvet_EP
    {"Dusk Grand Piano", 1, 85, 0.065, 0.27, -5.8, 0.67, 8576, 0.98, 0.1, -1.7},  // Keys & Electric Pianos / Felt_Piano
    {"Dusk Mallet Key", 8, 91, 0.081, 0.28, -2.9, 1.3, 5869, 0.5, 3.6, -5.5},  // Keys & Electric Pianos / Wood_Mallet
    {"Dusk Rhodes Chord", 18, 89, 0.103, 0.68, -3.8, 0.46, 9016, 0.18, -0.7, -3.8},  // Keys & Electric Pianos / Velvet_EP
    {"Dusk Soft Key Pad", 2, 90, 0.025, 0.89, -2.1, 1.32, 3514, 0.63, 3.6, -4.4},  // Keys & Electric Pianos / Warm_Pad
    {"Dusk Tine Bell", 14, 84, 0.096, 0.64, -3.3, 1.2, 10432, 0.83, 3, -6.9},  // Keys & Electric Pianos / Crystal_Bell
    {"Dusty Grand Piano", 1, 85, 0.151, 0.78, -5.7, 1.15, 4426, 1.14, -3.9, -2.4},  // Keys & Electric Pianos / Felt_Piano
    {"Dusty Mallet Key", 8, 91, 0.134, 0.32, -3, 0.33, 10427, 0.85, -0.4, -2.4},  // Keys & Electric Pianos / Wood_Mallet
    {"Dusty Rhodes Chord", 18, 89, 0.106, 0.76, -5.2, 0.22, 5452, 0.54, -1.9, -2.9},  // Keys & Electric Pianos / Velvet_EP
    {"Dusty Soft Key Pad", 2, 90, 0.138, 0.62, -2.3, 0.7, 10647, 0.24, -1.1, -2.1},  // Keys & Electric Pianos / Warm_Pad
    {"Dusty Tine Bell", 14, 84, 0.065, 0.86, -5.7, 1.33, 8123, 0.76, -1.5, -4.4},  // Keys & Electric Pianos / Crystal_Bell
    {"Felt Grand Piano", 1, 85, 0.082, 1.01, -2.2, 1.09, 4544, 0.88, 1.8, -4.9},  // Keys & Electric Pianos / Felt_Piano
    {"Felt Mallet Key", 8, 91, 0.062, 0.63, -1.9, 0.5, 9674, 1.26, -2.9, -1.1},  // Keys & Electric Pianos / Wood_Mallet
    {"Felt Rhodes Chord", 18, 89, 0.036, 1.04, -4.8, 0.78, 6350, 1.29, 2.4, -6.2},  // Keys & Electric Pianos / Velvet_EP
    {"Felt Soft Key Pad", 2, 90, 0.09, 0.83, -3, 1.19, 6090, 1.05, 0.1, -3.3},  // Keys & Electric Pianos / Warm_Pad
    {"Felt Tine Bell", 14, 84, 0.111, 0.71, -5.3, 0.87, 7162, 0.51, 0.3, -3.2},  // Keys & Electric Pianos / Crystal_Bell
    {"Lush Grand Piano", 1, 85, 0.099, 0.24, -1.1, 0.97, 9131, 0.66, 1.1, -0.4},  // Keys & Electric Pianos / Felt_Piano
    {"Lush Mallet Key", 8, 91, 0.137, 0.41, -2.5, 1.27, 4126, 0.87, 1.8, -6.2},  // Keys & Electric Pianos / Wood_Mallet
    {"Lush Rhodes Chord", 18, 89, 0.087, 0.47, -3, 0.29, 2460, 1.06, 0.7, -6.1},  // Keys & Electric Pianos / Velvet_EP
    {"Lush Soft Key Pad", 2, 90, 0.123, 0.97, -1.4, 0.37, 5221, 0.54, -0.3, -3},  // Keys & Electric Pianos / Warm_Pad
    {"Lush Tine Bell", 14, 84, 0.085, 1.03, -1.9, 0.7, 10657, 0.29, -2.4, -3.2},  // Keys & Electric Pianos / Crystal_Bell
    {"Mellow Grand Piano", 1, 85, 0.065, 0.91, -5.4, 0.47, 6255, 0.51, 1.1, -2.2},  // Keys & Electric Pianos / Felt_Piano
    {"Mellow Mallet Key", 8, 91, 0.045, 0.3, -4.8, 0.41, 5059, 0.76, 1.2, -4.3},  // Keys & Electric Pianos / Wood_Mallet
    {"Mellow Rhodes Chord", 18, 89, 0.054, 0.5, -1.5, 0.98, 10659, 0.82, -2.1, -6.2},  // Keys & Electric Pianos / Velvet_EP
    {"Mellow Soft Key Pad", 2, 90, 0.113, 0.62, -3.5, 1.02, 2627, 1.3, -0.7, -6.2},  // Keys & Electric Pianos / Warm_Pad
    {"Mellow Tine Bell", 14, 84, 0.114, 1.09, -3.5, 0.82, 3298, 0.31, -1.2, -6.4},  // Keys & Electric Pianos / Crystal_Bell
    {"Muted Grand Piano", 1, 85, 0.045, 0.48, -2.5, 0.61, 3558, 0.17, -0, -4.7},  // Keys & Electric Pianos / Felt_Piano
    {"Muted Mallet Key", 8, 91, 0.133, 1.06, -2.6, 0.81, 6076, 0.42, -2, -2.7},  // Keys & Electric Pianos / Wood_Mallet
    {"Muted Rhodes Chord", 18, 89, 0.019, 0.36, -1, 0.99, 7231, 0.19, 1.2, -5.5},  // Keys & Electric Pianos / Velvet_EP
    {"Muted Soft Key Pad", 2, 90, 0.006, 0.49, -2.5, 0.89, 4965, 0.42, 0.5, -4.7},  // Keys & Electric Pianos / Warm_Pad
    {"Muted Tine Bell", 14, 84, 0.027, 1.09, -2.7, 0.69, 3778, 0.22, 3.2, -0.2},  // Keys & Electric Pianos / Crystal_Bell
    {"Soft Grand Piano", 1, 85, 0.144, 1, -2.6, 1.24, 7059, 1.09, 0.3, -4.6},  // Keys & Electric Pianos / Felt_Piano
    {"Soft Mallet Key", 8, 91, 0.074, 0.99, -3, 1.11, 7837, 1.29, -0.6, -6.1},  // Keys & Electric Pianos / Wood_Mallet
    {"Soft Rhodes Chord", 18, 89, 0.043, 1.07, -1.3, 1.35, 4740, 0.45, 0, -1.1},  // Keys & Electric Pianos / Velvet_EP
    {"Soft Soft Key Pad", 2, 90, 0.044, 0.51, -1.3, 0.56, 9778, 1.09, 3.2, -5},  // Keys & Electric Pianos / Warm_Pad
    {"Soft Tine Bell", 14, 84, 0.062, 0.32, -3.4, 0.7, 4132, 1.18, 3.1, -3},  // Keys & Electric Pianos / Crystal_Bell
    {"Tape Grand Piano", 1, 85, 0.056, 0.26, -4.5, 0.48, 6516, 1.14, 2, -0.3},  // Keys & Electric Pianos / Felt_Piano
    {"Tape Mallet Key", 8, 91, 0.11, 0.7, -1.5, 0.4, 10241, 0.35, 3.9, -3.5},  // Keys & Electric Pianos / Wood_Mallet
    {"Tape Rhodes Chord", 18, 89, 0.137, 0.49, -4.2, 0.24, 8641, 0.51, -0, -3.3},  // Keys & Electric Pianos / Velvet_EP
    {"Tape Soft Key Pad", 2, 90, 0.101, 1.01, -1.7, 0.46, 3262, 0.26, -1.3, -3.4},  // Keys & Electric Pianos / Warm_Pad
    {"Tape Tine Bell", 14, 84, 0.059, 0.56, -3.9, 0.67, 10587, 0.76, -1.5, -6.7},  // Keys & Electric Pianos / Crystal_Bell
    {"Vintage Grand Piano", 1, 85, 0.038, 0.34, -4.9, 0.6, 6696, 0.24, 1, -2.7},  // Keys & Electric Pianos / Felt_Piano
    {"Vintage Mallet Key", 8, 91, 0.057, 0.26, -2.7, 1.15, 8269, 1.1, -0.4, -0.1},  // Keys & Electric Pianos / Wood_Mallet
    {"Vintage Rhodes Chord", 18, 89, 0.134, 0.33, -4.1, 0.92, 10407, 0.83, 3.2, -5.4},  // Keys & Electric Pianos / Velvet_EP
    {"Vintage Soft Key Pad", 2, 90, 0.016, 0.66, -1.4, 1.18, 7119, 1.05, -1, -3.4},  // Keys & Electric Pianos / Warm_Pad
    {"Vintage Tine Bell", 14, 84, 0.047, 0.78, -2.2, 0.45, 9051, 0.32, 1.8, -3.3},  // Keys & Electric Pianos / Crystal_Bell
    {"Warm Grand Piano", 1, 85, 0.091, 1.02, -1.5, 1.05, 6689, 0.19, -1.6, -0.5},  // Keys & Electric Pianos / Felt_Piano
    {"Warm Mallet Key", 8, 91, 0.147, 0.86, -2.9, 0.81, 7341, 1.12, 1.1, -4},  // Keys & Electric Pianos / Wood_Mallet
    {"Warm Rhodes Chord", 18, 89, 0.128, 0.36, -1, 0.89, 2251, 0.42, 3.4, -3.7},  // Keys & Electric Pianos / Velvet_EP
    {"Warm Soft Key Pad", 2, 90, 0.056, 0.26, -2.9, 1.14, 3330, 0.38, -0, -1.5},  // Keys & Electric Pianos / Warm_Pad
    {"Warm Tine Bell", 14, 84, 0.013, 0.44, -6, 1.4, 4348, 0.78, -2.2, -2.6},  // Keys & Electric Pianos / Crystal_Bell
    {"Analog Choir Lead", 13, 82, 0.078, 0.36, -3.2, 0.28, 2688, 0.85, 1.6, -0.1},  // Leads & Synths / Air_Choir
    {"Analog Glass Lead", 14, 84, 0.12, 1.08, -4.8, 1.11, 5611, 1.06, -2.7, -2.3},  // Leads & Synths / Crystal_Bell
    {"Analog Pulse Lead", 2, 90, 0.003, 0.26, -4.4, 1.31, 789, 1.08, -3.1, -6.4},  // Leads & Synths / Warm_Pad
    {"Analog Saw Lead", 3, 83, 0.006, 0.56, -1.5, 1.32, 8323, 1.3, 0, -3.3},  // Leads & Synths / Analog_Lead
    {"Analog String Lead", 6, 88, 0.064, 0.21, -4.6, 1.34, 3041, 1.09, -0.9, -6.6},  // Leads & Synths / Soft_Strings
    {"Bright Choir Lead", 13, 82, 0.06, 0.95, -5.4, 1.31, 8925, 1.2, -3.3, -1.9},  // Leads & Synths / Air_Choir
    {"Bright Glass Lead", 14, 84, 0.09, 0.58, -4.6, 1.18, 2532, 0.66, -3.1, -4},  // Leads & Synths / Crystal_Bell
    {"Bright Pulse Lead", 2, 90, 0.077, 0.63, -5.8, 0.76, 2002, 0.29, 0.2, -4.8},  // Leads & Synths / Warm_Pad
    {"Bright Saw Lead", 3, 83, 0.099, 0.55, -2.8, 0.7, 1792, 0.98, 3.2, -0.7},  // Leads & Synths / Analog_Lead
    {"Bright String Lead", 6, 88, 0.008, 0.97, -1.2, 0.83, 6317, 1.3, 3.3, -1.1},  // Leads & Synths / Soft_Strings
    {"Cutting Choir Lead", 13, 82, 0.086, 1.07, -1.4, 0.72, 9507, 0.69, 0.5, -2.9},  // Leads & Synths / Air_Choir
    {"Cutting Glass Lead", 14, 84, 0.129, 0.97, -3.7, 0.19, 1131, 1.33, -3.2, -5.4},  // Leads & Synths / Crystal_Bell
    {"Cutting Pulse Lead", 2, 90, 0.149, 0.59, -2.5, 0.38, 6678, 0.74, -1.1, -5},  // Leads & Synths / Warm_Pad
    {"Cutting Saw Lead", 3, 83, 0.009, 0.88, -2.6, 0.46, 7255, 0.87, 2, -0},  // Leads & Synths / Analog_Lead
    {"Cutting String Lead", 6, 88, 0.042, 0.31, -2.4, 1.16, 2259, 1.3, 1.3, -6.7},  // Leads & Synths / Soft_Strings
    {"Detuned Choir Lead", 13, 82, 0.158, 1.1, -4.4, 1.06, 3161, 0.75, -0.6, -6.7},  // Leads & Synths / Air_Choir
    {"Detuned Glass Lead", 14, 84, 0.048, 0.98, -2.8, 0.21, 2827, 1.13, -3.8, -6.1},  // Leads & Synths / Crystal_Bell
    {"Detuned Pulse Lead", 2, 90, 0.109, 0.28, -4.8, 0.94, 9091, 0.42, -2, -2.2},  // Leads & Synths / Warm_Pad
    {"Detuned Saw Lead", 3, 83, 0.132, 0.99, -1.4, 1.18, 7441, 1.01, 3.3, -4.6},  // Leads & Synths / Analog_Lead
    {"Detuned String Lead", 6, 88, 0.027, 0.57, -3.5, 1.24, 1615, 0.36, 3.2, -0.7},  // Leads & Synths / Soft_Strings
    {"Dream Choir Lead", 13, 82, 0.006, 0.59, -2.6, 0.83, 7769, 1.07, -1.1, -6.1},  // Leads & Synths / Air_Choir
    {"Dream Glass Lead", 14, 84, 0.034, 0.81, -2.3, 0.33, 8025, 0.36, -3.3, -2.7},  // Leads & Synths / Crystal_Bell
    {"Dream Pulse Lead", 2, 90, 0.045, 1.06, -2.1, 1.26, 4892, 0.74, -1.6, -4},  // Leads & Synths / Warm_Pad
    {"Dream Saw Lead", 3, 83, 0.015, 0.77, -5.6, 1.02, 3313, 0.16, 3, -6.1},  // Leads & Synths / Analog_Lead
    {"Dream String Lead", 6, 88, 0.061, 0.58, -3, 0.19, 9769, 1.04, -2.5, -4},  // Leads & Synths / Soft_Strings
    {"Floating Choir Lead", 13, 82, 0.071, 0.39, -2.8, 0.76, 9961, 0.57, -2.4, -1},  // Leads & Synths / Air_Choir
    {"Floating Glass Lead", 14, 84, 0.121, 1.06, -2.8, 1.22, 2511, 0.89, -3.9, -1.4},  // Leads & Synths / Crystal_Bell
    {"Floating Pulse Lead", 2, 90, 0.061, 0.29, -4, 1.01, 7882, 1, 2.1, -3.9},  // Leads & Synths / Warm_Pad
    {"Floating Saw Lead", 3, 83, 0.077, 0.46, -2.3, 1.33, 3674, 1.1, 1.9, -2.2},  // Leads & Synths / Analog_Lead
    {"Floating String Lead", 6, 88, 0.08, 0.36, -3.6, 0.4, 1044, 0.36, 2, -6.6},  // Leads & Synths / Soft_Strings
    {"Mono Choir Lead", 13, 82, 0.098, 0.5, -1.9, 1.23, 4483, 0.47, -1.1, -2.8},  // Leads & Synths / Air_Choir
    {"Mono Glass Lead", 14, 84, 0.146, 0.37, -4.4, 0.71, 6149, 0.25, -2.5, -1.7},  // Leads & Synths / Crystal_Bell
    {"Mono Pulse Lead", 2, 90, 0.054, 0.66, -1.8, 0.56, 619, 0.32, -0.5, -5.5},  // Leads & Synths / Warm_Pad
    {"Mono Saw Lead", 3, 83, 0.067, 0.44, -3.9, 0.58, 8045, 0.56, -0.1, -3.3},  // Leads & Synths / Analog_Lead
    {"Mono String Lead", 6, 88, 0.01, 0.47, -2.2, 0.84, 3476, 0.42, -2.5, -4.1},  // Leads & Synths / Soft_Strings
    {"Soft Choir Lead", 13, 82, 0.155, 0.82, -5.9, 0.2, 3632, 0.55, -1, -4.5},  // Leads & Synths / Air_Choir
    {"Soft Glass Lead", 14, 84, 0.025, 0.29, -3.5, 1.21, 1370, 1.32, 0.9, -1.7},  // Leads & Synths / Crystal_Bell
    {"Soft Pulse Lead", 2, 90, 0.033, 1.04, -4.3, 1.28, 3162, 0.94, -1.1, -1.9},  // Leads & Synths / Warm_Pad
    {"Soft Saw Lead", 3, 83, 0.048, 0.41, -1.5, 0.24, 7497, 0.73, 0.1, -6.4},  // Leads & Synths / Analog_Lead
    {"Soft String Lead", 6, 88, 0.122, 0.73, -4.1, 0.53, 5708, 1.1, -1.9, -0.7},  // Leads & Synths / Soft_Strings
    {"Vocal Choir Lead", 13, 82, 0.062, 0.39, -2.6, 1.33, 7328, 1.29, 3.6, -6.2},  // Leads & Synths / Air_Choir
    {"Vocal Glass Lead", 14, 84, 0.137, 1.08, -1.3, 1.37, 3712, 1.29, 3.7, -0.9},  // Leads & Synths / Crystal_Bell
    {"Vocal Pulse Lead", 2, 90, 0.11, 0.85, -5.2, 1.26, 8538, 1.34, 1.4, -6.7},  // Leads & Synths / Warm_Pad
    {"Vocal Saw Lead", 3, 83, 0.033, 1.01, -3.7, 0.67, 4142, 0.85, -1.7, -2.7},  // Leads & Synths / Analog_Lead
    {"Vocal String Lead", 6, 88, 0.12, 0.49, -4.9, 1.01, 4896, 0.99, 1.5, -1.8},  // Leads & Synths / Soft_Strings
    {"Wide Choir Lead", 13, 82, 0.003, 0.92, -1, 0.6, 3822, 1.03, 2.5, -2.8},  // Leads & Synths / Air_Choir
    {"Wide Glass Lead", 14, 84, 0.029, 1.06, -4.2, 0.31, 4047, 0.69, 3.4, -2.7},  // Leads & Synths / Crystal_Bell
    {"Wide Pulse Lead", 2, 90, 0.057, 0.39, -1.6, 1.3, 9993, 0.95, 2.8, -6.8},  // Leads & Synths / Warm_Pad
    {"Wide Saw Lead", 3, 83, 0.019, 0.49, -1.4, 0.86, 4167, 0.41, -2.4, -3},  // Leads & Synths / Analog_Lead
    {"Wide String Lead", 6, 88, 0.152, 0.39, -2.2, 0.3, 7511, 0.78, 3.3, -3.9},  // Leads & Synths / Soft_Strings
    {"Ambient Analog Wash", 3, 83, 0.132, 1.68, -4.3, 2.29, 6315, 0.85, 1.3, -1.8},  // Pads & Atmospheres / Analog_Lead
    {"Ambient Choir Cloud", 13, 82, 0.493, 0.82, -6.7, 1.86, 1263, 0.56, -2.5, -2.2},  // Pads & Atmospheres / Air_Choir
    {"Ambient Glass Shimmer", 14, 84, 0.231, 0.8, -4.8, 2.55, 4244, 0.95, 3.6, -0.7},  // Pads & Atmospheres / Crystal_Bell
    {"Ambient String Bloom", 6, 88, 0.097, 0.98, -3.7, 1.15, 4802, 1.19, -2.6, -4.9},  // Pads & Atmospheres / Soft_Strings
    {"Ambient Synth Pad", 2, 90, 0.516, 1.69, -1.9, 0.68, 1855, 0.74, 3.6, -2.5},  // Pads & Atmospheres / Warm_Pad
    {"Blue Analog Wash", 3, 83, 0.497, 0.9, -6.6, 2.25, 4988, 0.52, 3.4, -3.3},  // Pads & Atmospheres / Analog_Lead
    {"Blue Choir Cloud", 13, 82, 0.322, 0.41, -4.1, 1.71, 2998, 0.78, -2.2, -6.4},  // Pads & Atmospheres / Air_Choir
    {"Blue Glass Shimmer", 14, 84, 0.491, 0.88, -4.6, 1.3, 6900, 1.32, 3.2, -3.3},  // Pads & Atmospheres / Crystal_Bell
    {"Blue String Bloom", 6, 88, 0.404, 1.65, -7.7, 2.15, 3672, 1.2, -0.6, -4.9},  // Pads & Atmospheres / Soft_Strings
    {"Blue Synth Pad", 2, 90, 0.277, 0.75, -4.7, 0.77, 6623, 0.31, 3.7, -3},  // Pads & Atmospheres / Warm_Pad
    {"Cloud Analog Wash", 3, 83, 0.116, 0.61, -6.3, 0.67, 3493, 0.98, 0.5, -2.9},  // Pads & Atmospheres / Analog_Lead
    {"Cloud Choir Cloud", 13, 82, 0.342, 1.56, -5.7, 0.68, 7400, 0.85, 3.1, -0.3},  // Pads & Atmospheres / Air_Choir
    {"Cloud Glass Shimmer", 14, 84, 0.11, 0.69, -2.4, 2.13, 1577, 0.46, 3.2, -5.4},  // Pads & Atmospheres / Crystal_Bell
    {"Cloud String Bloom", 6, 88, 0.147, 1.63, -3.2, 0.99, 2385, 0.82, 3.7, -5.2},  // Pads & Atmospheres / Soft_Strings
    {"Cloud Synth Pad", 2, 90, 0.348, 1.25, -5.5, 2.73, 875, 0.52, 2.4, -5.1},  // Pads & Atmospheres / Warm_Pad
    {"Distant Analog Wash", 3, 83, 0.554, 1.74, -2.2, 0.72, 1627, 0.26, -0.1, -1.2},  // Pads & Atmospheres / Analog_Lead
    {"Distant Choir Cloud", 13, 82, 0.304, 1.26, -7.1, 0.68, 2746, 1.09, -1.6, -6.4},  // Pads & Atmospheres / Air_Choir
    {"Distant Glass Shimmer", 14, 84, 0.072, 0.57, -3.3, 0.84, 4163, 0.68, -2.6, -2.8},  // Pads & Atmospheres / Crystal_Bell
    {"Distant String Bloom", 6, 88, 0.275, 1.45, -7.2, 0.96, 5551, 0.87, 0.8, -1.5},  // Pads & Atmospheres / Soft_Strings
    {"Distant Synth Pad", 2, 90, 0.156, 0.85, -3.3, 2.18, 2428, 1.25, -3.1, -5.6},  // Pads & Atmospheres / Warm_Pad
    {"Hazy Analog Wash", 3, 83, 0.084, 1.64, -3.1, 1.28, 1706, 0.39, -1.8, -5.4},  // Pads & Atmospheres / Analog_Lead
    {"Hazy Choir Cloud", 13, 82, 0.095, 1.41, -5.5, 0.94, 828, 1.15, 1.7, -1.8},  // Pads & Atmospheres / Air_Choir
    {"Hazy Glass Shimmer", 14, 84, 0.606, 1.26, -1.9, 0.84, 929, 0.39, -0.6, -4.6},  // Pads & Atmospheres / Crystal_Bell
    {"Hazy String Bloom", 6, 88, 0.341, 1.3, -4.5, 0.67, 2296, 0.43, -1.2, -6.1},  // Pads & Atmospheres / Soft_Strings
    {"Hazy Synth Pad", 2, 90, 0.433, 1.34, -5, 1.11, 3932, 0.65, 3.5, -5.5},  // Pads & Atmospheres / Warm_Pad
    {"Slow Analog Wash", 3, 83, 0.285, 1.48, -4.6, 1.49, 7246, 0.92, -1, -2.3},  // Pads & Atmospheres / Analog_Lead
    {"Slow Choir Cloud", 13, 82, 0.383, 0.89, -3.3, 2.77, 2166, 1.32, 3.4, -2.2},  // Pads & Atmospheres / Air_Choir
    {"Slow Glass Shimmer", 14, 84, 0.61, 0.42, -6.9, 2, 3363, 1.23, -1.2, -2.1},  // Pads & Atmospheres / Crystal_Bell
    {"Slow String Bloom", 6, 88, 0.202, 0.63, -4.8, 0.88, 1445, 0.91, -2.7, -6.7},  // Pads & Atmospheres / Soft_Strings
    {"Slow Synth Pad", 2, 90, 0.27, 0.67, -3.1, 1.45, 4412, 0.77, -0.7, -2.7},  // Pads & Atmospheres / Warm_Pad
    {"Soft Focus Analog Wash", 3, 83, 0.536, 0.73, -5.6, 1.48, 6783, 0.3, 1.5, -4.5},  // Pads & Atmospheres / Analog_Lead
    {"Soft Focus Choir Cloud", 13, 82, 0.569, 0.84, -6.1, 1.73, 6023, 0.99, 1, -4.2},  // Pads & Atmospheres / Air_Choir
    {"Soft Focus Glass Shimmer", 14, 84, 0.416, 0.87, -1.6, 2.79, 2350, 0.42, -0.7, -1.8},  // Pads & Atmospheres / Crystal_Bell
    {"Soft Focus String Bloom", 6, 88, 0.09, 1.08, -6.3, 0.98, 3352, 0.86, -1.1, -6.1},  // Pads & Atmospheres / Soft_Strings
    {"Soft Focus Synth Pad", 2, 90, 0.041, 1.01, -7.3, 2.18, 6181, 0.78, -1.8, -3.2},  // Pads & Atmospheres / Warm_Pad
    {"Velour Analog Wash", 3, 83, 0.418, 0.8, -5.7, 1.89, 4889, 1.05, -2.5, -0.2},  // Pads & Atmospheres / Analog_Lead
    {"Velour Choir Cloud", 13, 82, 0.482, 1.05, -3.9, 0.79, 2803, 1.32, -4, -6.5},  // Pads & Atmospheres / Air_Choir
    {"Velour Glass Shimmer", 14, 84, 0.324, 0.92, -3.4, 2.16, 5842, 0.79, -2, -0.7},  // Pads & Atmospheres / Crystal_Bell
    {"Velour String Bloom", 6, 88, 0.545, 0.79, -2.8, 2.33, 523, 0.67, -3.9, -5.5},  // Pads & Atmospheres / Soft_Strings
    {"Velour Synth Pad", 2, 90, 0.613, 1.08, -4.6, 0.88, 1519, 0.28, -0.2, -2.5},  // Pads & Atmospheres / Warm_Pad
    {"Warm Analog Wash", 3, 83, 0.126, 0.79, -3.8, 2.23, 4497, 0.8, 0.8, -5.9},  // Pads & Atmospheres / Analog_Lead
    {"Warm Choir Cloud", 13, 82, 0.589, 1.55, -5.1, 2.59, 7278, 0.37, -2.1, -6.1},  // Pads & Atmospheres / Air_Choir
    {"Warm Glass Shimmer", 14, 84, 0.141, 0.81, -6.6, 1.74, 1680, 0.46, 1.4, -1.3},  // Pads & Atmospheres / Crystal_Bell
    {"Warm String Bloom", 6, 88, 0.248, 1.72, -5.1, 2.44, 5899, 0.44, 0.3, -3},  // Pads & Atmospheres / Soft_Strings
    {"Warm Synth Pad", 2, 90, 0.498, 1.04, -2.8, 0.77, 6928, 0.51, -0.9, -5},  // Pads & Atmospheres / Warm_Pad
    {"Weightless Analog Wash", 3, 83, 0.339, 1.47, -5.6, 1.94, 3218, 0.82, 0.4, -0.4},  // Pads & Atmospheres / Analog_Lead
    {"Weightless Choir Cloud", 13, 82, 0.437, 0.84, -7.7, 2.02, 3142, 0.86, -0.6, -5.7},  // Pads & Atmospheres / Air_Choir
    {"Weightless Glass Shimmer", 14, 84, 0.223, 0.99, -7.4, 2.75, 4734, 0.63, -3.1, -2.2},  // Pads & Atmospheres / Crystal_Bell
    {"Weightless String Bloom", 6, 88, 0.582, 1.57, -6.6, 2.15, 2284, 1.18, 2.6, -0.4},  // Pads & Atmospheres / Soft_Strings
    {"Weightless Synth Pad", 2, 90, 0.317, 0.88, -5.4, 2.67, 1540, 1.17, -3.1, -3.9},  // Pads & Atmospheres / Warm_Pad
    {"Blue Grand Chord", 1, 85, 0.121, 0.27, -5.3, 0.46, 7060, 0.15, 2.6, -5.6},  // R&B / Felt_Piano
    {"Blue Silk EP", 18, 89, 0.115, 0.57, -4.4, 0.25, 5260, 1.3, 2.8, -3.1},  // R&B / Velvet_EP
    {"Blue Slow Strings", 6, 88, 0.146, 0.36, -5.6, 1.25, 8445, 1.07, -2.6, -0},  // R&B / Soft_Strings
    {"Blue Vocal Bed", 13, 82, 0.099, 0.79, -2.3, 0.87, 4103, 0.26, -1.3, -6.5},  // R&B / Air_Choir
    {"Blue Warm Bass", 4, 87, 0.052, 0.39, -1.2, 0.8, 5787, 1.27, -0.2, -5.3},  // R&B / Round_Bass
    {"Candlelit Grand Chord", 1, 85, 0.125, 0.92, -2.8, 1.26, 8087, 1.27, -0.6, -4.1},  // R&B / Felt_Piano
    {"Candlelit Silk EP", 18, 89, 0.097, 0.71, -3.7, 0.51, 7747, 1.03, -1.2, -5},  // R&B / Velvet_EP
    {"Candlelit Slow Strings", 6, 88, 0.083, 1.07, -1.6, 1.22, 4573, 0.97, -1.9, -1.3},  // R&B / Soft_Strings
    {"Candlelit Vocal Bed", 13, 82, 0.007, 0.98, -4.1, 1.15, 4862, 0.61, -1.6, -2.3},  // R&B / Air_Choir
    {"Candlelit Warm Bass", 4, 87, 0.013, 0.58, -2, 0.4, 5993, 1.19, 0.5, -1.9},  // R&B / Round_Bass
    {"Easy Grand Chord", 1, 85, 0.062, 0.54, -5.9, 0.9, 8063, 0.65, 3.2, -6.5},  // R&B / Felt_Piano
    {"Easy Silk EP", 18, 89, 0.097, 0.8, -1.9, 0.38, 2432, 0.57, 0.6, -2.5},  // R&B / Velvet_EP
    {"Easy Slow Strings", 6, 88, 0.103, 0.75, -1.8, 1.19, 8000, 0.81, -0.9, -1},  // R&B / Soft_Strings
    {"Easy Vocal Bed", 13, 82, 0.057, 0.22, -1.6, 0.5, 7877, 0.15, -0.3, -5.3},  // R&B / Air_Choir
    {"Easy Warm Bass", 4, 87, 0.038, 0.36, -4.4, 1.14, 1654, 1.2, 3.6, -3.9},  // R&B / Round_Bass
    {"Golden Grand Chord", 1, 85, 0.147, 0.73, -4.1, 0.59, 1390, 0.59, 3.2, -4.2},  // R&B / Felt_Piano
    {"Golden Silk EP", 18, 89, 0.138, 0.4, -3.1, 0.63, 6334, 0.9, -0.6, -0.3},  // R&B / Velvet_EP
    {"Golden Slow Strings", 6, 88, 0.027, 0.78, -2, 0.6, 8028, 0.46, 3.1, -6.5},  // R&B / Soft_Strings
    {"Golden Vocal Bed", 13, 82, 0.013, 0.31, -6, 0.29, 2316, 0.53, 1.2, -5.5},  // R&B / Air_Choir
    {"Golden Warm Bass", 4, 87, 0.077, 0.64, -3.8, 0.94, 4501, 0.65, -2.6, -1.1},  // R&B / Round_Bass
    {"Honey Grand Chord", 1, 85, 0.159, 0.5, -4.1, 0.75, 6040, 0.26, 0.2, -3.5},  // R&B / Felt_Piano
    {"Honey Silk EP", 18, 89, 0.038, 0.52, -5.1, 0.97, 8559, 0.91, -3.6, -1.8},  // R&B / Velvet_EP
    {"Honey Slow Strings", 6, 88, 0.049, 1.1, -2.1, 0.41, 3288, 0.58, -3.9, -4},  // R&B / Soft_Strings
    {"Honey Vocal Bed", 13, 82, 0.114, 0.9, -4.8, 0.94, 3958, 1.26, 2, -4.5},  // R&B / Air_Choir
    {"Honey Warm Bass", 4, 87, 0.033, 0.89, -4.7, 0.82, 5411, 0.35, -0.2, -3.6},  // R&B / Round_Bass
    {"Rosewood Grand Chord", 1, 85, 0.043, 0.24, -3.4, 0.7, 8895, 0.67, -0, -0.4},  // R&B / Felt_Piano
    {"Rosewood Silk EP", 18, 89, 0.026, 0.36, -4.6, 0.82, 5638, 1.32, 0.8, -4.4},  // R&B / Velvet_EP
    {"Rosewood Slow Strings", 6, 88, 0.034, 0.49, -5.3, 0.4, 2404, 1.32, 1.1, -0.4},  // R&B / Soft_Strings
    {"Rosewood Vocal Bed", 13, 82, 0.034, 1.05, -4.4, 0.29, 8439, 1.04, -0.9, -6.4},  // R&B / Air_Choir
    {"Rosewood Warm Bass", 4, 87, 0.018, 0.46, -1.9, 1.31, 6520, 0.42, 1.4, -2.8},  // R&B / Round_Bass
    {"Satin Grand Chord", 1, 85, 0.037, 0.58, -3.2, 0.88, 2299, 0.51, 3.5, -3.2},  // R&B / Felt_Piano
    {"Satin Silk EP", 18, 89, 0.009, 0.43, -5.5, 0.8, 1462, 0.79, -1.9, -2.3},  // R&B / Velvet_EP
    {"Satin Slow Strings", 6, 88, 0.044, 1.07, -1.3, 0.8, 2514, 0.16, 3.3, -3.8},  // R&B / Soft_Strings
    {"Satin Vocal Bed", 13, 82, 0.093, 0.79, -1.8, 1.25, 4490, 0.36, -3.8, -0.2},  // R&B / Air_Choir
    {"Satin Warm Bass", 4, 87, 0.147, 1.03, -5.6, 0.61, 4634, 0.39, -3.5, -6.6},  // R&B / Round_Bass
    {"Silk Grand Chord", 1, 85, 0.149, 0.67, -4.8, 0.9, 5556, 1.03, 0.5, -3.3},  // R&B / Felt_Piano
    {"Silk Silk EP", 18, 89, 0.032, 0.7, -1.5, 1.04, 1526, 1.27, 2.2, -3.5},  // R&B / Velvet_EP
    {"Silk Slow Strings", 6, 88, 0.037, 0.57, -4.8, 0.81, 6742, 0.36, -2.4, -1.6},  // R&B / Soft_Strings
    {"Silk Vocal Bed", 13, 82, 0.125, 0.77, -2.1, 0.53, 5569, 0.6, 0.7, -1.2},  // R&B / Air_Choir
    {"Silk Warm Bass", 4, 87, 0.073, 1.05, -3.1, 0.66, 2139, 0.35, 1, -4},  // R&B / Round_Bass
    {"Slowdance Grand Chord", 1, 85, 0.037, 0.33, -5.8, 1.02, 6881, 0.73, 1.3, -6.6},  // R&B / Felt_Piano
    {"Slowdance Silk EP", 18, 89, 0.062, 0.44, -1.6, 1.04, 3084, 0.61, 3.1, -6.8},  // R&B / Velvet_EP
    {"Slowdance Slow Strings", 6, 88, 0.075, 0.54, -4.7, 0.36, 4479, 1.06, 2, -1.6},  // R&B / Soft_Strings
    {"Slowdance Vocal Bed", 13, 82, 0.111, 0.87, -5.9, 1.25, 3698, 0.9, -3.7, -0.8},  // R&B / Air_Choir
    {"Slowdance Warm Bass", 4, 87, 0.022, 0.61, -1.1, 1.02, 8788, 1.26, -2.6, -5},  // R&B / Round_Bass
    {"Sunday Grand Chord", 1, 85, 0.079, 0.74, -4.4, 0.79, 2670, 1.28, -3.1, -0.5},  // R&B / Felt_Piano
    {"Sunday Silk EP", 18, 89, 0.114, 0.67, -4.2, 0.46, 6654, 0.64, -1.7, -4.6},  // R&B / Velvet_EP
    {"Sunday Slow Strings", 6, 88, 0.064, 0.73, -5.7, 1.12, 7990, 0.38, -0.8, -5.6},  // R&B / Soft_Strings
    {"Sunday Vocal Bed", 13, 82, 0.031, 1.01, -2.3, 0.92, 8778, 0.38, -2.8, -6.3},  // R&B / Air_Choir
    {"Sunday Warm Bass", 4, 87, 0.067, 0.98, -3.1, 0.58, 8319, 0.33, 3.8, -1.4},  // R&B / Round_Bass
    {"Airy Choir Ah", 13, 82, 0.56, 0.35, -2.9, 2.19, 5843, 1.21, 2.5, -2.9},  // Strings & Choir / Air_Choir
    {"Airy Ensemble Pad", 2, 90, 0.195, 1.71, -3.9, 1.87, 1778, 0.57, 0.5, -0.6},  // Strings & Choir / Warm_Pad
    {"Airy Felt Chord", 1, 85, 0.155, 1.05, -6.4, 0.57, 5366, 1.31, 1.4, -5.2},  // Strings & Choir / Felt_Piano
    {"Airy Soft Strings", 6, 88, 0.553, 1.29, -4.1, 0.49, 7320, 0.37, -2.8, -0.5},  // Strings & Choir / Soft_Strings
    {"Airy Tine Ensemble", 18, 89, 0.47, 1.22, -7.6, 2.1, 2724, 0.71, 0.9, -0.6},  // Strings & Choir / Velvet_EP
    {"Breathy Choir Ah", 13, 82, 0.082, 1.36, -4.4, 1.47, 1886, 0.71, 0.5, -5.3},  // Strings & Choir / Air_Choir
    {"Breathy Ensemble Pad", 2, 90, 0.405, 0.73, -7.4, 1.41, 3700, 0.39, 2, -5.8},  // Strings & Choir / Warm_Pad
    {"Breathy Felt Chord", 1, 85, 0.49, 0.5, -6.1, 1.41, 3888, 0.55, 0, -5.6},  // Strings & Choir / Felt_Piano
    {"Breathy Soft Strings", 6, 88, 0.482, 0.44, -7.2, 2.33, 4055, 0.33, -1.2, -3.1},  // Strings & Choir / Soft_Strings
    {"Breathy Tine Ensemble", 18, 89, 0.534, 0.68, -3.1, 2.18, 5753, 0.77, -3.1, -6.8},  // Strings & Choir / Velvet_EP
    {"Chamber Choir Ah", 13, 82, 0.564, 1.33, -2.2, 2.03, 2307, 1.02, -3, -3.3},  // Strings & Choir / Air_Choir
    {"Chamber Ensemble Pad", 2, 90, 0.129, 1.19, -3.9, 1.86, 4711, 1.19, 1.2, -0},  // Strings & Choir / Warm_Pad
    {"Chamber Felt Chord", 1, 85, 0.081, 1.74, -4, 1.63, 3762, 0.7, -3.1, -1.1},  // Strings & Choir / Felt_Piano
    {"Chamber Soft Strings", 6, 88, 0.592, 1.39, -5.8, 2.28, 1156, 0.58, -0.9, -2.2},  // Strings & Choir / Soft_Strings
    {"Chamber Tine Ensemble", 18, 89, 0.181, 1.37, -3.5, 0.98, 7969, 0.3, -2.9, -3},  // Strings & Choir / Velvet_EP
    {"Cinematic Choir Ah", 13, 82, 0.496, 1.5, -3.7, 2.73, 5407, 0.66, -3.7, -3},  // Strings & Choir / Air_Choir
    {"Cinematic Ensemble Pad", 2, 90, 0.47, 0.52, -7.6, 0.56, 7926, 0.32, -0.3, -3},  // Strings & Choir / Warm_Pad
    {"Cinematic Felt Chord", 1, 85, 0.592, 1.37, -3.3, 2.3, 7765, 0.6, -3.1, -3.7},  // Strings & Choir / Felt_Piano
    {"Cinematic Soft Strings", 6, 88, 0.375, 1.7, -7.8, 1.62, 989, 0.95, -2.8, -2.5},  // Strings & Choir / Soft_Strings
    {"Cinematic Tine Ensemble", 18, 89, 0.602, 1.78, -4.1, 0.94, 5213, 1.16, 2.3, -3.1},  // Strings & Choir / Velvet_EP
    {"Gentle Choir Ah", 13, 82, 0.322, 1.56, -2.5, 1.82, 1459, 1.3, -2.1, -0.7},  // Strings & Choir / Air_Choir
    {"Gentle Ensemble Pad", 2, 90, 0.149, 1.1, -3.8, 2.12, 4628, 0.36, 3.4, -1.2},  // Strings & Choir / Warm_Pad
    {"Gentle Felt Chord", 1, 85, 0.566, 0.9, -4.4, 1.58, 6548, 0.49, -0.6, -6.5},  // Strings & Choir / Felt_Piano
    {"Gentle Soft Strings", 6, 88, 0.62, 1.67, -6.5, 0.78, 2944, 1.08, -0.5, -4.1},  // Strings & Choir / Soft_Strings
    {"Gentle Tine Ensemble", 18, 89, 0.051, 0.43, -6.4, 1.37, 2102, 1.13, 3.9, -2.6},  // Strings & Choir / Velvet_EP
    {"Hollow Choir Ah", 13, 82, 0.645, 1.6, -1.7, 1.67, 3264, 1.27, 3.5, -5.3},  // Strings & Choir / Air_Choir
    {"Hollow Ensemble Pad", 2, 90, 0.408, 1.4, -4, 2.34, 4426, 0.34, -2.8, -2.6},  // Strings & Choir / Warm_Pad
    {"Hollow Felt Chord", 1, 85, 0.399, 1.59, -7.8, 1.37, 7109, 0.66, 2.1, -1.6},  // Strings & Choir / Felt_Piano
    {"Hollow Soft Strings", 6, 88, 0.642, 1.37, -2.8, 2.45, 7215, 1.24, -2.2, -3.9},  // Strings & Choir / Soft_Strings
    {"Hollow Tine Ensemble", 18, 89, 0.42, 1.39, -7.4, 0.95, 4029, 0.7, 2.1, -1.6},  // Strings & Choir / Velvet_EP
    {"Human Choir Ah", 13, 82, 0.106, 1.71, -6.8, 2.6, 4062, 1.02, -2.2, -5.1},  // Strings & Choir / Air_Choir
    {"Human Ensemble Pad", 2, 90, 0.53, 1.3, -2.3, 1.83, 3092, 1.08, -2.2, -1.8},  // Strings & Choir / Warm_Pad
    {"Human Felt Chord", 1, 85, 0.189, 1.59, -4.6, 1.09, 5950, 1.13, 4, -1.2},  // Strings & Choir / Felt_Piano
    {"Human Soft Strings", 6, 88, 0.281, 0.42, -6.5, 1.74, 2617, 0.78, -0.8, -6.6},  // Strings & Choir / Soft_Strings
    {"Human Tine Ensemble", 18, 89, 0.491, 1.05, -5.5, 2.5, 3668, 0.18, 3.8, -3.7},  // Strings & Choir / Velvet_EP
    {"Legato Choir Ah", 13, 82, 0.629, 1.62, -3.4, 0.84, 2687, 0.97, 1.1, -5.4},  // Strings & Choir / Air_Choir
    {"Legato Ensemble Pad", 2, 90, 0.502, 1.46, -2.8, 2.66, 1922, 1.33, -1.6, -6.5},  // Strings & Choir / Warm_Pad
    {"Legato Felt Chord", 1, 85, 0.466, 1.23, -7.6, 2.75, 7162, 1.16, -1.2, -1},  // Strings & Choir / Felt_Piano
    {"Legato Soft Strings", 6, 88, 0.597, 1.32, -8, 2.43, 5558, 0.9, 1.5, -2.9},  // Strings & Choir / Soft_Strings
    {"Legato Tine Ensemble", 18, 89, 0.24, 0.98, -4.4, 1.06, 6543, 1.07, 2.7, -2.4},  // Strings & Choir / Velvet_EP
    {"Velvet Choir Ah", 13, 82, 0.201, 1.7, -4.3, 2.44, 3180, 1.13, -2.6, -6.8},  // Strings & Choir / Air_Choir
    {"Velvet Ensemble Pad", 2, 90, 0.385, 0.77, -5, 2.29, 1112, 0.5, -2.8, -2},  // Strings & Choir / Warm_Pad
    {"Velvet Felt Chord", 1, 85, 0.495, 1.04, -4.7, 1.48, 1476, 0.36, 1.8, -1.6},  // Strings & Choir / Felt_Piano
    {"Velvet Soft Strings", 6, 88, 0.348, 1.58, -7.1, 2.6, 4009, 0.45, -1.9, -2.4},  // Strings & Choir / Soft_Strings
    {"Velvet Tine Ensemble", 18, 89, 0.598, 0.7, -1.9, 2.24, 4387, 0.8, -3.2, -6},  // Strings & Choir / Velvet_EP
    {"Wide Choir Ah", 13, 82, 0.104, 1.13, -3.7, 2.46, 6089, 0.75, 2.8, -4.7},  // Strings & Choir / Air_Choir
    {"Wide Ensemble Pad", 2, 90, 0.091, 1.53, -7.9, 0.76, 6462, 0.38, -2, -4.7},  // Strings & Choir / Warm_Pad
    {"Wide Felt Chord", 1, 85, 0.32, 0.98, -7.5, 2.68, 7529, 0.9, 0.9, -4.7},  // Strings & Choir / Felt_Piano
    {"Wide Soft Strings", 6, 88, 0.443, 0.74, -5, 1.98, 6483, 0.49, 1.1, -2.4},  // Strings & Choir / Soft_Strings
    {"Wide Tine Ensemble", 18, 89, 0.115, 1.05, -5.3, 1.48, 4789, 0.88, 0.2, -5.6},  // Strings & Choir / Velvet_EP
    {"Dust Choir Texture", 6, 88, 0.007, 0.68, -2.5, 1.22, 833, 0.15, 0.1, -5.1},  // Textures & One Shots / Soft_Strings
    {"Dust Dust Chord", 1, 85, 0.109, 0.58, -1.3, 0.58, 11677, 0.92, -0.4, -2.8},  // Textures & One Shots / Felt_Piano
    {"Dust Hollow Bell", 14, 84, 0.107, 0.22, -2.6, 0.35, 6502, 1.15, -2.2, -4.7},  // Textures & One Shots / Crystal_Bell
    {"Dust Metal Texture", 11, 86, 0.066, 0.33, -1.8, 0.39, 6812, 0.63, -1.4, -2},  // Textures & One Shots / Metal_Perc
    {"Dust Pluck Texture", 8, 91, 0.109, 0.39, -3.9, 0.82, 7151, 0.6, 4, -0.1},  // Textures & One Shots / Wood_Mallet
    {"Ghost Choir Texture", 6, 88, 0.049, 0.49, -3.1, 0.54, 8354, 1.29, -0.9, -0.3},  // Textures & One Shots / Soft_Strings
    {"Ghost Dust Chord", 1, 85, 0.084, 1.03, -2.3, 1.24, 2559, 1.01, -2.5, -1.5},  // Textures & One Shots / Felt_Piano
    {"Ghost Hollow Bell", 14, 84, 0.13, 0.46, -2.3, 1.27, 3714, 1.11, 4, -0.5},  // Textures & One Shots / Crystal_Bell
    {"Ghost Metal Texture", 11, 86, 0.114, 0.69, -3.2, 0.38, 5276, 0.95, -1.5, -6.3},  // Textures & One Shots / Metal_Perc
    {"Ghost Pluck Texture", 8, 91, 0.133, 0.67, -5.5, 1.38, 2109, 0.79, -1.7, -3.2},  // Textures & One Shots / Wood_Mallet
    {"Glitch Choir Texture", 6, 88, 0.122, 0.41, -5.5, 0.27, 7916, 0.28, -1.7, -1.4},  // Textures & One Shots / Soft_Strings
    {"Glitch Dust Chord", 1, 85, 0.046, 0.96, -4.4, 0.19, 11232, 1.08, 3.3, -6.3},  // Textures & One Shots / Felt_Piano
    {"Glitch Hollow Bell", 14, 84, 0.042, 0.43, -5.9, 1.4, 1816, 0.69, -2.7, -5.5},  // Textures & One Shots / Crystal_Bell
    {"Glitch Metal Texture", 11, 86, 0.131, 0.94, -3.2, 0.71, 9313, 0.6, 1.1, -2.4},  // Textures & One Shots / Metal_Perc
    {"Glitch Pluck Texture", 8, 91, 0.1, 0.52, -5, 0.74, 10671, 0.71, 3.6, -4.4},  // Textures & One Shots / Wood_Mallet
    {"Granular Choir Texture", 6, 88, 0.013, 0.92, -3.5, 1.31, 8949, 1.32, 0, -6.3},  // Textures & One Shots / Soft_Strings
    {"Granular Dust Chord", 1, 85, 0.097, 0.31, -4.6, 1.11, 5823, 0.38, 1.5, -2.3},  // Textures & One Shots / Felt_Piano
    {"Granular Hollow Bell", 14, 84, 0.108, 0.82, -3.8, 1.13, 2421, 0.66, -3.9, -1.4},  // Textures & One Shots / Crystal_Bell
    {"Granular Metal Texture", 11, 86, 0.122, 1.01, -4.8, 0.49, 7578, 1.02, 2, -4.1},  // Textures & One Shots / Metal_Perc
    {"Granular Pluck Texture", 8, 91, 0.147, 1.07, -5.6, 1.31, 10410, 0.38, 2.2, -2.1},  // Textures & One Shots / Wood_Mallet
    {"Hollow Choir Texture", 6, 88, 0.152, 0.92, -3.2, 0.36, 10312, 1.04, 3.8, -3.5},  // Textures & One Shots / Soft_Strings
    {"Hollow Dust Chord", 1, 85, 0.073, 0.8, -3.7, 1.08, 2150, 0.41, 3.2, -4.8},  // Textures & One Shots / Felt_Piano
    {"Hollow Hollow Bell", 14, 84, 0.054, 1.02, -3.9, 0.32, 3493, 0.49, 2.4, -2.5},  // Textures & One Shots / Crystal_Bell
    {"Hollow Metal Texture", 11, 86, 0.006, 0.85, -3.6, 1.16, 3791, 1.07, 3.1, -5.6},  // Textures & One Shots / Metal_Perc
    {"Hollow Pluck Texture", 8, 91, 0.018, 0.8, -2.3, 1.31, 3759, 0.73, -0.2, -5.2},  // Textures & One Shots / Wood_Mallet
    {"Lo-Fi Choir Texture", 6, 88, 0.118, 1.06, -4.9, 0.37, 11627, 0.97, -0.3, -5.2},  // Textures & One Shots / Soft_Strings
    {"Lo-Fi Dust Chord", 1, 85, 0.061, 0.74, -4.7, 0.7, 5872, 0.79, -2.1, -5},  // Textures & One Shots / Felt_Piano
    {"Lo-Fi Hollow Bell", 14, 84, 0.09, 0.23, -5, 1.37, 9874, 0.84, 1.2, -3.4},  // Textures & One Shots / Crystal_Bell
    {"Lo-Fi Metal Texture", 11, 86, 0.055, 0.7, -2.5, 1.3, 9066, 0.63, 3.4, -2.5},  // Textures & One Shots / Metal_Perc
    {"Lo-Fi Pluck Texture", 8, 91, 0.124, 0.32, -3.1, 0.85, 10133, 0.39, 1.2, -3.7},  // Textures & One Shots / Wood_Mallet
    {"Noir Choir Texture", 6, 88, 0.01, 0.42, -2.1, 0.7, 511, 0.99, 1.6, -3.2},  // Textures & One Shots / Soft_Strings
    {"Noir Dust Chord", 1, 85, 0.127, 0.28, -2.4, 0.97, 9513, 1.02, 0.3, -5.6},  // Textures & One Shots / Felt_Piano
    {"Noir Hollow Bell", 14, 84, 0.158, 0.56, -3.5, 1.31, 10011, 0.92, -2, -1.8},  // Textures & One Shots / Crystal_Bell
    {"Noir Metal Texture", 11, 86, 0.113, 0.26, -4.2, 0.99, 4095, 1.11, 2.2, -2.2},  // Textures & One Shots / Metal_Perc
    {"Noir Pluck Texture", 8, 91, 0.077, 0.92, -3.3, 0.71, 4245, 0.19, 1.8, -6.5},  // Textures & One Shots / Wood_Mallet
    {"Shattered Choir Texture", 6, 88, 0.132, 0.93, -5.1, 1.14, 5958, 1.1, -2, -0.5},  // Textures & One Shots / Soft_Strings
    {"Shattered Dust Chord", 1, 85, 0.061, 0.97, -3.8, 1.29, 3102, 1.23, 0.5, -4},  // Textures & One Shots / Felt_Piano
    {"Shattered Hollow Bell", 14, 84, 0.122, 0.44, -2.3, 0.43, 3342, 0.51, -0.8, -2.8},  // Textures & One Shots / Crystal_Bell
    {"Shattered Metal Texture", 11, 86, 0.137, 0.39, -2.5, 0.44, 8078, 0.95, 1, -4.1},  // Textures & One Shots / Metal_Perc
    {"Shattered Pluck Texture", 8, 91, 0.054, 0.27, -3.8, 1.18, 5650, 1.25, -2.5, -5.3},  // Textures & One Shots / Wood_Mallet
    {"Tape Choir Texture", 6, 88, 0.013, 0.79, -3.8, 0.3, 6966, 0.61, -3.7, -6.8},  // Textures & One Shots / Soft_Strings
    {"Tape Dust Chord", 1, 85, 0.054, 0.8, -4, 1.11, 4671, 0.55, 2, -3.3},  // Textures & One Shots / Felt_Piano
    {"Tape Hollow Bell", 14, 84, 0.048, 0.96, -5.1, 0.63, 3549, 0.23, 3.2, -5},  // Textures & One Shots / Crystal_Bell
    {"Tape Metal Texture", 11, 86, 0.126, 0.58, -2.5, 1.39, 9004, 1.22, 2.7, -4.3},  // Textures & One Shots / Metal_Perc
    {"Tape Pluck Texture", 8, 91, 0.125, 0.75, -1.4, 1.13, 2484, 1.29, 2.7, -3.3},  // Textures & One Shots / Wood_Mallet
    {"Underwater Choir Texture", 6, 88, 0.158, 0.89, -5.8, 1.36, 4778, 0.62, 1.7, -4.6},  // Textures & One Shots / Soft_Strings
    {"Underwater Dust Chord", 1, 85, 0.105, 0.46, -1.8, 0.31, 8945, 0.39, -3.2, -4.9},  // Textures & One Shots / Felt_Piano
    {"Underwater Hollow Bell", 14, 84, 0.031, 0.74, -6, 0.43, 6454, 1.04, 1.2, -5},  // Textures & One Shots / Crystal_Bell
    {"Underwater Metal Texture", 11, 86, 0.14, 0.74, -5.9, 0.83, 5418, 0.6, -1.6, -4},  // Textures & One Shots / Metal_Perc
    {"Underwater Pluck Texture", 8, 91, 0.092, 0.46, -5.2, 0.65, 5975, 0.96, -1.6, -6.7},  // Textures & One Shots / Wood_Mallet
    {"Afterhours 808 Glide", 4, 87, 0.026, 0.7, -3.1, 0.53, 1825, 1.11, -0.8, -0.4},  // Trap / Round_Bass
    {"Afterhours Bell Hook", 14, 84, 0.097, 1.02, -1.5, 0.47, 4255, 0.4, -2.2, -1},  // Trap / Crystal_Bell
    {"Afterhours Night Key", 18, 89, 0.066, 0.96, -1.1, 1.26, 2060, 0.66, 0, -3.4},  // Trap / Velvet_EP
    {"Afterhours Pluck Run", 8, 91, 0.086, 1.04, -5.3, 0.71, 1908, 0.33, -3.6, -2.4},  // Trap / Wood_Mallet
    {"Afterhours Sub Pulse", 4, 87, 0.036, 0.39, -3, 0.45, 4497, 0.51, -2.3, -4.9},  // Trap / Round_Bass
    {"Chrome 808 Glide", 4, 87, 0.062, 0.37, -2.5, 0.86, 3787, 1.35, -2.8, -6.2},  // Trap / Round_Bass
    {"Chrome Bell Hook", 14, 84, 0.03, 0.52, -5.7, 0.43, 3090, 0.29, -3.5, -5.3},  // Trap / Crystal_Bell
    {"Chrome Night Key", 18, 89, 0.15, 0.77, -2.1, 1.32, 920, 0.3, 0.7, -3.8},  // Trap / Velvet_EP
    {"Chrome Pluck Run", 8, 91, 0.131, 0.23, -1.5, 1.31, 2148, 1.09, -0.1, -4.8},  // Trap / Wood_Mallet
    {"Chrome Sub Pulse", 4, 87, 0.03, 0.42, -3.6, 0.91, 1917, 1.35, -3.2, -0.2},  // Trap / Round_Bass
    {"Cold 808 Glide", 4, 87, 0.11, 0.36, -5.1, 1.08, 3352, 1.18, -0.6, -4.3},  // Trap / Round_Bass
    {"Cold Bell Hook", 14, 84, 0.058, 0.5, -3.7, 0.67, 2995, 0.88, -0.8, -2.1},  // Trap / Crystal_Bell
    {"Cold Night Key", 18, 89, 0.007, 0.69, -1.1, 0.68, 3394, 1.17, -3, -3},  // Trap / Velvet_EP
    {"Cold Pluck Run", 8, 91, 0.054, 0.37, -3.7, 1.01, 2217, 0.65, 0.9, -6.4},  // Trap / Wood_Mallet
    {"Cold Sub Pulse", 4, 87, 0.097, 0.33, -4.9, 1.31, 4104, 0.86, -0.6, -4.6},  // Trap / Round_Bass
    {"Lunar 808 Glide", 4, 87, 0.061, 0.74, -1.9, 1.05, 1994, 1.31, 1.6, -6.3},  // Trap / Round_Bass
    {"Lunar Bell Hook", 14, 84, 0.078, 0.36, -1.6, 0.37, 1744, 1.1, -1.7, -4.6},  // Trap / Crystal_Bell
    {"Lunar Night Key", 18, 89, 0.022, 0.78, -3, 0.22, 2980, 0.91, -1.4, -4.2},  // Trap / Velvet_EP
    {"Lunar Pluck Run", 8, 91, 0.032, 0.92, -5, 0.32, 2535, 0.21, -2.7, -2.3},  // Trap / Wood_Mallet
    {"Lunar Sub Pulse", 4, 87, 0.097, 1.04, -2, 0.62, 1679, 0.47, 3.6, -6},  // Trap / Round_Bass
    {"Midnight 808 Glide", 4, 87, 0.153, 0.68, -2.5, 1.26, 4237, 0.19, 2.8, -3.2},  // Trap / Round_Bass
    {"Midnight Bell Hook", 14, 84, 0.031, 1.06, -1.7, 0.23, 3284, 0.95, -0.1, -2.4},  // Trap / Crystal_Bell
    {"Midnight Night Key", 18, 89, 0.017, 0.48, -5.2, 1.35, 1662, 0.44, 1.9, -3.4},  // Trap / Velvet_EP
    {"Midnight Pluck Run", 8, 91, 0.003, 0.82, -2.9, 0.87, 3352, 0.72, 2.7, -1.6},  // Trap / Wood_Mallet
    {"Midnight Sub Pulse", 4, 87, 0.073, 0.95, -5.6, 1.11, 4348, 0.93, 2.7, -0.9},  // Trap / Round_Bass
    {"Neon 808 Glide", 4, 87, 0.036, 0.68, -4.2, 1.17, 1742, 1.3, -3.2, -4.6},  // Trap / Round_Bass
    {"Neon Bell Hook", 14, 84, 0.045, 0.4, -2.4, 0.8, 1001, 0.86, -3.4, -6.5},  // Trap / Crystal_Bell
    {"Neon Night Key", 18, 89, 0.093, 1.03, -5.8, 1.32, 3490, 0.75, -1.8, -3.3},  // Trap / Velvet_EP
    {"Neon Pluck Run", 8, 91, 0.019, 0.92, -3.5, 1.14, 4485, 0.3, -1.9, -0.7},  // Trap / Wood_Mallet
    {"Neon Sub Pulse", 4, 87, 0.027, 1.04, -4.8, 1.19, 1484, 1.05, 0.4, -0.9},  // Trap / Round_Bass
    {"Phantom 808 Glide", 4, 87, 0.132, 0.85, -5.7, 0.63, 1112, 1.14, 0.9, -6.4},  // Trap / Round_Bass
    {"Phantom Bell Hook", 14, 84, 0.141, 0.66, -2.1, 0.49, 1399, 1.02, 0.9, -0.2},  // Trap / Crystal_Bell
    {"Phantom Night Key", 18, 89, 0.053, 1.03, -4.2, 0.2, 2858, 1.17, -1.6, -2.8},  // Trap / Velvet_EP
    {"Phantom Pluck Run", 8, 91, 0.058, 0.9, -2.9, 0.5, 4135, 0.86, 1.9, -3.3},  // Trap / Wood_Mallet
    {"Phantom Sub Pulse", 4, 87, 0.087, 1.05, -2.8, 0.95, 2384, 0.78, 1.1, -6.5},  // Trap / Round_Bass
    {"Smoke 808 Glide", 4, 87, 0.052, 0.66, -3.1, 0.53, 3989, 0.72, 1.8, -3.8},  // Trap / Round_Bass
    {"Smoke Bell Hook", 14, 84, 0.013, 0.67, -4.2, 0.79, 4148, 0.6, 1.1, -1.2},  // Trap / Crystal_Bell
    {"Smoke Night Key", 18, 89, 0.058, 0.27, -5.1, 0.3, 1890, 1.24, -2.7, -6},  // Trap / Velvet_EP
    {"Smoke Pluck Run", 8, 91, 0.029, 0.98, -4.3, 1.24, 3774, 0.65, -1.1, -4.3},  // Trap / Wood_Mallet
    {"Smoke Sub Pulse", 4, 87, 0.047, 0.96, -5.7, 1.04, 4048, 0.24, 2, -5.3},  // Trap / Round_Bass
    {"Static 808 Glide", 4, 87, 0.079, 1.04, -3.2, 1.17, 1041, 0.88, 3.7, -0.2},  // Trap / Round_Bass
    {"Static Bell Hook", 14, 84, 0.012, 1.02, -2.6, 0.63, 4243, 0.87, -1.6, -0.2},  // Trap / Crystal_Bell
    {"Static Night Key", 18, 89, 0.156, 0.35, -5.7, 0.29, 3188, 0.66, 1.4, -2.3},  // Trap / Velvet_EP
    {"Static Pluck Run", 8, 91, 0.119, 0.37, -5.8, 1.3, 2518, 0.45, -2.9, -5.3},  // Trap / Wood_Mallet
    {"Static Sub Pulse", 4, 87, 0.096, 0.51, -5.6, 0.56, 3341, 0.41, 2.2, -2.5},  // Trap / Round_Bass
    {"Velvet 808 Glide", 4, 87, 0.02, 1.04, -1.8, 1.07, 1908, 1.04, 3.8, -0.9},  // Trap / Round_Bass
    {"Velvet Bell Hook", 14, 84, 0.128, 0.32, -5, 1.04, 1109, 0.91, -2.1, -3.5},  // Trap / Crystal_Bell
    {"Velvet Night Key", 18, 89, 0.072, 0.2, -3, 0.74, 2558, 0.44, -3.2, -4},  // Trap / Velvet_EP
    {"Velvet Pluck Run", 8, 91, 0.092, 0.58, -5.9, 1.04, 3952, 0.34, -0.4, -1.5},  // Trap / Wood_Mallet
    {"Velvet Sub Pulse", 4, 87, 0.132, 0.98, -3.7, 0.26, 4169, 1.25, -3.2, -4.9},  // Trap / Round_Bass
    {"Blue Hour Choir Haze", 13, 82, 0.461, 1.3, -1.6, 0.76, 3895, 0.42, 2.4, -6},  // Trap Soul / Air_Choir
    {"Blue Hour Felt Texture", 2, 90, 0.357, 0.5, -3.4, 2.71, 3080, 0.65, 2.2, -2.5},  // Trap Soul / Warm_Pad
    {"Blue Hour Glass Lead", 14, 84, 0.495, 1.73, -2.5, 2.57, 1626, 1.09, -3.5, -1.7},  // Trap Soul / Crystal_Bell
    {"Blue Hour Heart 808", 4, 87, 0.283, 1.17, -6.6, 1.34, 3135, 0.44, -1.6, -3.6},  // Trap Soul / Round_Bass
    {"Blue Hour Soul Key", 18, 89, 0.195, 1.5, -3.8, 2.13, 773, 1.22, 1.4, -3.9},  // Trap Soul / Velvet_EP
    {"Faded Choir Haze", 13, 82, 0.433, 1.73, -5.8, 1.21, 4270, 1.08, 1.3, -4.7},  // Trap Soul / Air_Choir
    {"Faded Felt Texture", 2, 90, 0.428, 0.72, -6.8, 1.17, 3452, 0.87, 1.9, -2.5},  // Trap Soul / Warm_Pad
    {"Faded Glass Lead", 14, 84, 0.601, 0.65, -6.5, 2.01, 2925, 0.7, -3.8, -6.6},  // Trap Soul / Crystal_Bell
    {"Faded Heart 808", 4, 87, 0.123, 0.38, -7.6, 0.49, 3888, 0.23, 1.3, -3},  // Trap Soul / Round_Bass
    {"Faded Soul Key", 18, 89, 0.311, 1.61, -2, 0.87, 3313, 0.69, 3, -5.7},  // Trap Soul / Velvet_EP
    {"Heartbreak Choir Haze", 13, 82, 0.337, 0.38, -5.8, 1.87, 5478, 0.78, -2.9, -4.9},  // Trap Soul / Air_Choir
    {"Heartbreak Felt Texture", 2, 90, 0.155, 1.67, -3.6, 2.57, 2556, 0.74, -2.1, -1.1},  // Trap Soul / Warm_Pad
    {"Heartbreak Glass Lead", 14, 84, 0.628, 1.79, -7, 0.89, 3405, 0.53, -3.5, -4.4},  // Trap Soul / Crystal_Bell
    {"Heartbreak Heart 808", 4, 87, 0.298, 0.36, -7.3, 0.75, 2236, 1.07, 0.5, -2.9},  // Trap Soul / Round_Bass
    {"Heartbreak Soul Key", 18, 89, 0.131, 1.56, -7.3, 1.23, 2743, 1.24, -1.2, -4.7},  // Trap Soul / Velvet_EP
    {"Hushed Choir Haze", 13, 82, 0.355, 1.35, -5, 1.77, 3650, 0.54, -2.8, -2},  // Trap Soul / Air_Choir
    {"Hushed Felt Texture", 2, 90, 0.337, 0.56, -5.4, 0.54, 5137, 0.71, -3.7, -4.9},  // Trap Soul / Warm_Pad
    {"Hushed Glass Lead", 14, 84, 0.614, 0.36, -7.7, 2.39, 5577, 0.91, -1.1, -1.7},  // Trap Soul / Crystal_Bell
    {"Hushed Heart 808", 4, 87, 0.264, 1.41, -6.3, 2.48, 2948, 1.34, -2.9, -4.3},  // Trap Soul / Round_Bass
    {"Hushed Soul Key", 18, 89, 0.576, 0.48, -2.4, 0.95, 1843, 0.41, -0.4, -0.8},  // Trap Soul / Velvet_EP
    {"Last Call Choir Haze", 13, 82, 0.267, 0.5, -4, 0.58, 4105, 0.25, -0.1, -1},  // Trap Soul / Air_Choir
    {"Last Call Felt Texture", 2, 90, 0.592, 0.49, -4.7, 2.34, 930, 0.54, 3.1, -0.3},  // Trap Soul / Warm_Pad
    {"Last Call Glass Lead", 14, 84, 0.196, 0.38, -5, 1.93, 1874, 0.16, 0.4, -2.7},  // Trap Soul / Crystal_Bell
    {"Last Call Heart 808", 4, 87, 0.366, 1.59, -3, 1.29, 3668, 0.22, -0.9, -2.9},  // Trap Soul / Round_Bass
    {"Last Call Soul Key", 18, 89, 0.542, 1.4, -3.8, 1.85, 6482, 1.34, -3.1, -6.3},  // Trap Soul / Velvet_EP
    {"Late Text Choir Haze", 13, 82, 0.533, 1.79, -3, 2.44, 1654, 0.16, -1.3, -5.5},  // Trap Soul / Air_Choir
    {"Late Text Felt Texture", 2, 90, 0.616, 1.01, -5.1, 0.68, 2248, 0.92, -0.5, -2.4},  // Trap Soul / Warm_Pad
    {"Late Text Glass Lead", 14, 84, 0.057, 1.16, -7.4, 2.68, 2630, 1.18, 0.6, -6.6},  // Trap Soul / Crystal_Bell
    {"Late Text Heart 808", 4, 87, 0.546, 1.51, -2.2, 1.35, 5650, 0.22, 0.6, -5},  // Trap Soul / Round_Bass
    {"Late Text Soul Key", 18, 89, 0.223, 0.89, -7.5, 2.17, 2429, 0.23, 1.6, -2.1},  // Trap Soul / Velvet_EP
    {"Moonlit Choir Haze", 13, 82, 0.565, 0.82, -6.2, 0.48, 3730, 0.37, 1.3, -5.7},  // Trap Soul / Air_Choir
    {"Moonlit Felt Texture", 2, 90, 0.056, 0.91, -2.5, 2.01, 5680, 1.28, -2.3, -3.9},  // Trap Soul / Warm_Pad
    {"Moonlit Glass Lead", 14, 84, 0.32, 1.42, -7.5, 0.9, 1831, 0.41, -0.4, -6.6},  // Trap Soul / Crystal_Bell
    {"Moonlit Heart 808", 4, 87, 0.498, 1.34, -3.8, 2.33, 2050, 1.09, -1.4, -1.5},  // Trap Soul / Round_Bass
    {"Moonlit Soul Key", 18, 89, 0.52, 1.31, -4.3, 1.6, 969, 0.21, -2, -5.3},  // Trap Soul / Velvet_EP
    {"No Reply Choir Haze", 13, 82, 0.396, 1.36, -3.7, 0.54, 1007, 0.16, -0.5, -4},  // Trap Soul / Air_Choir
    {"No Reply Felt Texture", 2, 90, 0.298, 1.72, -7.5, 1.93, 5901, 1.02, 0.9, -0.9},  // Trap Soul / Warm_Pad
    {"No Reply Glass Lead", 14, 84, 0.615, 1.21, -2, 1.94, 6361, 1.09, 3.4, -5.4},  // Trap Soul / Crystal_Bell
    {"No Reply Heart 808", 4, 87, 0.154, 0.48, -3.8, 2.5, 5365, 0.62, 1.8, -1.3},  // Trap Soul / Round_Bass
    {"No Reply Soul Key", 18, 89, 0.345, 0.39, -4.9, 1.47, 875, 0.96, 2.2, -0.8},  // Trap Soul / Velvet_EP
    {"Rainfall Choir Haze", 13, 82, 0.191, 1.2, -7.1, 1.04, 5065, 0.94, 2.7, -5.5},  // Trap Soul / Air_Choir
    {"Rainfall Felt Texture", 2, 90, 0.341, 1.52, -7.7, 1.08, 2033, 0.7, 2.5, -6.5},  // Trap Soul / Warm_Pad
    {"Rainfall Glass Lead", 14, 84, 0.071, 1.36, -2.8, 2.78, 5964, 1.2, -0.6, -2},  // Trap Soul / Crystal_Bell
    {"Rainfall Heart 808", 4, 87, 0.366, 0.57, -2.6, 2.52, 3176, 0.51, 3.4, -3.6},  // Trap Soul / Round_Bass
    {"Rainfall Soul Key", 18, 89, 0.103, 1.32, -3.4, 0.63, 3659, 0.41, 1.9, -3.5},  // Trap Soul / Velvet_EP
    {"Tender Choir Haze", 13, 82, 0.299, 1.17, -2.7, 0.72, 3505, 0.84, 0.9, -5.1},  // Trap Soul / Air_Choir
    {"Tender Felt Texture", 2, 90, 0.192, 0.69, -5.3, 0.62, 6109, 0.23, 0.6, -2.6},  // Trap Soul / Warm_Pad
    {"Tender Glass Lead", 14, 84, 0.053, 0.44, -3.5, 0.91, 5159, 0.42, -2.8, -6.4},  // Trap Soul / Crystal_Bell
    {"Tender Heart 808", 4, 87, 0.5, 1.14, -7.7, 2.78, 4202, 0.82, -3.9, -6.5},  // Trap Soul / Round_Bass
    {"Tender Soul Key", 18, 89, 0.139, 1.38, -2.1, 1.39, 3384, 0.63, 2.8, -0.5},  // Trap Soul / Velvet_EP
};

inline std::vector<FactoryPreset> makeFactoryZP500() {
    std::vector<FactoryPreset> o;
    o.reserve(500);
    for (const auto& r : kZP500) {
        ToneParams t = base(r.cat, -8.f + r.vol_db);
        t.p[0] = pcm(r.group, zpEnvFromSec(r.atk), zpEnvFromSec(r.dec),
                     zpSusFromDb(r.sus_db), zpEnvFromSec(r.rel), 110.f,
                     zpCutFromHz(r.cut_hz));
        t.p[0].reso = zpResoFromDb(r.reso_db);
        t.p[0].fine = r.tune_c;
        // flt_type stays kFltLPF, flt_slope 0 (12 dB/oct) == SFZ lpf_2p.
        addP(o, r.name, catName(r.cat), r.cat, t);
    }
    return o;
}

// (end of the v1.2.6 Zen-Plus 500 block)
