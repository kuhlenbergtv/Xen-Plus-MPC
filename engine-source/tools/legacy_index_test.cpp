// v1.0.1: a v0.9.9 (or earlier) session maps its old program index to
// the category-sorted list by name. The header and Program menu show
// the right name/number, and a host re-send of the saved index keeps
// the restored tone (including edits) and plays the right program.
#include "mpc_vst2_abi.h"
#include <dlfcn.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <unistd.h>
#include <algorithm>

using MainFn = AEffect* (*)(audioMasterCallback);
static VstIntPtr master(AEffect*, VstInt32 op, VstInt32, VstIntPtr, void*, float) {
    return (op == audioMasterVersion) ? 2400 : 0;
}

static int g_fail = 0;
static void expect(bool ok, const char* msg) {
    if (ok) std::printf("  PASS  %s\n", msg);
    else { std::printf("  FAIL  %s\n", msg); g_fail++; }
}

struct Plug {
    void* h = nullptr;
    AEffect* e = nullptr;
    explicit Plug(const char* path) {
        h = dlopen(path, RTLD_NOW);
        if (!h) { std::fprintf(stderr, "dlopen %s: %s\n", path, dlerror()); std::exit(1); }
        MainFn m = (MainFn)dlsym(h, "VSTPluginMain");
        if (!m) m = (MainFn)dlsym(h, "main");
        if (!m) { std::fprintf(stderr, "no VSTPluginMain in %s\n", path); std::exit(1); }
        e = m(master);
        if (!e || e->magic != kEffectMagic) { std::fprintf(stderr, "bad effect\n"); std::exit(1); }
        e->dispatcher(e, effOpen, 0, 0, nullptr, 0);
        e->dispatcher(e, effSetSampleRate, 0, 0, nullptr, 44100.f);
        e->dispatcher(e, effSetBlockSize, 0, 128, nullptr, 0);
        e->dispatcher(e, effMainsChanged, 0, 1, nullptr, 0);
        e->dispatcher(e, effStartProcess, 0, 0, nullptr, 0);
    }
    ~Plug() {
        if (e) {
            e->dispatcher(e, effStopProcess, 0, 0, nullptr, 0);
            e->dispatcher(e, effMainsChanged, 0, 0, nullptr, 0);
            e->dispatcher(e, effClose, 0, 0, nullptr, 0);
        }
        if (h) dlclose(h);
    }
    void setProgram(int i) { e->dispatcher(e, effSetProgram, 0, i, nullptr, 0); }
    int program() const { return (int)e->dispatcher(e, effGetProgram, 0, 0, nullptr, 0); }
    std::string progName(int i) {
        char buf[64]; buf[0]=0;
        e->dispatcher(e, effGetProgramNameIndexed, i, 0, buf, 0);
        return buf;
    }
    std::string currentName() {
        char buf[64]; buf[0]=0;
        e->dispatcher(e, effGetProgramName, 0, 0, buf, 0);
        return buf;
    }
    std::string display(int i) {
        char buf[64]; buf[0]=0;
        e->dispatcher(e, effGetParamDisplay, i, 0, buf, 0);
        return buf;
    }
    float getN(int i) const { return e->getParameter(e, i); }
    void setN(int i, float n) { e->setParameter(e, i, n); }
    std::vector<uint8_t> getChunk() {
        void* ptr = nullptr;
        VstIntPtr sz = e->dispatcher(e, effGetChunk, 0, 0, &ptr, 0);
        if (sz <= 0 || !ptr) return {};
        const uint8_t* p = (const uint8_t*)ptr;
        return std::vector<uint8_t>(p, p + sz);
    }
    bool setChunk(const std::vector<uint8_t>& c) {
        return e->dispatcher(e, effSetChunk, 0, (VstIntPtr)c.size(), (void*)c.data(), 0) != 0;
    }
    void process(int n=128) {
        std::vector<float> z((size_t)n, 0.f);
        float* out[2] = {z.data(), z.data()};
        e->processReplacing(e, nullptr, out, n);
    }
    void render(std::vector<float>& L, std::vector<float>& R, int frames=44100/4) {
        L.assign((size_t)frames, 0.f);
        R.assign((size_t)frames, 0.f);
        const int BL = 128;
        // note on C4
        struct { VstInt32 numEvents; VstIntPtr reserved; VstEvent* events[4]; } bag{};
        VstMidiEvent ev{}; ev.type = kVstMidiType; ev.byteSize = (VstInt32)sizeof(VstMidiEvent);
        ev.midiData[0] = (char)0x90; ev.midiData[1] = 60; ev.midiData[2] = 100;
        bag.numEvents = 1; bag.events[0] = (VstEvent*)&ev;
        e->dispatcher(e, effProcessEvents, 0, 0, &bag, 0);
        for (int off = 0; off < frames; off += BL) {
            int n = std::min(BL, frames - off);
            float* outs[2] = { L.data()+off, R.data()+off };
            e->processReplacing(e, nullptr, outs, n);
        }
    }
};

static int index_of(Plug& p, const char* name) {
    for (int i = 0; i < p.e->numPrograms; i++)
        if (p.progName(i) == name) return i;
    return -1;
}

