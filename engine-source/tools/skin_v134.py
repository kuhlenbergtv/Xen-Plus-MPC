#!/usr/bin/env python3
"""Xen Plus v1.3.4 skin transform: the BROWSE grid grows two categories.

v1.3.4 adds factory categories Acoustic (20) and Trap (21). The BROWSE
category grid was a 5x4 layout of 240x24 cells with a 21-step radio
group on the Category parameter (867); 22 categories do not fit that
geometry (a fifth row would land on the macro knob labels at y=460).
This transform, applied to the shipped v1.3.3 TUI.json:
  * reflows the grid to 6 columns x 4 rows of 198x24 cells at
    x = 24 + col*206, y = 348 + row*28 (same band, same rows);
  * grows the radio group 21 -> 23 on all 22 category buttons and on
    the User Samples button, whose buttonId moves 20 -> 22 (it is the
    step after the last factory category, as the engine's choice list
    appends it there; its step-20 Hide gate now resolves to Acoustic,
    which always exists, so the button stays hidden exactly as before
    until user samples exist -- when it then shows Trap, matching the
    engine's appended choice order);
  * appends the two new category buttons, built with skin_v132.py's
    own button() constructor, in browse order after FX/Atmos.
Q-Links.json is not opened. Round-trip formatting is asserted
byte-exact before any edit, exactly as in skin_v130..133.py.
"""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TUI_PATH = ROOT / "skins" / "TUI.json"
VIEW = "Parameter 873"
GATE_A = ["IndexedEnabling/0/2/" + VIEW]

GRID_ORDER = [0, 1, 18, 9, 3, 2, 10, 4, 6, 5, 17, 7, 19, 8, 14, 13, 11, 15,
              16, 12, 20, 21]  # v1.3.0 browse order + Acoustic, Trap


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


def cell_pos(pos):
    r, c = divmod(pos, 6)
    return 24 + c * 206, 348 + r * 28


def main():
    tui_raw = TUI_PATH.read_text(encoding="utf-8")
    tui = load(TUI_PATH)
    assert dump_tui(tui) in (tui_raw, tui_raw.rstrip("\n")), "TUI round-trip drift"
    assert "Show Overlay" not in tui_raw  # v1.3.3 census must stay 0

    tabs = tui["pageData"]["tabs"]
    assert [t["tabName"] for t in tabs] == ["BASIC", "BROWSE", "FX", "PARTIALS"]
    browse = tabs[1]
    comps = browse["componentDefinition"]["componentsData"]
    assert len(comps) == 105, len(comps)
    assert browse["qlinkBoundsData"] == ["0 0 0 0", "0 0 0 0"]

    # --- locate the 20 category buttons + user button by their art ------
    cat_btns = {}
    user_btn = None
    for i, comp in enumerate(comps):
        data = comp["componentData"]["data"]
        on = data.get("onImage", "")
        if on.startswith("catbrowse_") and on.endswith("_on.png"):
            idx = int(on[len("catbrowse_"):-len("_on.png")])
            cat_btns[idx] = (i, comp)
        elif on == "usercat_on.png":
            user_btn = (i, comp)
    assert sorted(cat_btns) == list(range(20)), sorted(cat_btns)
    assert user_btn is not None

    # --- reflow + group growth ------------------------------------------
    for pos, cat in enumerate(GRID_ORDER[:20]):
        _, comp = cat_btns[cat]
        x, y = cell_pos(pos)
        comp["bounds"]["bounds"] = "%d %d 198 24" % (x, y)
        comp["componentData"]["data"]["numButtonsInGroup"] = 23
        assert comp["componentData"]["data"]["buttonId"] == cat

    ui, ucomp = user_btn
    assert ucomp["componentData"]["data"]["buttonId"] == 20
    ucomp["componentData"]["data"]["buttonId"] = 22
    ucomp["componentData"]["data"]["numButtonsInGroup"] = 23
    assert ucomp["bounds"]["bounds"] == "894 292 232 24"  # unchanged spot

    # --- append the two new category buttons in browse order ------------
    new = []
    for pos, cat, nm in ((20, 20, "Acoustic"), (21, 21, "Trap")):
        x, y = cell_pos(pos)
        new.append(button("Cat " + nm,
                          "catbrowse_%d_on.png" % cat,
                          "catbrowse_%d_off.png" % cat,
                          cat, 23, 867, x, y, 198, 24, gates=GATE_A))
    comps[ui:ui] = new  # insert directly before the User Samples button
    assert len(comps) == 107, len(comps)

    out = dump_tui(tui)
    TUI_PATH.write_text(out + ("\n" if tui_raw.endswith("\n") else ""),
                        encoding="utf-8")
    print("skin_v134: grid 6x4 @198px, group 23, user buttonId 22,",
          "components 105 -> 107")


if __name__ == "__main__":
    main()
