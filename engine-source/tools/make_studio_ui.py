#!/usr/bin/env python3
"""Generate the single-screen MPC UI adapted from the approved Pure Zen mockup.

The artwork is a layout plate only. Every displayed rotary control is an MPC
Knob component bound to a real Pure Zen parameter; decorative meters/graphs and
the inactive navigation shown in the concept art are intentionally omitted.
"""
from __future__ import annotations

import json
import os
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
SDK_TOOLS = Path(os.environ.get("MPC_SDK", "/workspace/scratch/c13be664103d/mpc-plugin-builder-sdk")) / "tools"
sys.path.insert(0, str(SDK_TOOLS))
from gen_ui import Obj, action, dump_json, entry, knob_filmstrip_data, obj  # noqa: E402

OUT = ROOT / "skins"
W, H = 1280, 628
ACCENT = "ff43e4d7"
TEXT = "fff1f6f7"
MUTED = "ff9ab0b5"
DIM = "ff65787d"
FONT_DIR = Path("/usr/share/fonts/truetype/dejavu")

def font(size, bold=False):
    p = FONT_DIR / ("DejaVuSans-Bold.ttf" if bold else "DejaVuSans.ttf")
    return ImageFont.truetype(str(p), size) if p.exists() else ImageFont.load_default()

def rounded(d, box, fill, outline="#274047", radius=12, width=1):
    d.rounded_rectangle(box, radius, fill=fill, outline=outline, width=width)

def build_art():
    im = Image.new("RGB", (W, H), "#091316")
    d = ImageDraw.Draw(im)
    # Subtle blue-green vertical wash and fine instrument-panel grid.
    for y in range(H):
        t = y / H
        col = (int(8 + 5*t), int(17 + 11*t), int(21 + 13*t))
        d.line((0, y, W, y), fill=col)
    for x in range(0, W, 32): d.line((x, 70, x, H), fill="#101f23", width=1)
    for y in range(80, H, 32): d.line((0, y, W, y), fill="#101f23", width=1)
    # Header.
    d.text((22, 12), "AC3 TECHNOLOGIES", font=font(12, True), fill="#d6e4e6")
    d.text((20, 29), "PURE ZEN", font=font(26, True), fill="#f0f7f6")
    d.text((202, 39), "FOUR-PART SYNTHESIS  /  STUDIO", font=font(11, True), fill="#45d8cf")
    rounded(d, (455, 10, 860, 61), "#111d21", "#294148", 8)
    d.text((475, 15), "PROGRAM", font=font(9, True), fill="#80969b")
    d.text((1084, 18), "QUALITY", font=font(9, True), fill="#81969a")
    d.line((16, 70, W-16, 70), fill="#32747a", width=2)
    # Main working areas.
    rounded(d, (16, 82, 194, 462), "#101a1e", "#294047")
    rounded(d, (205, 82, 906, 462), "#101a1e", "#294047")
    rounded(d, (917, 82, 1264, 462), "#101a1e", "#294047")
    d.text((31, 95), "PARTIAL MAP", font=font(14, True), fill="#dce8e8")
    d.text((225, 95), "SOUND SHAPER", font=font(14, True), fill="#dce8e8")
    d.text((936, 95), "MODULATION + FX", font=font(14, True), fill="#dce8e8")
    for y in (120,):
        d.line((27,y,183,y), fill="#294047")
        d.line((218,y,893,y), fill="#294047")
        d.line((930,y,1251,y), fill="#294047")
    # Group headings and divider lines. Dynamic knobs sit below these captions.
    for x, title in ((224,"OSCILLATOR"),(438,"FILTER"),(652,"AMP")):
        d.text((x, 133), title, font=font(11, True), fill="#49d9d1")
        d.line((x,151,x+195,151), fill="#25383d")
    d.text((936,133), "LFO + EFFECTS", font=font(11, True), fill="#49d9d1")
    d.line((936,151,1247,151), fill="#25383d")
    # Part cards are live grouped buttons drawn as film states below.
    # Q-Link strip: real controls are generated over each slot.
    rounded(d,(16,474,1264,612),"#101a1e","#294047",10)
    d.text((30,482),"Q-LINK CONTROL BANK",font=font(11,True),fill="#94a9ad")
    slot=153
    for i in range(8):
        x=24+i*slot
        if i: d.line((x-5,500,x-5,602),fill="#273a40")
        d.ellipse((x+3,500,x+27,524),fill="#123c40",outline="#43e4d7",width=2)
        d.text((x+15,512),str(i+1),font=font(10,True),fill="#d7f6f2",anchor="mm")
    return im

