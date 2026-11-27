#!/usr/bin/env python3
"""Render the built Pure Zen v1.0.0 TUI as it would appear for Init Tone.

Composites the real tab backgrounds, film-strip frames, segment/toggle/PART
art and Titillium value labels (standing in for the firmware Label widgets)
into 1280x628 tab previews and a 1280x800 chrome mock (F-key bar only —
the host draws the 110 px top bar, and our header lives inside the tab).
"""
from __future__ import annotations

import os
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont, ImageChops, ImageOps, ImageFilter

TOOLS = Path(os.path.dirname(os.path.abspath(__file__)))
ROOT = TOOLS.parent
SKINS = ROOT / "skins"
OUT = Path("/workspace/out/pz-v100")
MOCK = Path("/workspace/out/pz-zen-style/v2")
FONT_DIR = Path("/usr/share/fonts/truetype/sand-box/google/Titillium Web")

TAB_W, TAB_H = 1280, 628
SCREEN_W, SCREEN_H = 1280, 800
# In this preview the "host" header is a slim 110-64 leftover? No: the host
# still draws a 110 px bar ABOVE our 628 px tab. The mock put the synth
# header in that 110 px. We put it in the tab, so a fair 800 px preview is:
#   110 px plain host chrome (labelled as such) + 628 tab + 62 F-keys.
HOST_H = 110
FK_H = 62

# Import layout constants from make_skins.
sys.path.insert(0, str(TOOLS))
import make_skins as ms  # noqa: E402

RGB = ms.RGB
INIT = ms.INIT
FRAMES = 127
KNOB = 120


def font(size, weight="Regular"):
    p = FONT_DIR / ("TitilliumWeb-%s.ttf" % weight)
    if not p.is_file():
        p = FONT_DIR / "TitilliumWeb-Regular.ttf"
    return ImageFont.truetype(str(p), size)


def film_frame(path, nframes, norm):
    im = Image.open(path).convert("RGBA")
    fh = im.height // nframes
    n = max(0.0, min(1.0, float(norm)))
    idx = int(round(n * (nframes - 1)))
    idx = max(0, min(nframes - 1, idx))
    return im.crop((0, idx * fh, im.width, (idx + 1) * fh))


def blit(dst, src, x, y):
    if src.mode != "RGBA":
        src = src.convert("RGBA")
    dst.alpha_composite(src, (int(x), int(y)))


def draw_value(im, cx, y, text, size=18, weight="SemiBold", fill=None):
    d = ImageDraw.Draw(im)
    if fill is None:
        fill = RGB["value"] + (255,)
    d.text((cx, y), text, font=font(size, weight), fill=fill, anchor="mt")


def knob(im, col, top, pid):
    name, display, norm, bipolar = INIT[pid]
    strip = SKINS / ("knob_bi.png" if bipolar else "knob_uni.png")
    frame = film_frame(strip, FRAMES, norm)
    cx = ms.col_cx(col)
    kx = int(cx - KNOB / 2)
    ky = top + ms.KNOB_Y
    blit(im, frame, kx, ky)
    # Value sits at VAL_Y, vertically centred in VAL_H.
    vy = top + ms.VAL_Y + ms.VAL_H / 2
    d = ImageDraw.Draw(im)
    d.text((cx, vy), display, font=font(18, "SemiBold"),
           fill=RGB["value"] + (255,), anchor="mm")



def parse_bounds(s, fallback):
    if isinstance(s, str) and s[0].isdigit():
        return [int(x) for x in s.split()]
    return list(fallback)


def paint_header(im, name="Init Tone", prog="001 / 176", quality="Full",
                 category="Init"):
    """Stand in for the live header Labels, including the category kicker."""
    d = ImageDraw.Draw(im)
    qx, qy, qw, qh = parse_bounds(ms.QUAL_BOUNDS, (1071, 26, 90, 24))
    d.text((qx + qw, qy + qh / 2), quality, font=font(15, "Regular"),
           fill=RGB["text"] + (255,), anchor="rm")
    nx, ny, nw, nh = parse_bounds(ms.NAME_BOUNDS, (448, 11, 384, 24))
    d.text((nx + nw / 2, ny + nh / 2), name, font=font(18, "SemiBold"),
           fill=RGB["value"] + (255,), anchor="mm")
    cx, cy, cw, ch = parse_bounds(ms.CAT_BOUNDS, (448, 39, 384, 14))
    d.text((cx + cw / 2, cy + ch / 2), category.upper(), font=font(11, "SemiBold"),
           fill=RGB["dim"] + (255,), anchor="mm")
    px, py, pw, ph = parse_bounds(ms.PROG_BOUNDS, (1166, 26, 90, 24))
    d.text((px + pw, py + ph / 2), prog, font=font(15, "Regular"),
           fill=RGB["text"] + (255,), anchor="rm")