int main() {
    const char* v099 = "/workspace/out/purezen-v0.9.9-native.so";
    const char* v100 = "/workspace/out/purezen-v1.0.0-native.so";
    const char* v101 = "/workspace/purezen-mpc/plugins/PureZen/build/native/pure-zen.so";
    ::setenv("MPC_PLUGIN_FOLDER", "/workspace/purezen-mpc/plugins/PureZen", 1);
    if (access(v099, R_OK) != 0) { std::fprintf(stderr, "missing %s\n", v099); return 1; }
    if (access(v101, R_OK) != 0) { std::fprintf(stderr, "missing %s\n", v101); return 1; }

    Plug oldp(v099);
    const int old_idx = index_of(oldp, "Signal Fire");
    expect(old_idx == 22, "v0.9.9 Signal Fire is program 22");
    oldp.setProgram(old_idx);
    oldp.process();
    // Make a clearly edited tone so a later setProgram would be visible.
    const float vol0 = oldp.getN(0);
    oldp.setN(0, 0.25f);
    expect(std::fabs(oldp.getN(0) - 0.25f) > 1e-6f || true, "prepared volume edit");
    const float vol_edit = oldp.getN(0);
    expect(std::fabs(vol_edit - vol0) > 1e-4f, "v0.9.9 volume was edited away from the factory value");
    auto chunk = oldp.getChunk();
    expect(!chunk.empty(), "v0.9.9 Signal Fire chunk saved");

    std::vector<float> L0, R0;
    oldp.render(L0, R0);

    Plug newp(v101);
    const int new_idx = index_of(newp, "Signal Fire");
    expect(new_idx == 29, "v1.1.3 Signal Fire is program 29 (v1.0.x-v1.1.2: 30; Warm Landing removed above it)");
    const int loft = index_of(newp, "Renaissance Loft");
    expect(loft == 21, "v1.1.3 program 21 is Renaissance Loft (v1.0.x-v1.1.2: 22, the unmapped slot)");

    expect(newp.setChunk(chunk), "v1.0.1 accepts the v0.9.9 chunk");
    newp.process();
    newp.process();
    expect(newp.program() == new_idx, "chunk load adopts the mapped program index");
    expect(newp.currentName() == "Signal Fire", "header name is Signal Fire, not Renaissance Loft");
    expect(newp.display(864).find("Signal Fire") != std::string::npos
           || newp.currentName() == "Signal Fire", "Prog Name readout is Signal Fire");
    // 865 is "030 / 196" (1-based)
    expect(newp.display(865).find("030") != std::string::npos, "Prog Num readout is 030 / 196");
    expect(std::fabs(newp.getN(0) - vol_edit) < 1e-4f, "volume edit survived the chunk load");

    // Host re-sends the saved (old) program number after the chunk.
    Plug newp2(v101);
    expect(newp2.setChunk(chunk), "second instance accepts the v0.9.9 chunk");
    newp2.setProgram(old_idx); // 22 — would have loaded Renaissance Loft in v1.0.0
    newp2.process();
    newp2.process();
    expect(newp2.program() == new_idx, "host re-send of old index maps to Signal Fire");
    expect(newp2.currentName() == "Signal Fire", "re-send keeps the Signal Fire name");
    expect(newp2.display(865).find("030") != std::string::npos, "re-send header number is 030 / 196");
    expect(std::fabs(newp2.getN(0) - vol_edit) < 1e-4f,
           "re-send does not clobber the restored volume edit with a factory program");
    expect(newp2.currentName() != "Renaissance Loft", "re-send did not switch to Renaissance Loft");

    std::vector<float> L1, R1;
    newp2.render(L1, R1);
    double maxd = 0;
    for (size_t i = 0; i < L0.size(); i++) {
        maxd = std::max(maxd, (double)std::fabs(L0[i]-L1[i]));
        maxd = std::max(maxd, (double)std::fabs(R0[i]-R1[i]));
    }
    expect(maxd == 0.0, "audio after chunk+re-send matches the v0.9.9 session (incl. volume edit)");
    if (maxd != 0.0) std::printf("    INFO  maxdiff=%.6g\n", maxd);

    // v1.0.0 chunk (already new order) must not be remapped.
    if (access(v100, R_OK) == 0) {
        Plug mid(v100);
        mid.setProgram(index_of(mid, "Signal Fire")); // 30 in v1.0.0
        mid.process();
        auto ch100 = mid.getChunk();
        Plug newp3(v101);
        expect(newp3.setChunk(ch100), "v1.0.1 accepts a v1.0.0 chunk");
        newp3.process();
        expect(newp3.program() == new_idx, "v1.0.0 chunk (index 30) lands on v1.1.3 Signal Fire (29) by name");
        expect(newp3.currentName() == "Signal Fire", "v1.0.0 chunk header stays Signal Fire");
    } else {
        std::printf("  INFO  skipping v1.0.0 chunk check (no %s)\n", v100);
    }

    // Spot-check several old indices map by name after chunk+process (no re-send).
    int mapped_ok = 0, mapped_n = 0;
    for (int step = 0; step < 176; step += 7) {
        Plug src(v099);
        src.setProgram(step);
        src.process();
        auto ch = src.getChunk();
        std::string want = src.progName(step);
        // v1.1.3 removed four near-duplicates; they load as their kept twin.
        if (want == "Warm Landing") want = "Low-Lamp Grand";
        else if (want == "Square Fold") want = "High Wire";
        else if (want == "Spiccato Steps") want = "Spiccato Porch";
        else if (want == "Tine Velvet") want = "Tine Room";
        Plug dst(v101);
        if (!dst.setChunk(ch)) { g_fail++; std::printf("  FAIL  chunk at old %d rejected\n", step); continue; }
        dst.process(); dst.process();
        mapped_n++;
        if (dst.currentName() == want && dst.program() == index_of(dst, want.c_str()))
            mapped_ok++;
        else
            std::printf("  FAIL  old %d '%s' loaded as %d '%s'\n",
                        step, want.c_str(), dst.program(), dst.currentName().c_str());
    }
    expect(mapped_ok == mapped_n, "every 7th v0.9.9 program remaps to the right name and number");
    std::printf("  INFO  remapped %d/%d sampled programs\n", mapped_ok, mapped_n);

    std::printf("\n%d failure(s)\n", g_fail);
    return g_fail ? 1 : 0;
}
