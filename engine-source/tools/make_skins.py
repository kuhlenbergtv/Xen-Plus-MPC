#!/usr/bin/env python3
"""Build the Pure Zen charcoal software-synth-style TUI (v1.1.3 grid layout).

Implements the approved v2 design as the real 1280x628 MPC tab:
header (AC3 TECHNOLOGIES / PURE ZEN, Init Tone bay, QUALITY readout,
PROGRAM nnn/200) lives at the top of the tab, because the host draws
the 110 px chrome. Left rail for PLAY / SOUND / FX (visual; F-keys
still switch tabs — TUI has no page-switch action). PART 1-4 on SOUND
write param 17 (Q5).

Original art only. No Roland names, logos or assets.
Font is Titillium Web (TUI-supported). From v0.9.7, Screen-Mode Q-Link
captions (Q13, Q9, …) are painted on the tab backgrounds next to the
control names. Q-Links.json assigns Q11/Q12 on PLAY to Category (38) and
Program (866). The firmware does not draw those captions itself.

Film strips come from the v2 kit at /workspace/out/pz-zen-style/.
"""
from __future__ import annotations

import json
import os
import re
import shutil
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

TOOLS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(TOOLS)
SDK_TOOLS = os.environ.get("MPC_SDK", "/workspace/purezen-mpc") + "/tools"
sys.path.insert(0, SDK_TOOLS)

from gen_ui import (  # noqa: E402
    Obj, action, button_data, control_actions, dump_json, entry,
    knob_filmstrip_data, knob_overlay_data, menu_overlay_data, obj,
    overlay_component,
)


OUT = os.path.join(ROOT, "skins")

# v1.1.3: no pop-ups, no overlays. Program / Sound / M1 Preset are stepped
# knobs with a readout, Category is a grid of buttons, every control sits in
# its own Q-Link cell (4 x 4 grid below the header) and that Q-Link drives it.
P_PROGRAM, P_CATEGORY, P_SOUND, P_MFX1 = 866, 867, 868, 289
KIT = Path("/workspace/out/pz-zen-style")
FONT_DIR = Path("/usr/share/fonts/truetype/sand-box/google/Titillium Web")

def plugin_version_label():
    """Painted header tag, e.g. 'v0.9.7', from the plugin's own source.

    Prefers kVersionString in src/product.h so a version bump cannot
    leave the baked backgrounds behind. Falls back to plugin.json.
    """
    h = os.path.join(ROOT, "src", "product.h")
    if os.path.isfile(h):
        text = open(h, encoding="utf-8").read()
        m = re.search(r'kVersionString\s*=\s*"([^"]+)"', text)
        if m:
            v = m.group(1).strip()
            if v:
                return v if v.startswith("v") else "v" + v
    jpath = os.path.join(ROOT, "plugin.json")
    if os.path.isfile(jpath):
        data = json.loads(open(jpath, encoding="utf-8").read())
        v = str(data.get("version", "")).strip()
        if v:
            return v if v.startswith("v") else "v" + v
    raise RuntimeError(
        "make_skins: could not read version from src/product.h or plugin.json")


# Palette — same original charcoal / cyan / teal set as the v2 mock.
# ARGB for TUI, RGB for PIL.
BG          = "ff141416"
CHROME      = "ff101012"
RAIL        = "ff121214"
PANEL       = "ff1C1C20"
PANEL_EDGE  = "ff2C2C32"
HAIRLINE    = "ff2E2E34"
ACCENT      = "ff1ECAD6"
ACCENT_TEAL = "ff1AA8A8"
TEXT        = "ffECEEF0"
VALUE       = "ffFFFFFF"
MUTED       = "ff8A8E96"
DIM         = "ff5C6068"
KNOB_BODY   = "ff2C2C32"
ON_TEXT     = "ff101214"
FIELD       = "ff18181C"
FOCUS       = "ff1ECAD6"

RGB = {
    "bg":          (20, 20, 22),
    "chrome":      (16, 16, 18),
    "rail":        (18, 18, 20),
    "panel":       (28, 28, 32),
    "panel_edge":  (44, 44, 50),
    "hairline":    (46, 46, 52),
    "accent":      (30, 202, 214),
    "accent_teal": (26, 168, 168),
    "text":        (236, 238, 240),
    "value":       (255, 255, 255),
    "muted":       (138, 142, 150),
    "dim":         (92, 96, 104),
    "knob_body":   (44, 44, 50),
    "on_text":     (16, 18, 20),
    "field":       (24, 24, 28),
}

# Tab geometry. Header sits inside the 1280x628 tab (the host owns the
# 110 px chrome). The v2 mock used a 110 px header in that chrome band;
# here it is compressed to 64 px, which shortens the editor by the same
# amount. Q-Link captions sit on the name line (muted "Q13"), so they
# do not take an extra vertical row; the two-row 120 px knob grid still
# clears the surface edge.
TAB_W, TAB_H = 1280, 628
HEADER_H = 64
RAIL_W = 100
CONTENT_X = RAIL_W + 16          # 116
CONTENT_Y = HEADER_H + 16        # 80
CONTENT_R = TAB_W - 16           # 1264
CONTENT_B = TAB_H - 16           # 612
CONTENT_W = CONTENT_R - CONTENT_X  # 1148
CONTENT_H = CONTENT_B - CONTENT_Y  # 532
IN_X = CONTENT_X + 20            # 136
IN_W = CONTENT_W - 40            # 1108
COLS = 4
IN_COL = IN_W // COLS            # 277

KNOB = 120
FRAMES = 127
NAME_H = 16
NAME_GAP = 8
VAL_GAP = 12
VAL_H = 26
KNOB_Y = NAME_H + NAME_GAP       # 24
VAL_Y = KNOB_Y + KNOB + VAL_GAP  # 156
STACK_H = VAL_Y + VAL_H          # 182
SLOT_W = IN_COL                  # 277

SECTION_H = 30
RULE_GAP = 16
PAD = 12

ROW1_TOP = CONTENT_Y + 16        # 96
KNOBS1 = ROW1_TOP + SECTION_H    # 126
ROW1_BOT = KNOBS1 + STACK_H + PAD  # 320
ROW2_TOP = ROW1_BOT + RULE_GAP   # 336
KNOBS2 = ROW2_TOP + SECTION_H    # 366