def paint_library_menus(im, category="Init", program="Init: Init Tone"):
    d = ImageDraw.Draw(im)
    for col, text in ((2, category), (3, program)):
        x = ms.col_x(col) + 16
        y = ms.KNOBS2 + 22 + 20
        d.text((x, y), text, font=font(16, "Regular"),
               fill=RGB["value"] + (255,), anchor="lm")


def render_play():
    im = Image.open(SKINS / "bg_play.png").convert("RGBA")
    for i, pid in enumerate((0, 2, 3, 6)):
        knob(im, i, ms.KNOBS1, pid)
    for i, pid in enumerate((4, 5)):
        knob(im, i, ms.KNOBS2, pid)
    paint_library_menus(im)
    paint_header(im, category="Init")
    return im


def render_sound():
    im = Image.open(SKINS / "bg_sound.png").convert("RGBA")
    for i, pid in enumerate((314, 315, 333, 337)):
        knob(im, i, ms.KNOBS1, pid)
    for i, pid in enumerate((327, 328, 329, 330)):
        knob(im, i, ms.KNOBS2, pid)
    # PART 1 selected, 2-4 off
    for n in range(4):
        r, c = divmod(n, 2)
        x = ms.PART_GX + c * (ms.PART_CELL + ms.PART_GAP)
        y = ms.PART_GRID_Y + r * (ms.PART_CELL + ms.PART_GAP)
        stem = "on" if n == 0 else "off"
        art = Image.open(SKINS / ("part%d_%s.png" % (n + 1, stem))).convert("RGBA")
        blit(im, art, x, y)
    paint_header(im)
    return im


def render_fx():
    im = Image.open(SKINS / "bg_fx.png").convert("RGBA")
    knob(im, 0, ms.KNOBS1, 1)
    knob(im, 3, ms.KNOBS1, 23)
    # FX Type: Chorus active (index 1)
    for i, lab in enumerate(("off", "chorus", "delay")):
        x = ms.SEG_X + ms.SEG_INNER + i * (ms.SEG_W + ms.SEG_GAP)
        y = ms.SEG_BAR_Y + ms.SEG_INNER
        stem = "on" if i == 1 else "off"
        art = Image.open(SKINS / ("fxseg_%s_%s.png" % (lab, stem))).convert("RGBA")
        blit(im, art, x, y)
    # M1 Preset Manual
    d = ImageDraw.Draw(im)
    d.text((ms.IN_X + 14, ms.MFX_BODY_Y + 22 + 20), "Manual",
           font=font(16, "Regular"), fill=RGB["value"] + (255,), anchor="lm")
    # M1 On Off + toggle
    d.text((ms.TOG_X, ms.MFX_BODY_Y + 28 + 18), "Off",
           font=font(18, "SemiBold"), fill=RGB["value"] + (255,), anchor="lm")
    tog = Image.open(SKINS / "toggle_off.png").convert("RGBA")
    blit(im, tog, ms.TOG_X + 108, ms.MFX_BODY_Y + 22)
    paint_header(im)
    return im


