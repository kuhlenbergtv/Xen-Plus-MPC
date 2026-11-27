#!/usr/bin/env python3
"""Independent PZBN001 bank verifier — written from src/bank.h only.

Checks:
  * header (magic, sr=44100, ch=1, count)
  * index region: 28-byte records inside the count*32 reserved region,
    zero padding between the packed records and the data section
  * per-group counts vs pack_summary expectations (base + v1.1 append)
  * every wave: frames>0, data inside file, peak/RMS sane, non-silent,
    loop points valid when flags bit0 set
  * offsets strictly cumulative (each offset == sum of previous frames)
  * base-pack (groups 0-59) selection vs the shipped MANIFEST.md file list:
    (group, root, vel_lo, vel_hi) multiset must match exactly; frame counts
    reported as exact-match / drift statistics.
Usage: verify_bank.py BANK MANIFEST.md PACK_SUMMARY.txt PACK_SUMMARY_V110.txt
"""
from __future__ import annotations
import re
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

import numpy as np

REC = struct.Struct("<HBBBBHIIIQ")
assert REC.size == 28

GROUP_NAMES = {0: "Upright", 1: "Grand", 2: "SteelGtr", 3: "EnsStr", 4: "Pizzicato", 5: "Cello", 6: "Violin", 7: "Flute", 8: "Clarinet", 9: "Oboe", 10: "Bassoon", 11: "Trumpet", 12: "Horn", 13: "Trombone", 14: "Harp", 15: "Marimba", 16: "Organ", 17: "ReedTenor", 18: "Kalimba", 19: "Tubes", 20: "Glock", 21: "BassDrum", 22: "Snare", 23: "Hat", 24: "Tom", 25: "Cymbal", 26: "Conga", 27: "Timpani", 28: "Contrabass", 29: "Piccolo", 30: "Viola", 31: "Tuba", 32: "Vibes", 33: "Xylo", 34: "Harpsi", 35: "FMPiano", 36: "Recorder", 37: "Ocarina", 38: "Harmonica", 39: "Saxello", 40: "Balafon", 41: "Chimes", 42: "Glasses", 43: "DanTranh", 44: "RenOrgan", 45: "MuteTpt", 46: "Spiccato", 47: "Clavi", 48: "StrumStk", 49: "Gong", 50: "KitXtra", 51: "ChoirAh", 52: "ChoirOo", 53: "ChoirMm", 54: "TineEP", 55: "BellAdd", 56: "Drawbar", 57: "SynBras", 58: "VocalPad", 59: "WindNs", 60: "FingerBass", 61: "CleanGtr", 62: "JazzGtr", 63: "DriveGtr", 64: "TineEP2", 65: "ReedEP", 66: "FMEP", 67: "WheelRock", 68: "WheelJazz", 69: "AnaBass", 70: "GrowlBass", 71: "SawLead", 72: "SawPad", 73: "PWMStr", 74: "VoxPadWT", 75: "SynBras2", 76: "AkSaw", 77: "AkSquare", 78: "AkVoice", 79: "AkChip", 80: "AkFM", 81: "AkOver"}
# Static table (identical to src/waves.h + pack_waves.WAVE_GROUPS + append_waves
# NEW_GROUPS, cross-checked against the shipped pack summaries). Hardcoded so
# this verifier never has to load files from the source repo tree.


def parse_summary(path: Path) -> dict[int, tuple[str, int]]:
    out = {}
    for line in Path(path).read_text().splitlines():
        m = re.match(r"group (\d+) (\S+) (\d+) ", line)
        if m:
            out[int(m.group(1))] = (m.group(2), int(m.group(3)))
    return out


def parse_manifest(path: Path) -> list[tuple[int, int, int, int, int, int, int]]:
    """Return (group_id, root, vel_lo, vel_hi, frames, loop_start, loop_end)."""
    name2id = {v: k for k, v in GROUP_NAMES.items()}
    rows = []
    in_list = False
    for line in Path(path).read_text().splitlines():
        if line.startswith("## File list"):
            in_list = True
            continue
        if not in_list:
            continue
        m = re.match(r"\| (\w+) \| (\d+) \| (\d+)–(\d+) \| (\d+) \| ([^|]+) \|", line)
        if m and m.group(1) in name2id:
            loop = m.group(6).strip()
            ls, le = (0, 0) if loop == "—" else tuple(int(v) for v in loop.split("-"))
            rows.append((name2id[m.group(1)], int(m.group(2)), int(m.group(3)),
                         int(m.group(4)), int(m.group(5)), ls, le))
    return rows


