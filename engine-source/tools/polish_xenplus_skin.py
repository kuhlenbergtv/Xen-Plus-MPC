#!/usr/bin/env python3
"""Xen Plus v1.2.11 polish pass. Run on the output of make_xenplus_skin.py (in place).

    polish_xenplus_skin.py <Plugin Skins folder>

Everything here is deterministic. It does four things:
  1. Redraws the four page backgrounds procedurally at native 1280x628 (flat 20,20,20 surface,
     whole-pixel hairlines and dividers, tab pills, section titles, flow pills, header wordmark),
     so no edge is a resampled one.
  2. Renders the knob film strips procedurally at the exact size each knob is shown (50, 64 and
     100 px) instead of letting the firmware rescale an 84 px strip; the chevrons likewise at 30x21.
  3. Re-lays the controls on one grid (20 px side margins, shared centre lines, equal column
     spacing, centred labels with equal gaps). Only bounds, label font heights and the film-strip /
     chevron file names change in TUI.json; handles, actions, Q-Links.json and qlinkBoundsData
     are untouched.
  4. Gives the native-size teal button bitmaps (off state) a faint 1 px rim so they read on black.
"""
import glob, json, math, os, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont

W, H = 1280, 628
BG = (20, 20, 20)
HAIR = (32, 32, 32)
DIV = (36, 36, 36)
TEAL = (27, 209, 207)
PILL = (31, 62, 65)
PILL_HI = (64, 96, 99)
PILL_LO = (18, 35, 37)
RIM = (52, 92, 97)
TXT_BRIGHT = (214, 218, 221)
TXT_DIM = (118, 121, 124)
TXT_MID = (150, 154, 158)
FONTS = "/usr/share/fonts/truetype/sand-box/google/Titillium Web/TitilliumWeb-%s.ttf"
SANS = "/usr/share/fonts/truetype/sand-box/google/Open Sans/OpenSans-VariableFont_wdth,wght.ttf"
SS = 8
MARGIN = 20

# ---------------------------------------------------------------- layout grid (new coordinates)
HAIR_HEAD_Y = 101          # header / body separator (1 px)
HAIR_BODY_Y = 372          # separator between the two panels (1 px)
TAB_Y, TAB_H, TAB_W, TAB_GAP, TAB_X0 = 19, 34, 128, 10, 317
TAB_NAMES = ["BROWSE", "BASIC", "FX", "PARTIALS"]
TAB_OF_BG = {"bg_browse.png": 0, "bg_studio.png": 1, "bg_fx.png": 2, "bg_partials.png": 3}
SEC_CAP_TOP, SEC_RULE_Y = 402, 422     # section title cap top, teal rule (2 px)
DY = 9                                  # preset block shift down (balances the panel)
PRESET_X = 70                           # text column of the preset block (chevrons sit at the margin)


def tfont(style, size):
    return ImageFont.truetype(FONTS % style, size)


# ---------------------------------------------------------------- drawing helpers
def text_width(s, font, tracking):
    return sum(font.getlength(c) for c in s) / SS + tracking * (len(s) - 1)


def draw_text(im, s, x, baseline, style, size, tracking, color, align="l", sans=None):
    """Per-glyph tracked text, supersampled and area-averaged; whole-pixel baseline."""
    if sans:
        f = ImageFont.truetype(SANS, size * SS); f.set_variation_by_axes([sans, 100])
    else:
        f = tfont(style, size * SS)
    tw = text_width_ss(s, f, tracking)
    x0 = x - tw / 2.0 if align == "c" else (x - tw if align == "r" else x)
    pad = 4
    bx0, bx1 = int(math.floor(x0)) - pad, int(math.ceil(x0 + tw)) + pad
    top, bot = int(baseline - size * 1.1) - 2, int(baseline + size * 0.4) + 2
    layer = Image.new("L", ((bx1 - bx0) * SS, (bot - top) * SS), 0)
    d = ImageDraw.Draw(layer)
    cx = (x0 - bx0) * SS
    for ch in s:
        d.text((cx, (baseline - top) * SS), ch, font=f, fill=255, anchor="ls")
        cx += f.getlength(ch) + tracking * SS
    mask = layer.resize((bx1 - bx0, bot - top), Image.BOX)
    im.paste(Image.new("RGB", mask.size, color), (bx0, top), mask)
    return tw


def text_width_ss(s, f, tracking):
    return (sum(f.getlength(c) for c in s) + tracking * SS * (len(s) - 1)) / SS


