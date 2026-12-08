// Pure Zen by AC3 Technologies — Fourfold instrument for Akai MPC standalone.
//
// v1.3.0: the factory library is regrouped into category blocks (see
// presets.h factory()). A session chunk from v1.1.3..v1.2.12 stores its
// program index in the old order; finishChunkLoad remaps it by name
// (mapV1212Program, order_v1212.h) and arms the same one-shot 2 s
// window for the host's re-send of the old number (mapV1212HostProgram).
// A v1.3.0 chunk is recognised by the two append-only trigger
// parameters it writes (871/872 below), the same vintage-marker pattern
// as 868 for v1.1.3. New append-only parameters 871/872: Prog Prev /
// Prog Next triggers for the touchscreen preset arrows. Any live set
// (the arrows' Toggle Switch flips the value) steps the program by
// one, clamped at both ends like the Program knob; sets under
// LoadGuard (chunk / program / user-slot loads) never step. Audio,
// tones and the first 871 parameters are unchanged from v1.2.12.
// v1.3.4: 56 new factory programs in two new categories, Acoustic
// (20) and Trap (21), appended at the end of the browse order
// (presets_v134.h). Every v1.3.0 program index is unchanged, so all
// session remaps (legacy / v1.1.2 / v1.2.12) stay exact and v1.3.x
// chunks load identically. The runtime User Samples category index
// moves 20 -> 22 (kUserCat == kNumCats, as it must: namesCat() appends
// it after the factory list). Parameters, tones and rendering of the
// 926 are unchanged.
// v1.2.8: user sample loading. WAV files dropped in
// Content/user/samples/ are scanned once at startup (userwaves.h),
// converted to the bank's 44.1 kHz mono 16-bit pool format and
// appended to the shared bank as extra wave groups; each becomes a
// program in a new "User Samples" category after the 926 factory
// programs. Factory programs, parameters and rendering are
// unchanged — with no user files present, every list and table is
// exactly the v1.2.7 one. See SAMPLE-LOADING.md.
// v1.2.6: engine rebuilt from the v1.2.0 source after the v1.2.3 source
// was lost. The 130 v1.2.3 factory programs were recovered from the
// shipped binary (readback inversion validated bit-exact on the 296
// known programs; see src/presets_v123.h) and Wallace's Zen-Plus 500
// SFZ bank was converted in as 500 further programs (926 total) on the
// extended wave bank (groups 82-91). The two append-only parameters
// the shipped v1.2.3+ engine added are re-implemented to match its
// probed behaviour: 869 MIDI Transpose (-24..+24 st) and 870 MIDI Key
// (animated-keyboard frame: last-held raw note + 1, 0 when idle).
// v1.1.3: no pop-ups. The v1.1.2 skin-drawn pick lists and their four UI
// flags (868-871) are gone; Program and M1 Preset are stepped knobs with a
// readout, Category is a row of buttons, and a new Sound control (868)
// steps through the programs of the chosen category. Four near-duplicate
// programs are dropped (200 -> 196, presets.h kRemovedV113); v1.1.2 program
// numbers in projects and host re-sends are remapped (mapV112Program).
// v1.0.2: the pre-v1.0.0 program-index redirect is one-shot and
// closes after 2 s, or on any later host program change, so picking
// from the program list after opening an old project plays the
// program that is shown. A host re-send of the saved index still
// keeps the restored tone; the engine is reset the same way a
// normal setProgram would, so the attack matches a clean load.
// v1.0.1: sessions saved before v1.0.0 (no Program/Category ids in the
// chunk) carry their program index in the old, uncategorised order.
// The saved 864/865 index is mapped to the new order by name (fixed
// table in legacy_order.h), so the header, Program menu and host
// program number show the right program. If the host re-sends its old
// program index after such a chunk, that index is mapped too and the
// already-restored session tone is kept (setProgram is not applied).
// v1.0.0+ chunks are untouched. Audio, params (868) and factory
// programs are unchanged from v1.0.0.
// v1.0.0: the factory library is categorised. Programs are grouped in
// browse order (Piano, Keys/EP, Organ, …) and a Category selector on
// PLAY jumps to the first program in that category. A Program menu
// (param 866, append-only) selects among the 176 factory programs.
// Wave display names are category-prefixed; wave IDs are unchanged.
// Six programs move category (Ledger Clavi and Harpsichord Study to
// Keys/EP; four guitar programs to the new Guitar category) — audio
// is unchanged. VST program names stay the original short names.
// Sessions from v0.9.9 still load (first 866 params unchanged;
// Category may show a clearer label, and 0..1 shifts if the list
// grew). FX Type still auto-switches its FX on.
// v0.9.8: a chunk restore with no valid HDRU tail clears a live Load
// User name, even when the program index is unchanged. Pending HDRU
// state is also cleared at the start of a session load, so a second
// no-tail load cannot re-apply a stale slot. Audio, params and
// programs are unchanged from v0.9.7. FX auto-enable is unchanged
// (Wally chose to keep Type auto-on; the Type-only gap stays in
// MANUAL §26).
// v0.9.7: Screen-Mode Q-Link captions are painted on the TUI. The
// remaining Type-only FX auto-enable gap and a tappable left rail
// were re-checked against the SDK and cannot be done reliably (see
// the parameterChanged note and MANUAL §26). Audio, params and
// programs are unchanged from v0.9.6. A session chunk saved after
// Load User also stores the displayed slot index (an optional HDRU
// tail on the extra blob, not a new parameter), so the slot name
// comes back on restore. bank.pz08 is unchanged. The painted header
// version is read from product.h when the skins are baked.
// v0.9.6: user-bank blobs also carry *per-slot* kit keys and
// LFO step tables (a "PSLT" tail after the live dump), so Load User
// after loadExtraState restores each slot's tables. FX Type/Mix
// auto-enable still uses LoadGuard for official loads, and also skips
// coupling on a per-parameter host recall that is not a live edit
// (fx_sw was just written, or Type/Mix is being re-applied at the
// same value). Live Type/Mix gestures still couple.
// v0.9.4: FX Type/Mix auto-enable uses an explicit loading flag around
// setProgram, chunk/session loads and user-slot loads, so a host that
// recalls parameters slowly or out of order cannot turn the insert on
// for the 170 factory programs that store Type>0 with the switch off.
// loadExtraState now restores user-slot values, MIDI learn, kit keys
// and LFO steps from bank.pz08 / the session extra blob (best-effort).
// v0.9.3: a live edit of FX Type or FX Mix turns the insert FX switch
// on (type is Chorus or Delay) or off (type is Off). Program and session
// loads keep the stored switch, so factory audio is unchanged.
// v0.9.1: the user-bank worker retries until bank.pz08 is written, and
// the audio thread never overwrites a buffer that is mid-fwrite.
// v0.9: MIDI Learn scales CC 0–127 across each param's normalised range;
// program change, user-slot load and Save User (fopen) are deferred off
// the audio thread; Clockwork Pad routes LFO2 to cutoff; Structure Sync
// resets fxm_ph and pcm_pos_r; program-change level carry-over is gone
// (MFX smoothers snap to the new program); Pluck Sequence, FXM Prism
// and Clockwork Pad sit in −24..−18 dBFS isolated.
// v0.8: NiNi batch-3 (LfoCore, FxmPcm, DrumVoice/KitComp, MFX pack 3,
// AmpSpace/HoldFlags) plus GAPS engine/UI (pitch KF, KIT/LFO/SYS pages,
// FX matrix dests, user banks, MIDI learn, program change).
// v0.7: oneshot voice free, Analog Horns trim, EQ set-gate,
// Junction Full cap + zero-reso speedup, P1-On chunk heal.
// v0.6: NiNi batch-2 DSP (EQ, matrix, fades, Junction, pitch extras) plus
// v0.5 review fixes (prepare-path, MultiSaw X-Mod, kit hats, oneshot).
// v0.4: four-partial tone engine (VA, PCM, multi-saw, noise), filter, envelopes,
// two LFOs, structure, unison, portamento, a four-slot matrix, the v0.1
// chorus/delay/reverb, two MFX slots wrapping the vendored effects library,
// and an MFX preset selector per slot (54 original effect presets).
// Factory programs are original. The Core wave ROM is mmap'd from
// Content/waves/bank.bin and shared by every instance. If the bank is
// missing the engine falls back to built-in VA.
//
// Product name, manufacturer and UID live in product.h (and plugin.json).
//
// Parameter 0 is Volume (nudged on every host load; smoothed, no side effects).
// Pitch bend is bipolar, 0 at rest. Mod wheel (CC1) adds vibrato.

#include "mpc_plugin.h"
#include "product.h"
#include "engine.h"
#include "presets.h"
#include "legacy_order.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <cstdio>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <atomic>
#include <cstdint>

class PureZen : public mpc::Plugin
{
public:
    struct Declare {
        mpc::Plugin* plug = nullptr;
        void f(const char* id, const char* name, float lo, float hi, float& def,
               const char* unit, int dec) {
            plug->addParam(mpc::floatParam(id, name, lo, hi, def, unit, dec));
        }
        void i(const char* id, const char* name, int lo, int hi, int& def, const char* unit) {
            plug->addParam(mpc::intParam(id, name, lo, hi, def, unit));
        }
        void b(const char* id, const char* name, bool& def) {
            plug->addParam(mpc::boolParam(id, name, def));
        }
        void c(const char* id, const char* name, const std::vector<std::string>& ch, int& def) {
            plug->addParam(mpc::choiceParam(id, name, ch, def));
        }
    };
    struct Pull {
        mpc::Plugin* plug = nullptr;
        int idx = 0;
        void f(const char*, const char*, float, float, float& x, const char*, int) { x = plug->get(idx++); }
        void i(const char*, const char*, int, int, int& x, const char*) { x = plug->getInt(idx++); }
        void b(const char*, const char*, bool& x) { x = plug->getBool(idx++); }
        void c(const char*, const char*, const std::vector<std::string>&, int& x) { x = plug->getInt(idx++); }
    };

    static mpc::PluginInfo makeInfo() {
        mpc::PluginInfo info;
        info.name         = product::kName;
        info.vendor       = product::kManufacturer;
        info.uniqueId     = MPC_FOURCC(product::kUid0, product::kUid1, product::kUid2, product::kUid3);
        info.version      = product::kVersion;
        info.isInstrument = true;
        info.numInputs    = 0;
        info.numOutputs   = 2;
        info.tailSamples  = 44100 * 4;
        return info;
    }

