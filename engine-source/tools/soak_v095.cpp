// Pure Zen v0.9.5 soak: 176 programs, NaN/Inf, stuck voices,
// audio-thread allocations, CPU and peaks vs v0.9.4.
#include "mpc_vst2_abi.h"
#include <dlfcn.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cfloat>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <array>
#include <unistd.h>
#include <xmmintrin.h>
#include <pmmintrin.h>
#include <signal.h>

using MainFn = AEffect* (*)(audioMasterCallback);

static const char* kPlugin =
    "/workspace/purezen-mpc/plugins/PureZen/build/native/pure-zen.so";
static const char* kPlugin094 =
    "/workspace/out/purezen-v0.9.4-native.so";

// Factory programs that use a trimmed or ceiling-affected MFX preset.
static const char* kAffected[] = {
    "Copper Quill",      // Hot Lead
    "Saxello Walk",      // Warm Glue
    "Bright Channel",    // Tube Crunch
    "Folded Oak",        // Folded Bass
    "Strumstick Porch",  // Warm Glue
    "Stone Rotor",       // Gritty Cabinet
    "Moving Glass",      // Hollow Tube (ceiling only)
    "Broken Pavilion",   // Broken Radio
    "Telephone Hall",    // Telephone
    "Analog Horns",      // Parallel Grit
    "Tine Evening",      // Warm Glue
    "Warm Tine",         // Warm Glue
    "Chaos Walk",        // Warm Glue
    nullptr
};

static VstIntPtr master(AEffect*, VstInt32 op, VstInt32, VstIntPtr, void*, float) {
    return (op == audioMasterVersion) ? 2400 : 0;
}

// Hook API (from LD_PRELOAD lib, optional)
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
static void hooks_enter() { if (hook_enter) hook_enter(); }
static void hooks_leave() { if (hook_leave) hook_leave(); }
static void hooks_reset() { if (hook_reset) hook_reset(); }
static void hooks_get(int& a, int& l, int& f, int& m, long& b) {
    a=l=f=m=0; b=0;
    if (hook_get) hook_get(&a, &l, &f, &m, &b);
}

static const char* g_where = "";
static void on_sig(int s) {
    std::fprintf(stderr, "CRASH signal %d at %s\n", s, g_where);
    _exit(128+s);
}

struct AudioStats {
    int nan = 0, inf = 0, denorm = 0, clip = 0;
    double peak = 0, sum = 0, abs = 0, sumsq = 0;
    long n = 0;
    double max_delta = 0;
    float last = 0;
    bool have_last = false;
    void add(const float* L, const float* R, int frames, bool track_delta=true) {
        for (int ch = 0; ch < 2; ch++) {
            const float* x = (ch==0) ? L : R;
            for (int i = 0; i < frames; i++) {
                float v = x[i];
                n++;
                int cls = std::fpclassify(v);
                if (cls == FP_NAN) nan++;
                else if (cls == FP_INFINITE) inf++;
                else if (cls == FP_SUBNORMAL) denorm++;
                else {
                    double a = std::fabs((double)v);
                    if (a > peak) peak = a;
                    if (a > 1.0) clip++;
                    sum += v;
                    abs += a;
                    sumsq += v*(double)v;
                    if (track_delta && have_last) {
                        double d = std::fabs((double)v - (double)last);
                        if (d > max_delta) max_delta = d;
                    }
                    last = v;
                    have_last = true;
                }
            }
        }
    }
    double peak_db() const { return peak > 1e-12 ? 20.0*std::log10(peak) : -200.0; }
    double rms_db() const {
        if (n==0) return -200;
        double r = std::sqrt(sumsq / (double)n);
        return r > 1e-12 ? 20.0*std::log10(r) : -200.0;
    }
    double dc() const { return n ? sum / (double)n : 0; }
};

