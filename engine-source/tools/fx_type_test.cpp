// v0.9.3: a live FX Type / FX Mix edit turns the insert on; program load does not.
#define PUREZEN_NO_ENTRY
#include "../src/PureZen.cpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

static int g_fail = 0;
static void expect(bool c, const char* msg) {
    if (c) std::printf("  PASS  %s\n", msg);
    else { std::printf("  FAIL  %s\n", msg); ++g_fail; }
}

static float db(float v) { return v > 1e-12f ? 20.f * std::log10(v) : -200.f; }
static float peak(const std::vector<float>& L, const std::vector<float>& R) {
    float p = 0;
    for (size_t i = 0; i < L.size(); i++) {
        p = std::max(p, std::fabs(L[i]));
        p = std::max(p, std::fabs(R[i]));
    }
    return p;
}
static double maxabs(const std::vector<float>& A, const std::vector<float>& B) {
    double m = 0;
    for (size_t i = 0; i < A.size(); i++) m = std::max(m, (double)std::fabs(A[i] - B[i]));
    return m;
}

static void render(PureZen& plug, std::vector<float>& L, std::vector<float>& R,
                   int frames = 44100) {
    L.assign(frames, 0); R.assign(frames, 0);
    mpc::MidiEvent evs[2];
    evs[0] = mpc::MidiEvent::noteOn(0, 60, 100, 0);
    evs[1] = mpc::MidiEvent::noteOff(0, 60, 22016);
    for (int i = 0; i < frames; i += 128) {
        int n = (i + 128 <= frames) ? 128 : frames - i;
        float* outs[2] = { L.data() + i, R.data() + i };
        mpc::ProcessContext ctx{};
        ctx.outputs = outs;
        ctx.numOutputs = 2;
        ctx.numInputs = 0;
        ctx.numFrames = n;
        ctx.sampleRate = 44100.0;
        // Only inject MIDI on the first block (note on) and the mid-way block.
        mpc::MidiEvent local[2];
        int ne = 0;
        if (i == 0) { local[ne] = evs[0]; local[ne].sampleOffset = 0; ne++; }
        if (i <= 22016 && i + n > 22016) {
            local[ne] = evs[1];
            local[ne].sampleOffset = 22016 - i;
            ne++;
        }
        ctx.midi = local;
        ctx.numMidiEvents = ne;
        plug.process(ctx);
    }
}

int main() {
    ::setenv("MPC_PLUGIN_FOLDER",
             "/workspace/purezen-mpc/plugins/PureZen", 1);

    const int kFxSw = 19, kFxType = 20, kFxMix = 23;

    PureZen plug;
    plug.prepare(44100.0, 128);
    plug.setProgram(0);

    expect(plug.getInt(kFxType) == 1,
           "Init Tone FX Type is Chorus");
    expect(plug.getBool(kFxSw) == false,
           "Init Tone FX switch stays Off after setProgram (load does not couple)");

    std::vector<float> L0, R0, L1, R1, L2, R2, L3, R3;
    render(plug, L0, R0);
    expect(peak(L0, R0) > 1e-4f, "Init Tone (switch Off) produced sound");
    std::printf("  INFO  Init Tone dry peak %.2f dBFS, FX=%s Type=%d Mix=%.0f\n",
                db(peak(L0, R0)), plug.getBool(kFxSw) ? "On" : "Off",
                plug.getInt(kFxType), plug.get(kFxMix));

    // Live edit: set FX Type to Delay. This must turn the switch On
    // and change the output.
    plug.set(kFxType, 2.f);
    expect(plug.getInt(kFxType) == 2, "FX Type is now Delay");
    expect(plug.getBool(kFxSw) == true,
           "live FX Type=Delay turned the insert switch On");
    render(plug, L1, R1);
    double d1 = maxabs(L0, L1);
    double d1r = maxabs(R0, R1);
    std::printf("  INFO  after Delay  peak %.2f dBFS  max|d| vs dry L=%.6g R=%.6g\n",
                db(peak(L1, R1)), d1, d1r);
    expect(d1 > 1e-4 || d1r > 1e-4,
           "Init Tone output changes when FX Type is set to Delay");

    // Live edit: FX Type Off turns the switch Off.
    plug.set(kFxType, 0.f);
    expect(plug.getInt(kFxType) == 0, "FX Type is now Off");
    expect(plug.getBool(kFxSw) == false,
           "live FX Type=Off turned the insert switch Off");

    // Back to Chorus via FX Type, then FX Mix also couples On.
    plug.setProgram(0);
    expect(plug.getBool(kFxSw) == false,
           "reloading Init Tone restores FX switch Off (stored value)");
    // Compare reload render to the first dry render — same program, same switch.
    // Voices / RNG may make this not bit-identical across a setProgram cycle
    // if Analog is involved; Init Tone analog=0. We just check switch + type.
    expect(plug.getInt(kFxType) == 1, "reloaded Init Tone FX Type is Chorus");

    plug.set(kFxMix, 80.f);
    expect(plug.getBool(kFxSw) == true,
           "live FX Mix edit turned the insert switch On (type is Chorus, not Off)");
    render(plug, L2, R2);
    expect(maxabs(L0, L2) > 1e-4 || maxabs(R0, R2) > 1e-4,
           "Init Tone output changes when FX Mix is moved (switch now On, Chorus)");

    // A factory program that already has the insert on must keep it on,
    // and a program that has it off must keep it off, through setProgram.
    // Find one of each by scanning programs if needed. Harbor Glass etc.
    // We only need to prove setProgram does not flip the stored switch.
    // Init Tone (off) already proven. Pick a known-on factory: many pads
    // set fx_sw true. Program 1 is River Ivory — check whatever we get.
    int found_on = -1;
    for (int i = 0; i < plug.numPrograms(); i++) {
        plug.setProgram(i);
        if (plug.getBool(kFxSw) && plug.getInt(kFxType) > 0) { found_on = i; break; }
    }
    expect(found_on >= 0, "at least one factory program has the insert on");
    if (found_on >= 0) {
        int ty = plug.getInt(kFxType);
        plug.setProgram(0);
        plug.setProgram(found_on);
        expect(plug.getBool(kFxSw) == true
               && plug.getInt(kFxType) == ty,
               "reloading a factory program with insert On keeps the stored switch");
        std::printf("  INFO  factory program %d (%s) Type=%d switch On after reload\n",
                    found_on, plug.programName(found_on), ty);
    }

    std::printf("\n%d failure(s)\n", g_fail);
    return g_fail ? 1 : 0;
}