def rrect_mask(w, h, r, inset=0.0):
    m = Image.new("L", (w * SS, h * SS), 0)
    d = ImageDraw.Draw(m)
    i = inset * SS
    d.rounded_rectangle((i, i, w * SS - 1 - i, h * SS - 1 - i), radius=max(0, (r - inset)) * SS, fill=255)
    return m.resize((w, h), Image.BOX)


def pill(im, x, y, w, h, r, fill, hi=PILL_HI, lo=PILL_LO, rim=RIM):
    """Bevelled pill in the style of the button bitmaps: 1 px rim, lighter top, darker bottom."""
    outer = rrect_mask(w, h, r)
    inner = rrect_mask(w, h, r, 1.0)
    im.paste(Image.new("RGB", (w, h), rim), (x, y), outer)
    im.paste(Image.new("RGB", (w, h), fill), (x, y), inner)
    px = im.load()
    for xx in range(x + r, x + w - r):
        px[xx, y + 1] = hi
        px[xx, y + h - 2] = lo


def hline(im, x0, x1, y, c, th=1):
    ImageDraw.Draw(im).rectangle((x0, y, x1 - 1, y + th - 1), fill=c)


def vline(im, x, y0, y1, c):
    ImageDraw.Draw(im).rectangle((x, y0, x, y1 - 1), fill=c)


def arrow(im, cx, cy, color):
    s = 5
    layer = Image.new("L", (20 * SS, 20 * SS), 0)
    d = ImageDraw.Draw(layer)
    c = 10 * SS
    d.line([(c - 2 * SS, c - s * SS), (c + 2.5 * SS, c), (c - 2 * SS, c + s * SS)], fill=255, width=int(1.7 * SS), joint="curve")
    m = layer.resize((20, 20), Image.BOX)
    im.paste(Image.new("RGB", (20, 20), color), (cx - 10, cy - 10), m)


# ---------------------------------------------------------------- backgrounds
HEADER = [   # text, size, Open Sans weight, tracking, left, baseline, colour
    ("AC3 TECHNOLOGIES", 12.57, 700, 1.57, MARGIN, 25, (152, 156, 159)),
    ("XEN PLUS", 39.8, 700, 2.1, MARGIN, 69, (242, 243, 245)),
    ("FOUR-PARTIAL WORKSTATION", 9.43, 600, 2.1, MARGIN, 86, (118, 121, 125)),
]


def header_text(im):
    for s, size, wght, track, x, base, col in HEADER:
        f = ImageFont.truetype(SANS, size * SS); f.set_variation_by_axes([wght, 100])
        bearing = f.getbbox(s[0], anchor="ls")[0] / SS          # make the first glyph's ink start at x
        tw = (sum(f.getlength(c) for c in s) + track * SS * (len(s) - 1)) / SS
        bx0, bx1, top, bot = x - 4, x + int(tw) + 6, base - int(size * 1.0) - 3, base + int(size * 0.35) + 3
        layer_rgb = Image.new("RGB", ((bx1 - bx0) * SS, (bot - top) * SS), BG)
        d = ImageDraw.Draw(layer_rgb)
        cx = (x - bx0 - bearing) * SS
        for i, ch in enumerate(s):
            c = TEAL if (s == "XEN PLUS" and i == 4) else col
            d.text((cx, (base - top) * SS), ch, font=f, fill=c, anchor="ls")
            cx += f.getlength(ch) + track * SS
        im.paste(layer_rgb.resize((bx1 - bx0, bot - top), Image.BOX), (bx0, top))


def tabs(im, active):
    for i, name in enumerate(TAB_NAMES):
        x = TAB_X0 + i * (TAB_W + TAB_GAP)
        if i == active:
            pill(im, x, TAB_Y, TAB_W, TAB_H, 6, TEAL, hi=(131, 247, 245), lo=(20, 149, 148), rim=(24, 170, 168))
            col = (6, 28, 30)
        else:
            pill(im, x, TAB_Y, TAB_W, TAB_H, 6, PILL)
            col = TXT_BRIGHT
        draw_text(im, name, x + TAB_W / 2.0, TAB_Y + 22, "SemiBold", 15, 1.8, col, "c")


def section(im, title):
    draw_text(im, title, MARGIN, SEC_CAP_TOP + 12, "SemiBold", 17, 2.5, TXT_BRIGHT)
    hline(im, MARGIN, W - MARGIN, SEC_RULE_Y, TEAL, 2)


