#!/usr/bin/env python3
"""Xen Plus v1.3.2 BROWSE grid art: category cells, slot cells, back and
stepper buttons, and the bg_browse.png heading erase.

Draws EXACTLY the approved stage composite (~/workspace/xen-cats-stage/
render_stage.py): same palette, same geometry, same Titillium faces, 2x
supersample downscaled with Lanczos. Category cell text is baked
("Name - count", the v1.1.3 cat-button precedent); slot cells carry no
text -- the engine's slot-name Labels render the real names.

Also erases the painted "SOUND LIBRARY" heading + cyan rule from
bg_browse.png with the stage script's blank-strip stretch (the heading
is a live Label in the skin now). Everything else in bg_browse.png is
byte-identical after the erase (asserted by pixel diff outside the
erased band).
"""
import os
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
SKINS = os.path.join(ROOT, "skins")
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
    img.save(os.path.join(SKINS, name))
    print("wrote", name, img.size)

# category index -> (name, count); grid order lives in the skin transform
CATS = {
    0: ("Init", 1), 1: ("Piano", 74), 2: ("Synth Pad", 107),
    3: ("Synth Lead", 72), 4: ("Bass", 101), 5: ("Brass", 17),
    6: ("Strings", 82), 7: ("Woodwind", 13), 8: ("Plucks", 67),
    9: ("Organ", 14), 10: ("Synth", 40), 11: ("Drums/Perc", 42),
    12: ("FX/Atmos", 17), 13: ("Choir/Vox", 67), 14: ("Bells/Mallets", 90),
    15: ("Arp", 14), 16: ("LoFi", 6), 17: ("SynBrass", 5),
    18: ("Keys/EP", 85), 19: ("Guitar", 12),
}

for idx, (nm, cnt) in CATS.items():
    off = cell(240, 24, BTN_FILL)
    centred(off, "%s - %d" % (nm, cnt), 14, GREY)
    save(off, "catbrowse_%d_off.png" % idx, 240, 24)
    on = cell(240, 24, SEL_FILL)
    centred(on, "%s - %d" % (nm, cnt), 14, DARK, bold=True)
    save(on, "catbrowse_%d_on.png" % idx, 240, 24)

# User Samples: count is runtime, so no count in the baked text.
off = cell(232, 24, BTN_FILL)
centred(off, "User Samples", 14, GREY)
save(off, "usercat_off.png", 232, 24)
on = cell(232, 24, SEL_FILL)
centred(on, "User Samples", 14, DARK, bold=True)
save(on, "usercat_on.png", 232, 24)

# Slot frame (text comes from the engine Labels) + lit highlight.
save(cell(302, 24, BTN_FILL), "slotcell.png", 302, 24)
save(cell(302, 24, SEL_FILL), "slothl.png", 302, 24)

# Back button (210x32): on-image is the resting look (it is only visible
# while browse_view == 1, i.e. in its ON state); off is identical.
back = cell(210, 32, BTN_FILL)
centred(back, "<  CATEGORIES", 16, GREY, bold=True, yoff=6)
save(back, "back_on.png", 210, 32)
save(back.copy(), "back_off.png", 210, 32)

# Page stepper chevrons (32x32), momentary: on == off.
for nm, glyph in (("pageprev", "<"), ("pagenext", ">")):
    b = cell(32, 24, BTN_FILL)
    d = ImageDraw.Draw(b)
    d.text((S(16), S(1)), glyph, font=font(17, True), fill=CYAN, anchor="ma")
    save(b, nm + ".png", 32, 24)

# --- bg_browse.png: erase the painted heading + cyan rule --------------
bg_path = os.path.join(SKINS, "bg_browse.png")
bg = Image.open(bg_path).convert("RGBA")
W, H = bg.size
assert (W, H) == (1280, 628), (W, H)
before = bg.copy()
strip = bg.crop((0, 336, W, 344)).resize((W, 414 - 336), Image.BILINEAR)
bg.alpha_composite(strip, (0, 336))
# assert: nothing outside the erased band changed
import numpy as np
a = np.asarray(before).astype(int)
b = np.asarray(bg).astype(int)
diff = np.abs(a - b).sum(axis=2)
rows = np.where(diff.any(axis=1))[0]
assert rows.min() >= 336 and rows.max() < 414, (rows.min(), rows.max())
bg.convert("RGB").save(bg_path)
print("bg_browse.png heading erased; changed rows", rows.min(), "..", rows.max())
print("done")