# FX Type segmented bar
SEG_BAR_W = 360
SEG_BAR_H = 40
SEG_INNER = 3
SEG_GAP = 3
SEG_N = 3
SEG_W = (SEG_BAR_W - 2 * SEG_INNER - SEG_GAP * (SEG_N - 1)) // SEG_N  # 116
SEG_H = SEG_BAR_H - 2 * SEG_INNER  # 34
INS_X = IN_X + IN_COL            # 413
SEG_X = int(round(INS_X + (2 * IN_COL - SEG_BAR_W) / 2.0))  # 510
SEG_TITLE_Y = KNOBS1 + 36        # 162
SEG_BAR_Y = SEG_TITLE_Y + 22     # 184
SEG_BTN_X = SEG_X + SEG_INNER
SEG_BTN_Y = SEG_BAR_Y + SEG_INNER

# PART 1-4 grid on the SOUND rail
RAIL_ITEM_H = 70
RAIL_Y0 = HEADER_H + 18          # 82
PART_PY = RAIL_Y0 + 3 * RAIL_ITEM_H + 10  # 302
PART_GRID_Y = PART_PY + 30       # 332
PART_CELL, PART_GAP = 34, 8
PART_GRID_W = 2 * PART_CELL + PART_GAP  # 76
PART_GX = (RAIL_W - PART_GRID_W) // 2   # 12

# MFX row
MFX_BODY_Y = ROW2_TOP + SECTION_H + 8  # 374
MENU_W, MENU_H = 420, 80
TOG_W, TOG_H = 260, 90
TOG_X = IN_X + IN_W - TOG_W      # 984
TOG_IMG_W, TOG_IMG_H = 80, 40

# Live header Labels (right side and the Init Tone bay).
# QUALITY / PROGRAM kickers stay baked; name, QUALITY value and PROGRAM
# number are live Labels. Filled in after the header is measured.
QUAL_W, QUAL_H = 90, 24
QUAL_BOUNDS = "0 0 90 24"
NAME_BOUNDS = "0 0 384 24"
PROG_BOUNDS = "0 0 110 24"
CAT_BOUNDS = "0 0 384 14"

# Init Tone values for baked preview / default look (program 0, v0.9.4 dump).
INIT = {
    0:   ("Volume",      "-8.0 dB", 0.444444, False),
    1:   ("Rev Send",    "16",      0.125984, False),
    2:   ("Cutoff",      "0",       0.5,      True),
    3:   ("Reso",        "0",       0.5,      True),
    4:   ("Attack",      "0",       0.5,      True),
    5:   ("Release",     "0",       0.5,      True),
    6:   ("Vibrato",     "0",       0.0,      False),
    17:  ("Partial",     "1",       0.0,      False),
    20:  ("FX Type",     "Chorus",  0.5,      False),
    23:  ("FX Mix",      "48",      0.377953, False),
    263: ("M1 On",       "Off",     0.0,      False),
    289: ("M1 Preset",   "Manual",  0.0,      False),
    291: ("Quality",     "Full",    0.0,      False),
    38:  ("Category",    "Init",    0.0,      False),
    866: ("Program",     "Init: Init Tone", 0.0, False),
    867: ("Category",    "Init",    0.0,      False),
    314: ("Cutoff",      "820",     0.801564, False),
    315: ("Reso",        "40",      0.0391007, False),
    327: ("Attack",      "8",       0.00782014, False),
    328: ("Decay",       "250",     0.244379, False),
    329: ("Sustain",     "900",     0.879765, False),
    330: ("Release",     "250",     0.244379, False),
    333: ("Rate",        "200",     0.195503, False),
    337: ("Amp",         "0",       0.5,      True),
}

MFX_PRESETS = [
    "Manual",
    "Slow Drift Phase", "Liquid Keys", "Jet Lattice", "Pulse Swirl",
    "Wide Glass Phase", "Silver Sweep", "Metal Sky", "Tape Kiss",
    "Hollow Tube", "Doubler Shimmer", "Parlor Rotor Slow", "Parlor Rotor Fast",
    "Gritty Cabinet", "Distant Spin", "Soft Wobble", "Warm Glue",
    "Tube Crunch", "Hot Lead", "Folded Bass", "Parallel Grit", "Broken Radio",
    "Gentle Level", "Punch Press", "Squash Pad", "New York Blend", "Brickwall",
    "Air Lift", "Warm Body", "Telephone", "Mud Cut", "Bright Pluck", "Scooped",
    "Vintage Trem", "Chop Gate", "Lazy Pan", "Orbit", "Stutter Pan",
    "Bell Ring", "Robot Voice", "Tremble Ring", "Alien Follow",
    "Twelve Bit Grit", "Toy Sampler", "Console Dust", "Smooth Decimate", "Shatter",
    "Bright Plate", "Vocal Plate", "Small Room", "Concert Hall",
    "Dark Cathedral", "Endless Bloom", "Snap Plate", "Ambient Wash",
    "Pedal Wah", "Auto Wah", "Parked Wah",
    "Eighth Chop", "Sixteenth Gate", "Ramp Slice",
    "Warm Slap", "Ping Pong Tape", "Wobbly Echo",
    "Octave Up", "Detune Soft", "Fifth Recirc",
    "Snare Gate", "Bloom Hit", "Spray Wash",
]

CATEGORIES = [
    "Init", "Piano", "Synth Pad", "Synth Lead", "Bass", "Brass", "Strings",
    "Woodwind", "Plucks", "Organ", "Synth", "Drums/Perc", "FX/Atmos",
    "Choir/Vox", "Bells/Mallets", "Arp", "LoFi", "SynBrass", "Keys/EP", "Guitar",
]


# ---------------------------------------------------------------------------
# Fonts and drawing helpers
# ---------------------------------------------------------------------------
def font(size, weight="Regular"):
    p = FONT_DIR / ("TitilliumWeb-%s.ttf" % weight)
    if not p.is_file():
        p = FONT_DIR / "TitilliumWeb-Regular.ttf"
    return ImageFont.truetype(str(p), size) if p.is_file() else ImageFont.load_default()