def page_common(im, active):
    hline(im, 0, W, HAIR_HEAD_Y, HAIR)
    header_text(im)
    tabs(im, active)
    draw_text(im, "PRESET", PRESET_X, 123 + DY + 11, "SemiBold", 14, 2.5, TXT_DIM)
    hline(im, PRESET_X, PRESET_X + 668, 277 + DY, (40, 40, 40))
    # tuning prefix: sits left of the Tuning label (x 1167), centred on the label's mid line
    draw_text(im, "A =", 1156, 328 + 6, "SemiBold", 16, 1.0, TEAL, "r")
    hline(im, 0, W, HAIR_BODY_Y, HAIR)


def make_bg(name, out):
    im = Image.new("RGB", (W, H), BG)
    page_common(im, TAB_OF_BG[name])
    if name == "bg_browse.png":
        section(im, "SOUND LIBRARY")
    elif name == "bg_studio.png":
        section(im, "TONE")
    elif name == "bg_fx.png":
        section(im, "EFFECTS")
        for cx, t in ((227, "GLOBAL FX"), (640, "MULTI FX 1"), (1053, "MULTI FX 2")):
            draw_text(im, t, cx, 471, "SemiBold", 14, 2.0, TXT_MID, "c")
        for x in (427, 853):
            vline(im, x, 452, 598, DIV)
    else:
        section(im, "PARTIALS")
        for x in (330, 640, 950):
            vline(im, x, 436, 616, DIV)
        for cx in (175, 485, 795, 1105):
            x = cx - 129
            for (dx, w, t), nxt in zip(((0, 58, "OSC"), (76, 82, "FILTER"), (176, 82, "AMP/EQ")), (True, True, False)):
                pill(im, x + dx, 492, w, 26, 5, PILL)
                draw_text(im, t, x + dx + w / 2.0, 492 + 17, "SemiBold", 13, 1.3, (27, 216, 214), "c")
                if nxt:
                    arrow(im, x + dx + w + 9, 492 + 13, (154, 158, 161))
    im.save(out, optimize=True)


# ---------------------------------------------------------------- knobs and chevrons
def knob_frame(size, i, n=127, k=6):
    """One film-strip frame, drawn at `size` px; design measured from the v1.2.10 120 px strip."""
    s = size / 120.0
    N = size * k
    yy, xx = np.mgrid[0:N, 0:N]
    cx = cy = N / 2.0
    dx, dy = (xx + 0.5 - cx) / k / s, (cy - (yy + 0.5)) / k / s      # design units (120 px), y up
    r = np.hypot(dx, dy)
    ang = (np.degrees(np.arctan2(dy, dx)) + 360) % 360
    v = i / float(n - 1)
    a_end = 225.0 - 270.0 * v
    img = np.zeros((N, N, 4), float)

    def over(mask, color, grad=None):
        col = np.broadcast_to(np.array(color, float), img[..., :3].shape) if grad is None else grad
        m = mask.astype(float)[..., None]
        a0 = img[..., 3:4]
        a1 = m + a0 * (1 - m)
        img[..., :3] = np.where(a1 > 0, (col * m + img[..., :3] * a0 * (1 - m)) / np.maximum(a1, 1e-9), 0)
        img[..., 3:4] = a1

    # track (full circle) and value arc (225 deg start, sweeping clockwise to a_end)
    ring = (r >= 50.25) & (r <= 54.25)
    over(ring, (112, 116, 119))
    sweep = (225.0 - ang) % 360.0
    arc = ring & (sweep <= 270.0 * v)
    over(arc, TEAL)
    # round cap at the arc start
    sa = math.radians(225.0)
    sx, sy = 52.25 * math.cos(sa), 52.25 * math.sin(sa)
    if v > 0:
        over(np.hypot(dx - sx, dy - sy) <= 2.0, TEAL)
    # inner thin ring and body
    over((r >= 42.0) & (r <= 44.25), (100, 104, 107))
    body = r < 42.0
    g = 35.0 - 0.44 * r
    over(body, (0, 0, 0), grad=np.stack([g, g, g], -1))
    # indicator tick
    t = math.radians(a_end)
    ux, uy = math.cos(t), math.sin(t)
    along = dx * ux + dy * uy
    perp = -dx * uy + dy * ux
    tick = (np.abs(perp) <= 1.35) & (along >= 26.5) & (along <= 39.0)
    gt = np.clip(165 + (39.0 - along) / 12.5 * 35, 0, 255)
    over(tick, (0, 0, 0), grad=np.stack([gt, gt + 4, gt + 6], -1))
    # end dot
    px_, py_ = 54.7 * ux, 54.7 * uy
    dr = np.hypot(dx - px_, dy - py_)
    over(dr <= 5.25, TEAL)
    over(dr <= 2.6, (255, 255, 255))
    out = Image.fromarray(np.clip(np.concatenate([img[..., :3], img[..., 3:4] * 255], -1), 0, 255).astype(np.uint8), "RGBA")
    return out.resize((size, size), Image.BOX)


