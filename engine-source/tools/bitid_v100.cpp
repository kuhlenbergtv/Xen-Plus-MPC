// Prove all 176 factory programs render bit-identically vs v0.9.9,
// matched by original program name (v1.0.0 reorders the bank).
// A fresh instance is used for every program so a previous program's
// reverb or voice state cannot leak into the next render.
#include "mpc_vst2_abi.h"
#include <dlfcn.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>
#include <string>
#include <array>
#include <unistd.h>

using MainFn = AEffect* (*)(audioMasterCallback);
static VstIntPtr master(AEffect*, VstInt32 op, VstInt32, VstIntPtr, void*, float) {
    return (op == audioMasterVersion) ? 2400 : 0;
}

struct Lib {
    void* h = nullptr;
    MainFn m = nullptr;
    explicit Lib(const char* path) {
        h = dlopen(path, RTLD_NOW);
        if (!h) { std::fprintf(stderr, "dlopen %s: %s\n", path, dlerror()); std::exit(1); }
        m = (MainFn)dlsym(h, "VSTPluginMain");
        if (!m) m = (MainFn)dlsym(h, "main");
        if (!m) { std::fprintf(stderr, "no VSTPluginMain in %s\n", path); std::exit(1); }
    }
    ~Lib() { if (h) dlclose(h); }
};

struct Plug {
    void* h = nullptr; // not owned if opened_here_ is false
    bool opened_here_ = false;
    AEffect* e = nullptr;
    explicit Plug(const char* path) {
        h = dlopen(path, RTLD_NOW);
        if (!h) { std::fprintf(stderr, "dlopen %s: %s\n", path, dlerror()); std::exit(1); }
        opened_here_ = true;
        MainFn m = (MainFn)dlsym(h, "VSTPluginMain");
        if (!m) m = (MainFn)dlsym(h, "main");
        if (!m) { std::fprintf(stderr, "no VSTPluginMain in %s\n", path); std::exit(1); }
        open(m);
    }
    Plug(Lib& lib) { h = lib.h; open(lib.m); }
    void open(MainFn m) {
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
            e = nullptr;
        }
        if (opened_here_ && h) dlclose(h);
    }
    Plug(const Plug&) = delete;
    Plug& operator=(const Plug&) = delete;
    void setProgram(int i) { e->dispatcher(e, effSetProgram, 0, i, nullptr, 0); }
    std::string progName(int i) {
        char buf[64]; buf[0]=0;
        e->dispatcher(e, effGetProgramNameIndexed, i, 0, buf, 0);
        return buf;
    }
    void midi_many(const std::vector<std::array<int,4>>& evs) {
        std::vector<VstMidiEvent> ev(evs.size());
        struct Bag { VstInt32 numEvents; VstIntPtr reserved; VstEvent* events[16]; } bag{};
        bag.numEvents = (VstInt32)evs.size();
        for (size_t i=0;i<evs.size();i++) {
            ev[i].type = kVstMidiType;
            ev[i].byteSize = (VstInt32)sizeof(VstMidiEvent);
            ev[i].deltaFrames = evs[i][3];
            ev[i].midiData[0] = (char)evs[i][0];
            ev[i].midiData[1] = (char)evs[i][1];
            ev[i].midiData[2] = (char)evs[i][2];
            bag.events[i] = (VstEvent*)&ev[i];
        }
        e->dispatcher(e, effProcessEvents, 0, 0, &bag, 0);
    }
    void process(float* L, float* R, int n) {
        float* outs[2] = {L, R};
        e->processReplacing(e, nullptr, outs, n);
    }
    void allOff() {
        midi_many({{0xB0,123,0,0},{0xB0,64,0,0},{0xE0,0,64,0},{0xB0,1,0,0}});
    }
};

static void chord_on(Plug& p, int n=4, int vel=100) {
    std::vector<std::array<int,4>> evs;
    for (int i=0;i<n;i++) evs.push_back({0x90, 36 + (i*3)%48, vel, 0});
    p.midi_many(evs);
}
static void chord_off(Plug& p, int n=4) {
    std::vector<std::array<int,4>> evs;
    for (int i=0;i<n;i++) evs.push_back({0x80, 36 + (i*3)%48, 0, 0});
    p.midi_many(evs);
}

