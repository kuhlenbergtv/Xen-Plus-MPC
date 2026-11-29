#pragma once
// Tone / partial parameter block and a single visit() used to declare
// plugin parameters, flatten factory programs, and pull live values.
// Parameter 0 is always Volume. Append new fields at the END of visit()
// (and at the end of each partial block) so existing IDs stay stable.
#include "waves.h"
#include "catalog.h"
#include "userwaves.h"
#include "vendor/purezen-fx/presets.h"
#include <vector>
#include <string>
#include <cstdio>
#include <cmath>
#include <algorithm>
#include <cstring>

namespace purezen {

static_assert((int)(sizeof(kWaveGroupCats) / sizeof(kWaveGroupCats[0])) == kNumWaveGroups,
              "kWaveGroupCats must cover every wave group");

enum OscType  { kOscVA = 0, kOscPCM, kOscPcmSync, kOscMultiSaw, kOscNoise, kOscTypeCount };
enum VaWave   { kSaw = 0, kSquare, kTri, kSine, kRamp, kMovSaw, kTri2, kTri3, kSine2, kVaCount };
enum FltType  { kFltOff = 0, kFltLPF, kFltBPF, kFltHPF, kFltPeak, kFltLPF2, kFltLPF3,
                kFltLadder, kFltCascade, kFltOpen, kFltJunction, kFltCount };
enum LfoShape { kLfoSine = 0, kLfoTri, kLfoSawUp, kLfoSawDn, kLfoSqr, kLfoRandom,
                kLfoTrap, kLfoSH, kLfoChaos, kLfoVarSine, kLfoStep, kLfoCount };
enum StructMode { kStrOff = 0, kStrSync, kStrRing, kStrXmod };
enum MxSrc { kMxOff = 0, kMxMod, kMxBend, kMxVel, kMxKey, kMxLfo1, kMxLfo2, kMxFltEnv, kMxAmpEnv, kMxExpr, kMxAft, kMxPolyAft, kMxCc1, kMxCc2, kMxCc3, kMxStepLfo, kMxPitEnv, kMxRand, kMxSrcCount };
enum MxDst { kMxDstOff = 0, kMxDstPitch, kMxDstCut, kMxDstReso, kMxDstAmp, kMxDstPan, kMxDstPw, kMxDstLfoRate, kMxDstXmod, kMxDstLfo2Rate, kMxDstLfo1Dep, kMxDstLfo2Dep, kMxDstEnvA, kMxDstEnvD, kMxDstEnvR, kMxDstStruct, kMxDstEqLo, kMxDstEqMid, kMxDstEqHi,
    kMxDstMfx1P1, kMxDstMfx1P2, kMxDstMfx1P3, kMxDstMfx1P4,
    kMxDstMfx1P5, kMxDstMfx1P6, kMxDstMfx1P7, kMxDstMfx1P8,
    kMxDstMfx2P1, kMxDstMfx2P2, kMxDstMfx2P3, kMxDstMfx2P4,
    kMxDstMfx2P5, kMxDstMfx2P6, kMxDstMfx2P7, kMxDstMfx2P8,
    kMxDstCount };

inline const std::vector<std::string>& namesOsc() {
    static const std::vector<std::string> v{"VA","PCM","PCM Sync","MultiSaw","Noise"}; return v; }
inline const std::vector<std::string>& namesVa() {
    static const std::vector<std::string> v{"Saw","Square","Triangle","Sine","Ramp","Mov Saw","Tri 2","Tri 3","Sine 2"}; return v; }
inline const std::vector<std::string>& namesFlt() {
    static const std::vector<std::string> v{"Off","LPF","BPF","HPF","Peak","LPF 2","LPF 3","Ladder","Cascade","Open","Junction"}; return v; }
inline const std::vector<std::string>& namesSlope() {
    static const std::vector<std::string> v{"12 dB","18 dB","24 dB"}; return v; }
inline const std::vector<std::string>& namesLfo() {
    static const std::vector<std::string> v{"Sine","Tri","Saw Up","Saw Dn","Square","Random","Trapezoid","S&H","Chaos","Var Sine","Step"}; return v; }
inline const std::vector<std::string>& namesStruct() {
    static const std::vector<std::string> v{"Off","Sync","Ring","X-Mod"}; return v; }
inline const std::vector<std::string>& namesMode() {
    static const std::vector<std::string> v{"Poly","Mono"}; return v; }
inline const std::vector<std::string>& namesPrio() {
    static const std::vector<std::string> v{"Last","Loudest"}; return v; }
inline const std::vector<std::string>& namesVoiceLim() {
    static const std::vector<std::string> v{"Light","Mid","Heavy"}; return v; }
inline const std::vector<std::string>& namesFx() {
    static const std::vector<std::string> v{"Off","Chorus","Delay"}; return v; }
inline const std::vector<std::string>& namesRev() {
    static const std::vector<std::string> v{"Off","Hall","Room","Plate"}; return v; }
inline const std::vector<std::string>& namesMfx() {
    static const std::vector<std::string> v{
        "Off","Phase Lattice","Comb Sweep","Twin Rotor","Edge Drive",
        "Level Press","Tone Bands","Trem Pan","Carrier Ring",
        "Quant Crush","Bloom Chamber",
        "Wah Sweep","Slice Gate","Tape Echo","Pitch Shift","Gate Bloom"};
    return v; }
inline const std::vector<std::string>& namesPortoTy() {
    static const std::vector<std::string> v{"Rate","Time"}; return v; }
inline const std::vector<std::string>& namesMxSrc() {
    static const std::vector<std::string> v{"Off","ModWhl","Bend","Velocity","Key","LFO 1","LFO 2","Flt Env","Amp Env","Express","Aftertouch","Poly AT","CC 1","CC 2","CC 3","Step LFO","Pitch Env","Random"}; return v; }
inline const std::vector<std::string>& namesMxDst() {
    static const std::vector<std::string> v{"Off","Pitch","Cutoff","Reso","Amp","Pan","PW","LFO Rate","X-Mod","LFO2 Rate","LFO1 Dep","LFO2 Dep","Env Atk","Env Dec","Env Rel","Struct","EQ Low","EQ Mid","EQ High",
        "MFX1 P1","MFX1 P2","MFX1 P3","MFX1 P4","MFX1 P5","MFX1 P6","MFX1 P7","MFX1 P8",
        "MFX2 P1","MFX2 P2","MFX2 P3","MFX2 P4","MFX2 P5","MFX2 P6","MFX2 P7","MFX2 P8"}; return v; }
inline const std::vector<std::string>& namesWave() {
    static std::vector<std::string> v;
    static int appended = -1;  // user entries appended so far (-1 = unbuilt)
    if (appended < 0) {
        v.reserve((size_t)(kNumWaveGroups + user::count()));
        for (int i = 0; i < kNumWaveGroups; i++) {
            const int c = kWaveGroupCats[i];
            v.emplace_back(std::string(catName(c)) + ": " + kWaveGroupNames[i]);
        }
        appended = 0;
    }
    // v1.2.8: user samples append after the factory groups, in scan
    // order; their choice index IS their wave group id. Appending is
    // watermark-driven, not build-once: this list can be built early
    // (presets_v123.h's unflatten visitor builds it while factory()
    // is constructed), possibly before the user scan has run, so any
    // user waves known by the time of a later call are appended then.
    // With no user files the list is exactly the v1.2.7 list.
    while (appended < user::count()) {
        v.emplace_back(std::string(kUserCatName) + ": " + user::wave(appended)->name);
        ++appended;
    }
    return v;
}
inline const std::vector<std::string>& namesCat() {
    static std::vector<std::string> v;
    static bool user_appended = false;
    if (v.empty()) {
        v.reserve((size_t)kNumCats + 1);
        for (int i = 0; i < kNumCats; ++i) v.emplace_back(kCatNames[i]);
    }
    // v1.2.8: the user category (index kUserCat) exists only when
    // user samples were found at startup. Appended on any later call
    // too, not just at first build (see namesWave: this list may
    // first be built before the user scan has run). With no user
    // files the list is exactly the v1.2.7 list.
    if (!user_appended && user::count() > 0) {
        v.emplace_back(kUserCatName);
        user_appended = true;
    }
    return v;
}
inline const std::vector<std::string>& namesFxPreset() {
    static std::vector<std::string> v;
    if (v.empty()) {
        v.reserve((size_t)fx::kNumFxPresets + 1);
        v.emplace_back("Manual");
        for (int i = 0; i < fx::kNumFxPresets; ++i)
            v.emplace_back(fx::kFxPresets[i].name);
    }
    return v;
}

inline const std::vector<std::string>& namesQuality() {
    static const std::vector<std::string> v{"Full", "Eco"};
    return v;
}
inline const std::vector<std::string>& namesStretch() {
    static const std::vector<std::string> v{"Off", "Mild", "Medium", "Strong"};
    return v;
}
inline const std::vector<std::string>& namesBendMode() {
    static const std::vector<std::string> v{"Normal", "Catch", "Last", "CatchLast"};
    return v;
}
inline const std::vector<std::string>& namesDelayMode() {
    static const std::vector<std::string> v{"Normal", "Hold", "Key-Off", "Key-Off Dec"};
    return v;
}
inline const std::vector<std::string>& namesVelCrv() {
    static const std::vector<std::string> v{"Fixed","Linear","Soft","Hard","V.Soft","V.Hard","Late","Early"};
    return v;
}
inline const std::vector<std::string>& namesStepPat() {
    static const std::vector<std::string> v{
        "Up-Down 16","Up-Down 8","Ramp Up","Ramp Down","Pyramid",
        "Gate","Pulse","Alternate","Stairs","Zigzag"};
    return v;
}
inline const std::vector<std::string>& namesStepCrv() {
    static const std::vector<std::string> v{
        "Hold","Linear","Ease In","Ease Out","Cubic In","Cubic Out",
        "Smooth","Smoother","Delay Half","Delay 1/4","Delay 3/4",
        "Charge","Late Chg","Early Hold","Hold Lin","2-Stair",
        "3-Stair","4-Stair","Sine","Cos Fall","S Tight",
        "Overshoot","Undershoot","Rev Lin","Rev Ease","Up-Down",
        "Down-Up","Fast Clip","Short","Smooth 2","Pulse",
        "Edge","Charge 2","Charge 3","Cubic Mid","V","Tent"};
    return v;
}
inline const std::vector<std::string>& namesKit() {
    static const std::vector<std::string> v{"Off", "Acoustic", "Percussion", "Hats", "Studio"};
    return v;
}
inline const std::vector<std::string>& namesLfoTrig() {
    static const std::vector<std::string> v{"Legacy","Free","Key","Random"}; return v; }
inline const std::vector<std::string>& namesPanMode() {
    static const std::vector<std::string> v{"Fixed","Random","Alternate","Keyfollow"}; return v; }
inline const std::vector<std::string>& namesFxmColor() {
    static const std::vector<std::string> v{"Color 1","Color 2","Color 3","Color 4"}; return v; }
inline const std::vector<std::string>& namesCopyOp() {
    static const std::vector<std::string> v{"Off","Copy Part","Paste Part","Init Part","Copy Key","Paste Key","Init Key"}; return v; }
inline const std::vector<std::string>& namesAssign() {
    static const std::vector<std::string> v{"Multi","Single"}; return v; }
inline const std::vector<std::string>& namesKitFlt() {
    static const std::vector<std::string> v{"Off","LPF","BPF","HPF"}; return v; }
inline const std::vector<std::string>& namesWaveR() {
    static std::vector<std::string> v;
    if (v.empty()) {
        v.emplace_back("Off");
        for (const auto& n : namesWave()) v.push_back(n);
    }
    return v;
}
inline const std::vector<std::string>& namesPortoStart() {
    static const std::vector<std::string> v{"Current","Last"}; return v; }

struct PartialParams {
    bool  on = false;
    int   osc_type = kOscVA;
    int   va_wave  = kSaw;
    float gain_db  = 0;          // -18..12
    float pw       = 64;         // 0..127
    float pwm      = 0;          // -63..63
    bool  inv      = false;
    float ssaw_det = 16;         // 0..127
    int   pcm_wave = 0;
    float fxm_dep  = 0;          // 0..16
    int   coarse   = 0;          // -48..48
    float fine     = 0;          // -50..50
    int   oct      = 0;          // -3..3
    float delay_t  = 0;          // 0..1023
    float pit_depth= 0;          // -100..100
    float pit_a = 0, pit_d = 200, pit_s = 0, pit_r = 200;
    int   flt_type = kFltLPF;
    int   flt_slope= 0;          // 0=12,1=18,2=24
    float cutoff   = 800;        // 0..1023
    float reso     = 40;
    float hpf      = 0;
    float flt_depth= 20;         // -63..63
    float flt_a = 40, flt_d = 300, flt_s = 500, flt_r = 300;
    float flt_kf   = 100;        // -200..200
    float flt_vs   = 10;
    float amp_level= 100;        // 0..127
    float amp_pan  = 0;          // -64..63
    float amp_width= 0;
    float amp_a = 8, amp_d = 250, amp_s = 900, amp_r = 250;
    float amp_vs   = 50;         // -100..100
    int   lfo1_shape = kLfoSine;
    float lfo1_rate  = 200;
    bool  lfo1_sync  = false;
    float lfo1_pitch = 0, lfo1_filt = 0, lfo1_amp = 0;
    bool  lfo1_keytrig = true;
    int   lfo2_shape = kLfoSine;
    float lfo2_rate  = 150;
    float lfo2_pw    = 0;
    int   klo = 0, khi = 127, vlo = 1, vhi = 127;

