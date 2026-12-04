#!/usr/bin/env python3
"""Composite a 1280x628 preview of one Xen Plus touchscreen tab from a Plugin Skins folder.

Usage: preview_tab.py <Plugin Skins dir> <tab name, e.g. BROWSE> <out.png> [keys]
("keys" renders the BASIC keyboard view instead of the knob/button view)
Stand-in for the MPC firmware (it draws background, film-strip knobs, button
bitmaps and Titillium Web labels at the bounds in TUI.json) with sample values
for the BROWSE page. Used only to eyeball layout; it is not the real renderer.
"""
import json, os, sys
from PIL import Image, ImageDraw, ImageFont

FONT_DIR = "/usr/share/fonts/truetype/sand-box/google/Titillium Web"
VALUES = {  # handle -> (normalised, display)
    "Parameter 0": (0.80, "-8.0 dB"), "Parameter 869": (0.5, "+0 st"), "Parameter 1": (0.13, "16"),
    "Parameter 867": (0.0, "Init"), "Parameter 865": (0.0, "001 / 926"), "Parameter 864": (0.0, "Init Tone"),
    "Parameter 868": (0.0, "Init Tone"), "Parameter 866": (0.0, "001 / 926"), "Parameter 18": (0.5, "440.0 Hz"),
}


def font(style, h):
    return ImageFont.truetype(os.path.join(FONT_DIR, "TitilliumWeb-%s.ttf" % style), max(1, int(round(h))))


def argb(h):
    h = h.lstrip("#")
    if len(h) == 8:
        return tuple(int(h[i:i + 2], 16) for i in (2, 4, 6, 0))[:3]
    return (255, 255, 255)


def text(img, s, bounds, ts):
    x, y, w, h = bounds
    f = font(ts["font"]["style"], ts["font"]["height"])
    d = ImageDraw.Draw(img)
    tw = d.textlength(s, font=f)
    just = ts["justification"]
    tx = x + (w - tw) / 2 if "horizontallyCentred" in just else (x + w - tw if "right" in just else x)
    d.text((tx, y + h / 2), s, font=f, fill=argb(ts["colour"]), anchor="lm")


def draw_children(img, skin, comps, ox, oy, handle, name):
    for c in comps:
        cd = c["componentData"]; data = cd["data"]
        x, y, w, h = [float(v) for v in c["bounds"]["bounds"].split()]
        b = (ox + x, oy + y, w, h)
        if cd["type"] == "Knob":
            fs = Image.open(os.path.join(skin, data["filmStrip"])).convert("RGBA")
            n = data["numFrames"]; fh = fs.height // n
            k = int(round(VALUES.get(handle, (0, ""))[0] * (n - 1)))
            fr = fs.crop((0, k * fh, fs.width, (k + 1) * fh)).resize((int(w), int(h)), Image.LANCZOS)
            img.alpha_composite(fr, (int(round(b[0])), int(round(b[1]))))
        elif cd["type"] == "Label":
            s = {"Name": name.upper(), "Value": VALUES.get(handle, (0, ""))[1]}.get(data["type"], "")
            text(img, s, b, data["textStyle"])
        elif cd["type"] == "Image":
            im = Image.open(os.path.join(skin, data["image"])).convert("RGBA").resize((int(w), int(h)), Image.LANCZOS)
            img.alpha_composite(im, (int(round(b[0])), int(round(b[1]))))


def render(skin, tabname, out, keys=False):
    tui = json.load(open(os.path.join(skin, "TUI.json")))["pageData"]
    defs = {x["key"]: x["value"] for x in tui["componentDefinitions"]["localComponentDefinitions"]}
    tab = next(t for t in tui["tabs"] if t["tabName"] == tabname)
    cdf = tab["componentDefinition"]
    img = Image.open(os.path.join(skin, cdf["backgroundData"]["unfocussed"]["image"])).convert("RGBA")
    for c in cdf["componentsData"]:
        cd = c["componentData"]; typ = cd["type"]
        x, y, w, h = [float(v) for v in c["bounds"]["bounds"].split()]
        inv = " ".join(c["bounds"].get("additionalInvalidatingHandles", []))
        if ("IndexedEnabling/1/" in inv) != keys and ("IndexedEnabling/" in inv):
            continue   # BASIC: the keyboard view and the knob/button view are exclusive
        handle = next((m["value"] for m in c.get("handle remapping", {}).get("map", []) if m["key"] == "Data"), "")
        if typ == "Label":
            s = VALUES.get(handle, (0, ""))[1]
            text(img, s, (x, y, w, h), cd["data"]["textStyle"])
        elif typ == "Button":
            im = Image.open(os.path.join(skin, cd["data"]["offImage"])).convert("RGBA")
            img.alpha_composite(im, (int(round(x + (w - im.width) / 2)), int(round(y + (h - im.height) / 2))))
        elif typ == "Image" and c["bounds"].get("whenVisible", "Always") == "Always":
            fs = Image.open(os.path.join(skin, cd["data"]["image"])).convert("RGBA")
            n = cd["data"].get("numFrames", 1); fh = fs.height // n
            fr = fs.crop((0, 0, fs.width, fh))
            if fr.size != (int(w), int(h)):
                fr = fr.resize((int(w), int(h)), Image.LANCZOS)
            img.alpha_composite(fr, (int(round(x)), int(round(y))))
        elif typ in defs:
            draw_children(img, skin, defs[typ]["componentsData"], x, y, handle, cd["name"])
    img.convert("RGB").save(out)


if __name__ == "__main__":
    render(sys.argv[1], sys.argv[2], sys.argv[3], len(sys.argv) > 4 and sys.argv[4] == "keys")