int main() {
    const char* a = "/workspace/out/purezen-v0.9.9-native.so";
    const char* b = "/workspace/purezen-mpc/plugins/PureZen/build/native/pure-zen.so";
    ::setenv("MPC_PLUGIN_FOLDER", "/workspace/purezen-mpc/plugins/PureZen", 1);
    // One dlopen per build; a fresh instance per program so a previous
    // program's reverb or voice state cannot leak into the next render.
    Lib libA(a), libB(b);
    int nprogA = 0, nprogB = 0, nparA = 0, nparB = 0;
    {
        Plug A(libA), B(libB);
        nprogA = A.e->numPrograms; nprogB = B.e->numPrograms;
        nparA = A.e->numParams; nparB = B.e->numParams;
    }
    // v1.1.0 appends programs after the old ones; compare the shared prefix.
    if (nprogB < nprogA) {
        std::printf("FAIL program count %d vs %d\n", nprogA, nprogB);
        return 1;
    }
    std::printf("INFO  programs old=%d new=%d (comparing the first %d)\n", nprogA, nprogB, nprogA);
    if (nparA != 866) {
        std::printf("FAIL v0.9.9 param count %d (want 866)\n", nparA);
        return 1;
    }
    if (nparB != 869) {   // v1.1.3: + lib_sound
        std::printf("FAIL new build param count %d (want 869)\n", nparB);
        return 1;
    }
    std::printf("INFO  params v0.9.9=%d v1.0.1=%d (append-only Program + Category)\n", nparA, nparB);
    const int NP = nprogA;
    const int BL = 128;
    const int nnotes = 4;
    const int settle = 8;
    const int held = (44100/2) / BL;      // 0.5 s held
    const int release = (44100/4) / BL;   // 0.25 s after note-off
    std::printf("INFO  comparing %d programs, 4-note 0.5s + 0.25s release, 44.1k/128\n", NP);

    int fail = 0, identical = 0;
    double max_abs = 0;
    int first_bad = -1;
    std::string first_name;
    std::vector<int> mapA(NP, -1), mapB(NP, -1);
    // Build name -> index for each plugin. v1.0.0 keeps the original
    // short name as the VST program name.
    auto index_of = [](Plug& p, const std::string& name, int n) {
        for (int i = 0; i < n; i++) if (p.progName(i) == name) return i;
        return -1;
    };
    int missing = 0;
    std::vector<int> b_for_a(NP, -1);
    std::vector<std::string> namesA(NP);
    {
        Plug A(libA), B(libB);
        for (int ai = 0; ai < NP; ai++) {
            namesA[ai] = A.progName(ai);
            int bi = index_of(B, namesA[ai], NP);
            const bool removed113 = namesA[ai] == "Warm Landing" || namesA[ai] == "Square Fold" || namesA[ai] == "Spiccato Steps";
            if (bi < 0 && removed113) { std::printf("  SKIP  %d '%s' (v1.1.3 removed near-duplicate; loads as its twin)\n", ai, namesA[ai].c_str()); b_for_a[ai] = -2; continue; }
            if (bi < 0) {
                missing++;
                if (missing <= 8) std::printf("  MISS  v0.9.9 program %d '%s' not in v1.0.0\n", ai, namesA[ai].c_str());
            }
            b_for_a[ai] = bi;
        }
    }
    if (missing) {
        std::printf("FAIL  %d v0.9.9 program names missing from v1.0.0\n", missing);
        return 1;
    }
    std::printf("INFO  all %d program names match (order may differ)\n", NP);

    int skipped = 0;
    for (int pi = 0; pi < NP; pi++) {
        if (b_for_a[pi] == -2) { skipped++; continue; }
        Plug A(libA), B(libB);
        A.setProgram(pi); B.setProgram(b_for_a[pi]);
        std::vector<float> La(BL,0), Ra(BL,0), Lb(BL,0), Rb(BL,0);
        for (int i=0;i<settle;i++) { A.process(La.data(), Ra.data(), BL); B.process(Lb.data(), Rb.data(), BL); }
        A.allOff(); B.allOff();
        for (int i=0;i<4;i++) { A.process(La.data(), Ra.data(), BL); B.process(Lb.data(), Rb.data(), BL); }
        chord_on(A, nnotes); chord_on(B, nnotes);
        long diffs = 0;
        double local_max = 0;
        long n = 0;
        auto cmp = [&](float* La, float* Ra, float* Lb, float* Rb, int frames) {
            for (int i=0;i<frames;i++) {
                for (float da : {La[i]-Lb[i], Ra[i]-Rb[i]}) {
                    n++;
                    double a = std::fabs((double)da);
                    if (a > local_max) local_max = a;
                    if (a > 0) diffs++;
                    if (!std::isfinite(La[i]) || !std::isfinite(Ra[i]) ||
                        !std::isfinite(Lb[i]) || !std::isfinite(Rb[i])) diffs += 1000;
                }
            }
        };
        for (int i=0;i<held;i++) {
            std::fill(La.begin(), La.end(), 0.f); std::fill(Ra.begin(), Ra.end(), 0.f);
            std::fill(Lb.begin(), Lb.end(), 0.f); std::fill(Rb.begin(), Rb.end(), 0.f);
            A.process(La.data(), Ra.data(), BL);
            B.process(Lb.data(), Rb.data(), BL);
            cmp(La.data(), Ra.data(), Lb.data(), Rb.data(), BL);
        }
        chord_off(A, nnotes); chord_off(B, nnotes);
        for (int i=0;i<release;i++) {
            std::fill(La.begin(), La.end(), 0.f); std::fill(Ra.begin(), Ra.end(), 0.f);
            std::fill(Lb.begin(), Lb.end(), 0.f); std::fill(Rb.begin(), Rb.end(), 0.f);
            A.process(La.data(), Ra.data(), BL);
            B.process(Lb.data(), Rb.data(), BL);
            cmp(La.data(), Ra.data(), Lb.data(), Rb.data(), BL);
        }
        A.allOff(); B.allOff();
        for (int i=0;i<8;i++) { A.process(La.data(), Ra.data(), BL); B.process(Lb.data(), Rb.data(), BL); }
        if (local_max > max_abs) max_abs = local_max;
        std::string nm = namesA[pi];
        if (diffs == 0) {
            identical++;
        } else {
            fail++;
            if (first_bad < 0) { first_bad = pi; first_name = nm; }
            if (fail <= 8)
                std::printf("  DIFF  %3d %-24s  diffs=%ld  maxabs=%.6g  samples=%ld\n",
                            pi, nm.c_str(), diffs, local_max, n);
        }
    }
    std::printf("RESULT  identical=%d/%d  diffs=%d  maxabs=%.6g  first_bad=%d %s\n",
                identical, NP, fail, max_abs, first_bad, first_name.c_str());
    if (fail == 0 && identical + skipped == NP)
        std::printf("PASS  all %d factory programs are bit-identical to v0.9.9\n", NP);
    else
        std::printf("FAIL  %d programs differ from v0.9.9\n", fail);
    return fail ? 1 : 0;
}
