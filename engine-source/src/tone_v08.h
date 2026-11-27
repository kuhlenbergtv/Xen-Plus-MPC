#pragma once
// v0.8 append-only parameter visitors. Included from tone.h after visitEditV06
// so indices 0–626 stay exactly as in v0.7. Do not declare anything that
// would shift earlier IDs.

inline constexpr int kV08Base_        = kEditV06Base_ + kEditV06Count_; // 627
inline constexpr int kV08ToneCount_   = 82;  // 16 globals + 18 kit-edit + 48 comps
inline constexpr int kV08PartStride_  = 31;
inline constexpr int kV08PartBase_    = kV08Base_ + kV08ToneCount_;     // 709
inline constexpr int kEditV08Base_    = kV08PartBase_ + 4 * kV08PartStride_; // 833
inline constexpr int kEditV08Count_   = kV08PartStride_;
inline constexpr int kV08Total_       = kEditV08Base_ + kEditV08Count_; // 864

template<typename V>
void visitV08Tone(V& v, ToneParams& t) {
    v.f("bend_up",     "Bend Up",    -1.f, 48.f, t.bend_up, "st", 0);
    v.f("bend_dn",     "Bend Dn",    -1.f, 48.f, t.bend_dn, "st", 0);
    v.f("struct12_d2", "XMod12 2",    0.f, 127.f, t.struct12_dep2, "", 0);
    v.f("struct34_d2", "XMod34 2",    0.f, 127.f, t.struct34_dep2, "", 0);
    v.i("legato_int",  "Legato Int",  0, 12, t.legato_int, "st");
    v.c("porto_start", "Porto Start", namesPortoStart(), t.porto_start);
    v.b("pcm_uni_cap", "PCM Uni Cap", t.pcm_uni_cap);
    v.b("slope24_lim", "24dB Limit",  t.slope24_lim);
    v.i("kit_key",     "Kit Key",     21, 108, t.kit_key, "");
    v.b("midi_learn",  "MIDI Learn",  t.midi_learn);
    v.b("clear_learn", "Clear Learn", t.clear_learn);
    v.b("pc_enable",   "Prog Ch",     t.pc_enable);
    v.i("user_slot",   "User Slot",   0, 31, t.user_slot, "");
    v.b("user_save",   "Save User",   t.user_save);
    v.b("user_load",   "Load User",   t.user_load);
    v.c("copy_op",     "Copy / Init", namesCopyOp(), t.copy_op);
    // KIT-page edit buffer for the selected key (88-key state is extra chunk).
    v.b("k_user",      "Key User",    t.kit_ed.user);
    v.f("k_level",     "Key Level",   0.f, 127.f, t.kit_ed.level, "", 0);
    v.f("k_pan",       "Key Pan",    -64.f, 63.f, t.kit_ed.pan, "", 0);
    v.f("k_decay",     "Key Decay",   0.f, 1023.f, t.kit_ed.decay, "", 0);
    v.i("k_mute",      "Key Mute",    0, 31, t.kit_ed.muteGroup, "");
    v.i("k_bus",       "Key Bus",     0, 6, t.kit_ed.compBus, "");
    v.b("k_oneshot",   "Key OneShot", t.kit_ed.oneshot);
    v.c("k_assign",    "Key Assign",  namesAssign(), t.kit_ed.assign);
    v.c("k_flt",       "Key Filter",  namesKitFlt(), t.kit_ed.fltType);
    v.c("k_slope",     "Key Slope",   namesSlope(), t.kit_ed.fltSlope);
    v.f("k_cutoff",    "Key Cutoff",  0.f, 1023.f, t.kit_ed.cutoff, "", 0);
    v.f("k_reso",      "Key Reso",    0.f, 1023.f, t.kit_ed.reso, "", 0);
    v.f("k_flt_dep",   "Key FltDep", -63.f, 63.f, t.kit_ed.fltDepth, "", 0);
    v.b("k_eq_on",     "Key EQ",      t.kit_ed.eqOn);
    v.f("k_eq_lo",     "Key EQ Lo",  -24.f, 24.f, t.kit_ed.eqLoDb, "dB", 1);
    v.f("k_eq_mid",    "Key EQ Mid", -24.f, 24.f, t.kit_ed.eqMidDb, "dB", 1);
    v.f("k_eq_hi",     "Key EQ Hi",  -24.f, 24.f, t.kit_ed.eqHiDb, "dB", 1);
    v.i("step_lfo",    "Step LFO",    1, 2, t.step_lfo_sel, "");
    for (int i = 0; i < 6; i++) {
        char id[32], nm[24];
        auto& c = t.kcomp[i];
        std::snprintf(id, sizeof(id), "kc%d_on", i+1);
        std::snprintf(nm, sizeof(nm), "Comp%d On", i+1);
        v.b(id, nm, c.on);
        std::snprintf(id, sizeof(id), "kc%d_th", i+1);
        std::snprintf(nm, sizeof(nm), "Comp%d Th", i+1);
        v.f(id, nm, 0.f, 1.f, c.thresh, "", 2);
        std::snprintf(id, sizeof(id), "kc%d_rat", i+1);
        std::snprintf(nm, sizeof(nm), "Comp%d Rat", i+1);
        v.f(id, nm, 0.f, 1.f, c.ratio, "", 2);
        std::snprintf(id, sizeof(id), "kc%d_atk", i+1);
        std::snprintf(nm, sizeof(nm), "Comp%d Atk", i+1);
        v.f(id, nm, 0.f, 1.f, c.atk, "", 2);
        std::snprintf(id, sizeof(id), "kc%d_rel", i+1);
        std::snprintf(nm, sizeof(nm), "Comp%d Rel", i+1);
        v.f(id, nm, 0.f, 1.f, c.rel, "", 2);
        std::snprintf(id, sizeof(id), "kc%d_kn", i+1);
        std::snprintf(nm, sizeof(nm), "Comp%d Knee", i+1);
        v.f(id, nm, 0.f, 1.f, c.knee, "", 2);
        std::snprintf(id, sizeof(id), "kc%d_gn", i+1);
        std::snprintf(nm, sizeof(nm), "Comp%d Gain", i+1);
        v.f(id, nm, 0.f, 1.f, c.gain, "", 2);
        std::snprintf(id, sizeof(id), "kc%d_mx", i+1);
        std::snprintf(nm, sizeof(nm), "Comp%d Mix", i+1);
        v.f(id, nm, 0.f, 1.f, c.mix, "", 2);
    }
}

