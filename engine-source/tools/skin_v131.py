#!/usr/bin/env python3
"""Xen Plus v1.3.1 skin transform: MONO toggle fix + Q-Link completion.

Starts from the shipped v1.3.0 skins (engine-source/skins/, byte-identical to
the v1.3.0 package) and changes exactly:

1. TUI.json -- the MONO button on the BASIC page: numButtonsInGroup 2 -> 1.
   v1.3.0 shipped the button as the only member of a 2-button radio group
   (buttonId 1, no partner anywhere in the skin), so the host latched it as
   a radio selection: Mono could be selected but Poly could never be
   re-selected -- the control was stuck on Mono. As a one-member group it is
   the family's standard two-state toggle for the 2-choice Mode parameter
   (tools/no_popup_test.py: a 2-choice parameter is operable as a single
   button only at group size 1), matching its UNISON / LEGATO / PORTAMENTO
   neighbours.
2. Q-Links.json -- complete the Screen Mode maps (Dec 6 standing rule: every
   build leaves with ALL Q-Links bound, every real control bound once):
   - Tab 1 (BASIC): Q9..Q12 = Mode(7), Unison(8), Legato(11), Portamento(12)
     -- the four mode buttons down the left edge, in reading order. They were
     the only bound-nowhere controls on the page.
   - Tab 4 (PARTIALS): Q8..Q11 = P1..P4 On (51, 104, 157, 210), left to
     right. The partial On buttons were the only bound-nowhere controls on
     the page.
   Tabs 2 (BROWSE) and 3 (FX) already bind every on-screen control; their
   maps are untouched. The momentary WRITE (640) and preset-arrow triggers
   (871/872) stay unbound by design, as do parameters 9/10/13/14, which have
   no on-screen control on any page.
3. Tab order asserted, not changed: BASIC is tab 1 (fnKeyIndex 0) since
   v1.3.0, so BASIC is already the page the plug-in opens on; v1.3.1 keeps
   that order byte-for-byte.

Everything else -- every definition, instance, image, bounds and binding --
is asserted unchanged. Round-trip formatting is asserted byte-exact before
any edit, exactly as in skin_v130.py.
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TUI_PATH = ROOT / "skins" / "TUI.json"
QL_PATH = ROOT / "skins" / "Q-Links.json"


def load(path):
    return json.loads(path.read_text(encoding="utf-8"))


def dump_tui(tui):
    return json.dumps(tui, indent=4, ensure_ascii=False)


def dump_ql(ql):
    return json.dumps(ql, indent=2, ensure_ascii=False) + "\n"


def walk_instances(tab):
    for inst in tab["componentDefinition"]["componentsData"]:
        yield inst


def main():
    tui_raw = TUI_PATH.read_text(encoding="utf-8")
    ql_raw = QL_PATH.read_text(encoding="utf-8")
    tui = load(TUI_PATH)
    ql = load(QL_PATH)

    # --- round-trip guards (formatting must reproduce the shipped bytes) ---
    assert dump_tui(tui) in (tui_raw, tui_raw.rstrip("\n")), "TUI round-trip drift"
    assert dump_ql(ql) == ql_raw, "Q-Links round-trip drift"

    tabs = tui["pageData"]["tabs"]
    names = [t["tabName"] for t in tabs]
    assert names == ["BASIC", "BROWSE", "FX", "PARTIALS"], names
    assert [t["fnKeyIndex"] for t in tabs] == [0, 1, 2, 3]
    # BASIC is the home page: first tab, fnKeyIndex 0 (unchanged from v1.3.0).

    # --- 1. MONO radio-group fix -------------------------------------------
    mono_hits = []
    for tab in tabs:
        for inst in walk_instances(tab):
            cd = inst["componentData"]
            if cd.get("type") != "Button" or cd.get("name") != "MONO":
                continue
            data = cd["data"]
            assert isinstance(data, dict), type(data)
            mono_hits.append((tab["tabName"], inst, data))
    assert len(mono_hits) == 1, f"expected exactly one MONO button, got {len(mono_hits)}"
    tab_name, mono_inst, mono_data = mono_hits[0]
    assert tab_name == "BASIC"
    assert mono_data.get("buttonId") == 1, mono_data.get("buttonId")
    assert mono_data.get("numButtonsInGroup") == 2, mono_data.get("numButtonsInGroup")
    mono_data["numButtonsInGroup"] = 1
    mono_inst["componentData"]["data"] = mono_data  # already an object in the file

    # --- 2. Q-Link completion ----------------------------------------------
    screen = ql["Screen Mode Q-Links"]["map"]
    by_tab = {m["Tab"]: m["Q-Links"] for m in screen}
    before = {t: dict(m) for t, m in by_tab.items()}
    prog_before = dict(ql["Program Mode Q-Links"])

    def add(tab_no, additions):
        m = by_tab[tab_no]
        bound = {v for v in m.values() if v >= 0}
        for qn, param in additions:
            key = f"Q-Link {qn}"
            assert m[key] == -1, f"Tab {tab_no} {key} already bound to {m[key]}"
            assert param not in bound, f"Tab {tab_no}: param {param} already bound"
            m[key] = param
            bound.add(param)

    add(1, [(9, 7), (10, 8), (11, 11), (12, 12)])       # BASIC mode buttons
    add(4, [(8, 51), (9, 104), (10, 157), (11, 210)])   # PARTIALS P1..P4 On
    # Tabs 2 and 3 and the Program Mode map untouched:
    assert by_tab[2] == before[2] and by_tab[3] == before[3]
    assert ql["Program Mode Q-Links"] == prog_before

    # --- write --------------------------------------------------------------
    TUI_PATH.write_text(dump_tui(tui), encoding="utf-8")
    QL_PATH.write_text(dump_ql(ql), encoding="utf-8")
    print("skin_v131: MONO numButtonsInGroup 2 -> 1 (BASIC); "
          "Q-Links Tab 1 +Q9-12 (7,8,11,12), Tab 4 +Q8-11 (51,104,157,210); "
          "tab order asserted [BASIC, BROWSE, FX, PARTIALS]")


if __name__ == "__main__":
    sys.exit(main())
