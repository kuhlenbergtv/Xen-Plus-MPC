// v0.9.4: loadExtraState restores slot vals, MIDI learn, kit keys and
// LFO steps from a PZ08 blob. Missing or corrupt data must not crash.
// v0.9.5 hardening: also assert that per-slot kit keys and LFO step
// tables survive Save User → bank.pz08 → loadExtraState → Load User,
// including two slots with different tables.
#define PUREZEN_NO_ENTRY
#include "../src/PureZen.cpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <string>

static int g_fail = 0;
static void expect(bool c, const char* msg) {
    if (c) std::printf("  PASS  %s\n", msg);
    else { std::printf("  FAIL  %s\n", msg); ++g_fail; }
    std::fflush(stdout);
}

static const int kVol = 0, kFxType = 20, kFxMix = 23;
static const int kLearn = 636, kClear = 637, kSlot = 639, kSave = 640, kLoad = 641;

static void process_n(PureZen& p, int n=8, mpc::MidiEvent* evs=nullptr, int ne=0) {
    std::vector<float> L(128,0), R(128,0);
    for (int i=0;i<n;i++) {
        float* outs[2] = { L.data(), R.data() };
        mpc::ProcessContext ctx{};
        ctx.outputs = outs; ctx.numOutputs = 2; ctx.numInputs = 0;
        ctx.numFrames = 128; ctx.sampleRate = 44100.0;
        if (i==0 && evs && ne) { ctx.midi = evs; ctx.numMidiEvents = ne; }
        p.process(ctx);
    }
}

// Kit-edit and LFO step-editor indices (v0.8 append-only block).
static const int kKitKey  = purezen::kV08Base_ + 8;      // 635
static const int kKitEd0  = purezen::kV08Base_ + 16;     // 643
static const int kStepBase0 = purezen::kV08PartBase_;    // 709
static const int kStepStride = purezen::kV08PartStride_; // 31
// visitV08Partial: last three of the 31 are step_idx, step_val, step_crv_ed.

static void set_kit_key(PureZen& p, int midi, float level, float pan, float decay) {
    p.set(kKitKey, (float)midi);
    // kKitEd0: user, level, pan, decay, ... — writing any field marks the key user.
    p.set(kKitEd0 + 1, level);
    p.set(kKitEd0 + 2, pan);
    p.set(kKitEd0 + 3, decay);
}

static void set_step(PureZen& p, int partial, int idx, float val, int crv) {
    const int base = kStepBase0 + partial * kStepStride;
    p.set(base + 28, (float)idx);
    p.set(base + 29, val);
    p.set(base + 30, (float)crv);
}

static void save_slot(PureZen& p, int slot) {
    p.set(kSlot, (float)slot);
    p.set(kSave, 1.f);
    process_n(p, 16);
}

static void load_slot(PureZen& p, int slot) {
    p.set(kSlot, (float)slot);
    p.set(kLoad, 1.f);
    process_n(p, 16);
}

struct KitSnap {
    int midi;
    float level, pan, decay;
    bool user;
};
struct StepSnap {
    int partial, idx;
    float val;
    int crv;
};

static void expect_kit(PureZen& p, const KitSnap& k, const char* msg) {
    bool ok = p.debugKitUser(k.midi) == k.user
           && std::fabs(p.debugKitLevel(k.midi) - k.level) < 0.05f
           && std::fabs(p.debugKitPan(k.midi)   - k.pan)   < 0.05f
           && std::fabs(p.debugKitDecay(k.midi) - k.decay) < 0.05f;
    if (!ok) {
        std::printf("    kit key %d  user=%d want %d  level=%.3f want %.3f  "
                    "pan=%.3f want %.3f  decay=%.3f want %.3f\n",
                    k.midi, (int)p.debugKitUser(k.midi), (int)k.user,
                    p.debugKitLevel(k.midi), k.level,
                    p.debugKitPan(k.midi), k.pan,
                    p.debugKitDecay(k.midi), k.decay);
    }
    expect(ok, msg);
}

