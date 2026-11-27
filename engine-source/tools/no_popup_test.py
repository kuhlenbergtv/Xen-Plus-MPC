#!/usr/bin/env python3
"""No pop-ups, ever (AC3 Technologies rule, 2026-11-14).

Fails if the skin can open any overlay window or list:
  * any 'Show Overlay' action (menu overlay, knob overlay, anything)
  * any MenuOverlay, KnobOverlay or ComboBox component, or the text
    'menu overlay' / 'MenuOverlay' / 'ComboBox' anywhere in TUI.json
  * any plugin-drawn pick list: a full-screen panel hidden behind an
    IndexedEnabling handle, pop_* list art, or a 'Toggle Switch' that
    opens a '... List' parameter (with the plugin .so: no param named '* List')
and checks every choice that appears on a page is operable in place: either a
row of radio buttons covering every choice (button ids 0..n-1, group n), or a
stepped knob with a Value readout.
With --qlinks it also checks the Q-Link layout against Q-Links.json: every
on-screen control (knob, slider, button) sits wholly inside one Q-Link cell
(row strip from the tab's qlinkBoundsData x one of four 320 px columns) and
that cell's Q-Link drives the same parameter; every mapped Q-Link has its
control or readout in its own cell.
(Shared AC3 Technologies test, from Acoustic Guitar v1.3.6.)
usage: no_popup_test.py skins_dir [plugin.so] [--tabs N] [--qlinks]"""
import json, os, re, sys

argv = sys.argv[1:]
tabs_want = None
if "--tabs" in argv:
    i = argv.index("--tabs")
    tabs_want = int(argv[i + 1])
    del argv[i:i + 2]
args = [a for a in argv if not a.startswith("--")]
skins = args[0]
so = args[1] if len(args) > 1 else None
fails = 0
def check(ok, msg):
    global fails
    print("  %s  %s" % ("PASS" if ok else "FAIL", msg))
    fails += 0 if ok else 1

raw = open(os.path.join(skins, "TUI.json"), encoding="utf-8").read()
def pairs_hook(p):
    d = {}
    for k, v in p:
        d.setdefault(k, v)
    return d
tui = json.loads(raw, object_pairs_hook=pairs_hook)["pageData"]
defs = {kv["key"]: kv["value"] for kv in tui["componentDefinitions"]["localComponentDefinitions"]}
repl = {int(r["key"].split()[1]): r["value"] for r in tui.get("replacementStrings", [])
        if r["key"].startswith("Parameter ")}
tabs = tui["tabs"]

print("no_popup_test  %s" % skins)
if tabs_want is not None:
    check(len(tabs) == tabs_want, "exactly %d full-screen pages (found %d)" % (tabs_want, len(tabs)))

for word in ("Show Overlay", "MenuOverlay", "menu overlay", "KnobOverlay", "ComboBox"):
    n = raw.count(word)
    check(n == 0, "no %r anywhere in TUI.json (found %d)" % (word, n))
pop_imgs = sorted(set(re.findall(r'"(pop_[^"]+\.png)"', raw)))
check(not pop_imgs, "no pick-list art (pop_*.png) referenced%s" % (": " + ", ".join(pop_imgs[:4]) if pop_imgs else ""))

# walk every tab with handle remapping
info = {}      # param -> {"buttons": {(id, n)}, "knob": bool, "value": bool, "toggle": bool}
problems = []
def P(h):
    m = re.match(r"Parameter (\d+)$", str(h or ""))
    return int(m.group(1)) if m else None
def slot(p):
    return info.setdefault(p, {"buttons": set(), "knob": False, "value": False, "toggle": False})

def walk(comp, hmap, where, tab_name):
    cd = comp.get("componentData", {})
    t = cd.get("type")
    data = cd.get("data") or {}
    rm = {m["key"]: m["value"] for m in (comp.get("handle remapping") or {}).get("map", [])}
    local = dict(hmap)
    for k, v in rm.items():
        local[k] = hmap.get(v, v)
    b = comp.get("bounds") or {}
    inv = b.get("additionalInvalidatingHandles") or []
    try:
        x, y, w, h = [float(v) for v in str(b.get("bounds", "0 0 0 0")).split()]
    except ValueError:
        w = h = 0
    if any("IndexedEnabling" in s for s in inv) and w >= 1000 and h >= 450:
        problems.append("%s/%s: a full-screen panel hidden behind %s (a pick list)" % (where, cd.get("name"), inv[0]))
    if t in ("MenuOverlay", "KnobOverlay", "ComboBox"):
        problems.append("%s: %s component" % (where, t))
    if t in defs:
        d = defs[t]
        for a in d.get("actions", []):
            if a.get("handler") == "Show Overlay":
                problems.append("%s/%s: Show Overlay %s" % (where, t, a.get("additionalData")))
            if a.get("handler") == "Toggle Switch":
                p = P(local.get(a.get("handleName"), a.get("handleName")))
                if p is not None:
                    slot(p)["toggle"] = True
        for ch in d.get("componentsData", []):
            walk(ch, local, where + "/" + str(cd.get("name")), tab_name)
        return
    handle = local.get(data.get("handleName", "Data"), data.get("handleName", "Data"))
    if t == "Label" and data.get("type") == "Value":
        handle = local.get("Data")
    p = P(handle)
    if p is None:
        return
    s = slot(p)
    if t == "Button":
        s["buttons"].add((int(data.get("buttonId", 0)), int(data.get("numButtonsInGroup", 1))))
    elif t == "Knob":
        s["knob"] = True
    elif t == "Label" and data.get("type") == "Value":
        s["value"] = True

for tab in tabs:
    cdef = tab["componentDefinition"]
    for comp in cdef.get("componentsData", []):
        walk(comp, {}, tab.get("tabName", "?"), tab.get("tabName", "?"))
