#!/usr/bin/env python3
"""Xen Plus v1.2.11 touchscreen skin: borderless zoom + new wordmark.

Input : the Plugin Skins folder of the shipped v1.2.10 package (the v1.2.10
        skin exists only in that release asset, not in git).
Output: the v1.2.11 Plugin Skins folder (what engine-source/skins now holds).

What it does (deterministic, no randomness):
  1. Zooms every page background so the whole outer frame is cropped away: the
     near-black margin, the highlight stroke, the rounded plate corners AND the
     outlines / rounded corners of the two big panels on the left, right and bottom
     (the panels now bleed off those edges; only the separators between the panels
     and the panel under the header remain). Crop box in old coordinates:
     x 29..1251 (flat panel interior is x 26..1254), y 0..599.5 (interior ends at 606). Zoom = 1280 / 1222 = 1.0475.
  2. Erases the old header text and redraws "AC3 TECHNOLOGIES", "XEN PLUS" (the word
     PLUS in the old teal "O" colour) and "FOUR-PARTIAL WORKSTATION" crisp at the
     zoomed scale (Open Sans, parameters fitted to the old bitmap), moved to an
     18 px left margin.
  3. Moves and scales every top-level control with the same transform, and scales
     the children of every shared control definition (knob film strips, chevrons,
     text labels) by the same factor; the firmware draws those scaled to their
     bounds. Buttons keep their own native-size bitmaps: their centres move and
     their size is unchanged. The header row at the right (MIDI TRANSPOSE, LEVEL
     knobs and the KEYS button) is shifted left so it keeps a 14 px right margin
     without overlapping; the keyboard image on BASIC is inset to 12 px margins.
  4. Deletes stale, unreferenced images that still carry the old product name.

qlinkBoundsData, Q-Links.json, parameter handles and actions are left untouched.

Run tools/polish_xenplus_skin.py on the output afterwards (procedural backgrounds, exact-size knob
strips, one layout grid); the shipped skin is the result of both steps.
"""
import json, math, os, re, shutil, sys
from PIL import Image, ImageDraw, ImageFont

W, H = 1280, 628
PLATE = (38, 38, 38)
TEAL = (27, 206, 204)
RIM_ROWS = 7
STALE = ["approved-studio-mockup.png", "bg_play.png", "bg_sound.png", "browse-ui-preview.png",
         "fx-ui-preview.png", "partials-ui-preview.png", "studio-ui-preview.png"]
BGS = ["bg_browse.png", "bg_studio.png", "bg_fx.png", "bg_partials.png"]

X0, CW = 29.0, 1222.0           # crop box (old coordinates), inside the flat panel interior
ZOOM = W / CW
CH = H / ZOOM
Y0 = 0.0                        # (a negative value would pad the top with plate colour)
PAD = 10
L_MARGIN = 18                   # header left margin (new coordinates)
R_MARGIN = 14                   # right margin of the KEYS button


SANS = "/usr/share/fonts/truetype/sand-box/google/Open Sans/OpenSans-VariableFont_wdth,wght.ttf"
# Header lines, measured against the v1.2.10 bitmap (Open Sans, per-glyph tracking), in the OLD
# 1280x628 coordinates: (text, size, weight, tracking, left x, baseline y, colour)
HEADER = [
    ("AC3 TECHNOLOGIES", 12.0, 700, 1.5, 23.5, 28.0, (152, 156, 159)),
    ("XEN PLUS", 38.0, 700, 2.0, 22.0, 70.0, (242, 243, 245)),
    ("FOUR-PARTIAL WORKSTATION", 9.0, 600, 2.0, 24.0, 86.0, (118, 121, 125)),
]
TEAL_FROM = 4   # in the wordmark only glyph 4 (the "P") is teal; "XEN " and "LUS" stay white
SS = 8


def erase_header(im):
    px = im.load()
    for y in range(10, 92):
        for x in range(14, 272):
            px[x, y] = PLATE


def draw_header(im):
    """Draw the header crisp at the zoomed scale (supersampled, per-glyph tracking)."""
    ox, oy, gw, gh = 0, 0, 330, 97
    layer = Image.new("RGB", (gw * SS, gh * SS), DARK)
    d = ImageDraw.Draw(layer)
    for text, size, wght, track, x, yb, col in HEADER:
        f = ImageFont.truetype(SANS, size * ZOOM * SS)
        f.set_variation_by_axes([wght, 100])
        cx = (L_MARGIN + (x - 22.0) * ZOOM) * SS
        for i, ch in enumerate(text):
            c = TEAL if (text.startswith("XEN") and i == TEAL_FROM) else col   # only the P is teal
            d.text((cx, ty(yb) * SS), ch, font=f, fill=c, anchor="ls")
            cx += f.getlength(ch) + track * ZOOM * SS
    patch = layer.resize((gw, gh), Image.LANCZOS)
    im.paste(patch, (ox, oy))


