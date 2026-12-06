#!/usr/bin/env python3
"""Xen Plus v1.3.2 skin transform: the BROWSE category/sound grid.

Starts from the shipped v1.3.1 skins (engine-source/skins/, byte-identical
to the v1.3.1 package) and changes exactly the BROWSE tab of TUI.json,
appending the approved two-state library grid (Wallace approved the staged
composites browse-stage-A/B, Dec 6 2026; geometry and palette are the
stage render's, tools/make_browse_grid_art.py):

State A (browse_view 873 == 0): a "SOUND LIBRARY - PICK A CATEGORY" Text
label, a 5x4 grid of category Buttons bound to the Category parameter
(867) as a 21-step radio group (buttonId = category index, art baked
with name + count, the v1.1.3 cat-button precedent), and a User Samples
button at the heading row (step 20; showWhenDataModelInvalid Hide -- the
21st choice step genuinely does not exist until user WAVs are loaded).

State B (browse_view 873 == 1): a "< CATEGORIES" back Button (lone
toggle on 873: visible only in state B, a tap flips back to state A), a
category-title Value label (895, engine renders "Name - N sounds"), a
page stepper (momentary triggers 876/877 + the page Value label 874),
and 16 sound slots. Each slot is four stacked instances: the tap Button
(slotcell art, radio input 875, buttonId = slot, group 16), the grey
name Value label (879+slot, engine renders "NN Name" from the real
program table -- never painted text), the cyan highlight Image (visible
only while slot_lit 878 == slot), and the dark name label over the
highlight. All components are plain always-shown instances; visibility
is only the IndexedEnabling view/slot gates -- no FilterEmptyStrings or
data-model Hide gates on the list keys or labels (the Gemini lesson).

Q-Links.json is NOT touched: Tab 2 already binds every Q-Link-class
control exactly once in reading order (Q1 transpose, Q2 level, Q3 rev
send, Q4 category, Q5 sound, Q6 program -- skin_v131.py). The grid's
controls are tap / momentary / view-state class, which this family
leaves unbound by design (the WRITE 640 and arrow 871/872 precedent).
The big knob keeps working: the PROGRAM knob card keeps acceptsHWFocus.

Everything else -- every other tab, definition, image, bounds and
binding -- is asserted unchanged. Round-trip formatting is asserted
byte-exact before any edit, exactly as in skin_v130/131.py.
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TUI_PATH = ROOT / "skins" / "TUI.json"
QL_PATH = ROOT / "skins" / "Q-Links.json"

VIEW = "Parameter 873"
GATE_A = ["IndexedEnabling/0/2/" + VIEW]
GATE_B = ["IndexedEnabling/1/2/" + VIEW]

# category index -> (name, count), and the approved grid order
CATS = {
    0: ("Init", 1), 1: ("Piano", 74), 2: ("Synth Pad", 107),
    3: ("Synth Lead", 72), 4: ("Bass", 101), 5: ("Brass", 17),
    6: ("Strings", 82), 7: ("Woodwind", 13), 8: ("Plucks", 67),
    9: ("Organ", 14), 10: ("Synth", 40), 11: ("Drums/Perc", 42),
    12: ("FX/Atmos", 17), 13: ("Choir/Vox", 67), 14: ("Bells/Mallets", 90),
    15: ("Arp", 14), 16: ("LoFi", 6), 17: ("SynBrass", 5),
    18: ("Keys/EP", 85), 19: ("Guitar", 12),
}
GRID_ORDER = [0, 1, 18, 9, 3, 2, 10, 4, 6, 5, 17, 7, 19, 8, 14, 13, 11, 15, 16, 12]
assert sum(c for _, c in CATS.values()) == 926
assert sorted(GRID_ORDER) == list(range(20))


def load(path):
    return json.loads(path.read_text(encoding="utf-8"))


def dump_tui(tui):
    return json.dumps(tui, indent=4, ensure_ascii=False)


def bounds(x, y, w, h, focus, invalid, gates=None):
    b = {"version": 2 if gates else 1,
         "acceptsHWFocus": focus,
         "showWhenDataModelInvalid": invalid,
         "whenVisible": "Always",
         "boundsType": "Absolute",
         "bounds": "%d %d %d %d" % (x, y, w, h)}
    if gates:
        b["additionalInvalidatingHandles"] = list(gates)
    return b


def button(name, on, off, bid, group, param, x, y, w, h, gates=None):
    return {
        "version": 2,
        "componentData": {
            "version": 1, "name": name, "type": "Button",
            "data": {"version": 2, "onImage": on, "offImage": off,
                     "buttonId": bid, "numButtonsInGroup": group,
                     "handleName": "Data", "gestureBehaviour": "Instant"}},
        "handle remapping": {"version": 1, "map": [
            {"key": "Data", "value": "Parameter %d" % param}]},
        "bounds": bounds(x, y, w, h, "Yes", "Hide", gates)}


def label(name, style, height, colour, just, x, y, w, h,
          param=None, text=None, gates=None):
    data = {"version": 1,
            "textStyle": {"version": 1,
                          "font": {"version": 1, "name": "Titillium Web",
                                   "style": style, "height": float(height)},
                          "colour": colour, "justification": just,
                          "case": "Original"},
            "type": "Text" if text is not None else "Value",
            "handleName": "Data"}
    if text is not None:
        data["text"] = text
    return {
        "version": 2,
        "componentData": {"version": 1, "name": name, "type": "Label",
                          "data": data},
        "handle remapping": {"version": 1, "map": (
            [{"key": "Data", "value": "Parameter %d" % param}]
            if param is not None else [])},
        "bounds": bounds(x, y, w, h, "No", "Show", gates)}


def image(name, img, x, y, w, h, gates):
    return {
        "version": 2,
        "componentData": {"version": 1, "name": name, "type": "Image",
                          "data": {"version": 2, "imageType": "Regular",
                                   "colour": "0", "image": img}},
        "handle remapping": {"version": 1, "map": []},
        "bounds": bounds(x, y, w, h, "No", "Show", gates)}


def main():
    tui_raw = TUI_PATH.read_text(encoding="utf-8")
    ql_raw = QL_PATH.read_text(encoding="utf-8")
    tui = load(TUI_PATH)

    # --- round-trip guards -------------------------------------------------
    assert dump_tui(tui) in (tui_raw, tui_raw.rstrip("\n")), "TUI round-trip drift"
    ql = load(QL_PATH)
    assert json.dumps(ql, indent=2, ensure_ascii=False) + "\n" == ql_raw, \
        "Q-Links round-trip drift"

    tabs = tui["pageData"]["tabs"]
    names = [t["tabName"] for t in tabs]
    assert names == ["BASIC", "BROWSE", "FX", "PARTIALS"], names
    before = {t["tabName"]: json.dumps(t["componentDefinition"], sort_keys=True)
              for t in tabs}
    browse = tabs[1]
    comps = browse["componentDefinition"]["componentsData"]
    assert len(comps) == 14, len(comps)
    assert browse["qlinkBoundsData"] == ["0 0 0 0", "0 0 0 0"]

    new = []
    # --- State A: category grid --------------------------------------------
    new.append(label("Browse heading", "Bold", 17, "ffC9CCCE",
                     "left verticallyCentred", 24, 292, 700, 32,
                     text="SOUND LIBRARY - PICK A CATEGORY", gates=GATE_A))
    for pos, cat in enumerate(GRID_ORDER):
        r, c = divmod(pos, 5)
        x, y = 24 + c * 248, 348 + r * 28
        nm, _ = CATS[cat]
        new.append(button("Cat " + nm,
                          "catbrowse_%d_on.png" % cat,
                          "catbrowse_%d_off.png" % cat,
                          cat, 21, 867, x, y, 240, 24, gates=GATE_A))
    new.append(button("Cat User Samples", "usercat_on.png", "usercat_off.png",
                      20, 21, 867, 894, 292, 232, 24, gates=GATE_A))

    # --- State B: sound grid ------------------------------------------------
    new.append(button("Back to categories", "back_on.png", "back_off.png",
                      1, 1, 873, 24, 292, 210, 32, gates=GATE_B))
    new.append(label("Category title", "Bold", 17, "ffC9CCCE",
                     "left verticallyCentred", 258, 292, 600, 32,
                     param=895, gates=GATE_B))
    new.append(button("Page prev", "pageprev.png", "pageprev.png",
                      1, 1, 876, 990, 292, 32, 24, gates=GATE_B))
    new.append(label("Page num", "Bold", 17, "ff1BD1CF",
                     "horizontallyCentred verticallyCentred",
                     1026, 292, 56, 24, param=874, gates=GATE_B))
    new.append(button("Page next", "pagenext.png", "pagenext.png",
                      1, 1, 877, 1086, 292, 32, 24, gates=GATE_B))
    for s in range(16):
        r, c = divmod(s, 4)
        x, y = 24 + c * 310, 348 + r * 28
        lit = GATE_B + ["IndexedEnabling/%d/17/Parameter 878" % s]
        new.append(button("Slot %d" % (s + 1), "slotcell.png", "slotcell.png",
                          s, 16, 875, x, y, 302, 24, gates=GATE_B))
        new.append(label("Slot %d name" % (s + 1), "SemiBold", 14, "ffC9CCCE",
                         "left verticallyCentred", x + 12, y, 290, 24,
                         param=879 + s, gates=GATE_B))
        new.append(image("Slot %d lit" % (s + 1), "slothl.png",
                         x, y, 302, 24, gates=lit))
        new.append(label("Slot %d name lit" % (s + 1), "SemiBold", 14,
                         "ff062A2C", "left verticallyCentred",
                         x + 12, y, 290, 24, param=879 + s, gates=lit))

    comps.extend(new)
    assert len(comps) == 14 + 22 + 5 + 64, len(comps)

    # --- nothing else moved --------------------------------------------------
    for t in tabs:
        if t["tabName"] == "BROWSE":
            continue
        assert json.dumps(t["componentDefinition"], sort_keys=True) == \
            before[t["tabName"]], t["tabName"]
    assert browse["qlinkBoundsData"] == ["0 0 0 0", "0 0 0 0"]

    TUI_PATH.write_text(dump_tui(tui), encoding="utf-8")
    print("skin_v132: BROWSE +%d instances (22 state A, %d state B); "
          "Q-Links.json untouched; other tabs asserted unchanged"
          % (len(new), len(new) - 22))


if __name__ == "__main__":
    sys.exit(main())
