// Pure Zen v1.1.3 library host test through the VST2 ABI: category tap,
// Sound knob stepping, v1.1.2 chunk and host re-send remap (200 -> 196
// programs), FX Type auto-on, pitch bend and mod wheel.
// Usage: library_host_test <v1.1.3 pure-zen.so> <v1.1.2 pure-zen.so>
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
#include <algorithm>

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


// ---- v1.1.3 library host test (VST2 ABI, dlopen) ----
static int g_fail = 0, g_pass = 0;
static void expect(bool ok, const std::string& m) { std::printf("  %s  %s\n", ok ? "PASS" : "FAIL", m.c_str()); ok ? g_pass++ : g_fail++; }
static std::string disp(Plug& p, int i) { char b[256] = {0}; p.e->dispatcher(p.e, effGetParamDisplay, i, 0, b, 0); return b; }
static std::string pname(Plug& p, int i) { char b[256] = {0}; p.e->dispatcher(p.e, effGetParamName, i, 0, b, 0); return b; }
static int getProg(Plug& p) { return (int)p.e->dispatcher(p.e, effGetProgram, 0, 0, nullptr, 0); }
static void setN(Plug& p, int i, float v) { p.e->setParameter(p.e, i, v); }
static float getN(Plug& p, int i) { return p.e->getParameter(p.e, i); }
static void run(Plug& p, int n = 4) { std::vector<float> L(128), R(128); for (int i = 0; i < n; i++) p.process(L.data(), R.data(), 128); }
static std::vector<uint8_t> chunk(Plug& p) { void* d = nullptr; auto n = p.e->dispatcher(p.e, effGetChunk, 0, 0, &d, 0); return std::vector<uint8_t>((uint8_t*)d, (uint8_t*)d + n); }
static void setChunk(Plug& p, std::vector<uint8_t> c) { p.e->dispatcher(p.e, effBeginLoadProgram, 0, 0, nullptr, 0); p.e->dispatcher(p.e, effSetChunk, 0, (VstIntPtr)c.size(), c.data(), 0); }
static int indexOf(Plug& p, const std::string& n) { for (int i = 0; i < p.e->numPrograms; i++) if (p.progName(i) == n) return i; return -1; }
static std::string canon(const std::string& n) {
    if (n == "Warm Landing") return "Low-Lamp Grand";
    if (n == "Square Fold") return "High Wire";
    if (n == "Spiccato Steps") return "Spiccato Porch";
    if (n == "Tine Velvet") return "Tine Room";
    return n;
}
// autocorrelation f0 (150-330 Hz) of a window; whole-render zero-crossing f0 below
static double acf0(const std::vector<float>& w) {
    int best = 0; double bv = -1e30;
    for (int lag = 44100 / 330; lag <= 44100 / 150; lag++) { double a = 0; for (size_t i = 0; i + lag < w.size(); i++) a += (double)w[i] * w[i + lag];
        a /= (double)(w.size() - lag); if (a > bv) { bv = a; best = lag; } }
    // parabolic refinement
    auto A = [&](int lag) { double a = 0; for (size_t i = 0; i + lag < w.size(); i++) a += (double)w[i] * w[i + lag]; return a / (double)(w.size() - lag); };
    double y0 = A(best - 1), y1 = A(best), y2 = A(best + 1), d = (y0 - y2) / (2 * (y0 - 2 * y1 + y2) + 1e-30);
    return 44100.0 / (best + d);
}
// zero-crossing f0 of the left channel
static double f0(const std::vector<float>& x) { int z = 0; for (size_t i = 1; i < x.size(); i++) if (x[i-1] <= 0 && x[i] > 0) z++; return z * 44100.0 / x.size(); }
static std::vector<float> renderNote(Plug& p, int blocks, std::vector<std::array<int,4>> pre) {
    p.midi_many(pre); p.midi_many({{0x90, 57, 100, 0}});
    std::vector<float> L(128), R(128), out; for (int i = 0; i < 40; i++) p.process(L.data(), R.data(), 128);
    for (int i = 0; i < blocks; i++) { p.process(L.data(), R.data(), 128); out.insert(out.end(), L.begin(), L.end()); }
    return out;
}

