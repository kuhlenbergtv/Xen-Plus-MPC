#!/usr/bin/env python3
"""Invert shipped normalised readback -> plain ToneParams values (float32,
mirroring mpc_plugin.h Param::toPlain), validate 100% on the known 296
against source_flat.tsv, then emit presets_v123.h for the 130 v1.2.3 rows."""
import struct, sys
import numpy as np

REC = "/home/hatch/workspace/xenology-convert/recovery/"
WIDE = {62, 81, 93, 95, 115, 135, 146, 304, 323, 335, 337}  # from VALIDATION.md

def f32(x):
    return struct.unpack('f', struct.pack('f', float(x)))[0]

def load_dump(path):
    names, rows = [], []
    with open(path) as fh:
        for line in fh:
            p = line.rstrip('\n').split('\t')
            names.append(p[1])
            rows.append([f32(float(v)) for v in p[2:]])
    return names, rows

def load_source(path):
    names, cats, rows = [], [], []
    with open(path) as fh:
        for line in fh:
            p = line.rstrip('\n').split('\t')
            names.append(p[1]); cats.append(int(p[2]))
            rows.append([f32(float(v)) for v in p[3:]])
    return names, cats, rows

defs = []
with open(REC + "param_defs.tsv") as fh:
    for line in fh:
        p = line.rstrip('\n').split('\t')
        defs.append((p[1], p[2], f32(float(p[3])), f32(float(p[4])), int(p[5])))
assert len(defs) == 833, len(defs)

def to_norm(plain, kind, lo, hi, nch):
    plain = np.float32(plain)
    if kind == 'bool':
        return np.float32(1.0) if plain >= np.float32(0.5) else np.float32(0.0)
    if kind == 'choice':
        if nch < 2: return np.float32(0.0)
        v = plain / np.float32(nch - 1)
        return np.float32(min(max(v, np.float32(0.0)), np.float32(1.0)))
    if hi == lo: return np.float32(0.0)
    p = np.float32(min(max(plain, np.float32(min(lo, hi))), np.float32(max(lo, hi))))
    return np.float32((p - lo) / (hi - lo))

def round_half_away(x):
    # std::round on a float32 value (held in a python float exactly)
    return float(np.floor(x + 0.5)) if x >= 0 else float(np.ceil(x - 0.5))

def to_plain(norm, kind, lo, hi, nch):
    n = np.float32(norm)
    if kind == 'bool':
        return 1.0 if n >= np.float32(0.5) else 0.0
    if kind == 'choice':
        if nch < 2: return 0.0
        return float(round_half_away(float(np.float32(n * np.float32(nch - 1)))))
    t = np.float32(np.float32(hi - lo) * n)
    t = np.float32(t + lo)
    if kind == 'int':
        return float(round_half_away(float(t)))
    return float(t)

def candidates(naive, kind, lo, hi, nch, target_norm):
    """All float32 within +-20 ulp of naive that re-normalise to target."""
    out = []
    x = np.float32(naive)
    # walk down 20, then up collecting
    vals = [x]
    y = x
    for _ in range(20):
        y = np.nextafter(y, np.float32(-np.inf), dtype=np.float32)
        vals.append(y)
    y = x
    for _ in range(20):
        y = np.nextafter(y, np.float32(np.inf), dtype=np.float32)
        vals.append(y)
    for v in vals:
        if to_norm(float(v), kind, lo, hi, nch) == np.float32(target_norm):
            out.append(float(v))
    return sorted(set(out))

def simplicity(v):
    """Lower = simpler: fewest decimal places whose decimal value rounds
    (to float32) to exactly this float32 — i.e. the shortest author-style
    decimal (3, 20, 31.92, 7.5 ...)."""
    for d in range(0, 10):
        s = '%.*f' % (d, v)
        if f32(float(s)) == v:
            return (d, len(s.lstrip('-0.')), abs(v))
    return (10, 9, abs(v))

def snap(naive, kind, lo, hi, nch, target_norm):
    cands = candidates(naive, kind, lo, hi, nch, target_norm)
    if not cands:
        return naive, 0
    if len(cands) == 1:
        return cands[0], 1
    best = min(cands, key=lambda c: (simplicity(c), abs(c - naive)))
    return best, len(cands)

def invert_row(normrow):
    plain = []
    stats = {'snapped': 0, 'candmax': 0}
    for j, (_id, kind, lo, hi, nch) in enumerate(defs):
        v = to_plain(normrow[j], kind, lo, hi, nch)
        if j in WIDE and kind == 'float':
            v2, nc = snap(v, kind, lo, hi, nch, normrow[j])
            if v2 != v:
                stats['snapped'] += 1
            stats['candmax'] = max(stats['candmax'], nc)
            v = v2
        plain.append(f32(v))
    return plain, stats