def knob_strip(size, path, n=127):
    strip = Image.new("RGBA", (size, size * n), (0, 0, 0, 0))
    for i in range(n):
        strip.paste(knob_frame(size, i, n), (0, i * size))
    strip.save(path, optimize=True)


def chevron(path, up):
    w, h = 30, 21
    layer = Image.new("L", (w * SS, h * SS), 0)
    d = ImageDraw.Draw(layer)
    pts = [(5, 15), (15, 5.5), (25, 15)] if up else [(5, 6), (15, 15.5), (25, 6)]
    d.line([(x * SS, y * SS) for x, y in pts], fill=255, width=int(3.2 * SS), joint="curve")
    for x, y in (pts[0], pts[2]):
        d.ellipse(((x - 1.6) * SS, (y - 1.6) * SS, (x + 1.6) * SS, (y + 1.6) * SS), fill=255)
    m = layer.resize((w, h), Image.BOX)
    im = Image.new("RGBA", (w, h), TEAL + (0,))
    im.putalpha(m)
    im.save(path, optimize=True)


# ---------------------------------------------------------------- button rims
def rim_button(path, color=RIM):
    im = Image.open(path).convert("RGBA")
    a = np.array(im).astype(float)
    al = a[..., 3] / 255.0
    pad = np.pad(al, 1, constant_values=0)
    nb = np.minimum.reduce([pad[:-2, 1:-1], pad[2:, 1:-1], pad[1:-1, :-2], pad[1:-1, 2:]])
    edge = np.clip(al - nb, 0, 1) * (al > 0.5)      # opaque pixels touching transparency or the image border
    # image border counts as transparent: handled by the zero padding above
    for c in range(3):
        a[..., c] = a[..., c] * (1 - edge) + color[c] * edge
    Image.fromarray(a.astype(np.uint8), "RGBA").save(path, optimize=True)


# ---------------------------------------------------------------- TUI layout
def card_layout(kind, wcard, K, fn, fv):
    """Children of a knob card: knob centred, name and value centred under it with fixed gaps."""
    ring_bottom = K * 0.95
    c_name = ring_bottom + 5 + 0.345 * fn
    c_val = c_name + 0.345 * fn + 7 + 0.345 * fv
    nh, vh = int(fn * 1.4) // 2 * 2, int(fv * 1.4) // 2 * 2
    ny, vy = int(round(c_name - nh / 2.0)), int(round(c_val - vh / 2.0))
    kx = (wcard - K) // 2
    return {"knob": (kx, 0, K, K), "name": (0, ny, wcard, nh), "value": (0, vy, wcard, vh)}, vy + vh


KINDS = {  # card key -> (card width, knob size, name font, value font)
    "headerKnobCard": (96, 64, 12, 14),
    "largeCompactKnobCard": (118, 64, 12, 14),
    "largeHeaderKnobCard": (118, 64, 13, 15),
    "compactKnobCard": (118, 50, 13, 15),
    "compactKnobCardNP": (118, 50, 13, 15),  # same 50 px as compactKnobCard (v1.2.10 / zoomed skin)
    "knobCard": (118, 64, 13, 15),
    "macroKnobCard": (168, 100, 14, 16),
    "macroKnobCardNP": (168, 100, 14, 16),
}
STRIP = {50: "knob_uni_50.png", 64: "knob_uni_64.png", 100: "knob_uni_100.png"}
LABEL_FONT = {"Preset category": 19, "Preset number": 52, "Preset name": 52, "Tuning": 16}
VALUE_TEAL = "ff1BD1CF"  # same as the preset number/name values