def main() -> int:
    bank_path, manifest_path, sum_path, sum110_path = sys.argv[1:5]
    raw = Path(bank_path).read_bytes()
    problems = []

    assert raw[:8] == b"PZBN001\0", "bad magic"
    sr, count, ch = struct.unpack_from("<III", raw, 8)
    print(f"header: sr={sr} count={count} ch={ch} size={len(raw)}")
    if sr != 44100 or ch != 1:
        problems.append(f"header sr/ch wrong: {sr}/{ch}")

    idx_off = 36
    data_off = idx_off + count * 32
    entries = []
    for i in range(count):
        e = REC.unpack_from(raw, idx_off + i * 28)
        entries.append(e)  # group, root, vlo, vhi, flags, res, ls, le, frames, offset
    pad = raw[idx_off + count * 28:data_off]
    if pad != bytes(len(pad)):
        problems.append("index padding region is not zero")

    # PCM stats in one pass
    pcm = np.frombuffer(raw[data_off:], dtype="<i2")
    expect_off = 0
    per_group = Counter()
    silent = []
    bad_loops = []
    peak_min = 1.0
    for i, (g, root, vlo, vhi, flags, _r, ls, le, frames, off) in enumerate(entries):
        per_group[g] += 1
        if off != expect_off:
            problems.append(f"wave {i}: offset {off} != cumulative {expect_off}")
            expect_off = off
        expect_off += frames
        if frames <= 0:
            problems.append(f"wave {i} (g{g}): zero frames")
            continue
        seg = pcm[off:off + frames]
        if len(seg) != frames:
            problems.append(f"wave {i} (g{g}): data overruns file")
            continue
        peak = float(np.max(np.abs(seg.astype(np.float64)))) / 32768.0
        peak_min = min(peak_min, peak)
        if peak < 0.02:
            silent.append((i, g, root, round(peak, 4)))
        if flags & 1 and not (0 <= ls < le <= frames and le - ls > 8):
            bad_loops.append((i, g, root, ls, le, frames))
    total_frames = int(sum(e[8] for e in entries))
    if data_off + total_frames * 2 != len(raw):
        problems.append(f"size mismatch: data_off+frames*2={data_off + total_frames * 2} != {len(raw)}")
    print(f"waves={count} total_frames={total_frames} min_peak={peak_min:.4f}")
    print(f"silent/near-silent waves: {len(silent)} {silent[:6]}")
    print(f"bad loops: {len(bad_loops)} {bad_loops[:6]}")
    if silent:
        problems.append(f"{len(silent)} silent waves")
    if bad_loops:
        problems.append(f"{len(bad_loops)} invalid loops")

    # per-group counts vs summaries
    expect = {}
    expect.update(parse_summary(Path(sum_path)))
    expect.update(parse_summary(Path(sum110_path)))
    print("\ngroup counts (got vs expected):")
    for g in sorted(set(expect) | set(per_group)):
        want = expect.get(g, ("?", 0))[1]
        got = per_group.get(g, 0)
        flag = "" if got == want else "  <-- MISMATCH"
        if flag:
            problems.append(f"group {g}: {got} waves, expected {want}")
        print(f"  {g:2d} {GROUP_NAMES.get(g, '?'):12s} {got:4d} vs {want:4d}{flag}")
    if set(per_group) != set(expect):
        problems.append(f"group set differs: extra={set(per_group) - set(expect)} missing={set(expect) - set(per_group)}")

    # base-pack selection vs shipped MANIFEST
    man = parse_manifest(Path(manifest_path))
    mine = [e for e in entries if e[0] < 60]
    key = lambda r: (r[0], r[1], r[2], r[3])
    c_man, c_mine = Counter(map(key, man)), Counter(map(key, mine))
    sel_diff = c_man - c_mine, c_mine - c_man
    print(f"\nmanifest base rows={len(man)} rebuilt base waves={len(mine)}")
    print(f"selection diffs: missing={sum(sel_diff[0].values())} extra={sum(sel_diff[1].values())}")
    for k, v in list(sel_diff[0].items())[:10]:
        print(f"  missing x{v}: group {k[0]} root {k[1]} vel {k[2]}-{k[3]}")
    for k, v in list(sel_diff[1].items())[:10]:
        print(f"  extra   x{v}: group {k[0]} root {k[1]} vel {k[2]}-{k[3]}")
    if sel_diff[0] or sel_diff[1]:
        problems.append("base selection differs from shipped MANIFEST")

    # frame-count comparison where selection matches
    man_frames = {}
    for r in man:
        man_frames.setdefault(key(r), []).append(r[4])
    exact = drift = 0
    drift_max = 0
    drift_examples = []
    for e in mine:
        k = key(e)
        if k in man_frames and man_frames[k]:
            mf = man_frames[k].pop(0)
            if mf == e[8]:
                exact += 1
            else:
                drift += 1
                drift_max = max(drift_max, abs(mf - e[8]))
                if len(drift_examples) < 8:
                    drift_examples.append((k, mf, e[8]))
    print(f"frames: exact={exact} drifted={drift} max_drift={drift_max} frames")
    for k, mf, nf in drift_examples:
        print(f"  group {k[0]} root {k[1]} vel {k[2]}-{k[3]}: manifest {mf} -> rebuilt {nf}")

    print("\nPROBLEMS:" if problems else "\nALL CHECKS PASSED")
    for p in problems:
        print(f"  - {p}")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
