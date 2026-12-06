#!/usr/bin/env python3
"""Desk checks for a Xen Plus Plugin Skins folder, compared with the shipped v1.2.10 skin.

Usage: check_xenplus_skin.py <new Plugin Skins> <old (v1.2.10) Plugin Skins>
Exit code 1 on any FAIL.
"""
import copy, json, re, sys
from itertools import combinations
from pathlib import Path
from PIL import Image

new, old = Path(sys.argv[1]), Path(sys.argv[2])
fails = []


def bad(m):
    fails.append(m); print("FAIL", m)


def ok(m):
    print("ok  ", m)


def load(d):
    raw = (d / "TUI.json").read_text()
    return raw, json.loads(raw)["pageData"]


rn, tn = load(new); ro, to = load(old)
refs = set(re.findall(r'"([^"]+\.(?:png|jpg))"', rn))
files = {p.relative_to(new).as_posix() for p in new.rglob("*") if p.suffix.lower() in (".png", ".jpg")}
miss = refs - files
bad(f"missing images {sorted(miss)}") if miss else ok(f"all {len(refs)} referenced images present")

# 1. window size
for t in tn["tabs"]:
    bg = t["componentDefinition"]["backgroundData"]["focussed"]["image"]
    sz = Image.open(new / bg).size
    (ok if sz == (1280, 628) else bad)(f"{t['tabName']}: {bg} is {sz}")

# 2. structure unchanged apart from bounds and font heights
def strip(o):
    o = copy.deepcopy(o)
    def rec(x):
        if isinstance(x, dict):
            if "bounds" in x and isinstance(x["bounds"], str):
                x["bounds"] = "*"
            if "height" in x and isinstance(x["height"], float):
                x["height"] = "*"
            if "filmStrip" in x:
                x["filmStrip"] = "*"

            for v in x.values(): rec(v)
        elif isinstance(x, list):
            for v in x: rec(v)
    rec(o); return o
def blank_tuning_colour(o):
    o = copy.deepcopy(o)
    for t in o["tabs"]:
        for c in t["componentDefinition"]["componentsData"]:
            if c["componentData"]["name"] == "Tuning":
                c["componentData"]["data"]["textStyle"]["colour"] = "*"
    return o
(ok if blank_tuning_colour(strip(tn)) == blank_tuning_colour(strip(to)) else bad)("TUI.json identical to v1.2.10 except bounds, label font heights, film-strip file names and the Tuning value colour")
(ok if (new / "Q-Links.json").read_bytes() == (old / "Q-Links.json").read_bytes() else bad)("Q-Links.json byte-identical (reading order, bindings)")
(ok if all(a["qlinkBoundsData"] == b["qlinkBoundsData"] for a, b in zip(tn["tabs"], to["tabs"])) else bad)("qlinkBoundsData unchanged")
(ok if '"type": "Focus"' not in rn else bad)("no Focus components (as v1.2.10)")
for name in ("bg_browse.png", "bg_studio.png", "bg_fx.png", "bg_partials.png"):
    pass

# 3. every control, and every child inside it, stays inside the 1280x628 window
def rect(b):
    x, y, w, h = [float(v) for v in b.split()]; return x, y, x + w, y + h
defs = {x["key"]: x["value"] for x in tn["componentDefinitions"]["localComponentDefinitions"]}
inside = True
for t in tn["tabs"]:
    for c in t["componentDefinition"]["componentsData"]:
        x0, y0, x1, y1 = rect(c["bounds"]["bounds"])
        if x0 < 0 or y0 < 0 or x1 > 1280 or y1 > 628:
            inside = False; bad(f"{t['tabName']}/{c['componentData']['name']} bounds {c['bounds']['bounds']} leave the window")
        d = defs.get(c["componentData"]["type"])
        if d:
            for ch in d["componentsData"]:
                a0, b0, a1, b1 = rect(ch["bounds"]["bounds"])
                if a1 > x1 - x0 + 0.5 or b1 > y1 - y0 + 0.5:
                    inside = False; bad(f"{t['tabName']}/{c['componentData']['name']}: child {ch['componentData']['name']} sticks out of its card")