DARK = (20, 20, 20)        # panel interior colour
HAIR = (30, 30, 30)        # 1 px separator left where a grey band was


def _greyish(p):
    r, g, b = p
    return max(r, g, b) - min(r, g, b) <= 3 and (24 <= r <= 64 or r <= 12)


def remove_grey(im):
    """Grey plate (38) header bar and grey bands between panels -> panel black, 1 px hairline each."""
    px = im.load()
    rows = [y for y in range(H) if y < 102 or sum(_greyish(px[x, y]) for x in range(0, W, 4)) >= 0.95 * W / 4]
    for y in rows:
        for x in range(W):
            if _greyish(px[x, y]):
                px[x, y] = DARK
    groups, start = [], None
    for y in range(H + 1):
        if y in rows and start is None: start = y
        if y not in rows and start is not None: groups.append((start, y - 1)); start = None
    for a, b in groups:
        yl = b - 2 if a == 0 else (a + b) // 2
        for x in range(W):
            if px[x, yl] == DARK: px[x, yl] = HAIR
    print("  grey removed rows", groups)


def zoom_bg(path):
    im = Image.open(path).convert("RGB")
    erase_header(im)
    px = im.load()
    for y in range(RIM_ROWS):
        for x in range(W):
            px[x, y] = PLATE
    padded = Image.new("RGB", (W, H + PAD), PLATE)
    padded.paste(im, (0, PAD))
    out = padded.resize((W, H), Image.LANCZOS, box=(X0, Y0 + PAD, X0 + CW, Y0 + PAD + CH))
    remove_grey(out)
    draw_header(out)
    out.save(path, optimize=True)


def tx(x):
    return (x - X0) * ZOOM


def ty(y):
    return (y - Y0) * ZOOM


def move(bounds, scale_size):
    x, y, w, h = [float(v) for v in bounds.split()]
    if scale_size:
        nx, ny, nw, nh = tx(x), ty(y), w * ZOOM, h * ZOOM
    else:
        nw, nh = w, h
        nx, ny = tx(x + w / 2.0) - w / 2.0, ty(y + h / 2.0) - h / 2.0
    if scale_size:   # sizes round up so a scaled card always contains its scaled children
        return "%d %d %d %d" % (round(nx), round(ny), math.ceil(nw - 1e-6), math.ceil(nh - 1e-6))
    return "%d %d %d %d" % (round(nx), round(ny), round(nw), round(nh))


def main(src, out):
    if os.path.exists(out):
        shutil.rmtree(out)
    shutil.copytree(src, out)
    for f in STALE:
        p = os.path.join(out, f)
        if os.path.exists(p):
            os.remove(p)
    for f in BGS:
        zoom_bg(os.path.join(out, f))
    tui = os.path.join(out, "TUI.json")
    d = json.load(open(tui))
    for tab in d["pageData"]["tabs"]:
        comps = tab["componentDefinition"]["componentsData"]
        nb = {}
        for c in comps:
            cd = c["componentData"]
            scale_size = cd["type"] != "Button"
            nb[cd["name"]] = [int(v) for v in move(c["bounds"]["bounds"], scale_size).split()]
            if cd["type"] == "Label":
                f = cd["data"]["textStyle"]["font"]
                f["height"] = round(f["height"] * ZOOM, 2)
        # header row on the right: keep a right margin and avoid overlaps after the zoom
        keys = nb["Keyboard view toggle"]; keys[0] = W - R_MARGIN - keys[2]
        lvl = nb["LEVEL"]; lvl[0] = keys[0] - 8 - lvl[2]
        mid = nb["MIDI transpose"]; mid[0] = lvl[0] - round(22 * ZOOM) - mid[2]
        kb = nb.get("Animated three octave keyboard")
        if kb:   # keep the aspect of the 1232x160 strip, 12 px side margins, same vertical centre
            cy = kb[1] + kb[3] / 2.0; kb[2] = W - 24; kb[3] = round(kb[2] * 160.0 / 1232.0)
            kb[0] = 12; kb[1] = round(cy - kb[3] / 2.0)
        for c in comps:
            c["bounds"]["bounds"] = "%d %d %d %d" % tuple(nb[c["componentData"]["name"]])
    for ld in d["pageData"]["componentDefinitions"]["localComponentDefinitions"]:
        for c in ld["value"].get("componentsData", []):
            x, y, w, h = [float(v) for v in c["bounds"]["bounds"].split()]
            c["bounds"]["bounds"] = "%d %d %d %d" % (round(x * ZOOM), round(y * ZOOM), round(w * ZOOM), round(h * ZOOM))
            if c["componentData"]["type"] == "Label":
                f = c["componentData"]["data"]["textStyle"]["font"]
                f["height"] = round(f["height"] * ZOOM, 2)
    raw = open(tui).read()
    indent = 4 if raw.startswith('{\n    "') else 2
    with open(tui, "w") as fh:
        json.dump(d, fh, indent=indent)
        fh.write("\n" if raw.endswith("\n") else "")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