def text_size(fnt, s):
    bb = fnt.getbbox(s)
    return bb[2] - bb[0], bb[3] - bb[1], bb


def draw_spaced(draw, xy, text, font_, fill, tracking=2.0, anchor="lt"):
    widths = []
    for ch in text:
        b = font_.getbbox(ch)
        if ch == " ":
            widths.append(max(5, font_.getbbox("n")[2] - font_.getbbox("n")[0]))
        else:
            widths.append(b[2] - b[0])
    total = sum(widths) + tracking * max(0, len(text) - 1)
    x, y = xy
    if "m" in anchor:
        x = x - total / 2.0
    if "t" in anchor and "s" not in anchor:
        pass
    for ch, w in zip(text, widths):
        draw.text((x, y), ch, font=font_, fill=fill, anchor="lt")
        x += w + tracking
    return total


def rr(draw, box, radius, fill=None, outline=None, width=1):
    draw.rounded_rectangle(box, radius=radius, fill=fill, outline=outline, width=width)


def col_x(i, x0=IN_X, cw=IN_COL):
    return int(x0 + i * cw)


def col_cx(i, x0=IN_X, cw=IN_COL):
    return int(round(x0 + (i + 0.5) * cw))


# ---------------------------------------------------------------------------
# TUI JSON helpers
# ---------------------------------------------------------------------------
def label_data(label_type, colour, height=30.0, justification="left",
               text=None, style="Regular", case="Original"):
    pairs = [("version", 1),
             ("textStyle", obj(("version", 1),
                               ("font", obj(("version", 1), ("name", "Titillium Web"),
                                            ("style", style), ("height", float(height)))),
                               ("colour", colour), ("justification", justification),
                               ("case", case))),
             ("type", label_type), ("handleName", "Data")]
    if text is not None:
        pairs.append(("text", text))
    return Obj(pairs)


def bg(colour, image=""):
    def side():
        return obj(("version", 1), ("colour", colour), ("image", image))
    return obj(("version", 1), ("focussed", side()), ("unfocussed", side()))


def cdef(actions, children, bg_colour="00000000", image="", ignore_mouse=False):
    return obj(("version", 2), ("actions", actions),
               ("backgroundData", bg(bg_colour, image)),
               ("ignoreMousePresses", ignore_mouse),
               ("disableCoarseDataWheel", False),
               ("componentsData", children))


def focus_data():
    return obj(("version", 1), ("backgroundColour", "19000000"),
               ("outlineColour", FOCUS),
               ("backgroundInset", 2.0), ("outlineThickness", 1.0))


def focus_child(w, h):
    return entry("focus", "Focus", focus_data(),
                 "0 0 %d %d" % (w, h), "No", "Show", "WhenFocussed")


def knob_comp(strip, bipolar=False):
    """Vertical stack: 120x120 film strip, live value centred under it.
    The name is baked into the tab background."""
    overlay = "knob overlay bipolar" if bipolar else "knob overlay"
    kx = (SLOT_W - KNOB) // 2
    children = [
        focus_child(SLOT_W, STACK_H),
        entry("knob", "Knob",
              knob_filmstrip_data(strip, FRAMES),
              "%d %d %d %d" % (kx, KNOB_Y, KNOB, KNOB),
              "No", "Show", "Always"),
        entry("value", "Label",
              label_data("Value", VALUE, 22.0,
                         "horizontallyCentred verticallyCentred", style="SemiBold"),
              "0 %d %d %d" % (VAL_Y, SLOT_W, VAL_H),
              "No", "Show", "Always"),
    ]
    return cdef(control_actions(overlay), children)


def radio3_comp():
    """FX Type: three segment buttons on a baked charcoal bar."""
    children = [focus_child(SEG_BAR_W, 80)]
    # Buttons sit at the bar, which is 22 px below the title in the
    # component's local space (title is baked on the page).
    for i in range(3):
        x = SEG_INNER + i * (SEG_W + SEG_GAP)
        children.append(entry("seg %d" % i, "Button",
                              button_data("fxseg_on.png", "fxseg_off.png", i, 3),
                              "%d %d %d %d" % (x, 22 + SEG_INNER, SEG_W, SEG_H),
                              "No", "Show", "Always"))
    return cdef(control_actions("knob overlay", double_click=False), children)


def category_comp():
    """Header category kicker (param 38). Non-interactive, centred, dim."""
    parts = [int(x) for x in CAT_BOUNDS.split()]
    w, h = (parts[2], parts[3]) if len(parts) == 4 else (384, 14)
    children = [
        entry("value", "Label",
              label_data("Value", DIM, 11.0, "horizontallyCentred verticallyCentred",
                         style="SemiBold", case="AllCaps"),
              "0 0 %d %d" % (w, h),
              "No", "Show", "Always"),
    ]
    return cdef([], children, ignore_mouse=True)


def toggle_comp():
    """M1 On: live value on the left, 80x40 pill on the right."""
    children = [
        focus_child(TOG_W, TOG_H),
        entry("value", "Label",
              label_data("Value", VALUE, 22.0, "left verticallyCentred", style="SemiBold"),
              "0 28 108 36",
              "No", "Show", "Always"),
        entry("toggle", "Button",
              button_data("toggle_on.png", "toggle_off.png", 1, 1),
              "108 22 %d %d" % (TOG_IMG_W, TOG_IMG_H),
              "No", "Show", "Always"),
    ]
    return cdef(control_actions("knob overlay", double_click=False), children)


def quality_comp():
    """Header QUALITY readout (param 291). Non-interactive."""
    children = [
        entry("value", "Label",
              label_data("Value", TEXT, 18.0, "right verticallyCentred", style="Regular"),
              "0 0 %d %d" % (QUAL_W, QUAL_H),
              "No", "Show", "Always"),
    ]
    return cdef([], children, ignore_mouse=True)


def name_comp():
    """Header program-name readout (param 864). Non-interactive, centred."""
    parts = [int(x) for x in NAME_BOUNDS.split()]
    w, h = (parts[2], parts[3]) if len(parts) == 4 else (384, 24)
    children = [
        entry("value", "Label",
              label_data("Value", TEXT, 18.0, "horizontallyCentred verticallyCentred",
                         style="SemiBold"),
              "0 0 %d %d" % (w, h),
              "No", "Show", "Always"),
    ]
    return cdef([], children, ignore_mouse=True)


