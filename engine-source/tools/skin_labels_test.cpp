// v1.1.1: every skin menu (TUI.json "Parameter N" replacement strings) must
// list exactly as many labels as the param has choices, and the Program
// menu labels must match the live program list. v1.1.0 shipped 176 skin
// labels for a 200-choice Program param.
//   skin_labels_test           run the check
//   skin_labels_test --dump    print the Program menu labels (one per line)
#include "../src/PureZen.cpp"
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

static int fails = 0;
static void expect(bool ok, const std::string& what) {
    std::printf("  %s  %s\n", ok ? "PASS" : "FAIL", what.c_str());
    if (!ok) ++fails;
}

int main(int argc, char** argv) {
    PureZen z;
    if (argc > 1 && std::string(argv[1]) == "--dump") {
        for (const auto& s : z.param(866).choices) std::printf("%s\n", s.c_str());
        return 0;
    }
    std::string here = __FILE__;
    here = here.substr(0, here.find_last_of('/') + 1);
    const std::string skin = (argc > 1) ? argv[1] : here + "../skins/TUI.json";
    std::ifstream f(skin);
    std::stringstream ss; ss << f.rdbuf();
    const std::string js = ss.str();
    expect(!js.empty(), "skins/TUI.json readable");
    int menus = 0;
    size_t pos = js.find("\"replacementStrings\"");
    expect(pos != std::string::npos, "TUI.json has replacementStrings");
    // The block ends at the first "]" that closes the list of objects.
    size_t end = pos;
    { int depth = 0; bool str = false;
      for (end = js.find('[', pos); end < js.size(); ++end) {
          char c = js[end];
          if (str) { if (c == '\\') ++end; else if (c == '"') str = false; continue; }
          if (c == '"') str = true;
          else if (c == '[') ++depth;
          else if (c == ']' && --depth == 0) break;
      } }
    while ((pos = js.find("\"Parameter ", pos)) != std::string::npos && pos < end) {
        pos += 11;
        const int idx = std::atoi(js.c_str() + pos);
        size_t a = js.find('[', pos);
        if (a == std::string::npos) break;
        std::vector<std::string> labels;
        size_t i = a + 1;
        while (i < js.size() && js[i] != ']') {
            if (js[i] == '"') {
                std::string s; ++i;
                while (i < js.size() && js[i] != '"') { if (js[i] == '\\') ++i; s += js[i++]; }
                labels.push_back(s);
            }
            ++i;
        }
        ++menus;
        if (idx < 0 || idx >= z.numParams()) { expect(false, "skin menu for param " + std::to_string(idx) + " exists"); continue; }
        const auto& ch = z.param(idx).choices;
        if (ch.empty()) continue; // int/bool params with display words (Partial, On/Off)
        expect(labels.size() == ch.size(),
               "param " + std::to_string(idx) + " (" + z.param(idx).name + "): skin labels " +
               std::to_string(labels.size()) + " == choices " + std::to_string(ch.size()));
        if (idx == 866) {
            int bad = 0;
            for (size_t k = 0; k < labels.size() && k < ch.size(); ++k) if (labels[k] != ch[k]) ++bad;
            expect(bad == 0, "Program menu skin labels match the live program list (" + std::to_string(bad) + " differ)");
        }
    }
    expect(menus == 8, "found the skin label lists (8 menus; v1.1.3 has no list page) (" + std::to_string(menus) + ")");
    std::printf("Results: %d failed\n", fails);
    return fails ? 1 : 0;
}