    PureZen() : mpc::Plugin(makeInfo()) {
        // v1.2.8: scan Content/user/samples BEFORE any parameter is
        // declared — the PCM wave list, the category list, the
        // library tables and the program list all grow by whatever
        // the user dropped in. One scan per process; when no files
        // are present, nothing in this constructor changes at all.
        {
            // The scan MUST precede the first factory() build in
            // this process: factory construction runs the v1.2.3
            // unflatten visitor, which builds the PCM wave and
            // category choice lists as a side effect.
            purezen::user::scan(mpc::contentPath("user/samples"));
            const auto& fac0 = purezen::factory();
            // De-duplicate user names against the factory library
            // and each other ("Name", "Name 2", ...), before any
            // choice list or program list reads them.
            if (purezen::user::count() > 0) {
                std::vector<std::string> used;
                used.reserve(fac0.size() + (size_t)purezen::user::count());
                for (const auto& pr : fac0) used.emplace_back(pr.name ? pr.name : "");
                for (int i = 0; i < purezen::user::count(); ++i) {
                    auto& w = purezen::user::waves()[(size_t)i];
                    if (std::find(used.begin(), used.end(), w.name) == used.end()) {
                        used.push_back(w.name);
                        continue;
                    }
                    std::string uniq = w.name;
                    for (int k = 2; std::find(used.begin(), used.end(), uniq) != used.end(); ++k) {
                        char suffix[8];
                        std::snprintf(suffix, sizeof(suffix), " %d", k);
                        std::string stem = w.name;
                        if (stem.size() + std::strlen(suffix) > 24)
                            stem.resize(24 - std::strlen(suffix));
                        uniq = stem + suffix;
                    }
                    w.name = uniq;
                    used.push_back(uniq);
                }
            }
            // Library membership for every category, factory members
            // plus the user category's program indices.
            lib_members_ = purezen::categoryMembers();
            lib_members_.resize((size_t)purezen::kUserCat + 1);
            for (int i = 0; i < purezen::user::count(); ++i)
                lib_members_[(size_t)purezen::kUserCat].push_back((int)fac0.size() + i);
        }
        purezen::ToneParams init;
        Declare d;
        d.plug = this;
        visitParams(d, init);
        // v0.5 edit-buffer for the selected partial. After Kit (292).
        // Not in flatten() / chunks. Indices are hard-coded — do not
        // derive Quality or MFX from numParams(), which now includes these.
        {
            purezen::PartialParams ep;
            visitEditPartial(d, ep);
        }
        // v0.6 append-only block, after the 346 existing params.
        visitV06(d, init);
        {
            purezen::PartialParams ep;
            visitEditV06(d, ep);
        }
        visitV08(d, init);
        {
            purezen::PartialParams ep;
            visitEditV08(d, ep);
        }

        // v0.9.6 append-only header readouts, after the existing 864.
        // Display-only: not automatable. Old sessions still load because
        // these ids are new; the first 864 parameters are unchanged.
        // formatValue returns the live program name and "nnn / N".
        {
            mpc::Param nm = mpc::intParam("hdr_prog_name", "Prog Name", 0, 1023, 0);
            nm.automatable = false;
            hdr_name_ = addParam(nm);
            mpc::Param nu = mpc::intParam("hdr_prog_num", "Prog Num", 0, 1023, 0);
            nu.automatable = false;
            hdr_num_ = addParam(nu);
            // v1.0.0 append-only Program browser, after 864/865.
            // Choice list is "Category: Name". Not written by flatten();
            // syncHeaderReadouts keeps it in step with currentProgram_.
            // v1.2.8: user programs append to the browser list.
            std::vector<std::string> prog_list = purezen::namesProgramList();
            for (int i = 0; i < purezen::user::count(); ++i)
                prog_list.emplace_back(std::string(purezen::kUserCatName) + ": "
                                       + purezen::user::wave(i)->name);
            mpc::Param bp = mpc::choiceParam("browse_prog", "Program",
                                             prog_list, 0);
            browse_prog_ = addParam(bp);
            // Browse Category is a separate append-only control so
            // parameter 38 (tone metadata) can still be recalled without
            // calling setProgram and wiping a just-restored session.
            mpc::Param bc = mpc::choiceParam("browse_cat", "Category",
                                             purezen::namesCat(), 0);
            browse_cat_ = addParam(bc);
        }
        // v1.1.3 library Sound, after 866/867 (868 replaces the v1.1.2
        // pick-list flags 868-871, which were UI-only and never in programs).
        // Position of the current program in its category, 1-based.
        {
            mpc::Param so = mpc::intParam("lib_sound", "Sound", 1,
                                          std::max(purezen::maxCategorySize(),
                                                   purezen::user::count()), 1);
            sound_ = addParam(so);
        }
        // v1.2.6 append-only (869/870), matching the shipped v1.2.3+
        // engine: a global MIDI Transpose knob (-24..+24 st, shown on
        // every skin page and bound to Q-Link 1) and the MIDI Key
        // display frame for the skin's animated keyboard (0 = no key,
        // else last-held raw note + 1; display-only, driven on note
        // on/off below). Neither is stored in programs.
        {
            mpc::Param tp = mpc::intParam("midi_transpose", "MIDI Transpose", -24, 24, 0, "st");
            transpose_ = addParam(tp);
            mpc::Param kf = mpc::intParam("midi_key_frame", "MIDI Key", 0, 128, 0);
            kf.automatable = false;
            key_frame_ = addParam(kf);
        }
        // v1.3.0 append-only (871/872): Prog Prev / Prog Next triggers
        // for the touchscreen preset arrows. Momentary: the stored
        // value means nothing; a live ON set steps the program and the
        // engine resets the trigger to OFF (v1.3.1 momentary law, see
        // parameterChanged). Their presence in a chunk also marks the
        // chunk as v1.3.0+ (the program order changed in v1.3.0).
        {
            mpc::Param pv = mpc::boolParam("prog_prev", "Prog Prev", false);
            pv.automatable = false;
            prog_prev_ = addParam(pv);
            mpc::Param nx = mpc::boolParam("prog_next", "Prog Next", false);
            nx.automatable = false;
            prog_next_ = addParam(nx);
        }
        // v1.3.2 append-only (873..895): the BROWSE category/sound grid.
        // 873 browse_view: 0 = category grid, 1 = sound grid. The engine
        // flips it to 1 on a live Category set; the skin's back button
        // (a lone toggle on this param) flips it back. Page/zone
        // visibility keys on it via IndexedEnabling.
        // 874 browse_page: engine-maintained page inside the category.
        // 875 slot_pick: choice, steps 0..15 = tap on that grid slot,
        // 16 = idle. The engine loads the slot's program and resets to
        // idle, so every tap is a fresh change (the 871/872 law).
        // 876/877 page_prev/page_next: momentary triggers like 871/872.
        // 878 slot_lit: readout, slot (0..15) holding the current
        // program on the shown page, 16 = none.
        // 879..894 slot_name_0..15: readouts whose VALUE is the program
        // index shown in the slot (1023 = empty); formatValue renders
        // "NN Name" from the real program table, never painted text.
        // 895 cat_title: readout, value = category index; formatValue
        // renders "Name - N sounds" for the Page B title.
        {
            mpc::Param vw = mpc::boolParam("browse_view", "Browse Sounds", false);
            vw.automatable = false;
            browse_view_ = addParam(vw);
            mpc::Param pg = mpc::intParam("browse_page", "Browse Page", 0, 63, 0);
            pg.automatable = false;
            browse_page_ = addParam(pg);
            std::vector<std::string> slotNames;
            for (int s = 0; s < 16; ++s) {
                char b[16]; std::snprintf(b, sizeof b, "Slot %d", s + 1);
                slotNames.emplace_back(b);
            }
            slotNames.emplace_back("-");
            mpc::Param pk = mpc::choiceParam("slot_pick", "Pick Sound", slotNames, 16);
            pk.automatable = false;
            slot_pick_ = addParam(pk);
            mpc::Param pp = mpc::boolParam("page_prev", "Page Prev", false);
            pp.automatable = false;
            page_prev_ = addParam(pp);
            mpc::Param pn = mpc::boolParam("page_next", "Page Next", false);
            pn.automatable = false;
            page_next_ = addParam(pn);
            mpc::Param li = mpc::intParam("slot_lit", "Slot Lit", 0, 16, 16);
            li.automatable = false;
            slot_lit_ = addParam(li);
            slot_name0_ = -1;
            for (int s = 0; s < 16; ++s) {
                char id[24], nm[24];
                std::snprintf(id, sizeof id, "slot_name_%d", s);
                std::snprintf(nm, sizeof nm, "Slot Name %d", s + 1);
                mpc::Param sn = mpc::intParam(id, nm, 0, 1023, 1023);
                sn.automatable = false;
                int ix = addParam(sn);
                if (s == 0) slot_name0_ = ix;
            }
            mpc::Param ct = mpc::intParam("cat_title", "Category Title", 0, 63, 0);
            ct.automatable = false;
            cat_title_ = addParam(ct);
        }

        const auto& fac = purezen::factory();
        int pidx = 0;
        for (const auto& pr : fac) {
            auto vals = purezen::flatten(pr.tone);
            // So setProgram writes the readout indices and the host
            // refreshes the Labels the same way it refreshes QUALITY.
            vals.push_back((float)pidx);
            vals.push_back((float)pidx);
            addProgram(pr.name, std::move(vals));
            pidx++;
        }

        // v1.2.8: one program per user WAV, appended after the
        // factory library in the "User Samples" category. Partial 1
        // is a plain PCM partial on the sample's wave group with the
        // filter fully open. A looped file sustains while held; any
        // other file is a one-shot whose amp envelope is sized to
        // the file's duration (envelope time law: envSec(t) =
        // 0.0015 * 9000^(t/1023) seconds, inverted below).
        for (int i = 0; i < purezen::user::count(); ++i) {
            const purezen::user::UserWave* w = purezen::user::wave(i);
            purezen::ToneParams t = purezen::base(purezen::kUserCat, -6.f, 10, 1);
            purezen::PartialParams p;
            p.on = true;
            p.osc_type = purezen::kOscPCM;
            p.pcm_wave = purezen::user::group_of(i);
            p.cutoff = 1023.f;
            p.reso = 0.f;
            p.flt_type = purezen::kFltLPF;
            p.flt_kf = 0.f;
            p.flt_vs = 0.f;
            p.amp_level = 120.f;
            p.amp_vs = 30.f;
            auto envParam = [](float sec) {
                if (sec <= 0.0015f) return 0.f;
                const float v = 1023.f * (std::log(sec / 0.0015f) / std::log(9000.f));
                return v < 0.f ? 0.f : (v > 1023.f ? 1023.f : v);
            };
            p.amp_a = envParam(0.002f);
            if (w->looped) {
                p.oneshot = false;
                p.amp_d = envParam(0.25f);
                p.amp_s = 1000.f;
                p.amp_r = envParam(0.28f);
            } else {
                p.oneshot = true;
                const float dur = w->seconds > 0.05f ? w->seconds : 0.05f;
                float rsec = dur * 0.12f;
                if (rsec < 0.06f) rsec = 0.06f;
                if (rsec > 1.2f) rsec = 1.2f;
                float dsec = dur - rsec;
                if (dsec < 0.05f) dsec = 0.05f;
                p.amp_d = envParam(dsec);
                p.amp_s = 1000.f;
                p.amp_r = envParam(rsec);
            }
            t.p[0] = p;
            auto vals = purezen::flatten(t);
            vals.push_back((float)pidx);
            vals.push_back((float)pidx);
            addProgram(w->name.c_str(), std::move(vals));
            pidx++;
        }

        // v1.0.1: old (v0.5..v0.9.9) program index -> current index, by
        // name. Built once here on the UI thread; read-only afterwards.
        // v1.1.3: removed near-duplicates resolve to the program they duplicated.
        for (int i = 0; i < purezen::kLegacyProgramCount; ++i)
            legacy_map_[i] = purezen::programIndexByName(purezen::kLegacyProgramOrder[i]);

        // Append-only core: v0.1=263, v0.2=+26 MFX, v0.3=+2 presets,
        // v0.4=+Quality at 291, v0.5=+Kit at 292. Edit buffer starts at 293.
        quality_     = 291;
        fx_sw_       = 19;   // "FX" on/off, append-only from v0.1
        fx_type_     = 20;   // Off / Chorus / Delay
        fx_mix_      = 23;
        mfx1_preset_ = 289;
        mfx2_preset_ = 290;
        mfx1_sw_     = 263;
        mfx1_type_   = 264;
        mfx1_p0_     = 265;
        mfx2_sw_     = 276;
        mfx2_type_   = 277;
        mfx2_p0_     = 278;

        // Load the wave ROM and size DSP on the UI thread so process()
        // and a later prepare() never allocate or take a lock.
        std::string err;
        engine_.load_bank(mpc::contentPath("waves/bank.bin"));
        // v1.2.8: append the user's converted WAVs to the shared
        // bank (wave groups kNumWaveGroups..). No-op when none.
        purezen::user::install();
        engine_.prepare(44100.0f, 512);
        for (int i = 0; i < 128; i++) learn_cc_[i] = -1;
        for (int i = 0; i < 32; i++)
            users_[i].vals.resize((size_t)purezen::kEditV08Base_);
        for (int i = 0; i < 2; i++) {
            fbuf_[i].assign(kUserBlobCap_, (uint8_t)0);
            flen_[i].store(0, std::memory_order_relaxed);
            fgen_[i].store(0, std::memory_order_relaxed);
            fstate_[i].store(kBufIdle, std::memory_order_relaxed);
        }
        latest_.store(-1, std::memory_order_relaxed);
        write_delay_ms_.store(0, std::memory_order_relaxed);
        write_ok_.store(0, std::memory_order_relaxed);
        last_fx_type_ = getInt(fx_type_);
        last_fx_mix_  = get(fx_mix_);
        tryReadUserFile();
        file_run_.store(true, std::memory_order_relaxed);
        file_thread_ = std::thread([this]{ fileWriterLoop(); });
    }

    ~PureZen() override {
        file_run_.store(false, std::memory_order_relaxed);
        if (file_thread_.joinable()) file_thread_.join();
    }
    PureZen(const PureZen&) = delete;
    PureZen& operator=(const PureZen&) = delete;

    // Test hooks for tools/userbank_write_test.cpp. Not used by the UI.
    void debugSetWriteDelayMs(int ms) { write_delay_ms_.store(std::max(0, ms), std::memory_order_relaxed); }
    int  debugWriteOk() const { return write_ok_.load(std::memory_order_relaxed); }
    bool debugWriterIdle() const {
        int i = latest_.load(std::memory_order_acquire);
        if (i < 0) return true;
        int st = fstate_[i].load(std::memory_order_acquire);
        return st != kBufReady && st != kBufWriting && st != kBufPacking;
    }
    void debugSaveUserBlob(std::vector<uint8_t>& out) { saveUserBlob(out); }
    void debugLoadExtraState(const uint8_t* data, size_t size) { loadUserBank(data, size, false); }

    // Test hooks for tools/userbank_roundtrip_test.cpp. Kit keys and LFO
    // step tables are extra-state, not regular params, so the tests need
    // a way to read them back after a load without going through the
    // per-step editor (which would write the table).
    bool debugKitUser(int midi) const {
        int i = midi - 21; if (i < 0 || i >= 88) return false;
        return kit_keys_[i].user;
    }
    float debugKitLevel(int midi) const {
        int i = midi - 21; if (i < 0 || i >= 88) return 0.f;
        return kit_keys_[i].level;
    }
    float debugKitPan(int midi) const {
        int i = midi - 21; if (i < 0 || i >= 88) return 0.f;
        return kit_keys_[i].pan;
    }
    float debugKitDecay(int midi) const {
        int i = midi - 21; if (i < 0 || i >= 88) return 0.f;
        return kit_keys_[i].decay;
    }
    bool debugStepCustom(int partial) const {
        if (partial < 0 || partial > 3) return false;
        return steps_[partial].custom;
    }
    float debugStepVal(int partial, int step) const {
        if (partial < 0 || partial > 3 || step < 0 || step > 15) return 0.f;
        return steps_[partial].v[step];
    }
    int debugStepCrv(int partial, int step) const {
        if (partial < 0 || partial > 3 || step < 0 || step > 15) return 0;
        return steps_[partial].c[step];
    }


    void prepare(double sampleRate, int maxBlockSize) override {
        sr_ = (float)sampleRate;
        if (maxBlockSize > max_block_) max_block_ = maxBlockSize;
        // Official prepare (host thread): may allocate. Size FX for this
        // block and keep the stored max so process() never needs to.
        engine_.prepare(sr_, max_block_);
        prepared_ = true;
        updateLatency();
    }

    void reset() override {
        // Mid-note program change: keep sounding voices and pick up new
        // parameters on the next block. Full reset when nothing is held.
        if (!engine_.keep_across_program_change())
            engine_.reset();
        // After a chunk or program load the framework calls reset()
        // (and on resume). Heal the edit buffer from the real partials
        // on the next process() so a stale v0.5 "Part On=Off" cannot
        // mute Partial 1.
        heal_edit_ = true;
    }