int main(int argc, char** argv) {
    if (argc < 3) { std::fprintf(stderr, "usage: library_host_test <v1.1.3 so> <v1.1.2 so>\n"); return 2; }
    Lib N(argv[1]), O(argv[2]);
    const int kName = 864, kProg = 866, kCat = 867, kSound = 868, kToneCat = 38, kFxSw = 19, kFxType = 20;
    Plug p(N);
    expect(p.e->numParams == 869, "869 params (868 + Sound)");
    expect(p.e->numPrograms == 196, "196 programs (v1.1.2: 200)");
    expect(pname(p, kSound) == "Sound", "param 868 is Sound (got '" + pname(p, kSound) + "')");
    // every program name unique
    { std::vector<std::string> v; for (int i = 0; i < 196; i++) v.push_back(p.progName(i));
      std::sort(v.begin(), v.end()); expect(std::adjacent_find(v.begin(), v.end()) == v.end(), "196 unique program names");
      for (auto r : {"Warm Landing", "Square Fold", "Spiccato Steps", "Tine Velvet"})
          expect(!std::binary_search(v.begin(), v.end(), std::string(r)), std::string("removed near-duplicate '") + r + "' is gone"); }

    // Category tap -> first program of that category; Sound steps through it.
    std::vector<int> seen(196, 0); int cats_ok = 0, readout_ok = 0, clamp_ok = 0, maxsz = 0, total = 0;
    for (int c = 0; c < 20; c++) {
        Plug q(N); run(q);
        setN(q, kCat, c / 19.f); run(q);
        const int first = getProg(q);
        bool ok = (int)std::lround(getN(q, kToneCat) * 19) == c && disp(q, kName) == q.progName(first)
                  && disp(q, kSound) == q.progName(first);
        cats_ok += ok;
        if (!ok) std::printf("    cat %d -> prog %d '%s' tonecat %.3f sound '%s'\n", c, first, q.progName(first).c_str(), getN(q, kToneCat), disp(q, kSound).c_str());
        // step Sound 1..20 (the knob range); stop when it clamps
        int last = -1, n = 0;
        for (int k = 1; k <= 20; k++) {
            setN(q, kSound, (k - 1) / 19.f); run(q, 2);
            const int pg = getProg(q);
            if (pg == last) { clamp_ok += (k > 1); break; }
            if ((int)std::lround(getN(q, kToneCat) * 19) != c) { std::printf("    sound %d left cat %d\n", k, c); break; }
            if (disp(q, kSound) == q.progName(pg) && disp(q, kName) == q.progName(pg)) readout_ok++;
            seen[pg]++; n++; last = pg;
            if (k == 20) clamp_ok++;
        }
        maxsz = std::max(maxsz, n); total += n;
    }
    expect(cats_ok == 20, "all 20 category taps jump to that category's first program, header + Sound readout follow (" + std::to_string(cats_ok) + "/20)");
    int once = 0; for (int s : seen) once += (s == 1);
    expect(once == 196 && total == 196, "Sound knob reaches every program exactly once across the 20 categories (" + std::to_string(once) + "/196)");
    expect(readout_ok == 196, "Sound readout names the playing program at every step (" + std::to_string(readout_ok) + "/196)");
    expect(clamp_ok == 20, "Sound past the end of a category stays on its last program");
    expect(maxsz == 20, "largest category (Synth) has 20 sounds = Sound knob range");

    // Program pick (on-page stepped Program knob) moves Category + Sound
    { Plug q(N); run(q); setN(q, kProg, 150 / 195.f); run(q);
      expect(getProg(q) == 150 && disp(q, kSound) == q.progName(150), "Program 151 pick sets the Sound readout to " + q.progName(150)); }

    // v1.1.2 session chunks: saved index is in the 200 order; load by name.
    int ck_ok = 0, rs_ok = 0, n_ck = 0;
    for (int k : {0, 3, 7, 8, 9, 26, 56, 57, 58, 95, 120, 158, 159, 160, 176, 177, 178, 185, 199}) {
        std::vector<uint8_t> ch; std::string want;
        { Plug a(O); a.setProgram(k); run(a); setN(a, 0, 0.3f); run(a); want = canon(a.progName(k)); ch = chunk(a); }
        Plug b(N); setChunk(b, ch); run(b);
        const int wi = indexOf(b, want);
        const bool ok = wi >= 0 && getProg(b) == wi && disp(b, kName) == want && std::fabs(getN(b, 0) - 0.3f) < 1e-4f
                        && disp(b, kSound) == want;
        ck_ok += ok; n_ck++;
        if (!ok) std::printf("    v1.1.2 #%d '%s' -> prog %d '%s' vol %.3f\n", k, want.c_str(), getProg(b), disp(b, kName).c_str(), getN(b, 0));
        // host re-sends the old (200-order) index right after the chunk
        Plug c(N); setChunk(c, ch); run(c, 1); c.setProgram(k); run(c);
        const bool r = getProg(c) == wi && disp(c, kName) == want;
        rs_ok += r;
        if (!r) std::printf("    re-send #%d -> prog %d '%s' want %d\n", k, getProg(c), disp(c, kName).c_str(), wi);
    }
    expect(ck_ok == n_ck, "v1.1.2 chunks restore the same sound by name, edits kept (" + std::to_string(ck_ok) + "/" + std::to_string(n_ck) + ")");
    expect(rs_ok == n_ck, "v1.1.2 chunk + host re-send of the old index lands on the same sound (" + std::to_string(rs_ok) + "/" + std::to_string(n_ck) + ")");
    // the remap is one-shot: a later user pick is not remapped
    { std::vector<uint8_t> ch; { Plug a(O); a.setProgram(150); run(a); ch = chunk(a); }
      Plug b(N); setChunk(b, ch); run(b); b.setProgram(150); run(b); b.setProgram(150); run(b);
      expect(getProg(b) == 150, "after the one re-send, setProgram(150) is plain v1.1.3 order"); }
    // v1.1.3 chunks are not remapped
    { int ok = 0; for (int k : {5, 60, 150, 195}) { std::vector<uint8_t> ch; { Plug a(N); a.setProgram(k); run(a); ch = chunk(a); }
          Plug b(N); setChunk(b, ch); run(b); b.setProgram(k); run(b); ok += getProg(b) == k && disp(b, kName) == b.progName(k); }
      expect(ok == 4, "v1.1.3 chunks (with re-send) are not remapped"); }

    // FX Type still switches its FX on
    { Plug q(N); q.setProgram(0); run(q); setN(q, kFxSw, 0.f); run(q);
      const bool off = getN(q, kFxSw) < 0.5f;
      usleep(120 * 1000); setN(q, kFxType, 0.f); run(q); setN(q, kFxSw, 0.f); run(q);   // Off, FX switch off
      const bool off2 = getN(q, kFxSw) < 0.5f;
      usleep(120 * 1000);               // past the 50 ms recall pin an fx_sw write opens
      setN(q, kFxType, 0.5f); run(q);   // Chorus
      expect(off && off2 && getN(q, kFxSw) > 0.5f, "picking FX Type Chorus turns FX on (" + disp(q, kFxType) + ")"); }

    // Pitch bend and mod wheel through the host MIDI path (Init Tone, A3)
    { auto mk = [&](std::vector<std::array<int,4>> pre) { Plug q(N); q.setProgram(0); run(q); return renderNote(q, 344, pre); };
      const double a = f0(mk({{0xE0, 0, 64, 0}})), up = f0(mk({{0xE0, 127, 127, 0}})), dn = f0(mk({{0xE0, 0, 0, 0}}));
      std::printf("  INFO  f0 rest %.1f  up %.1f (x%.4f)  down %.1f (x%.4f)\n", a, up, up / a, dn, dn / a);
      expect(a > 205 && a < 235, "bend at rest plays A3");
      expect(up / a > 1.09 && up / a < 1.15, "bend full up is about +2 semitones");
      expect(dn / a > 0.86 && dn / a < 0.92, "bend full down is about -2 semitones");
      auto wob = [&](int cc) { Plug q(N); q.setProgram(0); run(q); auto x = renderNote(q, 690, {{0xB0, 1, cc, 0}});
          // spread of 50 ms-window f0
          std::vector<double> f; for (size_t s = 0; s + 2205 <= x.size(); s += 2205) { std::vector<float> w(x.begin() + s, x.begin() + s + 2205); double e = 0; for (float v : w) e += v * v;
                  if (std::sqrt(e / w.size()) > 1e-3) f.push_back(1200.0 * std::log2(acf0(w) / 220.0)); }
          double mn = 1e9, mx = 0; for (double v : f) { mn = std::min(mn, v); mx = std::max(mx, v); } return mx - mn; };
      const double w0 = wob(0), w1 = wob(127);
      std::printf("  INFO  pitch spread (50 ms windows) mod 0: %.1f cents  mod 127: %.1f cents\n", w0, w1);
      expect(w1 > w0 + 10 && w1 < 300, "mod wheel at 127 adds vibrato"); }

    std::printf("RESULT library_host_test pass=%d fail=%d\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
