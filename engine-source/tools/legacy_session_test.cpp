// Pure Zen v1.0.2: sessions saved before v1.0.0 (old, uncategorised
// program order) restore the right header program and, if the host
// re-sends its old program index, still play the saved program.
//
// Uses the shipped native builds in /workspace/out as the "old" side
// (the same 25 v0.9.9 chunks as the v1.0.0 review: every 7th program
// from 1), plus v0.9.5 (no saved index) and v0.9.7 (HDRU Load User
// tail). New side: argv[1] or PZ_NEW_SO, default build/native.
#include "mpc_vst2_abi.h"
#include <dlfcn.h>
#include <unistd.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <cmath>
#include <vector>
#include <string>
#include <array>

using MainFn = AEffect* (*)(audioMasterCallback);
static VstIntPtr master(AEffect*, VstInt32 op, VstInt32, VstIntPtr, void*, float) {
    return op == audioMasterVersion ? 2400 : 0;
}
static void (*hk_enter)() = nullptr, (*hk_leave)() = nullptr, (*hk_reset)() = nullptr;
static void (*hk_get)(int*, int*, int*, int*, long*) = nullptr;

struct Lib {
    void* h = nullptr; MainFn m = nullptr;
    explicit Lib(const char* path) {
        h = dlopen(path, RTLD_NOW | RTLD_LOCAL);
        if (!h) { std::fprintf(stderr, "dlopen %s: %s\n", path, dlerror()); std::exit(2); }
        m = (MainFn)dlsym(h, "VSTPluginMain");
        if (!m) { std::fprintf(stderr, "no VSTPluginMain in %s\n", path); std::exit(2); }
    }
};
struct Plug {
    AEffect* e = nullptr;
    explicit Plug(Lib& L) {
        e = L.m(master);
        e->dispatcher(e, effOpen, 0, 0, nullptr, 0);
        e->dispatcher(e, effSetSampleRate, 0, 0, nullptr, 44100.f);
        e->dispatcher(e, effSetBlockSize, 0, 128, nullptr, 0);
        e->dispatcher(e, effMainsChanged, 0, 1, nullptr, 0);
        e->dispatcher(e, effStartProcess, 0, 0, nullptr, 0);
    }
    ~Plug() {
        e->dispatcher(e, effStopProcess, 0, 0, nullptr, 0);
        e->dispatcher(e, effMainsChanged, 0, 0, nullptr, 0);
        e->dispatcher(e, effClose, 0, 0, nullptr, 0);
    }
    Plug(const Plug&) = delete;
    void setProgram(int i) { e->dispatcher(e, effSetProgram, 0, i, nullptr, 0); }
    int getProgram() { return (int)e->dispatcher(e, effGetProgram, 0, 0, nullptr, 0); }
    std::string progName(int i) { char b[64] = {0}; e->dispatcher(e, effGetProgramNameIndexed, i, 0, b, 0); return b; }
    std::string disp(int i) { char b[128] = {0}; e->dispatcher(e, effGetParamDisplay, i, 0, b, 0); return b; }
    void set(int i, float v) { e->setParameter(e, i, v); }
    std::vector<uint8_t> chunk() { void* p = nullptr; auto n = e->dispatcher(e, effGetChunk, 0, 0, &p, 0); return std::vector<uint8_t>((uint8_t*)p, (uint8_t*)p + n); }
    bool setChunk(const std::vector<uint8_t>& c) { return e->dispatcher(e, effSetChunk, 0, (VstIntPtr)c.size(), (void*)c.data(), 0) != 0; }
    void midi(std::vector<std::array<int,3>> evs) {
        std::vector<VstMidiEvent> ev(evs.size());
        struct Bag { VstInt32 n; VstIntPtr r; VstEvent* e[16]; } bag{};
        bag.n = (VstInt32)evs.size();
        for (size_t i = 0; i < evs.size(); i++) {
            ev[i].type = kVstMidiType; ev[i].byteSize = sizeof(VstMidiEvent); ev[i].deltaFrames = 0;
            ev[i].midiData[0] = (char)evs[i][0]; ev[i].midiData[1] = (char)evs[i][1]; ev[i].midiData[2] = (char)evs[i][2];
            bag.e[i] = (VstEvent*)&ev[i];
        }
        e->dispatcher(e, effProcessEvents, 0, 0, &bag, 0);
    }
    void proc(float* L, float* R, int n = 128) { float* o[2] = {L, R}; e->processReplacing(e, nullptr, o, n); }
    void run(int blocks) { std::vector<float> L(128), R(128); for (int i = 0; i < blocks; i++) proc(L.data(), R.data()); }
    std::vector<float> render() {
        std::vector<float> out, L(128), R(128);
        midi({{0xB0,123,0}}); run(4);
        midi({{0x90,48,100},{0x90,52,100},{0x90,55,100}});
        for (int i = 0; i < 200; i++) { proc(L.data(), R.data()); out.insert(out.end(), L.begin(), L.end()); out.insert(out.end(), R.begin(), R.end()); }
        midi({{0x80,48,0},{0x80,52,0},{0x80,55,0}});
        for (int i = 0; i < 60; i++) { proc(L.data(), R.data()); out.insert(out.end(), L.begin(), L.end()); out.insert(out.end(), R.begin(), R.end()); }
        return out;
    }
};
static double maxdiff(const std::vector<float>& a, const std::vector<float>& b) {
    if (a.size() != b.size()) return 1e9;
    double m = 0; for (size_t i = 0; i < a.size(); i++) m = std::max(m, (double)std::fabs(a[i] - b[i])); return m;
}
static int fails = 0, passes = 0;
static void chk(bool ok, const char* fmt, ...) {
    va_list ap; va_start(ap, fmt);
    std::printf(ok ? "  PASS  " : "  FAIL  "); std::vprintf(fmt, ap); std::printf("\n");
    va_end(ap); if (ok) passes++; else fails++;
}
static int indexOf(Plug& p, const std::string& nm) {
    for (int i = 0; i < p.e->numPrograms; i++) if (p.progName(i) == nm) return i;
    return -1;
}
// v1.1.3 removed four near-duplicate programs; old sessions on them show the kept twin.
static std::string canon(std::string n) {
    if (n == "Warm Landing") return "Low-Lamp Grand";
    if (n == "Square Fold") return "High Wire";
    if (n == "Spiccato Steps") return "Spiccato Porch";
    if (n == "Tine Velvet") return "Tine Room";
    return n;
}
static std::string num(int idx, int n) { char b[32]; std::snprintf(b, sizeof b, "%03d / %d", idx + 1, n); return b; }