check(not problems, "no overlay or pick-list components%s" % ("" if not problems else ":\n        " + "\n        ".join(problems[:12])))

names = {}
if so:
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import mpc_host as M
    hh = M.Host(so)
    names = {i: hh.name(i) for i in range(hh.num_params())}
    lists = [n for n in names.values() if n.endswith(" List")]
    check(not lists, "no '* List' pick-list parameters in the plugin (%d found)" % len(lists))

toggled_lists = [p for p, s in info.items() if s["toggle"] and names.get(p, "").endswith(" List")]
check(not toggled_lists, "no Toggle Switch opens a list parameter")

# every on-page choice is operable in place
bad = []
readouts = []
for p, s in sorted(info.items()):
    if p not in repl:
        continue
    n = len(repl[p])
    ids = {i for i, g in s["buttons"] if g == n}
    radio = ids == set(range(n))
    stepped = s["knob"] and s["value"]
    two_state_toggle = n == 2 and len(s["buttons"]) == 1 and list(s["buttons"])[0][1] == 1
    readout = s["value"] and not s["buttons"] and not s["knob"] and not s["toggle"]
    if readout:
        readouts.append("%d %s" % (p, names.get(p, "")))
        continue
    if not (radio or stepped or two_state_toggle):
        bad.append("Parameter %d %s (%d choices): buttons %s knob %s value %s"
                   % (p, names.get(p, ""), n, sorted(s["buttons"]), s["knob"], s["value"]))
check(not bad, "every on-page choice is a full button row or a stepped knob with a value readout%s"
      % ("" if not bad else ":\n        " + "\n        ".join(bad)))
print("  INFO  %d choice parameters on the pages, %d as button rows, %d as stepped knobs"
      % (sum(1 for p in info if p in repl),
         sum(1 for p, s in info.items() if p in repl and s["buttons"]),
         sum(1 for p, s in info.items() if p in repl and s["knob"])))
if readouts:
    print("  INFO  read-only value readouts (not controls): " + ", ".join(readouts))
if "--qlinks" in sys.argv:
    ql = json.load(open(os.path.join(skins, "Q-Links.json"), encoding="utf-8"))
    qmap = {(t["Tab"], t.get("SubTab", 1)): t["Q-Links"] for t in ql["Screen Mode Q-Links"]["map"]}
    CONTROL_TYPES = ("Knob", "Slider", "Button")
    def leaf_kinds(t):
        """Leaf widget types inside a component type (recursively)."""
        if t not in defs:
            return {t}
        out = set()
        for ch in defs[t].get("componentsData", []):
            out |= leaf_kinds(ch["componentData"].get("type"))
        return out
    misplaced, unmapped, orphan = [], [], []
    for ti, tab in enumerate(tabs, start=1):
        strips = []
        for b in tab.get("qlinkBoundsData", []):
            x, y, w, h = [float(v) for v in b.split()]
            strips.append((y, y + h))
        qm = qmap.get((ti, 1), {})
        seen = {}
        for comp in tab["componentDefinition"].get("componentsData", []):
            cd = comp["componentData"]
            rm = {m["key"]: m["value"] for m in (comp.get("handle remapping") or {}).get("map", [])}
            p = P(rm.get("Data"))
            if p is None:
                continue
            x, y, w, h = [float(v) for v in comp["bounds"]["bounds"].split()]
            kinds = leaf_kinds(cd.get("type"))
            is_control = bool(kinds & set(CONTROL_TYPES))
            cells = set()
            for ri, (y0, y1) in enumerate(strips):
                if y < y1 and y + h > y0:
                    for col in range(4):
                        if x < (col + 1) * 320 and x + w > col * 320:
                            cells.add((ri, col))
            for (ri, col) in cells:
                seen.setdefault(13 + col - 4 * ri, set()).add(p)
            if not is_control:
                continue
            if len(cells) != 1:
                misplaced.append("%s/%s spans %d Q-Link cells" % (tab["tabName"], cd.get("name"), len(cells)))
                continue
            ri, col = cells.pop()
            y0, y1 = strips[ri]
            inside = x >= col * 320 and x + w <= (col + 1) * 320 and y >= y0 and y + h <= y1
            q = 13 + col - 4 * ri
            if not inside:
                misplaced.append("%s/%s is not wholly inside Q-Link %d's cell" % (tab["tabName"], cd.get("name"), q))
            if qm.get("Q-Link %d" % q, -1) != p:
                unmapped.append("%s/%s (param %d) is in Q-Link %d's cell, which drives %s"
                                % (tab["tabName"], cd.get("name"), p, q, qm.get("Q-Link %d" % q, -1)))
        for k, v in qm.items():
            if v is None or v < 0:
                continue
            q = int(k.split()[1])
            if v not in seen.get(q, set()):
                orphan.append("%s: %s drives param %d but nothing for it is drawn in its cell" % (tab["tabName"], k, v))
    check(not misplaced, "every control sits wholly inside one Q-Link cell%s" % ("" if not misplaced else ":\n        " + "\n        ".join(misplaced)))
    check(not unmapped, "every control's cell Q-Link drives that control%s" % ("" if not unmapped else ":\n        " + "\n        ".join(unmapped)))
    check(not orphan, "every mapped Q-Link has its control in its cell%s" % ("" if not orphan else ":\n        " + "\n        ".join(orphan)))
    check(len(qmap) == len(tabs), "Q-Links.json has a map for each of the %d pages (found %d)" % (len(tabs), len(qmap)))

print("\n%s  (%d failure%s)" % ("ALL PASSED" if not fails else "FAILED", fails, "" if fails == 1 else "s"))
sys.exit(1 if fails else 0)
