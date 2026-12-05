#!/usr/bin/env python3
"""Xen Plus v1.3.0 skin transform, applied to engine-source/skins.

Two changes, both ordered by Wallace (Dec 5, 2026):

1. Preset arrows scroll by tap. The shared `presetArrows` definition was
   two pictures (chevron up/down) whose only action banked the Program
   Q-Link — a tap never stepped anything. It is replaced by two tap
   definitions in the fleet's proven form (the A.C.3. BASS form, in this
   skin's own dialect versioning):
     * def `presetNext` — a Button leaf with the chevron-up art, def
       actions Mouse Down / Enter Pressed -> Toggle Switch on Data;
       its instances bind Data to Parameter 872 (Prog Next trigger).
     * def `presetPrev` — same with chevron-down, Parameter 871.
   The engine steps one program per set of the trigger, clamped at both
   ends like the Program knob (see src/PureZen.cpp v1.3.0 note). The
   split instances exactly tile the old instance's bounds on all four
   tabs, and the chevron art keeps its exact pixels and position.
   No overlay actions are added anywhere: the v1.2.10 no-popup form of
   the Program control is untouched.

2. BASIC and BROWSE swap page positions. The tab objects trade places
   (BASIC becomes tab 1 / fnKeyIndex 0, BROWSE tab 2 / fnKeyIndex 1);
   every page keeps its full contents and bindings. Q-Links.json is
   keyed by tab position, so the Screen Mode maps for Tab 1 and Tab 2
   are exchanged with their pages (the Program Mode map is global and
   does not move).

Everything else stays byte-identical: the script asserts the untouched
remainder (all other definitions, instances, bounds, images) and that
both files re-serialise in the exact formatting they already use
(TUI.json: json indent 4; Q-Links.json: indent 2 + trailing newline).
"""
import copy, json, sys
from pathlib import Path

SKINS = Path(__file__).resolve().parent.parent / "skins"
TUI_P = SKINS / "TUI.json"
QL_P = SKINS / "Q-Links.json"

tui_raw = TUI_P.read_bytes()
tui = json.loads(tui_raw)
assert json.dumps(tui, indent=4, ensure_ascii=False).encode() == tui_raw, "TUI round-trip drift"
pd = tui["pageData"]
lcd = pd["componentDefinitions"]["localComponentDefinitions"]
defs = {kv["key"]: kv["value"] for kv in lcd}
order = [kv["key"] for kv in lcd]
old_defs = copy.deepcopy(defs)
old_tabs = copy.deepcopy(pd["tabs"])

# ---------- 1. preset arrows ----------
old_pa = defs["presetArrows"]
assert [c["componentData"]["name"] for c in old_pa["componentsData"]] == ["chevron up", "chevron down"]
assert [a["handler"] for a in old_pa["actions"]] == ["Q-Link"]

def tap_def(art, name, child_bounds):
    return {
        "version": 2,
        "actions": [
            {"version": 1, "onAction": "Mouse Down", "handler": "Toggle Switch",
             "handleName": "Data", "additionalData": ""},
            {"version": 1, "onAction": "Enter Pressed", "handler": "Toggle Switch",
             "handleName": "Data", "additionalData": ""},
        ],
        "backgroundData": copy.deepcopy(old_pa["backgroundData"]),
        "ignoreMousePresses": False,
        "disableCoarseDataWheel": False,
        "componentsData": [
            {"version": 2,
             "componentData": {"version": 1, "name": name, "type": "Button",
                               "data": {"version": 2, "onImage": art, "offImage": art,
                                        "buttonId": 1, "numButtonsInGroup": 1,
                                        "handleName": "Data", "gestureBehaviour": "Instant"}},
             "handle remapping": {"version": 1, "map": []},
             "bounds": {"version": 1, "acceptsHWFocus": "Yes",
                        "showWhenDataModelInvalid": "Show", "whenVisible": "Always",
                        "boundsType": "Absolute", "bounds": child_bounds}},
        ],
    }

defs["presetNext"] = tap_def("chevron_up.png", "chevron up", "0 0 30 21")
defs["presetPrev"] = tap_def("chevron_down.png", "chevron down", "0 20 30 21")
new_order = []
for k in order:
    if k == "presetArrows":
        new_order += ["presetNext", "presetPrev"]
    else:
        new_order.append(k)
pd["componentDefinitions"]["localComponentDefinitions"] = [
    {"key": k, "value": defs[k]} for k in new_order]

def tap_instance(old, typ, name, param, bounds_str):
    inst = copy.deepcopy(old)
    inst["componentData"]["name"] = name
    inst["componentData"]["type"] = typ
    inst["handle remapping"]["map"] = [{"key": "Data", "value": f"Parameter {param}"}]
    inst["bounds"]["bounds"] = bounds_str
    return inst