def focus_data():
    return obj(("version",1),("backgroundColour","19000000"),("outlineColour",ACCENT),
               ("backgroundInset",2.0),("outlineThickness",1.0))

def label_data(kind, colour, height, justify):
    return obj(("version",1),("textStyle",obj(("version",1),
        ("font",obj(("version",1),("name","Titillium Web"),("style","SemiBold"),("height",float(height)))),
        ("colour",colour),("justification",justify),("case","Original"))),
        ("type",kind),("handleName","Data"))

def cdef(children):
    return obj(("version",2),("actions",[action("Mouse Down","Q-Link","Data","")]),
               ("backgroundData",obj(("version",1),
                 ("focussed",obj(("version",1),("colour","00000000"),("image",""))),
                 ("unfocussed",obj(("version",1),("colour","00000000"),("image",""))))),
               ("ignoreMousePresses",False),("disableCoarseDataWheel",False),("componentsData",children))

def child(name, typ, data, bounds, when="Always"):
    return entry(name,typ,data,bounds,"No","Show",when)

def knob_card(size=56):
    # Local component 112x100, used for the main panel controls.
    children=[child("focus","Focus",focus_data(),"0 0 112 100","WhenFocussed"),
        child("knob","Knob",knob_filmstrip_data("knob_uni_84.png",127),"26 0 60 60"),
        child("name","Label",label_data("Name",MUTED,11,"horizontallyCentred verticallyCentred"),"2 62 108 16"),
        child("value","Label",label_data("Value",TEXT,13,"horizontallyCentred verticallyCentred"),"2 78 108 18")]
    return cdef(children)

def qlink_card():
    children=[child("focus","Focus",focus_data(),"0 0 148 95","WhenFocussed"),
        child("knob","Knob",knob_filmstrip_data("knob_uni_84.png",127),"4 14 60 60"),
        child("name","Label",label_data("Name",MUTED,9,"left verticallyCentred"),"69 26 76 20"),
        child("value","Label",label_data("Value",TEXT,14,"left verticallyCentred"),"69 48 76 24")]
    return cdef(children)

def button_component():
    children=[]
    return cdef(children)

def make_part_images():
    import math
    for i in range(4):
        for active,suffix in ((True,"on"),(False,"off")):
            im=Image.new("RGBA",(158,64),(0,0,0,0)); d=ImageDraw.Draw(im)
            fill="#173d40" if active else "#142328"
            edge="#e5b766" if active else "#30474d"
            accent="#f4c979" if active else "#46d9d0"
            rounded(d,(1,1,156,62),fill,edge,7,2 if active else 1)
            d.text((13,24),f"PART {i+1}",font=font(11,True),fill="#f1f5f5")
            pts=[]
            for xx in range(61):
                yy=31+int(12*math.sin(xx/8+i*.5)*math.sin(xx/22+.5))
                pts.append((88+xx,yy))
            d.line(pts,fill=accent,width=2)
            im.save(OUT/f"studio_part_{i+1}_{suffix}.png",optimize=True)