    // v0.6 append-only (declared in visitV06, after the 346 existing params).
    // Defaults keep existing programs sounding the same.
    bool  eq_on = false;
    float eq_lo_hz = 250.f, eq_lo_db = 0.f;
    float eq_mid_hz = 1000.f, eq_mid_q = 1.f, eq_mid_db = 0.f;
    float eq_hi_hz = 4000.f, eq_hi_db = 0.f;
    int   kfade_lo = 0, kfade_hi = 0, vfade_lo = 0, vfade_hi = 0;
    int   delay_mode = 0;     // PartialDelay::Normal
    bool  delay_sync = false;
    float rand_pit = 0;       // 0..1200 cents
    int   ssaw_n = 7;         // 1..9, default 7 (v0.5 hard-coded)
    float ssaw_mix = 0.55f;   // 0..1, default 0.55 (v0.5 hard-coded)
    int   step_pat = 0;       // 0 = 16-step up-down (v0.5 intended table)
    int   step_crv = 1;       // linear, matching v0.5 kCur
    int   step_len = 16;
    bool  oneshot = false;    // PCM/amp one-shot; v0.5 forced this off
    bool  env_ext = false;    // false: setupAdsr from a/d/s/r (existing sound)
    float amp_t1 = 8, amp_t2 = 250, amp_t3 = 250, amp_t4 = 250;
    float amp_l1 = 1023, amp_l2 = 1023, amp_l3 = 900;
    int   amp_vel_crv = 0;    // 0 = FIXED (v0.5)
    float amp_time_kf = 0, amp_t1_vs = 0, amp_t4_vs = 0;
    float flt_t1 = 40, flt_t2 = 300, flt_t3 = 300, flt_t4 = 300;
    float flt_l1 = 1023, flt_l2 = 1023, flt_l3 = 500;
    float pit_t1 = 0, pit_t2 = 200, pit_t3 = 200, pit_t4 = 200;
    float pit_l0 = 0, pit_l1 = 0, pit_l2 = 0, pit_l3 = 0, pit_l4 = 0;