    void process(mpc::ProcessContext& ctx) override {
        if (!prepared_ && !engine_.is_ready())
            return;
        // Marks the audio thread so file I/O and heap paths refuse to run.
        struct RtGuard {
            std::atomic<bool>& f;
            explicit RtGuard(std::atomic<bool>& f) : f(f) { f.store(true, std::memory_order_release); }
            ~RtGuard() { f.store(false, std::memory_order_release); }
        } rt(in_process_);
        struct RtMark {
            RtMark()  { tl_rt_outside_bk_ = true; }
            ~RtMark() { tl_rt_outside_bk_ = false; }
        } rtmark;
        prepared_ = true;
        // v1.0.3: the session/program bookkeeping below must not run while
        // the host thread is inside effSetChunk / effSetProgram (see
        // hostEnter). The audio thread only try-locks; if the host holds
        // it, this block skips the bookkeeping and the next block does it.
        if (tryBookkeeping()) {
            tl_rt_outside_bk_ = false;
            tl_in_bk_ = true;
            expireLegacyWindow();
            finishChunkLoad();
            applyDeferred();
            syncHeaderReadouts();
            tl_in_bk_ = false;
            tl_rt_outside_bk_ = true;
            endBookkeeping();
            // v1.1.1: call the host only after releasing bk_busy_. A host
            // that holds its own mutex around effSetProgram (UI thread
            // spinning in hostEnter) and takes it again in UpdateDisplay
            // would otherwise deadlock with this thread.
            if (display_pending_) { display_pending_ = false; requestDisplayUpdate(); }
        }
        // End of a host parameter batch (chunk load, program change, or a
        // single Q-Link). Fresh dirty flags for the next batch.
        slot_dirty_ = 0;
        // Mid-stream SR change: coefficients only. Never call Engine::prepare
        // from process() — it allocates delay lines.
        if (ctx.sampleRate > 1.0 && std::fabs((float)ctx.sampleRate - sr_) > 0.5f) {
            sr_ = (float)ctx.sampleRate;
            engine_.setSampleRate(sr_);
        }
        if (heal_edit_) {
            // Chunk / program / resume: real P1–P4 already hold the
            // loaded values. Do not write the (possibly stale) edit
            // buffer over them; pullParams will sync edit from them.
            heal_edit_ = false;
            edit_dirty_ = false;
        } else if (edit_dirty_) {
            writeThroughEdit();
            edit_dirty_ = false;
        }
        pullParams();
        updateLatency();
        if (ctx.transport.tempoValid && ctx.transport.bpm > 1.0)
            engine_.set_tempo((float)ctx.transport.bpm);

        int pos = 0, ev = 0;
        while (ev < ctx.numMidiEvents) {
            int off = ctx.midi[ev].sampleOffset;
            if (off < pos) off = pos;
            if (off > ctx.numFrames) off = ctx.numFrames;
            if (off > pos) {
                render(ctx, pos, off);
                pos = off;
            }
            handleMidi(ctx.midi[ev]);
            ++ev;
        }
        if (pos < ctx.numFrames)
            render(ctx, pos, ctx.numFrames);
    }

    bool formatValue(int index, float plain, std::string& out) override {
        char buf[48];
        if (index == hdr_name_) {
            const int us = hdr_user_slot_.load(std::memory_order_acquire);
            if (us >= 0 && us < 32 && users_[us].used && users_[us].name[0]
                    && currentProgram() == hdr_user_prog_.load(std::memory_order_acquire)) {
                out = users_[us].name;
                return true;
            }
            const char* n = programName(currentProgram());
            out = (n && n[0]) ? n : "—";
            return true;
        }
        if (index == sound_) {
            // The program at this position of the chosen category.
            const int pg = programForSound((int)std::lround(plain));
            const char* n = pg >= 0 ? programName(pg) : nullptr;
            out = (n && n[0]) ? n : "—";
            return true;
        }
        if (index == hdr_num_) {
            std::snprintf(buf, sizeof(buf), "%03d / %d",
                          currentProgram() + 1, numPrograms());
            out = buf;
            return true;
        }
        // v1.3.2 grid readouts.
        if (index == browse_page_ && browse_page_ >= 0) {
            const int cat = catOfProgram(currentProgram());
            int pages = 1;
            if (cat >= 0 && cat < (int)lib_members_.size() &&
                !lib_members_[(size_t)cat].empty())
                pages = (int)((lib_members_[(size_t)cat].size() + 15) / 16);
            std::snprintf(buf, sizeof(buf), "%d / %d",
                          (int)std::lround(plain) + 1, pages);
            out = buf;
            return true;
        }
        if (slot_name0_ >= 0 && index >= slot_name0_ && index < slot_name0_ + 16) {
            const int v = (int)std::lround(plain);
            if (v < 0 || v >= numPrograms()) { out = ""; return true; }
            const char* n = programName(v);
            char big[96];
            std::snprintf(big, sizeof(big), "%2d  %s", v + 1, n ? n : "");
            out = big;
            return true;
        }
        if (index == cat_title_ && cat_title_ >= 0) {
            const int c = (int)std::lround(plain);
            const char* nm = (c == purezen::kUserCat) ? purezen::kUserCatName
                : (c >= 0 && c < purezen::kNumCats) ? purezen::kCatNames[c] : "";
            const int cnt = (c >= 0 && c < (int)lib_members_.size())
                                ? (int)lib_members_[(size_t)c].size() : 0;
            char big[96];
            std::snprintf(big, sizeof(big), "%s - %d sounds", nm, cnt);
            out = big;
            return true;
        }
        if (index == transpose_) {
            std::snprintf(buf, sizeof(buf), "%+d", (int)std::lround(plain));
            out = buf;
            return true;
        }
        if (index == 0) {
            std::snprintf(buf, sizeof(buf), "%+.1f dB", (double)plain);
            out = buf; return true;
        }
        auto fmtMfx = [&](int typeIdx, int p0) -> bool {
            if (index < p0 || index >= p0 + 11) return false;
            int type = getInt(typeIdx);
            int id = index - p0;
            if (type <= 0 || id >= purezen::fx::MfxSlot::numParamsFor(type)) {
                out = "--"; return true;
            }
            char val[24];
            purezen::fx::MfxSlot::formatDisplay(type, id, plain, val, 24);
            const char* nm = purezen::fx::MfxSlot::paramNameFor(type, id);
            std::snprintf(buf, sizeof(buf), "%s %s", nm ? nm : "", val);
            out = buf; return true;
        };
        if (fmtMfx(mfx1_type_, mfx1_p0_)) return true;
        if (fmtMfx(mfx2_type_, mfx2_p0_)) return true;
        return false;
    }

