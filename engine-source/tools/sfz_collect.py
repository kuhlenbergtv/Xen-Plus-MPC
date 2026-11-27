#!/usr/bin/env python3
"""Minimal SFZ reader for Pure Zen v1.1 wave imports.

Returns attack regions (first round-robin only, no release triggers,
default keyswitch only) as dicts: root, lovel, hivel, path.
"""
from __future__ import annotations
import re
from pathlib import Path
from collections import defaultdict

HDR = re.compile(r"<(\w+)>")
NOTE = {"c": 0, "d": 2, "e": 4, "f": 5, "g": 7, "a": 9, "b": 11}


def _note(v: str) -> int | None:
    v = v.strip()
    if re.fullmatch(r"-?\d+", v):
        return int(v)
    m = re.fullmatch(r"([a-gA-G])([#b]?)(-?\d)", v)
    if not m:
        return None
    n = NOTE[m.group(1).lower()] + (1 if m.group(2) == "#" else -1 if m.group(2) == "b" else 0)
    return (int(m.group(3)) + 1) * 12 + n


def _expand(path: Path, defines: dict, depth=0) -> str:
    txt = path.read_text(errors="replace")
    txt = re.sub(r"/\*.*?\*/", "", txt, flags=re.S)
    out = []
    for line in txt.splitlines():
        line = line.split("//")[0]
        m = re.match(r'\s*#define\s+(\$\w+)\s+(\S+)', line)
        if m:
            defines[m.group(1)] = m.group(2)
            continue
        m = re.match(r'\s*#include\s+"([^"]+)"', line)
        if m and depth < 8:
            inc = (path.parent / m.group(1)).resolve()
            if inc.exists():
                out.append(_expand(inc, defines, depth + 1))
            continue
        for k in sorted(defines, key=len, reverse=True):
            line = line.replace(k, defines[k])
        out.append(line)
    return "\n".join(out)


def _opcodes(chunk: str) -> dict:
    ops = {}
    # sample= can contain spaces: value runs until the next ' key=' token
    toks = re.split(r"\s+(?=[A-Za-z_][A-Za-z0-9_]*=)", chunk.strip())
    for t in toks:
        if "=" in t:
            k, v = t.split("=", 1)
            ops[k.strip()] = v.strip()
    return ops


def read_sfz(sfz: Path, sample_root: Path | None = None) -> list[dict]:
    sfz = Path(sfz)
    text = _expand(sfz, {})
    parts = HDR.split(text)
    ctrl, glob, master, group = {}, {}, {}, {}
    regions = []
    cur = None
    for i in range(1, len(parts), 2):
        h, body = parts[i].lower(), _opcodes(parts[i + 1])
        if h == "control":
            ctrl = dict(body)
        elif h == "global":
            glob, master, group = dict(body), {}, {}
        elif h == "master":
            master, group = dict(body), {}
        elif h == "group":
            group = dict(body)
        elif h == "region":
            r = {**glob, **master, **group, **body}
            regions.append(r)
    base = Path(sample_root) if sample_root else sfz.parent
    dp = ctrl.get("default_path", "").replace("\\", "/")
    out = []
    for r in regions:
        if "sample" not in r or r["sample"].startswith("*"):
            continue
        if r.get("trigger", "attack") not in ("attack", "first", "legato"):
            continue
        if float(r.get("lorand", "0")) > 0.0:
            continue
        if int(float(r.get("seq_position", "1"))) != 1:
            continue
        if "sw_last" in r and "sw_default" in r and r["sw_last"] != r["sw_default"]:
            continue
        if any(k.startswith(("on_locc", "on_hicc")) for k in r):
            continue
        root = _note(r.get("pitch_keycenter", r.get("key", "")) or "")
        if root is None:
            root = _note(r.get("lokey", "") or "")
        if root is None:
            continue
        p = (base / (dp + r["sample"].replace("\\", "/"))).resolve()
        if not p.exists():
            continue
        out.append({"root": root, "lovel": int(r.get("lovel", 1) or 1),
                    "hivel": int(r.get("hivel", 127) or 127), "path": p,
                    "hicc": any(k.startswith(("locc", "hicc")) for k in r)})
    return out


def pick(regions: list[dict], step: int = 3, max_vels: int = 2, lo=None, hi=None):
    """Thin to every `step` semitones and at most `max_vels` velocity layers.
    Returns [(root, vlo, vhi, path)] with layers re-spanning 1..127."""
    by_root = defaultdict(dict)
    for r in regions:
        if lo is not None and r["root"] < lo:
            continue
        if hi is not None and r["root"] > hi:
            continue
        key = (r["lovel"], r["hivel"])
        by_root[r["root"]].setdefault(key, r)
    roots = sorted(by_root)
    if not roots:
        return []
    keep = set([roots[0], roots[-1]])
    for m in range(roots[0], roots[-1] + 1, step):
        keep.add(min(roots, key=lambda x: (abs(x - m), x)))
    out = []
    for m in sorted(keep):
        layers = sorted(by_root[m].values(), key=lambda r: (r["hivel"], r["lovel"]))
        if len(layers) > max_vels:
            n = len(layers)
            idx = sorted(set(round(i * (n - 1) / (max_vels - 1)) for i in range(max_vels))) if max_vels > 1 else [n - 1 - n // 4]
            layers = [layers[i] for i in idx]
        for i, r in enumerate(layers):
            vlo = 1 if i == 0 else out[-1][2] + 1
            vhi = 127 if i == len(layers) - 1 else max(vlo, r["hivel"])
            out.append((m, vlo, vhi, r["path"]))
    return out