def draw_host_chrome(tab, active):
    """1280x800 preview: dim host header (not our design) + tab + F-keys."""
    im = Image.new("RGBA", (SCREEN_W, SCREEN_H), RGB["chrome"] + (255,))
    d = ImageDraw.Draw(im)
    # Host chrome is the MPC's bar — we only approximate it so the preview
    # has the same outer size as the v2 mock. A faint caption makes it clear
    # this band is not shipped in the TUI.
    d.text((SCREEN_W / 2, HOST_H / 2), "MPC host bar (not in the plugin TUI)",
           font=font(13, "Regular"), fill=RGB["dim"] + (255,), anchor="mm")
    d.line([(0, HOST_H - 1), (SCREEN_W, HOST_H - 1)],
           fill=RGB["panel_edge"] + (255,), width=1)
    if tab.mode != "RGBA":
        tab = tab.convert("RGBA")
    im.alpha_composite(tab, (0, HOST_H))
    # F-key bar
    fk_y = HOST_H + TAB_H
    d = ImageDraw.Draw(im)
    d.rectangle([0, fk_y, SCREEN_W, SCREEN_H], fill=RGB["chrome"] + (255,))
    d.line([(0, fk_y), (SCREEN_W, fk_y)], fill=RGB["panel_edge"] + (255,), width=1)
    labels = ["PLAY", "SOUND", "FX", "", "", ""]
    slot_w = SCREEN_W / 6
    for i, lab in enumerate(labels):
        if not lab:
            continue
        x0 = int(round(i * slot_w))
        x1 = int(round((i + 1) * slot_w))
        is_on = lab == active
        col = RGB["accent"] if is_on else RGB["muted"]
        wt = "Bold" if is_on else "SemiBold"
        d.text(((x0 + x1) / 2, (fk_y + SCREEN_H) / 2 - 1), lab,
               font=font(15, wt), fill=col + (255,), anchor="mm")
        if is_on:
            mid = (x0 + x1) / 2
            d.line([(mid - 26, SCREEN_H - 9), (mid + 26, SCREEN_H - 9)],
                   fill=RGB["accent"] + (255,), width=2)
    return im.convert("RGB")