static void expect_step(PureZen& p, const StepSnap& s, const char* msg) {
    bool ok = p.debugStepCustom(s.partial)
           && std::fabs(p.debugStepVal(s.partial, s.idx) - s.val) < 1e-3f
           && p.debugStepCrv(s.partial, s.idx) == s.crv;
    if (!ok) {
        std::printf("    step p%d[%d]  custom=%d  v=%.4f want %.4f  c=%d want %d\n",
                    s.partial, s.idx, (int)p.debugStepCustom(s.partial),
                    p.debugStepVal(s.partial, s.idx), s.val,
                    p.debugStepCrv(s.partial, s.idx), s.crv);
    }
    expect(ok, msg);
}

int main() {
    if (!std::getenv("MPC_PLUGIN_FOLDER"))
        ::setenv("MPC_PLUGIN_FOLDER",
                 "/workspace/purezen-mpc/plugins/PureZen", 0);

    // ----- missing file: a fresh instance must not crash -----
    {
        PureZen a;
        a.prepare(44100.0, 128);
        a.setProgram(0);
        process_n(a);
        expect(true, "fresh instance with no bank.pz08 starts cleanly");
    }

    PureZen src;
    src.prepare(44100.0, 128);
    src.setProgram(1); // River Ivory — not Init Tone
    process_n(src);
    // Distinct Volume and FX Mix
    src.set(kVol, 12.f);     // +12 dB
    src.set(kFxMix, 90.f);   // live Mix also turns insert on
    process_n(src, 4);

    // MIDI Learn: touch Volume, learn CC 20
    src.set(kVol, 12.f);
    src.set(kLearn, 1.f);
    {
        mpc::MidiEvent ev = mpc::MidiEvent::noteOn(0, 60, 1, 0); // dummy
        // Send CC 20 via process midi
        mpc::MidiEvent cc{};
        // MidiEvent helpers: look for cc constructor? Use raw if needed.
    }
    // Use the same path as fx_type / learn: we need to inject CC.
    // MidiEvent::cc if it exists.
    // Fall back: set last_touched via set(Volume), set Learn On, then
    // we need a CC. Check MidiEvent.
    // I'll use process context midi.

    auto send_cc = [&](PureZen& p, int cc, int val) {
        mpc::MidiEvent ev{};
        // Build a CC event. MidiEvent is in mpc namespace.
        // From earlier: MidiEvent::noteOn. Search for controlChange?
        // We'll set bytes if there's a helper; otherwise fill.
        ev = mpc::MidiEvent::noteOn(0, 60, 1, 0); // placeholder replaced below
        (void)cc; (void)val; (void)p;
    };
    (void)send_cc;

    // Build CC manually from the header if needed — do it after I check.
    // For now, Save User slot 3 via the deferred path.
    src.set(kSlot, 3.f);
    src.set(kSave, 1.f);
    process_n(src, 16); // applyDeferred saveUserSlotMem + requestFileWrite

    std::vector<uint8_t> blob;
    src.debugSaveUserBlob(blob);
    expect(blob.size() > 16 && std::memcmp(blob.data(), "PZ08", 4)==0,
           "Save User produced a PZ08 blob");
    std::printf("  INFO  blob %zu bytes\n", blob.size());

    // Snapshot params we care about
    float vol = src.get(kVol);
    float mix = src.get(kFxMix);
    int   npar = src.numParams();
    std::vector<float> snap(npar);
    for (int i=0;i<npar;i++) snap[i]=src.get(i);

    // ----- round-trip into a fresh instance -----
    PureZen dst;
    dst.prepare(44100.0, 128);
    dst.setProgram(0); // Init Tone — different from River Ivory
    process_n(dst);
    float vol0 = dst.get(kVol);
    dst.debugLoadExtraState(blob.data(), blob.size());
    // Slots are in memory; Load User applies them
    dst.set(kSlot, 3.f);
    dst.set(kLoad, 1.f);
    process_n(dst, 16);
    expect(std::fabs(dst.get(kVol) - vol) < 0.05f,
           "slot Volume comes back from the PZ08 blob");
    expect(std::fabs(dst.get(kFxMix) - mix) < 0.5f,
           "slot FX Mix comes back from the PZ08 blob");
    int differ = 0;
    for (int i=0;i<npar && i<(int)snap.size();i++) {
        if (std::fabs(dst.get(i) - snap[i]) > 1e-3f) {
            // Some action params (Save/Load/Learn) snap back to 0 — skip those
            if (i==kSave || i==kLoad || i==kLearn || i==kClear) continue;
            // Display-only header readouts and the Program browser (866)
            // are not stored in the PZ08 vals (capped at 833/864). The name
            // may show the slot name; the number still follows currentProgram().
            // Skip them in the tone compare.
            if (i==864 || i==865 || i==866 || i==867) continue;
            if (differ<6)
                std::printf("    param %d src=%.5f dst=%.5f\n", i, snap[i], dst.get(i));
            differ++;
        }
    }
    std::printf("  INFO  param mismatches (excl. action params) %d   Init Volume was %.3f\n",
                differ, vol0);
    expect(differ == 0, "all tone params in the slot round-trip through loadExtraState");
    {
        std::string hs, hn;
        dst.formatValue(864, 0.f, hs);
        dst.formatValue(865, 0.f, hn);
        // Load User keeps currentProgram() (Init Tone is still program 0,
        // so the number is 001 / 176) but the name shows the slot's own
        // name when it has one. Slot 3 is saved as "User 4".
        expect(hs == "User 4",
               ("header name after Load User is the slot name (got '" + hs + "')").c_str());
        expect(hn == "001 / 196",
               ("header number still follows currentProgram (got '" + hn + "')").c_str());
    }

    // ----- MIDI learn map comes back -----
    src.set(kVol, 0.5f);
    src.set(kLearn, 1.f);
    {
        mpc::MidiEvent ev = mpc::MidiEvent::cc(0, 20, 64);
        process_n(src, 4, &ev, 1);
    }
    src.set(kLearn, 0.f);
    process_n(src, 4);
    // Confirm the map works on src
    {
        mpc::MidiEvent ev = mpc::MidiEvent::cc(0, 20, 0);
        process_n(src, 4, &ev, 1);
    }
    float learn0 = src.get(kVol);
    {
        mpc::MidiEvent ev = mpc::MidiEvent::cc(0, 20, 127);
        process_n(src, 4, &ev, 1);
    }
    float learn1 = src.get(kVol);
    std::printf("  INFO  src CC20 Volume 0→%.4f  127→%.4f\n", learn0, learn1);
    expect(learn0 < 0.05f && learn1 > 0.95f, "src MIDI Learn maps CC 20 across Volume");
    // Re-save so the blob includes the learn map (and current slot 3)
    src.set(kSlot, 3.f);
    src.set(kSave, 1.f);
    process_n(src, 16);
    blob.clear();
    src.debugSaveUserBlob(blob);
    PureZen dst2;
    dst2.prepare(44100.0, 128);
    dst2.setProgram(0);
    process_n(dst2);
    dst2.debugLoadExtraState(blob.data(), blob.size());
    process_n(dst2, 4);
    {
        mpc::MidiEvent ev = mpc::MidiEvent::cc(0, 20, 0);
        process_n(dst2, 4, &ev, 1);
    }
    float d0 = dst2.get(kVol);
    {
        mpc::MidiEvent ev = mpc::MidiEvent::cc(0, 20, 127);
        process_n(dst2, 4, &ev, 1);
    }
    float d1 = dst2.get(kVol);
    std::printf("  INFO  dst CC20 Volume 0→%.4f  127→%.4f\n", d0, d1);
    expect(d0 < 0.05f && d1 > 0.95f,
           "MIDI Learn map comes back from the PZ08 blob on a fresh instance");

    // ----- kit keys and LFO step tables survive a user-slot roundtrip -----
    // Two slots with different kit-key and step-LFO data. After a fresh
    // instance loads the PZ08 blob and Load User is applied, each slot
    // must get its own tables back — not the live tail of the last save,
    // and not the default (empty) UserSlot keys/steps.
    {
        PureZen a;
        a.prepare(44100.0, 128);
        a.setProgram(0);
        process_n(a);

        // Slot 3: distinctive kit keys and LFO steps on partials 0 and 2.
        set_kit_key(a, 36, 41.f, -17.f, 123.f);
        set_kit_key(a, 60, 77.f,  11.f, 256.f);
        set_step(a, 0, 0,  -0.50f, 1);
        set_step(a, 0, 3,   0.75f, 2);
        set_step(a, 0, 15,  0.25f, 3);
        set_step(a, 2, 7,  -0.80f, 0);
        process_n(a, 4);
        // Confirm the editor actually wrote the live tables before Save.
        expect(a.debugKitUser(36) && std::fabs(a.debugKitLevel(36)-41.f)<0.05f,
               "live kit key 36 holds the edited level before Save");
        expect(a.debugStepCustom(0) && std::fabs(a.debugStepVal(0,3)-0.75f)<1e-3f,
               "live LFO steps on partial 0 hold the edited values before Save");
        save_slot(a, 3);

        KitSnap s3k36{36, 41.f, -17.f, 123.f, true};
        KitSnap s3k60{60, 77.f,  11.f, 256.f, true};
        StepSnap s3p0_0{0, 0, -0.50f, 1};
        StepSnap s3p0_3{0, 3,  0.75f, 2};
        StepSnap s3p0_15{0,15,  0.25f, 3};
        StepSnap s3p2_7{2, 7, -0.80f, 0};

        // Slot 7: different values on the same keys / steps, so a global
        // tail (live kit_keys_/steps_ only) cannot satisfy both slots.
        set_kit_key(a, 36, 99.f,  20.f, 800.f);
        set_kit_key(a, 60, 10.f, -30.f,  50.f);
        set_step(a, 0, 0,   0.90f, 2);
        set_step(a, 0, 3,  -0.25f, 0);
        set_step(a, 0, 15,  0.00f, 1);
        set_step(a, 2, 7,   0.40f, 3);
        process_n(a, 4);
        save_slot(a, 7);

        KitSnap s7k36{36, 99.f,  20.f, 800.f, true};
        KitSnap s7k60{60, 10.f, -30.f,  50.f, true};
        StepSnap s7p0_0{0, 0,  0.90f, 2};
        StepSnap s7p0_3{0, 3, -0.25f, 0};
        StepSnap s7p0_15{0,15,  0.00f, 1};
        StepSnap s7p2_7{2, 7,  0.40f, 3};

        std::vector<uint8_t> kitblob;
        a.debugSaveUserBlob(kitblob);
        expect(kitblob.size() > 16 && std::memcmp(kitblob.data(), "PZ08", 4)==0,
               "two-slot Save User produced a PZ08 blob");
        std::printf("  INFO  two-slot blob %zu bytes\n", kitblob.size());

        PureZen b;
        b.prepare(44100.0, 128);
        b.setProgram(0);
        process_n(b);
        b.debugLoadExtraState(kitblob.data(), kitblob.size());

        // Load User slot 3 must restore slot 3, not slot 7 and not defaults.
        load_slot(b, 3);
        expect_kit(b, s3k36, "slot 3 kit key 36 comes back from the PZ08 blob");
        expect_kit(b, s3k60, "slot 3 kit key 60 comes back from the PZ08 blob");
        expect_step(b, s3p0_0,  "slot 3 LFO step p0[0] comes back from the PZ08 blob");
        expect_step(b, s3p0_3,  "slot 3 LFO step p0[3] comes back from the PZ08 blob");
        expect_step(b, s3p0_15, "slot 3 LFO step p0[15] comes back from the PZ08 blob");
        expect_step(b, s3p2_7,  "slot 3 LFO step p2[7] comes back from the PZ08 blob");

        // Same instance, Load User slot 7.
        load_slot(b, 7);
        expect_kit(b, s7k36, "slot 7 kit key 36 comes back from the PZ08 blob");
        expect_kit(b, s7k60, "slot 7 kit key 60 comes back from the PZ08 blob");
        expect_step(b, s7p0_0,  "slot 7 LFO step p0[0] comes back from the PZ08 blob");
        expect_step(b, s7p0_3,  "slot 7 LFO step p0[3] comes back from the PZ08 blob");
        expect_step(b, s7p0_15, "slot 7 LFO step p0[15] comes back from the PZ08 blob");
        expect_step(b, s7p2_7,  "slot 7 LFO step p2[7] comes back from the PZ08 blob");

        // A third fresh instance, load slot 3 only — isolation.
        PureZen c;
        c.prepare(44100.0, 128);
        c.setProgram(1);
        process_n(c);
        c.debugLoadExtraState(kitblob.data(), kitblob.size());
        load_slot(c, 3);
        expect_kit(c, s3k36, "isolated fresh instance restores slot 3 kit key 36");
        expect_step(c, s3p0_3, "isolated fresh instance restores slot 3 LFO step p0[3]");
        // Slot 7's values must not have leaked into slot 3.
        expect(std::fabs(c.debugKitLevel(36) - s7k36.level) > 1.f,
               "slot 3 kit key 36 is not the slot-7 value");
        expect(std::fabs(c.debugStepVal(0, 3) - s7p0_3.val) > 0.1f,
               "slot 3 LFO step p0[3] is not the slot-7 value");

        // Pre-hardening PZ08 (no PSLT tail): only the live dump is stored.
        // Load User must not wipe the tables — it gets that live dump
        // (slot 7's values, the last Save) rather than defaults.
        std::vector<uint8_t> oldfmt = kitblob;
        // Truncate at the PSLT magic if present; leave a v0.9.5-shaped blob.
        for (size_t i = 0; i + 4 <= oldfmt.size(); i++) {
            if (std::memcmp(oldfmt.data() + i, "PSLT", 4) == 0) {
                oldfmt.resize(i);
                break;
            }
        }
        expect(oldfmt.size() < kitblob.size() || kitblob.size() < 16,
               "old-format blob is the PZ08 prefix without a PSLT tail");
        PureZen d;
        d.prepare(44100.0, 128);
        d.setProgram(0);
        process_n(d);
        d.debugLoadExtraState(oldfmt.data(), oldfmt.size());
        load_slot(d, 3);
        // Fallback copies the live dump (slot 7 at save time) into every used slot.
        expect_kit(d, s7k36, "pre-PSLT blob: Load User slot 3 keeps the live kit dump, not defaults");
        expect_step(d, s7p0_3, "pre-PSLT blob: Load User slot 3 keeps the live LFO dump, not defaults");
    }

    // ----- corrupt / truncated blobs must not crash -----
    {
        PureZen c;
        c.prepare(44100.0, 128);
        c.setProgram(0);
        process_n(c);
        c.debugLoadExtraState(nullptr, 0);
        c.debugLoadExtraState((const uint8_t*)"XXXX", 4);
        std::vector<uint8_t> shortb = blob;
        if (shortb.size()>8) shortb.resize(8);
        c.debugLoadExtraState(shortb.data(), shortb.size());
        std::vector<uint8_t> junk(64, 0xFF);
        std::memcpy(junk.data(), "PZ08", 4);
        // huge slot count
        junk[4]=1; junk[5]=0; junk[6]=0; junk[7]=0; // ver 1
        junk[8]=0xFF; junk[9]=0xFF; junk[10]=0; junk[11]=0; // n = 65535
        c.debugLoadExtraState(junk.data(), junk.size());
        // truncated mid-name
        std::vector<uint8_t> mid = blob;
        if (mid.size()>20) mid.resize(20);
        c.debugLoadExtraState(mid.data(), mid.size());
        c.setProgram(0);
        process_n(c);
        expect(c.numParams()==869, "plugin still usable after corrupt loadExtraState");
        expect(true, "loadExtraState does not crash on missing, short, or corrupt data");
    }

    std::printf("\n%d failure(s)\n", g_fail);
    return g_fail ? 1 : 0;
}