    // Selecting an MFX preset writes its effect type and 0..1 values into
    // the matching slot. The user can still tweak the P knobs afterwards.
    // Only runs when the user changes the preset index alone — not when a
    // chunk or program also restores the already-saved P knobs (those are
    // written first, which sets slot_dirty_).
    void parameterChanged(int index, float plain) override {
        // v1.0.3: isLoading() is plugin-wide, so while the host thread is
        // inside a chunk load the audio thread's own parameter traffic
        // would also look like a load and re-trigger finishChunkLoad as a
        // non-session load (closing the old-project window early). Only
        // count writes from the host thread or from the audio thread's
        // bookkeeping section.
        if (isLoading() && !syncing_header_ && !tl_rt_outside_bk_) {
            chunk_pending_finish_.store(true, std::memory_order_release);
            if (index == hdr_name_ || index == hdr_num_) {
                hdr_loaded_in_guard_.store(true, std::memory_order_release);
                chunk_saw_hdr_.store(true, std::memory_order_release);
            } else if (index == browse_prog_ || index == browse_cat_) {
                // Only a v1.0.0+ session chunk writes these ids under
                // LoadGuard (setProgram and Load User stop at 835/833).
                chunk_saw_browse_.store(true, std::memory_order_release);
            } else if (index == sound_) {
                // v1.1.3+ chunk: its 864/865 are already in the 196 order.
                chunk_saw_browse_.store(true, std::memory_order_release);
                chunk_saw_v113_.store(true, std::memory_order_release);
            } else if (index == prog_prev_ || index == prog_next_) {
                // v1.3.0+ chunk: it writes the arrow triggers, so its
                // program index is already in the category-block order
                // and must not be remapped by remapV1212Chunk.
                chunk_saw_v130_.store(true, std::memory_order_release);
            }
        }
        // Compare against the previous Type/Mix *before* we update the
        // snapshot, and update even during applying_preset_ (user-slot
        // load) so a later same-value write is not treated as a live edit.
        const int   cur_type = (index == fx_type_) ? (int)std::lround(plain)
                                                   : getInt(fx_type_);
        const float cur_mix  = (index == fx_mix_)  ? plain : get(fx_mix_);
        const bool  is_ty_mx = (index == fx_type_ || index == fx_mix_);
        bool unchanged = false;
        if (index == fx_type_)
            unchanged = (cur_type == last_fx_type_);
        else if (index == fx_mix_)
            unchanged = (std::fabs(cur_mix - last_fx_mix_) < 1e-3f);
        if (index == fx_type_) last_fx_type_ = cur_type;
        if (index == fx_mix_)  last_fx_mix_  = cur_mix;
        if (applying_preset_ || applying_edit_) return;
        // Library browser: a live Category change jumps to the first
        // program in that category unless the current program is already
        // in it. A live Program change calls setProgram. Official
        // program / session / chunk / user-slot loads use LoadGuard
        // (isLoading()) and must not jump.
        if (!isLoading() && !syncing_header_) {
            if (index == browse_cat_ && browse_cat_ >= 0) {
                const int cat = (int)std::lround(plain);
                const int cur = currentProgram();
                const bool already = (cur >= 0 && catOfProgram(cur) == cat);
                if (!already) {
                    const int dest = (cat == purezen::kUserCat && purezen::user::count() > 0)
                        ? purezen::factoryCount()
                        : purezen::firstProgramInCategory(cat);
                    if (dest >= 0 && dest != cur) {
                        legacy_armed_.store(false, std::memory_order_release);
                        setProgram(dest);
                    }
                }
                // v1.3.2 grid: a live Category pick (grid tap or the
                // Category knob/Q-Link) flips the BROWSE page to the
                // sound grid, landed on the page holding the current
                // program. The per-block sync keeps the page following
                // the program from here.
                if (browse_view_ >= 0) {
                    set(browse_view_, 1.0f);
                    notifyHostParameterChanged(browse_view_);
                }
                if (browse_page_ >= 0) {
                    const int pos = soundForProgram(currentProgram());
                    set(browse_page_, (float)(pos > 0 ? (pos - 1) / 16 : 0));
                    notifyHostParameterChanged(browse_page_);
                }
                return;
            } else if (index == slot_pick_ && slot_pick_ >= 0) {
                // v1.3.2 grid: a tap on a sound slot loads that slot's
                // program (page * 16 + slot inside the current
                // category). Empty slots (past the category's end) do
                // nothing. The pick always resets to idle (16) so the
                // next tap is a fresh change even on the same slot.
                const int s = (int)std::lround(plain);
                if (s < 16) {
                    const int cat = catOfProgram(currentProgram());
                    if (cat >= 0 && cat < (int)lib_members_.size()) {
                        const auto& m = lib_members_[(size_t)cat];
                        const int idx = getInt(browse_page_) * 16 + s;
                        if (idx >= 0 && idx < (int)m.size() && m[(size_t)idx] != currentProgram()) {
                            legacy_armed_.store(false, std::memory_order_release);
                            setProgram(m[(size_t)idx]);
                        }
                    }
                    set(slot_pick_, 16.0f);
                    notifyHostParameterChanged(slot_pick_);
                    return;
                }
            } else if ((index == page_prev_ || index == page_next_) &&
                       (page_prev_ >= 0 && page_next_ >= 0)) {
                // v1.3.2 grid page stepper: momentary law like 871/872.
                // Steps the shown page inside the current category,
                // clamped at both ends; never moves the program.
                if (plain >= 0.5f) {
                    const int cat = catOfProgram(currentProgram());
                    int pages = 1;
                    if (cat >= 0 && cat < (int)lib_members_.size() &&
                        !lib_members_[(size_t)cat].empty())
                        pages = (int)((lib_members_[(size_t)cat].size() + 15) / 16);
                    int p = getInt(browse_page_) + ((index == page_next_) ? 1 : -1);
                    if (p < 0) p = 0;
                    if (p > pages - 1) p = pages - 1;
                    set(browse_page_, (float)p);
                    notifyHostParameterChanged(browse_page_);
                    set(index, 0.0f);
                    notifyHostParameterChanged(index);
                    return;
                }
            } else if (index == browse_prog_ && browse_prog_ >= 0) {
                const int pg = (int)std::lround(plain);
                if (pg >= 0 && pg < numPrograms() && pg != currentProgram()) {
                    legacy_armed_.store(false, std::memory_order_release);
                    setProgram(pg);
                    return;
                }
            } else if (index == sound_ && sound_ >= 0) {
                // v1.1.3 library: step within the chosen category.
                const int pg = programForSound((int)std::lround(plain));
                if (pg >= 0 && pg != currentProgram()) {
                    legacy_armed_.store(false, std::memory_order_release);
                    setProgram(pg);
                    return;
                }
            } else if (index == prog_prev_ || index == prog_next_) {
                // v1.3.1 momentary law (the proven A.C.3. BASS rule,
                // ported to this engine): step ONLY when the incoming
                // value is ON; an OFF set never steps. v1.3.0 stepped on
                // ANY live set, so the release half of a tap (and any
                // other OFF traffic) stepped again -- on hardware the
                // arrows ran on like a slide control. After a step the
                // engine returns the trigger to OFF and tells the host
                // (the momentary half BASS's wrapper does for free; this
                // SDK's wrapper does not), so the skin's Toggle Switch
                // always flips OFF->ON: every tap is exactly one ON set,
                // a press/release pair steps once, and a held or dragged
                // finger sends nothing more for a bool -- no accumulation.
                // Direction law (Wallace): Prog Next (872, the ^ arrow)
                // steps FORWARD, Prog Prev (871, the v arrow) steps BACK,
                // clamped at both ends exactly like the Program knob.
                if (plain >= 0.5f) {
                    const int dest = currentProgram() + ((index == prog_next_) ? 1 : -1);
                    if (dest >= 0 && dest < numPrograms() && dest != currentProgram()) {
                        legacy_armed_.store(false, std::memory_order_release);
                        v1212_armed_.store(false, std::memory_order_release);
                        setProgram(dest);
                    }
                    // Momentary reset (also at the clamped ends, so the
                    // toggle can never wedge): the re-entrant OFF set
                    // cannot step -- OFF sets never do.
                    set(index, 0.0f);
                    notifyHostParameterChanged(index);
                    return;
                }
            }
        }
        // Live-edit coupling: moving FX Type or FX Mix turns the insert
        // on (Chorus/Delay) or off (Off). Official program, session,
        // chunk and user-slot loads wrap their writes in LoadGuard
        // (isLoading()). A host that instead restores parameters one
        // at a time with no loading flag — after a delay, or after
        // setProgram has already returned — is handled here:
        //   * re-applying Type or Mix at the current value is not a
        //     live gesture, so it does not couple;
        //   * an explicit fx_sw write (the stored switch arriving on
        //     the same recall) pins coupling for a short window, and
        //     any further parameter in that window extends the pin,
        //     so a slow host walk cannot override the stored switch.
        // A later standalone Type/Mix *value change* (UI / Q-Link)
        // arrives after the pin expires and still couples.
        // The 50 ms pin is kept because neither the VST2 ABI nor this
        // SDK can tell a touchscreen or Q-Link edit from a host recall:
        // every write arrives through the same setParameter(index, value)
        // with no origin flag. The MPC draws the TUI itself, so the
        // plugin never sees a gesture (audioMasterBeginEdit is plugin
        // to host, not the other way around). Thread identity is not
        // reliable either: screen and knob edits arrive on the audio
        // thread, while project load, preset load and automation can
        // arrive on the UI thread, but a host may also recall on the
        // audio thread. Auto-enable is therefore the same-value skip
        // plus this hold, not a claimed source.
        // v0.9.7 re-checked for a non-timing origin. TUI actions are
        // only Q-Link, Show Overlay, Toggle Switch and Focus Lost —
        // none notify the plugin or switch function-key tabs.
        // FromGesture, TabLimited and Local/ handles are host-side
        // UI bindings and never arrive as a flag on setParameter.
        // audioMasterBeginEdit is plugin-to-host; effVendorSpecific
        // returns 0; the host contract does not give a reliable
        // automation-state distinction. Closing a Type-only recall
        // gap without also breaking real UI or Q-Link coupling is
        // not possible with this SDK, so this behaviour is unchanged.


        const int64_t now = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count();
        int64_t pin = fx_sw_pin_until_ms_.load(std::memory_order_relaxed);
        if (pin > now) {
            fx_sw_pin_until_ms_.store(now + (int64_t)kFxSwPinMs_,
                                      std::memory_order_relaxed);
            pin = now + (int64_t)kFxSwPinMs_;
        }
        if (index == fx_sw_ && !isLoading()) {
            fx_sw_pin_until_ms_.store(now + (int64_t)kFxSwPinMs_,
                                      std::memory_order_relaxed);
            pin = now + (int64_t)kFxSwPinMs_;
        }

        if (is_ty_mx && !isLoading()) {
            const bool pinned = pin > now;
            if (!unchanged && !pinned) {
                applying_edit_ = true;
                set(fx_sw_, cur_type > 0 ? 1.f : 0.f);
                applying_edit_ = false;
            }
        }
        // Partial (1–4) retargets the SOUND-page Part edit buffer.
        if (index == kPartSel_) {
            syncEditFromCurrent();
            displayUpdate();
        } else if (index >= kEditBase_ && index < kEditBase_ + kEditCount_) {
            // Defer the write-through until process(). A v0.5 (or v0.6)
            // session chunk can carry a stale Part On=Off in the edit
            // buffer; applying it here would mute Partial 1 before
            // reset()/process() can heal the edit from the real P1 On.
            edit_dirty_ = true;
        } else if (index >= purezen::kEditV06Base_
                && index < purezen::kEditV06Base_ + purezen::kEditV06Count_) {
            edit_dirty_ = true;
        } else if (index >= purezen::kEditV08Base_
                && index < purezen::kEditV08Base_ + purezen::kEditV08Count_) {
            edit_dirty_ = true;
        }
        if (index != kMidiLearn_ && index != kClearLearn_
            && index != kUserSave_ && index != kUserLoad_
            && index != kCopyOp_)
            last_touched_ = index;
        handleV08Actions(index, plain);
        const int slot = (index == mfx1_preset_) ? 1 : (index == mfx2_preset_) ? 2 : 0;
        auto touches = [&](int sw, int type, int p0) {
            return index == sw || index == type || (index >= p0 && index < p0 + 11);
        };
        if (touches(mfx1_sw_, mfx1_type_, mfx1_p0_) || touches(mfx2_sw_, mfx2_type_, mfx2_p0_)) {
            if (touches(mfx1_sw_, mfx1_type_, mfx1_p0_)) slot_dirty_ |= 1;
            if (touches(mfx2_sw_, mfx2_type_, mfx2_p0_)) slot_dirty_ |= 2;
            slot_dirty_at_ = std::chrono::steady_clock::now();
        }
        // Manual mode: changing the effect type loads that effect's own
        // defaults instead of leaving 0.5 on every knob. A chunk or program
        // then overwrites P with the saved values (P follows type in order).
        if ((index == mfx1_type_ || index == mfx2_type_)) {
            const int presetIdx = (index == mfx1_type_) ? mfx1_preset_ : mfx2_preset_;
            if (getInt(presetIdx) == 0) {
                const int type = (int)std::lround(plain);
                const int p0 = (index == mfx1_type_) ? mfx1_p0_ : mfx2_p0_;
                applying_preset_ = true;
                const int np = (type > 0) ? purezen::fx::MfxSlot::numParamsFor(type) : 0;
                for (int i = 0; i < 11; ++i)
                    set(p0 + i, (i < np) ? purezen::fx::MfxSlot::paramDefault(type, i) : 0.5f);
                applying_preset_ = false;
            }
        }
        if (slot == 0) return;
        if (slot_dirty_ & slot) {
            // Same burst as a chunk/program (P written first): keep those
            // values. A later standalone user change is a new burst.
            auto now = std::chrono::steady_clock::now();
            if (now - slot_dirty_at_ < std::chrono::milliseconds(5))
                return;
            slot_dirty_ &= ~slot;
        }
        const int pi = (int)std::lround(plain);
        if (pi < 1 || pi > purezen::fx::kNumFxPresets) return;
        const auto& pr = purezen::fx::kFxPresets[pi - 1];
        const int type = (int)pr.effect + 1;
        const int typeIdx = (slot == 1) ? mfx1_type_ : mfx2_type_;
        const int p0 = (slot == 1) ? mfx1_p0_ : mfx2_p0_;
        const int sw = (slot == 1) ? mfx1_sw_ : mfx2_sw_;
        applying_preset_ = true;
        set(sw, 1.f);
        set(typeIdx, (float)type);
        const int np = purezen::fx::MfxSlot::numParamsFor(type);
        for (int i = 0; i < 11; ++i)
            set(p0 + i, (i < np) ? pr.values[i] : 0.5f);
        if (std::strcmp(pr.name, "Eighth Chop") == 0 && np > 1)
            set(p0 + 1, 0.3125f); // 1/8 note (vendor Rate 0.50 is 2/3 beat)
        applying_preset_ = false;
    }

private:
    void writeThroughEdit() {
        int sel = getInt(kPartSel_);
        if (sel < 1) sel = 1;
        if (sel > 4) sel = 4;
        applying_edit_ = true;
        for (int i = 0; i < kEditCount_; ++i)
            set(kP1Base_ + (sel - 1) * kPartialStride_ + i, get(kEditBase_ + i));
        for (int i = 0; i < purezen::kEditV06Count_; ++i)
            set(purezen::kV06PartBase_ + (sel - 1) * purezen::kV06PartStride_ + i,
                get(purezen::kEditV06Base_ + i));
        for (int i = 0; i < purezen::kEditV08Count_; ++i)
            set(purezen::kV08PartBase_ + (sel - 1) * purezen::kV08PartStride_ + i,
                get(purezen::kEditV08Base_ + i));
        applying_edit_ = false;
    }

    void pullParams() {
        Pull p;
        p.plug = this;
        purezen::ToneParams t;
        visitParams(p, t);
        p.idx = purezen::kV06Base_;
        visitV06(p, t);
        p.idx = purezen::kV08Base_;
        visitV08(p, t);
        mergePersistent(t);
        engine_.set_params(t);
        syncEditFrom(t);
    }

    struct Push {
        mpc::Plugin* plug = nullptr;
        int idx = 0;
        void f(const char*, const char*, float, float, float& x, const char*, int) { plug->set(idx++, x); }
        void i(const char*, const char*, int, int, int& x, const char*) { plug->set(idx++, (float)x); }
        void b(const char*, const char*, bool& x) { plug->set(idx++, x ? 1.f : 0.f); }
        void c(const char*, const char*, const std::vector<std::string>&, int& x) { plug->set(idx++, (float)x); }
    };

    void syncEditFrom(purezen::ToneParams& t) {
        int sel = t.part_sel;
        if (sel < 1) sel = 1;
        if (sel > 4) sel = 4;
        applying_edit_ = true;
        Push q;
        q.plug = this;
        q.idx = kEditBase_;
        visitEditPartial(q, t.p[sel - 1]);
        Push q6;
        q6.plug = this;
        q6.idx = purezen::kEditV06Base_;
        visitEditV06(q6, t.p[sel - 1]);
        Push q8;
        q8.plug = this;
        q8.idx = purezen::kEditV08Base_;
        visitEditV08(q8, t.p[sel - 1]);
        applying_edit_ = false;
    }

    void syncEditFromCurrent() {
        Pull p;
        p.plug = this;
        purezen::ToneParams t;
        visitParams(p, t);
        syncEditFrom(t);
    }

    // Keep the skin's animated keyboard on the last-held raw note
    // (frame = note + 1, 0 when nothing is held), as the shipped
    // v1.2.3+ engine does. The frame follows the played note, not the
    // transposed pitch.
    void syncKeyFrame() {
        if (key_frame_ < 0) return;
        int frame = held_n_ > 0 ? held_[held_n_ - 1] + 1 : 0;
        if (getInt(key_frame_) != frame) set(key_frame_, (float)frame);
    }

    void handleMidi(const mpc::MidiEvent& e) {
        if (e.isNoteOn()) {
            int raw = e.note();
            if (held_n_ < 128) held_[held_n_++] = raw;
            syncKeyFrame();
            int tn = raw + (transpose_ >= 0 ? getInt(transpose_) : 0);
            if (tn >= 0 && tn <= 127)
                engine_.note_on((uint8_t)tn, e.velocity() / 127.0f);
        }
        else if (e.isNoteOff()) {
            int raw = e.note();
            for (int i = held_n_ - 1; i >= 0; i--) {
                if (held_[i] == raw) {
                    for (int k = i; k + 1 < held_n_; k++) held_[k] = held_[k + 1];
                    held_n_--;
                    break;
                }
            }
            syncKeyFrame();
            int tn = raw + (transpose_ >= 0 ? getInt(transpose_) : 0);
            if (tn >= 0 && tn <= 127)
                engine_.note_off((uint8_t)tn);
        }
        else if (e.isController() && e.controller() == 120) {
            held_n_ = 0; syncKeyFrame();
            engine_.all_sound_off(); // All Sound Off: immediate kill with a short fade
        }
        else if (e.isAllNotesOff()) {
            held_n_ = 0; syncKeyFrame();
            engine_.all_notes_off();
        }
        else if (e.isPitchBend()) {
            // pitchBend() is -8192..8191. Map to bipolar -1..1 (0 = centre).
            float v = (float)e.pitchBend() / 8192.0f;
            engine_.set_pitch_bend(std::clamp(v, -1.0f, 1.0f));
        } else if (e.isAftertouch()) {
            engine_.set_aftertouch(e.data[1] / 127.0f);
        } else if (e.status() == 0xA0) {
            engine_.set_poly_at(e.data[1], e.data[2] / 127.0f);
        } else if (e.isProgramChange()) {
            // Queue only — setProgram / loadUserSlot run at the start of
            // the next process() (applyDeferred), not mid-block.
            if (getBool(kPcEnable_)) {
                int pg = e.data[1];
                if (bank_msb_ >= 1)
                    pending_load_.store(pg % 32, std::memory_order_release);
                else if (pg >= 0 && pg < numPrograms())
                    pending_prog_.store(pg, std::memory_order_release);
            }
        } else if (e.isController()) {
            int cc = e.controller(), val = e.controllerValue();
            if (cc == 0) { bank_msb_ = val; }
            else if (cc == 32) { bank_lsb_ = val; }
            if (getBool(kMidiLearn_) && cc != 0 && cc != 32 && cc != 120 && cc != 123) {
                if (cc >= 0 && cc < 128 && last_touched_ >= 0)
                    learn_cc_[cc] = last_touched_;
                applying_edit_ = true;
                set(kMidiLearn_, 0.f);
                applying_edit_ = false;
            } else if (cc >= 0 && cc < 128 && learn_cc_[cc] >= 0) {
                int idx = learn_cc_[cc];
                // CC 0 = min, CC 127 = max, across the param's normalised range
                // (matches the manual). set() would write the raw 0–127 as a
                // plain value, which only works for 0–127 int params.
                setNormalised(idx, (float)val / 127.f);
            }
            if (cc == 1) engine_.set_mod_wheel(val / 127.0f);
            else if (cc == 64) engine_.set_sustain(val >= 64);
            else if (cc == 11) engine_.set_expression(val / 127.0f);
            engine_.set_cc(cc, val / 127.0f);
        }
    }