def prog_comp():
    """Header PROGRAM nnn / N readout (param 865). Non-interactive."""
    parts = [int(x) for x in PROG_BOUNDS.split()]
    w, h = (parts[2], parts[3]) if len(parts) == 4 else (110, 24)
    children = [
        entry("value", "Label",
              label_data("Value", TEXT, 15.0, "right verticallyCentred", style="Regular"),
              "0 0 %d %d" % (w, h),
              "No", "Show", "Always"),
    ]
    return cdef([], children, ignore_mouse=True)


def part_buttons():
    """PART 1-4, 2x2 grid, writing Parameter 17. Images are native 34x34."""
    kids = []
    for n in range(4):
        r, c = divmod(n, 2)
        x = PART_GX + c * (PART_CELL + PART_GAP)
        y = PART_GRID_Y + r * (PART_CELL + PART_GAP)
        kids.append(entry("part %d" % (n + 1), "Button",
                          button_data("part_on.png", "part_off.png", n, 4),
                          "%d %d %d %d" % (x, y, PART_CELL, PART_CELL),
                          "Yes", "Hide", "Always",
                          remap=[("Data", "Parameter 17")]))
    return kids


# ---------------------------------------------------------------------------
# Asset generation
# ---------------------------------------------------------------------------
def make_part_buttons():
    """34x34 PART tabs: cyan fill + dark numeral when on, charcoal + muted when off."""
    for on, name, fill_bg, outline, fill_fg, weight in (
        (True,  "part_on.png",  RGB["accent"],    None,             RGB["on_text"], "Bold"),
        (False, "part_off.png", RGB["knob_body"], RGB["panel_edge"], RGB["muted"],   "Regular"),
    ):
        S = PART_CELL
        im = Image.new("RGBA", (S * 2, S * 2), (0, 0, 0, 0))
        d = ImageDraw.Draw(im)
        rr(d, [1, 1, S * 2 - 2, S * 2 - 2], 10,
           fill=fill_bg + (255,),
           outline=(outline + (255,)) if outline else None,
           width=2 if outline else 0)
        # The numeral itself is drawn by the TUI? No — we need four unique
        # images if the number is baked. Use one on/off pair and bake the
        # numbers into four stems instead.
        im = im.resize((S, S), Image.Resampling.LANCZOS)
        im.save(os.path.join(OUT, name))
    # Per-number images so each button shows 1-4.
    for n in range(4):
        for on, suffix, fill_bg, outline, fill_fg, weight in (
            (True,  "on",  RGB["accent"],    None,              RGB["on_text"], "Bold"),
            (False, "off", RGB["knob_body"], RGB["panel_edge"], RGB["muted"],   "SemiBold"),
        ):
            S = PART_CELL
            im = Image.new("RGBA", (S * 2, S * 2), (0, 0, 0, 0))
            d = ImageDraw.Draw(im)
            rr(d, [1, 1, S * 2 - 2, S * 2 - 2], 10,
               fill=fill_bg + (255,),
               outline=(outline + (255,)) if outline else None,
               width=2 if outline else 0)
            f2 = font(32, weight)
            lab = str(n + 1)
            d.text((S, S), lab, font=f2, fill=fill_fg + (255,), anchor="mm")
            im = im.resize((S, S), Image.Resampling.LANCZOS)
            im.save(os.path.join(OUT, "part%d_%s.png" % (n + 1, suffix)))
    # Keep generic pair too (unused if per-number is used).
    print("  part buttons 34x34")


def make_fx_segments():
    """FX Type On/Off/Chorus/Delay segments, native size, text in the image."""
    labels = ("Off", "Chorus", "Delay")
    for i, lab in enumerate(labels):
        for on, suffix, fill_bg, fill_fg, weight in (
            (True,  "on",  RGB["accent"], RGB["on_text"], "Bold"),
            (False, "off", None,          RGB["muted"],   "Regular"),
        ):
            W, H = SEG_W, SEG_H
            im = Image.new("RGBA", (W * 2, H * 2), (0, 0, 0, 0))
            d = ImageDraw.Draw(im)
            if on:
                rr(d, [0, 0, W * 2 - 1, H * 2 - 1], 10,
                   fill=fill_bg + (255,))
            f2 = font(26, weight)
            d.text((W, H), lab, font=f2, fill=fill_fg + (255,), anchor="mm")
            im = im.resize((W, H), Image.Resampling.LANCZOS)
            im.save(os.path.join(OUT, "fxseg_%s_%s.png" % (lab.lower(), suffix)))
    # Shared on/off used if we don't per-label (fallback). Also write
    # shared pair from the Chorus glyph as a default; we use per-label.
    print("  fx segments %dx%d" % (SEG_W, SEG_H))
    return labels


def make_fx_shared_unused():
    pass


def copy_kit():
    """Copy 120 px film strips and 80x40 toggles from the v2 kit."""
    for name in ("knob_uni.png", "knob_bi.png", "toggle_on.png", "toggle_off.png"):
        src = KIT / name
        dst = os.path.join(OUT, name)
        shutil.copy2(src, dst)
        im = Image.open(src)
        print("  kit", name, im.size, os.path.getsize(dst))


# ---------------------------------------------------------------------------
# Tab backgrounds
# ---------------------------------------------------------------------------
def new_tab():
    return Image.new("RGBA", (TAB_W, TAB_H), RGB["bg"] + (255,))


