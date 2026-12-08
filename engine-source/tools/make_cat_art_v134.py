#!/usr/bin/env python3
"""Xen Plus v1.3.4 BROWSE grid category art.

The grid grows from 20 to 22 categories (Acoustic + Trap appended), so
the cells move from 5 columns x 240px to 6 columns x 198px (same rows,
same band). Every cell is redrawn with the family's own drawing code
(tools/make_browse_grid_art.py: same palette, Titillium faces, 2x
supersample, Lanczos downscale) at the new width, with the library's
true per-category counts baked (the same counts the v1.3.3 art already
carried for the existing 20). Writes into the staging skins dir given
as argv[1].
"""
import os
import sys
from PIL import Image, ImageDraw, ImageFont

OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(
    os.path.dirname(os.path.abspath(__file__)), "..", "skins")
os.makedirs(OUT, exist_ok=True)
SS = 2
FDIR = "/usr/share/fonts/truetype/sand-box/google/Titillium Web"

def font(px, bold=False):
    return ImageFont.truetype(
        os.path.join(FDIR, "TitilliumWeb-Bold.ttf" if bold else "TitilliumWeb-SemiBold.ttf"),
        px * SS)

CYAN = (27, 209, 207, 255)
GREY = (201, 204, 206, 255)
DARK = (6, 42, 44, 255)
BTN_FILL = (16, 36, 40, 255)
BTN_EDGE = (43, 76, 82, 255)
SEL_FILL = (27, 197, 201, 255)

def S(v):
    return int(round(v * SS))

def cell(w, h, fill, edge=BTN_EDGE, rad=6):
    img = Image.new("RGBA", (S(w), S(h)), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    d.rounded_rectangle([0, 0, S(w) - 1, S(h) - 1], radius=S(rad),
                        fill=fill, outline=edge, width=max(1, SS))
    return img

def centred(img, s, px, colour, bold=False, yoff=4):
    d = ImageDraw.Draw(img)
    w = img.width // SS
    d.text((S(w // 2), S(yoff)), s, font=font(px, bold), fill=colour, anchor="ma")

def save(img, name, w, h):
    img = img.resize((w, h), Image.LANCZOS)
    img.save(os.path.join(OUT, name))
    print("wrote", name, img.size)

# category index -> (name, TRUE count in the v1.3.4 library; counts for
# 0..19 verified against tools/browse_grid_test.py / LIBRARY-MAP-v1.3.0)
CATS = {
    0: ("Init", 1), 1: ("Piano", 74), 2: ("Synth Pad", 107),
    3: ("Synth Lead", 72), 4: ("Bass", 101), 5: ("Brass", 17),
    6: ("Strings", 82), 7: ("Woodwind", 13), 8: ("Plucks", 67),
    9: ("Organ", 14), 10: ("Synth", 40), 11: ("Drums/Perc", 42),
    12: ("FX/Atmos", 17), 13: ("Choir/Vox", 67), 14: ("Bells/Mallets", 90),
    15: ("Arp", 14), 16: ("LoFi", 6), 17: ("SynBrass", 5),
    18: ("Keys/EP", 85), 19: ("Guitar", 12),
    20: ("Acoustic", 28), 21: ("Trap", 28),
}
assert sum(c for _, c in CATS.values()) == 982

for idx, (nm, cnt) in CATS.items():
    off = cell(198, 24, BTN_FILL)
    centred(off, "%s - %d" % (nm, cnt), 14, GREY)
    save(off, "catbrowse_%d_off.png" % idx, 198, 24)
    on = cell(198, 24, SEL_FILL)
    centred(on, "%s - %d" % (nm, cnt), 14, DARK, bold=True)
    save(on, "catbrowse_%d_on.png" % idx, 198, 24)
print("done")