    // v0.8 append-only. Defaults keep v0.5/v0.6/v0.7 programs bit-identical.
    float pit_kf = 0;
    float lfo1_fade_in = 0, lfo1_fade_out = 0;
    float lfo1_offset = 0;
    float lfo1_rate_kf = 0;
    int   lfo1_trig = 0;
    bool  lfo2_sync = false;
    float lfo2_fade_in = 0, lfo2_fade_out = 0;
    float lfo2_offset = 0;
    float lfo2_rate_kf = 0;
    int   lfo2_trig = 0;
    float lfo1_pan = 0;
    float lfo1_pstep = 0;
    bool  fxm_on = false;
    int   fxm_color = 0;
    int   pcm_wave_r = 0;
    int   pan_mode = 0;
    float pan_rand = 0, pan_kf = 0;
    float bias_lvl = 0, bias_pos = 0;
    bool  damper_free = false;
    bool  recv_bend = true, recv_expr = true, recv_hold = true, recv_redamper = false;
    float reso_vs = 0;
    int   step_idx = 0;
    float step_val = 0;
    int   step_crv_ed = 1;
    bool  step_custom = false;
    float step_v[16] {};
    int   step_c[16] {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1};
};

struct ToneParams {
    float volume_db   = -8.0f;
    float rev_send    = 24;
    float cutoff_mac  = 0;       // -512..512
    float reso_mac    = 0;
    float attack_mac  = 0;       // -200..200
    float release_mac = 0;
    float vibrato     = 0;       // 0..127
    int   mode        = 0;       // poly/mono
    bool  unison      = false;
    int   unison_sz   = 2;
    float uni_det     = 12;
    bool  legato      = false;
    bool  porto       = false;
    float porto_t     = 80;
    int   porto_ty    = 0;
    float bend_r      = 2;
    int   voice_lim   = 1;       // Mid
    int   part_sel    = 1;
    float tune        = 440;
    bool  fx_sw       = false;
    int   fx_type     = 1;       // Chorus listed, off by switch
    float fx_p1 = 200, fx_p2 = 40, fx_p3 = 48, fx_p4 = 50;
    bool  rev_sw      = true;
    int   rev_type    = 1;       // Hall
    float rev_time    = 420;
    float rev_damp    = 48;
    float tone_level  = 120;
    float tone_pan    = 0;
    bool  adsr_sw     = true;
    int   struct12    = 0;
    float struct12_dep= 0;
    int   struct34    = 0;
    float struct34_dep= 0;
    int   prio        = 0;
    float analog      = 0;
    int   category    = 0;
    int   mx_src[4]   = {0,0,0,0};
    int   mx_dst[4]   = {0,0,0,0};
    float mx_sens[4]  = {0,0,0,0};
    // v0.2 MFX slots — appended so v0.1 IDs and chunks stay valid.
    // type 0 = Off, 1..10 = Phase Lattice … Bloom Chamber. p[] is 0..1.
    bool  mfx1_sw     = false;
    int   mfx1_type   = 0;
    float mfx1_p[11]  = {0.5f,0.5f,0.5f,0.5f,0.5f,0.5f,0.5f,0.5f,0.5f,0.5f,0.5f};
    bool  mfx2_sw     = false;
    int   mfx2_type   = 0;
    float mfx2_p[11]  = {0.5f,0.5f,0.5f,0.5f,0.5f,0.5f,0.5f,0.5f,0.5f,0.5f,0.5f};
    // v0.3 MFX factory-preset selectors — append-only (0 = Manual).
    int   mfx1_preset = 0;
    int   mfx2_preset = 0;
    // v0.4 Quality — append-only. 0 = Full (unchanged), 1 = Eco (cheaper
    // unison and fewer partials). Existing chunks stay at Full.
    int   quality     = 0;
    // v0.5 Kit — append-only VST param at index 292 (0 = tone).
    // Older chunks without this field stay at 0 (tone mode).
    // 1 = acoustic kit, 2 = percussion, 3 = hats + extras.
    int   kit_id      = 0;

    // v0.6 globals — append-only, declared in visitV06 after the 53-param
    // edit buffer (indices 346+). Defaults leave existing programs unchanged.
    int   mx_dst2[4]  = {0,0,0,0};
    float mx_sens2[4] = {0,0,0,0};
    int   mx_dst3[4]  = {0,0,0,0};
    float mx_sens3[4] = {0,0,0,0};
    int   mx_dst4[4]  = {0,0,0,0};
    float mx_sens4[4] = {0,0,0,0};
    int   mx_cc[3]    = {1, 71, 74}; // kCc1..kCc3; Express stays CC11
    int   stretch     = 0;
    float stereo_det  = 0;    // 0..50 cents
    float soft_sens   = 0;    // 0..100; 0 = CC67 has no effect
    int   bend_mode   = 0;    // Normal
    float fine_up     = 0, fine_dn = 0;
    bool  phase_lock  = false;
    bool  phase_reset = true; // matches today's per-partial reset to 0
    float kit_comp    = 0;    // 0 = off (existing kit sound), 0..1 amount

