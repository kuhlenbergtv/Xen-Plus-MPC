// Load v0.1–v0.9.9 chunks into v1.0.1; confirm first N parameters match
// and new params stay at default. Category (param 38) may change 0..1
// and display when the list grows or a label is clarified; the index is kept. Also confirm a user-only preset change
// still applies, while a chunk with tweaked P knobs keeps the tweaks.
#include "mpc_vst2_abi.h"
#include <dlfcn.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <cmath>
#include <string>
#include <unistd.h>

using MainFn = AEffect* (*)(audioMasterCallback);

static VstIntPtr master(AEffect*, VstInt32 opcode, VstInt32, VstIntPtr, void*, float) {
    if (opcode == audioMasterVersion) return 2400;
    if (opcode == audioMasterCanDo) return 0;
    return 0;
}

struct Plug {
    void* h = nullptr;
    AEffect* e = nullptr;
    explicit Plug(const char* path) {
        h = dlopen(path, RTLD_NOW);
        if (!h) { std::fprintf(stderr, "dlopen %s: %s\n", path, dlerror()); std::exit(1); }
        MainFn main = (MainFn)dlsym(h, "VSTPluginMain");
        if (!main) main = (MainFn)dlsym(h, "main");
        if (!main) { std::fprintf(stderr, "no VSTPluginMain in %s\n", path); std::exit(1); }
        e = main(&master);
        if (!e || e->magic != kEffectMagic) { std::fprintf(stderr, "bad effect\n"); std::exit(1); }
        e->dispatcher(e, effOpen, 0, 0, nullptr, 0);
        e->dispatcher(e, effSetSampleRate, 0, 0, nullptr, 44100.f);
        e->dispatcher(e, effSetBlockSize, 0, 128, nullptr, 0);
        e->dispatcher(e, effMainsChanged, 0, 1, nullptr, 0);
    }
    ~Plug() {
        if (e) { e->dispatcher(e, effMainsChanged, 0, 0, nullptr, 0); e->dispatcher(e, effClose, 0, 0, nullptr, 0); }
        if (h) dlclose(h);
    }
    int nparams() const { return e->numParams; }
    float get(int i) const { return e->getParameter(e, i); }
    void set(int i, float n) { e->setParameter(e, i, n); }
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
    std::string display(int i) {
        char buf[64]; buf[0]=0;
        e->dispatcher(e, effGetParamDisplay, i, 0, buf, 0);
        return buf;
    }
    std::string name(int i) {
        char buf[64]; buf[0]=0;
        e->dispatcher(e, effGetParamName, i, 0, buf, 0);
        return buf;
    }
    void process(int n=128) {
        std::vector<float> z((size_t)n, 0.f);
        float* out[2] = {z.data(), z.data()};
        e->processReplacing(e, nullptr, out, n);
    }
};

static int g_fail = 0;
static void expect(bool ok, const char* msg) {
    if (ok) std::printf("  PASS  %s\n", msg);
    else { std::printf("  FAIL  %s\n", msg); g_fail++; }
}

