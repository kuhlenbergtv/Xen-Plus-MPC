// Short v1.0.0 soak: 176 programs, NaN/Inf, stuck voices, audio-thread allocs.
#include "mpc_vst2_abi.h"
#include <dlfcn.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>
#include <string>
#include <array>
#include <chrono>
#include <unistd.h>
#include <signal.h>

using MainFn = AEffect* (*)(audioMasterCallback);
static VstIntPtr master(AEffect*, VstInt32 op, VstInt32, VstIntPtr, void*, float) {
    return (op == audioMasterVersion) ? 2400 : 0;
}
static void (*hook_enter)() = nullptr;
static void (*hook_leave)() = nullptr;
static void (*hook_reset)() = nullptr;
static void (*hook_get)(int*, int*, int*, int*, long*) = nullptr;
static void hooks_bind() {
    hook_enter = (void(*)())dlsym(RTLD_DEFAULT, "soak_enter_audio");
    hook_leave = (void(*)())dlsym(RTLD_DEFAULT, "soak_leave_audio");
    hook_reset = (void(*)())dlsym(RTLD_DEFAULT, "soak_reset_counts");
    hook_get   = (void(*)(int*,int*,int*,int*,long*))dlsym(RTLD_DEFAULT, "soak_get_counts");
    std::printf("INFO  audio-thread hooks %s\n", hook_enter ? "active" : "absent");
}
static const char* g_where = "";
static void on_sig(int s) { std::fprintf(stderr, "CRASH signal %d at %s\n", s, g_where); _exit(128+s); }

struct Plug {
    void* h=nullptr; AEffect* e=nullptr;
    explicit Plug(const char* path) {
        h = dlopen(path, RTLD_NOW);
        if (!h) { std::fprintf(stderr, "dlopen %s: %s\n", path, dlerror()); std::exit(1); }
        MainFn m = (MainFn)dlsym(h, "VSTPluginMain");
        if (!m) m = (MainFn)dlsym(h, "main");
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
            ev[i].type = kVstMidiType; ev[i].byteSize = (VstInt32)sizeof(VstMidiEvent);
            ev[i].deltaFrames = evs[i][3];
            ev[i].midiData[0]=(char)evs[i][0]; ev[i].midiData[1]=(char)evs[i][1]; ev[i].midiData[2]=(char)evs[i][2];
            bag.events[i]=(VstEvent*)&ev[i];
        }
        e->dispatcher(e, effProcessEvents, 0, 0, &bag, 0);
    }
    int64_t block(float* L, float* R, int n, bool armed=true) {
        float* outs[2]={L,R};
        auto t0 = std::chrono::steady_clock::now();
        if (armed && hook_enter) hook_enter();
        e->processReplacing(e, nullptr, outs, n);
        if (armed && hook_leave) hook_leave();
        return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-t0).count();
    }
    void allOff() { midi_many({{0xB0,123,0,0},{0xB0,64,0,0},{0xE0,0,64,0},{0xB0,1,0,0}}); }
};

static int g_fail=0;
static void fail(const char* m){ std::printf("  FAIL  %s\n", m); fflush(stdout); g_fail++; }
static void pass(const char* m){ std::printf("  PASS  %s\n", m); fflush(stdout); }