template<typename V>
void visitV08Partial(V& v, PartialParams& p, int pi, bool edit) {
    char id1[48], n1[24];
    auto sid = [&](const char* s) {
        if (edit) std::snprintf(id1, sizeof(id1), "e8_%s", s);
        else      std::snprintf(id1, sizeof(id1), "p%d_%s", pi+1, s);
    };
    auto snm = [&](const char* s) {
        if (edit) std::snprintf(n1, sizeof(n1), "Part %s", s);
        else      std::snprintf(n1, sizeof(n1), "P%d %s", pi+1, s);
    };
#define PZ8(suf, lab) sid(suf); snm(lab);
    PZ8("pit_kf",      "Pit KF");    v.f(id1, n1, -200.f, 200.f, p.pit_kf, "", 0);
    PZ8("lfo1_fin",    "LFO1 Fin");  v.f(id1, n1, 0.f, 1023.f, p.lfo1_fade_in, "", 0);
    PZ8("lfo1_fout",   "LFO1 Fout"); v.f(id1, n1, 0.f, 1023.f, p.lfo1_fade_out, "", 0);
    PZ8("lfo1_off",    "LFO1 Offs"); v.f(id1, n1, -100.f, 100.f, p.lfo1_offset, "", 0);
    PZ8("lfo1_rkf",    "LFO1 RtKF"); v.f(id1, n1, -100.f, 100.f, p.lfo1_rate_kf, "", 0);
    PZ8("lfo1_trig",   "LFO1 Trig"); v.c(id1, n1, namesLfoTrig(), p.lfo1_trig);
    PZ8("lfo2_sync",   "LFO2 Sync"); v.b(id1, n1, p.lfo2_sync);
    PZ8("lfo2_fin",    "LFO2 Fin");  v.f(id1, n1, 0.f, 1023.f, p.lfo2_fade_in, "", 0);
    PZ8("lfo2_fout",   "LFO2 Fout"); v.f(id1, n1, 0.f, 1023.f, p.lfo2_fade_out, "", 0);
    PZ8("lfo2_off",    "LFO2 Offs"); v.f(id1, n1, -100.f, 100.f, p.lfo2_offset, "", 0);
    PZ8("lfo2_rkf",    "LFO2 RtKF"); v.f(id1, n1, -100.f, 100.f, p.lfo2_rate_kf, "", 0);
    PZ8("lfo2_trig",   "LFO2 Trig"); v.c(id1, n1, namesLfoTrig(), p.lfo2_trig);
    PZ8("lfo1_pan",    "LFO1 Pan");  v.f(id1, n1, -100.f, 100.f, p.lfo1_pan, "", 0);
    PZ8("lfo1_pstep",  "LFO1 PStp"); v.f(id1, n1, -72.f, 72.f, p.lfo1_pstep, "", 0);
    PZ8("fxm_on",      "FXM On");    v.b(id1, n1, p.fxm_on);
    PZ8("fxm_color",   "FXM Color"); v.c(id1, n1, namesFxmColor(), p.fxm_color);
    PZ8("pcm_wave_r",  "PCM Wave R");v.c(id1, n1, namesWaveR(), p.pcm_wave_r);
    PZ8("pan_mode",    "Pan Mode");  v.c(id1, n1, namesPanMode(), p.pan_mode);
    PZ8("pan_rand",    "Pan Rand");  v.f(id1, n1, 0.f, 100.f, p.pan_rand, "", 0);
    PZ8("pan_kf",      "Pan KF");    v.f(id1, n1, -100.f, 100.f, p.pan_kf, "", 0);
    PZ8("bias_lvl",    "Bias Lvl");  v.f(id1, n1, -100.f, 100.f, p.bias_lvl, "", 0);
    PZ8("bias_pos",    "Bias Pos");  v.f(id1, n1, -64.f, 63.f, p.bias_pos, "", 0);
    PZ8("damp_free",   "Damp Free"); v.b(id1, n1, p.damper_free);
    PZ8("recv_bend",   "Recv Bend"); v.b(id1, n1, p.recv_bend);
    PZ8("recv_expr",   "Recv Expr"); v.b(id1, n1, p.recv_expr);
    PZ8("recv_hold",   "Recv Hold"); v.b(id1, n1, p.recv_hold);
    PZ8("recv_redmp",  "Recv Redmp");v.b(id1, n1, p.recv_redamper);
    PZ8("reso_vs",     "Reso Vel");  v.f(id1, n1, -100.f, 100.f, p.reso_vs, "", 0);
    PZ8("step_idx",    "Step Idx");  v.i(id1, n1, 0, 15, p.step_idx, "");
    PZ8("step_val",    "Step Val");  v.f(id1, n1, -1.f, 1.f, p.step_val, "", 2);
    PZ8("step_crv_ed", "Step CrvE"); v.c(id1, n1, namesStepCrv(), p.step_crv_ed);
#undef PZ8
}

template<typename V>
void visitV08(V& v, ToneParams& t) {
    visitV08Tone(v, t);
    for (int i = 0; i < 4; i++)
        visitV08Partial(v, t.p[i], i, false);
}

template<typename V>
void visitEditV08(V& v, PartialParams& p) {
    visitV08Partial(v, p, 0, true);
}