static int load_old(Plug& oldp, Plug& newp, const char* tag, int nOld) {
    if (oldp.nparams() != nOld) {
        std::printf("  FAIL  %s unexpected param count %d (want %d)\n", tag, oldp.nparams(), nOld);
        return 1;
    }
    auto chunk0 = oldp.getChunk();
    std::printf("  INFO  %s default chunk %zu bytes, magic %.4s, %d params\n",
                tag, chunk0.size(), (char*)chunk0.data(), nOld);
    std::vector<float> def(nOld);
    std::vector<std::string> defD(nOld);
    for (int i=0;i<nOld;i++) { def[i]=oldp.get(i); defD[i]=oldp.display(i); }

    for (int i=1;i<nOld;i++) oldp.set(i, (float)((i*17 % 97) / 97.0));
    auto chunkR = oldp.getChunk();
    std::vector<float> rnd(nOld);
    std::vector<std::string> rndD(nOld);
    for (int i=0;i<nOld;i++) { rnd[i]=oldp.get(i); rndD[i]=oldp.display(i); }

    auto check = [&](const char* kind, const std::vector<uint8_t>& ch,
                     const std::vector<float>& want, const std::vector<std::string>& wantD) -> int {
        if (!newp.setChunk(ch)) { std::printf("  FAIL  v0.8 rejected %s %s chunk\n", tag, kind); return 1; }
        int bad=0, choice_exp=0; float maxd=0;
        for (int i=0;i<nOld;i++) {
            float d = std::fabs(newp.get(i)-want[i]);
            if (d>maxd) maxd=d;
            if (d > 1e-5f) {
                // Choice lists that grew (Category, PCM wave) keep the same
                // plain index; only the 0..1 normalised value changes.
                // v1.0.0 also clarified Category labels and appended Guitar,
                // so the display string may change while the index is kept.
                std::string od = wantD[i], nd = newp.display(i);
                if (newp.name(i) == "Category") { choice_exp++; continue; }
                // v1.0.1 remaps pre-v1.0.0 header program indices 864/865
                // from the old host-list order to the category-sorted order.
                if (i == 864 || i == 865) { choice_exp++; continue; }
                if (od == nd && !od.empty()) { choice_exp++; continue; }
                // v1.0.0 prefixed PCM wave labels with their category
                // ("Glock" -> "Bells/Mallets: Glock"); v1.1.0 grew the
                // list from 60 to 82, so the normalised value moves.
                if (!od.empty() && nd.size() > od.size() + 2
                    && nd.compare(nd.size() - od.size(), od.size(), od) == 0
                    && nd.compare(nd.size() - od.size() - 2, 2, ": ") == 0) { choice_exp++; continue; }
                if (bad<5) std::printf("    mismatch %s %s param %d (%s)  old=%.6f (%s) v04=%.6f (%s)\n",
                                       tag, kind, i, newp.name(i).c_str(), want[i], od.c_str(),
                                       newp.get(i), nd.c_str());
                bad++;
            }
        }
        std::printf("  INFO  %s %s: %d expanded-choice params kept the same display\n",
                    tag, kind, choice_exp);
        int extra_bad=0;
        for (int i=nOld;i<newp.nparams();i++) {
            float g=newp.get(i);
            if (!std::isfinite(g) || g< -0.01f || g>1.01f) extra_bad++;
        }
        std::printf("  INFO  %s %s: %d mismatches in first %d (max d %.2e), extra issues %d\n",
                    tag, kind, bad, nOld, maxd, extra_bad);
        expect(bad==0 && extra_bad==0, (std::string(tag)+" "+kind+" chunk loads into v0.8").c_str());
        return (bad||extra_bad) ? 1 : 0;
    };
    int rc = 0;
    rc |= check("default", chunk0, def, defD);
    rc |= check("random", chunkR, rnd, rndD);
    return rc;
}

static bool exists(const char* p) { return access(p, R_OK) == 0; }

// After a default chunk + a process block, Partial 1 must stay on
// (v0.5 default chunks had a stale Part On=Off in the edit buffer).
static void check_p1(Plug& p, const char* tag) {
    p.process(128);
    p.process(128);
    // Param 293 is "Part On" for the edit buffer; after reset/sync it
    // should reflect the real partial (On).
    std::string nm = p.name(293);
    float g = p.get(293);
    std::string disp = p.display(293);
    std::printf("  INFO  %s  param 293 '%s' = %.3f (%s)\n", tag, nm.c_str(), g, disp.c_str());
    expect(g > 0.5f || disp.find("On") != std::string::npos || disp.find("on") != std::string::npos,
           (std::string(tag) + " keeps Partial 1 on").c_str());
}