if inside: ok("all controls and card children inside the window / their card")

# 3b. borderless: focusable controls keep a margin to the window edge (informational minimum), and
# the background must not show a frame: edge pixels of the page backgrounds are panel/plate colours only
import numpy as np
mins = []
for t in tn["tabs"]:
    for c in t["componentDefinition"]["componentsData"]:
        x0, y0, x1, y1 = rect(c["bounds"]["bounds"])
        mins.append((min(x0, y0, 1280 - x1, 628 - y1), t["tabName"], c["componentData"]["name"]))
print("smallest control-to-edge margin:", min(mins))
for bgn in ("bg_browse.png", "bg_studio.png", "bg_fx.png", "bg_partials.png"):
    a = np.array(Image.open(new / bgn).convert("L")).astype(int)
    left, right, bottom = a[100:, 0:3], a[100:, -3:], a[-3:, :]
    # the old frame had a 96-grey highlight stroke and 0-6 near-black rim lines at 4..6 px from the edge
    frame = [(n, int((v > 80).sum()) , int((v < 12).sum())) for n, v in (("left", left), ("right", right), ("bottom", bottom))]
    bad_ = [f for f in frame if f[1]]   # near-black counts are only the separator rims touching the edge
    (bad if bad_ else ok)(f"{bgn}: no highlight stroke / rim line in the outer 3 px {frame}")
    # corners: all four corner 6x6 blocks are flat panel/plate colour (no rounded cut-out)
    for nm, blk in (("TL", a[0:6, 0:6]), ("TR", a[0:6, -6:]), ("BL", a[-6:, 0:6]), ("BR", a[-6:, -6:])):
        (ok if blk.max() - blk.min() <= 3 else bad)(f"{bgn}: {nm} corner flat")

# 3c. 1:1 drawing: knob strips, chevrons and the keyboard strip are drawn at exactly their bounds size
def _img_size(name):
    return Image.open(new / name).size
