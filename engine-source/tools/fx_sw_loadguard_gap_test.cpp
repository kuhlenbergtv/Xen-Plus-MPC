// LoadGuard gap: a per-parameter host recall that happens *outside*
// setProgram / internalLoadState (no loading flag) currently auto-enables
// FX through the Type/Mix coupling and overrides a stored fx_sw=Off.
//
// This test reproduces that gap (it fails on v0.9.5) and, with the
// proposed fix, keeps stored fx_sw through an unguarded delayed recall
// while live Type/Mix edits still couple.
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
static const int kVol = 0;

static void process_n(PureZen& p, int n=4) {
    std::vector<float> L(128,0), R(128,0);
    for (int i=0;i<n;i++) {
        float* outs[2] = { L.data(), R.data() };
        mpc::ProcessContext ctx{};
        ctx.outputs = outs; ctx.numOutputs = 2; ctx.numInputs = 0;
        ctx.numFrames = 128; ctx.sampleRate = 44100.0;
        p.process(ctx);
    }
}

// Host-style recall: write one parameter at a time with no LoadGuard.
// `gap_ms` is the pause between writes (0 = a tight walk).
static void host_recall_fx(PureZen& p, float sw, float ty, float mx,
                           int order /*0=sw,ty,mx  1=ty,mx,sw  2=ty,sw,mx*/,
                           int gap_ms) {
    auto go = [&](int idx, float v) {
        p.set(idx, v);
        if (gap_ms > 0) sleep_ms(gap_ms);
    };
    if (order == 0) { go(kFxSw, sw); go(kFxType, ty); go(kFxMix, mx); }
    else if (order == 1) { go(kFxType, ty); go(kFxMix, mx); go(kFxSw, sw); }
    else { go(kFxType, ty); go(kFxSw, sw); go(kFxMix, mx); }
}