    // v0.8 globals — declared in visitV08 after the v0.6 edit buffer.
    float bend_up = -1.f, bend_dn = -1.f;
    float struct12_dep2 = 0, struct34_dep2 = 0;
    int   legato_int = 0;
    int   porto_start = 0;
    bool  pcm_uni_cap = false;
    bool  slope24_lim = false;
    int   kit_key = 60;
    bool  midi_learn = false;
    bool  clear_learn = false;
    bool  pc_enable = true;
    int   user_slot = 0;
    bool  user_save = false;
    bool  user_load = false;
    int   copy_op = 0;
    int   step_lfo_sel = 1;
    struct KitCompP {
        bool  on = false;
        float thresh = 0.70f, ratio = 0.50f, atk = 0.667f, rel = 0.451f;
        float knee = 0.20f, gain = 12.0f/36.0f, mix = 1.00f;
    } kcomp[6];
    struct KitKeyState {
        bool  user = false;
        float level = 127, pan = 0, fine = 0, decay = 400;
        int   keyOffset = 0, muteGroup = 0, output = 0, compBus = 0;
        bool  oneshot = true;
        int   assign = 0;
        int   fltType = 0, fltSlope = 0;
        float cutoff = 1023, reso = 0, fltDepth = 0;
        bool  eqOn = false;
        float eqLoDb = 0, eqMidDb = 0, eqHiDb = 0;
        float atkOff = 0, decOff = 0, relOff = 0;
        int   wave = 0;
        float gain_db = 0;
    } kit_ed, kit_keys[88];

    PartialParams p[4];