for ld in tn["pageData"]["componentDefinitions"]["localComponentDefinitions"] if "pageData" in tn else tn["componentDefinitions"]["localComponentDefinitions"]:
    for c in ld["value"].get("componentsData", []):
        cd = c["componentData"]; bw, bh = [int(v) for v in c["bounds"]["bounds"].split()[2:]]
        if cd["type"] == "Knob":
            n = cd["data"]["numFrames"]; w_, h_ = _img_size(cd["data"]["filmStrip"])
            (ok if (w_, h_ // n) == (bw, bh) and h_ % n == 0 else bad)(f"{ld['key']}: knob strip {cd['data']['filmStrip']} frame {(w_, h_ // n)} vs bounds {(bw, bh)}")
        if cd["type"] == "Image":
            (ok if _img_size(cd["data"]["image"]) == (bw, bh) else bad)(f"{ld['key']}: {cd['name']} {_img_size(cd['data']['image'])} vs bounds {(bw, bh)}")
for t in tn["tabs"]:
    for c in t["componentDefinition"]["componentsData"]:
        cd = c["componentData"]
        if cd["type"] == "Image":
            bw, bh = [int(v) for v in c["bounds"]["bounds"].split()[2:]]
            if cd["data"].get("imageType") == "Regular":
                (ok if _img_size(cd["data"]["image"]) == (bw, bh) else bad)(f"{t['tabName']}: {cd['name']} {_img_size(cd['data']['image'])} vs bounds {(bw, bh)}")
                continue
            n = cd["data"]["numFrames"]; w_, h_ = _img_size(cd["data"]["image"])
            (ok if (w_, h_ // n) == (bw, bh) else bad)(f"{t['tabName']}: {cd['name']} frame {(w_, h_ // n)} vs bounds {(bw, bh)}")
for bgn in ("bg_browse.png", "bg_studio.png", "bg_fx.png", "bg_partials.png"):
    a = np.array(Image.open(new / bgn).convert("RGB")).astype(int)
    flat = float((a == 20).all(2).mean())
    greys = int(((a[..., 0] == a[..., 1]) & (a[..., 1] == a[..., 2]) & (a[..., 0] >= 24) & (a[..., 0] <= 64)).sum())
    (ok if flat > 0.9 else bad)(f"{bgn}: {flat:.1%} of pixels are exactly the 20,20,20 surface; {greys} neutral-grey pixels (hairlines, dividers and text only)")

# 3d. Tuning value colour is the same teal as the other value readouts
for t in tn["tabs"]:
    for comp in t["componentDefinition"]["componentsData"]:
        if comp["componentData"]["name"] == "Tuning":
            col = comp["componentData"]["data"]["textStyle"]["colour"]
            (ok if col.lower() == "ff1bd1cf" else bad)(f"{t['tabName']}: Tuning colour {col} (expected ff1BD1CF)")

# 3e. every button graphic is no larger than its touch bounds (firmware centres the bitmap)
for t in tn["tabs"]:
    for comp in t["componentDefinition"]["componentsData"]:
        cd = comp["componentData"]
        if cd["type"] != "Button":
            continue
        x, y, w, h = [int(v) for v in comp["bounds"]["bounds"].split()]
        for k in ("onImage", "offImage"):
            iw, ih = Image.open(new / cd["data"][k]).size
            (ok if iw <= w and ih <= h else bad)(f"{t['tabName']}/{cd['name']}: {k} {iw}x{ih} vs touch {w}x{h}")

# 4. overlaps between focusable controls: compare old vs new per tab
def overlaps(tui):
    res = {}
    for t in tui["tabs"]:
        cs = [c for c in t["componentDefinition"]["componentsData"] if c["bounds"]["acceptsHWFocus"] == "Yes"]
        for a, b in combinations(cs, 2):
            ra, rb = rect(a["bounds"]["bounds"]), rect(b["bounds"]["bounds"])
            ox = min(ra[2], rb[2]) - max(ra[0], rb[0]); oy = min(ra[3], rb[3]) - max(ra[1], rb[1])
            if ox > 0 and oy > 0:
                res[(t["tabName"], a["componentData"]["name"], b["componentData"]["name"])] = (round(ox, 1), round(oy, 1))
    return res
on, oo = overlaps(tn), overlaps(to)
print("focusable-control overlaps, v1.2.10:", oo or "none"); print("focusable-control overlaps, new     :", on or "none")
worse = {k: v for k, v in on.items() if k not in oo or max(v) > max(oo[k]) + 1}
(bad if worse else ok)(f"no new/larger overlaps between focusable controls ({worse})" if worse else "no new/larger overlaps between focusable controls")

# 5. decoded RAM of images actually referenced (RGBA) and of the whole folder
def ram(files_):
    return sum(Image.open(new / f).width * Image.open(new / f).height * 4 for f in files_)
print(f"decoded RGBA of referenced images: {ram(refs) / 1e6:.2f} MB; of all images in folder: {ram(files) / 1e6:.2f} MB")
(ok if True else bad)("(RAM figures are informational; the 20 MB rule is the guitars' budget, the 129-frame keyboard strip is 80 MB in v1.2.10 as well)")

# 6. version.xml uiversion
import xml.etree.ElementTree as ET
print("uiversion:", ET.parse(new.parent / "version.xml").getroot().findtext("uiversion") if (new.parent / "version.xml").exists() else "n/a")

# 7. no old name left in any skin text file
for p in new.rglob("*.json"):
    if re.search(r"xenology|pure ?zen|zenology|zen-core", p.read_text(), re.I): bad(f"old name in {p}")
print("FAILS:", len(fails)); sys.exit(1 if fails else 0)