    void render(mpc::ProcessContext& ctx, int start, int end) {
        float* L = (ctx.numOutputs > 0 && ctx.outputs) ? ctx.outputs[0] : nullptr;
        float* R = (ctx.numOutputs > 1 && ctx.outputs) ? ctx.outputs[1] : nullptr;
        const int n = end - start;
        if (n <= 0) return;
        // Render into a small stack buffer then copy, so we never read
        // in-place input (instruments have none) and stay allocation-free.
        // Block sizes are 32–512; 512 floats * 2 is fine on the audio stack.
        float lbuf[512], rbuf[512];
        int done = 0;
        while (done < n) {
            int chunk = std::min(n - done, 512);
            engine_.process(lbuf, rbuf, chunk);
            if (L) std::memcpy(L + start + done, lbuf, (size_t)chunk * sizeof(float));
            if (R) std::memcpy(R + start + done, rbuf, (size_t)chunk * sizeof(float));
            done += chunk;
        }
    }

    void updateLatency() {
        int lat = engine_.latencySamples();
        if (lat != last_lat_) {
            last_lat_ = lat;
            setLatency(lat);
        }
    }

    purezen::Engine engine_;
    float sr_ = 44100.0f;
    bool prepared_ = false;
    int last_lat_ = 0;
    int mfx1_sw_ = 263, mfx1_type_ = 264, mfx1_p0_ = 265;
    int mfx2_sw_ = 276, mfx2_type_ = 277, mfx2_p0_ = 278;
    int mfx1_preset_ = 289, mfx2_preset_ = 290;
    int quality_ = 291;
    int fx_sw_ = 19, fx_type_ = 20, fx_mix_ = 23;
    int hdr_name_ = -1, hdr_num_ = -1;
    int browse_prog_ = -1, browse_cat_ = -1;
    int sound_ = -1;
    int prog_prev_ = -1, prog_next_ = -1;   // v1.3.0 arrow triggers (871/872)
    int browse_view_ = -1, browse_page_ = -1, slot_pick_ = -1;  // grid (873/874/875)
    int page_prev_ = -1, page_next_ = -1;   // grid page triggers (876/877)
    int slot_lit_ = -1, slot_name0_ = -1, cat_title_ = -1;      // grid readouts (878/879../895)
    int browse_last_prog_ = -1, browse_last_cat_ = -1, browse_last_page_ = -1;
    int transpose_ = -1, key_frame_ = -1;
    int held_[128] = {};   // raw notes currently held, in press order
    int held_n_ = 0;
    std::atomic<bool> chunk_saw_v113_{false};  // this chunk wrote 868 (v1.1.3+)
    std::atomic<bool> chunk_saw_v130_{false};  // this chunk wrote 871/872 (v1.3.0+)
    std::atomic<bool> v1212_armed_{false};
    std::atomic<int>  v1212_old_{-1};
    std::atomic<int64_t> v1212_until_ms_{0};
    // v1.1.3: one-shot host re-send window after a v1.0.0..v1.1.2 chunk,
    // whose host program number is in the 200-program order.
    std::atomic<bool> v112_armed_{false};
    std::atomic<int>  v112_old_{-1};
    std::atomic<int64_t> v112_until_ms_{0};
    // Library helpers. lib_members_ is presets.h categoryMembers()
    // plus the v1.2.8 user category, built in the constructor.
    // Lock-free, no allocation.
    std::vector<std::vector<int>> lib_members_;
    int catOfProgram(int pg) const {
        const auto& fac = purezen::factory();
        if (pg >= 0 && pg < (int)fac.size()) return fac[(size_t)pg].cat_index;
        if (pg >= (int)fac.size() && pg < (int)fac.size() + purezen::user::count())
            return purezen::kUserCat;
        return 0;
    }
    int programForSound(int pos) const {
        const auto& mem = lib_members_;
        int cat = browse_cat_ >= 0 ? getInt(browse_cat_) : 0;
        if (cat < 0 || cat >= (int)mem.size() || mem[(size_t)cat].empty()) return -1;
        const auto& m = mem[(size_t)cat];
        pos = std::max(1, std::min((int)m.size(), pos));
        return m[(size_t)(pos - 1)];
    }
    int soundForProgram(int pg) const {
        if (pg < 0) return -1;
        const int cat = catOfProgram(pg);
        if (cat < 0 || cat >= (int)lib_members_.size()) return -1;
        const auto& m = lib_members_[(size_t)cat];
        for (size_t k = 0; k < m.size(); ++k) if (m[k] == pg) return (int)k + 1;
        return -1;
    }
    int last_hdr_prog_ = -1;
    std::atomic<int> hdr_user_slot_{-1}; // -1 = factory name; else users_[] index
    std::atomic<int> hdr_user_prog_{-1}; // currentProgram_ when the slot was loaded
    // Pending Load User overlay from a session chunk's HDRU tail.
    // Applied in syncHeaderReadouts after a chunk adopt. -1 = none.
    std::atomic<int> pending_hdr_user_slot_{-1};
    std::atomic<int> pending_hdr_user_prog_{-1};
    std::atomic<bool> hdr_loaded_in_guard_{false}; // 864/865 written under LoadGuard (chunk)
    // v1.0.1 legacy (pre-v1.0.0) session mapping. See finishChunkLoad
    // and swallowLegacySetProgram. All lock-free; nothing here allocates.
    int legacy_map_[purezen::kLegacyProgramCount] {};
    std::atomic<bool> chunk_pending_finish_{false};
    std::atomic<bool> chunk_from_session_{false}; // set only around effSetChunk
    std::atomic<bool> chunk_saw_hdr_{false};    // this chunk wrote 864/865
    std::atomic<bool> chunk_saw_browse_{false}; // this chunk wrote 866/867 (v1.0.0+)
    std::atomic<bool> legacy_armed_{false};     // one-shot host setProgram window
    std::atomic<int>  legacy_old_{-1};          // saved old-order index, -1 = unknown
    std::atomic<int64_t> legacy_until_ms_{0};   // window closes at this time
    std::atomic<bool> legacy_hdr_mapped_{false}; // 864/865 already rewritten to new order
    bool syncing_header_ = false;               // set() of 864/865/866/867 must not jump
    static constexpr int kLegacyReplayMs_ = 2000;
    static int64_t nowMs() {
        return std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count();
    }
    int   last_fx_type_ = 0;
    float last_fx_mix_  = 0.f;
    std::atomic<int64_t> fx_sw_pin_until_ms_{0};
    static constexpr int kFxSwPinMs_ = 50;
    int max_block_ = 512;
    bool applying_preset_ = false;
    bool applying_edit_ = false;
    bool edit_dirty_ = false;
    bool heal_edit_ = false;
    static constexpr int kPartSel_ = 17;
    static constexpr int kP1Base_ = 51;
    static constexpr int kPartialStride_ = 53;
    static constexpr int kEditBase_ = 293;  // after Quality (291) and Kit (292)
    static constexpr int kEditCount_ = 53;
    int  slot_dirty_ = 0; // bit 1 = MFX1 P/type/sw already set this batch
    std::chrono::steady_clock::time_point slot_dirty_at_{};

    // v0.8: 627 + offsets in visitV08Tone
    static constexpr int kKitKey_     = purezen::kV08Base_ + 8;
    static constexpr int kMidiLearn_  = purezen::kV08Base_ + 9;
    static constexpr int kClearLearn_ = purezen::kV08Base_ + 10;
    static constexpr int kPcEnable_   = purezen::kV08Base_ + 11;
    static constexpr int kUserSlot_   = purezen::kV08Base_ + 12;
    static constexpr int kUserSave_   = purezen::kV08Base_ + 13;
    static constexpr int kUserLoad_   = purezen::kV08Base_ + 14;
    static constexpr int kCopyOp_     = purezen::kV08Base_ + 15;
    static constexpr int kKitEdit0_   = purezen::kV08Base_ + 16;
    static constexpr int kKitEditN_   = 18;

    int last_touched_ = 0;
    int bank_msb_ = 0, bank_lsb_ = 0;
    int learn_cc_[128];
    purezen::ToneParams::KitKeyState kit_keys_[88];
    struct StepStore {
        bool custom = false;
        float v[16] {};
        int   c[16] {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1};
    } steps_[4];
    struct UserSlot {
        bool used = false;
        char name[48] {};
        std::vector<float> vals;
        purezen::ToneParams::KitKeyState keys[88] {};
        StepStore steps[4] {};
    } users_[32];
    std::atomic<bool> in_process_{false};
    std::atomic<int> pending_prog_{-1};
    std::atomic<int> pending_load_{-1};
    std::atomic<int> pending_save_{-1};
    // Lock-free double buffer for Content/user/bank.pz08.
    // States: Idle (free to pack), Packing (audio owns it), Ready
    // (has data to write), Writing (worker owns it; audio must not touch).
    static constexpr int kBufIdle = 0, kBufReady = 1, kBufWriting = 2, kBufPacking = 3;
    // 1 MiB: 32 used slots with per-slot kit keys + LFO steps (PSLT) plus
    // vals / learn / the live dump sit around 420 KiB worst case.
    static constexpr int kUserBlobCap_ = 1048576;
    std::vector<uint8_t> fbuf_[2];
    std::atomic<int> flen_[2];
    std::atomic<int> fgen_[2];
    std::atomic<int> fstate_[2];
    std::atomic<int> latest_{-1};
    std::atomic<int> write_delay_ms_{0};
    std::atomic<int> write_ok_{0};
    std::atomic<bool> file_run_{false};
    std::thread file_thread_;
    purezen::PartialParams clip_part_{};
    purezen::ToneParams::KitKeyState clip_key_{};
    bool clip_part_ok_ = false, clip_key_ok_ = false;

    void mergePersistent(purezen::ToneParams& t) {
        for (int k = 0; k < 88; k++) t.kit_keys[k] = kit_keys_[k];
        for (int i = 0; i < 4; i++) {
            t.p[i].step_custom = steps_[i].custom;
            for (int s = 0; s < 16; s++) {
                t.p[i].step_v[s] = steps_[i].v[s];
                t.p[i].step_c[s] = steps_[i].c[s];
            }
        }
    }

    void handleV08Actions(int index, float plain) {
        if (applying_preset_ || applying_edit_) return;
        if (index == kClearLearn_ && plain > 0.5f) {
            for (int i = 0; i < 128; i++) learn_cc_[i] = -1;
            applying_edit_ = true; set(kClearLearn_, 0.f); applying_edit_ = false;
        }
        if (index == kUserSave_ && plain > 0.5f) {
            pending_save_.store(getInt(kUserSlot_), std::memory_order_release);
            applying_edit_ = true; set(kUserSave_, 0.f); applying_edit_ = false;
        }
        if (index == kUserLoad_ && plain > 0.5f) {
            pending_load_.store(getInt(kUserSlot_), std::memory_order_release);
            applying_edit_ = true; set(kUserLoad_, 0.f); applying_edit_ = false;
        }
        if (index == kCopyOp_) {
            int op = (int)std::lround(plain);
            if (op > 0) { doCopyOp(op); applying_edit_ = true; set(kCopyOp_, 0.f); applying_edit_ = false; }
        }
        if (index == kKitKey_) {
            int key = (int)std::lround(plain);
            key = std::clamp(key, 21, 108);
            pushKitEdit(kit_keys_[key - 21]);
        } else if (index >= kKitEdit0_ && index < kKitEdit0_ + kKitEditN_) {
            pullKitEditInto(kit_keys_[std::clamp(getInt(kKitKey_), 21, 108) - 21]);
            kit_keys_[std::clamp(getInt(kKitKey_), 21, 108) - 21].user = true;
        }
        // Per-step editor: write cursor into the selected partial's table.
        for (int pi = 0; pi < 4; pi++) {
            const int base = purezen::kV08PartBase_ + pi * purezen::kV08PartStride_;
            // last 3 of the 31: step_idx, step_val, step_crv_ed (offsets 28,29,30)
            if (index == base + 28 || index == base + 29 || index == base + 30) {
                int idx = (int)get(base + 28);
                idx = std::clamp(idx, 0, 15);
                steps_[pi].custom = true;
                steps_[pi].v[idx] = get(base + 29);
                steps_[pi].c[idx] = (int)get(base + 30);
            }
        }
        const int e8 = purezen::kEditV08Base_;
        if (index == e8 + 28 || index == e8 + 29 || index == e8 + 30) {
            int sel = std::clamp(getInt(kPartSel_), 1, 4) - 1;
            int idx = std::clamp((int)get(e8 + 28), 0, 15);
            steps_[sel].custom = true;
            steps_[sel].v[idx] = get(e8 + 29);
            steps_[sel].c[idx] = (int)get(e8 + 30);
        }
    }