int main() {
    if (!std::getenv("MPC_PLUGIN_FOLDER"))
        ::setenv("MPC_PLUGIN_FOLDER",
                 "/workspace/purezen-mpc/plugins/PureZen", 0);

    PureZen plug;
    plug.prepare(44100.0, 128);

    // ---- live edits still couple (must keep working with the fix) ----
    plug.setProgram(0);
    expect(plug.getInt(kFxType) == 1, "Init Tone FX Type is Chorus");
    expect(plug.getBool(kFxSw) == false, "Init Tone FX switch is Off after setProgram");
    plug.set(kFxType, 2.f);
    expect(plug.getBool(kFxSw) == true,
           "live FX Type=Delay turned the insert On");
    plug.set(kFxType, 0.f);
    expect(plug.getBool(kFxSw) == false,
           "live FX Type=Off turned the insert Off");
    plug.setProgram(0);
    plug.set(kFxMix, 80.f);
    expect(plug.getBool(kFxSw) == true,
           "live FX Mix edit turned the insert On");
    plug.setProgram(0);

    // Snapshot Init Tone stored values (Type>0, switch Off).
    float init_sw = plug.get(kFxSw);
    float init_ty = plug.get(kFxType);
    float init_mx = plug.get(kFxMix);
    expect(init_sw < 0.5f && init_ty > 0.5f,
           "Init Tone stores Type>0 with switch Off");

    // =====================================================================
    // THE GAP: unguarded per-param recall, 5 ms pauses, no isLoading().
    // Host writes fx_sw=Off, then Type=Chorus (same stored values).
    // On v0.9.5 the Type write is treated as a live edit and turns the
    // insert On, overriding the stored (and just-restored) fx_sw=Off.
    // =====================================================================
    {
        plug.setProgram(0);
        expect(plug.getBool(kFxSw) == false && plug.getInt(kFxType) == 1,
               "starting the unguarded recall from Init Tone");
        expect(!plug.isLoading(), "no LoadGuard is active for the host walk");
        plug.set(kFxSw, init_sw);          // explicit Off
        sleep_ms(5);
        plug.set(kFxType, init_ty);        // Chorus — couples On in v0.9.5
        sleep_ms(5);
        plug.set(kFxMix, init_mx);
        expect(plug.getInt(kFxType) == 1, "Type is still Chorus after unguarded recall");
        expect(plug.getBool(kFxSw) == false,
               "unguarded 5 ms recall (fx_sw then Type then Mix) keeps switch Off");
    }

    // Same walk, starting from a factory program whose insert is On, so
    // Type/Mix values actually change. Order: fx_sw Off, gap, Type Chorus.
    int on_prog = -1;
    for (int i = 0; i < plug.numPrograms(); i++) {
        plug.setProgram(i);
        if (plug.getBool(kFxSw) && plug.getInt(kFxType) > 0) { on_prog = i; break; }
    }
    expect(on_prog >= 0, "found a factory program with the insert On");
    {
        plug.setProgram(on_prog);
        expect(plug.getBool(kFxSw) == true, "starting from a program with insert On");
        expect(!plug.isLoading(), "no LoadGuard is active");
        plug.set(kFxSw, 0.f);
        sleep_ms(5);
        plug.set(kFxType, init_ty);
        sleep_ms(5);
        plug.set(kFxMix, init_mx);
        expect(plug.getBool(kFxSw) == false,
               "unguarded recall of Init Tone onto an On program (fx_sw first) ends Off");
        expect(plug.getInt(kFxType) == 1, "Type is Chorus after that recall");
    }

    // Index-order walk of a handful of params around the FX group, as a
    // host would do when restoring a full snapshot with no chunk / no guard.
    // Volume, fx_sw (19), Type (20), Mix (23) — Init Tone values, 5 ms gaps.
    {
        plug.setProgram(on_prog); // insert currently On
        expect(!plug.isLoading(), "no LoadGuard for the index-order walk");
        plug.set(kVol, plug.get(kVol)); // whatever is current; then Init values
        sleep_ms(5);
        plug.set(kFxSw, init_sw);
        sleep_ms(5);
        plug.set(kFxType, init_ty);
        sleep_ms(5);
        plug.set(kFxMix, init_mx);
        expect(plug.getBool(kFxSw) == false,
               "index-order unguarded walk (Vol, fx_sw, Type, Mix) keeps switch Off");
    }

    // All 176 factory programs: unguarded fx_sw → Type → Mix walk of the
    // *stored* values, starting from Init Tone, must keep stored fx_sw.
    // 5 ms gap on a sample of programs; the rest are a tight walk.
    int mismatch = 0;
    std::vector<float> stored_sw(176), stored_ty(176), stored_mx(176);
    for (int i = 0; i < 176; i++) {
        plug.setProgram(i);
        stored_sw[i] = plug.get(kFxSw);
        stored_ty[i] = plug.get(kFxType);
        stored_mx[i] = plug.get(kFxMix);
    }
    for (int i = 0; i < 176; i++) {
        plug.setProgram(0);
        int gap = (i == 0 || i == 1 || i == 17 || i == on_prog || i == 175) ? 5 : 0;
        host_recall_fx(plug, stored_sw[i], stored_ty[i], stored_mx[i],
                       /*order=*/0, gap);
        if (std::fabs(plug.get(kFxSw) - stored_sw[i]) > 0.25f ||
            std::lround(plug.get(kFxType)) != std::lround(stored_ty[i])) {
            if (mismatch < 8)
                std::printf("    mismatch prog %d  sw got %.3f want %.3f  "
                            "type got %.3f want %.3f\n",
                            i, plug.get(kFxSw), stored_sw[i],
                            plug.get(kFxType), stored_ty[i]);
            mismatch++;
        }
    }
    std::printf("  INFO  unguarded fx_sw-first recall mismatches: %d / 176\n",
                mismatch);
    expect(mismatch == 0,
           "unguarded fx_sw-then-Type recall keeps stored fx_sw on all 176");

    // After an unguarded recall has settled, a genuine live Type/Mix
    // edit must still couple. Wait past any short pin window the fix
    // may use so this is a real live gesture, not a mid-recall write.
    plug.setProgram(0);
    host_recall_fx(plug, init_sw, init_ty, init_mx, 0, 5);
    expect(plug.getBool(kFxSw) == false,
           "unguarded Init Tone recall ended Off before the live-edit check");
    sleep_ms(80);
    process_n(plug, 4);
    plug.set(kFxType, 2.f);
    expect(plug.getBool(kFxSw) == true,
           "live FX Type=Delay after an unguarded recall turns the insert On");
    plug.set(kFxType, 0.f);
    expect(plug.getBool(kFxSw) == false,
           "live FX Type=Off after an unguarded recall turns the insert Off");
    plug.setProgram(0);
    sleep_ms(80);
    plug.set(kFxMix, 90.f);
    expect(plug.getBool(kFxSw) == true,
           "live FX Mix edit after an unguarded recall turns the insert On");

    std::printf("\n%d failure(s)\n", g_fail);
    return g_fail ? 1 : 0;
}