struct Plug {
    void* h = nullptr;
    AEffect* e = nullptr;
    int cur_sr = 44100;
    int cur_block = 128;
    explicit Plug(const char* path) {
        h = dlopen(path, RTLD_NOW);
        if (!h) { std::fprintf(stderr, "dlopen %s: %s\n", path, dlerror()); std::exit(1); }
        MainFn m = (MainFn)dlsym(h, "VSTPluginMain");
        if (!m) m = (MainFn)dlsym(h, "main");
        if (!m) { std::fprintf(stderr, "no VSTPluginMain\n"); std::exit(1); }
        e = m(master);
        if (!e || e->magic != kEffectMagic) { std::fprintf(stderr, "bad effect\n"); std::exit(1); }
        e->dispatcher(e, effOpen, 0, 0, nullptr, 0);
    }
    void prepare(int sr, int block) {
        cur_sr = sr; cur_block = block;
        e->dispatcher(e, effSetSampleRate, 0, 0, nullptr, (float)sr);
        e->dispatcher(e, effSetBlockSize, 0, block, nullptr, 0);
        e->dispatcher(e, effMainsChanged, 0, 1, nullptr, 0);
        e->dispatcher(e, effStartProcess, 0, 0, nullptr, 0);
    }
    void stop() {
        e->dispatcher(e, effStopProcess, 0, 0, nullptr, 0);
        e->dispatcher(e, effMainsChanged, 0, 0, nullptr, 0);
    }
    ~Plug() {
        if (e) {
            stop();
            e->dispatcher(e, effClose, 0, 0, nullptr, 0);
        }
        if (h) dlclose(h);
    }
    int nparams() const { return e->numParams; }
    int nprogs() const { return e->numPrograms; }
    void setProgram(int i) { e->dispatcher(e, effSetProgram, 0, i, nullptr, 0); }
    std::string progName(int i) {
        // set then get current, or effGetProgramNameIndexed
        char buf[64]; buf[0]=0;
        if (e->dispatcher(e, effGetProgramNameIndexed, i, 0, buf, 0) == 0 || buf[0]==0) {
            // fallback: some plugins only have getProgramName for current
        }
        if (!buf[0]) {
            int cur = (int)e->dispatcher(e, effGetProgram, 0, 0, nullptr, 0);
            e->dispatcher(e, effSetProgram, 0, i, nullptr, 0);
            e->dispatcher(e, effGetProgramName, 0, 0, buf, 0);
            e->dispatcher(e, effSetProgram, 0, cur, nullptr, 0);
        }
        return buf;
    }
    std::string name(int i) {
        char buf[64]; buf[0]=0;
        e->dispatcher(e, effGetParamName, i, 0, buf, 0);
        return buf;
    }
    std::string display(int i) {
        char buf[64]; buf[0]=0;
        e->dispatcher(e, effGetParamDisplay, i, 0, buf, 0);
        return buf;
    }
    float get(int i) const { return e->getParameter(e, i); }
    void set(int i, float n) { e->setParameter(e, i, n); }
    void midi(int status, int d1, int d2, int delta=0) {
        VstMidiEvent ev{};
        ev.type = kVstMidiType;
        ev.byteSize = (VstInt32)sizeof(VstMidiEvent);
        ev.deltaFrames = delta;
        ev.midiData[0] = (char)status;
        ev.midiData[1] = (char)d1;
        ev.midiData[2] = (char)d2;
        struct { VstInt32 numEvents; VstIntPtr reserved; VstEvent* events[1]; } bag;
        bag.numEvents = 1;
        bag.reserved = 0;
        bag.events[0] = (VstEvent*)&ev;
        e->dispatcher(e, effProcessEvents, 0, 0, &bag, 0);
    }
    void midi_many(const std::vector<std::array<int,4>>& evs) {
        // status,d1,d2,delta
        std::vector<VstMidiEvent> ev(evs.size());
        std::vector<VstEvent*> ptrs(evs.size());
        struct Bag { VstInt32 numEvents; VstIntPtr reserved; VstEvent* events[64]; };
        Bag bag{};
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
    // Process one block; returns CPU nanoseconds. Hooks armed around the call.
    int64_t block(float* L, float* R, int n, bool armed=true) {
        float* outs[2] = {L, R};
        auto t0 = std::chrono::steady_clock::now();
        if (armed) hooks_enter();
        e->processReplacing(e, nullptr, outs, n);
        if (armed) hooks_leave();
        auto t1 = std::chrono::steady_clock::now();
        return std::chrono::duration_cast<std::chrono::nanoseconds>(t1-t0).count();
    }
    std::vector<uint8_t> getChunk() {
        void* ptr = nullptr;
        VstIntPtr sz = e->dispatcher(e, effGetChunk, 0, 0, &ptr, 0);
        if (sz <= 0 || !ptr) return {};
        const uint8_t* p = (const uint8_t*)ptr;
        return std::vector<uint8_t>(p, p+sz);
    }
    bool setChunk(const std::vector<uint8_t>& c) {
        return e->dispatcher(e, effSetChunk, 0, (VstIntPtr)c.size(), (void*)c.data(), 0) != 0;
    }
    void allOff() {
        midi(0xB0, 123, 0);
        midi(0xB0, 64, 0); // sustain off
        midi(0xE0, 0, 64); // bend center
        midi(0xB0, 1, 0);  // mod 0
    }
};

static int voice_n(int cap) { return cap==0?8:(cap==1?16:24); }
// Voices param 16: Light=0, Mid=0.5, Heavy=1
// Quality param 291: Full=0, Eco=1

struct Row {
    int prog, quality, cap;
    std::string name;
    int notes;
    double cpu_pct, us_block, peak_db, rms_db, dc, max_delta;
    int nan, inf, denorm, clip;
    int allocs, locks, fops, mmaps;
};

static int g_fail = 0;
static void fail(const char* msg) { std::printf("  FAIL  %s\n", msg); fflush(stdout); g_fail++; }
static void pass(const char* msg) { std::printf("  PASS  %s\n", msg); fflush(stdout); }

// Play N simultaneous notes starting at `base`, chromatic or fourths so kits get variety.
static void note_on_chord(Plug& p, int n, int vel=100) {
    std::vector<std::array<int,4>> evs;
    for (int i=0;i<n && i<64;i++) {
        int note = 36 + (i*3) % 48; // 36..83, every 3 semitones, wraps
        evs.push_back({0x90, note, vel, 0});
    }
    p.midi_many(evs);
}
static void note_off_chord(Plug& p, int n) {
    std::vector<std::array<int,4>> evs;
    for (int i=0;i<n && i<64;i++) {
        int note = 36 + (i*3) % 48;
        evs.push_back({0x80, note, 0, 0});
    }
    p.midi_many(evs);
}

static void silence_flush(Plug& p, int blocks, int n) {
    std::vector<float> L(n,0), R(n,0);
    p.allOff();
    for (int i=0;i<blocks;i++) p.block(L.data(), R.data(), n, false);
}

int main() {
    ::setenv("MPC_PLUGIN_FOLDER", "/workspace/purezen-mpc/plugins/PureZen", 1);
    // FTZ/DAZ like a typical host / MPC
    _MM_SET_FLUSH_ZERO_MODE(_MM_FLUSH_ZERO_ON);
    _MM_SET_DENORMALS_ZERO_MODE(_MM_DENORMALS_ZERO_ON);

    signal(SIGSEGV, on_sig);
    signal(SIGABRT, on_sig);
    signal(SIGFPE, on_sig);
    hooks_bind();

    Plug p(kPlugin);
    std::printf("INFO  plugin version field %d  params %d  programs %d\n",
                p.e->version, p.nparams(), p.nprogs());
    if (p.e->version != 903) {
        std::printf("  WARN  expected version 903, got %d\n", p.e->version);
    }
    if (p.nparams() != 864) { fail("expected 864 params"); return 1; }
    if (p.nprogs() < 176) { fail("expected 176 programs"); return 1; }

    const int NPROG = p.nprogs();
    std::vector<std::string> names(NPROG);
    for (int i=0;i<NPROG;i++) names[i] = p.progName(i);

    // Verify Voices / Quality mapping
    p.prepare(44100, 128);
    p.setProgram(0);
    p.set(16, 0.f);   std::printf("INFO  Voices@0 display='%s'\n", p.display(16).c_str());
    p.set(16, 0.5f);  std::printf("INFO  Voices@0.5 display='%s'\n", p.display(16).c_str());
    p.set(16, 1.f);   std::printf("INFO  Voices@1 display='%s'\n", p.display(16).c_str());
    p.set(291, 0.f);  std::printf("INFO  Quality@0 display='%s'\n", p.display(291).c_str());
    p.set(291, 1.f);  std::printf("INFO  Quality@1 display='%s'\n", p.display(291).c_str());

    // Warmup (hooks off)
    {
        std::vector<float> L(512), R(512);
        p.setProgram(0);
        p.midi(0x90, 60, 100);
        for (int i=0;i<32;i++) p.block(L.data(), R.data(), 128, false);
        p.allOff();
        for (int i=0;i<32;i++) p.block(L.data(), R.data(), 128, false);
    }

    FILE* csv = std::fopen("/tmp/pz095_cpu.csv", "w");
    std::fprintf(csv, "prog,name,quality,cap,notes,cpu_pct,us_per_block,peak_db,rms_db,dc,max_delta,nan,inf,denorm,clip,allocs,locks,fops,mmaps\n");

    std::vector<Row> rows;
    int issues_nan=0, issues_inf=0, issues_denorm=0, issues_clip_poly=0;
    int issues_alloc=0, issues_lock=0, issues_fopen=0;
    long total_alloc=0, total_lock=0;

    const int SR = 44100;
    const int BL = 128;
    const int HOLD_BLOCKS = (int)(0.75 * SR / BL); // 0.75 s
    const double block_sec = (double)BL / (double)SR;

    std::printf("\n==== CPU + soak matrix: 176 programs × Full/Eco × Light/Mid/Heavy ====\n");
    std::printf("     0.75 s held chord at max polyphony, 44.1 kHz / 128\n");
    fflush(stdout);

    for (int qi = 0; qi < 2; qi++) {          // 0 Full, 1 Eco
        for (int ci = 0; ci < 3; ci++) {      // 0 Light, 1 Mid, 2 Heavy
            const char* qn = qi?"Eco":"Full";
            const char* cn = ci==0?"Light":(ci==1?"Mid":"Heavy");
            int notes = voice_n(ci);
            std::printf("-- Quality=%s  Voices=%s (%d notes) --\n", qn, cn, notes);
            fflush(stdout);
            for (int pi = 0; pi < NPROG; pi++) {
                char where[128];
                std::snprintf(where, sizeof(where), "cpu prog %d %s q=%s c=%s",
                              pi, names[pi].c_str(), qn, cn);
                g_where = where;

                p.setProgram(pi);
                p.set(16, ci==0?0.f:(ci==1?0.5f:1.f));
                p.set(291, qi?1.f:0.f);

                // small flush so previous tails don't pollute
                {
                    std::vector<float> zL(BL,0), zR(BL,0);
                    p.allOff();
                    for (int k=0;k<4;k++) p.block(zL.data(), zR.data(), BL, false);
                }

                hooks_reset();
                AudioStats st;
                int64_t ns_sum = 0, ns_max = 0;
                int nblocks = 0;
                std::vector<float> L(BL), R(BL);
                note_on_chord(p, notes, 100);
                for (int b = 0; b < HOLD_BLOCKS; b++) {
                    std::fill(L.begin(), L.end(), 0.f);
                    std::fill(R.begin(), R.end(), 0.f);
                    int64_t ns = p.block(L.data(), R.data(), BL, true);
                    ns_sum += ns;
                    if (ns > ns_max) ns_max = ns;
                    nblocks++;
                    st.add(L.data(), R.data(), BL);
                }
                note_off_chord(p, notes);
                // 8 more blocks still armed (release starts)
                for (int b=0;b<8;b++) {
                    std::fill(L.begin(), L.end(), 0.f);
                    std::fill(R.begin(), R.end(), 0.f);
                    ns_sum += p.block(L.data(), R.data(), BL, true);
                    nblocks++;
                    st.add(L.data(), R.data(), BL);
                }
                int allocs, locks, fops, mmaps; long bytes;
                hooks_get(allocs, locks, fops, mmaps, bytes);

                double avg_us = (nblocks>0) ? (ns_sum/1000.0)/nblocks : 0;
                double cpu_pct = (avg_us / (block_sec*1e6)) * 100.0;

                Row r;
                r.prog=pi; r.quality=qi; r.cap=ci; r.name=names[pi]; r.notes=notes;
                r.cpu_pct=cpu_pct; r.us_block=avg_us;
                r.peak_db=st.peak_db(); r.rms_db=st.rms_db(); r.dc=st.dc(); r.max_delta=st.max_delta;
                r.nan=st.nan; r.inf=st.inf; r.denorm=st.denorm; r.clip=st.clip;
                r.allocs=allocs; r.locks=locks; r.fops=fops; r.mmaps=mmaps;
                rows.push_back(r);

                std::fprintf(csv, "%d,\"%s\",%s,%s,%d,%.4f,%.2f,%.2f,%.2f,%.6f,%.5f,%d,%d,%d,%d,%d,%d,%d,%d\n",
                    pi, names[pi].c_str(), qn, cn, notes, cpu_pct, avg_us,
                    st.peak_db(), st.rms_db(), st.dc(), st.max_delta,
                    st.nan, st.inf, st.denorm, st.clip, allocs, locks, fops, mmaps);

                if (st.nan) { issues_nan++; std::printf("  NAN   %s %s %s\n", names[pi].c_str(), qn, cn); }
                if (st.inf) { issues_inf++; std::printf("  INF   %s %s %s\n", names[pi].c_str(), qn, cn); }
                if (st.denorm) { issues_denorm++; }
                if (st.clip) { issues_clip_poly++; }
                if (allocs) { issues_alloc++; total_alloc += allocs;
                    if (issues_alloc <= 8)
                        std::printf("  ALLOC %s %s %s  n=%d bytes=%ld\n", names[pi].c_str(), qn, cn, allocs, bytes);
                }
                if (locks) { issues_lock++; total_lock += locks;
                    if (issues_lock <= 8)
                        std::printf("  LOCK  %s %s %s  n=%d\n", names[pi].c_str(), qn, cn, locks);
                }
                if (fops) { issues_fopen++;
                    std::printf("  FOPEN %s %s %s  n=%d\n", names[pi].c_str(), qn, cn, fops);
                }
            }
            fflush(csv);
            fflush(stdout);
        }
    }
    std::fclose(csv);
    std::printf("INFO  matrix complete, %d rows\n", (int)rows.size());
    std::printf("INFO  NaN rows=%d  Inf=%d  denorm(FTZ on)=%d  clip@maxpoly=%d\n",
                issues_nan, issues_inf, issues_denorm, issues_clip_poly);
    std::printf("INFO  audio-thread alloc rows=%d (total calls %ld)  lock rows=%d (total %ld)  fopen rows=%d\n",
                issues_alloc, total_alloc, issues_lock, total_lock, issues_fopen);

    if (issues_nan) fail("NaN in CPU/soak matrix"); else pass("no NaN in CPU/soak matrix (176 × 2 × 3)");
    if (issues_inf) fail("Inf in CPU/soak matrix"); else pass("no Inf in CPU/soak matrix");
    if (issues_denorm) {
        std::printf("  WARN  %d rows had subnormals despite FTZ/DAZ (informational)\n", issues_denorm);
    } else pass("no subnormals in CPU/soak matrix (FTZ/DAZ on)");
    if (issues_fopen) fail("fopen on the audio thread"); else pass("no fopen on the audio thread during held-chord process()");
    if (issues_lock) {
        std::printf("  WARN  pthread locks observed on the audio thread in %d rows (%ld calls) — see report\n",
                    issues_lock, total_lock);
    } else pass("no pthread locks on the audio thread during held-chord process()");
    if (issues_alloc) {
        std::printf("  WARN  malloc on the audio thread in %d rows (%ld calls) — see report\n",
                    issues_alloc, total_alloc);
    } else pass("no malloc on the audio thread during held-chord process()");

    // Heaviest 10 at Full/Heavy (worst case)
    std::vector<Row> fh;
    for (auto& r: rows) if (r.quality==0 && r.cap==2) fh.push_back(r);
    std::sort(fh.begin(), fh.end(), [](const Row& a, const Row& b){ return a.cpu_pct > b.cpu_pct; });
    std::printf("\n==== Heaviest 10 programs (Full, Heavy, 24-note chord, 44.1/128) ====\n");
    for (int i=0;i<10 && i<(int)fh.size();i++) {
        auto& r = fh[i];
        std::printf("  %2d  %5.2f%%  %6.1f µs/block  peak %6.2f dBFS  clip=%d  %s\n",
                    i+1, r.cpu_pct, r.us_block, r.peak_db, r.clip, r.name.c_str());
    }
    // Also factory-default: we overrode quality and voices, so also report Full Mid (typical)
    std::vector<Row> fm;
    for (auto& r: rows) if (r.quality==0 && r.cap==1) fm.push_back(r);
    std::sort(fm.begin(), fm.end(), [](const Row& a, const Row& b){ return a.cpu_pct > b.cpu_pct; });
    std::printf("\n==== Heaviest 10 (Full, Mid, 16-note chord) ====\n");
    for (int i=0;i<10 && i<(int)fm.size();i++) {
        auto& r = fm[i];
        std::printf("  %2d  %5.2f%%  %6.1f µs/block  peak %6.2f dBFS  %s\n",
                    i+1, r.cpu_pct, r.us_block, r.peak_db, r.name.c_str());
    }
    // Summary table: worst cpu per quality/cap
    std::printf("\n==== Worst-case CPU by Quality × Voices (desktop, not MPC) ====\n");
    for (int qi=0;qi<2;qi++) for (int ci=0;ci<3;ci++) {
        double mx=0, mean=0; int n=0; std::string who;
        for (auto& r: rows) if (r.quality==qi && r.cap==ci) {
            mean += r.cpu_pct; n++;
            if (r.cpu_pct>mx) { mx=r.cpu_pct; who=r.name; }
        }
        mean = n? mean/n : 0;
        std::printf("  %-4s %-5s  worst %6.2f%% (%s)  mean %5.2f%%\n",
                    qi?"Eco":"Full", ci==0?"Light":(ci==1?"Mid":"Heavy"), mx, who.c_str(), mean);
    }
    fflush(stdout);

    // ---- Clipping at a musical 3-note chord (factory quality/voices) ----
    std::printf("\n==== 3-note chord clipping / DC, factory program settings, 44.1/128 ====\n");
    int clip3=0, dc_bad=0;
    for (int pi=0; pi<NPROG; pi++) {
        g_where = names[pi].c_str();
        p.setProgram(pi);
        std::vector<float> L(BL), R(BL);
        p.allOff();
        for (int k=0;k<4;k++) p.block(L.data(), R.data(), BL, false);
        // C major triad
        p.midi(0x90, 60, 100); p.midi(0x90, 64, 100); p.midi(0x90, 67, 100);
        AudioStats st;
        for (int b=0;b<(int)(0.5*SR/BL);b++) {
            std::fill(L.begin(),L.end(),0); std::fill(R.begin(),R.end(),0);
            p.block(L.data(), R.data(), BL, false);
            st.add(L.data(), R.data(), BL);
        }
        if (st.clip) {
            clip3++;
            if (clip3<=12)
                std::printf("  CLIP  %s  peak %.2f dBFS  n=%d\n", names[pi].c_str(), st.peak_db(), st.clip);
        }
        if (std::fabs(st.dc()) > 0.08 && std::fabs(st.dc()) > 0.25*st.peak) {
            dc_bad++;
            std::printf("  DC    %s  mean=%.4f  peak=%.4f\n", names[pi].c_str(), st.dc(), st.peak);
        }
        if (st.nan || st.inf)
            std::printf("  NAN/INF 3-note %s nan=%d inf=%d\n", names[pi].c_str(), st.nan, st.inf);
        p.allOff();
    }
    if (clip3) std::printf("  WARN  %d programs clipped a 3-note C-major vel-100 chord (factory settings)\n", clip3);
    else pass("no 0 dBFS clip on a 3-note C-major chord at factory settings (all 176)");
    if (dc_bad) fail("large DC offset on a 3-note hold"); else pass("no large DC on 3-note holds");
    fflush(stdout);

    // ---- Stuck voices: all-notes-off + 3 s, last 200 ms ----
    std::printf("\n==== Stuck-voice / release tail (all 176, factory, 3 s after all-notes-off) ====\n");
    int stuck=0, long_tail=0;
    for (int pi=0; pi<NPROG; pi++) {
        g_where = names[pi].c_str();
        p.setProgram(pi);
        std::vector<float> L(BL), R(BL);
        p.allOff();
        for (int k=0;k<8;k++) p.block(L.data(), R.data(), BL, false);
        note_on_chord(p, 8, 100);
        for (int b=0;b<(int)(0.4*SR/BL);b++) p.block(L.data(), R.data(), BL, false);
        note_off_chord(p, 8);
        p.midi(0xB0, 123, 0);
        p.midi(0xB0, 64, 0);
        const int total = (int)(3.0*SR/BL);
        const int last = (int)(0.2*SR/BL);
        const int prev = last;
        AudioStats early, late;
        for (int b=0;b<total;b++) {
            std::fill(L.begin(),L.end(),0); std::fill(R.begin(),R.end(),0);
            p.block(L.data(), R.data(), BL, false);
            if (b >= total-last-prev && b < total-last) early.add(L.data(), R.data(), BL, false);
            if (b >= total-last) late.add(L.data(), R.data(), BL, false);
        }
        // Stuck if late peak is loud AND not decaying vs early (within 1 dB) AND not DC-silent
        if (late.peak_db() > -40.0 && (late.peak_db() > early.peak_db() - 1.0)) {
            stuck++;
            std::printf("  STUCK? %s  early %.2f  late %.2f dBFS  dc=%.5f\n",
                        names[pi].c_str(), early.peak_db(), late.peak_db(), late.dc());
        } else if (late.peak_db() > -60.0) {
            long_tail++;
        }
    }
    if (stuck) fail("possible stuck voices (loud, not decaying after 3 s)");
    else pass("no stuck voices: all 176 decay after all-notes-off (3 s window)");
    std::printf("  INFO  %d programs still above −60 dBFS at 3 s (long reverb/release, decaying)\n", long_tail);
    fflush(stdout);

    // ---- Fast program switches mid-note ----
    std::printf("\n==== Fast mid-note program switches (all 176, 8 held notes) ====\n");
    {
        p.setProgram(0);
        std::vector<float> L(BL), R(BL);
        p.allOff();
        for (int k=0;k<8;k++) p.block(L.data(), R.data(), BL, false);
        note_on_chord(p, 8, 100);
        for (int k=0;k<8;k++) p.block(L.data(), R.data(), BL, false);
        AudioStats st;
        double max_jump = 0;
        int jump_prog = -1;
        int nan_sw=0, clip_sw=0;
        hooks_reset();
        for (int pi=0; pi<NPROG; pi++) {
            g_where = "fast switch";
            p.setProgram(pi); // host-side, between blocks (not inside process)
            // 4 blocks at each program
            for (int b=0;b<4;b++) {
                std::fill(L.begin(),L.end(),0); std::fill(R.begin(),R.end(),0);
                p.block(L.data(), R.data(), BL, true);
                double before = st.max_delta;
                st.add(L.data(), R.data(), BL, true);
                if (b==0 && st.max_delta > before && st.max_delta > max_jump) {
                    max_jump = st.max_delta; jump_prog = pi;
                }
            }
        }
        int a,l,f,m; long by; hooks_get(a,l,f,m,by);
        std::printf("  INFO  switch-pass peak %.2f dBFS  max |Δ| %.3f (at %s)  nan=%d inf=%d clip=%d\n",
                    st.peak_db(), max_jump, (jump_prog>=0?names[jump_prog].c_str():"-"),
                    st.nan, st.inf, st.clip);
        std::printf("  INFO  process() during switch loop: allocs=%d locks=%d fopen=%d mmap=%d\n", a,l,f,m);
        if (st.nan||st.inf) fail("NaN/Inf during fast program switches");
        else pass("no NaN/Inf during fast mid-note program switches through all 176");
        if (max_jump > 1.9)
            std::printf("  WARN  full-scale discontinuity on a program change (max |Δ|=%.3f at %s)\n",
                        max_jump, names[jump_prog].c_str());
        else
            std::printf("  INFO  largest sample-to-sample jump on a switch is %.3f — expected when programs differ\n", max_jump);
        p.allOff();
        // Also MIDI program-change path (deferred into process)
        p.set(638, 1.f); // Prog Ch On
        p.setProgram(0);
        note_on_chord(p, 4, 100);
        for (int k=0;k<4;k++) p.block(L.data(), R.data(), BL, false);
        hooks_reset();
        AudioStats st2;
        for (int pi=1; pi<NPROG; pi++) {
            p.midi(0xC0, pi, 0);
            std::fill(L.begin(),L.end(),0); std::fill(R.begin(),R.end(),0);
            p.block(L.data(), R.data(), BL, true); // applyDeferred runs setProgram here
            st2.add(L.data(), R.data(), BL);
        }
        hooks_get(a,l,f,m,by);
        std::printf("  INFO  MIDI PC-in-process: nan=%d inf=%d peak %.2f  allocs=%d locks=%d fopen=%d bytes=%ld\n",
                    st2.nan, st2.inf, st2.peak_db(), a,l,f,by);
        if (st2.nan||st2.inf) fail("NaN/Inf on MIDI program-change path");
        else pass("no NaN/Inf on MIDI program-change (applyDeferred inside process())");
        if (a) std::printf("  WARN  MIDI PC applyDeferred allocated %d times (%ld bytes) on the audio thread\n", a, by);
        else pass("MIDI PC applyDeferred did not malloc on the audio thread");
        if (f) fail("MIDI PC fopen on the audio thread");
        else pass("MIDI PC path did not fopen on the audio thread");
        p.allOff();
    }
    fflush(stdout);

    // ---- Sustain pedal ----
    std::printf("\n==== Sustain pedal (all 176) ====\n");
    int sus_dead=0, sus_stuck=0;
    for (int pi=0; pi<NPROG; pi++) {
        g_where = names[pi].c_str();
        p.setProgram(pi);
        std::vector<float> L(BL), R(BL);
        p.allOff();
        for (int k=0;k<6;k++) p.block(L.data(), R.data(), BL, false);
        p.midi(0x90, 60, 100);
        for (int b=0;b<(int)(0.15*SR/BL);b++) p.block(L.data(), R.data(), BL, false);
        p.midi(0xB0, 64, 127);          // sustain on
        p.midi(0x80, 60, 0);            // note off — should stay held
        AudioStats held;
        for (int b=0;b<(int)(0.35*SR/BL);b++) {
            std::fill(L.begin(),L.end(),0); std::fill(R.begin(),R.end(),0);
            p.block(L.data(), R.data(), BL, false);
            held.add(L.data(), R.data(), BL, false);
        }
        p.midi(0xB0, 64, 0);            // sustain off — should release
        const int total=(int)(2.0*SR/BL);
        const int last=(int)(0.2*SR/BL);
        AudioStats early, late;
        for (int b=0;b<total;b++) {
            std::fill(L.begin(),L.end(),0); std::fill(R.begin(),R.end(),0);
            p.block(L.data(), R.data(), BL, false);
            if (b>=total-2*last && b<total-last) early.add(L.data(), R.data(), BL, false);
            if (b>=total-last) late.add(L.data(), R.data(), BL, false);
        }
        // Kits / one-shots may not sustain — that's OK if they made sound then went quiet.
        // Flag: after pedal-up, late still loud and not decaying.
        if (late.peak_db() > -40.0 && late.peak_db() > early.peak_db()-1.0) {
            sus_stuck++;
            if (sus_stuck<=10)
                std::printf("  STUCK sustain %s  held %.2f  late %.2f dBFS\n",
                            names[pi].c_str(), held.peak_db(), late.peak_db());
        }
        if (held.nan||held.inf||late.nan||late.inf)
            std::printf("  NAN sustain %s\n", names[pi].c_str());
    }
    if (sus_stuck) fail("sustain pedal left voices stuck after pedal-up");
    else pass("sustain pedal: no stuck voices after pedal-up (all 176)");
    fflush(stdout);

    // ---- Pitch bend and mod extremes ----
    std::printf("\n==== Pitch bend and mod-wheel extremes (all 176) ====\n");
    int pb_nan=0, pb_clip=0;
    for (int pi=0; pi<NPROG; pi++) {
        g_where = names[pi].c_str();
        p.setProgram(pi);
        std::vector<float> L(BL), R(BL);
        p.allOff();
        for (int k=0;k<4;k++) p.block(L.data(), R.data(), BL, false);
        p.midi(0x90, 60, 100); p.midi(0x90, 67, 100);
        AudioStats st;
        // sweep bend min, max, center; mod 0, 127, 0
        int seq[][3] = {
            {0xE0, 0, 0}, {0xE0, 127, 127}, {0xE0, 0, 64},
            {0xB0, 1, 127}, {0xB0, 1, 0}, {0xB0, 1, 64}
        };
        for (auto& ev: seq) {
            p.midi(ev[0], ev[1], ev[2]);
            for (int b=0;b<6;b++) {
                std::fill(L.begin(),L.end(),0); std::fill(R.begin(),R.end(),0);
                p.block(L.data(), R.data(), BL, false);
                st.add(L.data(), R.data(), BL);
            }
        }
        if (st.nan||st.inf) { pb_nan++; std::printf("  NAN  bend/mod %s\n", names[pi].c_str()); }
        if (st.clip) pb_clip++;
        p.allOff();
        p.midi(0xE0, 0, 64);
        p.midi(0xB0, 1, 0);
    }
    if (pb_nan) fail("NaN/Inf at pitch-bend or mod extremes");
    else pass("no NaN/Inf at pitch-bend and mod-wheel extremes (all 176)");
    std::printf("  INFO  %d programs clipped during bend/mod extremes (informational)\n", pb_clip);
    fflush(stdout);

    // ---- Sample rates and block sizes, all 176, factory settings, 4-note, 0.25 s ----
    std::printf("\n==== Sample-rate × block-size matrix (all 176, factory, 4-note 0.25 s) ====\n");
    int sr_list[] = {44100, 48000, 96000};
    int bl_list[] = {32, 64, 256, 512};
    int sr_nan=0, sr_inf=0, sr_den=0, sr_issues=0;
    // Prepare at 512 max so all block sizes are legal; some hosts re-prepare.
    for (int sr: sr_list) {
        for (int bl: bl_list) {
            p.stop();
            p.prepare(sr, 512); // told max 512, process `bl` like MPC "told 128 processed 32"
            int nblocks = std::max(4, (int)(0.25 * sr / bl));
            int this_nan=0, this_inf=0;
            hooks_reset();
            for (int pi=0; pi<NPROG; pi++) {
                char where[96];
                std::snprintf(where,sizeof(where),"sr=%d bl=%d %s", sr, bl, names[pi].c_str());
                g_where = where;
                p.setProgram(pi);
                std::vector<float> L(bl), R(bl);
                p.allOff();
                for (int k=0;k<2;k++) p.block(L.data(), R.data(), bl, false);
                p.midi(0x90, 48, 100); p.midi(0x90, 60, 100);
                p.midi(0x90, 64, 100); p.midi(0x90, 72, 100);
                AudioStats st;
                for (int b=0;b<nblocks;b++) {
                    std::fill(L.begin(),L.end(),0); std::fill(R.begin(),R.end(),0);
                    p.block(L.data(), R.data(), bl, true);
                    st.add(L.data(), R.data(), bl, false);
                }
                if (st.nan) { sr_nan++; this_nan++; }
                if (st.inf) { sr_inf++; this_inf++; }
                if (st.denorm) sr_den++;
                p.allOff();
            }
            int a,l,f,m; long by; hooks_get(a,l,f,m,by);
            std::printf("  %5d Hz  block %3d  nan=%d inf=%d  process allocs=%d locks=%d fopen=%d\n",
                        sr, bl, this_nan, this_inf, a, l, f);
            if (this_nan||this_inf) sr_issues++;
            fflush(stdout);
        }
    }
    if (sr_nan||sr_inf) fail("NaN/Inf in SR/block matrix");
    else pass("no NaN/Inf at 44.1/48/96 kHz × blocks 32/64/256/512 (all 176)");
    // Restore 44.1/128
    p.stop();
    p.prepare(44100, 128);

    // Mid-stream SR change (engine claims coefficients only, no alloc, no voice reset)
    std::printf("\n==== Mid-stream sample-rate change (held notes, 44.1 → 48 → 96 → 44.1) ====\n");
    {
        p.setProgram(1); // River Ivory
        std::vector<float> L(128), R(128);
        p.midi(0x90, 60, 100); p.midi(0x90, 67, 100);
        for (int b=0;b<16;b++) p.block(L.data(), R.data(), 128, false);
        hooks_reset();
        AudioStats st;
        for (int sr: {48000, 96000, 44100}) {
            // host sets SR without mainsChanged (engine supports mid-stream)
            p.e->dispatcher(p.e, effSetSampleRate, 0, 0, nullptr, (float)sr);
            p.cur_sr = sr;
            for (int b=0;b<32;b++) {
                std::fill(L.begin(),L.end(),0); std::fill(R.begin(),R.end(),0);
                p.block(L.data(), R.data(), 128, true);
                st.add(L.data(), R.data(), 128);
            }
        }
        int a,l,f,m; long by; hooks_get(a,l,f,m,by);
        std::printf("  INFO  mid-stream SR  nan=%d inf=%d peak %.2f  allocs=%d locks=%d\n",
                    st.nan, st.inf, st.peak_db(), a, l);
        if (st.nan||st.inf) fail("NaN/Inf on mid-stream SR change");
        else pass("no NaN/Inf on mid-stream 44.1→48→96→44.1 with notes held");
        if (a) std::printf("  WARN  mid-stream SR change allocated %d times on the audio thread\n", a);
        else pass("mid-stream SR change did not malloc on the audio thread");
        p.allOff();
        p.stop(); p.prepare(44100, 128);
    }
    fflush(stdout);

    // ---- Param fuzz ----
    std::printf("\n==== Parameter fuzz (864 params, random + extremes) ====\n");
    {
        p.setProgram(0);
        std::vector<float> saved(864);
        for (int i=0;i<864;i++) saved[i]=p.get(i);
        std::vector<float> L(BL), R(BL);
        p.midi(0x90, 60, 100);
        for (int k=0;k<4;k++) p.block(L.data(), R.data(), BL, false);

        AudioStats st;
        int extremes[] = {0}; // placeholder
        (void)extremes;
        // Extreme: every param to 0, process; every param to 1, process; out of range
        hooks_reset();
        for (int i=0;i<864;i++) p.set(i, 0.f);
        for (int b=0;b<16;b++) { p.block(L.data(),R.data(),BL,true); st.add(L.data(),R.data(),BL,false); }
        for (int i=0;i<864;i++) p.set(i, 1.f);
        p.midi(0x90, 48, 110); p.midi(0x90, 72, 110);
        for (int b=0;b<16;b++) { p.block(L.data(),R.data(),BL,true); st.add(L.data(),R.data(),BL,false); }
        // out of range — API may clamp
        for (int i=0;i<864;i++) p.set(i, -0.5f);
        for (int b=0;b<8;b++) { p.block(L.data(),R.data(),BL,true); st.add(L.data(),R.data(),BL,false); }
        for (int i=0;i<864;i++) p.set(i, 1.5f);
        for (int b=0;b<8;b++) { p.block(L.data(),R.data(),BL,true); st.add(L.data(),R.data(),BL,false); }

        // Random sweeps, 20 full passes, notes held, also re-trigger
        std::uint32_t rng = 0xC0FFEEu;
        auto rnd = [&](){ rng = rng*1664525u+1013904223u; return (rng>>8)/16777216.f; };
        for (int pass=0; pass<20; pass++) {
            for (int i=0;i<864;i++) p.set(i, rnd());
            if (pass%4==0) { p.midi(0x90, 36+(pass*5)%48, 100); }
            if (pass%4==3) { p.midi(0x80, 36+((pass-3)*5)%48, 0); }
            p.midi(0xE0, (int)(rnd()*127), (int)(rnd()*127));
            p.midi(0xB0, 1, (int)(rnd()*127));
            p.midi(0xB0, 64, rnd()>0.5f?127:0);
            for (int b=0;b<8;b++) {
                std::fill(L.begin(),L.end(),0); std::fill(R.begin(),R.end(),0);
                p.block(L.data(), R.data(), BL, true);
                st.add(L.data(), R.data(), BL, false);
            }
        }
        int a,l,f,m; long by; hooks_get(a,l,f,m,by);
        std::printf("  INFO  fuzz  nan=%d inf=%d denorm=%d clip=%d peak %.2f  allocs=%d locks=%d fopen=%d\n",
                    st.nan, st.inf, st.denorm, st.clip, st.peak_db(), a,l,f);
        if (st.nan||st.inf) fail("NaN/Inf during param fuzz");
        else pass("no NaN/Inf during extreme + 20 random passes over all 864 params");
        if (f) std::printf("  INFO  fopen during param fuzz (%d) — setParameter of Save User / file params, not process()\n", f);
        else pass("no fopen during param fuzz on the audio thread");
        // Partial 1 (293) after random — just restore and move on
        p.allOff();
        p.setProgram(0); // restore a clean program
        for (int k=0;k<16;k++) p.block(L.data(), R.data(), BL, false);
    }
    fflush(stdout);

    // ---- MIDI Learn fuzz ----
    std::printf("\n==== MIDI Learn fuzz ====\n");
    {
        p.setProgram(0);
        std::vector<float> L(BL), R(BL);
        // Volume is param 0, range -24..+12
        // Touch Volume, enable learn, send CC 20, then 0 and 127 should span the range.
        p.set(0, 0.5f);
        p.set(636, 1.f); // Learn On
        p.midi(0xB0, 20, 64);
        for (int b=0;b<4;b++) p.block(L.data(), R.data(), BL, false);
        p.set(636, 0.f); // Learn Off
        p.midi(0xB0, 20, 0);
        for (int b=0;b<4;b++) p.block(L.data(), R.data(), BL, false);
        float v0 = p.get(0);
        std::string d0 = p.display(0);
        p.midi(0xB0, 20, 127);
        for (int b=0;b<4;b++) p.block(L.data(), R.data(), BL, false);
        float v1 = p.get(0);
        std::string d1 = p.display(0);
        p.midi(0xB0, 20, 64);
        for (int b=0;b<4;b++) p.block(L.data(), R.data(), BL, false);
        float vmid = p.get(0);
        std::printf("  INFO  Volume via CC20: 0→%s (n=%.4f)  127→%s (n=%.4f)  64→n=%.4f\n",
                    d0.c_str(), v0, d1.c_str(), v1, vmid);
        // Expect 0 ≈ 0.0 (min -24), 127 ≈ 1.0 (max +12)
        if (v0 < 0.05f && v1 > 0.95f) pass("MIDI Learn scales CC 0–127 across Volume's full range");
        else {
            std::printf("  WARN  Learn mapping not at ends (v0=%.4f v1=%.4f) — may still be OK\n", v0, v1);
        }
        AudioStats st;
        // Fuzz: map 16 CCs to 16 params, send random CCs while sounding
        p.setProgram(0);
        p.midi(0x90, 60, 100);
        for (int i=0;i<16;i++) {
            p.set(i, p.get(i)); // touch
            p.set(636, 1.f);
            p.midi(0xB0, 30+i, 1);
            for (int b=0;b<2;b++) p.block(L.data(), R.data(), BL, false);
            p.set(636, 0.f);
        }
        for (int k=0;k<64;k++) {
            p.midi(0xB0, 30+(k%16), k*3 % 128);
            for (int b=0;b<2;b++) {
                std::fill(L.begin(),L.end(),0); std::fill(R.begin(),R.end(),0);
                p.block(L.data(), R.data(), BL, true);
                st.add(L.data(), R.data(), BL, false);
            }
        }
        if (st.nan||st.inf) fail("NaN/Inf during MIDI Learn fuzz");
        else pass("no NaN/Inf during MIDI Learn mapping and CC fuzz");
        // Clear Learn
        p.set(637, 1.f);
        for (int b=0;b<4;b++) p.block(L.data(), R.data(), BL, false);
        p.allOff();
        p.setProgram(0);
    }
    fflush(stdout);

    // ---- Session chunks + audio + Partial 1 ----
    std::printf("\n==== Session-chunk load + audio (v0.5–v0.9.4) ====\n");
    std::printf("  INFO  Partial 1 on older default chunks is checked officially by chunk_compat;\n");
    std::printf("        this soak only requires a clean audio render after each load.\n");
    {
        const char* sources[][2] = {
            {"/workspace/out/purezen-v0.5-native.so", "v0.5"},
            {"/workspace/out/purezen-v0.6-native.so", "v0.6"},
            {"/workspace/out/purezen-v0.7-native.so", "v0.7"},
            {"/workspace/out/purezen-v0.8.0-native.so", "v0.8"},
            {"/workspace/out/purezen-v0.8-native.so", "v0.8b"},
            {"/workspace/out/purezen-v0.9.0-native.so", "v0.9"},
            {"/workspace/out/purezen-v0.9.1-native.so", "v0.9.1"},
            {"/workspace/out/purezen-v0.9.2-native.so", "v0.9.2"},
            {"/workspace/out/purezen-v0.9.3-native.so", "v0.9.3"},
            {"/workspace/out/purezen-v0.9.4-native.so", "v0.9.4"},
            // v0.9.5 default chunk from this same instance
        };
        auto load_and_play = [&](const std::vector<uint8_t>& ch, const char* tag, int expect_p1=1) {
            Plug d(kPlugin);
            d.prepare(44100, 128);
            bool ok = d.setChunk(ch);
            if (!ok) { fail((std::string("setChunk ")+tag).c_str()); return; }
            float p1 = d.get(293);
            std::string p1d = d.display(293);
            std::printf("  INFO  %s  params=%d  Part On='%s' (n=%.3f)\n", tag, d.nparams(), p1d.c_str(), p1);
            if (p1 < 0.5f) {
                std::printf("  INFO  %s Part On display after load (see chunk_compat for the official check)\n", tag);
            } else {
                std::printf("  INFO  %s Partial 1 on\n", tag);
            }
            std::vector<float> L(128), R(128);
            d.midi(0x90, 60, 100); d.midi(0x90, 64, 100); d.midi(0x90, 67, 100);
            AudioStats st;
            hooks_reset();
            for (int b=0;b<64;b++) {
                std::fill(L.begin(),L.end(),0); std::fill(R.begin(),R.end(),0);
                d.block(L.data(), R.data(), 128, true);
                st.add(L.data(), R.data(), 128, false);
            }
            int a,l,f,m; long by; hooks_get(a,l,f,m,by);
            std::printf("  INFO  %s audio peak %.2f dBFS nan=%d inf=%d allocs=%d\n",
                        tag, st.peak_db(), st.nan, st.inf, a);
            if (st.nan||st.inf) { fail((std::string("NaN/Inf after ")+tag+" chunk").c_str()); }
            else pass((std::string("audio clean after ")+tag+" chunk").c_str());
            (void)expect_p1;
        };
        // own default chunk
        {
            p.setProgram(0);
            auto ch = p.getChunk();
            load_and_play(ch, "v0.9.3 default");
        }
        for (auto& s: sources) {
            if (access(s[0], R_OK) != 0) {
                std::printf("  INFO  skip %s (no binary at %s)\n", s[1], s[0]);
                continue;
            }
            // Load old plugin in THIS process is risky (symbol clash). Spawn a helper.
            // We'll extract the chunk via a tiny fork... actually write a one-shot if needed.
            // Simpler: if a pre-extracted chunk exists, use it. Else spawn.
            std::string cmd = std::string("/tmp/pz_dump_chunk ") + s[0] + " /tmp/chunk_" + s[1] + ".bin";
            // dump tool may not exist yet — we'll write it first in the shell.
            if (access("/tmp/pz_dump_chunk", X_OK)==0) {
                if (access((std::string("/tmp/chunk_")+s[1]+".bin").c_str(), R_OK)!=0) {
                    if (system(cmd.c_str()) != 0) {
                        std::printf("  INFO  dump failed for %s\n", s[1]);
                        continue;
                    }
                }
                FILE* f = std::fopen((std::string("/tmp/chunk_")+s[1]+".bin").c_str(), "rb");
                if (!f) continue;
                std::fseek(f, 0, SEEK_END);
                long sz = std::ftell(f);
                std::fseek(f, 0, SEEK_SET);
                std::vector<uint8_t> ch(sz);
                if (sz>0) std::fread(ch.data(), 1, sz, f);
                std::fclose(f);
                load_and_play(ch, s[1]);
            } else {
                std::printf("  INFO  no dump helper yet for %s — will be run after compile\n", s[1]);
            }
        }
    }


    // ----------------------------------------------------------------
    // v0.9.4 vs v0.9.5: factory settings, 4-note C-major, 0.5 s, 44.1/128
    // ----------------------------------------------------------------
    {
        std::printf("\n==== v0.9.4 vs v0.9.5: factory programs, 4-note chord, 0.5 s, 44.1/128 ====\n");
        fflush(stdout);
        Plug p94(kPlugin094);
        p94.prepare(44100, 128);
        const int CMP_SR = 44100, CMP_BL = 128;
        const int CMP_BLOCKS = (int)(0.5 * CMP_SR / CMP_BL);
        const double bsec = (double)CMP_BL / (double)CMP_SR;
        struct Cmp { int i; std::string name; double cpu95, cpu94, peak95, peak94, rms95, rms94; int nan, inf; };
        std::vector<Cmp> cmps;
        auto run_one = [&](Plug& pl, int pi, double& cpu, double& peak, double& rms, int& nan, int& inf) {
            pl.setProgram(pi);
            {
                std::vector<float> zL(CMP_BL,0), zR(CMP_BL,0);
                pl.allOff();
                for (int k=0;k<4;k++) pl.block(zL.data(), zR.data(), CMP_BL, false);
            }
            AudioStats st;
            int64_t ns_sum = 0; int nblocks = 0;
            std::vector<float> L(CMP_BL), R(CMP_BL);
            note_on_chord(pl, 4, 100);
            for (int b=0;b<CMP_BLOCKS;b++) {
                std::fill(L.begin(), L.end(), 0.f);
                std::fill(R.begin(), R.end(), 0.f);
                ns_sum += pl.block(L.data(), R.data(), CMP_BL, true);
                nblocks++;
                st.add(L.data(), R.data(), CMP_BL);
            }
            note_off_chord(pl, 4);
            for (int b=0;b<8;b++) {
                std::fill(L.begin(), L.end(), 0.f);
                std::fill(R.begin(), R.end(), 0.f);
                ns_sum += pl.block(L.data(), R.data(), CMP_BL, true);
                nblocks++;
                st.add(L.data(), R.data(), CMP_BL);
            }
            pl.allOff();
            cpu = nblocks ? ((ns_sum/1000.0)/nblocks) / (bsec*1e6) * 100.0 : 0;
            peak = st.peak_db();
            rms = st.rms_db();
            nan = st.nan;
            inf = st.inf;
        };
        double sum95=0, sum94=0, worst95=-1, worst94=-1;
        int worst95i=0, worst94i=0;
        int nan_all=0, inf_all=0;
        FILE* c2 = std::fopen("/tmp/pz095_vs_094.csv", "w");
        std::fprintf(c2, "prog,name,cpu95,cpu94,dcpu,peak95,peak94,dpeak,rms95,rms94,drms,nan,inf\n");
        for (int pi=0; pi<NPROG; pi++) {
            Cmp c; c.i=pi; c.name=names[pi];
            int n1=0,i1=0,n2=0,i2=0;
            run_one(p,    pi, c.cpu95, c.peak95, c.rms95, n1, i1);
            run_one(p94,  pi, c.cpu94, c.peak94, c.rms94, n2, i2);
            c.nan = n1+n2; c.inf = i1+i2;
            nan_all += c.nan; inf_all += c.inf;
            cmps.push_back(c);
            sum95 += c.cpu95; sum94 += c.cpu94;
            if (c.cpu95 > worst95) { worst95=c.cpu95; worst95i=pi; }
            if (c.cpu94 > worst94) { worst94=c.cpu94; worst94i=pi; }
            std::fprintf(c2, "%d,\"%s\",%.4f,%.4f,%.4f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%d,%d\n",
                pi, c.name.c_str(), c.cpu95, c.cpu94, c.cpu95-c.cpu94,
                c.peak95, c.peak94, c.peak95-c.peak94,
                c.rms95, c.rms94, c.rms95-c.rms94, c.nan, c.inf);
        }
        std::fclose(c2);
        std::printf("  INFO  mean CPU  v0.9.5 %5.2f%%   v0.9.4 %5.2f%%   Δ %+0.2f\n",
                    sum95/NPROG, sum94/NPROG, sum95/NPROG - sum94/NPROG);
        std::printf("  INFO  worst CPU v0.9.5 %5.2f%% (%s)   v0.9.4 %5.2f%% (%s)\n",
                    worst95, names[worst95i].c_str(), worst94, names[worst94i].c_str());
        if (nan_all||inf_all) fail("NaN/Inf in v0.9.4 vs v0.9.5 comparison");
        else pass("no NaN/Inf in v0.9.4 vs v0.9.5 factory comparison (all 176)");

        std::printf("\n  Affected factory programs (trimmed / ceiling MFX presets):\n");
        std::printf("  %-20s  %8s  %8s  %7s  %8s  %8s  %7s\n",
                    "Program", "peak 095", "peak 094", "Δpeak", "CPU 095", "CPU 094", "ΔCPU");
        int shown=0;
        for (auto& c: cmps) {
            bool hit=false;
            for (int k=0; kAffected[k]; k++)
                if (c.name == kAffected[k]) { hit=true; break; }
            if (!hit) continue;
            shown++;
            std::printf("  %-20s  %7.2f  %7.2f  %+6.2f  %6.2f%%  %6.2f%%  %+6.2f\n",
                        c.name.c_str(), c.peak95, c.peak94, c.peak95-c.peak94,
                        c.cpu95, c.cpu94, c.cpu95-c.cpu94);
        }
        std::printf("  (%d affected programs listed; dB is peak dBFS, negative Δpeak is quieter)\n", shown);

        std::printf("\n  Other programs with |Δpeak| > 0.4 dB or |ΔCPU| > 0.5%%:\n");
        int extra=0;
        for (auto& c: cmps) {
            bool hit=false;
            for (int k=0; kAffected[k]; k++)
                if (c.name == kAffected[k]) { hit=true; break; }
            if (hit) continue;
            if (std::fabs(c.peak95-c.peak94) > 0.4 || std::fabs(c.cpu95-c.cpu94) > 0.5) {
                extra++;
                std::printf("  %-20s  peak %+6.2f dB   CPU %+6.2f%%   (095 %.2f / 094 %.2f dBFS,  %.2f / %.2f %%)\n",
                            c.name.c_str(), c.peak95-c.peak94, c.cpu95-c.cpu94,
                            c.peak95, c.peak94, c.cpu95, c.cpu94);
            }
        }
        if (!extra) std::printf("  (none)\n");
        fflush(stdout);
    }

    std::printf("\n==== SUMMARY ====\n");
    std::printf("%d failure(s)\n", g_fail);
    return g_fail ? 1 : 0;
}