def main():
    OUT.mkdir(exist_ok=True)
    build_art().save(OUT/"bg_studio.png",optimize=True)
    # Reuse the original filmstrip kit already tracked in skins.
    if not (OUT/"knob_uni_84.png").exists():
        base=Image.open(OUT/"knob_uni.png").convert("RGBA")
        frame_h=base.height//127
        strip=Image.new("RGBA",(84,84*127),(0,0,0,0))
        for i in range(127): strip.paste(base.crop((0,i*frame_h,base.width,(i+1)*frame_h)).resize((84,84),Image.Resampling.LANCZOS),(0,i*84))
        strip.save(OUT/"knob_uni_84.png",optimize=True)
    controls=[]
    # id, visible label, bounds. The edits all exist in visitParams()/edit-buffer.
    panel=[
      (294,"OSC TYPE",(218,164)),(295,"WAVE",(324,164)),(303,"SEMITONE",(218,273)),(304,"FINE",(324,273)),
      (314,"CUTOFF",(432,164)),(315,"RESONANCE",(538,164)),(312,"FILTER TYPE",(432,273)),(313,"SLOPE",(538,273)),
      (327,"ATTACK",(646,164)),(328,"DECAY",(752,164)),(329,"SUSTAIN",(646,273)),(330,"RELEASE",(752,273)),
      (333,"LFO 1 RATE",(930,164)),(337,"LFO 1 DEPTH",(1038,164)),(340,"LFO 2 RATE",(1146,164)),
      (23,"FX MIX",(930,273)),(20,"FX TYPE",(1038,273)),(26,"REVERB TIME",(1146,273)),
    ]
    for p,label,(x,y) in panel:
        controls.append(entry(label,"knobCard",obj(("version",1),("handleName","Data")),
            f"{x} {y} 112 100","Yes","Hide","Always",remap=[("Data",f"Parameter {p}")]))
    controls.append(entry("program name","Label",label_data("Name", "fff1dab0", 19,
        "horizontallyCentred verticallyCentred"),"475 26 365 25","No","Show","Always",
        remap=[("Data","Parameter 864")]))
    controls.append(entry("quality value","Label",label_data("Value", "ffc4d6d8", 13,
        "left verticallyCentred"),"1084 31 86 21","No","Show","Always",
        remap=[("Data","Parameter 291")]))
    # Part selector: a true grouped button mapped to the plugin's Partial parameter.
    make_part_images()
    btns=[]
    for i in range(4):
        y=138+i*76
        btns.append(entry(f"part {i+1}","Button",obj(("version",2),("onImage",f"studio_part_{i+1}_on.png"),
          ("offImage",f"studio_part_{i+1}_off.png"),("buttonId",i),("numButtonsInGroup",4),
          ("handleName","Data"),("gestureBehaviour","Instant")),
          f"27 {y} 158 64","Yes","Hide","Always",remap=[("Data","Parameter 17")]))
    controls.extend(btns)
    # Eight on-screen Q-Link slots. Screen Mode maps the same parameters.
    qmap=[314,315,327,330,333,337,23,26]
    qlabels=["Cutoff","Resonance","Env Attack","Env Release","LFO 1 Rate","LFO 1 Depth","FX Mix","Reverb Time"]
    qentries=[]
    for i,(p,label) in enumerate(zip(qmap,qlabels)):
        x=24+i*153
        qentries.append(entry(label,"qlinkCard",obj(("version",1),("handleName","Data")),
          f"{x} 516 148 95","Yes","Hide","Always",remap=[("Data",f"Parameter {p}")]))
    controls+=qentries
    defs=[obj(("key","knobCard"),("value",knob_card())),obj(("key","qlinkCard"),("value",qlink_card()))]
    side_focused=obj(("version",1),("colour","00000000"),("image","bg_studio.png"))
    side_idle=obj(("version",1),("colour","00000000"),("image","bg_studio.png"))
    root_component=obj(("version",2),("actions",[]),
       ("backgroundData",obj(("version",1),("focussed",side_focused),("unfocussed",side_idle))),
       ("ignoreMousePresses",False),("disableCoarseDataWheel",False),("componentsData",controls))
    tab=obj(("version",1),("tabName","STUDIO"),("fnKeyIndex",0),("fnKeySubIndex",0),
      ("componentDefinition",root_component),
      ("qlinkBoundsData",["0 516 1224 95","0 516 1224 95"]))
    component_defs=obj(("version",2),("importFiles",[]),("localComponentDefinitions",defs))
    page=obj(("version",1),("componentDefinitions",component_defs),("replacementStrings",[]),
             ("info",obj(("version",1),("type","CompleteDescription"))),("tabs",[tab]))
    tui=obj(("pageData",page))
    (OUT/"TUI.json").write_text(dump_json(tui)+"\n",encoding="utf-8")
    q=[-1]*16
    for i,p in enumerate(qmap): q[i]=p
    qlinks={"version":4,"info":{"version":1,"type":"CompleteDescription"},
      "Screen Mode Q-Links":{"version":4,"map":[{"Tab":1,"SubTab":1,"Bank Direction":"Row",
        "Q-Links":{f"Q-Link {i+1}":q[i] for i in range(16)}}]},
      "Program Mode Q-Links":{"Q-Link 1":0,"Q-Link 2":1,"Q-Link 3":2,"Q-Link 4":3,
        "Q-Link 5":4,"Q-Link 6":5,"Q-Link 7":6,"Q-Link 8":7,"Q-Link 9":8,"Q-Link 10":9,
        "Q-Link 11":10,"Q-Link 12":11,"Q-Link 13":0,"Q-Link 14":13,"Q-Link 15":14,"Q-Link 16":15}}
    (OUT/"Q-Links.json").write_text(json.dumps(qlinks,indent=2)+"\n",encoding="utf-8")
    # Static companion preview, using the exact component rectangles above.
    # The installed skin uses live labels and values instead.
    preview=Image.open(OUT/"bg_studio.png").convert("RGBA")
    pd=ImageDraw.Draw(preview)
    strip=Image.open(OUT/"knob_uni_84.png").convert("RGBA")
    frame_h=strip.height//127
    knob=strip.crop((0,63*frame_h,84,64*frame_h)).resize((60,60),Image.Resampling.LANCZOS)
    for i in range(4):
        y=138+i*76
        part=Image.open(OUT/f"studio_part_{i+1}_{'on' if i==1 else 'off'}.png").convert("RGBA")
        preview.alpha_composite(part,(27,y))
    preview_controls=[(294,"OSC TYPE","VA"),(295,"WAVE","SAW"),(303,"SEMITONE","0"),(304,"FINE","+4"),
      (314,"CUTOFF","3.20 kHz"),(315,"RESONANCE","0.72"),(312,"FILTER TYPE","LPF"),(313,"SLOPE","24 dB"),
      (327,"ATTACK","0.32 s"),(328,"DECAY","1.28 s"),(329,"SUSTAIN","0.68"),(330,"RELEASE","2.40 s"),
      (333,"LFO 1 RATE","0.25 Hz"),(337,"LFO 1 DEPTH","+36%"),(340,"LFO 2 RATE","1.00 Hz"),
      (23,"FX MIX","28%"),(20,"FX TYPE","Chorus"),(26,"REVERB TIME","2.4 s")]
    for p,label,value in preview_controls:
        x,y=next((x,y) for pp,_,(x,y) in panel if pp==p)
        preview.alpha_composite(knob,(x+26,y))
        pd.text((x+56,y+67),label,font=font(9,True),fill="#9ab0b5",anchor="mm")
        pd.text((x+56,y+84),value,font=font(11,True),fill="#edf4f4",anchor="mm")
    for i,(label,value) in enumerate(zip(qlabels,["3.20 kHz","0.72","0.32 s","2.40 s","0.25 Hz","+36%","28%","2.4 s"])):
        x=24+i*153
        preview.alpha_composite(knob.resize((54,54),Image.Resampling.LANCZOS),(x+6,535))
        pd.text((x+69,548),label,font=font(8,True),fill="#9ab0b5")
        pd.text((x+69,568),value,font=font(11,True),fill="#edf4f4")
    preview.convert("RGB").save(OUT/"studio-ui-preview.png",optimize=True)
    print("Wrote one-page STUDIO TUI: 18 edit controls, 4 partial selectors, 8 Q-Link bindings")

if __name__ == "__main__": main()