    void pushKitEdit(const purezen::ToneParams::KitKeyState& s) {
        applying_edit_ = true;
        // kKitEdit0_ order matches visitV08Tone kit_ed fields.
        int i = kKitEdit0_;
        set(i++, s.user ? 1.f : 0.f);
        set(i++, s.level);
        set(i++, s.pan);
        set(i++, s.decay);
        set(i++, (float)s.muteGroup);
        set(i++, (float)s.compBus);
        set(i++, s.oneshot ? 1.f : 0.f);
        set(i++, (float)s.assign);
        set(i++, (float)s.fltType);
        set(i++, (float)s.fltSlope);
        set(i++, s.cutoff);
        set(i++, s.reso);
        set(i++, s.fltDepth);
        set(i++, s.eqOn ? 1.f : 0.f);
        set(i++, s.eqLoDb);
        set(i++, s.eqMidDb);
        set(i++, s.eqHiDb);
        // step_lfo is not a kit field — skip, it's the 18th (index +17)
        applying_edit_ = false;
    }
    void pullKitEditInto(purezen::ToneParams::KitKeyState& s) {
        int i = kKitEdit0_;
        s.user      = get(i++) > 0.5f;
        s.level     = get(i++);
        s.pan       = get(i++);
        s.decay     = get(i++);
        s.muteGroup = (int)get(i++);
        s.compBus   = (int)get(i++);
        s.oneshot   = get(i++) > 0.5f;
        s.assign    = (int)get(i++);
        s.fltType   = (int)get(i++);
        s.fltSlope  = (int)get(i++);
        s.cutoff    = get(i++);
        s.reso      = get(i++);
        s.fltDepth  = get(i++);
        s.eqOn      = get(i++) > 0.5f;
        s.eqLoDb    = get(i++);
        s.eqMidDb   = get(i++);
        s.eqHiDb    = get(i++);
        s.user      = true;
    }

    void doCopyOp(int op) {
        int sel = std::clamp(getInt(kPartSel_), 1, 4);
        if (op == 1) { // Copy Part
            Pull p; p.plug = this; purezen::ToneParams t;
            visitParams(p, t);
            p.idx = purezen::kV06Base_; visitV06(p, t);
            p.idx = purezen::kV08Base_; visitV08(p, t);
            clip_part_ = t.p[sel - 1];
            clip_part_ok_ = true;
        } else if (op == 2 && clip_part_ok_) { // Paste Part
            // Write flattened partial params into P-sel via a temporary tone.
            purezen::ToneParams t; t.p[sel - 1] = clip_part_; t.part_sel = sel;
            applying_edit_ = true;
            Push q; q.plug = this;
            q.idx = kP1Base_ + (sel - 1) * kPartialStride_;
            // Only the v0.5 53-param block at this idx — plus V06/V08 strides.
            // Use visit on a dummy? Easier: assign through engine and push edit.
            applying_edit_ = false;
            // Direct: store and let next process pick up via a pending paste.
            pending_paste_sel_ = sel;
        } else if (op == 3) { // Init Part
            pending_init_sel_ = sel;
        } else if (op == 4) { // Copy Key
            int key = std::clamp(getInt(kKitKey_), 21, 108);
            clip_key_ = kit_keys_[key - 21];
            clip_key_ok_ = true;
        } else if (op == 5 && clip_key_ok_) { // Paste Key
            int key = std::clamp(getInt(kKitKey_), 21, 108);
            kit_keys_[key - 21] = clip_key_;
            kit_keys_[key - 21].user = true;
            pushKitEdit(kit_keys_[key - 21]);
        } else if (op == 6) { // Init Key
            int key = std::clamp(getInt(kKitKey_), 21, 108);
            kit_keys_[key - 21] = purezen::ToneParams::KitKeyState{};
            kit_keys_[key - 21].user = true;
            pushKitEdit(kit_keys_[key - 21]);
        }
        (void)op;
    }

    int pending_paste_sel_ = 0;
    int pending_init_sel_ = 0;

    // Keep the header Labels in step with the current program. formatValue
    // always reads currentProgram(), but the host only re-reads a Label
    // when the bound parameter moves or we ask for a display update.
    // setProgram is not virtual, so this catches program changes, chunk
    // loads (v0.9.5 chunks have no these ids) and a first-block sync.
    // set() is an atomic store; requestDisplayUpdate is only on a change.
    void syncHeaderReadouts() {
        if (hdr_name_ < 0 || hdr_num_ < 0) return;
        // A v0.9.6+ chunk writes 864/865 under LoadGuard (internalLoadState).
        // currentProgram_ is not in the chunk, so if those params came back
        // as a matching valid index, adopt it and do not call setProgram —
        // that would clobber the just-loaded tone. Factory setProgram does
        // not write indices 864/865 (flatten is 833, the two appended
        // values land at 833/834), so this flag is not set then, and we
        // fall through to the usual "write currentProgram_ into the
        // readouts" path. v0.9.5 chunks lack these ids; the host's
        // program index is still required.
        const bool from_chunk = hdr_loaded_in_guard_.exchange(false, std::memory_order_acq_rel);
        if (from_chunk) {
            const int na = getInt(hdr_name_);
            const int nu = getInt(hdr_num_);
            if (na == nu && na >= 0 && na < numPrograms()) {
                int idx = na;
                // If finishChunkLoad already remapped, na is the new index.
                // If it has not run (no extra blob), na is still old-order.
                const bool already = legacy_hdr_mapped_.exchange(false, std::memory_order_acq_rel);
                if (!already
                        && !chunk_saw_browse_.load(std::memory_order_acquire)
                        && na < purezen::kLegacyProgramCount
                        && legacy_map_[na] >= 0)
                    idx = legacy_map_[na];
                if (idx != currentProgram_) currentProgram_ = idx;
            }
        }
        const int pg = currentProgram();
        // A session chunk saved after Load User may carry an HDRU tail.
        // Apply it only on a chunk restore, and only if the slot is
        // still used, named, and for this program. Old chunks have no
        // tail: a program change still clears the overlay.
        const int pending = pending_hdr_user_slot_.exchange(-1, std::memory_order_acq_rel);
        int pending_prog = pending_hdr_user_prog_.load(std::memory_order_acquire);
        bool applied_user = false;
        if (from_chunk && pending >= 0 && pending < 32
                && users_[pending].used && users_[pending].name[0]
                && pending_prog == pg) {
            hdr_user_slot_.store(pending, std::memory_order_release);
            hdr_user_prog_.store(pending_prog, std::memory_order_release);
            applied_user = true;
        } else if (from_chunk || pg != last_hdr_prog_) {
            // v0.9.8: a same-program restore with no valid HDRU tail
            // must clear a live Load User name, not leave it. No
            // allocation, locks, or file I/O.
            hdr_user_slot_.store(-1, std::memory_order_release);
        }
        bool browse_moved = false;
        syncing_header_ = true;
        if (browse_prog_ >= 0 && getInt(browse_prog_) != pg) {
            set(browse_prog_, (float)pg);
            browse_moved = true;
        }
        if (browse_cat_ >= 0) {
            int cat = (pg >= 0) ? catOfProgram(pg) : 0;
            if (getInt(browse_cat_) != cat) {
                set(browse_cat_, (float)cat);
                browse_moved = true;
            }
        }
        if (sound_ >= 0) {
            const int pos = soundForProgram(pg);
            if (pos >= 1 && getInt(sound_) != pos) {
                set(sound_, (float)pos);
                browse_moved = true;
            }
        }
        // v1.3.2 grid state: the shown page follows the program when
        // the PROGRAM changes (arrow/knob walks included); the page
        // stepper moves the page without moving the program, so the
        // page is only forced on a program change. Slot names, the lit
        // slot and the category title re-derive whenever the program,
        // the category or the shown page moved.
        if (browse_page_ >= 0 && pg >= 0) {
            const int cat = catOfProgram(pg);
            const int pos = soundForProgram(pg);
            if (pg != browse_last_prog_) {
                browse_last_prog_ = pg;
                const int wp = pos > 0 ? (pos - 1) / 16 : 0;
                if (getInt(browse_page_) != wp) {
                    set(browse_page_, (float)wp);
                    browse_moved = true;
                }
            }
            const int page = getInt(browse_page_);
            const int wantLit = (pos > 0 && (pos - 1) / 16 == page)
                                    ? (pos - 1) % 16 : 16;
            if (slot_lit_ >= 0 && getInt(slot_lit_) != wantLit) {
                set(slot_lit_, (float)wantLit);
                browse_moved = true;
            }
            if (cat_title_ >= 0 && getInt(cat_title_) != cat) {
                set(cat_title_, (float)cat);
                browse_moved = true;
            }
            if (slot_name0_ >= 0 &&
                (cat != browse_last_cat_ || page != browse_last_page_)) {
                browse_last_cat_ = cat;
                browse_last_page_ = page;
                static const std::vector<int> kEmptyMembers;
                const std::vector<int>& m =
                    (cat >= 0 && cat < (int)lib_members_.size())
                        ? lib_members_[(size_t)cat] : kEmptyMembers;
                for (int s = 0; s < 16; ++s) {
                    const int idx = page * 16 + s;
                    const int val = idx < (int)m.size() ? m[(size_t)idx] : 1023;
                    if (getInt(slot_name0_ + s) != val)
                        set(slot_name0_ + s, (float)val);
                }
                browse_moved = true;
            }
        }
        syncing_header_ = false;
        if (pg == last_hdr_prog_ && getInt(hdr_name_) == pg && getInt(hdr_num_) == pg) {
            // from_chunk: the host must re-read the Label even when
            // 864/865 did not move, so a cleared (or restored) name shows.
            if (applied_user || from_chunk || browse_moved) displayUpdate();
            return;
        }
        last_hdr_prog_ = pg;
        if (getInt(hdr_name_) != pg) set(hdr_name_, (float)pg);
        if (getInt(hdr_num_) != pg)  set(hdr_num_,  (float)pg);
        displayUpdate();
    }

    void applyDeferred() {
        // Safe point at the start of process(): no fopen, no heap.
        int s = pending_save_.exchange(-1, std::memory_order_acq_rel);
        if (s >= 0) {
            saveUserSlotMem(s);
            requestFileWrite();
        }
        int pg = pending_prog_.exchange(-1, std::memory_order_acq_rel);
        if (pg >= 0) {
            applying_preset_ = true;
            setProgram(pg);
            applying_preset_ = false;
            hdr_user_slot_.store(-1, std::memory_order_release);
            heal_edit_ = true;
            if (!engine_.keep_across_program_change())
                engine_.reset();
        }
        int ld = pending_load_.exchange(-1, std::memory_order_acq_rel);
        if (ld >= 0)
            loadUserSlot(ld);
    }

