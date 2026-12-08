#pragma once
// Original factory programs for Pure Zen. Every name is ours.
// No Roland, BOSS, or model product names.
#include "tone.h"
#include "fx.h"
#include "order_v1212.h"
#include <vector>
#include <utility>
#include <cstring>
#include <algorithm>
#include <string>

namespace purezen {

struct FactoryPreset {
    const char* name;
    const char* category;
    int cat_index;
    ToneParams tone;
};


// Enable an MFX slot and snap its 0..1 params to the effect's defaults.
inline void applyMfx(ToneParams& t, int slot, int type, bool on = true) {
    bool* sw = (slot == 1) ? &t.mfx1_sw : &t.mfx2_sw;
    int*  ty = (slot == 1) ? &t.mfx1_type : &t.mfx2_type;
    float* p = (slot == 1) ? t.mfx1_p : t.mfx2_p;
    *sw = on;
    *ty = type;
    for (int i = 0; i < 11; i++)
        p[i] = fx::MfxSlot::paramDefault(type, i);
}

// Apply one of NiNi's 54 effect presets (1-based index into kFxPresets,
// 0 = Manual). Looks up by original name. Turns the slot on, sets its
// type, copies the 0..1 values, and records the selector so the UI shows
// the preset name. The user can still tweak the P knobs afterwards.
inline int fxPresetIndex(const char* name) {
    for (int i = 0; i < fx::kNumFxPresets; ++i)
        if (std::strcmp(fx::kFxPresets[i].name, name) == 0)
            return i + 1;
    return 0;
}
inline void applyFxPreset(ToneParams& t, int slot, const char* name, bool on = true) {
    const int idx = fxPresetIndex(name);
    if (idx <= 0) return;
    const auto& pr = fx::kFxPresets[idx - 1];
    const int type = (int)pr.effect + 1;
    bool*  sw = (slot == 1) ? &t.mfx1_sw     : &t.mfx2_sw;
    int*   ty = (slot == 1) ? &t.mfx1_type   : &t.mfx2_type;
    int*   ps = (slot == 1) ? &t.mfx1_preset : &t.mfx2_preset;
    float* p  = (slot == 1) ? t.mfx1_p       : t.mfx2_p;
    *sw = on;
    *ty = type;
    *ps = idx;
    const int np = fx::MfxSlot::numParamsFor(type);
    for (int i = 0; i < 11; i++)
        p[i] = (i < np) ? pr.values[i] : fx::MfxSlot::paramDefault(type, i);
    // Vendor "Eighth Chop" Rate 0.50 maps to kDivBeats[3] = 2/3 beat.
    // 1/8 note is index 2 (0.5 beats); 0.3125 * 7.999 = 2.50 → div 2.
    if (std::strcmp(name, "Eighth Chop") == 0 && np > 1)
        p[1] = 0.3125f;
}

inline PartialParams va(int wave, float cut, float a, float d, float s, float r,
                        float level = 100, int coarse = 0) {
    PartialParams p;
    p.on = true;
    p.osc_type = kOscVA;
    p.va_wave = wave;
    p.cutoff = cut;
    p.amp_a = a; p.amp_d = d; p.amp_s = s; p.amp_r = r;
    p.amp_level = level;
    p.coarse = coarse;
    p.flt_type = kFltLPF;
    return p;
}
inline PartialParams pcm(int wave, float a, float d, float s, float r,
                         float level = 110, float cut = 900, int coarse = 0) {
    PartialParams p;
    p.on = true;
    p.osc_type = kOscPCM;
    p.pcm_wave = wave;
    p.amp_a = a; p.amp_d = d; p.amp_s = s; p.amp_r = r;
    p.amp_level = level;
    p.cutoff = cut;
    p.coarse = coarse;
    p.flt_type = kFltLPF;
    p.reso = 10;
    return p;
}

// Close the Horn group's 14-semitone gap (roots jump 48 → 62) with two
// complementary key zones. Mid-gap notes stretch about 7 st instead of 14,
// and notes far outside the sampled range stay silent.
inline void setHornZones(PartialParams& lo, PartialParams& hi) {
    hi = lo;
    lo.klo = 21; lo.khi = 54;
    hi.klo = 55; hi.khi = 84;
    hi.on = true;
}

inline ToneParams base(int cat, float vol = -8.f, float send = 24, int rev = 1) {
    ToneParams t;
    t.category = cat;
    t.volume_db = vol;
    t.rev_send = send;
    t.rev_type = rev;
    t.rev_sw = (rev > 0 && send > 0);
    t.p[0].on = true;
    return t;
}

inline void addP(std::vector<FactoryPreset>& o, const char* name, const char* cat,
                 int ci, ToneParams t) {
    t.category = ci;
    o.push_back({name, cat, ci, t});
}

inline std::vector<FactoryPreset> makeFactory() {
    std::vector<FactoryPreset> o;
    o.reserve(200);

    // 0 Init
    {
        auto t = base(0, -8.f, 16, 1);
        t.p[0] = va(kSaw, 820, 8, 250, 900, 250, 100);
        addP(o, "Init Tone", "Init", 0, t);
    }

    // ---- Keys (8) ----
    {
        auto t = base(1, -7.f, 22, 2);
        t.p[0] = pcm(0 /*Upright*/, 2, 400, 700, 280, 112, 920);
        t.p[0].flt_kf = 80;
        addP(o, "River Ivory", "Keys", 1, t);
    }
    {
        auto t = base(1, -7.f, 18, 2);
        t.p[0] = pcm(0, 3, 350, 650, 320, 108, 780);
        t.p[0].cutoff = 700; t.p[0].flt_type = kFltLPF3;
        addP(o, "Porch Upright", "Keys", 1, t);
    }
    {
        auto t = base(1, -8.f, 28, 1);
        t.p[0] = pcm(1 /*Grand*/, 2, 450, 750, 360, 110, 950);
        addP(o, "Low-Lamp Grand", "Keys", 1, t);
    }
    {
        auto t = base(1, -8.f, 20, 2);
        t.p[0] = pcm(1, 6, 400, 600, 400, 105, 620);
        t.p[0].flt_type = kFltLPF3;
        t.p[1] = pcm(1, 8, 500, 500, 450, 40, 500, 12);
        t.p[1].amp_pan = -20;
        applyMfx(t, 1, 6); t.mfx1_p[1] = 0.55f; t.mfx1_p[9] = 0.54f; // Tone Bands, slight shelves
        addP(o, "Felt Study", "Keys", 1, t);
    }
    {
        auto t = base(1, -7.f, 26, 1);
        t.p[0] = pcm(0, 2, 300, 800, 250, 108, 880);
        t.fx_sw = true; t.fx_type = 1; t.fx_p3 = 28; t.fx_p1 = 180;
        addP(o, "Sunday Parlour", "Keys", 1, t);
    }
    {
        auto t = base(1, -8.f, 30, 1);
        t.p[0] = pcm(1, 4, 380, 700, 340, 100, 800);
        t.p[1] = va(kSine, 600, 80, 400, 600, 400, 30, -12);
        addP(o, "Night Court Keys", "Keys", 1, t);
    }
    {
        auto t = base(1, -9.f, 16, 2);
        t.p[0] = pcm(0, 1, 280, 500, 180, 100, 1000);
        t.p[0].amp_vs = 80;
        applyMfx(t, 1, 6); // Tone Bands at defaults
        addP(o, "Paper Hammer", "Keys", 1, t);
    }
    {
        auto t = base(1, -7.f, 34, 1);
        t.p[0] = pcm(1, 5, 500, 800, 420, 108, 860);
        t.rev_time = 600;
        addP(o, "Warm Landing", "Keys", 1, t);
    }

    // ---- Pads (8) ----
    {
        auto t = base(2, -24.f, 48, 1);
        t.p[0] = va(kSaw, 520, 220, 400, 900, 520, 70);
        t.p[1] = va(kSaw, 480, 260, 400, 900, 560, 60, 0);
        t.p[1].fine = 8; t.p[1].amp_pan = 30;
        t.p[0].amp_pan = -28;
        t.p[0].lfo1_pitch = 8; t.p[0].lfo1_rate = 120;
        t.unison = true; t.unison_sz = 3; t.uni_det = 10;
        t.rev_time = 700;
        applyMfx(t, 1, 1); t.mfx1_p[1] = 0.38f; t.mfx1_p[7] = 0.22f; // Phase Lattice, light mix
        addP(o, "Harbor Glass", "Pads", 2, t);
    }
    {
        auto t = base(2, -8.f, 52, 1);
        t.p[0] = va(kSine, 400, 300, 400, 950, 600, 90);
        t.p[1] = va(kTri, 350, 340, 400, 950, 620, 50, 12);
        t.p[0].lfo1_filt = 30; t.p[0].lfo1_rate = 80;
        addP(o, "Northbound Air", "Pads", 2, t);
    }
    {
        auto t = base(2, -9.f, 40, 3);
        t.p[0] = va(kMovSaw, 560, 200, 350, 880, 480, 85);
        t.p[0].flt_type = kFltOpen;
        t.fx_sw = true; t.fx_type = 1; t.fx_p3 = 40;
        addP(o, "Soft Circuit", "Pads", 2, t);
    }
    {
        auto t = base(2, -8.f, 54, 1);
        t.p[0] = pcm(3 /*EnsStr*/, 180, 400, 900, 580, 100, 700);
        t.p[1] = va(kSine2, 400, 240, 400, 900, 600, 35, -12);
        addP(o, "Dusk Choir", "Pads", 2, t);
    }
    {
        auto t = base(2, -9.f, 46, 1);
        t.p[0] = va(kSaw, 300, 400, 500, 950, 700, 75);
        t.p[0].lfo1_filt = 40; t.p[0].lfo1_rate = 60; t.p[0].flt_depth = 30;
        t.analog = 40;
        addP(o, "Slow Mercury", "Pads", 2, t);
    }
    {
        auto t = base(2, -8.f, 36, 2);
        t.p[0] = va(kTri, 620, 160, 300, 900, 400, 88);
        t.p[1] = va(kSine, 500, 200, 300, 900, 440, 40, 7);
        t.p[1].fine = -6;
        addP(o, "Pale Current", "Pads", 2, t);
    }
    {
        auto t = base(2, -2.f, 70, 1);
        t.p[0] = pcm(3 /*EnsStr*/, 320, 500, 950, 800, 100, 620);
        t.p[0].gain_db = 12;
        t.p[0].lfo1_amp = 18; t.p[0].lfo1_rate = 70;
        t.p[0].amp_pan = -14;
        t.p[1] = pcm(58 /*VocalPad*/, 400, 550, 950, 850, 70, 540);
        t.p[1].fine = 6; t.p[1].amp_pan = 16;
        t.rev_time = 820;
        applyFxPreset(t, 1, "Ambient Wash");
        addP(o, "Cloud Ledger", "Pads", 2, t);
    }
    {
        auto t = base(2, -9.f, 58, 1);
        t.p[0] = va(kSaw, 440, 280, 400, 900, 650, 70);
        t.p[1] = va(kSquare, 380, 300, 400, 900, 680, 40);
        t.p[1].pw = 30; t.p[0].amp_pan = -35; t.p[1].amp_pan = 35;
        t.rev_time = 800;
        applyMfx(t, 1, 7); t.mfx1_p[2] = 0.40f; // Trem Pan
        addP(o, "Tide Window", "Pads", 2, t);
    }

    // ---- Leads (8) ----
    {
        auto t = base(3, -7.f, 20, 2);
        t.p[0] = va(kSaw, 780, 6, 200, 800, 180, 105);
        t.p[0].lfo1_pitch = 12; t.p[0].lfo1_rate = 280;
        t.vibrato = 20;
        applyMfx(t, 1, 4); t.mfx1_p[0] = 0.22f; t.mfx1_p[6] = 0.55f; // Edge Drive, moderate
        addP(o, "Copper Needle", "Leads", 3, t);
    }
    {
        auto t = base(3, -7.f, 18, 2);
        t.p[0] = va(kSquare, 860, 4, 180, 700, 140, 100);
        t.p[0].pw = 40; t.p[0].pwm = 18; t.p[0].lfo2_rate = 200;
        addP(o, "High Wire", "Leads", 3, t);
    }
    {
        auto t = base(3, -8.f, 24, 1);
        t.p[0] = va(kMovSaw, 740, 10, 220, 850, 200, 100);
        t.p[0].flt_type = kFltLadder; t.p[0].flt_slope = 2;
        t.p[0].reso = 180; t.p[0].flt_depth = 25;
        addP(o, "Amber Quill", "Leads", 3, t);
    }
    {
        auto t = base(3, -7.f, 16, 2);
        t.mode = 1; t.legato = true; t.porto = true; t.porto_t = 120;
        t.p[0] = va(kSaw, 900, 4, 160, 850, 120, 108);
        addP(o, "Night Courier", "Leads", 3, t);
    }
    {
        auto t = base(3, -8.f, 22, 1);
        t.p[0] = va(kSine, 1000, 8, 200, 700, 200, 90);
        t.p[1] = va(kSaw, 700, 12, 200, 700, 200, 50, 12);
        addP(o, "Thin Gold", "Leads", 3, t);
    }
    {
        auto t = base(3, -7.f, 14, 2);
        t.p[0] = va(kSaw, 950, 3, 140, 600, 100, 110);
        t.p[0].flt_type = kFltLadder; t.p[0].reso = 260;
        t.p[0].flt_depth = 35; t.p[0].flt_a = 20; t.p[0].flt_d = 200;
        addP(o, "Signal Fire", "Leads", 3, t);
    }
    {
        auto t = base(3, -7.f, 18, 2);
        t.p[0] = va(kRamp, 880, 5, 180, 750, 150, 105);
        t.unison = true; t.unison_sz = 2; t.uni_det = 8;
        applyMfx(t, 1, 2); t.mfx1_p[7] = 0.40f; // Comb Sweep
        addP(o, "Bright Lance", "Leads", 3, t);
    }
    {
        auto t = base(3, -8.f, 26, 1);
        t.p[0] = va(kTri, 700, 16, 250, 850, 220, 100);
        t.p[0].lfo1_pitch = 18; t.vibrato = 28;
        addP(o, "Velvet Edge", "Leads", 3, t);
    }

    // ---- Basses (8) ----
    {
        auto t = base(4, -7.f, 10, 2);
        t.p[0] = va(kSaw, 380, 4, 280, 900, 180, 115, -12);
        t.p[0].flt_type = kFltLadder; t.p[0].flt_slope = 2; t.p[0].reso = 200;
        addP(o, "Low Harbor", "Basses", 4, t);
    }
    {
        auto t = base(4, -7.f, 8, 2);
        t.p[0] = va(kSquare, 320, 6, 300, 950, 200, 110, -12);
        t.p[0].pw = 70;
        addP(o, "Round Oak", "Basses", 4, t);
    }
    {
        auto t = base(4, -8.f, 6, 0);
        t.p[0] = va(kSine, 200, 4, 400, 1000, 250, 120, -24);
        t.p[1] = va(kSaw, 280, 8, 300, 900, 200, 40, -12);
        t.rev_sw = false;
        addP(o, "Sub Pier", "Basses", 4, t);
    }
    {
        auto t = base(4, -7.f, 12, 2);
        t.p[0] = va(kSaw, 450, 2, 180, 400, 80, 115, -12);
        t.p[0].amp_s = 200; // plucky
        applyMfx(t, 1, 5); t.mfx1_p[0] = 0.62f; t.mfx1_p[1] = 0.45f; // Level Press, gentle
        addP(o, "Rubber Step", "Basses", 4, t);
    }
    {
        auto t = base(4, -7.f, 10, 2);
        t.p[0] = pcm(28 /*Contrabass*/, 8, 300, 850, 220, 110, 500, 0);
        addP(o, "Deep Ledger", "Basses", 4, t);
    }
    {
        auto t = base(4, -7.f, 8, 2);
        t.p[0] = va(kSaw, 400, 3, 220, 300, 90, 112, -12);
        t.p[0].flt_depth = 30;
        addP(o, "Pluck Foundation", "Basses", 4, t);
    }
    {
        auto t = base(4, -8.f, 14, 1);
        t.p[0] = va(kTri, 360, 10, 350, 950, 280, 110, -12);
        t.p[1] = va(kSine, 200, 8, 400, 1000, 300, 50, -24);
        addP(o, "Smooth Column", "Basses", 4, t);
    }
    {
        auto t = base(4, -7.f, 8, 2);
        t.p[0] = va(kSaw, 340, 5, 260, 880, 160, 115, -12);
        t.p[0].flt_type = kFltCascade; t.p[0].flt_slope = 2; t.analog = 30;
        addP(o, "Iron Root", "Basses", 4, t);
    }

    // ---- Brass (8) ----
    {
        auto t = base(5, -8.f, 28, 1);
        t.p[0] = pcm(11 /*Trumpet*/, 40, 300, 800, 200, 105, 800);
        addP(o, "Open Gallery", "Brass", 5, t);
    }
    {
        auto t = base(5, -6.f, 32, 1);
        t.p[0] = pcm(12 /*Horn*/, 50, 320, 850, 240, 108, 720);
        t.p[0].gain_db = 6;
        setHornZones(t.p[0], t.p[2]);
        t.p[1] = pcm(13, 60, 350, 850, 260, 70, 680, -5);
        addP(o, "West Porch Brass", "Brass", 5, t);
    }
    {
        auto t = base(5, -7.f, 22, 2);
        t.p[0] = pcm(12, 70, 300, 750, 280, 108, 500);
        t.p[0].flt_type = kFltLPF3;
        t.p[0].gain_db = 6;
        setHornZones(t.p[0], t.p[1]);
        t.p[1].flt_type = kFltLPF3;
        addP(o, "Muted Corridor", "Brass", 5, t);
    }
    {
        auto t = base(5, -8.f, 30, 1);
        t.p[0] = pcm(11, 45, 280, 820, 220, 90, 760);
        t.p[1] = pcm(13 /*Trombone*/, 55, 320, 820, 250, 80, 700);
        t.p[0].amp_pan = -20; t.p[1].amp_pan = 22;
        addP(o, "Soft Section", "Brass", 5, t);
    }
    {
        auto t = base(5, -7.f, 40, 1);
        t.p[0] = pcm(12, 80, 400, 850, 360, 108, 600);
        t.p[0].gain_db = 6;
        setHornZones(t.p[0], t.p[1]);
        t.rev_time = 650;
        addP(o, "Distant Stands", "Brass", 5, t);
    }
    {
        auto t = base(5, -8.f, 26, 1);
        t.p[0] = pcm(13, 40, 300, 800, 230, 108, 740);
        addP(o, "Warm Low Brass", "Brass", 5, t);
    }
    {
        auto t = base(5, -6.f, 24, 2);
        t.p[0] = pcm(12, 55, 280, 800, 200, 110, 700);
        t.p[0].lfo1_pitch = 6; t.vibrato = 10;
        t.p[0].gain_db = 6;
        setHornZones(t.p[0], t.p[1]);
        t.p[1].lfo1_pitch = 6;
        addP(o, "Evening Horn", "Brass", 5, t);
    }
    {
        auto t = base(5, -8.f, 20, 2);
        t.p[0] = pcm(13, 35, 250, 850, 180, 110, 650);
        t.p[0].coarse = -12;
        addP(o, "Low Brass Floor", "Brass", 5, t);
    }

    // ---- Strings (8) ----
    {
        auto t = base(6, -2.f, 22, 1);
        t.p[0] = pcm(3 /*EnsStr*/, 50, 280, 880, 320, 110, 800);
        t.p[0].gain_db = 12;
        t.p[0].amp_pan = -12;
        t.p[1] = pcm(6 /*Violin*/, 40, 260, 850, 280, 70, 860);
        t.p[1].amp_pan = 18; t.p[1].fine = 4;
        applyFxPreset(t, 1, "Small Room");
        addP(o, "Chamber Midday", "Strings", 6, t);
    }
    {
        auto t = base(6, -4.f, 8, 2);
        t.p[0] = pcm(30 /*Viola*/, 90, 420, 900, 400, 112, 580);
        t.p[0].flt_type = kFltLPF3;
        t.p[0].amp_pan = -10;
        t.p[1] = pcm(5 /*Cello*/, 110, 450, 880, 440, 70, 520, -12);
        t.p[1].flt_type = kFltLPF3;
        t.p[1].amp_pan = 12;
        t.rev_sw = true; t.rev_send = 8;
        addP(o, "Quiet Desk", "Strings", 6, t);
    }
    {
        auto t = base(6, -8.f, 18, 2);
        t.p[0] = pcm(4 /*Pizz*/, 2, 200, 600, 180, 112, 900);
        t.p[0].gain_db = 6;
        addP(o, "Pizzicato Porch", "Strings", 6, t);
    }
    {
        auto t = base(6, -2.f, 55, 1);
        t.p[0] = pcm(3 /*EnsStr*/, 180, 480, 940, 720, 108, 780);
        t.p[0].gain_db = 12;
        t.p[1] = pcm(5 /*Cello*/, 200, 500, 920, 760, 65, 700, -12);
        t.p[0].amp_pan = -8; t.p[1].amp_pan = 10;
        t.rev_time = 820;
        applyFxPreset(t, 1, "Concert Hall");
        addP(o, "Long Bow Hall", "Strings", 6, t);
    }
    {
        auto t = base(6, -8.f, 24, 2);
        t.p[0] = pcm(6 /*Violin*/, 60, 300, 850, 300, 90, 820);
        t.p[1] = pcm(5 /*Cello*/, 70, 320, 850, 320, 90, 700);
        t.p[0].amp_pan = 25; t.p[1].amp_pan = -25;
        addP(o, "Close Quartet", "Strings", 6, t);
    }
    {
        auto t = base(6, -4.f, 30, 1);
        t.p[0] = pcm(6 /*Violin*/, 90, 400, 880, 500, 110, 920);
        t.p[0].flt_type = kFltOpen;
        t.p[0].amp_pan = -16; t.p[0].fine = 3;
        t.p[1] = pcm(30 /*Viola*/, 110, 420, 880, 520, 80, 860);
        t.p[1].amp_pan = 16; t.p[1].fine = -4;
        t.p[0].hpf = 120;
        applyFxPreset(t, 1, "Air Lift");
        addP(o, "Winter Section", "Strings", 6, t);
    }
    {
        auto t = base(6, -8.f, 26, 1);
        t.p[0] = pcm(5, 70, 350, 880, 340, 110, 720);
        addP(o, "Cello Study", "Strings", 6, t);
    }
    {
        auto t = base(6, -8.f, 22, 2);
        t.p[0] = pcm(6, 50, 280, 800, 260, 108, 860);
        t.p[0].lfo1_pitch = 10; t.vibrato = 16;
        addP(o, "High Desk Violin", "Strings", 6, t);
    }

    // ---- Winds (8) ----
    {
        auto t = base(7, -6.f, 22, 2);
        t.p[0] = pcm(7 /*Flute*/, 30, 280, 800, 200, 114, 880);
        t.p[0].lfo1_pitch = 8; t.vibrato = 14;
        t.p[0].gain_db = 6;
        t.p[0].klo = 43; t.p[0].khi = 91; // roots 48–84; C2 silent, C4 in range
        addP(o, "Garden Flute", "Winds", 7, t);
    }
    {
        auto t = base(7, -8.f, 20, 2);
        t.p[0] = pcm(17 /*ReedTenor*/, 25, 250, 800, 180, 108, 800);
        addP(o, "Reed Study", "Winds", 7, t);
    }
    {
        auto t = base(7, -8.f, 24, 1);
        t.p[0] = pcm(8 /*Clarinet*/, 35, 280, 850, 220, 105, 760);
        t.p[1] = pcm(9 /*Oboe*/, 40, 300, 850, 230, 60, 740);
        addP(o, "Wood Path", "Winds", 7, t);
    }
    {
        auto t = base(7, -8.f, 18, 2);
        t.p[0] = pcm(8, 40, 300, 850, 240, 110, 720);
        addP(o, "Soft Clarinet", "Winds", 7, t);
    }
    {
        auto t = base(7, -8.f, 20, 2);
        t.p[0] = pcm(9, 30, 260, 800, 200, 108, 800);
        t.p[0].lfo1_pitch = 7;
        addP(o, "Morning Oboe", "Winds", 7, t);
    }
    {
        auto t = base(7, -8.f, 22, 1);
        t.p[0] = pcm(10 /*Bassoon*/, 40, 300, 850, 240, 110, 650);
        addP(o, "Low Bassoon Room", "Winds", 7, t);
    }
    {
        auto t = base(7, -2.f, 16, 2);
        t.p[0] = pcm(29 /*Piccolo*/, 12, 200, 750, 180, 120, 980);
        t.p[0].gain_db = 12;
        t.p[0].klo = 48; t.p[0].khi = 103; // roots 67–91; C3+ in range, C2 silent
        addP(o, "Piccolo Bright", "Winds", 7, t);
    }
    {
        auto t = base(7, -8.f, 24, 1);
        t.p[0] = pcm(17, 30, 280, 820, 200, 108, 780);
        t.fx_sw = true; t.fx_type = 1; t.fx_p3 = 22;
        addP(o, "Tenor Walk", "Winds", 7, t);
    }

    // ---- Plucks (8) ----
    {
        auto t = base(8, -8.f, 22, 2);
        t.p[0] = pcm(2 /*SteelGtr*/, 3, 350, 200, 280, 112, 900);
        t.p[0].amp_s = 250;
        addP(o, "Steel Porch", "Plucks", 8, t);
    }
    {
        auto t = base(8, 0.f, 30, 1);
        t.p[0] = pcm(14 /*Harp*/, 2, 450, 200, 500, 120, 920);
        t.p[0].gain_db = 10;
        t.p[0].klo = 28; t.p[0].khi = 108; // roots 28–101; C2 just in, no huge low stretch
        addP(o, "Harp Well", "Plucks", 8, t);
    }
    {
        auto t = base(8, -8.f, 16, 2);
        t.p[0] = pcm(18 /*Kalimba*/, 2, 500, 500, 400, 118, 900);
        t.p[0].gain_db = 10;
        addP(o, "Kalimba Shelf", "Plucks", 8, t);
    }
    {
        auto t = base(8, 0.f, 20, 2);
        t.p[0] = pcm(15 /*Marimba*/, 2, 350, 150, 400, 124, 900);
        t.p[0].gain_db = 12;
        addP(o, "Marimba Patio", "Plucks", 8, t);
    }
    {
        auto t = base(8, 2.f, 26, 1);
        t.p[0] = pcm(20 /*Glock*/, 1, 500, 200, 700, 127, 1000);
        t.p[0].gain_db = 12;
        t.p[0].klo = 48; t.p[0].khi = 108; // roots 67–96; C3+ in range, C2 silent
        addP(o, "Glock Sparrow", "Plucks", 8, t);
    }
    {
        auto t = base(8, -8.f, 34, 1);
        t.p[0] = pcm(19 /*Tubes*/, 2, 500, 100, 600, 105, 800);
        t.rev_time = 700;
        addP(o, "Tube Hall", "Plucks", 8, t);
    }
    {
        auto t = base(8, -8.f, 18, 2);
        t.p[0] = pcm(2, 4, 280, 180, 220, 108, 750);
        t.p[0].flt_type = kFltLPF3;
        t.fx_sw = true; t.fx_type = 1; t.fx_p3 = 30;
        addP(o, "Worn Six-String", "Plucks", 8, t);
    }
    {
        auto t = base(8, -8.f, 14, 2);
        t.p[0] = va(kTri, 900, 2, 180, 80, 200, 100);
        t.p[0].amp_s = 80;
        t.p[1] = pcm(18, 2, 250, 60, 280, 50, 800);
        addP(o, "Thumb And Wire", "Plucks", 8, t);
    }

    // ---- Organs (4) + Synths (8) we need 64+ already... let's add more ----
    {
        auto t = base(9, 0.f, 28, 1);
        t.p[0] = pcm(16 /*Organ*/, 4, 200, 1000, 80, 120, 900);
        t.p[0].gain_db = 12;
        applyMfx(t, 1, 3); t.mfx1_p[3] = 0.10f; t.mfx1_p[7] = 0.70f; // Twin Rotor, mild drive
        addP(o, "Organ Loft", "Organs", 9, t);
    }
    {
        auto t = base(9, -8.f, 22, 2);
        t.p[0] = pcm(16, 6, 200, 1000, 100, 100, 700);
        t.p[1] = va(kSine, 600, 8, 200, 1000, 120, 35, 12);
        t.fx_sw = true; t.fx_type = 1; t.fx_p3 = 35;
        addP(o, "Reed Chapel", "Organs", 9, t);
    }
    {
        auto t = base(9, -7.f, 16, 2);
        t.p[0] = va(kSquare, 800, 4, 150, 1000, 60, 90);
        t.p[0].pw = 55;
        t.p[1] = va(kSquare, 700, 4, 150, 1000, 60, 70, 12);
        t.p[1].pw = 40;
        t.p[2] = va(kSine, 500, 8, 200, 1000, 80, 40, 19);
        applyMfx(t, 1, 3); t.mfx1_p[0] = 0.25f; t.mfx1_p[7] = 0.55f; // Twin Rotor, slow
        addP(o, "Drawbar Porch", "Organs", 9, t);
    }
    {
        auto t = base(9, 0.f, 32, 1);
        t.p[0] = pcm(16, 10, 250, 1000, 150, 120, 720);
        t.p[0].gain_db = 12;
        t.rev_time = 640;
        addP(o, "Stone Gallery", "Organs", 9, t);
    }

    // ---- Synths (8) ----
    {
        auto t = base(10, -8.f, 20, 2);
        t.p[0] = va(kSaw, 700, 10, 250, 850, 220, 100);
        addP(o, "Simple Saw", "Synths", 10, t);
    }
    {
        auto t = base(10, -8.f, 18, 2);
        t.p[0] = va(kSquare, 650, 8, 200, 800, 200, 100);
        t.p[0].pw = 35; t.p[0].pwm = 25;
        addP(o, "Square Fold", "Synths", 10, t);
    }
    {
        auto t = base(10, -8.f, 24, 1);
        t.p[0] = va(kMovSaw, 600, 20, 300, 850, 280, 95);
        addP(o, "Moving Edge", "Synths", 10, t);
    }
    {
        auto t = base(10, -8.f, 36, 1);
        t.p[0] = va(kSaw, 500, 180, 400, 900, 500, 80);
        t.unison = true; t.unison_sz = 4; t.uni_det = 14;
        t.p[0].flt_type = kFltOpen;
        addP(o, "Analog Pad", "Synths", 10, t);
    }
    {
        auto t = base(10, -8.f, 22, 2);
        t.p[0] = va(kSquare, 550, 40, 300, 850, 300, 90);
        t.p[0].pw = 25; t.p[0].lfo2_pw = 20; t.p[0].lfo2_rate = 80;
        applyMfx(t, 1, 8); t.mfx1_p[2] = 0.35f; t.mfx1_p[0] = 0.55f; // Carrier Ring
        addP(o, "Pulse Bed", "Synths", 10, t);
    }
    {
        auto t = base(10, -8.f, 16, 2);
        t.p[0].on = true; t.p[0].osc_type = kOscMultiSaw;
        t.p[0].ssaw_det = 40; t.p[0].cutoff = 720;
        t.p[0].ssaw_n = 5; t.p[0].ssaw_mix = 0.55f;
        t.p[0].amp_a = 8; t.p[0].amp_d = 250; t.p[0].amp_s = 850; t.p[0].amp_r = 200;
        addP(o, "Five-Saw Stack", "Synths", 10, t);
    }
    {
        auto t = base(10, -9.f, 20, 2);
        t.p[0] = va(kSine2, 900, 6, 200, 700, 180, 95);
        t.p[1] = va(kSine, 600, 20, 300, 700, 250, 40, 12);
        addP(o, "Glass Sine", "Synths", 10, t);
    }
    {
        auto t = base(10, -8.f, 14, 2);
        t.p[0].on = true; t.p[0].osc_type = kOscNoise;
        t.p[0].cutoff = 400; t.p[0].flt_type = kFltLPF;
        t.p[0].amp_a = 4; t.p[0].amp_d = 200; t.p[0].amp_s = 200; t.p[0].amp_r = 150;
        t.p[0].flt_depth = 40; t.p[0].flt_d = 250;
        t.p[1] = va(kSaw, 300, 8, 250, 400, 200, 60, -12);
        applyMfx(t, 1, 9); t.mfx1_p[0] = 0.40f; t.mfx1_p[2] = 0.70f; // Quant Crush
        addP(o, "Noise Sweep", "Synths", 10, t);
    }

    // ---- Perc (4) ----
    {
        auto t = base(11, -8.f, 10, 2);
        // Key-split kit: kick / snare / hat / tom
        t.p[0] = pcm(21 /*BassDrum*/, 1, 250, 600, 200, 120, 800);
        t.p[0].klo = 0; t.p[0].khi = 39;
        t.p[0].oneshot = true;
        t.p[1] = pcm(22 /*Snare*/, 1, 280, 600, 200, 118, 900);
        t.p[1].klo = 40; t.p[1].khi = 47;
        t.p[1].oneshot = true;
        t.p[2] = pcm(23 /*Hat*/, 1, 200, 600, 150, 122, 1000);
        t.p[2].klo = 48; t.p[2].khi = 59;
        t.p[2].gain_db = 12;
        t.p[2].oneshot = true;
        t.p[3] = pcm(24 /*Tom*/, 1, 400, 700, 280, 122, 800);
        t.p[3].klo = 60; t.p[3].khi = 127;
        t.p[3].gain_db = 12;
        t.p[3].oneshot = true;
        addP(o, "Close Kit", "Perc", 11, t);
    }
    {
        auto t = base(11, 0.f, 12, 2);
        t.p[0] = pcm(26 /*Conga*/, 2, 250, 80, 280, 127, 900);
        t.p[0].gain_db = 12;
        t.p[0].klo = 50; t.p[0].khi = 80; // roots 62–67; C4 still in range
        addP(o, "Hand Drum", "Perc", 11, t);
    }
    {
        auto t = base(11, 2.f, 16, 1);
        t.p[0] = pcm(25 /*Cymbal*/, 1, 600, 700, 800, 127, 1000);
        t.p[0].gain_db = 12;
        t.p[0].klo = 45; t.p[0].khi = 72; // around roots 49/51/57; C4 stays in range
        addP(o, "Shimmer Plate", "Perc", 11, t);
    }
    {
        auto t = base(11, -8.f, 8, 2);
        t.p[0] = pcm(21, 1, 120, 0, 70, 118, 700);
        t.p[0].amp_s = 15;
        t.p[1] = pcm(22, 1, 160, 0, 90, 90, 800);
        t.p[1].klo = 48; t.p[1].khi = 127; t.p[1].amp_s = 20;
        addP(o, "Two-Drum Floor", "Perc", 11, t);
    }

    // ---- Atmos (4) ----
    {
        auto t = base(12, -10.f, 60, 1);
        t.p[0] = va(kSine, 280, 400, 500, 950, 800, 70);
        t.p[1] = va(kSaw, 220, 450, 500, 950, 850, 40, 7);
        t.p[1].fine = 12;
        t.p[0].lfo1_filt = 25; t.p[0].lfo1_rate = 50;
        t.rev_time = 900;
        applyMfx(t, 1, 10); t.mfx1_p[9] = 0.28f; // Bloom Chamber
        addP(o, "Far Weather", "Atmos", 12, t);
    }
    {
        auto t = base(12, -9.f, 48, 3);
        t.p[0] = va(kMovSaw, 360, 350, 400, 900, 700, 75);
        t.fx_sw = true; t.fx_type = 2; t.fx_p1 = 400; t.fx_p2 = 50; t.fx_p3 = 36;
        addP(o, "Echo Terrace", "Atmos", 12, t);
    }
    {
        auto t = base(12, -2.f, 55, 1);
        t.p[0] = pcm(3, 300, 500, 900, 700, 100, 560);
        t.p[0].gain_db = 12;
        t.p[1] = va(kSine2, 300, 400, 500, 900, 750, 55, 19);
        addP(o, "Glass Harbor Night", "Atmos", 12, t);
    }
    {
        auto t = base(12, -9.f, 42, 1);
        t.p[0].on = true; t.p[0].osc_type = kOscNoise;
        t.p[0].flt_type = kFltBPF; t.p[0].cutoff = 500; t.p[0].reso = 200;
        t.p[0].amp_a = 300; t.p[0].amp_d = 400; t.p[0].amp_s = 800; t.p[0].amp_r = 600;
        t.p[0].lfo1_filt = 40; t.p[0].lfo1_rate = 40;
        t.p[1] = va(kSine, 250, 400, 400, 900, 700, 40);
        addP(o, "Wind Over Wire", "Atmos", 12, t);
    }


    // =====================================================================
    // v0.3 — 70 new factory programs. Original names only. MFX presets
    // applied where they fit; two slots used only when both earn their place.
    // Wave IDs 30–59 are the v0.3 groups (see waves.h). Categories 13–18
    // (Choir, Bells, Arps, LoFi, SynBrass, EPiano) are append-only.
    // =====================================================================

    // ---- Keys (3) ----
    {
        auto t = base(1, -8.f, 16, 2);
        t.p[0] = pcm(34 /*Harpsi*/, 1, 220, 0, 160, 108, 980);
        t.p[0].amp_vs = 70;
        applyFxPreset(t, 1, "Bright Pluck");
        addP(o, "Ivory Spindle", "Keys", 1, t);
    }
    {
        auto t = base(1, -8.f, 22, 2);
        t.p[0] = pcm(47 /*Clavi*/, 3, 280, 400, 260, 108, 900);
        t.p[1] = va(kSine, 600, 40, 400, 500, 360, 28, 12);
        applyFxPreset(t, 1, "Liquid Keys");
        addP(o, "Ledger Clavi", "Keys", 1, t);
    }
    {
        auto t = base(1, -8.f, 24, 1);
        t.p[0] = pcm(1 /*Grand*/, 3, 420, 720, 360, 100, 860);
        t.p[1] = pcm(34, 1, 200, 0, 180, 36, 700, 12);
        applyFxPreset(t, 1, "Air Lift");
        addP(o, "Courtyard Double", "Keys", 1, t);
    }

    // ---- Pads (5) ----
    {
        auto t = base(2, -9.f, 48, 1);
        t.p[0] = pcm(58 /*VocalPad*/, 280, 420, 900, 620, 88, 620);
        t.p[1] = pcm(51 /*ChoirAh*/, 320, 400, 900, 650, 64, 560, -12);
        t.p[0].amp_pan = -22; t.p[1].amp_pan = 26; t.p[1].fine = 6;
        t.unison = true; t.unison_sz = 2; t.uni_det = 8;
        t.rev_time = 680;
        applyFxPreset(t, 1, "Wide Glass Phase");
        addP(o, "Vowel Horizon", "Pads", 2, t);
    }
    {
        auto t = base(2, -9.f, 50, 1);
        t.p[0] = pcm(52 /*ChoirOo*/, 300, 500, 920, 700, 90, 540);
        t.p[1] = va(kSaw, 420, 340, 400, 900, 680, 40, 0);
        t.p[1].fine = 7; t.p[0].lfo1_pitch = 5; t.p[0].lfo1_rate = 80;
        applyFxPreset(t, 1, "Slow Drift Phase");
        addP(o, "Slow Ember Pad", "Pads", 2, t);
    }
    {
        auto t = base(2, -9.f, 52, 1);
        t.p[0] = pcm(42 /*Glasses*/, 200, 500, 900, 800, 95, 800);
        t.p[1] = va(kSine, 400, 280, 500, 900, 750, 36, 19);
        applyFxPreset(t, 1, "Bright Plate");
        addP(o, "Glass Meadow", "Pads", 2, t);
    }
    {
        auto t = base(2, -9.f, 46, 1);
        t.p[0] = pcm(51, 260, 400, 900, 600, 80, 580);
        t.p[1] = pcm(53 /*ChoirMm*/, 300, 450, 900, 640, 70, 500);
        t.p[0].amp_pan = -18; t.p[1].amp_pan = 20;
        applyFxPreset(t, 1, "Vocal Plate");
        addP(o, "North Choir Bed", "Pads", 2, t);
    }
    {
        auto t = base(2, -10.f, 44, 1);
        t.p[0] = va(kSaw, 480, 240, 400, 900, 560, 78);
        t.p[1] = pcm(58, 280, 400, 900, 600, 55, 500);
        t.p[0].amp_pan = -26; t.p[1].amp_pan = 24;
        t.unison = true; t.unison_sz = 3; t.uni_det = 9;
        applyFxPreset(t, 1, "Squash Pad");
        addP(o, "Pressed Horizon", "Pads", 2, t);
    }

    // ---- Leads (4) ----
    {
        auto t = base(3, -10.f, 18, 2);
        t.p[0] = va(kSaw, 860, 8, 180, 700, 180, 100);
        t.p[0].flt_type = kFltLPF3;
        t.mode = 1; // mono
        t.porto = true; t.porto_t = 40;
        applyFxPreset(t, 1, "Hot Lead");
        addP(o, "Copper Quill", "Leads", 3, t);
    }
    {
        auto t = base(3, -8.f, 16, 2);
        t.p[0] = va(kSquare, 900, 4, 160, 650, 140, 100);
        t.p[0].pw = 32;
        t.p[1] = va(kSaw, 720, 10, 200, 600, 180, 40, 12);
        applyFxPreset(t, 1, "Silver Sweep");
        addP(o, "Wire Channel", "Leads", 3, t);
    }
    {
        auto t = base(3, -8.f, 20, 2);
        t.p[0] = pcm(39 /*Saxello*/, 12, 250, 750, 220, 110, 880);
        t.p[0].lfo1_pitch = 6; t.p[0].lfo1_rate = 200;
        applyFxPreset(t, 1, "Warm Glue");
        addP(o, "Saxello Walk", "Leads", 3, t);
    }
    {
        auto t = base(3, -8.f, 22, 1);
        t.p[0] = pcm(45 /*MuteTpt*/, 8, 200, 700, 200, 108, 860);
        t.p[1] = va(kSaw, 700, 20, 250, 600, 220, 28, 0);
        t.p[1].fine = 6;
        applyFxPreset(t, 1, "Tube Crunch");
        addP(o, "Bright Channel", "Leads", 3, t);
    }

    // ---- Basses (4) ----
    {
        auto t = base(4, -8.f, 10, 2);
        t.p[0] = pcm(31 /*Tuba*/, 6, 280, 800, 200, 112, 620);
        t.p[0].flt_type = kFltLPF3;
        t.p[0].amp_vs = 60;
        addP(o, "Tuba Floor", "Basses", 4, t);
    }
    {
        auto t = base(4, -9.f, 8, 2);
        t.p[0] = va(kSaw, 280, 4, 220, 800, 160, 108, -12);
        t.p[1] = va(kSquare, 200, 8, 250, 750, 180, 50, -24);
        t.p[0].flt_type = kFltLPF3;
        applyFxPreset(t, 1, "Folded Bass");
        addP(o, "Folded Oak", "Basses", 4, t);
    }
    {
        auto t = base(4, -8.f, 10, 2);
        t.p[0] = pcm(28 /*Contrabass*/, 4, 300, 850, 200, 110, 500);
        t.p[1] = va(kSine, 200, 8, 300, 800, 220, 40, -12);
        applyFxPreset(t, 1, "Gentle Level");
        addP(o, "Deep Well", "Basses", 4, t);
    }
    {
        auto t = base(4, -8.f, 8, 2);
        t.p[0] = va(kSaw, 320, 3, 180, 700, 140, 108, -12);
        t.p[0].flt_type = kFltLadder;
        t.p[1] = pcm(31, 8, 250, 800, 180, 50, 400, -12);
        applyFxPreset(t, 1, "Punch Press");
        addP(o, "Iron Pedal", "Basses", 4, t);
    }

    // ---- Brass (3) ----
    {
        auto t = base(5, -8.f, 22, 1);
        t.p[0] = pcm(45 /*MuteTpt*/, 10, 280, 750, 240, 108, 820);
        t.p[1] = pcm(12 /*Horn*/, 20, 300, 800, 280, 55, 680, -12);
        t.p[1].gain_db = 6;
        setHornZones(t.p[1], t.p[2]);
        t.p[2].coarse = -12;
        applyFxPreset(t, 1, "Warm Body");
        addP(o, "Harmon Hall", "Brass", 5, t);
    }
    {
        auto t = base(5, -8.f, 20, 1);
        t.p[0] = pcm(31 /*Tuba*/, 16, 320, 850, 280, 110, 600);
        t.p[1] = pcm(13 /*Trombone*/, 18, 300, 800, 300, 60, 640, 0);
        addP(o, "Low Tuba Stand", "Brass", 5, t);
    }
    {
        auto t = base(5, -8.f, 24, 1);
        t.p[0] = pcm(11 /*Trumpet*/, 12, 260, 750, 240, 90, 800);
        t.p[1] = pcm(57 /*SynBras*/, 40, 300, 850, 320, 50, 620);
        t.p[1].fine = 5;
        applyFxPreset(t, 1, "Doubler Shimmer");
        addP(o, "Section Warmth", "Brass", 5, t);
    }

    // ---- Strings (4) ----
    {
        auto t = base(6, -8.f, 36, 1);
        t.p[0] = pcm(30 /*Viola*/, 80, 360, 900, 420, 110, 780);
        t.rev_time = 560;
        applyFxPreset(t, 1, "Small Room");
        addP(o, "Viola Room", "Strings", 6, t);
    }
    {
        auto t = base(6, -8.f, 30, 1);
        t.p[0] = pcm(30, 60, 320, 880, 400, 100, 720);
        t.p[1] = pcm(5 /*Cello*/, 80, 360, 900, 440, 55, 580, -12);
        t.p[0].amp_pan = -16; t.p[1].amp_pan = 18;
        addP(o, "Mid Viola Desk", "Strings", 6, t);
    }
    {
        auto t = base(6, -8.f, 18, 2);
        t.p[0] = pcm(46 /*Spiccato*/, 1, 120, 80, 160, 127, 1000);
        t.p[0].amp_vs = 40;
        t.p[0].gain_db = 12;
        t.volume_db = 0.f;
        applyFxPreset(t, 1, "Bright Pluck");
        addP(o, "Spiccato Porch", "Strings", 6, t);
    }
    {
        auto t = base(6, -8.f, 34, 1);
        t.p[0] = pcm(30, 70, 340, 900, 400, 95, 700);
        t.p[1] = pcm(6 /*Violin*/, 50, 300, 880, 380, 50, 820, 12);
        t.p[0].amp_pan = -20; t.p[1].amp_pan = 22;
        applyFxPreset(t, 1, "Concert Hall");
        addP(o, "Close Viola Pair", "Strings", 6, t);
    }

    // ---- Winds (5) ----
    {
        auto t = base(7, -8.f, 26, 1);
        t.p[0] = pcm(36 /*Recorder*/, 8, 280, 800, 240, 127, 1000);
        t.volume_db = -4.f;
        applyFxPreset(t, 1, "Air Lift");
        addP(o, "Recorder Path", "Winds", 7, t);
    }
    {
        auto t = base(7, -8.f, 24, 1);
        t.p[0] = pcm(37 /*Ocarina*/, 20, 260, 820, 260, 110, 860);
        t.p[0].lfo1_pitch = 4; t.p[0].lfo1_rate = 160;
        addP(o, "Garden Ocarina", "Winds", 7, t);
    }
    {
        auto t = base(7, -8.f, 18, 2);
        t.p[0] = pcm(38 /*Harmonica*/, 8, 220, 750, 200, 112, 880);
        applyFxPreset(t, 1, "Tape Kiss");
        addP(o, "Porch Harmonica", "Winds", 7, t);
    }
    {
        auto t = base(7, -8.f, 22, 1);
        t.p[0] = pcm(39 /*Saxello*/, 14, 280, 800, 260, 110, 840);
        applyFxPreset(t, 1, "Warm Body");
        addP(o, "Saxello Study", "Winds", 7, t);
    }
    {
        auto t = base(7, -8.f, 28, 1);
        t.p[0] = pcm(36, 24, 300, 850, 280, 100, 780);
        t.p[1] = pcm(7 /*Flute*/, 30, 280, 820, 300, 40, 800, 12);
        addP(o, "Soft Recorder", "Winds", 7, t);
    }

    // ---- Plucks (4) ----
    {
        auto t = base(8, -8.f, 22, 1);
        t.p[0] = pcm(43 /*DanTranh*/, 2, 550, 400, 400, 118, 940);
        t.p[0].gain_db = 10;
        applyFxPreset(t, 1, "Bright Pluck");
        addP(o, "Tranh Garden", "Plucks", 8, t);
    }
    {
        auto t = base(8, -8.f, 16, 2);
        t.p[0] = pcm(48 /*StrumStk*/, 2, 320, 0, 260, 110, 900);
        t.p[0].amp_vs = 70;
        applyFxPreset(t, 1, "Warm Glue");
        addP(o, "Strumstick Porch", "Plucks", 8, t);
    }
    {
        auto t = base(8, -8.f, 18, 2);
        t.p[0] = pcm(40 /*Balafon*/, 1, 250, 700, 220, 112, 920);
        t.p[0].gain_db = 6;
        addP(o, "Balafon Yard", "Plucks", 8, t);
    }
    {
        auto t = base(8, -8.f, 14, 2);
        t.p[0] = pcm(34 /*Harpsi*/, 1, 180, 0, 140, 108, 980);
        t.p[1] = pcm(14 /*Harp*/, 2, 300, 0, 280, 36, 800, 12);
        addP(o, "Harpsichord Study", "Plucks", 8, t);
    }

    // ---- Organs (3) ----
    {
        auto t = base(9, -8.f, 20, 1);
        t.p[0] = pcm(44 /*RenOrgan*/, 8, 200, 1000, 200, 108, 800);
        applyFxPreset(t, 1, "Soft Wobble");
        addP(o, "Renaissance Loft", "Organs", 9, t);
    }
    {
        auto t = base(9, -9.f, 16, 2);
        t.p[0] = pcm(56 /*Drawbar*/, 4, 150, 1000, 160, 100, 760);
        t.p[1] = pcm(16 /*Organ*/, 6, 180, 1000, 180, 50, 680, -12);
        applyFxPreset(t, 1, "Parlor Rotor Slow");
        addP(o, "Drawbar Chapel", "Organs", 9, t);
    }
    {
        auto t = base(9, -9.f, 18, 1);
        t.p[0] = pcm(44, 6, 180, 1000, 180, 100, 720);
        applyFxPreset(t, 1, "Gritty Cabinet");
        addP(o, "Stone Rotor", "Organs", 9, t);
    }

    // ---- Synths (2) ----
    {
        auto t = base(10, -8.f, 28, 1);
        t.p[0] = va(kSaw, 640, 30, 280, 800, 300, 90);
        t.p[1] = va(kSquare, 580, 40, 300, 800, 320, 50);
        t.p[1].pw = 28; t.p[1].fine = 8;
        applyFxPreset(t, 1, "Pulse Swirl");
        addP(o, "Pulse Lattice", "Synths", 10, t);
    }
    {
        auto t = base(10, -8.f, 32, 1);
        t.p[0] = va(kTri, 700, 80, 350, 850, 400, 90);
        t.p[1] = pcm(55 /*BellAdd*/, 40, 400, 400, 500, 35, 900, 12);
        applyFxPreset(t, 1, "Hollow Tube");
        addP(o, "Moving Glass", "Synths", 10, t);
    }

    // ---- Perc (4) ----
    {
        auto t = base(11, -8.f, 20, 2);
        t.p[0] = pcm(27 /*Timpani*/, 1, 400, 80, 500, 127, 800);
        t.p[0].klo = 28; t.p[0].khi = 61; // roots 36–53; C4 in range, midi 127 silent
        addP(o, "Timpani Floor", "Perc", 11, t);
    }
    {
        auto t = base(11, -7.f, 10, 2);
        t.p[0] = pcm(50 /*KitXtra*/, 1, 700, 500, 400, 122, 900);
        t.p[0].amp_vs = 80;
        t.p[0].gain_db = 10;
        t.p[0].oneshot = true;
        addP(o, "Side Kit", "Perc", 11, t);
    }
    {
        auto t = base(11, -9.f, 36, 1);
        t.p[0] = pcm(49 /*Gong*/, 2, 600, 0, 900, 108, 700);
        t.rev_time = 720;
        applyFxPreset(t, 1, "Dark Cathedral");
        addP(o, "Gong Terrace", "Perc", 11, t);
    }
    {
        auto t = base(11, -8.f, 14, 2);
        t.p[0] = pcm(41 /*Chimes*/, 1, 350, 0, 500, 110, 900);
        t.p[1] = pcm(33 /*Xylo*/, 1, 180, 0, 160, 50, 950);
        addP(o, "Hand Metal", "Perc", 11, t);
    }

    // ---- Atmos (3) ----
    {
        auto t = base(12, -9.f, 52, 1);
        t.p[0] = pcm(42 /*Glasses*/, 250, 500, 900, 800, 90, 700);
        t.p[1] = pcm(59 /*WindNs*/, 400, 500, 900, 800, 40, 400);
        applyFxPreset(t, 1, "Vocal Plate");
        addP(o, "Glass Weather", "Atmos", 12, t);
    }
    {
        auto t = base(12, -9.f, 40, 1);
        t.p[0] = pcm(59, 300, 500, 900, 700, 95, 500);
        t.p[0].lfo1_filt = 30; t.p[0].lfo1_rate = 50;
        t.p[0].flt_type = kFltBPF;
        t.p[1] = va(kSine, 280, 400, 400, 900, 700, 30);
        applyFxPreset(t, 1, "Lazy Pan");
        addP(o, "Wind Terrace", "Atmos", 12, t);
    }
    {
        auto t = base(12, -10.f, 55, 1);
        t.p[0] = pcm(49 /*Gong*/, 200, 700, 200, 900, 90, 500);
        t.p[1] = pcm(58, 350, 500, 900, 750, 40, 400, -12);
        applyFxPreset(t, 1, "Ambient Wash");
        addP(o, "Far Gong Night", "Atmos", 12, t);
    }

    // ---- Choir (5) ----
    {
        auto t = base(13, -9.f, 46, 1);
        t.p[0] = pcm(51 /*ChoirAh*/, 200, 400, 920, 560, 95, 680);
        t.p[1] = pcm(52 /*ChoirOo*/, 240, 420, 920, 580, 70, 600);
        t.p[0].amp_pan = -20; t.p[1].amp_pan = 22; t.p[1].fine = 5;
        applyFxPreset(t, 1, "Vocal Plate");
        addP(o, "Hall Vowels", "Choir", 13, t);
    }
    {
        auto t = base(13, -8.f, 40, 1);
        t.p[0] = pcm(53 /*ChoirMm*/, 220, 400, 930, 600, 108, 560);
        t.p[1] = pcm(51, 280, 400, 900, 620, 40, 620, 12);
        addP(o, "Soft Murmur", "Choir", 13, t);
    }
    {
        // Unison sides were dropped in v0.4: the two partials are already
        // panned ±24, and Concert Hall (8-line FDN) is the character. This
        // cuts desktop 44.1/128 cost from ~3.0% to ~2.2% without swapping
        // the hall. +2 dB makeup keeps the level close to v0.3.
        auto t = base(13, -7.f, 48, 1);
        t.p[0] = pcm(51, 180, 380, 920, 540, 90, 700);
        t.p[1] = pcm(51, 200, 400, 920, 560, 70, 650, -12);
        t.p[0].amp_pan = -24; t.p[1].amp_pan = 24;
        applyFxPreset(t, 1, "Concert Hall");
        addP(o, "Open Ah Choir", "Choir", 13, t);
    }
    {
        auto t = base(13, -9.f, 44, 1);
        t.p[0] = pcm(51, 200, 400, 900, 560, 88, 660);
        t.p[1] = pcm(52, 220, 420, 900, 580, 80, 600, 12);
        t.p[2] = pcm(53, 260, 400, 900, 600, 50, 520, -12);
        applyFxPreset(t, 1, "Bright Plate");
        addP(o, "Octave Choir", "Choir", 13, t);
    }
    {
        auto t = base(13, -10.f, 55, 1);
        t.p[0] = pcm(53, 320, 500, 930, 720, 85, 500);
        t.p[1] = pcm(52, 360, 500, 930, 740, 70, 480);
        t.p[0].amp_pan = -18; t.p[1].amp_pan = 18;
        t.rev_time = 750;
        applyFxPreset(t, 1, "Dark Cathedral");
        addP(o, "Distant Vespers", "Choir", 13, t);
    }

    // ---- Bells (5) ----
    {
        auto t = base(14, -8.f, 28, 1);
        t.p[0] = pcm(32 /*Vibes*/, 4, 400, 200, 500, 110, 900);
        applyFxPreset(t, 1, "Air Lift");
        addP(o, "Vibe Porch", "Bells", 14, t);
    }
    {
        auto t = base(14, -8.f, 32, 1);
        t.p[0] = pcm(41 /*Chimes*/, 2, 450, 100, 600, 110, 920);
        applyFxPreset(t, 1, "Snap Plate");
        addP(o, "Chime Well", "Bells", 14, t);
    }
    {
        auto t = base(14, -8.f, 30, 1);
        t.p[0] = pcm(55 /*BellAdd*/, 3, 400, 150, 550, 108, 900);
        t.p[1] = va(kSine, 800, 8, 500, 200, 600, 30, 19);
        applyFxPreset(t, 1, "Bell Ring");
        addP(o, "Additive Chapel", "Bells", 14, t);
    }
    {
        auto t = base(14, -8.f, 16, 2);
        t.p[0] = pcm(33 /*Xylo*/, 1, 200, 0, 180, 114, 980);
        addP(o, "Xylo Path", "Bells", 14, t);
    }
    {
        auto t = base(14, -9.f, 40, 1);
        t.p[0] = pcm(42 /*Glasses*/, 80, 500, 700, 700, 95, 800);
        t.p[1] = pcm(55, 6, 400, 100, 500, 45, 880, 12);
        applyFxPreset(t, 1, "Bright Plate");
        addP(o, "Glass Bell", "Bells", 14, t);
    }

    // ---- Arps (5) — short envelopes, sequence-friendly ----
    {
        auto t = base(15, -8.f, 14, 2);
        t.p[0] = pcm(46 /*Spiccato*/, 1, 100, 60, 140, 127, 1000);
        t.p[0].amp_vs = 40;
        t.p[0].gain_db = 12;
        t.volume_db = 0.f;
        applyFxPreset(t, 1, "Bright Pluck");
        addP(o, "Spiccato Steps", "Arps", 15, t);
    }
    {
        auto t = base(15, 12.f, 16, 2); // isolated C4 vel 100 was −45; +20 from volume
        t.p[0] = pcm(43 /*DanTranh*/, 1, 140, 0, 120, 127, 960);
        t.p[0].amp_s = 0;
        t.p[0].gain_db = 5; // remaining lift into −24..−18 (tuned on a fresh Engine)
        applyFxPreset(t, 1, "Mud Cut");
        addP(o, "Pluck Sequence", "Arps", 15, t);
    }
    {
        auto t = base(15, -8.f, 12, 2);
        t.p[0] = pcm(34 /*Harpsi*/, 1, 120, 0, 90, 108, 1000);
        t.p[0].amp_s = 0;
        addP(o, "Harpsi Run", "Arps", 15, t);
    }
    {
        auto t = base(15, -8.f, 18, 2);
        t.p[0] = va(kSaw, 880, 2, 90, 0, 80, 100);
        t.p[0].amp_s = 0;
        t.p[1] = va(kSquare, 800, 2, 100, 0, 90, 40, 12);
        t.p[1].amp_s = 0;
        applyFxPreset(t, 1, "Bright Pluck");
        addP(o, "Bright Steps", "Arps", 15, t);
    }
    {
        auto t = base(15, -8.f, 14, 2);
        t.p[0] = pcm(18 /*Kalimba*/, 1, 160, 700, 140, 112, 960);
        t.p[0].gain_db = 8;
        applyFxPreset(t, 1, "Scooped");
        addP(o, "Thumb Steps", "Arps", 15, t);
    }

    // ---- LoFi (5) ----
    {
        auto t = base(16, -8.f, 20, 2);
        t.p[0] = pcm(0 /*Upright*/, 4, 350, 600, 280, 100, 620);
        t.p[0].flt_type = kFltLPF3;
        applyFxPreset(t, 1, "Console Dust");
        addP(o, "Dusty Keys", "LoFi", 16, t);
    }
    {
        auto t = base(16, -7.f, 16, 2);
        t.p[0] = pcm(35 /*FMPiano*/, 6, 320, 500, 300, 108, 700);
        applyFxPreset(t, 1, "Toy Sampler");
        addP(o, "Toy Parlour", "LoFi", 16, t);
    }
    {
        auto t = base(16, -6.f, 18, 2);
        t.p[0] = pcm(47 /*Clavi*/, 4, 280, 400, 240, 100, 640);
        t.p[0].flt_type = kFltLPF3; t.p[0].cutoff = 500;
        applyFxPreset(t, 1, "Broken Radio");
        addP(o, "Broken Pavilion", "LoFi", 16, t);
    }
    {
        auto t = base(16, -6.f, 22, 2);
        t.p[0] = va(kSquare, 500, 8, 250, 700, 200, 100);
        t.p[0].pw = 20;
        applyFxPreset(t, 1, "Telephone");
        addP(o, "Telephone Hall", "LoFi", 16, t);
    }
    {
        auto t = base(16, -8.f, 20, 2);
        t.p[0] = pcm(2 /*SteelGtr*/, 4, 300, 400, 280, 108, 700);
        applyFxPreset(t, 1, "Twelve Bit Grit");
        applyFxPreset(t, 2, "Tape Kiss");
        addP(o, "Tape Porch", "LoFi", 16, t);
    }

    // ---- SynBrass (4) ----
    {
        auto t = base(17, -18.f, 26, 1);
        t.p[0] = pcm(57 /*SynBras*/, 30, 280, 850, 280, 90, 720);
        t.p[1] = pcm(57, 40, 300, 850, 300, 60, 680);
        t.p[1].fine = 8; t.p[0].amp_pan = -16; t.p[1].amp_pan = 18;
        applyFxPreset(t, 1, "Warm Body");
        addP(o, "Brass Ensemble", "SynBrass", 17, t);
    }
    {
        auto t = base(17, -8.f, 22, 1);
        t.p[0] = pcm(57, 40, 300, 880, 300, 108, 640);
        t.p[0].flt_type = kFltLPF3;
        addP(o, "Fanfare Soft", "SynBrass", 17, t);
    }
    {
        auto t = base(17, -20.f, 24, 1);
        t.p[0] = va(kSaw, 560, 35, 280, 850, 300, 80);
        t.p[1] = pcm(57, 50, 300, 850, 320, 50, 600);
        t.p[0].amp_pan = -20; t.p[1].amp_pan = 20;
        applyFxPreset(t, 1, "Parallel Grit");
        addP(o, "Analog Horns", "SynBrass", 17, t);
    }
    {
        auto t = base(17, -9.f, 28, 1);
        t.p[0] = pcm(57, 36, 300, 860, 300, 90, 700);
        t.p[1] = pcm(11 /*Trumpet*/, 20, 280, 800, 280, 50, 760);
        t.unison = true; t.unison_sz = 2; t.uni_det = 7;
        applyFxPreset(t, 1, "Doubler Shimmer");
        addP(o, "Wide Section", "SynBrass", 17, t);
    }

    // ---- EPiano (5) ----
    {
        auto t = base(18, -8.f, 24, 1);
        t.p[0] = pcm(54 /*TineEP*/, 3, 360, 500, 360, 110, 860);
        applyFxPreset(t, 1, "Warm Glue");
        applyFxPreset(t, 2, "Small Room");
        addP(o, "Tine Evening", "EPiano", 18, t);
    }
    {
        auto t = base(18, -8.f, 22, 2);
        t.p[0] = pcm(35 /*FMPiano*/, 4, 340, 550, 340, 110, 840);
        applyFxPreset(t, 1, "Warm Body");
        addP(o, "FM Parlour", "EPiano", 18, t);
    }
    {
        auto t = base(18, -8.f, 26, 1);
        t.p[0] = pcm(54, 4, 380, 520, 380, 100, 780);
        t.p[1] = va(kSine, 500, 80, 400, 500, 400, 28, -12);
        applyFxPreset(t, 1, "Air Lift");
        addP(o, "Suitcase Glow", "EPiano", 18, t);
    }
    {
        auto t = base(18, -8.f, 20, 2);
        t.p[0] = pcm(54, 3, 340, 600, 340, 110, 800);
        t.p[0].flt_type = kFltLPF3; t.p[0].cutoff = 680;
        applyFxPreset(t, 1, "Warm Glue");
        addP(o, "Warm Tine", "EPiano", 18, t);
    }
    {
        auto t = base(18, -8.f, 24, 1);
        t.p[0] = pcm(54, 3, 350, 550, 360, 108, 840);
        t.p[1] = pcm(32 /*Vibes*/, 8, 400, 300, 450, 30, 800, 12);
        applyFxPreset(t, 1, "Vintage Trem");
        addP(o, "Tremolo Tine", "EPiano", 18, t);
    }

    // ---- v0.5 showcase (NiNi Env4 / SlopeFilter / MultiSaw / StepLfo / DrumKit) ----
    {
        auto t = base(10, -8.f, 28, 1);
        t.p[0].on = true;
        t.p[0].osc_type = kOscMultiSaw;
        t.p[0].ssaw_det = 48;
        t.p[0].cutoff = 680;
        t.p[0].flt_type = kFltLPF;
        t.p[0].flt_slope = 1; // 18 dB
        t.p[0].amp_a = 80; t.p[0].amp_d = 400; t.p[0].amp_s = 900; t.p[0].amp_r = 480;
        t.p[0].amp_level = 95;
        applyFxPreset(t, 1, "Air Lift");
        addP(o, "Super Saw Pad", "Synths", 10, t);
    }
    {
        auto t = base(10, -8.f, 16, 2);
        t.p[0] = va(kSaw, 420, 8, 280, 700, 220, 100);
        t.p[0].flt_type = kFltLadder;
        t.p[0].flt_slope = 2; // 24 dB
        t.p[0].reso = 180;
        t.p[0].lfo1_shape = kLfoStep;
        t.p[0].lfo1_rate = 380;
        t.p[0].lfo1_filt = 70;
        t.p[0].lfo1_keytrig = true;
        addP(o, "Step Ladder", "Synths", 10, t);
    }
    {
        auto t = base(10, -9.f, 18, 2);
        t.p[0] = va(kSaw, 500, 12, 300, 750, 250, 95);
        t.p[0].lfo1_shape = kLfoChaos;
        t.p[0].lfo1_rate = 220;
        t.p[0].lfo1_filt = 55;
        t.p[0].lfo1_pitch = 12;
        t.p[0].lfo1_keytrig = true;
        applyFxPreset(t, 1, "Warm Glue");
        addP(o, "Chaos Walk", "Synths", 10, t);
    }
    {
        auto t = base(3, -8.f, 18, 2);
        t.p[0] = va(kTri2, 780, 4, 220, 700, 160, 100);
        t.p[0].flt_type = kFltLPF;
        t.p[0].flt_slope = 1;
        // Eco on this program: Tri2 Full is costly; one partial, Eco path.
        t.quality = 1;
        applyFxPreset(t, 1, "Warm Body");
        addP(o, "Tri2 Lead", "Leads", 3, t);
    }
    {
        auto t = base(11, -8.f, 8, 2);
        t.kit_id = 1;
        t.p[0].on = false;
        addP(o, "Acoustic Kit", "Perc", 11, t);
    }
    {
        auto t = base(11, -8.f, 10, 2);
        t.kit_id = 2;
        t.p[0].on = false;
        addP(o, "Percussion Rack", "Perc", 11, t);
    }
    {
        auto t = base(11, -8.f, 8, 2);
        t.kit_id = 3;
        t.p[0].on = false;
        addP(o, "Hat Closet", "Perc", 11, t);
    }
    {
        auto t = base(10, -8.f, 20, 2);
        t.p[0] = va(kSaw, 280, 6, 200, 200, 280, 100);
        t.p[0].flt_type = kFltLadder;
        t.p[0].flt_slope = 2; // 24 dB
        t.p[0].reso = 320;
        t.p[0].flt_depth = 58;
        t.p[0].flt_a = 8;
        t.p[0].flt_d = 520;
        t.p[0].flt_s = 80;
        t.p[0].flt_r = 280;
        t.p[0].cutoff = 200;
        addP(o, "Slope Sweep", "Synths", 10, t);
    }
    {
        auto t = base(10, -8.f, 14, 2);
        t.p[0] = va(kSquare, 700, 4, 180, 0, 80, 100);
        t.p[0].pw = 40;
        t.adsr_sw = false; // four-stage path (T2 not skipped)
        t.p[0].amp_s = 0;
        t.p[0].amp_d = 140;
        addP(o, "ADSR Snap", "Synths", 10, t);
    }

    // ---- v0.6 showcases: Junction, key/vel fades, aftertouch matrix ----
    {
        auto t = base(3, -9.f, 14, 0); // Lead, Light voice limit
        t.p[0] = va(kSaw, 420, 6, 220, 700, 180, 105);
        t.p[0].flt_type = kFltJunction;
        t.p[0].flt_slope = 2;
        t.p[0].reso = 420;
        t.p[0].flt_depth = 48;
        t.p[0].flt_a = 8; t.p[0].flt_d = 400; t.p[0].flt_s = 200; t.p[0].flt_r = 220;
        t.quality = 1; // Junction Eco (Full is ~4.5x Ladder)
        applyFxPreset(t, 1, "Warm Body");
        addP(o, "Junction Lead", "Leads", 3, t);
    }
    {
        auto t = base(2, -10.f, 20, 1);
        t.p[0] = va(kSaw, 280, 180, 400, 900, 420, 95);
        t.p[0].flt_type = kFltJunction;
        t.p[0].flt_slope = 1;
        t.p[0].reso = 280;
        t.p[0].flt_depth = 40;
        t.p[1] = va(kSaw, 320, 200, 400, 880, 450, 70, 12);
        t.p[1].flt_type = kFltJunction;
        t.p[1].flt_slope = 1;
        t.p[1].reso = 220;
        t.p[1].amp_pan = 18; t.p[0].amp_pan = -16;
        t.quality = 1; // Eco: two Junction voices
        t.rev_sw = true; t.rev_send = 28;
        addP(o, "Junction Pad", "Pads", 2, t);
    }
    {
        auto t = base(10, -9.f, 18, 2);
        t.p[0] = va(kSaw, 480, 8, 280, 800, 250, 100);
        t.p[0].klo = 0; t.p[0].khi = 72; t.p[0].kfade_hi = 24;
        t.p[1] = va(kTri, 620, 10, 300, 800, 250, 100);
        t.p[1].on = true;
        t.p[1].klo = 48; t.p[1].khi = 127; t.p[1].kfade_lo = 24;
        t.p[1].fine = 4;
        addP(o, "Key Crossfade", "Synths", 10, t);
    }
    {
        auto t = base(10, -9.f, 16, 2);
        t.p[0] = va(kSine, 700, 6, 250, 850, 200, 100);
        t.p[0].vlo = 1; t.p[0].vhi = 90; t.p[0].vfade_hi = 30;
        t.p[1] = va(kSaw, 500, 4, 200, 750, 160, 105);
        t.p[1].on = true;
        t.p[1].vlo = 50; t.p[1].vhi = 127; t.p[1].vfade_lo = 30;
        t.p[1].gain_db = 3;
        addP(o, "Vel Layers", "Synths", 10, t);
    }
    {
        auto t = base(3, -9.f, 16, 2);
        t.p[0] = va(kSaw, 360, 8, 280, 750, 200, 105);
        t.p[0].flt_type = kFltLPF;
        t.p[0].flt_slope = 2;
        t.p[0].reso = 260;
        t.p[0].cutoff = 360;
        t.mx_src[0] = kMxAft;
        t.mx_dst[0] = kMxDstCut;
        t.mx_sens[0] = 55;
        t.mx_dst2[0] = kMxDstReso;
        t.mx_sens2[0] = 30;
        t.soft_sens = 80;
        addP(o, "Aftertouch Wah", "Leads", 3, t);
    }

    // ---- v0.8 showcases: FXM colors, designed kit, tempo LFO, wah/slice ----
    {
        auto t = base(9, 0.f, 16, 1); // isolated C4 vel 100 was −29.7; +9 into −24..−18
        t.p[0] = pcm(11 /*Trumpet*/, 6, 280, 700, 320, 100, 880);
        t.p[0].fxm_on = true;
        t.p[0].fxm_color = 2; // Color 3 (odd harmonics)
        t.p[0].fxm_dep = 10;
        t.p[0].pcm_wave_r = 13; // Trombone as dual-mono R (bank is mono)
        t.p[0].amp_a = 8; t.p[0].amp_d = 400; t.p[0].amp_s = 700; t.p[0].amp_r = 280;
        t.p[0].cutoff = 900;
        t.quality = 1;
        addP(o, "FXM Prism", "Brass", 5, t);
    }
    {
        auto t = base(11, -8.f, 8, 2);
        t.kit_id = 4; // Studio
        t.p[0].on = false;
        // Six independent comps: kick, snare, hats, toms, cymbals, extras.
        t.kcomp[0].on = true; t.kcomp[0].thresh = 0.55f; t.kcomp[0].ratio = 0.65f;
        t.kcomp[0].atk = 0.45f; t.kcomp[0].rel = 0.40f; t.kcomp[0].mix = 0.85f; t.kcomp[0].gain = 0.40f;
        t.kcomp[1].on = true; t.kcomp[1].thresh = 0.58f; t.kcomp[1].ratio = 0.55f;
        t.kcomp[1].atk = 0.35f; t.kcomp[1].rel = 0.45f; t.kcomp[1].mix = 0.80f; t.kcomp[1].gain = 0.38f;
        t.kcomp[2].on = true; t.kcomp[2].thresh = 0.62f; t.kcomp[2].ratio = 0.40f;
        t.kcomp[2].atk = 0.25f; t.kcomp[2].rel = 0.35f; t.kcomp[2].mix = 0.70f; t.kcomp[2].gain = 0.36f;
        t.kcomp[3].on = true; t.kcomp[3].thresh = 0.60f; t.kcomp[3].ratio = 0.50f;
        t.kcomp[3].mix = 0.75f; t.kcomp[3].gain = 0.38f;
        t.kcomp[4].on = true; t.kcomp[4].thresh = 0.68f; t.kcomp[4].ratio = 0.35f;
        t.kcomp[4].mix = 0.55f;
        t.kcomp[5].on = true; t.kcomp[5].thresh = 0.65f; t.kcomp[5].ratio = 0.40f;
        t.kcomp[5].mix = 0.60f;
        addP(o, "Studio Kit", "Perc", 11, t);
    }
    {
        auto t = base(2, -13.f, 28, 1); // isolated C4 vel 100 was −28.9; +9 into −24..−18
        t.p[0] = va(kSaw, 420, 180, 500, 900, 520, 95);
        t.p[0].flt_type = kFltLPF;
        t.p[0].flt_slope = 1;
        t.p[0].lfo2_shape = kLfoStep;
        t.p[0].lfo2_sync = true;
        t.p[0].lfo2_rate = 400; // mid division
        t.p[0].lfo1_shape = kLfoSine;
        t.p[0].lfo1_fade_in = 420;
        t.p[0].lfo1_pitch = 8;
        t.p[0].lfo1_amp = 18;
        t.p[0].lfo1_pan = 35;
        t.p[0].step_pat = 5; // gate
        t.p[0].lfo2_pw = 0;
        t.p[1].on = true;
        t.p[1] = va(kSaw, 380, 200, 520, 880, 540, 80, 7);
        t.p[1].fine = 8;
        t.p[1].lfo2_sync = true;
        t.p[1].lfo2_shape = kLfoTri;
        t.p[1].lfo2_rate = 400;
        t.p[1].lfo1_filt = 30;
        // LFO2 was synced but routed nowhere, so 60 and 120 BPM sounded
        // identical. Route it to cutoff — the step/gate pattern is audible.
        t.mx_src[0] = kMxLfo2;
        t.mx_dst[0] = kMxDstCut;
        t.mx_sens[0] = 48;
        t.quality = 1;
        applyFxPreset(t, 1, "Ambient Wash");
        addP(o, "Clockwork Pad", "Pads", 2, t);
    }
    {
        auto t = base(3, -13.f, 12, 0); // Leads, no reverb; -1 dB inside -24..-18
        t.p[0] = va(kSaw, 480, 8, 280, 700, 200, 100);
        t.p[0].flt_type = kFltLPF;
        t.p[0].reso = 220;
        t.p[0].flt_vs = 20;
        applyFxPreset(t, 1, "Eighth Chop");
        t.quality = 1;
        addP(o, "Slice Lead", "Leads", 3, t);
    }

    return o;
}


// v1.1.0 programs. They use wave groups 60..81 and are appended after the
// 176 v1.0.x programs (never sorted into them), so every stored program
// index from v1.0.x still selects the same sound.
inline std::vector<FactoryPreset> makeFactoryV110() {
    std::vector<FactoryPreset> o;
    o.reserve(24);
    auto keys = [&](const char* n, int w, float d, float s, float r, float cut, float vol, float send) {
        auto t = base(18, vol, send, 2);
        t.p[0] = pcm(w, 2, d, s, r, 112, cut);
        t.p[0].flt_kf = 70;
        t.p[0].flt_vs = 30;
        addP(o, n, "Keys/EP", 18, t);
    };
    keys("Tine Room",      64, 900, 0,   420, 980, -7.f, 20);
    keys("Tine Velvet",    64, 900, 0,   520, 640, -7.f, 28);
    keys("Reed Club",      65, 800, 0,   360, 960, -7.f, 18);
    keys("Glass FM Keys",  66, 900, 0,   480, 1000, -8.f, 24);
    auto organ = [&](const char* n, int w, float send) {
        auto t = base(9, -9.f, send, 1);
        t.p[0] = pcm(w, 3, 200, 1000, 120, 108, 1000);
        addP(o, n, "Organ", 9, t);
    };
    organ("Wheel Drawbars", 67, 18);
    organ("Wheel Perc Jazz", 68, 14);
    auto bass = [&](const char* n, int w, float d, float s, float r, float cut) {
        auto t = base(4, -7.f, 0, 0);
        t.p[0] = pcm(w, 1, d, s, r, 112, cut);
        t.p[0].flt_vs = 25;
        addP(o, n, "Bass", 4, t);
    };
    bass("Finger Electric", 60, 900, 0,   160, 1000);
    bass("Muted Finger",    60, 260, 0,   90,  560);
    bass("Mono Analog Low", 69, 400, 800, 120, 900);
    bass("Growl Table",     70, 400, 850, 140, 1000);
    auto gtr = [&](const char* n, int w, float d, float s, float r, float cut, float send) {
        auto t = base(19, -8.f, send, 2);
        t.p[0] = pcm(w, 1, d, s, r, 110, cut);
        t.p[0].flt_vs = 20;
        addP(o, n, "Guitar", 19, t);
    };
    gtr("Clean Electric", 61, 1000, 0,   380, 1000, 22);
    gtr("Hollow Jazz Box",62, 1000, 0,   380, 820,  20);
    gtr("Drive Rhythm",   63, 400,  900, 200, 1000, 14);
    auto sus = [&](const char* n, int cat, const char* cn, int w, float a, float r, float cut, float send, float vol) {
        auto t = base(cat, vol, send, 1);
        t.p[0] = pcm(w, a, 400, 900, r, 108, cut);
        addP(o, n, cn, cat, t);
    };
    sus("Stacked Saw Lead", 3,  "Synth Lead", 71, 4,   260, 960,  12, -10.f);
    sus("Stacked Saw Pad",  2,  "Synth Pad",  72, 420, 900, 820,  32, -10.f);
    sus("Pulse Strings",    2,  "Synth Pad",  73, 260, 700, 860,  30, -9.f);
    sus("Vowel Table Pad",  13, "Choir/Vox",  74, 380, 900, 900,  32, -9.f);
    sus("Brass Synth Two",  17, "SynBrass",   75, 20,  260, 900,  20, -9.f);
    sus("Cycle Saw",        10, "Synth",      76, 4,   220, 900,  16, -11.f);
    sus("Cycle Square",     10, "Synth",      77, 4,   220, 820,  16, -11.f);
    sus("Cycle Formant",    13, "Choir/Vox",  78, 160, 500, 900,  26, -10.f);
    sus("Cycle Chip",       16, "LoFi",       79, 2,   160, 1000, 10, -12.f);
    sus("Cycle FM",         10, "Synth",      80, 4,   300, 940,  18, -11.f);
    sus("Cycle Overtone",   10, "Synth",      81, 60,  500, 880,  24, -11.f);
    // Level trims measured against the v1.0.x library (4-note C chord).
    for (auto& pr : o) {
        const std::string n = pr.name;
        if (n == "Finger Electric") pr.tone.volume_db += 4.f;
        else if (n == "Muted Finger") pr.tone.volume_db += 6.f;
        else if (n == "Reed Club" || n == "Stacked Saw Pad") pr.tone.volume_db += 3.f;
        else if (n == "Vowel Table Pad") pr.tone.volume_db += 4.f;
    }
    return o;
}

inline std::vector<FactoryPreset> organiseFactory() {
    auto o = makeFactory();
    for (auto& pr : o) {
        const int c = recategoriseProgram(pr.name, pr.cat_index);
        pr.cat_index = c;
        pr.category = catName(c);
        pr.tone.category = c;
    }
    std::stable_sort(o.begin(), o.end(), [](const FactoryPreset& a, const FactoryPreset& b) {
        return catBrowseRank(a.cat_index) < catBrowseRank(b.cat_index);
    });
    auto n = makeFactoryV110();
    for (auto& pr : n) { pr.category = catName(pr.cat_index); pr.tone.category = pr.cat_index; }
    std::stable_sort(n.begin(), n.end(), [](const FactoryPreset& a, const FactoryPreset& b) {
        return catBrowseRank(a.cat_index) < catBrowseRank(b.cat_index);
    });
    o.insert(o.end(), n.begin(), n.end());
    return o;
}

// v1.1.3: no duplicate sounds. These four programs were near-duplicates of an
// earlier program (summed normalised parameter difference under 0.6, see
// tools/near_dups.py) and are dropped from the library. Their samples and every
// other program are unchanged. Each maps to the program it duplicated, so old
// projects, host program numbers and the legacy name tables still resolve.
inline constexpr int kNumRemovedV113 = 4;
inline constexpr const char* kRemovedV113[kNumRemovedV113][2] = {
    {"Warm Landing",   "Low-Lamp Grand"},  // Piano, 0.49
    {"Square Fold",    "High Wire"},       // Synth vs Synth Lead, 0.53
    {"Spiccato Steps", "Spiccato Porch"},  // Arp vs Strings, 0.09
    {"Tine Velvet",    "Tine Room"},       // Keys/EP, 0.49
};
// Name of the program a (possibly removed) program now resolves to.
inline const char* canonicalProgramName(const char* name) {
    if (!name) return name;
    for (int i = 0; i < kNumRemovedV113; ++i)
        if (std::strcmp(name, kRemovedV113[i][0]) == 0) return kRemovedV113[i][1];
    return name;
}

// The v1.0.0..v1.1.2 program list (200 programs), kept for the index remap.
inline const std::vector<FactoryPreset>& factoryV112() {
    static const std::vector<FactoryPreset> v = organiseFactory();
    return v;
}
inline constexpr int kV112ProgramCount = 200;

#include "presets_v120.h"
#include "presets_v123.h"
#include "presets_zp500.h"
#include "presets_v134.h"
inline const std::vector<FactoryPreset>& factory() {
    static const std::vector<FactoryPreset> v = [] {
        std::vector<FactoryPreset> o;
        for (const auto& pr : factoryV112())
            if (canonicalProgramName(pr.name) == pr.name) o.push_back(pr);
        auto extra = makeFactoryV120();
        for (auto& pr : extra) { pr.category = catName(pr.cat_index); pr.tone.category = pr.cat_index; }
        o.insert(o.end(), extra.begin(), extra.end());
        // v1.2.6: the v1.2.3 library (130 programs recovered from the
        // shipped binary — see presets_v123.h) and the Zen-Plus 500
        // conversion (presets_zp500.h), appended in that order.
        auto v123 = makeFactoryV123();
        for (auto& pr : v123) { pr.category = catName(pr.cat_index); pr.tone.category = pr.cat_index; }
        o.insert(o.end(), v123.begin(), v123.end());
        auto zp = makeFactoryZP500();
        for (auto& pr : zp) { pr.category = catName(pr.cat_index); pr.tone.category = pr.cat_index; }
        o.insert(o.end(), zp.begin(), zp.end());
        // v1.3.4: 56 new programs in two appended categories (Acoustic
        // 20, Trap 21). Their browse ranks are last, so the sort below
        // places them after every v1.3.0 program: indices 0..925 are
        // unchanged and all earlier session remaps stay exact.
        auto v134 = makeFactoryV134();
        for (auto& pr : v134) { pr.category = catName(pr.cat_index); pr.tone.category = pr.cat_index; }
        o.insert(o.end(), v134.begin(), v134.end());
        // v1.3.0: the whole library is regrouped into category blocks.
        // Until now only the first 196 programs were category-sorted;
        // the v1.2.0 / v1.2.3 / Zen-Plus 500 blocks were appended in
        // authored order, so the Program list (and the host browser)
        // interleaved categories (548 category runs over 926 programs).
        // A stable sort by browse rank puts every program in exactly
        // one contiguous category block, keeping the within-category
        // order each block already had. No program's category or tone
        // changes. Session chunks from v1.1.3..v1.2.12 carry indices in
        // the old order and are remapped by name (mapV1212Program).
        std::stable_sort(o.begin(), o.end(), [](const FactoryPreset& a, const FactoryPreset& b) {
            return catBrowseRank(a.cat_index) < catBrowseRank(b.cat_index);
        });
        return o;
    }();
    return v;
}

// Index of a program by name (removed names resolve to their twin), or -1.
inline int programIndexByName(const char* name) {
    name = canonicalProgramName(name);
    const auto& fac = factory();
    for (int i = 0; i < (int)fac.size(); ++i)
        if (name && std::strcmp(fac[(size_t)i].name, name) == 0) return i;
    return -1;
}

// v1.1.2 program index (0..199) -> v1.1.3 index.
inline int mapV112Program(int i) {
    static const std::vector<int> m = [] {
        std::vector<int> v;
        for (const auto& pr : factoryV112()) v.push_back(programIndexByName(pr.name));
        return v;
    }();
    return (i >= 0 && i < (int)m.size()) ? m[(size_t)i] : -1;
}

// v1.2.12 program index (0..925) -> v1.3.0 index, by name through the
// fixed v1.2.12 order table (order_v1212.h). Every v1.1.3..v1.2.12
// session stores its program in the v1.2.12 order (later libraries only
// appended), so this one map covers them all.
inline int mapV1212Program(int i) {
    static const std::vector<int> m = [] {
        std::vector<int> v;
        for (int k = 0; k < kV1212ProgramCount; ++k)
            v.push_back(programIndexByName(kV1212ProgramOrder[k]));
        return v;
    }();
    return (i >= 0 && i < (int)m.size()) ? m[(size_t)i] : -1;
}

// Library: the programs of each category in program order.
inline const std::vector<std::vector<int>>& categoryMembers() {
    static const std::vector<std::vector<int>> v = [] {
        std::vector<std::vector<int>> o((size_t)kNumCats);
        const auto& fac = factory();
        for (int i = 0; i < (int)fac.size(); ++i)
            if (fac[(size_t)i].cat_index >= 0 && fac[(size_t)i].cat_index < kNumCats)
                o[(size_t)fac[(size_t)i].cat_index].push_back(i);
        return o;
    }();
    return v;
}
inline int maxCategorySize() {
    size_t n = 1;
    for (const auto& c : categoryMembers()) n = std::max(n, c.size());
    return (int)n;
}
inline int factoryCount() { return (int)factory().size(); }

// Program-menu labels: "Piano: River Ivory". The VST program name
// stays the original short name (24-char host limit, header readout).
inline const std::vector<std::string>& namesProgramList() {
    static std::vector<std::string> v;
    if (v.empty()) {
        const auto& fac = factory();
        v.reserve(fac.size());
        for (const auto& pr : fac) {
            v.emplace_back(std::string(pr.category ? pr.category : catName(pr.cat_index))
                           + ": " + (pr.name ? pr.name : ""));
        }
    }
    return v;
}

inline int firstProgramInCategory(int cat) {
    const auto& fac = factory();
    for (int i = 0; i < (int)fac.size(); ++i)
        if (fac[(size_t)i].cat_index == cat) return i;
    return -1;
}

} // namespace purezen
