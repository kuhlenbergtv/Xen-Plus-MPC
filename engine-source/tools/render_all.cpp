// Render every factory program of one Pure Zen build (4-note chord,
// 0.5 s held + 0.25 s release, 44.1k/128, fresh instance per program)
// to <out>/NNN.f32 plus names.txt. Run once per build with that build's
// MPC_PLUGIN_FOLDER, then compare by name with tools/bitid_compare.py.
// Usage: render_all <plugin.so> <outdir>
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

int main(int argc, char** argv) {
    if (argc < 3) { std::fprintf(stderr, "usage: render_all <so> <outdir>\n"); return 2; }
    Lib lib(argv[1]);
    std::string out = argv[2];
    int np = 0;
    { Plug P(lib); np = P.e->numPrograms; }
    const int BL = 128, held = (44100/2)/BL, release = (44100/4)/BL;
    FILE* nf = std::fopen((out + "/names.txt").c_str(), "w");
    if (!nf) { std::perror("names.txt"); return 1; }
    for (int pi = 0; pi < np; pi++) {
        Plug A(lib);
        A.setProgram(pi);
        std::fprintf(nf, "%s\n", A.progName(pi).c_str());
        std::vector<float> L(BL), R(BL), all;
        for (int i=0;i<8;i++) A.process(L.data(), R.data(), BL);
        A.allOff();
        for (int i=0;i<4;i++) A.process(L.data(), R.data(), BL);
        chord_on(A, 4);
        auto blk = [&]{ std::fill(L.begin(),L.end(),0.f); std::fill(R.begin(),R.end(),0.f);
                        A.process(L.data(), R.data(), BL);
                        for (int i=0;i<BL;i++){ all.push_back(L[i]); all.push_back(R[i]); } };
        for (int i=0;i<held;i++) blk();
        chord_off(A, 4);
        for (int i=0;i<release;i++) blk();
        char fn[64]; std::snprintf(fn, sizeof fn, "/%03d.f32", pi);
        FILE* f = std::fopen((out + fn).c_str(), "wb");
        std::fwrite(all.data(), sizeof(float), all.size(), f); std::fclose(f);
    }
    std::fclose(nf);
    std::printf("rendered %d programs to %s\n", np, out.c_str());
    return 0;
}