def draw_header(im, boxes_out=None):
    """64 px identity bar at the top of the tab.

    The program name (centre bay) and PROGRAM nnn/N value are live Labels.
    Only the QUALITY / PROGRAM kickers, the SYNTH category, chevrons and
    the version string are painted into the background.
    """
    d = ImageDraw.Draw(im)
    d.rectangle([0, 0, TAB_W, HEADER_H], fill=RGB["chrome"] + (255,))
    d.line([(0, HEADER_H - 2), (TAB_W, HEADER_H - 2)],
           fill=RGB["accent"] + (255,), width=2)

    # Cyan tick + wordmark.
    d.rectangle([16, 16, 19, 50], fill=RGB["accent"] + (255,))
    draw_spaced(d, (28, 12), "AC3 TECHNOLOGIES", font(17, "Bold"),
                RGB["text"] + (255,), tracking=1.2, anchor="lt")
    draw_spaced(d, (28, 36), "PURE ZEN", font(11, "SemiBold"),
                RGB["muted"] + (255,), tracking=2.0, anchor="lt")

    # Name bay — frame, chevrons and category kicker only.
    bay_w, bay_h = 440, 44
    bx = (TAB_W - bay_w) // 2
    by = (HEADER_H - bay_h) // 2 - 1
    rr(d, [bx, by, bx + bay_w, by + bay_h], 6,
       fill=RGB["field"] + (255,), outline=RGB["panel_edge"] + (255,), width=1)

    def chevron(cx, cy, direction, colour):
        w, h = 6, 8
        if direction < 0:
            pts = [(cx + w / 2, cy - h / 2), (cx + w / 2, cy + h / 2), (cx - w / 2, cy)]
        else:
            pts = [(cx - w / 2, cy - h / 2), (cx - w / 2, cy + h / 2), (cx + w / 2, cy)]
        d.polygon(pts, fill=colour)

    chevron(bx + 20, by + bay_h / 2, -1, RGB["muted"] + (255,))
    chevron(bx + bay_w - 20, by + bay_h / 2, 1, RGB["muted"] + (255,))
    # Live program-name Label sits above the live category kicker.
    name_box = [int(bx + 28), int(by + 2), int(bay_w - 56), 24]
    cat_box = [int(bx + 28), int(by + 28), int(bay_w - 56), 14]

    def readout_kicker(right, label, value_for_width):
        vf = font(15, "Regular")
        lf = font(9, "SemiBold")
        widths = []
        for ch in label:
            b = lf.getbbox(ch)
            widths.append(b[2] - b[0] if ch != " " else 5)
        total = sum(widths) + 1.3 * max(0, len(label) - 1)
        draw_spaced(d, (right - total, 8), label, lf,
                    RGB["muted"] + (255,), tracking=1.3, anchor="lt")
        vb = vf.getbbox(value_for_width)
        vw = vb[2] - vb[0]
        return max(total, vw), vw

    rx = TAB_W - 24
    # Size the PROGRAM column for the widest value ("200 / 200").
    _n = len(load_program_labels())
    w_prog, prog_vw = readout_kicker(rx, "PROGRAM", "%d / %d" % (_n, _n))
    gap = 32
    w_qual, _ = readout_kicker(rx - w_prog - gap, "QUALITY", "Full")
    q_right = rx - w_prog - gap
    q_x = int(q_right - QUAL_W)
    q_y = 26
    # PROGRAM value: right-aligned to rx, same row as QUALITY.
    prog_w = int(max(prog_vw + 8, 90))
    prog_box = [int(rx - prog_w), 26, prog_w, 24]
    # Version, under PROGRAM. Read from product.h / plugin.json so
    # a bump cannot leave a stale string in the backgrounds.
    d.text((rx, 52), plugin_version_label(), font=font(9, "Regular"),
           fill=RGB["dim"] + (255,), anchor="rs")
    if boxes_out is not None:
        boxes_out["qual"] = [q_x, q_y, QUAL_W, QUAL_H]
        boxes_out["name"] = name_box
        boxes_out["prog"] = prog_box
        boxes_out["cat"] = cat_box
    return q_x, q_y


def draw_rail(im, active, show_partials=False):
    d = ImageDraw.Draw(im)
    d.rectangle([0, HEADER_H, RAIL_W, TAB_H], fill=RGB["rail"] + (255,))
    d.line([(RAIL_W - 1, HEADER_H), (RAIL_W - 1, TAB_H)],
           fill=RGB["panel_edge"] + (255,), width=1)
    items = ["PLAY", "SOUND", "FX"]
    for i, lab in enumerate(items):
        y = RAIL_Y0 + i * RAIL_ITEM_H
        is_on = lab == active
        if is_on:
            d.rectangle([0, y, RAIL_W - 1, y + RAIL_ITEM_H],
                        fill=RGB["panel"] + (255,))
            d.rectangle([0, y + 16, 3, y + RAIL_ITEM_H - 16],
                        fill=RGB["accent"] + (255,))
        col = RGB["accent"] if is_on else RGB["muted"]
        wt = "Bold" if is_on else "SemiBold"
        d.text((RAIL_W / 2, y + RAIL_ITEM_H / 2), lab,
               font=font(13, wt), fill=col + (255,), anchor="mm")
    if not show_partials:
        return
    py = PART_PY
    d.line([(16, py), (RAIL_W - 16, py)], fill=RGB["hairline"] + (255,), width=1)
    draw_spaced(d, (RAIL_W / 2 - 10, py + 10), "PART", font(9, "SemiBold"),
                RGB["dim"] + (255,), tracking=1.6, anchor="mt")
    bake_qcap(d, RAIL_W / 2 + 16, py + 10, 5, anchor="mt")
    # Empty slots are drawn by the live buttons; no baked selected state.


def draw_surface(im):
    d = ImageDraw.Draw(im)
    rr(d, [CONTENT_X, CONTENT_Y, CONTENT_R, CONTENT_B], 6,
       fill=RGB["panel"] + (255,), outline=RGB["panel_edge"] + (255,), width=1)


def section_header(im, x, y, w, title):
    d = ImageDraw.Draw(im)
    d.rectangle([x, y + 6, x + 10, y + 10], fill=RGB["accent"] + (255,))
    draw_spaced(d, (x + 16, y + 1), title.upper(), font(11, "SemiBold"),
                RGB["muted"] + (255,), tracking=0.9, anchor="lt")
    d.line([(x, y + 22), (x + w, y + 22)], fill=RGB["hairline"] + (255,), width=1)


def bake_qcap(d, x, y, q, anchor="lt"):
    """Small muted Q-Link index, painted on the tab (firmware will not)."""
    d.text((x, y), "Q%d" % q, font=font(9, "Regular"),
           fill=RGB["dim"] + (255,), anchor=anchor)