int main(int argc, char** argv) {
    const char* newso = argc > 1 ? argv[1] : (std::getenv("PZ_NEW_SO") ? std::getenv("PZ_NEW_SO") : "build/native/pure-zen.so");
    if (!std::getenv("MPC_PLUGIN_FOLDER")) { std::fprintf(stderr, "set MPC_PLUGIN_FOLDER\n"); return 2; }
    hk_enter = (void(*)())dlsym(RTLD_DEFAULT, "soak_enter_audio");
    hk_leave = (void(*)())dlsym(RTLD_DEFAULT, "soak_leave_audio");
    hk_reset = (void(*)())dlsym(RTLD_DEFAULT, "soak_reset_counts");
    hk_get   = (void(*)(int*,int*,int*,int*,long*))dlsym(RTLD_DEFAULT, "soak_get_counts");
    std::printf("INFO new=%s hooks=%s\n", newso, hk_enter ? "active" : "absent");
    Lib Lold("/workspace/out/purezen-v0.9.9-native.so"), Lnew(newso);
    Lib L095("/workspace/out/purezen-v0.9.5-native.so"), L097("/workspace/out/purezen-v0.9.7-native.so");
    Plug probeOld(Lold), probeNew(Lnew);
    const int NP = probeNew.e->numPrograms;
    chk(probeNew.e->numParams == 869, "param count 869 (868 from v1.0.0 + v1.1.3 Sound): %d", probeNew.e->numParams);
    const int NPO = probeOld.e->numPrograms;
    chk(NPO == 176 && NP == 196, "program count old %d new %d (v1.1.0 appends 24, v1.1.3 drops 4 near-duplicates)", NPO, NP);

    // A) the review's 25 v0.9.9 session chunks
    int hdr_ok = 0, prog_ok = 0, menu_ok = 0, snd_ok = 0, replay_ok = 0, replay_hdr_ok = 0, tested = 0, moved = 0;
    long am = 0, al = 0, af = 0;
    for (int k = 1; k < NPO; k += 7) {
        std::string nm = canon(probeOld.progName(k));
        const int want = indexOf(probeNew, nm);
        if (want != k) moved++;
        std::vector<uint8_t> ch; std::vector<float> ref;
        { Plug A(Lold); A.setProgram(k); A.run(4); ch = A.chunk(); }
        { Plug R(Lold); R.setProgram(k); R.run(4); ref = R.render(); }
        Plug C(Lnew);
        C.setChunk(ch); C.run(4);
        const bool h = C.disp(864) == nm && C.disp(865) == num(want, NP);
        const bool g = C.getProgram() == want;
        const bool m = C.disp(866).find(nm) != std::string::npos;
        const double d = maxdiff(ref, C.render());
        hdr_ok += h; prog_ok += g; menu_ok += m; snd_ok += (d == 0);
        // host replays its saved (old-order) program index right after
        // (fresh instance, so no earlier tails are in play)
        Plug P(Lnew);
        P.setChunk(ch); P.run(2); P.setProgram(k);
        std::vector<float> bl(128), br(128);  // allocate before arming the hook
        if (hk_enter) { hk_reset(); hk_enter(); }
        for (int b = 0; b < 4; b++) P.proc(bl.data(), br.data());
        if (hk_enter) { hk_leave(); int mm, ll, ff, mp; long b; hk_get(&mm, &ll, &ff, &mp, &b); am += mm; al += ll; af += ff; }
        const bool rh = P.getProgram() == want && P.disp(864) == nm;
        const double d2 = maxdiff(ref, P.render());
        replay_ok += (d2 == 0); replay_hdr_ok += rh;
        if (!h || !g || !m || d != 0 || d2 != 0 || !rh || tested < 3)
            std::printf("  k=%3d '%s' -> want %d: hdr='%s' num='%s' prog=%d menu='%s' chunk-maxdiff=%.3g replay-maxdiff=%.3g replay-prog=%d\n",
                        k, nm.c_str(), want, C.disp(864).c_str(), C.disp(865).c_str(), C.getProgram(), C.disp(866).c_str(), d, d2, P.getProgram());
        tested++;
    }
    std::printf("INFO %d/%d tested sessions sit on a program index that moved in v1.0.0\n", moved, tested);
    chk(hdr_ok == tested, "v0.9.9 chunk: header name + number right (%d/%d)", hdr_ok, tested);
    chk(prog_ok == tested, "v0.9.9 chunk: host program index (effGetProgram) is the new index (%d/%d)", prog_ok, tested);
    chk(menu_ok == tested, "v0.9.9 chunk: Program menu (866) shows the saved program (%d/%d)", menu_ok, tested);
    chk(snd_ok == tested, "v0.9.9 chunk: sound bit-identical to v0.9.9 (%d/%d)", snd_ok, tested);
    chk(replay_ok == tested, "v0.9.9 chunk + host re-sends old index: saved program plays, bit-identical (%d/%d)", replay_ok, tested);
    chk(replay_hdr_ok == tested, "v0.9.9 chunk + host re-sends old index: header/program index right (%d/%d)", replay_hdr_ok, tested);
    if (hk_enter) chk(am == 0 && al == 0 && af == 0, "audio thread during legacy adopt + replay redirect: malloc=%ld lock=%ld fopen=%ld", am, al, af);

    // B) replay before the first process() block (host sends both back to back)
    {
        int ok = 0, n = 0;
        for (int k : {8, 50, 99, 141}) {
            std::string nm = canon(probeOld.progName(k)); const int want = indexOf(probeNew, nm);
            std::vector<uint8_t> ch; std::vector<float> ref;
            { Plug A(Lold); A.setProgram(k); A.run(2); ch = A.chunk(); }
            { Plug R(Lold); R.setProgram(k); R.run(4); ref = R.render(); }
            Plug C(Lnew); C.setChunk(ch); C.setProgram(k); C.run(4);
            const double d = maxdiff(ref, C.render());
            const bool good = d == 0 && C.getProgram() == want && C.disp(864) == nm;
            if (!good) std::printf("  immediate k=%d d=%.3g prog=%d want=%d hdr='%s'\n", k, d, C.getProgram(), want, C.disp(864).c_str());
            ok += good; n++;
        }
        chk(ok == n, "chunk + immediate effSetProgram(old) before any audio block: right program (%d/%d)", ok, n);
    }

    // C) new (v1.0.0+) chunks are unaffected, including a replay
    {
        int ok = 0, n = 0;
        for (int p : {3, 22, 77, 120, 175}) {
            std::vector<uint8_t> ch; std::vector<float> ref; std::string nm = probeNew.progName(p);
            { Plug A(Lnew); A.setProgram(p); A.run(4); ch = A.chunk(); }
            { Plug R(Lnew); R.setProgram(p); R.run(4); ref = R.render(); }
            Plug C(Lnew); C.setChunk(ch); C.run(4);
            const double da = maxdiff(ref, C.render());
            bool a = C.getProgram() == p && C.disp(864) == nm && da == 0;
            Plug Q(Lnew); Q.setChunk(ch); Q.run(2); Q.setProgram(p); Q.run(4);
            const double db = maxdiff(ref, Q.render());
            bool b = Q.getProgram() == p && Q.disp(864) == nm && db == 0;
            if (!(a && b)) std::printf("  v1.0.0 p=%d da=%.3g db=%.3g prog=%d/%d hdr='%s'\n", p, da, db, C.getProgram(), Q.getProgram(), C.disp(864).c_str());
            ok += (a && b); n++;
        }
        chk(ok == n, "v1.0.0+ chunk (with and without index replay) is not remapped (%d/%d)", ok, n);
    }

    // D) v0.9.5 chunk (no saved index): sound restores; a host replay maps
    {
        int ok = 0, n = 0;
        for (int k : {8, 64, 155}) {
            std::string nm = canon(probeOld.progName(k)); const int want = indexOf(probeNew, nm);
            std::vector<uint8_t> ch; std::vector<float> ref;
            { Plug A(L095); A.setProgram(k); A.run(4); ch = A.chunk(); }
            { Plug R(Lold); R.setProgram(k); R.run(4); ref = R.render(); }
            Plug C(Lnew); C.setChunk(ch); C.run(4);
            const double d = maxdiff(ref, C.render());
            Plug Q(Lnew); Q.setChunk(ch); Q.run(2); Q.setProgram(k); Q.run(4);
            const double d2 = maxdiff(ref, Q.render());
            const bool good = d == 0 && d2 == 0 && Q.getProgram() == want && Q.disp(864) == nm;
            if (!good) std::printf("  v0.9.5 k=%d d=%.3g d2=%.3g prog=%d want=%d hdr='%s'\n", k, d, d2, Q.getProgram(), want, Q.disp(864).c_str());
            ok += good; n++;
        }
        chk(ok == n, "v0.9.5 chunk (no 864/865) + host replay: saved program plays and shows (%d/%d)", ok, n);
    }

    // E) the redirect is one-shot and short: a live Program pick or a
    //    late host program change is honoured as-is
    {
        const int k = 50; const int want = indexOf(probeNew, probeOld.progName(k));
        std::vector<uint8_t> ch; { Plug A(Lold); A.setProgram(k); A.run(2); ch = A.chunk(); }
        Plug C(Lnew); C.setChunk(ch); C.run(4);
        C.set(866, (float)k / (NP - 1)); C.run(4);   // user picks new-order k in the menu
        chk(C.getProgram() == k, "live Program menu pick right after a legacy load is not redirected (%d, want %d)", C.getProgram(), k);
        Plug D(Lnew); D.setChunk(ch); D.run(4); D.setProgram(want); D.run(4); D.setProgram(k); D.run(4);
        chk(D.getProgram() == k, "only the first host program change after a legacy chunk is considered (%d)", D.getProgram());
        Plug E(Lnew); E.setChunk(ch); E.run(4); usleep(2300 * 1000); E.setProgram(k); E.run(4);
        chk(E.getProgram() == k, "a host program change 2.3 s after the load is honoured (%d)", E.getProgram());
        Plug F(Lnew); F.setChunk(ch); F.run(4); F.setProgram(k + 1); F.run(4);
        chk(F.getProgram() == k + 1, "a different host index after a v0.9.6+ chunk is not remapped (%d)", F.getProgram());
    }

    // F) v0.9.7 chunk saved after Load User on a moved program: slot name comes back
    {
        const int k = 22; std::string nm = canon(probeOld.progName(k)); const int want = indexOf(probeNew, nm);
        std::vector<uint8_t> ch;
        { Plug A(L097); A.setProgram(k); A.run(2);
          A.set(639, 4.f / 31.f); A.run(1); A.set(640, 1.f); A.run(2); A.set(641, 1.f); A.run(2);
          std::printf("  v0.9.7 header after Load User: '%s'\n", A.disp(864).c_str());
          ch = A.chunk(); }
        Plug C(Lnew); C.setChunk(ch); C.run(4);
        chk(C.getProgram() == want && C.disp(864) == "User 5", "v0.9.7 Load User session (moved program): header '%s', program %d (want 'User 5', %d)", C.disp(864).c_str(), C.getProgram(), want);
    }

    std::printf("RESULT legacy_session_test pass=%d fail=%d\n", passes, fails);
    return fails ? 1 : 0;
}