TOP = {  # per control: bounds in new coordinates, same on every tab
    "MIDI transpose": (931, 4), "LEVEL": (1066, 4), "Keyboard view toggle": (1184, 20, 76, 32),
    "Preset arrows": (MARGIN, 154 + DY, 30, 83),
    "Preset category": (PRESET_X, 152 + DY, 545, 26), "Preset number": (PRESET_X, 189 + DY, 241, 76),
    "Preset name": (PRESET_X + 248, 189 + DY, 514, 76),
    "WRITE": (1110, 148 + DY, 150, 36), "REV SEND": (1126, 196 + DY), "Tuning": (1167, 316, 93, 24),
}
PAGE = {
    "BROWSE": {"CATEGORY": (210, 460), "SOUND": (556, 460), "PROGRAM": (902, 460)},
    "BASIC": {"Animated three octave keyboard": (24, 462, 1232, 127),   # 1:1 with the 1232x127 frames
              "MONO": (MARGIN, 443, 154, 34), "UNISON": (MARGIN, 487, 154, 34), "LEGATO": (MARGIN, 531, 154, 34),
              "PORTAMENTO": (MARGIN, 575, 154, 34),
              "CUTOFF": (213, 459), "RESONANCE": (422, 459), "ATTACK": (632, 459), "RELEASE": (841, 459), "VIBRATO": (1051, 459)},
    "FX": {"FX TYPE": (74, 508), "FX MIX": (262, 508), "MFX 1 ON": (487, 508), "MFX 1 TYPE": (675, 508),
           "MFX 2 ON": (900, 508), "MFX 2 TYPE": (1088, 508)},
    "PARTIALS": {"P1 ON": (100, 438, 150, 40), "P2 ON": (410, 438, 150, 40), "P3 ON": (720, 438, 150, 40),
                 "P4 ON": (1030, 438, 150, 40),
                 "P1 LEVEL": (116, 530), "P2 LEVEL": (426, 530), "P3 LEVEL": (736, 530), "P4 LEVEL": (1046, 530)},
}


def polish_tui(skin):
    tui = os.path.join(skin, "TUI.json")
    raw = open(tui).read()
    d = json.load(open(tui))
    pd = d["pageData"]
    heights = {}
    for e in pd["componentDefinitions"]["localComponentDefinitions"]:
        key, v = e["key"], e["value"]
        if key == "presetArrows":
            for c in v["componentsData"]:
                up = c["componentData"]["name"].endswith("up")
                c["bounds"]["bounds"] = "0 %d 30 21" % (0 if up else 62)
            continue
        wc, K, fn, fv = KINDS[key]
        lay, hcard = card_layout(key, wc, K, fn, fv)
        heights[key] = (wc, hcard)
        for c in v["componentsData"]:
            nm = c["componentData"]["name"]
            c["bounds"]["bounds"] = "%d %d %d %d" % lay[nm]
            if nm == "knob":
                c["componentData"]["data"]["filmStrip"] = STRIP[K]
            else:
                c["componentData"]["data"]["textStyle"]["font"]["height"] = float(fn if nm == "name" else fv)
    for tab in pd["tabs"]:
        comps = tab["componentDefinition"]["componentsData"]
        table = dict(TOP); table.update(PAGE[tab["tabName"]])
        for c in comps:
            cd = c["componentData"]; nm = cd["name"]
            if cd["type"] == "Label" and nm in LABEL_FONT:
                cd["data"]["textStyle"]["font"]["height"] = float(LABEL_FONT[nm])
                if nm == "Tuning":
                    cd["data"]["textStyle"]["colour"] = VALUE_TEAL
            if nm in table:
                b = table[nm]
                if len(b) == 2:   # card: size from its definition
                    wc, hc = heights[cd["type"]]
                    b = (b[0], b[1], wc, hc)
                c["bounds"]["bounds"] = "%d %d %d %d" % tuple(b)
    indent = 4 if raw.startswith('{\n    "') else 2
    with open(tui, "w") as fh:
        json.dump(d, fh, indent=indent)
        fh.write("\n" if raw.endswith("\n") else "")


def main(skin):
    for bg in TAB_OF_BG:
        make_bg(bg, os.path.join(skin, bg))
    for size, name in STRIP.items():
        knob_strip(size, os.path.join(skin, name))
    for old in ("knob_uni.png", "knob_uni_84.png"):
        if os.path.exists(os.path.join(skin, old)):
            os.remove(os.path.join(skin, old))
    chevron(os.path.join(skin, "chevron_up.png"), True)
    chevron(os.path.join(skin, "chevron_down.png"), False)
    for p in sorted(glob.glob(os.path.join(skin, "*.png"))):
        b = os.path.basename(p)
        if b.endswith("_off.png") and not b.startswith(("keys_toggle",)):
            rim_button(p)
    polish_tui(skin)


if __name__ == "__main__":
    main(sys.argv[1])