def bake_knob_name(im, cx, top, name, qlink=None):
    d = ImageDraw.Draw(im)
    f = font(11, "SemiBold")
    text = name.upper()
    d.text((cx, top), text, font=f, fill=RGB["muted"] + (255,), anchor="mt")
    if qlink is not None:
        bbox = d.textbbox((cx, top), text, font=f, anchor="mt")
        bake_qcap(d, bbox[2] + 6, top + 1, qlink, anchor="lt")


def bake_field_shell(im, x, y, w, h, title, chevron=False, qlink=None):
    """Name above, rounded field (for M1 Preset). Value is a live Label."""
    d = ImageDraw.Draw(im)
    f = font(11, "SemiBold")
    text = title.upper()
    d.text((x, y), text, font=f, fill=RGB["muted"] + (255,), anchor="lt")
    if qlink is not None:
        bbox = d.textbbox((x, y), text, font=f, anchor="lt")
        bake_qcap(d, bbox[2] + 8, y + 1, qlink, anchor="lt")
    fy, fh = y + 22, 40
    rr(d, [x, fy, x + w, fy + fh], 6,
       fill=RGB["field"] + (255,), outline=RGB["panel_edge"] + (255,), width=1)
    if chevron:
        cx, cy = x + w - 20, fy + fh / 2
        d.polygon([(cx - 5, cy - 3), (cx + 5, cy - 3), (cx, cy + 5)],
                  fill=RGB["muted"] + (255,))


def bake_toggle_name(im, x, y, title, qlink=None):
    d = ImageDraw.Draw(im)
    f = font(11, "SemiBold")
    text = title.upper()
    d.text((x, y), text, font=f, fill=RGB["muted"] + (255,), anchor="lt")
    if qlink is not None:
        bbox = d.textbbox((x, y), text, font=f, anchor="lt")
        bake_qcap(d, bbox[2] + 8, y + 1, qlink, anchor="lt")


def bake_seg_title(im, x, y, w, title, qlink=None):
    d = ImageDraw.Draw(im)
    f = font(11, "SemiBold")
    text = title.upper()
    d.text((x, y), text, font=f, fill=RGB["muted"] + (255,), anchor="lt")
    if qlink is not None:
        bbox = d.textbbox((x, y), text, font=f, anchor="lt")
        bake_qcap(d, bbox[2] + 8, y + 1, qlink, anchor="lt")
    # Charcoal bar the segments sit on.
    by = y + 22
    rr(d, [x, by, x + w, by + SEG_BAR_H], 6,
       fill=RGB["knob_body"] + (255,), outline=RGB["panel_edge"] + (255,), width=1)


def hairline_h(im, y, x0=IN_X, x1=None):
    if x1 is None:
        x1 = IN_X + IN_W
    ImageDraw.Draw(im).line([(x0, y), (x1, y)], fill=RGB["hairline"] + (255,), width=1)


def hairline_v(im, x, y0, y1):
    ImageDraw.Draw(im).line([(x, y0), (x, y1)], fill=RGB["hairline"] + (255,), width=1)

# ---------------------------------------------------------------------------
# v1.1.3 grid layout: 4 x 4 Q-Link cells below the 64 px header.
# Row 0 = Q13..Q16, row 1 = Q9..Q12, row 2 = Q5..Q8, row 3 = Q1..Q4.
# ---------------------------------------------------------------------------
CELL_W, CELL_H = 320, 134
ROW_Y = [72, 210, 348, 486]
KN = 120                 # kit film strips are 120 px, 127 frames
KN_S = 84                # small strip for the wide-readout cells
ACTIONS = None


def touch_actions():
    """A tap only selects the control (its Q-Link and the data wheel). No overlay."""
    return [action("Mouse Down", "Q-Link", "Data", "")]


def make_small_strips():
    for name in ("knob_uni.png", "knob_bi.png"):
        im = Image.open(os.path.join(OUT, name)).convert("RGBA")
        fw, fh = im.size[0], im.size[1] // FRAMES
        out = Image.new("RGBA", (KN_S, KN_S * FRAMES), (0, 0, 0, 0))
        for k in range(FRAMES):
            fr = im.crop((0, k * fh, fw, (k + 1) * fh)).resize((KN_S, KN_S), Image.Resampling.LANCZOS)
            out.paste(fr, (0, k * KN_S))
        out.save(os.path.join(OUT, name.replace(".png", "_84.png")), optimize=True)


def focus_cell():
    return entry("focus", "Focus", focus_data(), "0 0 %d %d" % (CELL_W, CELL_H), "No", "Show", "WhenFocussed")


def knob_cell(strip):
    kids = [
        focus_cell(),
        entry("knob", "Knob", knob_filmstrip_data(strip, FRAMES, drag="Vertical"),
              "14 7 %d %d" % (KN, KN), "No", "Show", "Always"),
        entry("name", "Label", label_data("Name", MUTED, 17.0, "left verticallyCentred", style="SemiBold"),
              "146 26 164 28", "No", "Show", "Always"),
        entry("value", "Label", label_data("Value", VALUE, 22.0, "left verticallyCentred", style="SemiBold"),
              "146 58 166 40", "No", "Show", "Always"),
    ]
    return cdef(touch_actions(), kids)


def wide_knob_cell(strip):
    """Stepped knob whose readout is long (program names): value spans the cell."""
    kids = [
        focus_cell(),
        entry("knob", "Knob", knob_filmstrip_data(strip, FRAMES, drag="Vertical"),
              "14 6 %d %d" % (KN_S, KN_S), "No", "Show", "Always"),
        entry("name", "Label", label_data("Name", MUTED, 17.0, "left verticallyCentred", style="SemiBold"),
              "112 16 196 28", "No", "Show", "Always"),
        entry("hint", "Label", label_data("Text", DIM, 13.0, "left verticallyCentred", text="turn or drag to step"),
              "112 46 196 22", "No", "Show", "Always"),
        entry("value", "Label", label_data("Value", VALUE, 18.0, "left verticallyCentred", style="SemiBold"),
              "16 94 296 34", "No", "Show", "Always"),
    ]
    return cdef(touch_actions(), kids)


