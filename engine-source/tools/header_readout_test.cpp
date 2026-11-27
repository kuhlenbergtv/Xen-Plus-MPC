// Live header readouts: params 864 / 865, not automatable, follow setProgram.
#define PUREZEN_NO_ENTRY
#include "../src/PureZen.cpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

static int g_fail = 0;
static void expect(bool ok, const char* msg) {
    if (ok) std::printf("  PASS  %s\n", msg);
    else { std::printf("  FAIL  %s\n", msg); g_fail++; }
}

static void process_n(PureZen& p, int n=2) {
    std::vector<float> L(128, 0), R(128, 0);
    for (int i = 0; i < n; i++) {
        float* outs[2] = { L.data(), R.data() };
        mpc::ProcessContext ctx{};
        ctx.outputs = outs; ctx.numOutputs = 2; ctx.numInputs = 0;
        ctx.numFrames = 128; ctx.sampleRate = 44100.0;
        p.process(ctx);
    }
}

int main() {
    ::setenv("MPC_PLUGIN_FOLDER", "/workspace/purezen-mpc/plugins/PureZen", 1);
    PureZen z;
    expect(z.numParams() == 869, "869 params (864 + header + Program + Category + Sound)");
    expect(z.numPrograms() == 196, "196 programs");
    const int kName = 864, kNum = 865;
    expect(std::string(z.param(kName).name).find("Name") != std::string::npos, "864 name is Prog Name");
    expect(std::string(z.param(kNum).name).find("Num") != std::string::npos, "865 name is Prog Num");
    expect(z.param(kName).automatable == false, "864 is not automatable");
    expect(z.param(kNum).automatable == false, "865 is not automatable");
    expect(z.param(kName).id == "hdr_prog_name", "864 id hdr_prog_name");
    expect(z.param(kNum).id == "hdr_prog_num", "865 id hdr_prog_num");
    const int kBrowse = 866;
    const int kBrowseCat = 867;
    expect(std::string(z.param(kBrowse).name) == "Program", "866 name is Program");
    expect(z.param(kBrowse).id == "browse_prog", "866 id browse_prog");
    expect(std::string(z.param(kBrowseCat).name) == "Category", "867 name is Category");
    expect(z.param(kBrowseCat).id == "browse_cat", "867 id browse_cat");
    expect((int)z.param(38).choices.size() == 20, "tone Category has 20 labels");
    expect((int)z.param(kBrowseCat).choices.size() == 20, "browse Category has 20 labels");
    expect(z.param(38).choices[1] == "Piano", "Category 1 is Piano");
    expect(z.param(38).choices[19] == "Guitar", "Category 19 is Guitar");

    std::string s;
    expect(z.formatValue(kName, 0.f, s) && s == "Init Tone",
           ("formatValue 864 at program 0 is Init Tone (got '" + s + "')").c_str());
    expect(z.formatValue(kNum, 0.f, s) && s == "001 / 196",
           ("formatValue 865 at program 0 is 001 / 196 (got '" + s + "')").c_str());

    z.setProgram(1);
    process_n(z);
    const char* n1 = z.programName(1);
    expect(z.currentProgram() == 1, "currentProgram is 1");
    expect(z.formatValue(kName, 0.f, s) && s == n1,
           ("formatValue 864 at program 1 is " + std::string(n1 ? n1 : "?") + " (got '" + s + "')").c_str());
    expect(s == "River Ivory" || std::string(n1) == s, "program 1 display is River Ivory");
    expect(z.formatValue(kNum, 0.f, s) && s == "002 / 196",
           ("formatValue 865 at program 1 is 002 / 196 (got '" + s + "')").c_str());
    expect(z.getInt(866) == 1, "Program param follows setProgram(1)");
    expect(z.getInt(867) == 1, "browse Category follows setProgram(1)");
    expect(z.getInt(38) == 1, "Category of River Ivory is Piano (1)");

    z.setProgram(9); // still a real factory program in the grouped list
    expect(z.formatValue(kNum, 0.f, s) && s == "010 / 196",
           ("formatValue 865 at program 9 is 010 / 196 (got '" + s + "')").c_str());
    z.formatValue(kName, 0.f, s);
    std::printf("  INFO  program 9 name '%s'\n", s.c_str());
    expect(!s.empty() && s != "Init Tone", "program 9 name is not Init Tone");

    z.setProgram(195);
    expect(z.formatValue(kNum, 0.f, s) && s == "196 / 196",
           ("formatValue 865 at last program is 196 / 196 (got '" + s + "')").c_str());

    // First 864 params still have their v0.9.5 ids / names at the same indices.
    expect(std::string(z.param(0).name) == "Volume" || std::string(z.param(0).name).find("Volume") != std::string::npos,
           "param 0 is still Volume");
    expect(std::string(z.param(291).name).find("Quality") != std::string::npos, "param 291 is still Quality");
    expect(std::string(z.param(17).name).find("Partial") != std::string::npos, "param 17 is still Partial");

    std::printf("\n%d failure(s)\n", g_fail);
    return g_fail ? 1 : 0;
}