    void saveUserSlotMem(int slot) {
        slot = std::clamp(slot, 0, 31);
        auto& u = users_[slot];
        u.used = true;
        std::snprintf(u.name, sizeof(u.name), "User %d", slot + 1);
        Pull p; p.plug = this; purezen::ToneParams t;
        visitParams(p, t);
        p.idx = purezen::kV06Base_; visitV06(p, t);
        p.idx = purezen::kV08Base_; visitV08(p, t);
        mergePersistent(t);
        // vals is pre-sized in the constructor to kEditV08Base_ (833).
        if ((int)u.vals.size() < purezen::kEditV08Base_) return;
        (void)purezen::flattenInto(t, u.vals.data(), (int)u.vals.size());
        for (int k = 0; k < 88; k++) u.keys[k] = kit_keys_[k];
        for (int i = 0; i < 4; i++) u.steps[i] = steps_[i];
    }
    void loadUserSlot(int slot) {
        slot = std::clamp(slot, 0, 31);
        auto& u = users_[slot];
        if (!u.used) return;
        LoadGuard load(*this);
        applying_preset_ = true;
        for (int k = 0; k < numParams() && k < (int)u.vals.size(); ++k)
            set(k, u.vals[(size_t)k]);
        applying_preset_ = false;
        for (int k = 0; k < 88; k++) kit_keys_[k] = u.keys[k];
        for (int i = 0; i < 4; i++) steps_[i] = u.steps[i];
        heal_edit_ = true;
        if (!engine_.keep_across_program_change())
            engine_.reset();
        // Show the slot's own name in the header, if it has one. This
        // does not change currentProgram_ (the loaded vals are the
        // edit buffer, not a factory program change). A later
        // setProgram clears it. A session chunk saved while this
        // overlay is active stores the slot in an HDRU tail so a
        // restore can show the name again.
        if (u.name[0]) {
            hdr_user_slot_.store(slot, std::memory_order_release);
            hdr_user_prog_.store(currentProgram(), std::memory_order_release);
        } else {
            hdr_user_slot_.store(-1, std::memory_order_release);
        }
        displayUpdate();
    }
    // Pack into a pre-allocated buffer. Returns false if cap is too small
    // (never reallocates).
    bool saveUserBlobInto(uint8_t* dst, int cap, int& out_len) const {
        out_len = 0;
        if (!dst || cap < 16) return false;
        int n = 0;
        auto need = [&](int k) -> bool { return n + k <= cap; };
        auto pu8 = [&](uint8_t x) { if (n < cap) dst[n++] = x; };
        auto pu32 = [&](uint32_t x) {
            pu8((uint8_t)x); pu8((uint8_t)(x>>8));
            pu8((uint8_t)(x>>16)); pu8((uint8_t)(x>>24));
        };
        auto pf = [&](float x) {
            uint32_t u; std::memcpy(&u, &x, 4); pu32(u);
        };
        if (!need(12)) return false;
        pu8('P'); pu8('Z'); pu8('0'); pu8('8');
        pu32(1);
        uint32_t nu = 0; for (int i = 0; i < 32; i++) if (users_[i].used) nu++;
        pu32(nu);
        for (int i = 0; i < 32; i++) {
            if (!users_[i].used) continue;
            uint32_t ln = (uint32_t)std::strlen(users_[i].name);
            uint32_t nv = (uint32_t)users_[i].vals.size();
            if (!need((int)(8 + ln + 4 + nv * 4))) return false;
            pu32((uint32_t)i);
            pu32(ln);
            for (uint32_t k = 0; k < ln; k++) pu8((uint8_t)users_[i].name[k]);
            pu32(nv);
            for (uint32_t k = 0; k < nv; k++) pf(users_[i].vals[k]);
        }
        uint32_t nl = 0; for (int c = 0; c < 128; c++) if (learn_cc_[c] >= 0) nl++;
        if (!need((int)(4 + nl * 8))) return false;
        pu32(nl);
        for (int c = 0; c < 128; c++) if (learn_cc_[c] >= 0) {
            pu32((uint32_t)c); pu32((uint32_t)learn_cc_[c]);
        }
        const int ksz = (int)sizeof(kit_keys_);
        const int ssz = (int)sizeof(steps_);
        if (!need(ksz + ssz)) return false;
        std::memcpy(dst + n, kit_keys_, (size_t)ksz); n += ksz;
        std::memcpy(dst + n, steps_, (size_t)ssz); n += ssz;
        // Per-slot kit keys and LFO steps. Appended after the live dump
        // so a v0.9.5 loader, which stops once it has copied the dump,
        // still succeeds and simply ignores this tail.
        uint32_t nslot = 0;
        for (int i = 0; i < 32; i++) if (users_[i].used) nslot++;
        const int per = 4 + (int)sizeof(users_[0].keys) + (int)sizeof(users_[0].steps);
        if (!need(12 + (int)nslot * per)) return false;
        pu8('P'); pu8('S'); pu8('L'); pu8('T');
        pu32(1);
        pu32(nslot);
        for (int i = 0; i < 32; i++) {
            if (!users_[i].used) continue;
            pu32((uint32_t)i);
            std::memcpy(dst + n, users_[i].keys, sizeof(users_[i].keys));
            n += (int)sizeof(users_[i].keys);
            std::memcpy(dst + n, users_[i].steps, sizeof(users_[i].steps));
            n += (int)sizeof(users_[i].steps);
        }
        out_len = n;
        return true;
    }
    // Claim a buffer the worker is not writing, pack into it, mark Ready.
    // No heap, no lock. Last pack wins: a newer Ready supersedes an
    // older unwritten Ready on the same or the other slot.
    bool claimBufForPack(int i) {
        int st = fstate_[i].load(std::memory_order_acquire);
        while (st == kBufIdle || st == kBufReady) {
            if (fstate_[i].compare_exchange_weak(st, kBufPacking,
                    std::memory_order_acq_rel, std::memory_order_acquire))
                return true;
        }
        return false; // Writing, or already Packing (should not happen)
    }
    void requestFileWrite() {
        int i = -1;
        int st0 = fstate_[0].load(std::memory_order_acquire);
        int st1 = fstate_[1].load(std::memory_order_acquire);
        // Prefer the buffer that is not mid-fwrite. If both are free,
        // pack into the non-latest so a Ready latest stays stable for
        // a worker that is about to claim it.
        int last = latest_.load(std::memory_order_relaxed);
        int prefer = (last == 0) ? 1 : 0;
        int order[2] = { prefer, 1 - prefer };
        for (int k = 0; k < 2; k++) {
            int cand = order[k];
            int st = (cand == 0) ? st0 : st1;
            if (st == kBufWriting) continue;
            if (claimBufForPack(cand)) { i = cand; break; }
        }
        if (i < 0) return; // both writing: impossible with one worker
        int len = 0;
        if (!saveUserBlobInto(fbuf_[i].data(), (int)fbuf_[i].size(), len)) {
            fstate_[i].store(kBufIdle, std::memory_order_release);
            return;
        }
        flen_[i].store(len, std::memory_order_release);
        fgen_[i].fetch_add(1, std::memory_order_release);
        fstate_[i].store(kBufReady, std::memory_order_release);
        latest_.store(i, std::memory_order_release);
    }
    // Write the current latest Ready buffer. Returns:
    //   1  wrote successfully (or there was nothing to write)
    //   0  fopen/fwrite failed — leave Ready and retry
    //  -1  nothing Ready right now
    int writeLatest() {
        int i = latest_.load(std::memory_order_acquire);
        if (i < 0 || i > 1) return -1;
        int st = fstate_[i].load(std::memory_order_acquire);
        if (st != kBufReady) return -1;
        if (!fstate_[i].compare_exchange_strong(st, kBufWriting,
                std::memory_order_acq_rel, std::memory_order_acquire))
            return -1; // audio claimed it to pack a newer snapshot
        int len = flen_[i].load(std::memory_order_acquire);
        int g   = fgen_[i].load(std::memory_order_acquire);
        (void)g;
        bool ok = (len > 0) && tryWriteUserFileFrom(fbuf_[i].data(), len);
        if (ok) {
            write_ok_.fetch_add(1, std::memory_order_relaxed);
            fstate_[i].store(kBufIdle, std::memory_order_release);
            // If a newer pack landed on the other buffer (latest_ changed)
            // the loop will pick it up. If this buffer is still latest and
            // Idle, we are caught up.
            return 1;
        }
        // Failed (e.g. Content missing). Put back to Ready and retry.
        fstate_[i].store(kBufReady, std::memory_order_release);
        return 0;
    }
    void fileWriterLoop() {
        while (file_run_.load(std::memory_order_relaxed)) {
            int r = writeLatest();
            if (r == 1) continue;           // maybe a newer latest is waiting
            // r == 0: retry after a short sleep (do not spin on a read-only
            // Content folder). r == -1: idle.
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        // Shutdown flush: keep trying the latest Ready a few times. Do
        // not run fopen from process() — this is the destructor thread.
        for (int n = 0; n < 25; n++) {
            int r = writeLatest();
            if (r == -1) break;
            if (r == 0)
                std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
    }
    // Worker / destructor only. Never call from process() — fopen and
    // path construction allocate. Returns true only on a complete write.
    bool tryWriteUserFileFrom(const uint8_t* data, int len) {
        if (!data || len <= 0) return false;
        int delay = write_delay_ms_.load(std::memory_order_relaxed);
        if (delay > 0)
            std::this_thread::sleep_for(std::chrono::milliseconds(delay));
        // SDK exposes only readFile; writing Content/user/ is best-effort.
        std::string path = mpc::contentPath("user/bank.pz08");
        std::FILE* f = std::fopen(path.c_str(), "wb");
        if (!f) return false; // MPC Content may be read-only; session chunk still holds this.
        size_t n = std::fwrite(data, 1, (size_t)len, f);
        bool ok = (n == (size_t)len) && std::ferror(f) == 0;
        std::fclose(f);
        return ok;
    }
    void saveUserBlob(std::vector<uint8_t>& out) {
        // Host thread (saveExtraState). May allocate.
        if (out.capacity() < (size_t)kUserBlobCap_) out.reserve((size_t)kUserBlobCap_);
        out.resize((size_t)kUserBlobCap_);
        int len = 0;
        if (!saveUserBlobInto(out.data(), (int)out.size(), len)) { out.clear(); return; }
        out.resize((size_t)len);
    }

    void saveExtraState(std::vector<uint8_t>& out) override {
        saveUserBlob(out);
        // Optional HDRU tail: the Load User slot currently shown in
        // the header, so a session restore can put the name back.
        // Not written to bank.pz08 (that path uses saveUserBlobInto
        // only). Older loaders ignore leftover bytes after PSLT.
        // This is not a new parameter; the count stays 866.
        const int us = hdr_user_slot_.load(std::memory_order_acquire);
        const int up = hdr_user_prog_.load(std::memory_order_acquire);
        if (us >= 0 && us < 32 && up >= 0
                && users_[us].used && users_[us].name[0]) {
            const size_t n0 = out.size();
            out.resize(n0 + 16);
            uint8_t* d = out.data() + n0;
            d[0] = 'H'; d[1] = 'D'; d[2] = 'R'; d[3] = 'U';
            auto pu32 = [&](size_t o, uint32_t x) {
                d[o]     = (uint8_t)x;
                d[o + 1] = (uint8_t)(x >> 8);
                d[o + 2] = (uint8_t)(x >> 16);
                d[o + 3] = (uint8_t)(x >> 24);
            };
            pu32(4, 1);
            pu32(8, (uint32_t)us);
            pu32(12, (uint32_t)up);
        }
    }
    void loadExtraState(const uint8_t* data, size_t size) override {
        loadUserBank(data, size, true);
        finishChunkLoad();
    }

public:
    // v1.0.1. Map a pre-v1.0.0 session's program index onto the
    // category-sorted list. Idempotent. Safe if no extra blob was
    // present (also called from process() and the dispatcher wrap).
    // v1.0.3 host/audio exclusion for the legacy-session bookkeeping.
    // Host thread waits (spins with yield); the audio thread never waits.
    std::atomic<bool> bk_busy_{false};
    static inline thread_local bool tl_rt_outside_bk_ = false;
    bool tryBookkeeping() {
        bool f = false;
        return bk_busy_.compare_exchange_strong(f, true, std::memory_order_acq_rel);
    }
    void endBookkeeping() { bk_busy_.store(false, std::memory_order_release); }
    // v1.1.1: inside the audio thread's bookkeeping section, display
    // updates are queued and sent after endBookkeeping (see process()).
    static inline thread_local bool tl_in_bk_ = false;
    bool display_pending_ = false; // audio thread only
    void displayUpdate() {
        if (tl_in_bk_) display_pending_ = true;
        else requestDisplayUpdate();
    }
    // v1.1.1: a real host program pick (not a swallowed legacy re-send)
    // supersedes a pending chunk header. Without this, a stale
    // hdr_loaded_in_guard_ remapped the new pick through legacy_map_ a
    // second time in the next block (NiNi repro2: 3 -> 37).
    void hostProgramPicked() {
        hdr_loaded_in_guard_.store(false, std::memory_order_release);
        legacy_hdr_mapped_.store(false, std::memory_order_release);
    }
    void hostEnter() {
        for (;;) {
            bool f = false;
            if (bk_busy_.compare_exchange_weak(f, true, std::memory_order_acq_rel)) return;
            std::this_thread::yield();
        }
    }
    void hostLeave() { endBookkeeping(); }

    // v1.0.3: effSetChunk returned 0. Old (v0.9.x) chunks also return 0
    // after writing their params, and still finish in process(). Only a
    // chunk that wrote nothing (truly rejected) is cleared here, so the
    // host's next setProgram is not mistaken for a legacy re-send.
    void abortChunkLoad() {
        if (chunk_pending_finish_.load(std::memory_order_acquire)) return;
        chunk_from_session_.store(false, std::memory_order_release);
        chunk_saw_hdr_.store(false, std::memory_order_release);
        hdr_loaded_in_guard_.store(false, std::memory_order_release);
    }

    void beginChunkLoad() {
        // v1.0.3: every chunk starts clean, so an earlier v1.0.x chunk's
        // flags cannot make a later pre-v1.0.0 chunk look new-order.
        chunk_saw_browse_.store(false, std::memory_order_release);
        chunk_saw_v113_.store(false, std::memory_order_release);
        chunk_saw_v130_.store(false, std::memory_order_release);
        v112_armed_.store(false, std::memory_order_release);
        v1212_armed_.store(false, std::memory_order_release);
        // Mark the coming LoadGuard writes as a session chunk, so a
        // later setProgram (which also uses LoadGuard) cannot re-arm
        // the legacy redirect by setting chunk_pending_finish_.
        chunk_from_session_.store(true, std::memory_order_release);
    }

    void finishChunkLoad() {
        if (!chunk_pending_finish_.exchange(false, std::memory_order_acq_rel))
            return;
        const bool from_session = chunk_from_session_.exchange(false, std::memory_order_acq_rel);
        const bool v100 = chunk_saw_browse_.load(std::memory_order_acquire);
        const bool hdr  = chunk_saw_hdr_.exchange(false, std::memory_order_acq_rel);
        if (v100 && from_session && !chunk_saw_v130_.load(std::memory_order_acquire)) {
            // Pre-v1.3.0 session: its program index is in an older
            // order. v1.0.0..v1.1.2 chunks go through the 200-program
            // remap (which resolves by name into the current order);
            // v1.1.3..v1.2.12 chunks go through the v1.2.12 remap.
            if (!chunk_saw_v113_.load(std::memory_order_acquire))
                remapV112Chunk(hdr);
            else
                remapV1212Chunk(hdr);
        }
        if (v100 || !from_session) {
            // Leave chunk_saw_browse_ set when this was a v1.0.0+ chunk
            // so syncHeaderReadouts knows the index is already new-order.
            // setProgram and Load User also raise pending under LoadGuard;
            // they are not a pre-v1.0.0 session and must not reopen the
            // one-shot redirect window.
            if (!v100)
                chunk_saw_browse_.store(false, std::memory_order_release);
            legacy_armed_.store(false, std::memory_order_release);
            legacy_hdr_mapped_.store(false, std::memory_order_release);
            return;
        }
        chunk_saw_browse_.store(false, std::memory_order_release);
        int old = -1;
        if (hdr && hdr_name_ >= 0 && hdr_num_ >= 0) {
            const int na = getInt(hdr_name_);
            const int nu = getInt(hdr_num_);
            if (na == nu && na >= 0 && na < purezen::kLegacyProgramCount) {
                old = na;
                const int nw = legacy_map_[na];
                if (nw >= 0 && nw != na) {
                    syncing_header_ = true;
                    set(hdr_name_, (float)nw);
                    set(hdr_num_,  (float)nw);
                    syncing_header_ = false;
                    currentProgram_ = nw;
                    legacy_hdr_mapped_.store(true, std::memory_order_release);
                } else if (nw >= 0) {
                    currentProgram_ = nw;
                    legacy_hdr_mapped_.store(true, std::memory_order_release);
                }
            }
        }
        const int pp = pending_hdr_user_prog_.load(std::memory_order_acquire);
        if (pp >= 0 && pp < purezen::kLegacyProgramCount && legacy_map_[pp] >= 0)
            pending_hdr_user_prog_.store(legacy_map_[pp], std::memory_order_release);
        legacy_old_.store(old, std::memory_order_release);
        legacy_until_ms_.store(nowMs() + kLegacyReplayMs_, std::memory_order_release);
        legacy_armed_.store(true, std::memory_order_release);
    }

    // v1.1.3: a v1.0.0..v1.1.2 session chunk carries its program number in
    // the 200-program order. Move it (864/865 and an HDRU program) to the
    // 196 order, and open a 2 s window in which the host's re-send of that
    // old number is mapped the same way (see mapV112HostProgram).
    void remapV112Chunk(bool hdr) {
        int old = -1;
        if (hdr && hdr_name_ >= 0 && hdr_num_ >= 0) {
            const int na = getInt(hdr_name_);
            const int nu = getInt(hdr_num_);
            if (na == nu && na >= 0 && na < purezen::kV112ProgramCount) {
                old = na;
                const int nw = purezen::mapV112Program(na);
                if (nw >= 0) {
                    syncing_header_ = true;
                    set(hdr_name_, (float)nw);
                    set(hdr_num_,  (float)nw);
                    syncing_header_ = false;
                    currentProgram_ = nw;
                }
            }
        }
        const int pp = pending_hdr_user_prog_.load(std::memory_order_acquire);
        if (pp >= 0 && pp < purezen::kV112ProgramCount && purezen::mapV112Program(pp) >= 0)
            pending_hdr_user_prog_.store(purezen::mapV112Program(pp), std::memory_order_release);
        v112_old_.store(old, std::memory_order_release);
        v112_until_ms_.store(nowMs() + kLegacyReplayMs_, std::memory_order_release);
        v112_armed_.store(true, std::memory_order_release);
    }
    // Called from the dispatcher before effSetProgram. One-shot.
    int mapV112HostProgram(int i) {
        if (!v112_armed_.exchange(false, std::memory_order_acq_rel)) return i;
        if (nowMs() > v112_until_ms_.load(std::memory_order_acquire)) return i;
        const int old = v112_old_.load(std::memory_order_acquire);
        if (old >= 0 && i != old) return i;
        const int nw = purezen::mapV112Program(i);
        return nw >= 0 ? nw : i;
    }

    // v1.3.0: a v1.1.3..v1.2.12 session chunk carries its program
    // number in the v1.2.12 order (926 programs, categories
    // interleaved). Move it (864/865 and an HDRU program) to the
    // category-block order, and open a 2 s window in which the host's
    // re-send of that old number is mapped the same way (see
    // mapV1212HostProgram). Mirrors remapV112Chunk exactly.
    void remapV1212Chunk(bool hdr) {
        int old = -1;
        if (hdr && hdr_name_ >= 0 && hdr_num_ >= 0) {
            const int na = getInt(hdr_name_);
            const int nu = getInt(hdr_num_);
            if (na == nu && na >= 0 && na < purezen::kV1212ProgramCount) {
                old = na;
                const int nw = purezen::mapV1212Program(na);
                if (nw >= 0) {
                    syncing_header_ = true;
                    set(hdr_name_, (float)nw);
                    set(hdr_num_,  (float)nw);
                    syncing_header_ = false;
                    currentProgram_ = nw;
                }
            }
        }
        const int pp = pending_hdr_user_prog_.load(std::memory_order_acquire);
        if (pp >= 0 && pp < purezen::kV1212ProgramCount && purezen::mapV1212Program(pp) >= 0)
            pending_hdr_user_prog_.store(purezen::mapV1212Program(pp), std::memory_order_release);
        v1212_old_.store(old, std::memory_order_release);
        v1212_until_ms_.store(nowMs() + kLegacyReplayMs_, std::memory_order_release);
        v1212_armed_.store(true, std::memory_order_release);
    }
    // Called from the dispatcher before effSetProgram. One-shot.
    int mapV1212HostProgram(int i) {
        if (!v1212_armed_.exchange(false, std::memory_order_acq_rel)) return i;
        if (nowMs() > v1212_until_ms_.load(std::memory_order_acquire)) return i;
        const int old = v1212_old_.load(std::memory_order_acquire);
        if (old >= 0 && i != old) return i;
        const int nw = purezen::mapV1212Program(i);
        return nw >= 0 ? nw : i;
    }

    void expireLegacyWindow() {
        if (!legacy_armed_.load(std::memory_order_acquire)) return;
        if (nowMs() > legacy_until_ms_.load(std::memory_order_acquire))
            legacy_armed_.store(false, std::memory_order_release);
    }

    // Called from the dispatcher wrap *before* Plugin::setProgram, so
    // a host re-send of the saved (old-order) index cannot clobber the
    // just-restored session tone. Returns true if the setProgram
    // should be swallowed; mapped is the new-order index to adopt.
    bool swallowLegacySetProgram(int i, int& mapped) {
        mapped = i;
        if (!legacy_armed_.load(std::memory_order_acquire)) return false;
        // Close the window on this host program change, whether or not
        // we redirect it. A pick 2 s later, or a different index, is
        // honoured as a new-order choice.
        if (nowMs() > legacy_until_ms_.load(std::memory_order_acquire)) {
            legacy_armed_.store(false, std::memory_order_release);
            return false;
        }
        legacy_armed_.store(false, std::memory_order_release);
        if (i < 0 || i >= purezen::kLegacyProgramCount) return false;
        const int old = legacy_old_.load(std::memory_order_acquire);
        if (old >= 0 && i != old) return false; // a different, new-order choice
        const int nw = legacy_map_[i];
        if (nw < 0) return false;
        mapped = nw;
        return true;
    }

    void adoptProgramIndex(int pg) {
        if (pg < 0 || pg >= numPrograms()) return;
        currentProgram_ = pg;
        if (hdr_name_ >= 0 && hdr_num_ >= 0) {
            syncing_header_ = true;
            if (getInt(hdr_name_) != pg) set(hdr_name_, (float)pg);
            if (getInt(hdr_num_)  != pg) set(hdr_num_,  (float)pg);
            syncing_header_ = false;
        }
        // Same pre-process reset a host effSetProgram would trigger, so
        // a re-send after audio has already started matches a clean load.
        stateLoadPending_.store(true, std::memory_order_release);
    }
private:
    void loadUserBank(const uint8_t* data, size_t size, bool apply_header) {
        // Best-effort restore of bank.pz08 / the session extra blob.
        // A missing, short, or corrupt file must not crash. Slots that
        // parsed fully are kept; a failure mid-blob leaves earlier
        // slots and does not touch the rest.
        // A session restore always starts by clearing any pending HDRU
        // overlay, so a second load with no (or an invalid) tail cannot
        // re-apply a stale slot if process() has not run yet.
        if (apply_header) {
            pending_hdr_user_slot_.store(-1, std::memory_order_release);
            pending_hdr_user_prog_.store(-1, std::memory_order_release);
        }
        if (!data || size < 12) return;
        if (std::memcmp(data, "PZ08", 4) != 0) return;
        auto gu32 = [&](size_t o, bool& ok) -> uint32_t {
            if (o + 4 > size) { ok = false; return 0; }
            return (uint32_t)data[o] | ((uint32_t)data[o+1]<<8)
                 | ((uint32_t)data[o+2]<<16) | ((uint32_t)data[o+3]<<24);
        };
        bool ok = true;
        size_t pos = 4;
        uint32_t ver = gu32(pos, ok); pos += 4;
        (void)ver;
        uint32_t n = gu32(pos, ok); pos += 4;
        if (!ok || n > 32) return;
        for (uint32_t i = 0; i < n; i++) {
            uint32_t slot = gu32(pos, ok); pos += 4;
            uint32_t ln   = gu32(pos, ok); pos += 4;
            if (!ok) return;
            if (slot > 31 || pos + ln > size) return;
            uint32_t copy = std::min(ln, 47u);
            char name[48];
            std::memcpy(name, data + pos, copy);
            name[copy] = 0;
            pos += ln; // on-disk length, even if the name was clamped
            uint32_t nv = gu32(pos, ok); pos += 4;
            if (!ok) return;
            const uint32_t kMaxVals = 864;
            if (nv > kMaxVals || pos + (size_t)nv * 4u > size) return;
            auto& u = users_[slot];
            size_t want = (size_t)std::max(nv, (uint32_t)purezen::kEditV08Base_);
            if (u.vals.size() < want) {
                try { u.vals.resize(want); }
                catch (...) { return; }
            }
            for (uint32_t k = 0; k < nv; k++) {
                uint32_t bits = gu32(pos, ok); pos += 4;
                if (!ok) return;
                float f;
                std::memcpy(&f, &bits, 4);
                u.vals[(size_t)k] = f;
            }
            std::memcpy(u.name, name, 48);
            u.used = true;
        }
        uint32_t nl = gu32(pos, ok); pos += 4;
        if (!ok) return;
        if (nl > 128) return;
        for (uint32_t i = 0; i < nl; i++) {
            uint32_t cc  = gu32(pos, ok); pos += 4;
            uint32_t idx = gu32(pos, ok); pos += 4;
            if (!ok) return;
            if (cc < 128 && idx < 864u)
                learn_cc_[(int)cc] = (int)idx;
        }
        const size_t ksz = sizeof(kit_keys_);
        const size_t ssz = sizeof(steps_);
        if (pos + ksz + ssz > size) return;
        std::memcpy(kit_keys_, data + pos, ksz); pos += ksz;
        std::memcpy(steps_,    data + pos, ssz); pos += ssz;
        // Optional PSLT tail: per-slot keys and steps. A pre-hardening
        // blob stops after the live dump; copy that dump into every
        // used slot so Load User does not wipe the tables.
        bool any_slot_keys = false;
        if (pos + 12 <= size && std::memcmp(data + pos, "PSLT", 4) == 0) {
            pos += 4;
            uint32_t tver = gu32(pos, ok); pos += 4;
            uint32_t ns   = gu32(pos, ok); pos += 4;
            (void)tver;
            if (ok && ns <= 32) {
                for (uint32_t i = 0; i < ns; i++) {
                    if (pos + 4 + ksz + ssz > size) { ok = false; break; }
                    uint32_t slot = gu32(pos, ok); pos += 4;
                    if (!ok || slot > 31) { ok = false; break; }
                    std::memcpy(users_[slot].keys,  data + pos, ksz); pos += ksz;
                    std::memcpy(users_[slot].steps, data + pos, ssz); pos += ssz;
                    any_slot_keys = true;
                }
            }
        }
        if (!any_slot_keys) {
            for (int i = 0; i < 32; i++) {
                if (!users_[i].used) continue;
                for (int k = 0; k < 88; k++) users_[i].keys[k] = kit_keys_[k];
                for (int s = 0; s < 4; s++)  users_[i].steps[s] = steps_[s];
            }
        }
        // Optional HDRU tail, always at the end of a session blob.
        // Apply only for a session restore (apply_header), never for
        // bank.pz08 / debugLoadExtraState — those would otherwise
        // paint a slot name without Load User.
        if (apply_header && size >= 16
                && std::memcmp(data + size - 16, "HDRU", 4) == 0) {
            auto gu32e = [&](size_t o) -> uint32_t {
                return (uint32_t)data[o] | ((uint32_t)data[o+1] << 8)
                     | ((uint32_t)data[o+2] << 16) | ((uint32_t)data[o+3] << 24);
            };
            const uint32_t hver = gu32e(size - 12);
            const uint32_t slot = gu32e(size - 8);
            const uint32_t prog = gu32e(size - 4);
            (void)hver;
            if (slot < 32 && (int)prog >= 0 && (int)prog < 1024) {
                pending_hdr_user_slot_.store((int)slot, std::memory_order_release);
                pending_hdr_user_prog_.store((int)prog, std::memory_order_release);
            }
        }
    }
    void tryReadUserFile() {
        std::vector<uint8_t> bytes;
        if (mpc::readFile(mpc::contentPath("user/bank.pz08"), bytes) && bytes.size() > 8)
            loadUserBank(bytes.data(), bytes.size(), false);
    }

    // ctor tail: init learn table — done via a helper called from constructor
};

#ifndef PUREZEN_NO_ENTRY
static AEffectDispatcherProc pz_orig_dispatch = nullptr;

static VstIntPtr pzDispatch(AEffect* e, VstInt32 opcode, VstInt32 index,
                            VstIntPtr value, void* ptr, float opt)
{
    auto* z = (e && e->object) ? static_cast<PureZen*>(e->object) : nullptr;
    const bool guarded = z && (opcode == effSetProgram || opcode == effSetChunk);
    if (guarded) z->hostEnter();
    if (z && opcode == effSetProgram) {
        value = (VstIntPtr)z->mapV112HostProgram((int)value);
        value = (VstIntPtr)z->mapV1212HostProgram((int)value);
        int mapped = (int)value;
        if (z->swallowLegacySetProgram((int)value, mapped)) {
            z->adoptProgramIndex(mapped);
            z->hostLeave();
            return 0;
        }
    }
    if (z && opcode == effSetChunk)
        z->beginChunkLoad();
    VstIntPtr r = pz_orig_dispatch
        ? pz_orig_dispatch(e, opcode, index, value, ptr, opt) : 0;
    if (z && opcode == effSetProgram)
        z->hostProgramPicked();
    if (z && opcode == effSetChunk) {
        if (r) z->finishChunkLoad();
        else   z->abortChunkLoad();
    }
    if (guarded) z->hostLeave();
    return r;
}

extern "C" MPC_EXPORT AEffect* VSTPluginMain(audioMasterCallback host)
{
    if (host != nullptr && host(nullptr, audioMasterVersion, 0, 0, nullptr, 0.0f) == 0)
        return nullptr;
    AEffect* e = mpc::detail::createEffect(new PureZen(), host);
    if (e) {
        pz_orig_dispatch = e->dispatcher;
        e->dispatcher = &pzDispatch;
    }
    return e;
}
#endif