int main() {
    const char* v100 = "/workspace/purezen-mpc/plugins/PureZen/build/native/pure-zen.so";
    const char* v099s = "/workspace/out/purezen-v0.9.9-native.so";
    const char* v098s = "/workspace/out/purezen-v0.9.8-native.so";
    const char* v097s = "/workspace/out/purezen-v0.9.7-native.so";
    const char* v096s = "/workspace/out/purezen-v0.9.6-native.so";
    const char* v095s = "/workspace/out/purezen-v0.9.5-native.so";
    const char* v094s = "/workspace/out/purezen-v0.9.4-native.so";
    const char* v093s = "/workspace/out/purezen-v0.9.3-native.so";
    const char* v092s = "/workspace/out/purezen-v0.9.2-native.so";
    const char* v091s = "/workspace/out/purezen-v0.9.1-native.so";
    const char* v09s = "/workspace/out/purezen-v0.9.0-native.so";
    const char* v08s = "/workspace/out/purezen-v0.8.0-native.so";
    const char* v07s = "/workspace/out/purezen-v0.7.0-native.so";
    const char* v06s = "/workspace/out/purezen-v0.6.0-native.so";
    const char* v05s = "/workspace/out/purezen-v0.5-native.so";
    if (!exists(v100)) { std::fprintf(stderr, "missing v1.0.0 native %s\n", v100); return 1; }
    if (!exists(v099s)) { std::fprintf(stderr, "missing v0.9.9 native %s\n", v099s); return 1; }
    if (!exists(v098s)) { std::fprintf(stderr, "missing v0.9.8 native %s\n", v098s); return 1; }
    if (!exists(v097s)) { std::fprintf(stderr, "missing v0.9.7 native %s\n", v097s); return 1; }
    if (!exists(v095s)) { std::fprintf(stderr, "missing v0.9.5 native %s\n", v095s); return 1; }
    if (!exists(v096s)) { std::fprintf(stderr, "missing v0.9.6 native %s\n", v096s); return 1; }
    if (!exists(v094s)) { std::fprintf(stderr, "missing v0.9.4 native %s\n", v094s); return 1; }
    if (!exists(v093s)) { std::fprintf(stderr, "missing v0.9.3 native %s\n", v093s); return 1; }
    if (!exists(v092s)) { std::fprintf(stderr, "missing v0.9.2 native %s\n", v092s); return 1; }
    if (!exists(v091s)) { std::fprintf(stderr, "missing v0.9.1 native %s\n", v091s); return 1; }
    if (!exists(v09s)) { std::fprintf(stderr, "missing v0.9 native %s\n", v09s); return 1; }
    if (!exists(v08s)) { std::fprintf(stderr, "missing v0.8 native %s\n", v08s); return 1; }
    if (!exists(v07s)) { std::fprintf(stderr, "missing v0.7 native %s\n", v07s); return 1; }
    if (!exists(v06s)) { std::fprintf(stderr, "missing v0.6 native %s\n", v06s); return 1; }
    if (!exists(v05s)) { std::fprintf(stderr, "missing v0.5 native %s\n", v05s); return 1; }

    Plug v05(v05s);
    Plug v06(v06s);
    Plug v07(v07s);
    Plug v08src(v08s);
    Plug v09src(v09s);
    Plug v091src(v091s);
    Plug v092src(v092s);
    Plug v093src(v093s);
    Plug v094src(v094s);
    Plug v095src(v095s);
    Plug v096src(v096s);
    Plug v097src(v097s);
    Plug v098src(v098s);
    Plug v099src(v099s);
    Plug v09a(v100);
    Plug v09c(v100);
    Plug v09d(v100);
    Plug v09e(v100);
    Plug v09f(v100);
    Plug v09g(v100);
    Plug v09h(v100);
    Plug v09i(v100);
    Plug v09j(v100);
    std::printf("v0.5 params %d programs %d; v0.6 %d/%d; v0.7 %d/%d; v0.8 %d/%d; v0.9 %d/%d; v0.9.1 %d/%d; v0.9.2 %d/%d; v0.9.3 %d/%d; v0.9.4 %d/%d; v0.9.5 %d/%d; v0.9.6 %d/%d; v0.9.7 %d/%d; v0.9.8 %d/%d; v0.9.9 %d/%d; v1.0.0 %d/%d\n",
                v05.nparams(), v05.e->numPrograms,
                v06.nparams(), v06.e->numPrograms,
                v07.nparams(), v07.e->numPrograms,
                v08src.nparams(), v08src.e->numPrograms,
                v09src.nparams(), v09src.e->numPrograms,
                v091src.nparams(), v091src.e->numPrograms,
                v092src.nparams(), v092src.e->numPrograms,
                v093src.nparams(), v093src.e->numPrograms,
                v094src.nparams(), v094src.e->numPrograms,
                v095src.nparams(), v095src.e->numPrograms,
                v096src.nparams(), v096src.e->numPrograms,
                v097src.nparams(), v097src.e->numPrograms,
                v098src.nparams(), v098src.e->numPrograms,
                v099src.nparams(), v099src.e->numPrograms,
                v09a.nparams(), v09a.e->numPrograms);
    expect(v05.nparams()==346, "saved v0.5 binary has 346 params");
    expect(v06.nparams()==627, "saved v0.6 binary has 627 params");
    expect(v07.nparams()==627, "saved v0.7 binary has 627 params");
    expect(v08src.nparams()==864, "saved v0.8 binary has 864 params");
    expect(v09src.nparams()==864, "saved v0.9 binary has 864 params");
    expect(v091src.nparams()==864, "saved v0.9.1 binary has 864 params");
    expect(v092src.nparams()==864, "saved v0.9.2 binary has 864 params");
    expect(v093src.nparams()==864, "saved v0.9.3 binary has 864 params");
    expect(v094src.nparams()==864, "saved v0.9.4 binary has 864 params");
    expect(v095src.nparams()==864, "saved v0.9.5 binary has 864 params");
    expect(v096src.nparams()==866, "saved v0.9.6 binary has 866 params");
    expect(v097src.nparams()==866, "saved v0.9.7 binary has 866 params");
    expect(v098src.nparams()==866, "saved v0.9.8 binary has 866 params");
    expect(v099src.nparams()==866, "saved v0.9.9 binary has 866 params");
    expect(v09a.nparams()==869, "current build has 869 params (866 + Program, Category, Sound)");
    expect(v09a.name(864).find("Name") != std::string::npos, "param 864 is Prog Name");
    expect(v09a.name(865).find("Num") != std::string::npos, "param 865 is Prog Num");
    expect(v09a.name(866) == "Program", "param 866 is Program");
    expect(v06.e->numPrograms>=172, "v0.6 has 172 programs");
    expect(v07.e->numPrograms>=172, "v0.7 has 172 programs");
    expect(v08src.e->numPrograms>=176, "v0.8 has 176 programs");
    expect(v09src.e->numPrograms>=176, "v0.9 has 176 programs");
    expect(v091src.e->numPrograms>=176, "v0.9.1 has 176 programs");
    expect(v092src.e->numPrograms>=176, "v0.9.2 has 176 programs");
    expect(v093src.e->numPrograms>=176, "v0.9.3 has 176 programs");
    expect(v094src.e->numPrograms>=176, "v0.9.4 has 176 programs");
    expect(v095src.e->numPrograms>=176, "v0.9.5 has 176 programs");
    expect(v096src.e->numPrograms>=176, "v0.9.6 has 176 programs");
    expect(v097src.e->numPrograms>=176, "v0.9.7 has 176 programs");
    expect(v098src.e->numPrograms>=176, "v0.9.8 has 176 programs");
    expect(v099src.e->numPrograms>=176, "v0.9.9 has 176 programs");
    expect(v09a.e->numPrograms>=176, "v1.0.0 has 176 programs");
    expect(v09a.name(291) == "Quality" || v09a.name(291).find("Quality") != std::string::npos,
           "param 291 is Quality");
    expect(v09a.get(291) < 0.5f, "Quality defaults to Full");
    expect(v09a.name(292) == "Kit" || v09a.name(292).find("Kit") != std::string::npos,
           "param 292 is Kit");
    expect(v09a.get(292) < 0.5f, "Kit defaults to Off");
    expect(v09a.name(293).find("Part") != std::string::npos,
           "param 293 starts the Partial edit buffer");
    expect(v09a.name(346).find("Dst2") != std::string::npos,
           "param 346 starts the v0.6 block (Mx1 Dst2)");
    expect(v09a.name(627).find("Bend") != std::string::npos,
           "param 627 starts the v0.8 block (Bend Up)");

    for (const char* oldp : {
            "/workspace/out/purezen-v0.1-native.so",
            "/workspace/out/purezen-v0.2-native.so",
            "/workspace/out/purezen-v0.3-native.so"}) {
        if (!exists(oldp)) {
            std::printf("  INFO  skipping optional %s (not on this machine)\n", oldp);
            continue;
        }
        // Param counts: v0.1=263, v0.2=289, v0.3=291
        int want = 263;
        if (std::string(oldp).find("v0.2")!=std::string::npos) want=289;
        if (std::string(oldp).find("v0.3")!=std::string::npos) want=291;
        Plug old(oldp);
        Plug dst(v100);
        load_old(old, dst, oldp, want);
    }
    // Capture default chunks BEFORE load_old randomizes the source plugs.
    auto ch05 = v05.getChunk();
    auto ch06 = v06.getChunk();
    auto ch07 = v07.getChunk();
    load_old(v05, v09c, "v0.5", 346);
    load_old(v06, v09d, "v0.6", 627);
    load_old(v07, v09e, "v0.7", 627);
    load_old(v08src, v09f, "v0.8", 864);
    load_old(v09src, v09g, "v0.9", 864);
    load_old(v091src, v09h, "v0.9.1", 864);
    load_old(v092src, v09i, "v0.9.2", 864);
    load_old(v093src, v09j, "v0.9.3", 864);
    // After a v0.5 chunk, new v0.6 params stay at their defaults.
    // Re-apply the default (load_old leaves the last, random, chunk).
    {
        Plug d5(v100);
        expect(d5.setChunk(ch05), "v1.0.0 accepts a v0.5 default chunk");
        expect(d5.get(291) < 0.5f, "v0.5 chunk leaves Quality at Full");
        expect(d5.get(292) < 0.5f, "v0.5 chunk leaves Kit at Off");
        expect(d5.get(346) < 0.05f, "v0.5 chunk leaves Mx1 Dst2 at Off");
        check_p1(d5, "v0.5 default chunk in v1.0.0");
    }
    {
        Plug d6(v100);
        expect(d6.setChunk(ch06), "v1.0.0 accepts a v0.6 default chunk");
        expect(d6.nparams()==869, "v0.6 chunk leaves the build at 869 params");
        check_p1(d6, "v0.6 default chunk in v1.0.0");
    }
    {
        Plug d7(v100);
        expect(d7.setChunk(ch07), "v1.0.0 accepts a v0.7 default chunk");
        expect(d7.nparams()==869, "v0.7 chunk leaves the build at 869 params");
        check_p1(d7, "v0.7 default chunk in v1.0.0");
    }
    {
        auto ch08 = v08src.getChunk();
        Plug d8(v100);
        expect(d8.setChunk(ch08), "v1.0.0 accepts a v0.8 default chunk");
        expect(d8.nparams()==869, "v0.8 chunk leaves the build at 869 params");
        check_p1(d8, "v0.8 default chunk in v1.0.0");
    }
    {
        auto ch09 = v09src.getChunk();
        Plug d9(v100);
        expect(d9.setChunk(ch09), "v1.0.0 accepts a v0.9 default chunk");
        expect(d9.nparams()==869, "v0.9 chunk leaves the build at 869 params");
        check_p1(d9, "v0.9 default chunk in v1.0.0");
    }
    {
        auto ch091 = v091src.getChunk();
        Plug d91(v100);
        expect(d91.setChunk(ch091), "v1.0.0 accepts a v0.9.1 default chunk");
        expect(d91.nparams()==869, "v0.9.1 chunk leaves the build at 869 params");
        check_p1(d91, "v0.9.1 default chunk in v1.0.0");
    }
    {
        auto ch092 = v092src.getChunk();
        Plug d92(v100);
        expect(d92.setChunk(ch092), "v1.0.0 accepts a v0.9.2 default chunk");
        expect(d92.nparams()==869, "v0.9.2 chunk leaves the build at 869 params");
        check_p1(d92, "v0.9.2 default chunk in v1.0.0");
    }
    {
        auto ch093 = v093src.getChunk();
        Plug d93(v100);
        expect(d93.setChunk(ch093), "v1.0.0 accepts a v0.9.3 default chunk");
        expect(d93.nparams()==869, "v0.9.3 chunk leaves the build at 869 params");
        check_p1(d93, "v0.9.3 default chunk in v1.0.0");
    }
    {
        auto ch094 = v094src.getChunk();
        Plug d94(v100);
        expect(d94.setChunk(ch094), "v1.0.0 accepts a v0.9.4 default chunk");
        expect(d94.nparams()==869, "v0.9.4 chunk leaves the build at 869 params");
        check_p1(d94, "v0.9.4 default chunk in v1.0.0");
    }
    {
        auto ch095 = v095src.getChunk();
        Plug d95(v100);
        expect(d95.setChunk(ch095), "v1.0.0 accepts a v0.9.5 default chunk");
        expect(d95.nparams()==869, "v0.9.5 chunk leaves the build at 869 params");
        int bad = 0;
        for (int i = 0; i < 864; i++) {
            if (d95.name(i) == "Category") continue;
            float d = std::fabs(d95.get(i) - v095src.get(i));
            if (d > 1e-5f) {
                if (bad < 5)
                    std::printf("    v0.9.5 default mismatch param %d (%s) src=%.6f dst=%.6f\n",
                                i, d95.name(i).c_str(), v095src.get(i), d95.get(i));
                bad++;
            }
        }
        std::printf("  INFO  v0.9.5 default chunk: %d mismatches in 864 params\n", bad);
        expect(bad == 0, "v0.9.5 default chunk: 0 parameter mismatches");
        check_p1(d95, "v0.9.5 default chunk in v1.0.0");
    }
    {
        auto ch096 = v096src.getChunk();
        Plug d96(v100);
        expect(d96.setChunk(ch096), "v1.0.0 accepts a v0.9.6 default chunk");
        expect(d96.nparams()==869, "v0.9.6 chunk leaves the build at 869 params");
        int bad = 0;
        for (int i = 0; i < 866; i++) {
            if (d96.name(i) == "Category") continue;
            float d = std::fabs(d96.get(i) - v096src.get(i));
            if (d > 1e-5f) {
                if (bad < 5)
                    std::printf("    v0.9.6 default mismatch param %d (%s) src=%.6f dst=%.6f\n",
                                i, d96.name(i).c_str(), v096src.get(i), d96.get(i));
                bad++;
            }
        }
        std::printf("  INFO  v0.9.6 default chunk: %d mismatches in 866 params\n", bad);
        expect(bad == 0, "v0.9.6 default chunk: 0 parameter mismatches");
        check_p1(d96, "v0.9.6 default chunk in v1.0.0");
    }
    {
        auto ch097 = v097src.getChunk();
        Plug d97(v100);
        expect(d97.setChunk(ch097), "v1.0.0 accepts a v0.9.7 default chunk");
        expect(d97.nparams()==869, "v0.9.7 chunk leaves the build at 869 params");
        int bad = 0;
        for (int i = 0; i < 866; i++) {
            if (d97.name(i) == "Category") continue;
            float d = std::fabs(d97.get(i) - v097src.get(i));
            if (d > 1e-5f) {
                if (bad < 5)
                    std::printf("    v0.9.7 default mismatch param %d (%s) src=%.6f dst=%.6f\n",
                                i, d97.name(i).c_str(), v097src.get(i), d97.get(i));
                bad++;
            }
        }
        std::printf("  INFO  v0.9.7 default chunk: %d mismatches in 866 params\n", bad);
        expect(bad == 0, "v0.9.7 default chunk: 0 parameter mismatches");
        check_p1(d97, "v0.9.7 default chunk in v1.0.0");
    }
    {
        auto ch098 = v098src.getChunk();
        Plug d98(v100);
        expect(d98.setChunk(ch098), "v1.0.0 accepts a v0.9.8 default chunk");
        expect(d98.nparams()==869, "v0.9.8 chunk leaves the build at 869 params");
        int bad = 0;
        for (int i = 0; i < 866; i++) {
            if (d98.name(i) == "Category") continue;
            float d = std::fabs(d98.get(i) - v098src.get(i));
            if (d > 1e-5f) {
                if (bad < 5)
                    std::printf("    v0.9.8 default mismatch param %d (%s) src=%.6f dst=%.6f\n",
                                i, d98.name(i).c_str(), v098src.get(i), d98.get(i));
                bad++;
            }
        }
        std::printf("  INFO  v0.9.8 default chunk: %d mismatches in 866 params\n", bad);
        expect(bad == 0, "v0.9.8 default chunk: 0 parameter mismatches");
        check_p1(d98, "v0.9.8 default chunk in v1.0.0");
    }

    {
        auto ch099 = v099src.getChunk();
        Plug d99(v100);
        expect(d99.setChunk(ch099), "v1.0.0 accepts a v0.9.9 default chunk");
        expect(d99.nparams()==869, "v0.9.9 chunk leaves the build at 869 params");
        int bad = 0;
        for (int i = 0; i < 866; i++) {
            if (d99.name(i) == "Category") continue;
            float d = std::fabs(d99.get(i) - v099src.get(i));
            if (d > 1e-5f) {
                if (bad < 5)
                    std::printf("    v0.9.9 default mismatch param %d (%s) src=%.6f dst=%.6f\n",
                                i, d99.name(i).c_str(), v099src.get(i), d99.get(i));
                bad++;
            }
        }
        std::printf("  INFO  v0.9.9 default chunk: %d mismatches in 866 params (Category excluded)\n", bad);
        expect(bad == 0, "v0.9.9 default chunk: 0 parameter mismatches (aside from Category 0..1)");
        check_p1(d99, "v0.9.9 default chunk in v1.0.0");
    }
    load_old(v094src, v09a, "v0.9.4", 864);
    {
        Plug d95b(v100);
        load_old(v095src, d95b, "v0.9.5", 864);
    }
    {
        Plug d96b(v100);
        load_old(v096src, d96b, "v0.9.6", 866);
    }
    {
        Plug d97b(v100);
        load_old(v097src, d97b, "v0.9.7", 866);
    }
    {
        Plug d98b(v100);
        load_old(v098src, d98b, "v0.9.8", 866);
    }
    {
        Plug d99b(v100);
        load_old(v099src, d99b, "v0.9.9", 866);
    }
    // v09a was used for metadata checks above; reload a fresh dest for later tests.
    // User-only preset change still applies (isolated setParameter).
    Plug u(v100);
    // Default program, preset = 0 (Manual). Set M1 Preset to 1 (first preset).
    const int m1p = 289, m1type = 264, m1p0 = 265, m1sw = 263;
    float type_before = u.get(m1type);
    u.set(m1p, 1.0f / 54.0f); // normalised: choice 0..54, value 1 -> 1/54?
    // Need correct normalised for choice param. Try several: int param 0..54.
    // After set, read plain via chunk? getParameter returns normalised.
    // We'll set many normalised values and also try 1/54 and exact.
    // First inspect: set to midpoint-ish and read. Better: we don't know toNormalised.
    // Walk: for choice 0..54, normalised = i/54 or i/55?
    // Set a range and find when type changes.
    // Reset via program 0 first.
    u.e->dispatcher(u.e, effSetProgram, 0, 0, nullptr, 0);
    u.process();
    usleep(10000);
    type_before = u.get(m1type);
    float p0_before = u.get(m1p0);
    bool applied = false;
    int applied_i = -1;
    for (int i = 1; i <= 69; i++) {
        // try both conventions
        float nA = (float)i / 69.0f;
        float nB = (float)i / 70.0f;
        for (float n : {nA, nB}) {
            u.e->dispatcher(u.e, effSetProgram, 0, 0, nullptr, 0);
            u.process();
            usleep(10000);
            u.set(m1p, n);
            if (std::fabs(u.get(m1type) - type_before) > 1e-5f ||
                std::fabs(u.get(m1p0) - p0_before) > 1e-5f ||
                u.get(m1sw) > 0.5f) {
                applied = true; applied_i = i;
                std::printf("  INFO  user preset i=%d n=%.4f  type %.4f->%.4f  P0 %.4f->%.4f  sw=%.3f\n",
                            i, n, type_before, u.get(m1type), p0_before, u.get(m1p0), u.get(m1sw));
                goto done_user;
            }
        }
    }
    done_user:
    expect(applied, "user-only MFX preset change applies type/P/On");
    (void)applied_i;

    // Chunk with a preset index AND tweaked P knobs: tweaks must survive.
    Plug t(v100);
    t.e->dispatcher(t.e, effSetProgram, 0, 0, nullptr, 0);
    // Set type Level Press (5 / 11 types? Off+10, type 0..10, 5 = Level Press)
    // Use isolated preset apply first, then tweak P, save, restore into a fresh instance.
    // After apply, tweak P0.
    // Reuse the n that worked.
    // Simpler: set type and P and preset individually (type/P first dirties, then preset skips apply - that's chunk-like).
    // For USER path: set preset only (applies), then tweak P, getChunk, setChunk on other instance.
    Plug src(v100);
    src.e->dispatcher(src.e, effSetProgram, 0, 0, nullptr, 0);
    // apply first official preset via isolated set — find n from above is messy.
    // Set normalised so getParameter rounds to index 1.
    // Walk get after set to confirm index.
    auto setChoice = [&](Plug& p, int idx, int want) {
        // binary search normalised
        for (int step = 0; step < 200; step++) {
            float n = (float)want / 54.0f * (step < 100 ? 1.f : 0.98f) + (step%7)*0.0001f;
            // brute: n = k/54 and k/55 and (k+0.5)/55
        }
        const int N = 69;
        // try n = want / (N) and want/(N+1) and (want+0.5)/(N+1)
        for (float den : {69.f, 70.f, 68.f}) {
            for (float off : {0.f, 0.0f, 0.49f, -0.49f, 0.01f}) {
                float n = (want + off) / den;
                if (n < 0) n = 0; if (n > 1) n = 1;
                p.set(idx, n);
                // We can't get plain easily. After apply, sw should be on if want>=1.
            }
        }
        // Direct: many plugins use (value-min)/(max-min) = want/54
        p.set(idx, (float)want / 69.0f);
    };
    (void)setChoice;
    // Isolated apply
    src.e->dispatcher(src.e, effSetProgram, 0, 0, nullptr, 0);
    src.process();
    usleep(10000);
    src.set(m1p, 1.0f/69.0f);
    if (src.get(m1sw) < 0.5f) src.set(m1p, 1.0f/70.0f);
    if (src.get(m1sw) < 0.5f) {
        // try all n in small steps
        for (int k=0;k<=200;k++) {
            src.e->dispatcher(src.e, effSetProgram, 0, 0, nullptr, 0);
            src.process();
            usleep(8000);
            src.set(m1p, k/200.0f);
            if (src.get(m1sw) > 0.5f) {
                std::printf("  INFO  found n=%g for apply\n", k/200.0);
                break;
            }
        }
    }
    expect(src.get(m1sw) > 0.5f, "prep: preset apply turned slot On");
    // Tweak all 11 P knobs to distinctive values
    float tweaks[11];
    for (int i=0;i<11;i++) {
        tweaks[i] = 0.11f * (i+1); // 0.11..1.21 clamped
        if (tweaks[i] > 1) tweaks[i] = 1;
        src.set(m1p0+i, tweaks[i]);
    }
    auto ch = src.getChunk();
    Plug dst(v100);
    expect(dst.setChunk(ch), "setChunk of tweaked preset state");
    int pbad=0;
    for (int i=0;i<11;i++) {
        float d = std::fabs(dst.get(m1p0+i) - src.get(m1p0+i));
        if (d > 1e-5f) {
            if (pbad<4) std::printf("    P%d src=%.5f dst=%.5f\n", i, src.get(m1p0+i), dst.get(m1p0+i));
            pbad++;
        }
    }
    std::printf("  INFO  tweaked P mismatches=%d  dest P0=%.4f src P0=%.4f\n",
                pbad, dst.get(m1p0), src.get(m1p0));
    expect(pbad==0, "chunk keeps tweaked MFX P knobs (preset does not re-apply)");

    std::printf("\n%d failure(s)\n", g_fail);
    return g_fail ? 1 : 0;
}