    ToneParams() { p[0].on = true; }
};

// Visitor hooks. Declare / Flatten / Pull implement these.
// `choice` labels may be ignored by Flatten and Pull (pass the same lists).
template <typename V>
void visitParams(V& v, ToneParams& t) {
    v.f ("volume",      "Volume",     -24.f,  12.f,  t.volume_db,   "dB", 1);
    v.f ("rev_send",    "Rev Send",     0.f, 127.f,  t.rev_send,    "",   0);
    v.f ("cutoff",      "Cutoff",    -512.f, 512.f,  t.cutoff_mac,  "",   0);
    v.f ("reso",        "Reso",      -200.f, 200.f,  t.reso_mac,    "",   0);
    v.f ("attack",      "Attack",    -200.f, 200.f,  t.attack_mac,  "",   0);
    v.f ("release",     "Release",   -200.f, 200.f,  t.release_mac, "",   0);
    v.f ("vibrato",     "Vibrato",      0.f, 127.f,  t.vibrato,     "",   0);
    v.c ("mode",        "Mode",      namesMode(),    t.mode);
    v.b ("unison",      "Unison",                    t.unison);
    v.i ("unison_sz",   "Uni Size",     2,     8,    t.unison_sz,   "");
    v.f ("uni_det",     "Uni Det",      0.f, 100.f,  t.uni_det,     "",   0);
    v.b ("legato",      "Legato",                    t.legato);
    v.b ("porto",       "Porto",                     t.porto);
    v.f ("porto_t",     "Porto Time",   0.f,1023.f,  t.porto_t,     "",   0);
    v.c ("porto_ty",    "Porto Type", namesPortoTy(), t.porto_ty);
    v.f ("bend_r",      "Bend Rng",     0.f,  48.f,  t.bend_r,      "st", 0);
    v.c ("voice_lim",   "Voices",    namesVoiceLim(), t.voice_lim);
    v.i ("part_sel",    "Partial",      1,     4,    t.part_sel,    "");
    v.f ("tune",        "Tune",       415.f, 466.f,  t.tune,        "Hz", 1);
    v.b ("fx_sw",       "FX",                        t.fx_sw);
    v.c ("fx_type",     "FX Type",   namesFx(),      t.fx_type);
    v.f ("fx_p1",       "FX Rate",      0.f,1023.f,  t.fx_p1,       "",   0);
    v.f ("fx_p2",       "FX Depth",     0.f, 127.f,  t.fx_p2,       "",   0);
    v.f ("fx_p3",       "FX Mix",       0.f, 127.f,  t.fx_p3,       "",   0);
    v.f ("fx_p4",       "FX Tone",      0.f, 127.f,  t.fx_p4,       "",   0);
    v.b ("rev_sw",      "Rev",                       t.rev_sw);
    v.c ("rev_type",    "Rev Type",  namesRev(),     t.rev_type);
    v.f ("rev_time",    "Rev Time",     0.f,1023.f,  t.rev_time,    "",   0);
    v.f ("rev_damp",    "Rev Damp",     0.f, 127.f,  t.rev_damp,    "",   0);
    v.f ("tone_level",  "Tone Lvl",     0.f, 127.f,  t.tone_level,  "",   0);
    v.f ("tone_pan",    "Tone Pan",   -64.f,  63.f,  t.tone_pan,    "",   0);
    v.b ("adsr_sw",     "ADSR",                      t.adsr_sw);
    v.c ("struct12",    "Str 1-2",   namesStruct(),  t.struct12);
    v.f ("struct12_dep","Str12 Dep",    0.f, 127.f,  t.struct12_dep, "",  0);
    v.c ("struct34",    "Str 3-4",   namesStruct(),  t.struct34);
    v.f ("struct34_dep","Str34 Dep",    0.f, 127.f,  t.struct34_dep, "",  0);
    v.c ("prio",        "Priority",  namesPrio(),    t.prio);
    v.f ("analog",      "Analog",       0.f, 127.f,  t.analog,      "",   0);
    v.c ("category",    "Category",  namesCat(),     t.category);
    for (int m = 0; m < 4; m++) {
        char id[32], nm[16];
        std::snprintf(id, sizeof(id), "mx%d_src", m+1);
        std::snprintf(nm, sizeof(nm), "Mx%d Src", m+1);
        v.c(id, nm, namesMxSrc(), t.mx_src[m]);
        std::snprintf(id, sizeof(id), "mx%d_dst", m+1);
        std::snprintf(nm, sizeof(nm), "Mx%d Dst", m+1);
        v.c(id, nm, namesMxDst(), t.mx_dst[m]);
        std::snprintf(id, sizeof(id), "mx%d_sens", m+1);
        std::snprintf(nm, sizeof(nm), "Mx%d Sens", m+1);
        v.f(id, nm, -63.f, 63.f, t.mx_sens[m], "", 0);
    }

    for (int i = 0; i < 4; i++) {
        auto& p = t.p[i];
        char id[40], nm[16];
        auto nid = [&](const char* s) {
            std::snprintf(id, sizeof(id), "p%d_%s", i+1, s); return (const char*)id;
        };
        auto nn = [&](const char* s) {
            std::snprintf(nm, sizeof(nm), "P%d %s", i+1, s); return (const char*)nm;
        };
        // Copies of the formatted strings — snprintf reuses buffers, so
        // we materialise each name before the next call.
        char id1[40], n1[16];
#define PZ_IDS(suf, lab) \
        std::snprintf(id1, sizeof(id1), "p%d_%s", i+1, suf); \
        std::snprintf(n1,  sizeof(n1),  "P%d %s", i+1, lab);

        PZ_IDS("sw", "On");          v.b(id1, n1, p.on);
        PZ_IDS("osc_type", "Osc");   v.c(id1, n1, namesOsc(), p.osc_type);
        PZ_IDS("va_wave", "Wave");   v.c(id1, n1, namesVa(), p.va_wave);
        PZ_IDS("gain", "Gain");      v.f(id1, n1, -18.f, 12.f, p.gain_db, "dB", 0);
        PZ_IDS("pw", "PW");          v.f(id1, n1, 0.f, 127.f, p.pw, "", 0);
        PZ_IDS("pwm", "PWM");        v.f(id1, n1, -63.f, 63.f, p.pwm, "", 0);
        PZ_IDS("inv", "Invert");     v.b(id1, n1, p.inv);
        PZ_IDS("ssaw_det", "Detune");v.f(id1, n1, 0.f, 127.f, p.ssaw_det, "", 0);
        PZ_IDS("pcm_wave", "PCM");   v.c(id1, n1, namesWave(), p.pcm_wave);
        PZ_IDS("fxm_dep", "FXM");    v.f(id1, n1, 0.f, 16.f, p.fxm_dep, "", 1);
        PZ_IDS("coarse", "Coarse");  v.i(id1, n1, -48, 48, p.coarse, "st");
        PZ_IDS("fine", "Fine");      v.f(id1, n1, -50.f, 50.f, p.fine, "ct", 1);
        PZ_IDS("oct", "Octave");     v.i(id1, n1, -3, 3, p.oct, "");
        PZ_IDS("delay_t", "Delay");  v.f(id1, n1, 0.f, 1023.f, p.delay_t, "", 0);
        PZ_IDS("pit_depth","Pit Dep");v.f(id1, n1, -100.f, 100.f, p.pit_depth, "", 0);
        PZ_IDS("pit_a", "Pit A");    v.f(id1, n1, 0.f, 1023.f, p.pit_a, "", 0);
        PZ_IDS("pit_d", "Pit D");    v.f(id1, n1, 0.f, 1023.f, p.pit_d, "", 0);
        PZ_IDS("pit_s", "Pit S");    v.f(id1, n1, -511.f, 511.f, p.pit_s, "", 0);
        PZ_IDS("pit_r", "Pit R");    v.f(id1, n1, 0.f, 1023.f, p.pit_r, "", 0);
        PZ_IDS("flt_type", "Filter");v.c(id1, n1, namesFlt(), p.flt_type);
        PZ_IDS("flt_slope","Slope"); v.c(id1, n1, namesSlope(), p.flt_slope);
        PZ_IDS("cutoff", "Cutoff");  v.f(id1, n1, 0.f, 1023.f, p.cutoff, "", 0);
        PZ_IDS("reso", "Reso");      v.f(id1, n1, 0.f, 1023.f, p.reso, "", 0);
        PZ_IDS("hpf", "HPF");        v.f(id1, n1, 0.f, 1023.f, p.hpf, "", 0);
        PZ_IDS("flt_depth","Flt Dep");v.f(id1, n1, -63.f, 63.f, p.flt_depth, "", 0);
        PZ_IDS("flt_a", "Flt A");    v.f(id1, n1, 0.f, 1023.f, p.flt_a, "", 0);
        PZ_IDS("flt_d", "Flt D");    v.f(id1, n1, 0.f, 1023.f, p.flt_d, "", 0);
        PZ_IDS("flt_s", "Flt S");    v.f(id1, n1, 0.f, 1023.f, p.flt_s, "", 0);
        PZ_IDS("flt_r", "Flt R");    v.f(id1, n1, 0.f, 1023.f, p.flt_r, "", 0);
        PZ_IDS("flt_kf", "Flt KF");  v.f(id1, n1, -200.f, 200.f, p.flt_kf, "", 0);
        PZ_IDS("flt_vs", "Flt Vel"); v.f(id1, n1, -100.f, 100.f, p.flt_vs, "", 0);
        PZ_IDS("amp_level","Level"); v.f(id1, n1, 0.f, 127.f, p.amp_level, "", 0);
        PZ_IDS("amp_pan", "Pan");    v.f(id1, n1, -64.f, 63.f, p.amp_pan, "", 0);
        PZ_IDS("amp_width","Width"); v.f(id1, n1, 0.f, 100.f, p.amp_width, "", 0);
        PZ_IDS("amp_a", "Attack");   v.f(id1, n1, 0.f, 1023.f, p.amp_a, "", 0);
        PZ_IDS("amp_d", "Decay");    v.f(id1, n1, 0.f, 1023.f, p.amp_d, "", 0);
        PZ_IDS("amp_s", "Sustain");  v.f(id1, n1, 0.f, 1023.f, p.amp_s, "", 0);
        PZ_IDS("amp_r", "Release");  v.f(id1, n1, 0.f, 1023.f, p.amp_r, "", 0);
        PZ_IDS("amp_vs", "Amp Vel"); v.f(id1, n1, -100.f, 100.f, p.amp_vs, "", 0);
        PZ_IDS("lfo1_shape","LFO1"); v.c(id1, n1, namesLfo(), p.lfo1_shape);
        PZ_IDS("lfo1_rate","LFO1 Rt");v.f(id1, n1, 0.f, 1023.f, p.lfo1_rate, "", 0);
        PZ_IDS("lfo1_sync","LFO1Sync");v.b(id1, n1, p.lfo1_sync);
        PZ_IDS("lfo1_pitch","LFO1Pit");v.f(id1, n1, -100.f, 100.f, p.lfo1_pitch, "", 0);
        PZ_IDS("lfo1_filt","LFO1Flt");v.f(id1, n1, -100.f, 100.f, p.lfo1_filt, "", 0);
        PZ_IDS("lfo1_amp","LFO1Amp");v.f(id1, n1, -100.f, 100.f, p.lfo1_amp, "", 0);
        PZ_IDS("lfo1_keytrig","LFO1Key");v.b(id1, n1, p.lfo1_keytrig);
        PZ_IDS("lfo2_shape","LFO2"); v.c(id1, n1, namesLfo(), p.lfo2_shape);
        PZ_IDS("lfo2_rate","LFO2 Rt");v.f(id1, n1, 0.f, 1023.f, p.lfo2_rate, "", 0);
        PZ_IDS("lfo2_pw","LFO2 PW"); v.f(id1, n1, -63.f, 63.f, p.lfo2_pw, "", 0);
        PZ_IDS("klo", "Key Lo");     v.i(id1, n1, 0, 127, p.klo, "");
        PZ_IDS("khi", "Key Hi");     v.i(id1, n1, 0, 127, p.khi, "");
        PZ_IDS("vlo", "Vel Lo");     v.i(id1, n1, 1, 127, p.vlo, "");
        PZ_IDS("vhi", "Vel Hi");     v.i(id1, n1, 1, 127, p.vhi, "");
#undef PZ_IDS
    }

    // v0.2 MFX — append-only. v0.1 state chunks key parameters by id, so
    // the original 263 entries load unchanged and these stay at defaults.
    v.b ("mfx1_sw",   "M1 On",                   t.mfx1_sw);
    v.c ("mfx1_type", "M1 Type",  namesMfx(),    t.mfx1_type);
    for (int k = 0; k < 11; k++) {
        char id[24], nm[16];
        std::snprintf(id, sizeof(id), "mfx1_p%d", k+1);
        std::snprintf(nm, sizeof(nm), "M1 P%d", k+1);
        v.f(id, nm, 0.f, 1.f, t.mfx1_p[k], "", 3);
    }
    v.b ("mfx2_sw",   "M2 On",                   t.mfx2_sw);
    v.c ("mfx2_type", "M2 Type",  namesMfx(),    t.mfx2_type);
    for (int k = 0; k < 11; k++) {
        char id[24], nm[16];
        std::snprintf(id, sizeof(id), "mfx2_p%d", k+1);
        std::snprintf(nm, sizeof(nm), "M2 P%d", k+1);
        v.f(id, nm, 0.f, 1.f, t.mfx2_p[k], "", 3);
    }
    // v0.3 MFX presets — append-only. v0.1/v0.2 chunks stay at Manual (0).
    v.c ("mfx1_preset", "M1 Preset", namesFxPreset(), t.mfx1_preset);
    v.c ("mfx2_preset", "M2 Preset", namesFxPreset(), t.mfx2_preset);
    // v0.4 Quality — append-only. v0.1–v0.3 chunks stay at Full (0).
    v.c ("quality",     "Quality",   namesQuality(),  t.quality);
    // v0.5 Kit — append-only. Older chunks stay in tone mode (Off).
    v.c ("kit_id",      "Kit",       namesKit(),      t.kit_id);
}

// v0.5 edit-buffer for the TONE Partial selector. Same 53 fields as one
// visitParams partial, in the same order, so index-offset maps 1:1 onto
// P1..P4. Not called from flatten() / chunks — Declare-only in the plugin.
template<typename V>
void visitEditPartial(V& v, PartialParams& p) {
    v.b("e_sw",        "Part On",      p.on);
    v.c("e_osc_type",  "Part Osc",     namesOsc(), p.osc_type);
    v.c("e_va_wave",   "Part Wave",    namesVa(), p.va_wave);
    v.f("e_gain",      "Part Gain",    -18.f, 12.f, p.gain_db, "dB", 0);
    v.f("e_pw",        "Part PW",      0.f, 127.f, p.pw, "", 0);
    v.f("e_pwm",       "Part PWM",     -63.f, 63.f, p.pwm, "", 0);
    v.b("e_inv",       "Part Invert",  p.inv);
    v.f("e_ssaw_det",  "Part Detune",  0.f, 127.f, p.ssaw_det, "", 0);
    v.c("e_pcm_wave",  "Part PCM",     namesWave(), p.pcm_wave);
    v.f("e_fxm_dep",   "Part FXM",     0.f, 16.f, p.fxm_dep, "", 1);
    v.i("e_coarse",    "Part Coarse",  -48, 48, p.coarse, "st");
    v.f("e_fine",      "Part Fine",    -50.f, 50.f, p.fine, "ct", 1);
    v.i("e_oct",       "Part Octave",  -3, 3, p.oct, "");
    v.f("e_delay_t",   "Part Delay",   0.f, 1023.f, p.delay_t, "", 0);
    v.f("e_pit_depth", "Part Pit Dep", -100.f, 100.f, p.pit_depth, "", 0);
    v.f("e_pit_a",     "Part Pit A",   0.f, 1023.f, p.pit_a, "", 0);
    v.f("e_pit_d",     "Part Pit D",   0.f, 1023.f, p.pit_d, "", 0);
    v.f("e_pit_s",     "Part Pit S",   -511.f, 511.f, p.pit_s, "", 0);
    v.f("e_pit_r",     "Part Pit R",   0.f, 1023.f, p.pit_r, "", 0);
    v.c("e_flt_type",  "Part Filter",  namesFlt(), p.flt_type);
    v.c("e_flt_slope", "Part Slope",   namesSlope(), p.flt_slope);
    v.f("e_cutoff",    "Part Cutoff",  0.f, 1023.f, p.cutoff, "", 0);
    v.f("e_reso",      "Part Reso",    0.f, 1023.f, p.reso, "", 0);
    v.f("e_hpf",       "Part HPF",     0.f, 1023.f, p.hpf, "", 0);
    v.f("e_flt_depth", "Part Flt Dep", -63.f, 63.f, p.flt_depth, "", 0);
    v.f("e_flt_a",     "Part Flt A",   0.f, 1023.f, p.flt_a, "", 0);
    v.f("e_flt_d",     "Part Flt D",   0.f, 1023.f, p.flt_d, "", 0);
    v.f("e_flt_s",     "Part Flt S",   0.f, 1023.f, p.flt_s, "", 0);
    v.f("e_flt_r",     "Part Flt R",   0.f, 1023.f, p.flt_r, "", 0);
    v.f("e_flt_kf",    "Part Flt KF",  -200.f, 200.f, p.flt_kf, "", 0);
    v.f("e_flt_vs",    "Part Flt Vel", -100.f, 100.f, p.flt_vs, "", 0);
    v.f("e_amp_level", "Part Level",   0.f, 127.f, p.amp_level, "", 0);
    v.f("e_amp_pan",   "Part Pan",     -64.f, 63.f, p.amp_pan, "", 0);
    v.f("e_amp_width", "Part Width",   0.f, 100.f, p.amp_width, "", 0);
    v.f("e_amp_a",     "Part Attack",  0.f, 1023.f, p.amp_a, "", 0);
    v.f("e_amp_d",     "Part Decay",   0.f, 1023.f, p.amp_d, "", 0);
    v.f("e_amp_s",     "Part Sustain", 0.f, 1023.f, p.amp_s, "", 0);
    v.f("e_amp_r",     "Part Release", 0.f, 1023.f, p.amp_r, "", 0);
    v.f("e_amp_vs",    "Part Amp Vel", -100.f, 100.f, p.amp_vs, "", 0);
    v.c("e_lfo1_shape","Part LFO1",    namesLfo(), p.lfo1_shape);
    v.f("e_lfo1_rate", "Part LFO1 Rt", 0.f, 1023.f, p.lfo1_rate, "", 0);
    v.b("e_lfo1_sync", "Part LFO1Sync",p.lfo1_sync);
    v.f("e_lfo1_pitch","Part LFO1Pit", -100.f, 100.f, p.lfo1_pitch, "", 0);
    v.f("e_lfo1_filt", "Part LFO1Flt", -100.f, 100.f, p.lfo1_filt, "", 0);
    v.f("e_lfo1_amp",  "Part LFO1Amp", -100.f, 100.f, p.lfo1_amp, "", 0);
    v.b("e_lfo1_keytrig","Part LFO1Key", p.lfo1_keytrig);
    v.c("e_lfo2_shape","Part LFO2",    namesLfo(), p.lfo2_shape);
    v.f("e_lfo2_rate", "Part LFO2 Rt", 0.f, 1023.f, p.lfo2_rate, "", 0);
    v.f("e_lfo2_pw",   "Part LFO2 PW", -63.f, 63.f, p.lfo2_pw, "", 0);
    v.i("e_klo",       "Part Key Lo",  0, 127, p.klo, "");
    v.i("e_khi",       "Part Key Hi",  0, 127, p.khi, "");
    v.i("e_vlo",       "Part Vel Lo",  1, 127, p.vlo, "");
    v.i("e_vhi",       "Part Vel Hi",  1, 127, p.vhi, "");
}

// v0.6 append-only block. Declared AFTER the 53-param edit buffer so
// indices 0–345 stay exactly as in v0.5. visitV06Tone then four
// visitV06Partial blocks, then (Declare-only) visitEditV06.
inline constexpr int kCoreCount_      = 293; // visitParams: 0..292
inline constexpr int kEditCount_      = 53;  // visitEditPartial: 293..345
inline constexpr int kV06Base_        = 346;
inline constexpr int kV06ToneCount_   = 36;  // 24 dests + 3 CC + 8 pitch + kit_comp
inline constexpr int kV06PartStride_  = 49;
inline constexpr int kV06PartBase_    = kV06Base_ + kV06ToneCount_; // 382
inline constexpr int kEditV06Base_    = kV06PartBase_ + 4 * kV06PartStride_; // 578
inline constexpr int kEditV06Count_   = kV06PartStride_;

template<typename V>
void visitV06Tone(V& v, ToneParams& t) {
    for (int m = 0; m < 4; m++) {
        char id[32], nm[20];
        std::snprintf(id, sizeof(id), "mx%d_dst2", m+1);
        std::snprintf(nm, sizeof(nm), "Mx%d Dst2", m+1);
        v.c(id, nm, namesMxDst(), t.mx_dst2[m]);
        std::snprintf(id, sizeof(id), "mx%d_sens2", m+1);
        std::snprintf(nm, sizeof(nm), "Mx%d Sens2", m+1);
        v.f(id, nm, -63.f, 63.f, t.mx_sens2[m], "", 0);
        std::snprintf(id, sizeof(id), "mx%d_dst3", m+1);
        std::snprintf(nm, sizeof(nm), "Mx%d Dst3", m+1);
        v.c(id, nm, namesMxDst(), t.mx_dst3[m]);
        std::snprintf(id, sizeof(id), "mx%d_sens3", m+1);
        std::snprintf(nm, sizeof(nm), "Mx%d Sens3", m+1);
        v.f(id, nm, -63.f, 63.f, t.mx_sens3[m], "", 0);
        std::snprintf(id, sizeof(id), "mx%d_dst4", m+1);
        std::snprintf(nm, sizeof(nm), "Mx%d Dst4", m+1);
        v.c(id, nm, namesMxDst(), t.mx_dst4[m]);
        std::snprintf(id, sizeof(id), "mx%d_sens4", m+1);
        std::snprintf(nm, sizeof(nm), "Mx%d Sens4", m+1);
        v.f(id, nm, -63.f, 63.f, t.mx_sens4[m], "", 0);
    }
    v.i("mx_cc1",     "Mx CC1",      0, 127, t.mx_cc[0], "");
    v.i("mx_cc2",     "Mx CC2",      0, 127, t.mx_cc[1], "");
    v.i("mx_cc3",     "Mx CC3",      0, 127, t.mx_cc[2], "");
    v.c("stretch",    "Stretch",     namesStretch(), t.stretch);
    v.f("stereo_det", "Stereo Det",  0.f, 50.f, t.stereo_det, "ct", 0);
    v.f("soft_sens",  "Soft Pedal",  0.f, 100.f, t.soft_sens, "", 0);
    v.c("bend_mode",  "Bend Mode",   namesBendMode(), t.bend_mode);
    v.f("fine_up",    "Fine Up",     0.f, 100.f, t.fine_up, "ct", 0);
    v.f("fine_dn",    "Fine Dn",     0.f, 100.f, t.fine_dn, "ct", 0);
    v.b("phase_lock", "Phase Lock",  t.phase_lock);
    v.b("phase_reset","Phase Reset", t.phase_reset);
    v.f("kit_comp",   "Kit Comp",    0.f, 1.f, t.kit_comp, "", 2);
}

template<typename V>
void visitV06Partial(V& v, PartialParams& p, int pi, bool edit) {
    char id[48], nm[24];
    auto sid = [&](const char* s) -> const char* {
        if (edit) std::snprintf(id, sizeof(id), "e6_%s", s);
        else      std::snprintf(id, sizeof(id), "p%d_%s", pi+1, s);
        return id;
    };
    auto snm = [&](const char* s) -> const char* {
        if (edit) std::snprintf(nm, sizeof(nm), "Part %s", s);
        else      std::snprintf(nm, sizeof(nm), "P%d %s", pi+1, s);
        return nm;
    };
    // Materialise each name: snprintf reuses the buffers.
    char id1[48], n1[24];
    auto I = [&](const char* s) { std::snprintf(id1, sizeof(id1), "%s", sid(s)); return (const char*)id1; };
    auto N = [&](const char* s) { std::snprintf(n1, sizeof(n1), "%s", snm(s)); return (const char*)n1; };
#define PZ6(suf, lab) std::snprintf(id1, sizeof(id1), "%s", sid(suf)); std::snprintf(n1, sizeof(n1), "%s", snm(lab));
    PZ6("eq_on",    "EQ On");     v.b(id1, n1, p.eq_on);
    PZ6("eq_lo_hz", "EQ Lo Hz");  v.f(id1, n1, 20.f, 16000.f, p.eq_lo_hz, "Hz", 0);
    PZ6("eq_lo_db", "EQ Lo");     v.f(id1, n1, -24.f, 24.f, p.eq_lo_db, "dB", 1);
    PZ6("eq_mid_hz","EQ Mid Hz"); v.f(id1, n1, 20.f, 16000.f, p.eq_mid_hz, "Hz", 0);
    PZ6("eq_mid_q", "EQ Mid Q");  v.f(id1, n1, 0.5f, 16.f, p.eq_mid_q, "", 1);
    PZ6("eq_mid_db","EQ Mid");    v.f(id1, n1, -24.f, 24.f, p.eq_mid_db, "dB", 1);
    PZ6("eq_hi_hz", "EQ Hi Hz");  v.f(id1, n1, 20.f, 16000.f, p.eq_hi_hz, "Hz", 0);
    PZ6("eq_hi_db", "EQ Hi");     v.f(id1, n1, -24.f, 24.f, p.eq_hi_db, "dB", 1);
    PZ6("kfade_lo", "KFade Lo");  v.i(id1, n1, 0, 127, p.kfade_lo, "");
    PZ6("kfade_hi", "KFade Hi");  v.i(id1, n1, 0, 127, p.kfade_hi, "");
    PZ6("vfade_lo", "VFade Lo");  v.i(id1, n1, 0, 127, p.vfade_lo, "");
    PZ6("vfade_hi", "VFade Hi");  v.i(id1, n1, 0, 127, p.vfade_hi, "");
    PZ6("delay_mode","Del Mode"); v.c(id1, n1, namesDelayMode(), p.delay_mode);
    PZ6("delay_sync","Del Sync"); v.b(id1, n1, p.delay_sync);
    PZ6("rand_pit", "Rand Pit");  v.f(id1, n1, 0.f, 1200.f, p.rand_pit, "ct", 0);
    PZ6("ssaw_n",   "Saws");      v.i(id1, n1, 1, 9, p.ssaw_n, "");
    PZ6("ssaw_mix", "Saw Mix");   v.f(id1, n1, 0.f, 1.f, p.ssaw_mix, "", 2);
    PZ6("step_pat", "Step Pat");  v.c(id1, n1, namesStepPat(), p.step_pat);
    PZ6("step_crv", "Step Crv");  v.c(id1, n1, namesStepCrv(), p.step_crv);
    PZ6("step_len", "Step Len");  v.i(id1, n1, 1, 16, p.step_len, "");
    PZ6("oneshot",  "One Shot");  v.b(id1, n1, p.oneshot);
    PZ6("env_ext",  "Env 4stg");  v.b(id1, n1, p.env_ext);
    PZ6("amp_t1",   "T1");        v.f(id1, n1, 0.f, 1023.f, p.amp_t1, "", 0);
    PZ6("amp_t2",   "T2");        v.f(id1, n1, 0.f, 1023.f, p.amp_t2, "", 0);
    PZ6("amp_t3",   "T3");        v.f(id1, n1, 0.f, 1023.f, p.amp_t3, "", 0);
    PZ6("amp_t4",   "T4");        v.f(id1, n1, 0.f, 1023.f, p.amp_t4, "", 0);
    PZ6("amp_l1",   "L1");        v.f(id1, n1, 0.f, 1023.f, p.amp_l1, "", 0);
    PZ6("amp_l2",   "L2");        v.f(id1, n1, 0.f, 1023.f, p.amp_l2, "", 0);
    PZ6("amp_l3",   "L3");        v.f(id1, n1, 0.f, 1023.f, p.amp_l3, "", 0);
    PZ6("amp_vel_crv","Vel Crv"); v.c(id1, n1, namesVelCrv(), p.amp_vel_crv);
    PZ6("amp_time_kf","Time KF"); v.f(id1, n1, -100.f, 100.f, p.amp_time_kf, "", 0);
    PZ6("amp_t1_vs","T1 Vel");    v.f(id1, n1, -100.f, 100.f, p.amp_t1_vs, "", 0);
    PZ6("amp_t4_vs","T4 Vel");    v.f(id1, n1, -100.f, 100.f, p.amp_t4_vs, "", 0);
    PZ6("flt_t1",   "Flt T1");    v.f(id1, n1, 0.f, 1023.f, p.flt_t1, "", 0);
    PZ6("flt_t2",   "Flt T2");    v.f(id1, n1, 0.f, 1023.f, p.flt_t2, "", 0);
    PZ6("flt_t3",   "Flt T3");    v.f(id1, n1, 0.f, 1023.f, p.flt_t3, "", 0);
    PZ6("flt_t4",   "Flt T4");    v.f(id1, n1, 0.f, 1023.f, p.flt_t4, "", 0);
    PZ6("flt_l1",   "Flt L1");    v.f(id1, n1, 0.f, 1023.f, p.flt_l1, "", 0);
    PZ6("flt_l2",   "Flt L2");    v.f(id1, n1, 0.f, 1023.f, p.flt_l2, "", 0);
    PZ6("flt_l3",   "Flt L3");    v.f(id1, n1, 0.f, 1023.f, p.flt_l3, "", 0);
    PZ6("pit_t1",   "Pit T1");    v.f(id1, n1, 0.f, 1023.f, p.pit_t1, "", 0);
    PZ6("pit_t2",   "Pit T2");    v.f(id1, n1, 0.f, 1023.f, p.pit_t2, "", 0);
    PZ6("pit_t3",   "Pit T3");    v.f(id1, n1, 0.f, 1023.f, p.pit_t3, "", 0);
    PZ6("pit_t4",   "Pit T4");    v.f(id1, n1, 0.f, 1023.f, p.pit_t4, "", 0);
    PZ6("pit_l0",   "Pit L0");    v.f(id1, n1, -511.f, 511.f, p.pit_l0, "", 0);
    PZ6("pit_l1",   "Pit L1");    v.f(id1, n1, -511.f, 511.f, p.pit_l1, "", 0);
    PZ6("pit_l2",   "Pit L2");    v.f(id1, n1, -511.f, 511.f, p.pit_l2, "", 0);
    PZ6("pit_l3",   "Pit L3");    v.f(id1, n1, -511.f, 511.f, p.pit_l3, "", 0);
    PZ6("pit_l4",   "Pit L4");    v.f(id1, n1, -511.f, 511.f, p.pit_l4, "", 0);
#undef PZ6
    (void)I; (void)N;
}

template<typename V>
void visitV06(V& v, ToneParams& t) {
    visitV06Tone(v, t);
    for (int i = 0; i < 4; i++)
        visitV06Partial(v, t.p[i], i, false);
}

template<typename V>
void visitEditV06(V& v, PartialParams& p) {
    visitV06Partial(v, p, 0, true);
}

#include "tone_v08.h"

struct Flatten {
    std::vector<float> v;
    void f(const char*, const char*, float, float, float& x, const char*, int) { v.push_back(x); }
    void i(const char*, const char*, int, int, int& x, const char*) { v.push_back((float)x); }
    void b(const char*, const char*, bool& x) { v.push_back(x ? 1.f : 0.f); }
    void c(const char*, const char*, const std::vector<std::string>&, int& x) { v.push_back((float)x); }
};

inline std::vector<float> flatten(const ToneParams& t0) {
    ToneParams t = t0; // visit takes non-const refs
    Flatten f;
    visitParams(f, t);
    // Pad the 53-param edit buffer so v0.6 values land at index 346+.
    int sel = t.part_sel;
    if (sel < 1) sel = 1;
    if (sel > 4) sel = 4;
    visitEditPartial(f, t.p[sel - 1]);
    visitV06(f, t);
    visitEditV06(f, t.p[sel - 1]);
    visitV08(f, t);
    return f.v;
}

// Allocation-free flatten into a pre-sized buffer. Returns the number of
// values written (kEditV08Base_ = 833), or -1 if cap is too small.
struct FlattenInto {
    float* d; int n; int cap;
    void f(const char*, const char*, float, float, float& x, const char*, int) { if (n < cap) d[n++] = x; }
    void i(const char*, const char*, int, int, int& x, const char*) { if (n < cap) d[n++] = (float)x; }
    void b(const char*, const char*, bool& x) { if (n < cap) d[n++] = x ? 1.f : 0.f; }
    void c(const char*, const char*, const std::vector<std::string>&, int& x) { if (n < cap) d[n++] = (float)x; }
};
inline int flattenInto(const ToneParams& t0, float* dst, int cap) {
    if (!dst || cap < kEditV08Base_) return -1;
    ToneParams t = t0;
    FlattenInto f { dst, 0, cap };
    visitParams(f, t);
    int sel = t.part_sel;
    if (sel < 1) sel = 1;
    if (sel > 4) sel = 4;
    visitEditPartial(f, t.p[sel - 1]);
    visitV06(f, t);
    visitEditV06(f, t.p[sel - 1]);
    visitV08(f, t);
    return f.n;
}

inline bool isMfxDest(int d) {
    return d >= kMxDstMfx1P1 && d <= kMxDstMfx2P8;
}
inline int mfxDestSlot(int d) { return (d >= kMxDstMfx2P1) ? 1 : 0; }
inline int mfxDestParam(int d) {
    return (d >= kMxDstMfx2P1) ? (d - kMxDstMfx2P1) : (d - kMxDstMfx1P1);
}

inline int voiceCap(int lim) {
    return lim <= 0 ? 8 : (lim == 1 ? 16 : 24);
}

} // namespace purezen
