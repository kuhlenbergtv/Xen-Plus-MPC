#!/usr/bin/env python3
"""Xen Plus v1.2.11 touchscreen skin: borderless zoom + new wordmark.

Input : the Plugin Skins folder of the shipped v1.2.10 package (the v1.2.10
        skin exists only in that release asset, not in git).
Output: the v1.2.11 Plugin Skins folder (what engine-source/skins now holds).

What it does (deterministic, no randomness):
  1. Header: erases the old header text and redraws "AC3 TECHNOLOGIES", "XEN" + a
     "XEN PLUS" (the word PLUS in the old teal "O" colour) and "FOUR-PARTIAL WORKSTATION" crisp at the
     zoomed scale (Open Sans, parameters fitted to the old bitmap).
  2. Fills the 7 px top rim of every page background with the plate colour so
     nothing of the outer frame is left at the top (the controls in the top
     row start at y=4 and must not move up out of the window).
  3. Zooms every page background by ZOOM about the horizontal centre, anchored
     at the top, so the dark outer border, its highlight stroke and the rounded
     corners fall outside the 1280x628 window.
  4. Moves and scales every top-level control with the same transform, and
     scales the children of every shared control definition (knob film strips,
     chevrons, text labels) by the same factor; the firmware draws those
     scaled to their bounds, so nothing is upscaled by us. Buttons keep their
     own native-size bitmaps (the firmware never scales them): their centres
     move with the background and their size is unchanged.
  5. Deletes stale, unreferenced images that still carry the old product name.

qlinkBoundsData, Q-Links.json, parameter handles, actions and every control
definition are left untouched.
"""
import json, os, re, shutil, sys
from PIL import Image, ImageDraw, ImageFont

ZOOM = 1.02
W, H = 1280, 628
PLATE = (38, 38, 38)
TEAL = (27, 206, 204)
RIM_ROWS = 7
STALE = ["approved-studio-mockup.png", "bg_play.png", "bg_sound.png", "browse-ui-preview.png",
         "fx-ui-preview.png", "partials-ui-preview.png", "studio-ui-preview.png"]
BGS = ["bg_browse.png", "bg_studio.png", "bg_fx.png", "bg_partials.png"]

CW, CH = W / ZOOM, H / ZOOM
X0, Y0 = (W - CW) / 2.0, 0.0


SANS = "/usr/share/fonts/truetype/sand-box/google/Open Sans/OpenSans-VariableFont_wdth,wght.ttf"
# Header lines, measured against the v1.2.10 bitmap (Open Sans, per-glyph tracking), in the OLD
# 1280x628 coordinates: (text, size, weight, tracking, left x, baseline y, colour)
HEADER = [
    ("AC3 TECHNOLOGIES", 12.0, 700, 1.5, 23.5, 28.0, (152, 156, 159)),
    ("XEN PLUS", 38.0, 700, 2.0, 22.0, 70.0, (242, 243, 245)),
    ("FOUR-PARTIAL WORKSTATION", 9.0, 600, 2.0, 24.0, 86.0, (118, 121, 125)),
]
TEAL_FROM = 4   # in the wordmark, glyphs from index 4 on ("PLUS") are teal, "XEN " stays white
SS = 8


def erase_header(im):
    px = im.load()
    for y in range(10, 92):
        for x in range(14, 272):
            px[x, y] = PLATE


def draw_header(im):
    """Draw the header crisp at the zoomed scale (supersampled, per-glyph tracking)."""
    ox, oy, gw, gh = 0, 0, 330, 92
    layer = Image.new("RGB", (gw * SS, gh * SS), PLATE)
    d = ImageDraw.Draw(layer)
    for text, size, wght, track, x, yb, col in HEADER:
        f = ImageFont.truetype(SANS, size * ZOOM * SS)
        f.set_variation_by_axes([wght, 100])
        cx = tx(x) * SS
        for i, ch in enumerate(text):
            c = TEAL if (text.startswith("XEN") and i >= TEAL_FROM) else col
            d.text((cx, ty(yb) * SS), ch, font=f, fill=c, anchor="ls")
            cx += f.getlength(ch) + track * ZOOM * SS
    patch = layer.resize((gw, gh), Image.LANCZOS)
    im.paste(patch, (ox, oy))


def zoom_bg(path):
    im = Image.open(path).convert("RGB")
    erase_header(im)
    px = im.load()
    for y in range(RIM_ROWS):
        for x in range(W):
            px[x, y] = PLATE
    out = im.resize((W, H), Image.LANCZOS, box=(X0, Y0, X0 + CW, Y0 + CH))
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
        for c in tab["componentDefinition"]["componentsData"]:
            cd = c["componentData"]
            scale_size = cd["type"] != "Button"
            c["bounds"]["bounds"] = move(c["bounds"]["bounds"], scale_size)
            if cd["type"] == "Label":
                f = cd["data"]["textStyle"]["font"]
                f["height"] = round(f["height"] * ZOOM, 2)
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