ship_names, S = load_dump(REC + "dump_shipped_arm64.tsv")
src_names, src_cats, SRC = load_source(REC + "source_flat.tsv")

# ---- validate on the known 296 (shipped rows 0..295 == source order) ----
bad = 0
snapdiff = 0
for i in range(296):
    assert ship_names[i] == src_names[i], (i, ship_names[i], src_names[i])
    plain, st = invert_row(S[i][:833])
    snapdiff += st['snapped']
    for j in range(833):
        if plain[j] != SRC[i][j]:
            bad += 1
            if bad <= 20:
                print(f"MISMATCH prog {i} ({src_names[i]}) idx {j} ({defs[j][0]}): "
                      f"inv={plain[j]!r} true={SRC[i][j]!r} norm={S[i][j]!r}")
    # category cross-check: source cat col vs flat idx 38
    assert int(plain[38]) == src_cats[i], (i, plain[38], src_cats[i])
print(f"validation: {296*833} values, mismatches={bad}, snap-corrected cells={snapdiff}")
if bad:
    sys.exit(1)
print("INVERSION VALIDATED 100% on the known 296.")

# ---- invert the 130 ----
rows130 = []
for i in range(296, 426):
    plain, st = invert_row(S[i][:833])
    # re-normalise check: every value must reproduce the readback exactly
    for j, (_id, kind, lo, hi, nch) in enumerate(defs):
        assert to_norm(plain[j], kind, lo, hi, nch) == np.float32(S[i][j]), (i, j)
    rows130.append((ship_names[i], int(plain[38]), plain))
print(f"130 inverted; all re-normalise to the shipped readback exactly.")

def fmt(v):
    if v == int(v) and abs(v) < 1e7:
        return str(int(v))
    return '%.9g' % v

with open("/home/hatch/workspace/xenology-convert/rebuild-src/src/presets_v123.h", "w") as fh:
    fh.write("""#pragma once
// Xenology v1.2.3 factory programs (130) — recovered from the shipped
// v1.2.5 engine binary. The v1.2.3 engine source was lost; these programs'
// parameter vectors were read back through the plugin's own VST2 interface
// (effSetProgram + getParameter, %.9g) and inverted to plain values with
// float32 arithmetic mirroring Param::toPlain. The inversion pipeline was
// validated on the 296 v1.2.0 programs first: it reproduces the v1.2.0
// source's flatten() output exactly (246,568/246,568 values), including
// snap-to-simple resolution at the 11 wide-range float indices where
// normalisation is many-to-one. Every value below re-normalises to the
// shipped readback bit-exactly. See recovery/VALIDATION.md.
#include "tone.h"
#include <vector>

// (included inside namespace purezen from presets.h, like presets_v120.h)

struct V123Row {
    const char* name;
    int cat;
    float v[833];
};

inline const V123Row kFactoryV123[130] = {
""")
    for name, cat, plain in rows130:
        fh.write('    { "%s", %d, {' % (name, cat))
        fh.write(", ".join(fmt(v) for v in plain))
        fh.write("} },\n")
    fh.write("""};

// Assigning mirror of flatten(): walks the same visitors in the same
// order, so the edit-buffer segments land back on the selected partial.
struct UnflattenV123 {
    const float* d;
    int n = 0;
    void f(const char*, const char*, float, float, float& x, const char*, int) { x = d[n++]; }
    void i(const char*, const char*, int, int, int& x, const char*) { x = (int)d[n++]; }
    void b(const char*, const char*, bool& x) { x = d[n++] >= 0.5f; }
    void c(const char*, const char*, const std::vector<std::string>&, int& x) { x = (int)d[n++]; }
};

inline std::vector<FactoryPreset> makeFactoryV123() {
    std::vector<FactoryPreset> o;
    o.reserve(130);
    for (const auto& row : kFactoryV123) {
        ToneParams t;
        UnflattenV123 u{row.v};
        visitParams(u, t);
        int sel = t.part_sel;
        if (sel < 1) sel = 1;
        if (sel > 4) sel = 4;
        visitEditPartial(u, t.p[sel - 1]);
        visitV06(u, t);
        visitEditV06(u, t.p[sel - 1]);
        visitV08(u, t);
        addP(o, row.name, catName(row.cat), row.cat, t);
    }
    return o;
}

// (end of the v1.2.3 recovery block)
""")
print("wrote presets_v123.h")
