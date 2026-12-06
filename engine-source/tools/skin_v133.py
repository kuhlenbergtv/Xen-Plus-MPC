#!/usr/bin/env python3
"""Xen Plus v1.3.3 skin transform: no knob overlay, ever (fleet ruling).

Wallace's standing rule (the "Match glue comp" class, Dec 6 2026): no
Generic Knob Overlay import and no Double Click / Enter Pressed -> Show
Overlay actions anywhere -- knobs drag only. The shipped v1.3.2 skin
still carried the construction inherited from the v1.2.10-era base skin:
the Generic Knob Overlay import plus 12 Show Overlay actions, two each
(Double Click + Enter Pressed) on the six knob-card definitions
knobCard, compactKnobCard, headerKnobCard, largeCompactKnobCard,
largeHeaderKnobCard and macroKnobCard. These are exactly the 2 failures
tools/no_popup_test.py reports on the shipped skin (skin_v130.py even
asserted the count of 12 as preserved). The family's own NP card
variants (compactKnobCardNP, macroKnobCardNP) already carry the correct
form and are asserted untouched.

This transform removes every Show Overlay action (each affected def
keeps exactly its Mouse Down -> Q-Link action) and drops the overlay
import (importFiles []). Nothing else -- no instance, bounds, binding,
image or other definition -- is touched, and Q-Links.json is not
opened. Round-trip formatting is asserted byte-exact before any edit,
exactly as in skin_v130/131/132.py.
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TUI_PATH = ROOT / "skins" / "TUI.json"

CARDS = ("knobCard", "compactKnobCard", "headerKnobCard",
         "largeCompactKnobCard", "largeHeaderKnobCard", "macroKnobCard")
NP_CARDS = ("compactKnobCardNP", "macroKnobCardNP")
OVERLAY_IMPORT = "/usr/share/Akai/Content/Synths/Generic/Generic Knob Overlay.json"


def load(path):
    return json.loads(path.read_text(encoding="utf-8"))


def dump_tui(tui):
    return json.dumps(tui, indent=4, ensure_ascii=False)


def main():
    tui_raw = TUI_PATH.read_text(encoding="utf-8")
    tui = load(TUI_PATH)

    # --- round-trip guard (formatting must reproduce the shipped bytes) ---
    assert dump_tui(tui) in (tui_raw, tui_raw.rstrip("\n")), "TUI round-trip drift"
    assert tui_raw.count("Show Overlay") == 12, tui_raw.count("Show Overlay")

    page = tui["pageData"]
    cdef = page["componentDefinitions"]
    assert cdef["importFiles"] == [OVERLAY_IMPORT], cdef["importFiles"]
    defs = {kv["key"]: kv["value"]
            for kv in cdef["localComponentDefinitions"]}

    before = json.dumps(page, sort_keys=True)

    removed = 0
    for name in CARDS:
        d = defs[name]
        acts = d["actions"]
        assert [(a["onAction"], a["handler"]) for a in acts] == [
            ("Mouse Down", "Q-Link"),
            ("Double Click", "Show Overlay"),
            ("Enter Pressed", "Show Overlay")], (name, acts)
        assert all(a["additionalData"] == "knob overlay"
                   for a in acts if a["handler"] == "Show Overlay")
        d["actions"] = [a for a in acts if a["handler"] != "Show Overlay"]
        assert [(a["onAction"], a["handler"]) for a in d["actions"]] == [
            ("Mouse Down", "Q-Link")]
        removed += 2
    assert removed == 12, removed

    # the NP variants already carry the no-popup form: untouched
    for name in NP_CARDS:
        assert [(a["onAction"], a["handler"]) for a in defs[name]["actions"]] == [
            ("Mouse Down", "Q-Link")], name

    cdef["importFiles"] = []

    out = dump_tui(tui)
    assert "Show Overlay" not in out and "knob overlay" not in out
    assert "Generic Knob Overlay" not in out

    # --- nothing else moved: re-parse and diff structurally ---------------
    after = json.loads(out)["pageData"]
    assert json.dumps(after["tabs"], sort_keys=True) == \
        json.dumps(json.loads(before)["tabs"], sort_keys=True)
    assert json.dumps(after["replacementStrings"], sort_keys=True) == \
        json.dumps(json.loads(before)["replacementStrings"], sort_keys=True)
    old_defs = {kv["key"]: kv["value"] for kv in
                json.loads(before)["componentDefinitions"]["localComponentDefinitions"]}
    new_defs = {kv["key"]: kv["value"] for kv in
                after["componentDefinitions"]["localComponentDefinitions"]}
    assert set(old_defs) == set(new_defs)
    for name in old_defs:
        if name in CARDS:
            continue
        assert json.dumps(old_defs[name], sort_keys=True) == \
            json.dumps(new_defs[name], sort_keys=True), name

    TUI_PATH.write_text(out, encoding="utf-8")
    print("skin_v133: removed 12 Show Overlay actions from 6 knob-card defs "
          "(each keeps Mouse Down -> Q-Link); Generic Knob Overlay import "
          "dropped; tabs, replacementStrings and all other defs asserted "
          "unchanged; Q-Links.json untouched")


if __name__ == "__main__":
    sys.exit(main())
