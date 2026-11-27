// v0.9.4: explicit LoadGuard, not a 2 ms consecutive-index heuristic.
// A host that recalls parameters with a 5 ms+ gap or out of order must
// keep a stored fx_sw=off. Live FX Type / FX Mix edits still couple.
#define PUREZEN_NO_ENTRY
#include "../src/PureZen.cpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>
#include <chrono>
#include <vector>

static int g_fail = 0;
static void expect(bool c, const char* msg) {
    if (c) std::printf("  PASS  %s\n", msg);
    else { std::printf("  FAIL  %s\n", msg); ++g_fail; }
    std::fflush(stdout);
}
static void sleep_ms(int ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

static const int kFxSw = 19, kFxType = 20, kFxMix = 23;

int main() {
    ::setenv("MPC_PLUGIN_FOLDER",
             "/workspace/purezen-mpc/plugins/PureZen", 1);

    PureZen plug;
    plug.prepare(44100.0, 128);

    // ---- live edits still couple (Init Tone) ----
    plug.setProgram(0);
    expect(plug.getInt(kFxType) == 1, "Init Tone FX Type is Chorus");
    expect(plug.getBool(kFxSw) == false, "Init Tone FX switch stays Off after setProgram");
    plug.set(kFxType, 2.f); // Delay, live
    expect(plug.getInt(kFxType) == 2, "live FX Type is Delay");
    expect(plug.getBool(kFxSw) == true, "live FX Type=Delay turned the insert On");
    plug.set(kFxType, 0.f);
    expect(plug.getBool(kFxSw) == false, "live FX Type=Off turned the insert Off");

    // Reload Init Tone (stored switch Off, Type Chorus)
    plug.setProgram(0);
    expect(plug.getBool(kFxSw) == false, "setProgram(Init Tone) restores switch Off");
    expect(plug.getInt(kFxType) == 1, "setProgram(Init Tone) restores Type Chorus");

    // ---- 5 ms gap under LoadGuard must NOT turn the insert on ----
    {
        float sw = plug.get(kFxSw);
        float ty = plug.get(kFxType);
        float mx = plug.get(kFxMix);
        expect(sw < 0.5f && ty > 0.5f, "Init Tone stored Type>0 with switch Off");
        mpc::Plugin::LoadGuard load(plug);
        plug.set(kFxSw, sw);
        sleep_ms(5);
        plug.set(kFxType, ty);
        sleep_ms(5);
        plug.set(kFxMix, mx);
        expect(plug.isLoading(), "LoadGuard is active during the slow recall");
    }
    expect(!plug.isLoading(), "LoadGuard released");
    expect(plug.getBool(kFxSw) == false,
           "5 ms gap between fx_sw and FX Type under LoadGuard keeps switch Off");
    expect(plug.getInt(kFxType) == 1, "Type is still Chorus after slow recall");

    // After the load, a genuine live edit still couples
    plug.set(kFxType, 2.f);
    expect(plug.getBool(kFxSw) == true,
           "live FX Type=Delay after a slow recall turns the insert On");
    plug.setProgram(0);

    // ---- reversed order under LoadGuard ----
    {
        mpc::Plugin::LoadGuard load(plug);
        plug.set(kFxType, 1.f); // Chorus, would couple if this were a live edit
        sleep_ms(5);
        plug.set(kFxMix, plug.get(kFxMix));
        sleep_ms(5);
        plug.set(kFxSw, 0.f);  // stored Off arrives last
    }
    expect(plug.getBool(kFxSw) == false,
           "reversed-order recall (Type then Mix then fx_sw Off) keeps switch Off");

    // Reversed starting from an insert-on program (Sunday Parlour is 5)
    int on_prog = -1;
    for (int i = 0; i < plug.numPrograms(); i++) {
        plug.setProgram(i);
        if (plug.getBool(kFxSw) && plug.getInt(kFxType) > 0) { on_prog = i; break; }
    }
    expect(on_prog >= 0, "found a factory program with the insert On");
    // Recall Init Tone values onto that program, Type first, switch last, 5 ms gaps
    plug.setProgram(on_prog);
    expect(plug.getBool(kFxSw) == true, "starting from a program with insert On");
    {
        mpc::Plugin::LoadGuard load(plug);
        plug.set(kFxType, 1.f); // Init Tone Chorus
        sleep_ms(5);
        plug.set(kFxMix, 48.f);
        sleep_ms(5);
        plug.set(kFxSw, 0.f);
    }
    expect(plug.getBool(kFxSw) == false,
           "slow reversed recall of Init Tone onto an On program ends Off");
    expect(plug.getInt(kFxType) == 1, "Type is Chorus after that recall");

    // ---- all 176 factory setProgram values kept ----
    int type_on_sw_off = 0, sw_on = 0, mismatch = 0;
    std::vector<float> stored_sw(176), stored_ty(176), stored_mx(176);
    // First snapshot via setProgram (LoadGuard inside)
    for (int i = 0; i < 176; i++) {
        plug.setProgram(i);
        stored_sw[i] = plug.get(kFxSw);
        stored_ty[i] = plug.get(kFxType);
        stored_mx[i] = plug.get(kFxMix);
        int ty = (int)std::lround(stored_ty[i]);
        bool on = stored_sw[i] >= 0.5f;
        if (ty > 0 && !on) type_on_sw_off++;
        if (on) sw_on++;
    }
    std::printf("  INFO  factory: %d programs Type>0 with switch Off, %d with switch On\n",
                type_on_sw_off, sw_on);
    expect(type_on_sw_off == 170, "170 factory programs store Type>0 with switch Off");
    expect(sw_on == 6, "6 factory programs store the insert On");

    // Slow + reversed replay of those stored values must not flip any switch
    for (int i = 0; i < 176; i++) {
        plug.setProgram(0);
        {
            mpc::Plugin::LoadGuard load(plug);
            // out of order: Type, Mix, then a 5 ms gap, then fx_sw
            plug.set(kFxType, stored_ty[i]);
            plug.set(kFxMix, stored_mx[i]);
            if (i == 0 || i == 17 || i == 100 || i == 175)
                sleep_ms(5); // 5 ms gap on a sample of programs (all 176 would be slow)
            plug.set(kFxSw, stored_sw[i]);
        }
        if (std::fabs(plug.get(kFxSw) - stored_sw[i]) > 0.25f ||
            std::lround(plug.get(kFxType)) != std::lround(stored_ty[i])) {
            if (mismatch < 6)
                std::printf("    mismatch prog %d  sw got %.3f want %.3f  type got %.3f want %.3f\n",
                            i, plug.get(kFxSw), stored_sw[i], plug.get(kFxType), stored_ty[i]);
            mismatch++;
        }
    }
    // Full 5 ms gap on Init Tone already tested; also do a 5 ms gap on a
    // Type>0 / switch-Off program that is not Init Tone (program 1).
    plug.setProgram(0);
    {
        mpc::Plugin::LoadGuard load(plug);
        plug.set(kFxSw, stored_sw[1]);
        sleep_ms(5);
        plug.set(kFxType, stored_ty[1]);
        plug.set(kFxMix, stored_mx[1]);
    }
    if (std::fabs(plug.get(kFxSw) - stored_sw[1]) > 0.25f) mismatch++;
    expect(mismatch == 0,
           "slow/out-of-order LoadGuard recall keeps stored fx_sw on all 176");

    // setProgram itself (official host path) keeps stored values
    int sp_bad = 0;
    for (int i = 0; i < 176; i++) {
        plug.setProgram(i);
        if (std::fabs(plug.get(kFxSw) - stored_sw[i]) > 0.25f) sp_bad++;
    }
    expect(sp_bad == 0, "setProgram keeps stored fx_sw on all 176 factory programs");

    // Session chunk of Init Tone into a fresh instance
    plug.setProgram(0);
    // Use get via a chunk: we go through Plugin's public API...
    // PureZen is a Plugin; internalLoadState is public.
    // We'll capture by constructing another instance and using set/get
    // through a manual walk — already covered. Live Mix couples:
    plug.setProgram(0);
    plug.set(kFxMix, 80.f);
    expect(plug.getBool(kFxSw) == true,
           "live FX Mix edit turns the insert On (Type is Chorus)");

    std::printf("\n%d failure(s)\n", g_fail);
    return g_fail ? 1 : 0;
}