def pill(path, text, on, w, h):
    s = 3
    im = Image.new("RGBA", (w * s, h * s), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    fill = RGB["accent"] + (255,) if on else RGB["knob_body"] + (255,)
    edge = RGB["accent"] + (255,) if on else RGB["panel_edge"] + (255,)
    ink = RGB["on_text"] + (255,) if on else RGB["text"] + (255,)
    rr(d, [1, 1, w * s - 2, h * s - 2], 10 * s, fill=fill, outline=edge, width=2 * s)
    size = 20
    while size > 12 and font(size, "SemiBold").getbbox(text)[2] - font(size, "SemiBold").getbbox(text)[0] > w - 10:
        size -= 1
    f = font(size * s, "SemiBold")
    bb = d.textbbox((0, 0), text, font=f)
    d.text(((w * s - (bb[2] - bb[0])) / 2 - bb[0], (h * s - (bb[3] - bb[1])) / 2 - bb[1]), text, font=f, fill=ink)
    im.resize((w, h), Image.Resampling.LANCZOS).save(path, optimize=True)


def button_cell(stem, labels, ids=None, group=None, title=True, rows=1):
    """Buttons filling a cell. ids: button ids (default 0..n-1); group: group size."""
    n = len(labels)
    ids = ids if ids is not None else list(range(n))
    group = group if group is not None else n
    kids = [focus_cell()]
    if title:
        kids.append(entry("name", "Label", label_data("Name", MUTED, 17.0, "left verticallyCentred", style="SemiBold"),
                          "18 12 284 28", "No", "Show", "Always"))
    per_row = (n + rows - 1) // rows
    x0, gap = 16, 8
    bw = (CELL_W - 2 * x0 - (per_row - 1) * gap) // per_row
    if rows == 1:
        bh, ys = 56, [58]
    else:
        bh = (CELL_H - 20 - (rows - 1) * gap) // rows
        ys = [10 + r * (bh + gap) for r in range(rows)]
    for k, lab in enumerate(labels):
        r, c = divmod(k, per_row)
        on, off = "%s_%d_on.png" % (stem, k), "%s_%d_off.png" % (stem, k)
        pill(os.path.join(OUT, on), lab, True, bw, bh)
        pill(os.path.join(OUT, off), lab, False, bw, bh)
        kids.append(entry("btn %d" % k, "Button", button_data(on, off, ids[k], group),
                          "%d %d %d %d" % (x0 + c * (bw + gap), ys[r], bw, bh), "No", "Show", "Always"))
    return cdef(touch_actions(), kids)


# Pages: (row, col, label, def name, param). Category buttons in browse order.
CAT_BROWSE = [0, 1, 18, 9, 3, 2, 10, 4, 6, 5, 17, 7, 19, 8, 14, 13, 11, 15, 16, 12]
CAT_CELLS = [(2, 0), (2, 1), (2, 2), (2, 3), (3, 0)]     # 4 buttons (2 x 2) per cell


def pages():
    play = [(0, 0, "Volume", "knobUni", 0), (0, 1, "Cutoff", "knobBi", 2), (0, 2, "Reso", "knobBi", 3),
            (0, 3, "Vibrato", "knobUni", 6), (1, 0, "Attack", "knobBi", 4), (1, 1, "Release", "knobBi", 5),
            (1, 2, "Program", "wideKnob", P_PROGRAM), (1, 3, "Sound", "wideKnob", P_SOUND)]
    for k, (r, c) in enumerate(CAT_CELLS):
        play.append((r, c, "Category %d" % (k + 1), "catCell_%d" % k, P_CATEGORY))
    sound = [(0, 0, "Part Cutoff", "knobUni", 314), (0, 1, "Part Reso", "knobUni", 315),
             (0, 2, "Part LFO1 Rt", "knobUni", 333), (0, 3, "Part LFO1Amp", "knobBi", 337),
             (1, 0, "Part Attack", "knobUni", 327), (1, 1, "Part Decay", "knobUni", 328),
             (1, 2, "Part Sustain", "knobUni", 329), (1, 3, "Part Release", "knobUni", 330),
             (2, 0, "Partial", "btnPartial", 17)]
    fx = [(0, 0, "Rev Send", "knobUni", 1), (0, 1, "FX Mix", "knobUni", 23),
          (0, 2, "FX Type", "btnFxType", 20), (0, 3, "M1 Preset", "wideKnobUni", P_MFX1),
          (1, 0, "M1 On", "btnM1On", 263)]
    return [("PLAY", play, "bg_play.png"), ("SOUND", sound, "bg_sound.png"), ("FX", fx, "bg_fx.png")]


def render_bg(name, cells, boxes):
    im = new_tab()
    draw_header(im, boxes)
    d = ImageDraw.Draw(im)
    # page name, left of the name bay
    d.text((228, 33), name, font=font(13, "Bold"), fill=RGB["accent"] + (255,), anchor="lm")
    used = {(r, c) for r, c, *_ in cells}
    for r in range(4):
        for c in range(4):
            x, y = c * CELL_W, ROW_Y[r]
            if (r, c) in used:
                rr(d, [x + 6, y, x + CELL_W - 6, y + CELL_H - 1], 10,
                   fill=RGB["panel"] + (255,), outline=RGB["panel_edge"] + (255,), width=1)
            q = 13 - 4 * r + c
            if (r, c) in used:
                d.text((x + CELL_W - 14, y + 8), "Q%d" % q, font=font(10, "Regular"),
                       fill=RGB["dim"] + (255,), anchor="rt")
    if name == "PLAY":
        d.text((12, ROW_Y[2] - 4), "", font=font(10))
    path = os.path.join(OUT, name.lower().join(["bg_", ".png"]))
    im.convert("RGB").save(path, "PNG", optimize=True)
    print("  bg", path)


def cell_entry(label, typ, r, c, p):
    return entry(label, typ, obj(("version", 1), ("handleName", "Data")),
                 "%d %d %d %d" % (c * CELL_W, ROW_Y[r], CELL_W, CELL_H), "Yes", "Hide", "Always",
                 remap=[("Data", "Parameter %d" % p)])


def header_labels():
    return [
        entry("quality", "qualityReadout", obj(("version", 1), ("handleName", "Data")), QUAL_BOUNDS,
              "No", "Show", "Always", remap=[("Data", "Parameter 291")]),
        entry("prog name", "nameReadout", obj(("version", 1), ("handleName", "Data")), NAME_BOUNDS,
              "No", "Show", "Always", remap=[("Data", "Parameter 864")]),
        entry("prog cat", "categoryReadout", obj(("version", 1), ("handleName", "Data")), CAT_BOUNDS,
              "No", "Show", "Always", remap=[("Data", "Parameter 38")]),
        entry("prog num", "progReadout", obj(("version", 1), ("handleName", "Data")), PROG_BOUNDS,
              "No", "Show", "Always", remap=[("Data", "Parameter 865")]),
    ]


def load_program_labels():
    path = os.path.join(TOOLS, "program_labels.txt")
    labels = [s.strip() for s in open(path, encoding="utf-8") if s.strip() and not s.startswith("#")]
    if not labels:
        raise SystemExit("tools/program_labels.txt empty; regenerate: skin_labels_test --dump")
    return labels


def replacement_strings():
    pairs = [(17, ["1", "2", "3", "4"]), (20, ["Off", "Chorus", "Delay"]), (38, CATEGORIES),
             (867, CATEGORIES), (263, ["Off", "On"]), (289, MFX_PRESETS), (291, ["Full", "Eco"]),
             (866, load_program_labels())]
    return [obj(("key", "Parameter %d" % i), ("value", labels)) for i, labels in pairs]


def build():
    global QUAL_BOUNDS, NAME_BOUNDS, PROG_BOUNDS, CAT_BOUNDS
    os.makedirs(OUT, exist_ok=True)
    for f in os.listdir(OUT):
        os.remove(os.path.join(OUT, f))
    copy_kit()
    make_small_strips()
    for f in ("toggle_on.png", "toggle_off.png"):
        os.remove(os.path.join(OUT, f))
    boxes = {}
    pgs = pages()
    for name, cells, _ in pgs:
        render_bg(name, cells, boxes)
    QUAL_BOUNDS = "%d %d %d %d" % tuple(boxes["qual"])
    NAME_BOUNDS = "%d %d %d %d" % tuple(boxes["name"])
    PROG_BOUNDS = "%d %d %d %d" % tuple(boxes["prog"])
    CAT_BOUNDS = "%d %d %d %d" % tuple(boxes["cat"])
    defs = [("knobUni", knob_cell("knob_uni.png")), ("knobBi", knob_cell("knob_bi.png")),
            ("wideKnob", wide_knob_cell("knob_uni_84.png")), ("wideKnobUni", wide_knob_cell("knob_uni_84.png")),
            ("btnPartial", button_cell("part", ["1", "2", "3", "4"])),
            ("btnFxType", button_cell("fxtype", ["Off", "Chorus", "Delay"])),
            ("btnM1On", button_cell("m1on", ["Off", "On"])),
            ("qualityReadout", quality_comp()), ("nameReadout", name_comp()),
            ("categoryReadout", category_comp()), ("progReadout", prog_comp())]
    for k in range(len(CAT_CELLS)):
        cats = CAT_BROWSE[4 * k: 4 * k + 4]
        defs.append(("catCell_%d" % k, button_cell("cat%d" % k, [CATEGORIES[c] for c in cats],
                                                   ids=cats, group=len(CATEGORIES), title=False, rows=2)))
    tabs = []
    for i, (name, cells, img) in enumerate(pgs):
        kids = [cell_entry(lab, typ, r, c, p) for r, c, lab, typ, p in cells] + header_labels()
        tabs.append(obj(("version", 1), ("tabName", name), ("fnKeyIndex", i), ("fnKeySubIndex", 0),
                        ("componentDefinition", cdef([], kids, BG, img)),
                        ("qlinkBoundsData", ["0 %d %d %d" % (y, TAB_W, CELL_H) for y in ROW_Y])))
    tui = obj(("pageData", obj(
        ("version", 1),
        ("componentDefinitions", obj(("version", 2), ("importFiles", []),
                                     ("localComponentDefinitions", [obj(("key", k), ("value", v)) for k, v in defs]))),
        ("replacementStrings", replacement_strings()),
        ("info", obj(("version", 1), ("type", "CompleteDescription"))),
        ("tabs", tabs))))
    with open(os.path.join(OUT, "TUI.json"), "w", encoding="utf-8") as f:
        f.write(dump_json(tui) + "\n")
    screen = []
    lines = []
    for i, (name, cells, _) in enumerate(pgs):
        m = {"Q-Link %d" % q: -1 for q in range(1, 17)}
        lines.append(name)
        for r, c, lab, typ, p in cells:
            q = 13 - 4 * r + c
            m["Q-Link %d" % q] = p
            lines.append("  Q%-2d %s" % (q, "Category" if p == P_CATEGORY else lab))
        screen.append({"Tab": i + 1, "SubTab": 1, "Bank Direction": "Column",
                       "Q-Links": {"Q-Link %d" % q: m["Q-Link %d" % q] for q in range(1, 17)}})
    qlinks = {"version": 4, "info": {"version": 1, "type": "CompleteDescription"},
              "Screen Mode Q-Links": {"version": 4, "map": screen},
              "Program Mode Q-Links": {"Q-Link %d" % q: v for q, v in zip(range(1, 17),
                                       [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0, 13, 14, 15])}}
    with open(os.path.join(OUT, "Q-Links.json"), "w", encoding="utf-8") as f:
        json.dump(qlinks, f, indent=2)
        f.write("\n")
    with open(os.path.join(TOOLS, "qlink_map.txt"), "w") as f:
        f.write("\n".join(lines) + "\n")
    body = open(os.path.join(OUT, "TUI.json")).read()
    for bad in ("Overlay", "ComboBox", "pop_"):
        assert bad not in body, bad
    assert body.count('"qlinkBoundsData"') == 3
    print("\n".join(lines))
    print("header version", plugin_version_label(), "| files", len(os.listdir(OUT)))


if __name__ == "__main__":
    # One-page MPC Studio UI adapted from the approved Pure Zen mockup.
    # The previous three-screen skin builder remains available via
    # `python tools/make_skins.py --legacy-grid` for owners who want it.
    if "--legacy-grid" in sys.argv:
        build()
    else:
        from make_studio_ui import main as build_studio_ui
        build_studio_ui()
