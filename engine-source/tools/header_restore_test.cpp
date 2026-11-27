// v0.9.8: a same-program restore with no HDRU tail clears a live
// Load User name.
// v0.9.7: chunk restore adopts currentProgram_ from params 864/865
// without calling setProgram (so edited values are kept), and Load User
// shows the slot name in the header.
#define PUREZEN_NO_ENTRY
#include "../src/PureZen.cpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

static int g_fail = 0;
static void expect(bool ok, const char* msg) {
    if (ok) std::printf("  PASS  %s\n", msg);
    else { std::printf("  FAIL  %s\n", msg); ++g_fail; }
    std::fflush(stdout);
}

static void process_n(PureZen& p, int n=8) {
    std::vector<float> L(128, 0), R(128, 0);
    for (int i = 0; i < n; i++) {
        float* outs[2] = { L.data(), R.data() };
        mpc::ProcessContext ctx{};
        ctx.outputs = outs; ctx.numOutputs = 2; ctx.numInputs = 0;
        ctx.numFrames = 128; ctx.sampleRate = 44100.0;
        p.process(ctx);
    }
}

static const int kName = 864, kNum = 865;
static const int kVol = 0;
static const int kSlot = 639, kSave = 640, kLoad = 641;

int main() {
    ::setenv("MPC_PLUGIN_FOLDER", "/tmp/pz097-plug", 1);

    // ----- chunk restore moves the header without setProgram -----
    {
        PureZen z;
        z.prepare(44100.0, 128);
        process_n(z, 4);
        const int pg = 17;
        z.setProgram(pg);
        process_n(z, 4);
        const char* n17 = z.programName(pg);
        std::string want_name = (n17 && n17[0]) ? n17 : "";
        expect(z.currentProgram() == pg, "setProgram(17) takes effect");
        const float vol_factory = z.get(kVol);
        // Pick a plain value away from both this program's factory Volume
        // and Init Tone's (-8 dB), still inside the -24..+12 range.
        float vol_edit = (std::fabs(vol_factory - 3.f) > 1.f) ? 3.f : -3.f;
        z.set(kVol, vol_edit);
        vol_edit = z.get(kVol); // whatever the param quantized to
        expect(std::fabs(vol_edit - vol_factory) > 0.5f, "Volume edit differs from factory");
        process_n(z, 2);
        // Copy the chunk: internalSaveState returns a member reference.
        const std::vector<uint8_t>& raw = z.internalSaveState();
        std::vector<uint8_t> chunk(raw.begin(), raw.end());
        expect(chunk.size() > 16 && std::memcmp(chunk.data(), "MPCP", 4) == 0,
               "saved an MPCP chunk after the Volume edit");

        z.setProgram(0);
        process_n(z, 4);
        expect(z.currentProgram() == 0, "setProgram(0) before setChunk");
        std::string s, t;
        z.formatValue(kName, 0.f, s);
        z.formatValue(kNum, 0.f, t);
        expect(s == "Init Tone" && t == "001 / 196",
               "header is Init Tone after setProgram(0)");
        expect(std::fabs(z.get(kVol) - vol_edit) > 0.5f,
               "Init Tone Volume is not the edited value");

        expect(z.internalLoadState(chunk.data(), chunk.size()),
               "internalLoadState accepts the saved chunk");
        // Before process, currentProgram_ is still 0 (the bug in v0.9.6).
        // After process, syncHeaderReadouts adopts 17 without setProgram.
        process_n(z, 4);
        expect(z.currentProgram() == pg,
               "currentProgram_ is 17 after chunk restore + process (no setProgram)");
        z.formatValue(kName, 0.f, s);
        z.formatValue(kNum, 0.f, t);
        expect(s == want_name,
               ("header name is " + want_name + " (got '" + s + "')").c_str());
        expect(t == "018 / 196",
               ("header number is 018 / 196 (got '" + t + "')").c_str());
        expect(std::fabs(z.get(kVol) - vol_edit) < 0.05f,
               "Volume edit survived — setProgram was not called (would have restored factory)");
        std::printf("  INFO  program 17 is '%s', edited Volume %.3f (factory was %.3f)\n",
                    want_name.c_str(), z.get(kVol), vol_factory);
    }

    // ----- a chunk without 864/865 does not adopt a stale currentProgram -----
    {
        PureZen z;
        z.prepare(44100.0, 128);
        z.setProgram(17);
        process_n(z, 4);
        const std::vector<uint8_t>& raw = z.internalSaveState();
        std::vector<uint8_t> chunk(raw.begin(), raw.end());
        // Rebuild a copy that drops hdr_prog_name / hdr_prog_num ids,
        // mimicking a v0.9.5 chunk (864 params, no those ids).
        // Layout: MPCP | u32 ver | u32 n | {u8 idLen, id, f32, f32}* | extra
        if (chunk.size() >= 12 && std::memcmp(chunk.data(), "MPCP", 4) == 0) {
            std::vector<uint8_t> stripped;
            stripped.insert(stripped.end(), chunk.begin(), chunk.begin() + 8);
            uint32_t n = 0, ver = 0;
            std::memcpy(&ver, chunk.data() + 4, 4);
            std::memcpy(&n, chunk.data() + 8, 4);
            size_t pos = 12;
            uint32_t kept = 0;
            std::vector<uint8_t> body;
            for (uint32_t k = 0; k < n && pos < chunk.size(); k++) {
                uint8_t idLen = chunk[pos];
                if (pos + 1 + idLen + 4 > chunk.size()) break;
                std::string id(reinterpret_cast<const char*>(chunk.data() + pos + 1), idLen);
                size_t rec = 1u + idLen + 4u; // idLen + id + plain
                if (ver >= 2) rec += 4;       // normalised
                if (pos + rec > chunk.size()) break;
                const bool drop = (id == "hdr_prog_name" || id == "hdr_prog_num");
                if (!drop) {
                    body.insert(body.end(), chunk.begin() + (long)pos,
                                chunk.begin() + (long)(pos + rec));
                    kept++;
                }
                pos += rec;
            }
            std::vector<uint8_t> out;
            out.insert(out.end(), chunk.begin(), chunk.begin() + 8);
            out.push_back((uint8_t)kept); out.push_back((uint8_t)(kept>>8));
            out.push_back((uint8_t)(kept>>16)); out.push_back((uint8_t)(kept>>24));
            out.insert(out.end(), body.begin(), body.end());
            if (pos < chunk.size())
                out.insert(out.end(), chunk.begin() + (long)pos, chunk.end());

            PureZen d;
            d.prepare(44100.0, 128);
            d.setProgram(0);
            process_n(d, 4);
            expect(d.internalLoadState(out.data(), out.size()),
                   "a chunk with header ids stripped still loads");
            process_n(d, 4);
            expect(d.currentProgram() == 0,
                   "stripped (v0.9.5-like) chunk does not adopt a program index");
            std::string s, t;
            d.formatValue(kName, 0.f, s);
            d.formatValue(kNum, 0.f, t);
            expect(s == "Init Tone" && t == "001 / 196",
                   "header stays Init Tone after a v0.9.5-like chunk (host must setProgram)");
            std::printf("  INFO  stripped chunk kept %u params, header '%s' / '%s'\n",
                        kept, s.c_str(), t.c_str());
        }
    }

    // ----- Load User shows the slot name -----
    {
        PureZen z;
        z.prepare(44100.0, 128);
        process_n(z, 4);
        z.setProgram(1); // River Ivory
        process_n(z, 4);
        z.set(kVol, 0.70f);
        z.set(kSlot, 3.f);
        z.set(kSave, 1.f);
        process_n(z, 16);
        z.setProgram(0);
        process_n(z, 4);
        std::string s, t;
        z.formatValue(kName, 0.f, s);
        z.formatValue(kNum, 0.f, t);
        expect(s == "Init Tone" && t == "001 / 196",
               "header is Init Tone after setProgram(0), before Load User");
        z.set(kSlot, 3.f);
        z.set(kLoad, 1.f);
        process_n(z, 16);
        z.formatValue(kName, 0.f, s);
        z.formatValue(kNum, 0.f, t);
        expect(z.currentProgram() == 0, "Load User does not change currentProgram");
        expect(s == "User 4",
               ("header name after Load User is User 4 (got '" + s + "')").c_str());
        expect(t == "001 / 196",
               ("header number after Load User is still 001 / 196 (got '" + t + "')").c_str());
        expect(std::fabs(z.get(kVol) - 0.70f) < 0.05f, "Load User restored Volume");
        // A later setProgram returns to the factory name, even before process().
        z.setProgram(1);
        z.formatValue(kName, 0.f, s);
        z.formatValue(kNum, 0.f, t);
        const char* n1 = z.programName(1);
        expect(s == std::string(n1 ? n1 : "River Ivory"),
               ("setProgram(1) after Load User shows factory name (got '" + s + "')").c_str());
        expect(t == "002 / 196", "setProgram(1) shows 002 / 196");
        process_n(z, 4);
        z.formatValue(kName, 0.f, s);
        expect(s == std::string(n1 ? n1 : "River Ivory"),
               "factory name still shows after process()");
    }

    // ----- a chunk saved after Load User restores the slot name -----
    {
        PureZen z;
        z.prepare(44100.0, 128);
        process_n(z, 4);
        z.setProgram(0);
        process_n(z, 4);
        z.set(kVol, 0.70f);
        z.set(kSlot, 3.f);
        z.set(kSave, 1.f);
        process_n(z, 16);
        z.set(kSlot, 3.f);
        z.set(kLoad, 1.f);
        process_n(z, 16);
        std::string s, t;
        z.formatValue(kName, 0.f, s);
        z.formatValue(kNum, 0.f, t);
        expect(s == "User 4" && t == "001 / 196",
               "prep: header is User 4 before saving the chunk");
        expect(std::fabs(z.get(kVol) - 0.70f) < 0.05f, "prep: Volume is the slot edit");
        const std::vector<uint8_t>& raw = z.internalSaveState();
        std::vector<uint8_t> chunk(raw.begin(), raw.end());
        expect(chunk.size() > 16 && std::memcmp(chunk.data() + chunk.size() - 16, "HDRU", 4) == 0,
               "session chunk saved after Load User ends with an HDRU tail");
        // bank.pz08 path must not carry HDRU.
        std::vector<uint8_t> bank;
        z.debugSaveUserBlob(bank);
        const bool bank_has = bank.size() >= 16
            && std::memcmp(bank.data() + bank.size() - 16, "HDRU", 4) == 0;
        expect(!bank_has, "bank.pz08 blob does not include an HDRU tail");

        z.setProgram(1);
        process_n(z, 4);
        z.formatValue(kName, 0.f, s);
        const char* n1 = z.programName(1);
        expect(s == std::string(n1 ? n1 : "River Ivory"),
               "setProgram(1) before restore shows the factory name");

        expect(z.internalLoadState(chunk.data(), chunk.size()),
               "internalLoadState accepts the post-Load-User chunk");
        process_n(z, 4);
        expect(z.currentProgram() == 0,
               "restore after Load User adopts program 0 (no setProgram)");
        z.formatValue(kName, 0.f, s);
        z.formatValue(kNum, 0.f, t);
        expect(s == "User 4",
               ("header name after session restore is User 4 (got '" + s + "')").c_str());
        expect(t == "001 / 196",
               ("header number after session restore is 001 / 196 (got '" + t + "')").c_str());
        expect(std::fabs(z.get(kVol) - 0.70f) < 0.05f,
               "Volume edit survived the post-Load-User restore");

        // Fresh instance, same chunk.
        PureZen fresh;
        fresh.prepare(44100.0, 128);
        process_n(fresh, 4);
        expect(fresh.internalLoadState(chunk.data(), chunk.size()),
               "a fresh instance accepts the post-Load-User chunk");
        process_n(fresh, 4);
        fresh.formatValue(kName, 0.f, s);
        fresh.formatValue(kNum, 0.f, t);
        expect(fresh.currentProgram() == 0, "fresh instance adopts program 0");
        expect(s == "User 4",
               ("fresh instance header name is User 4 (got '" + s + "')").c_str());
        expect(t == "001 / 196", "fresh instance number is 001 / 196");
        expect(std::fabs(fresh.get(kVol) - 0.70f) < 0.05f,
               "fresh instance kept the Volume edit");

        // A chunk without the HDRU tail (v0.9.7 before this tail, or
        // any older session) still loads and shows the factory name.
        std::vector<uint8_t> stripped = chunk;
        stripped.resize(stripped.size() - 16);
        PureZen oldc;
        oldc.prepare(44100.0, 128);
        oldc.setProgram(1);
        process_n(oldc, 4);
        expect(oldc.internalLoadState(stripped.data(), stripped.size()),
               "a chunk with the HDRU tail stripped still loads");
        process_n(oldc, 4);
        expect(oldc.currentProgram() == 0,
               "stripped-HDRU chunk still adopts program 0");
        oldc.formatValue(kName, 0.f, s);
        oldc.formatValue(kNum, 0.f, t);
        expect(s == "Init Tone",
               ("stripped-HDRU chunk shows the factory name (got '" + s + "')").c_str());
        expect(t == "001 / 196", "stripped-HDRU number is 001 / 196");
        expect(std::fabs(oldc.get(kVol) - 0.70f) < 0.05f,
               "stripped-HDRU chunk kept the Volume edit");
    }

    // ----- same-program restore with no HDRU tail clears a live slot name -----
    {
        PureZen z;
        z.prepare(44100.0, 128);
        process_n(z, 4);
        z.setProgram(0);
        process_n(z, 4);
        // A program-0 session with Volume 0.20 and no Load User overlay
        // (so no HDRU tail). This is the "older session" NiNi reproduced.
        z.set(kVol, 0.20f);
        process_n(z, 2);
        const std::vector<uint8_t>& raw_a = z.internalSaveState();
        std::vector<uint8_t> no_tail(raw_a.begin(), raw_a.end());
        expect(no_tail.size() < 16
               || std::memcmp(no_tail.data() + no_tail.size() - 16, "HDRU", 4) != 0,
               "a factory-program session has no HDRU tail");
        const float vol_a = z.get(kVol);

        z.set(kVol, 0.70f);
        z.set(kSlot, 3.f);
        z.set(kSave, 1.f);
        process_n(z, 16);
        z.set(kSlot, 3.f);
        z.set(kLoad, 1.f);
        process_n(z, 16);
        std::string s, t;
        z.formatValue(kName, 0.f, s);
        z.formatValue(kNum, 0.f, t);
        expect(s == "User 4" && t == "001 / 196" && z.currentProgram() == 0,
               "prep: live header is User 4 on program 0");
        expect(std::fabs(z.get(kVol) - 0.70f) < 0.05f, "prep: live Volume is the slot edit");

        expect(z.internalLoadState(no_tail.data(), no_tail.size()),
               "same-program no-tail chunk loads");
        process_n(z, 4);
        expect(z.currentProgram() == 0, "same-program no-tail restore stays on program 0");
        z.formatValue(kName, 0.f, s);
        z.formatValue(kNum, 0.f, t);
        expect(s == "Init Tone",
               ("same-program no-tail restore clears the slot name (got '" + s + "')").c_str());
        expect(t == "001 / 196", "same-program no-tail number is still 001 / 196");
        expect(std::fabs(z.get(kVol) - vol_a) < 0.05f,
               "same-program no-tail restore applies the chunk Volume (0.20)");
    }

    // ----- a second no-tail load, with no process() in between, does not
    // re-apply a stale pending HDRU from the first load -----
    {
        PureZen z;
        z.prepare(44100.0, 128);
        process_n(z, 4);
        z.setProgram(0);
        process_n(z, 4);
        z.set(kVol, 0.20f);
        process_n(z, 2);
        const std::vector<uint8_t>& raw_a = z.internalSaveState();
        std::vector<uint8_t> no_tail(raw_a.begin(), raw_a.end());

        z.set(kVol, 0.70f);
        z.set(kSlot, 3.f);
        z.set(kSave, 1.f);
        process_n(z, 16);
        z.set(kSlot, 3.f);
        z.set(kLoad, 1.f);
        process_n(z, 16);
        const std::vector<uint8_t>& raw_b = z.internalSaveState();
        std::vector<uint8_t> with_tail(raw_b.begin(), raw_b.end());
        expect(with_tail.size() > 16
               && std::memcmp(with_tail.data() + with_tail.size() - 16, "HDRU", 4) == 0,
               "prep: Load User session has an HDRU tail");

        z.setProgram(1);
        process_n(z, 4);
        // First load sets a pending HDRU; second load (no tail) must
        // clear that pending before process() can apply it.
        expect(z.internalLoadState(with_tail.data(), with_tail.size()),
               "first load (with HDRU) is accepted");
        expect(z.internalLoadState(no_tail.data(), no_tail.size()),
               "second load (no HDRU, no process in between) is accepted");
        process_n(z, 4);
        std::string s, t;
        z.formatValue(kName, 0.f, s);
        z.formatValue(kNum, 0.f, t);
        expect(z.currentProgram() == 0, "double-load ends on program 0");
        expect(s == "Init Tone",
               ("double-load without process does not re-apply User 4 (got '" + s + "')").c_str());
        expect(t == "001 / 196", "double-load number is 001 / 196");
        expect(std::fabs(z.get(kVol) - 0.20f) < 0.05f,
               "double-load Volume comes from the later (no-tail) chunk");
    }

    std::printf("\n%d failure(s)\n", g_fail);
    return g_fail ? 1 : 0;
}