def compare(built, mock_path, out_path, crop_mock=None, crop_built=None):
    """Side-by-side and a difference image. Sizes may differ (header location)."""
    mock = Image.open(mock_path).convert("RGB")
    if crop_mock:
        mock = mock.crop(crop_mock)
    b = built.convert("RGB")
    if crop_built:
        b = b.crop(crop_built)
    # Scale to same width if needed, then pad to same height.
    if mock.size != b.size:
        # Don't scale controls — just pad on a shared canvas for a visual diff.
        w = max(mock.width, b.width)
        h = max(mock.height, b.height)
        def pad(im, w, h):
            c = Image.new("RGB", (w, h), RGB["bg"])
            c.paste(im, (0, 0))
            return c
        mock = pad(mock, w, h)
        b = pad(b, w, h)
    # Side by side
    side = Image.new("RGB", (b.width * 2 + 16, b.height + 36), (10, 10, 12))
    d = ImageDraw.Draw(side)
    d.text((b.width // 2, 18), "BUILT TUI", font=font(14, "Bold"),
           fill=(236, 238, 240), anchor="mm")
    d.text((b.width + 16 + b.width // 2, 18), "V2 MOCK", font=font(14, "Bold"),
           fill=(236, 238, 240), anchor="mm")
    side.paste(b, (0, 36))
    side.paste(mock, (b.width + 16, 36))
    side.save(out_path)
    # Diff
    diff = ImageChops.difference(b, mock)
    # amplify
    arr_path = str(out_path).replace(".png", "-diff.png")
    # convert to visible
    amplified = diff.point(lambda x: min(255, x * 3))
    amplified.save(arr_path)
    return side, amplified


def load_bounds_from_tui():
    """Read live-header Label bounds from the built TUI.json."""
    import json
    tui = json.loads((SKINS / "TUI.json").read_text())
    tabs = tui["pageData"]["tabs"]
    kids = tabs[0]["componentDefinition"]["componentsData"]
    found = {}
    for c in kids:
        name = c.get("componentData", {}).get("name", "")
        b = c.get("bounds", {}).get("bounds", "")
        if name == "quality":
            found["qual"] = b
        elif name == "prog name":
            found["name"] = b
        elif name == "prog num":
            found["prog"] = b
        elif name == "prog cat":
            found["cat"] = b
    if found.get("qual"):
        ms.QUAL_BOUNDS = found["qual"]
    if found.get("name"):
        ms.NAME_BOUNDS = found["name"]
    if found.get("prog"):
        ms.PROG_BOUNDS = found["prog"]
    if found.get("cat"):
        ms.CAT_BOUNDS = found["cat"]
    print("header bounds", found)
    return found


def render_header_strip(name, prog, quality="Full", category="Init"):
    """Crop the PLAY header and paint live Labels for a given program."""
    im = render_play_named(name, prog, quality, category)
    return im.crop((0, 0, TAB_W, ms.HEADER_H)).convert("RGB")


def render_play_named(name, prog, quality="Full", category="Init"):
    im = Image.open(SKINS / "bg_play.png").convert("RGBA")
    for i, pid in enumerate((0, 2, 3, 6)):
        knob(im, i, ms.KNOBS1, pid)
    for i, pid in enumerate((4, 5)):
        knob(im, i, ms.KNOBS2, pid)
    paint_library_menus(im, category=category,
                        program=("%s: %s" % (category, name)))
    paint_header(im, name=name, prog=prog, quality=quality, category=category)
    return im


def main():
    load_bounds_from_tui()
    OUT.mkdir(parents=True, exist_ok=True)

    pages = []
    for name, fn in (("PLAY", render_play), ("SOUND", render_sound), ("FX", render_fx)):
        tab = fn()
        tab_rgb = tab.convert("RGB")
        tab_path = OUT / ("tab-%s.png" % name.lower())
        tab_rgb.save(tab_path, "PNG", optimize=True)
        print("wrote", tab_path, tab_rgb.size)
        chrome = draw_host_chrome(tab, name)
        chrome_path = OUT / ("page-%s.png" % name.lower())
        chrome.save(chrome_path, "PNG", optimize=True)
        print("wrote", chrome_path, chrome.size)
        pages.append((name, tab_rgb, chrome))

        # Compare built TAB (includes header) against the mock's TAB region
        # (y=110..738), which does NOT include the mock header — so also
        # compare built 800px page against the full mock, knowing the header
        # moved into the tab.
        mock_p = MOCK / ("PZ-zen2-%s.png" % name)
        compare(chrome, mock_p, OUT / ("compare-%s.png" % name.lower()))
        # Tab-only vs mock tab content (mock y=110..738 is 628 px, no header).
        mock_tab = Image.open(mock_p).convert("RGB").crop((0, 110, 1280, 738))
        compare(tab_rgb, mock_p, OUT / ("compare-tab-%s.png" % name.lower()),
                crop_mock=(0, 110, 1280, 738))

    # Stacked tabs and stacked chrome pages
    stacked_tab = Image.new("RGB", (TAB_W, TAB_H * 3), RGB["bg"])
    stacked_page = Image.new("RGB", (SCREEN_W, SCREEN_H * 3), RGB["bg"])
    for i, (name, tab, chrome) in enumerate(pages):
        stacked_tab.paste(tab, (0, i * TAB_H))
        stacked_page.paste(chrome, (0, i * SCREEN_H))
    stacked_tab.save(OUT / "tabs.png", "PNG", optimize=True)
    stacked_page.save(OUT / "pages.png", "PNG", optimize=True)
    print("wrote", OUT / "tabs.png", stacked_tab.size)
    print("wrote", OUT / "pages.png", stacked_page.size)

    # Header preview: two programs, to show the name and number are live.
    h1 = render_header_strip("Init Tone", "001 / 176", category="Init")
    h2 = render_header_strip("River Ivory", "002 / 176", category="Piano")
    h3 = render_header_strip("Steel Porch", "127 / 176", category="Guitar")
    gap, cap = 8, 28
    showcase = Image.new("RGB", (TAB_W, ms.HEADER_H * 3 + gap * 4 + cap * 3), (10, 10, 12))
    d = ImageDraw.Draw(showcase)
    y = gap
    for title, img in (
        ("Init Tone  —  PROGRAM 001 / 176", h1),
        ("River Ivory  —  PROGRAM 002 / 176", h2),
        ("Steel Porch  —  Guitar  —  PROGRAM 127 / 176", h3),
    ):
        d.text((TAB_W / 2, y + cap / 2), title, font=font(13, "SemiBold"),
               fill=(236, 238, 240), anchor="mm")
        y += cap
        showcase.paste(img, (0, y))
        y += ms.HEADER_H + gap
    hp = OUT / "header-live.png"
    showcase.save(hp, "PNG", optimize=True)
    print("wrote", hp, showcase.size)


if __name__ == "__main__":
    main()
