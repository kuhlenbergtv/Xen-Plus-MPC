#pragma once
// Xen Plus v1.3.4 factory programs (56) — two new categories, Acoustic
// (20) and Trap (21), appended at the end of the browse order so every
// v1.3.0 program index is unchanged. Original AC3 sound design on the
// engine's own architecture: the Core wave ROM's acoustic groups and
// the VA/PCM partial engine. No imported samples, no other product's
// presets. (The v1.2.6 conversion folded Wallace's Trap-folder SFZ into
// timbre categories because no Trap category existed; this block is
// the genre shelf he asked for, designed for it directly.)
// Include inside namespace purezen, after presets_zp500.h.

inline std::vector<FactoryPreset> makeFactoryV134() {
    std::vector<FactoryPreset> o;
    o.reserve(56);

    // ================= Acoustic (20) =================
    // Plucked, strummed and struck acoustic voices from the ROM's own
    // acoustic groups, voiced dry-ish with room/plate air.
    {
        auto t = base(20, -8.f, 20, 2);
        t.p[0] = pcm(2 /*SteelGtr*/, 2, 420, 520, 300, 110, 860);
        t.p[0].flt_kf = 60; t.p[0].gain_db = 4;
        t.p[1] = pcm(2, 3, 380, 420, 320, 30, 900, 12);
        t.p[1].amp_pan = 14;
        addP(o, "Cedar Fingerstyle", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -8.f, 18, 2);
        t.p[0] = pcm(2, 3, 460, 560, 340, 107, 900);
        t.p[1] = va(kTri, 700, 4, 400, 480, 320, 22, -12);
        t.fx_sw = true; t.fx_type = 1; t.fx_p1 = 200; t.fx_p3 = 30;
        addP(o, "Porch Strum", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -8.f, 16, 2);
        t.p[0] = pcm(61 /*CleanGtr*/, 2, 380, 420, 260, 106, 560);
        t.p[0].flt_kf = 50;
        addP(o, "Nylon Sketch", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -9.f, 16, 2);
        t.p[0] = pcm(62 /*JazzGtr*/, 3, 400, 460, 300, 106, 640);
        applyMfx(t, 1, 6); // Tone Bands at defaults
        addP(o, "Jazz Box", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -8.f, 30, 1);
        t.p[0] = pcm(2, 4, 520, 620, 420, 107, 940);
        t.p[1] = pcm(2, 5, 480, 540, 440, 34, 900, 12);
        t.p[1].amp_pan = -16;
        t.fx_sw = true; t.fx_type = 1; t.fx_p1 = 190; t.fx_p3 = 26;
        addP(o, "Campfire Chords", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -9.f, 36, 1);
        t.p[0] = pcm(14 /*Harp*/, 2, 450, 240, 560, 120, 920);
        t.p[0].gain_db = 10; t.p[0].klo = 28; t.p[0].khi = 108;
        t.rev_time = 600;
        addP(o, "Harp Gliss", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -8.f, 18, 3);
        t.p[0] = pcm(18 /*Kalimba*/, 2, 500, 480, 400, 118, 900);
        t.p[0].gain_db = 10;
        t.p[1] = pcm(18, 1, 300, 200, 260, 30, 940, 12);
        addP(o, "Kalimba Grove", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -8.f, 14, 2);
        t.p[0] = pcm(15 /*Marimba*/, 2, 380, 200, 320, 124, 860);
        t.p[0].gain_db = 12;
        t.p[1] = pcm(15, 2, 260, 80, 260, 26, 880, 12);
        t.p[1].amp_pan = -10;
        addP(o, "Marimba Steps", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -8.f, 16, 2);
        t.p[0] = pcm(40 /*Balafon*/, 1, 260, 660, 240, 114, 960);
        t.p[0].gain_db = 8;
        t.p[1] = pcm(40, 1, 220, 300, 200, 24, 980, 12);
        t.p[1].amp_pan = 10;
        addP(o, "Balafon Sun", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -9.f, 26, 1);
        t.p[0] = pcm(43 /*DanTranh*/, 2, 540, 400, 380, 116, 940);
        t.p[0].gain_db = 8;
        addP(o, "Dan Tranh Mist", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -8.f, 18, 2);
        t.p[0] = pcm(48 /*StrumStk*/, 2, 330, 40, 280, 112, 900);
        t.p[0].gain_db = 6;
        addP(o, "Strumstick Lane", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -8.f, 16, 3);
        t.p[0] = pcm(48, 1, 300, 40, 240, 112, 1010);
        t.p[0].gain_db = 6;
        t.p[1] = pcm(48, 1, 260, 30, 220, 34, 990, 12);
        t.p[1].amp_pan = 12;
        addP(o, "Dulcimer Bright", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -7.f, 12, 2);
        t.p[0] = pcm(4 /*Pizzicato*/, 1, 200, 340, 150, 118, 940);
        t.p[0].gain_db = 8;
        t.p[1] = pcm(46 /*Spiccato*/, 1, 90, 40, 110, 38, 980);
        t.p[1].amp_vs = 20;
        addP(o, "Pizzicato Lane", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -6.f, 14, 2);
        t.p[0] = pcm(46 /*Spiccato*/, 1, 130, 90, 170, 124, 1000);
        t.p[0].amp_vs = 30; t.p[0].gain_db = 12;
        addP(o, "Spiccato Lane", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -8.f, 22, 2);
        t.p[0] = pcm(0 /*Upright*/, 4, 460, 560, 360, 106, 640);
        t.p[0].flt_type = kFltLPF3;
        addP(o, "Felt Upright", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -8.f, 26, 1);
        t.p[0] = pcm(1 /*Grand*/, 3, 520, 640, 420, 108, 820);
        addP(o, "Parlour Grand", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -9.f, 16, 2);
        t.p[0] = pcm(34 /*Harpsi*/, 1, 230, 10, 170, 110, 920);
        t.p[0].gain_db = 4;
        addP(o, "Clavi Meadow", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -9.f, 22, 3);
        t.p[0] = pcm(32 /*Vibes*/, 3, 560, 420, 520, 104, 900);
        t.p[0].lfo1_rate = 760; t.p[0].lfo1_amp = 26; // motor tremolo
        addP(o, "Vibraphone Dusk", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -8.f, 16, 3);
        t.p[0] = pcm(33 /*Xylo*/, 1, 210, 10, 190, 114, 980);
        t.p[0].gain_db = 4;
        addP(o, "Xylophone Rain", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -9.f, 24, 1);
        t.p[0] = pcm(20 /*Glock*/, 1, 480, 180, 700, 122, 1000);
        t.p[0].gain_db = 12; t.p[0].klo = 48; t.p[0].khi = 108;
        t.p[1] = pcm(15 /*Marimba*/, 2, 300, 60, 400, 28, 760);
        t.p[1].klo = 48; t.p[1].khi = 108;
        addP(o, "Glock Meadow", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -10.f, 30, 1);
        t.p[0] = pcm(41 /*Chimes*/, 2, 470, 110, 600, 112, 920);
        t.p[0].gain_db = 4;
        addP(o, "Chime Orchard", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -10.f, 34, 1);
        t.p[0] = pcm(42 /*Glasses*/, 60, 700, 500, 700, 96, 940);
        t.rev_time = 560;
        addP(o, "Wine Glass Air", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -9.f, 24, 1);
        t.p[0] = pcm(7 /*Flute*/, 30, 290, 800, 240, 110, 870);
        t.p[1] = pcm(59 /*WindNs*/, 60, 400, 500, 400, 13, 700);
        t.vibrato = 18;
        addP(o, "Flute Meadow", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -9.f, 18, 2);
        t.p[0] = pcm(36 /*Recorder*/, 12, 280, 800, 260, 118, 860);
        t.vibrato = 12;
        addP(o, "Recorder Lane", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -9.f, 16, 2);
        t.p[0] = pcm(37 /*Ocarina*/, 20, 260, 740, 260, 102, 880);
        t.vibrato = 14;
        addP(o, "Ocarina Hill", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -9.f, 18, 2);
        t.p[0] = pcm(38 /*Harmonica*/, 10, 240, 750, 260, 112, 880);
        t.vibrato = 20;
        addP(o, "Harmonica Porch", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -7.f, 6, 0);
        t.p[0] = pcm(60 /*FingerBass*/, 2, 380, 420, 260, 110, 700);
        t.p[0].flt_kf = 40;
        addP(o, "Finger Bass Oak", "Acoustic", 20, t);
    }
    {
        auto t = base(20, -8.f, 16, 2);
        t.p[0] = pcm(28 /*Contrabass*/, 3, 300, 160, 220, 120, 700);
        t.p[0].amp_vs = 20; t.p[0].gain_db = 8;
        addP(o, "Contrabass Room", "Acoustic", 20, t);
    }

    // ================= Trap (21) =================
    // The genre's synth vocabulary, built on the engine: pitched 808
    // basses (VA sine + pitch drop, and the ROM's own 808 group),
    // bells, plucks, mono leads, dark pads and keys, orchestral stabs.
    {
        auto t = base(21, -6.f, 0, 0);
        t.mode = 1; t.legato = true; t.porto = true; t.porto_t = 60;
        t.p[0] = va(kSine, 500, 1, 640, 640, 300, 127);
        t.p[0].pit_depth = 92; t.p[0].pit_a = 0; t.p[0].pit_d = 330;
        t.p[0].pit_s = 0; t.p[0].pit_r = 300;
        addP(o, "808 Foundation", "Trap", 21, t);
    }
    {
        auto t = base(21, -7.f, 8, 2);
        t.mode = 1; t.legato = true;
        t.p[0] = pcm(87 /*ZPBass808*/, 2, 700, 600, 340, 120, 700);
        t.p[0].gain_db = 3;
        addP(o, "808 Velvet", "Trap", 21, t);
    }
    {
        auto t = base(21, -13.f, 6, 2);
        t.mode = 1; t.legato = true;
        t.p[0] = pcm(87, 2, 640, 560, 300, 100, 760);
        applyMfx(t, 1, 4); // Edge Drive
        addP(o, "808 Pressure", "Trap", 21, t);
    }
    {
        auto t = base(21, -6.f, 0, 0);
        t.mode = 1; t.legato = true; t.porto = true; t.porto_t = 560;
        t.p[0] = va(kSine, 520, 1, 620, 660, 320, 126);
        t.p[0].pit_depth = 60; t.p[0].pit_a = 0; t.p[0].pit_d = 260;
        t.p[0].pit_s = 0; t.p[0].pit_r = 300;
        addP(o, "808 Glide Room", "Trap", 21, t);
    }
    {
        auto t = base(21, -6.f, 0, 0);
        t.p[0] = va(kSine, 480, 2, 560, 700, 280, 112);
        t.p[1] = va(kSine, 480, 2, 520, 660, 280, 84, -12);
        addP(o, "Sub Trap Clean", "Trap", 21, t);
    }
    {
        auto t = base(21, -7.f, 6, 2);
        t.mode = 1; t.legato = true;
        t.p[0] = pcm(87, 1, 660, 580, 320, 118, 720);
        t.p[1] = pcm(86 /*ZPMetal*/, 1, 120, 0, 100, 48, 1000);
        addP(o, "Knock 808", "Trap", 21, t);
    }
    {
        auto t = base(21, -9.f, 20, 3);
        t.p[0] = pcm(84 /*ZPBell*/, 1, 520, 80, 420, 106, 1000);
        addP(o, "Ice Bell Nine", "Trap", 21, t);
    }
    {
        auto t = base(21, -10.f, 38, 1);
        t.p[0] = pcm(55 /*BellAdd*/, 2, 760, 160, 760, 100, 960);
        t.rev_time = 640;
        addP(o, "Cathedral Ice", "Trap", 21, t);
    }
    {
        auto t = base(21, -9.f, 22, 3);
        t.p[0] = pcm(20 /*Glock*/, 1, 400, 140, 460, 122, 1010);
        t.p[0].gain_db = 12; t.p[0].klo = 48; t.p[0].khi = 108;
        t.p[1] = pcm(20, 1, 320, 100, 380, 36, 1000, 12);
        t.p[1].gain_db = 6; t.p[1].klo = 48; t.p[1].khi = 108;
        addP(o, "Music Box Nine", "Trap", 21, t);
    }
    {
        auto t = base(21, -8.f, 12, 2);
        t.p[0] = va(kSaw, 620, 1, 300, 40, 180, 108);
        t.p[0].flt_depth = 30; t.p[0].flt_a = 2; t.p[0].flt_d = 260;
        t.p[0].flt_s = 60; t.p[0].flt_r = 180;
        t.fx_sw = true; t.fx_type = 2; t.fx_p1 = 300; t.fx_p3 = 30;
        addP(o, "Night Pluck", "Trap", 21, t);
    }
    {
        auto t = base(21, -8.f, 18, 3);
        t.p[0] = pcm(43 /*DanTranh*/, 2, 500, 380, 300, 116, 960);
        t.p[0].gain_db = 8;
        t.fx_sw = true; t.fx_type = 2; t.fx_p1 = 320; t.fx_p3 = 34;
        addP(o, "Zither Nine", "Trap", 21, t);
    }
    {
        auto t = base(21, -8.f, 10, 2);
        t.p[0] = pcm(79 /*AkChip*/, 1, 240, 30, 160, 104, 940);
        addP(o, "Chip Pluck", "Trap", 21, t);
    }
    {
        auto t = base(21, -8.f, 14, 2);
        t.mode = 1; t.legato = true; t.porto = true; t.porto_t = 380;
        t.p[0] = va(kSaw, 880, 4, 300, 820, 240, 114);
        t.p[0].reso = 60;
        t.p[1] = va(kSaw, 860, 4, 300, 800, 240, 84);
        t.p[1].fine = 7; t.p[1].reso = 50;
        t.unison = true; t.unison_sz = 2; t.uni_det = 8;
        t.vibrato = 26;
        t.fx_sw = true; t.fx_type = 2; t.fx_p1 = 280; t.fx_p3 = 26;
        addP(o, "Siren Lead", "Trap", 21, t);
    }
    {
        auto t = base(21, -9.f, 16, 3);
        t.mode = 1; t.legato = true; t.porto = true; t.porto_t = 300;
        t.p[0] = pcm(80 /*AkFM*/, 6, 300, 800, 260, 118, 940);
        t.p[0].gain_db = 4;
        t.vibrato = 30;
        addP(o, "FM Whistle Lead", "Trap", 21, t);
    }
    {
        auto t = base(21, -8.f, 12, 2);
        t.p[0] = pcm(71 /*SawLead*/, 3, 280, 840, 240, 106, 920);
        t.unison = true; t.unison_sz = 2; t.uni_det = 10;
        addP(o, "Neon Saw Lead", "Trap", 21, t);
    }
    {
        auto t = base(21, -11.f, 34, 1);
        t.p[0] = pcm(90 /*ZPPad*/, 320, 500, 820, 640, 92, 700);
        addP(o, "Velvet Haze Pad", "Trap", 21, t);
    }
    {
        auto t = base(21, -11.f, 36, 1);
        t.p[0] = pcm(82 /*ZPAirChoir*/, 380, 520, 840, 680, 94, 740);
        addP(o, "Choir Haze", "Trap", 21, t);
    }
    {
        auto t = base(21, -11.f, 30, 1);
        t.p[0] = pcm(73 /*PWMStr*/, 300, 480, 800, 600, 94, 680);
        t.fx_sw = true; t.fx_type = 1; t.fx_p1 = 170; t.fx_p3 = 34;
        addP(o, "PWM Night Pad", "Trap", 21, t);
    }
    {
        auto t = base(21, -9.f, 16, 2);
        t.p[0] = pcm(85 /*ZPFelt*/, 4, 420, 480, 340, 104, 620);
        applyMfx(t, 1, 9); // Quant Crush at defaults (light grit)
        addP(o, "Felt Night Keys", "Trap", 21, t);
    }
    {
        auto t = base(21, -9.f, 16, 2);
        t.p[0] = pcm(64 /*TineEP2*/, 3, 460, 520, 360, 104, 780);
        applyMfx(t, 1, 7); // Trem Pan
        addP(o, "Tine Night Drive", "Trap", 21, t);
    }
    {
        auto t = base(21, -7.f, 0, 0);
        t.mode = 1; t.legato = true;
        t.p[0] = va(kSaw, 480, 3, 420, 760, 260, 104);
        t.p[0].reso = 30;
        t.p[1] = va(kSaw, 470, 3, 400, 740, 260, 100);
        t.p[1].fine = 14; t.p[0].fine = -14;
        addP(o, "Reese Basement", "Trap", 21, t);
    }
    {
        auto t = base(21, -8.f, 8, 2);
        t.p[0] = pcm(70 /*GrowlBass*/, 3, 400, 640, 280, 108, 760);
        addP(o, "Growl Nine", "Trap", 21, t);
    }
    {
        auto t = base(21, -8.f, 10, 2);
        t.p[0] = pcm(4 /*Pizzicato*/, 2, 190, 320, 150, 116, 980);
        t.p[0].gain_db = 8; t.p[0].hpf = 120;
        addP(o, "Pizz Nine", "Trap", 21, t);
    }
    {
        auto t = base(21, -8.f, 12, 2);
        t.p[0] = pcm(3 /*EnsStr*/, 2, 300, 380, 190, 122, 940);
        t.p[0].gain_db = 10;
        addP(o, "String Stab Nine", "Trap", 21, t);
    }
    {
        auto t = base(21, -7.f, 8, 2);
        t.p[0] = pcm(46 /*Spiccato*/, 1, 110, 60, 120, 127, 1023);
        t.p[0].amp_vs = 30; t.p[0].gain_db = 12;
        t.p[0].flt_depth = 24; t.p[0].flt_a = 1; t.p[0].flt_d = 120;
        t.p[0].flt_s = 40; t.p[0].flt_r = 110; t.p[0].hpf = 100;
        t.fx_sw = true; t.fx_type = 2; t.fx_p1 = 240; t.fx_p3 = 22;
        addP(o, "Spiccato Run", "Trap", 21, t);
    }
    {
        auto t = base(21, -12.f, 30, 1);
        t.p[0] = pcm(59 /*WindNs*/, 420, 600, 500, 700, 84, 800);
        t.p[0].flt_depth = 40; t.p[0].flt_a = 300; t.p[0].flt_d = 600;
        t.p[0].flt_s = 200; t.p[0].flt_r = 500;
        addP(o, "Rain Intro", "Trap", 21, t);
    }
    {
        auto t = base(21, -9.f, 14, 2);
        t.p[0] = pcm(66 /*FMEP*/, 4, 440, 500, 340, 100, 560);
        t.p[1] = pcm(59 /*WindNs*/, 20, 500, 400, 500, 8, 600);
        applyMfx(t, 1, 9); // Quant Crush at defaults
        addP(o, "Vinyl Haze Keys", "Trap", 21, t);
    }
    {
        auto t = base(21, -8.f, 14, 3);
        t.p[0] = pcm(24 /*Tom*/, 1, 400, 700, 280, 122, 880);
        t.p[0].oneshot = true; t.p[0].gain_db = 12; t.p[0].klo = 48;
        addP(o, "Tom Melody Nine", "Trap", 21, t);
    }

    return o;
}