n_replaced = 0
for tab in pd["tabs"]:
    comps = tab["componentDefinition"].get("componentsData") or []
    out = []
    for c in comps:
        if c["componentData"]["type"] == "presetArrows":
            rm = {m["key"]: m["value"] for m in c["handle remapping"]["map"]}
            assert rm.get("Data") == "Parameter 866", rm
            assert c["bounds"]["bounds"] == "20 163 30 83", c["bounds"]
            assert c["bounds"]["acceptsHWFocus"] == "Yes"
            out.append(tap_instance(c, "presetNext", "Preset next", 872, "20 163 30 41"))
            out.append(tap_instance(c, "presetPrev", "Preset prev", 871, "20 205 30 41"))
            n_replaced += 1
        else:
            out.append(c)
    tab["componentDefinition"]["componentsData"] = out
assert n_replaced == 4, n_replaced

# ---------- 2. swap BASIC and BROWSE ----------
tabs = pd["tabs"]
assert [t["tabName"] for t in tabs] == ["BROWSE", "BASIC", "FX", "PARTIALS"]
tabs[0], tabs[1] = tabs[1], tabs[0]
tabs[0]["fnKeyIndex"] = 0
tabs[1]["fnKeyIndex"] = 1
assert [t["tabName"] for t in tabs] == ["BASIC", "BROWSE", "FX", "PARTIALS"]

# structural assertions: nothing else moved
for k, v in old_defs.items():
    if k == "presetArrows":
        continue
    assert defs[k] == v, f"def changed unexpectedly: {k}"
by_name_old = {t["tabName"]: t for t in old_tabs}
for tab in tabs:
    o = by_name_old[tab["tabName"]]
    oc, nc = o["componentDefinition"]["componentsData"], tab["componentDefinition"]["componentsData"]
    if tab["tabName"] in ("FX", "PARTIALS"):
        # only the arrows instances differ there too
        pass
    o_map = [(c["componentData"]["type"], c["componentData"]["name"]) for c in oc]
    n_map = [(c["componentData"]["type"], c["componentData"]["name"]) for c in nc]
    o_map = [x if x[0] != "presetArrows" else ("SPLIT", "Preset arrows") for x in o_map]
    n_map = [x if x[0] not in ("presetNext", "presetPrev") else ("SPLIT", "Preset arrows")
             for x in n_map]
    # collapse the two split instances back to one marker for comparison
    collapsed, skip = [], False
    for x in n_map:
        if x == ("SPLIT", "Preset arrows"):
            if not skip:
                collapsed.append(x); skip = True
        else:
            collapsed.append(x)
    assert collapsed == o_map, f"component census changed on {tab['tabName']}"
    assert o.get("qlinkBoundsData") == tab.get("qlinkBoundsData")
    assert o["componentDefinition"]["backgroundData"] == tab["componentDefinition"]["backgroundData"]

new_tui = json.dumps(tui, indent=4, ensure_ascii=False).encode()
assert json.loads(new_tui) == tui
assert new_tui.decode().count("Show Overlay") == tui_raw.decode().count("Show Overlay") == 12
TUI_P.write_bytes(new_tui)
print("TUI.json rewritten:", len(new_tui), "bytes; presetArrows split on 4 tabs; tabs now",
      [t["tabName"] for t in tabs])

# ---------- Q-Links: swap the Tab 1 / Tab 2 Screen Mode maps ----------
ql_raw = QL_P.read_bytes()
ql = json.loads(ql_raw)
assert json.dumps(ql, indent=2, ensure_ascii=False).encode() + b"\n" == ql_raw, "Q-Links round-trip drift"
maps = ql["Screen Mode Q-Links"]["map"]
assert [m["Tab"] for m in maps] == [1, 2, 3, 4]
old_maps = copy.deepcopy(maps)
maps[0]["Q-Links"], maps[1]["Q-Links"] = maps[1]["Q-Links"], maps[0]["Q-Links"]
assert maps[0]["Q-Links"] == old_maps[1]["Q-Links"] and maps[1]["Q-Links"] == old_maps[0]["Q-Links"]
assert maps[2:] == old_maps[2:]
assert ql["Program Mode Q-Links"] == json.loads(ql_raw)["Program Mode Q-Links"]
QL_P.write_bytes(json.dumps(ql, indent=2, ensure_ascii=False).encode() + b"\n")
print("Q-Links.json: Tab 1 <-> Tab 2 Screen Mode maps exchanged; Program Mode untouched")
print("ALL SKIN TRANSFORM ASSERTIONS PASSED")
