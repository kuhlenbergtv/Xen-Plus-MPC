#pragma once
// Factory-library categories for Pure Zen v1.0.0.
// Indices 0–18 keep their v0.9.9 meaning so old sessions restore the
// same category slot (the label may be clearer). 19 (Guitar) is new
// and is only assigned to factory programs recategorised in this
// release. Wave group IDs are unchanged; only display names gain a
// category prefix.
#include <cstring>

namespace purezen {

inline constexpr int kNumCats = 22;
inline constexpr const char* kCatNames[kNumCats] = {
    "Init",          // 0
    "Piano",         // 1  (was Keys)
    "Synth Pad",     // 2  (was Pads)
    "Synth Lead",    // 3  (was Leads)
    "Bass",          // 4  (was Basses)
    "Brass",         // 5
    "Strings",       // 6
    "Woodwind",      // 7  (was Winds)
    "Plucks",        // 8
    "Organ",         // 9  (was Organs)
    "Synth",         // 10 (was Synths)
    "Drums/Perc",    // 11 (was Perc)
    "FX/Atmos",      // 12 (was Atmos)
    "Choir/Vox",     // 13 (was Choir)
    "Bells/Mallets", // 14 (was Bells)
    "Arp",           // 15 (was Arps)
    "LoFi",          // 16
    "SynBrass",      // 17
    "Keys/EP",       // 18 (was EPiano)
    "Guitar",        // 19 (new)
    "Acoustic",      // 20 (v1.3.4, appended: indices 0-19 keep their meaning)
    "Trap",          // 21 (v1.3.4, appended)
};

// Host-list / Program-menu browse order (not the stored index).
inline constexpr int kCatBrowseOrder[kNumCats] = {
    0,  // Init
    1,  // Piano
    18, // Keys/EP
    9,  // Organ
    3,  // Synth Lead
    2,  // Synth Pad
    10, // Synth
    4,  // Bass
    6,  // Strings
    5,  // Brass
    17, // SynBrass
    7,  // Woodwind
    19, // Guitar
    8,  // Plucks
    14, // Bells/Mallets
    13, // Choir/Vox
    11, // Drums/Perc
    15, // Arp
    16, // LoFi
    12, // FX/Atmos
    20, // Acoustic (v1.3.4: appended last so every v1.3.0 program index is unchanged)
    21, // Trap     (v1.3.4: appended last)
};

inline int catBrowseRank(int cat) {
    for (int i = 0; i < kNumCats; ++i)
        if (kCatBrowseOrder[i] == cat) return i;
    return kNumCats + cat;
}

inline const char* catName(int cat) {
    if (cat < 0 || cat >= kNumCats) return "Init";
    return kCatNames[cat];
}

// v1.2.8: runtime-only category for user-loaded samples (userwaves.h).
// Deliberately NOT part of kCatNames / kNumCats: the factory tables
// keep their exact earlier shape, and this index only ever appears
// when WAV files exist in Content/user/samples at startup.
// v1.3.4: the factory list grew to 22, so the user category index moves
// 20 -> 22 (it is defined as "one past the last factory category"; the
// value is runtime-only and never stored in factory data).
inline constexpr int kUserCat = 22;
inline constexpr const char* kUserCatName = "User Samples";

// Wave group → category. Parallel to kWaveGroupNames / kNumWaveGroups.
// IDs stay exactly as packed in bank.bin.
inline constexpr int kWaveGroupCats[] = {
    1,  // 0  Upright      Piano
    1,  // 1  Grand        Piano
    19, // 2  SteelGtr     Guitar
    6,  // 3  EnsStr       Strings
    6,  // 4  Pizzicato    Strings
    6,  // 5  Cello        Strings
    6,  // 6  Violin       Strings
    7,  // 7  Flute        Woodwind
    7,  // 8  Clarinet     Woodwind
    7,  // 9  Oboe         Woodwind
    7,  // 10 Bassoon      Woodwind
    5,  // 11 Trumpet      Brass
    5,  // 12 Horn         Brass
    5,  // 13 Trombone     Brass
    8,  // 14 Harp         Plucks
    14, // 15 Marimba      Bells/Mallets
    9,  // 16 Organ        Organ
    7,  // 17 ReedTenor    Woodwind
    14, // 18 Kalimba      Bells/Mallets
    14, // 19 Tubes        Bells/Mallets
    14, // 20 Glock        Bells/Mallets
    11, // 21 BassDrum     Drums/Perc
    11, // 22 Snare        Drums/Perc
    11, // 23 Hat          Drums/Perc
    11, // 24 Tom          Drums/Perc
    11, // 25 Cymbal       Drums/Perc
    11, // 26 Conga        Drums/Perc
    11, // 27 Timpani      Drums/Perc
    4,  // 28 Contrabass   Bass
    7,  // 29 Piccolo      Woodwind
    6,  // 30 Viola        Strings
    5,  // 31 Tuba         Brass
    14, // 32 Vibes        Bells/Mallets
    14, // 33 Xylo         Bells/Mallets
    18, // 34 Harpsi       Keys/EP
    18, // 35 FMPiano      Keys/EP
    7,  // 36 Recorder     Woodwind
    7,  // 37 Ocarina      Woodwind
    7,  // 38 Harmonica    Woodwind
    7,  // 39 Saxello      Woodwind
    14, // 40 Balafon      Bells/Mallets
    14, // 41 Chimes       Bells/Mallets
    14, // 42 Glasses      Bells/Mallets
    8,  // 43 DanTranh     Plucks
    9,  // 44 RenOrgan     Organ
    5,  // 45 MuteTpt      Brass
    6,  // 46 Spiccato     Strings
    18, // 47 Clavi        Keys/EP
    19, // 48 StrumStk     Guitar
    11, // 49 Gong         Drums/Perc
    11, // 50 KitXtra      Drums/Perc
    13, // 51 ChoirAh      Choir/Vox
    13, // 52 ChoirOo      Choir/Vox
    13, // 53 ChoirMm      Choir/Vox
    18, // 54 TineEP       Keys/EP
    14, // 55 BellAdd      Bells/Mallets
    9,  // 56 Drawbar      Organ
    17, // 57 SynBras      SynBrass
    13, // 58 VocalPad     Choir/Vox
    12, // 59 WindNs       FX/Atmos
    4,  // 60 FingerBass   Bass
    19, // 61 CleanGtr     Guitar
    19, // 62 JazzGtr      Guitar
    19, // 63 DriveGtr     Guitar
    18, // 64 TineEP2      Keys/EP
    18, // 65 ReedEP       Keys/EP
    18, // 66 FMEP         Keys/EP
    9,  // 67 WheelRock    Organ
    9,  // 68 WheelJazz    Organ
    4,  // 69 AnaBass      Bass
    4,  // 70 GrowlBass    Bass
    3,  // 71 SawLead      Synth Lead
    2,  // 72 SawPad       Synth Pad
    2,  // 73 PWMStr       Synth Pad
    13, // 74 VoxPadWT     Choir/Vox
    17, // 75 SynBras2     SynBrass
    10, // 76 AkSaw        Synth
    10, // 77 AkSquare     Synth
    13, // 78 AkVoice      Choir/Vox
    16, // 79 AkChip       LoFi
    10, // 80 AkFM         Synth
    10, // 81 AkOver       Synth
    13, // 82 ZPAirChoir   Choir/Vox   — Zen-Plus 500 bank (v1.2.6)
    3,  // 83 ZPAnaLead    Synth Lead
    14, // 84 ZPBell       Bells/Mallets
    1,  // 85 ZPFelt       Piano
    11, // 86 ZPMetal      Drums/Perc
    4,  // 87 ZPBass808    Bass
    6,  // 88 ZPStr        Strings
    18, // 89 ZPVelvet     Keys/EP
    2,  // 90 ZPPad        Synth Pad
    8,  // 91 ZPMallet     Plucks
};

// Programs whose v0.9.9 category was too broad. Audio is unchanged;
// only the category index / label moves.
inline int recategoriseProgram(const char* name, int fallback) {
    if (!name) return fallback;
    if (std::strcmp(name, "Ledger Clavi") == 0)      return 18; // Keys/EP
    if (std::strcmp(name, "Harpsichord Study") == 0) return 18; // Keys/EP
    if (std::strcmp(name, "Steel Porch") == 0)       return 19; // Guitar
    if (std::strcmp(name, "Worn Six-String") == 0)   return 19;
    if (std::strcmp(name, "Thumb And Wire") == 0)    return 19;
    if (std::strcmp(name, "Strumstick Porch") == 0)  return 19;
    return fallback;
}

} // namespace purezen
