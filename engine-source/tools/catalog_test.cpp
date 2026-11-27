// v1.0.0 library organisation: every wave and program has a category,
// programs are grouped in browse order, names stay unique, recategorised
// programs keep their original short name.
#define PUREZEN_NO_ENTRY
#include "../src/PureZen.cpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <vector>

static int g_fail = 0;
static void expect(bool ok, const char* msg) {
    if (ok) std::printf("  PASS  %s\n", msg);
    else { std::printf("  FAIL  %s\n", msg); g_fail++; }
}

using namespace purezen;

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

    expect(kNumWaveGroups == 82, "82 wave groups");
    expect((int)(sizeof(kWaveGroupCats) / sizeof(kWaveGroupCats[0])) == 82,
           "kWaveGroupCats covers every wave group");
    expect(kNumCats == 20, "20 program categories");
    expect(std::strcmp(kCatNames[0], "Init") == 0, "cat 0 Init");
    expect(std::strcmp(kCatNames[1], "Piano") == 0, "cat 1 Piano (was Keys)");
    expect(std::strcmp(kCatNames[19], "Guitar") == 0, "cat 19 Guitar is appended");

    int wave_used[20] = {};
    int wave_bad = 0;
    for (int i = 0; i < kNumWaveGroups; ++i) {
        int c = kWaveGroupCats[i];
        if (c < 0 || c >= kNumCats) { wave_bad++; continue; }
        wave_used[c]++;
    }
    expect(wave_bad == 0, "every wave group has a valid category");

    const auto& waves = namesWave();
    expect((int)waves.size() == 82, "namesWave has 82 prefixed labels");
    int prefix_bad = 0;
    for (int i = 0; i < kNumWaveGroups; ++i) {
        const std::string want = std::string(catName(kWaveGroupCats[i])) + ": " + kWaveGroupNames[i];
        if (waves[(size_t)i] != want) prefix_bad++;
    }
    expect(prefix_bad == 0, "wave display names are Category: Group");

    const auto& fac = factory();
    expect((int)fac.size() == 196, "196 factory programs (v1.1.2 had 200; 4 near-duplicates removed in v1.1.3)");
    std::set<std::string> names;
    int last_rank = -1, order_bad = 0, cat_bad = 0, uncat = 0;
    int counts[20] = {};
    for (const auto& pr : fac) {
        if (!pr.name || !pr.name[0]) uncat++;
        if (pr.cat_index < 0 || pr.cat_index >= kNumCats) cat_bad++;
        else {
            counts[pr.cat_index]++;
            if (pr.tone.category != pr.cat_index) cat_bad++;
            if (std::strcmp(pr.category, catName(pr.cat_index)) != 0) cat_bad++;
        }
        names.insert(pr.name ? pr.name : "");
        if (&pr - fac.data() == 173) last_rank = -1; // v1.1.0 block sorts on its own
        int r = catBrowseRank(pr.cat_index);
        if (r < last_rank) order_bad++;
        last_rank = r;
    }
    expect(uncat == 0, "every program has a name");
    expect(cat_bad == 0, "every program has a valid category matching its tone");
    expect(order_bad == 0, "programs are grouped in category browse order");
    expect((int)names.size() == 196, "program names are unique");

    // Recategorised programs keep their short names and new categories.
    auto find_pr = [&](const char* n) -> const FactoryPreset* {
        for (const auto& pr : fac) if (pr.name && std::strcmp(pr.name, n) == 0) return &pr;
        return nullptr;
    };
    const char* moved[][2] = {
        {"Ledger Clavi", "Keys/EP"},
        {"Harpsichord Study", "Keys/EP"},
        {"Steel Porch", "Guitar"},
        {"Worn Six-String", "Guitar"},
        {"Thumb And Wire", "Guitar"},
        {"Strumstick Porch", "Guitar"},
    };
    int move_bad = 0;
    for (auto& row : moved) {
        const auto* pr = find_pr(row[0]);
        if (!pr || std::strcmp(pr->category, row[1]) != 0) {
            std::printf("  INFO  recategorise %s -> got %s\n", row[0],
                        pr ? pr->category : "(missing)");
            move_bad++;
        }
    }
    expect(move_bad == 0, "six recategorised programs landed in Keys/EP or Guitar");

    expect(fac[0].name && std::strcmp(fac[0].name, "Init Tone") == 0, "program 0 is Init Tone");
    expect(fac[1].name && std::strcmp(fac[1].name, "River Ivory") == 0, "program 1 is still River Ivory");
    expect(fac[1].cat_index == 1, "River Ivory is Piano");

    std::printf("  INFO  program counts by category:\n");
    for (int r = 0; r < kNumCats; ++r) {
        int c = kCatBrowseOrder[r];
        std::printf("    %-16s programs %3d  waves %3d\n", kCatNames[c], counts[c], wave_used[c]);
    }

    // Plugin wiring: Category jump and Program param.
    PureZen z;
    expect(z.numParams() == 869, "plugin has 869 params (868 + lib_sound Sound knob)");
    expect(z.numPrograms() == 196, "plugin has 196 programs");
    expect(std::string(z.programName(0)) == "Init Tone", "VST name 0 is Init Tone");
    expect(std::string(z.programName(1)) == "River Ivory", "VST name 1 is River Ivory (unprefixed)");
    expect(z.param(866).choices.size() == 196, "Program menu has 196 labels");
    expect(z.param(866).choices[1] == "Piano: River Ivory", "Program 1 label is Piano: River Ivory");

    z.setProgram(1);
    process_n(z);
    expect(z.getInt(38) == 1, "setProgram(River Ivory) sets Category Piano");
    expect(z.getInt(866) == 1, "setProgram syncs Program param");

    // Jump: Category -> first Guitar program (Steel Porch).
    const int g0 = firstProgramInCategory(19);
    expect(g0 >= 0 && std::strcmp(fac[(size_t)g0].name, "Steel Porch") == 0,
           "first Guitar program is Steel Porch");
    z.set(867, 19.f);
    expect(z.currentProgram() == g0, "live Category Guitar jumps to Steel Porch");
    expect(std::string(z.programName(z.currentProgram())) == "Steel Porch",
           "after jump the program name is Steel Porch");

    // Same-category change does not jump away.
    z.setProgram(g0 + 1);
    int stay = z.currentProgram();
    z.set(867, 19.f);
    expect(z.currentProgram() == stay, "Category re-applied at current cat does not jump");
    process_n(z, 8);
    expect(z.getInt(866) == stay, "Program param follows current after no-jump");
    expect(z.getInt(867) == 19, "browse Category stays Guitar");

    // Tone metadata (param 38) must not jump — otherwise a host that
    // recalls parameters one-by-one would wipe a just-restored session.
    z.setProgram(0);
    process_n(z, 8);
    z.set(38, 19.f);
    expect(z.currentProgram() == 0, "tone Category 38 does not call setProgram");
    expect(z.getInt(38) == 19, "tone Category 38 still stores the new index");

    // Program menu selects by index.
    z.set(866, 1.f);
    expect(z.currentProgram() == 1, "Program param selects River Ivory");

    std::printf("\n%d failure(s)\n", g_fail);
    return g_fail ? 1 : 0;
}