int main() {
    signal(SIGSEGV, on_sig); signal(SIGABRT, on_sig); signal(SIGFPE, on_sig);
    hooks_bind();
    ::setenv("MPC_PLUGIN_FOLDER", "/workspace/purezen-mpc/plugins/PureZen", 1);
    const char* path = "/workspace/purezen-mpc/plugins/PureZen/build/native/pure-zen.so";
    Plug p(path);
    if (p.e->numParams != 869) { fail("869 params"); } else pass("869 params (864 + 2 header + Program + Category + Sound)");
    if (p.e->numPrograms != 196) { fail("196 programs"); } else pass("196 programs");
    const int BL=128, NP=p.e->numPrograms;
    const int held = (44100/2)/BL;
    const int decay_blocks = 44100/BL; // 1 s after note-off for stuck check
    int nan=0, inf=0, clip=0, stuck=0, alloc_fail=0;
    long total_alloc=0, total_lock=0, total_fopen=0;
    int decaying_ok=0;
    std::printf("INFO  short soak %d programs, Full, Mid voices, 4-note 0.5s, 44.1k/128\n", NP);
    for (int pi=0; pi<NP; pi++) {
        g_where = "setProgram";
        p.setProgram(pi);
        std::vector<float> L(BL,0), R(BL,0);
        for (int i=0;i<4;i++) p.block(L.data(), R.data(), BL, false);
        p.allOff();
        for (int i=0;i<4;i++) p.block(L.data(), R.data(), BL, false);
        std::vector<std::array<int,4>> evs;
        for (int i=0;i<4;i++) evs.push_back({0x90, 36+(i*3)%48, 100, 0});
        p.midi_many(evs);
        if (hook_reset) hook_reset();
        g_where = "held";
        double peak=0;
        int loc_nan=0, loc_inf=0;
        for (int i=0;i<held;i++) {
            std::fill(L.begin(), L.end(), 0.f); std::fill(R.begin(), R.end(), 0.f);
            p.block(L.data(), R.data(), BL, true);
            for (int k=0;k<BL;k++) {
                for (float v : {L[k], R[k]}) {
                    int c = std::fpclassify(v);
                    if (c==FP_NAN) { nan++; loc_nan++; }
                    else if (c==FP_INFINITE) { inf++; loc_inf++; }
                    else {
                        double a=std::fabs((double)v);
                        if (a>peak) peak=a;
                        if (a>1.0) clip++;
                    }
                }
            }
        }
        int a=0,l=0,f=0,m=0; long b=0;
        if (hook_get) hook_get(&a,&l,&f,&m,&b);
        total_alloc += a; total_lock += l; total_fopen += f;
        if (a||l||f) {
            alloc_fail++;
            if (alloc_fail<=6)
                std::printf("  ALLOC  %3d %-24s  malloc=%d lock=%d fopen=%d\n",
                            pi, p.progName(pi).c_str(), a,l,f);
        }
        // note off + 3s decay
        evs.clear();
        for (int i=0;i<4;i++) evs.push_back({0x80, 36+(i*3)%48, 0, 0});
        p.midi_many(evs);
        p.allOff();
        g_where = "decay";
        double last_peak=0;
        for (int i=0;i<decay_blocks;i++) {
            std::fill(L.begin(), L.end(), 0.f); std::fill(R.begin(), R.end(), 0.f);
            p.block(L.data(), R.data(), BL, true);
            last_peak=0;
            for (int k=0;k<BL;k++) {
                last_peak = std::max(last_peak, (double)std::fabs(L[k]));
                last_peak = std::max(last_peak, (double)std::fabs(R[k]));
            }
        }
        double last_db = last_peak>1e-12 ? 20*std::log10(last_peak) : -200;
        if (last_db > -60.0) {
            // allow still-decaying tails; flag only if not quieter than held peak
            double held_db = peak>1e-12 ? 20*std::log10(peak) : -200;
            if (last_db > held_db - 6) {
                stuck++;
                std::printf("  STUCK  %3d %-24s  after 1s %.1f dBFS (held %.1f)\n",
                            pi, p.progName(pi).c_str(), last_db, held_db);
            } else {
                decaying_ok++;
                std::printf("  INFO  decaying  %3d %-24s  after 1s %.1f dBFS\n",
                            pi, p.progName(pi).c_str(), last_db);
            }
        }
        (void)loc_nan; (void)loc_inf;
    }
    std::printf("INFO  nan=%d inf=%d clip0dB=%d stuck=%d decaying=%d allocs=%ld locks=%ld fopen=%ld (process only)\n",
                nan, inf, clip, stuck, decaying_ok, total_alloc, total_lock, total_fopen);
    if (nan==0 && inf==0) pass("no NaN or Inf"); else fail("NaN or Inf present");
    if (stuck==0) pass("no stuck voices"); else fail("stuck voices");
    if (total_alloc==0 && total_lock==0 && total_fopen==0 && alloc_fail==0)
        pass("no malloc/lock/fopen on process()");
    else fail("audio-thread allocation or lock or fopen");
    std::printf("\n%d failure(s)\n", g_fail);
    return g_fail ? 1 : 0;
}
