#!/usr/bin/env python3
"""Pure Zen v1.1: append new wave groups (60+) to Content/waves/bank.bin.

Existing waves 0..N-1 keep their bytes and order (index entries and PCM are
copied verbatim), so every v1.0.x program renders bit-identically. New
groups are appended after them; offsets stay relative to the data section.

Sources (all CC0 or AC3-original):
  Karoryfer Fashionbass (CC0), FreePats FSBS electric guitars (CC0),
  FreePats Synth Brass 1 (CC0), AKWF single-cycle waveforms (CC0,
  Kristoffer Ekstrand), and AC3/Meridian original renders (EP, tonewheel,
  analog and wavetable synths; no third-party audio).
"""
from __future__ import annotations
import os, sys, struct, hashlib
from pathlib import Path
from concurrent.futures import ProcessPoolExecutor
import numpy as np

sys.path.insert(0, str(Path(__file__).parent))
import pack_waves as pw
from sfz_collect import read_sfz, pick

ROOT = Path(__file__).resolve().parents[1]
BANK = ROOT / "Content/waves/bank.bin"
M = Path("/home/hatch/workspace/xenology-rebuild/libs/meridian-samples")
AK = Path("/home/hatch/workspace/xenology-rebuild/libs/purezen-research/akwf/AKWF")
RENDER = Path("/home/hatch/workspace/xenology-rebuild/work/akwf-render")
BASE_COUNT = 1169  # v1.0.x waves, frozen

KARO = "Karoryfer Samples Fashionbass (CC0)"
FREEPATS = "FreePats (CC0)"
AC3 = "AC3 Technologies original render (Meridian engine)"
AKWF = "AKWF single-cycle waveforms (CC0, Kristoffer Ekstrand)"

def sfz(rel):
    p = M / rel
    return p if p.suffix == ".sfz" else next(p.rglob("*.sfz"))

# (id, name, category, source-label, sfz, step, max_vels, sustain, max_sec)
NEW_SFZ = [
    (60, "FingerBass", 4,  KARO,     "basses/fashionbass/fashionbass_clean.sfz", 4, 2, False, 1.8),
    (61, "CleanGtr",   19, FREEPATS, "guitars/eguitar-fsbs-clean",               3, 2, False, 2.0),
    (62, "JazzGtr",    19, FREEPATS, "guitars/eguitar-fsbs-jazz",                3, 2, False, 2.0),
    (63, "DriveGtr",   19, FREEPATS, "guitars/eguitar-fsbs-dist1",               3, 2, True,  1.6),
    (64, "TineEP2",    18, AC3,      "electric-pianos/meridian-ep-rhodes/meridian-ep-rhodes.sfz", 4, 2, False, 2.2),
    (65, "ReedEP",     18, AC3,      "electric-pianos/meridian-ep-wurli/meridian-ep-wurli.sfz",   4, 2, False, 2.0),
    (66, "FMEP",       18, AC3,      "electric-pianos/meridian-fm-classic/meridian-fm-classic.sfz", 5, 2, False, 2.0),
    (67, "WheelRock",  9,  AC3,      "organs/meridian-tonewheel-rock-full/meridian-tonewheel-rock-full.sfz", 3, 1, True, 1.2),
    (68, "WheelJazz",  9,  AC3,      "organs/meridian-tonewheel-jazz-perc/meridian-tonewheel-jazz-perc.sfz", 3, 1, True, 1.2),
    (69, "AnaBass",    4,  AC3,      "synth/meridian-analog-bass/meridian-analog-bass.sfz", 4, 2, True, 1.2),
    (70, "GrowlBass",  4,  AC3,      "synth/meridian-wt-growl-bass/meridian-wt-growl-bass.sfz", 4, 2, True, 1.2),
    (71, "SawLead",    3,  AC3,      "synth/meridian-analog-supersaw-lead/meridian-analog-supersaw-lead.sfz", 4, 1, True, 1.2),
    (72, "SawPad",     2,  AC3,      "synth/meridian-analog-supersaw-pad/meridian-analog-supersaw-pad.sfz", 4, 1, True, 1.8),
    (73, "PWMStr",     2,  AC3,      "synth/meridian-analog-pwm-strings/meridian-analog-pwm-strings.sfz", 4, 1, True, 1.8),
    (74, "VoxPadWT",   13, AC3,      "synth/meridian-wt-vocal-pad/meridian-wt-vocal-pad.sfz", 4, 1, True, 1.8),
    (75, "SynBras2",   17, FREEPATS, "synth/synth-brass-1",                                      3, 1, True, 1.4),
]
# (id, name, category, file)
NEW_AKWF = [
    (76, "AkSaw",    10, "AKWF_bw_sawbright/AKWF_bsaw_0001.wav"),
    (77, "AkSquare", 10, "AKWF_bw_squ/AKWF_squ_0010.wav"),
    (78, "AkVoice",  13, "AKWF_hvoice/AKWF_hvoice_0010.wav"),
    (79, "AkChip",   16, "AKWF_oscchip/AKWF_oscchip_0005.wav"),
    (80, "AkFM",     10, "AKWF_fmsynth/AKWF_fmsynth_0010.wav"),
    (81, "AkOver",   10, "AKWF_overtone/AKWF_overtone_0005.wav"),
]
NEW_GROUPS = [(g[0], g[1], g[2]) for g in NEW_SFZ] + [(g[0], g[1], g[2]) for g in NEW_AKWF]


def render_cycle_roots(src: Path, name: str) -> list[tuple[int, Path]]:
    """Band-limited, exact-pitch looped renders of one single-cycle wave."""
    x, sr = pw.read_wav_mono(str(src))
    X = np.fft.rfft(x - np.mean(x))
    out = []
    RENDER.mkdir(parents=True, exist_ok=True)
    for root in range(24, 109, 6):
        f = 440.0 * 2 ** ((root - 69) / 12)
        best = None
        for L in range(4096, 12289):
            k = round(f * L / 44100)
            if k < 1:
                continue
            c = abs(1200 * np.log2(k * 44100 / L / f))
            if best is None or c < best[0]:
                best = (c, L, k)
        _, L, k = best
        fmax = f * 2 ** (6 / 12)
        nh = min(len(X) - 1, int(19000 / fmax))
        Y = np.zeros(L // 2 + 1, complex)
        for h in range(1, nh + 1):
            if h * k < len(Y) - 1:
                Y[h * k] = X[h] * (L / len(x)) * k / k
        y = np.fft.irfft(Y, L)
        y = np.tile(y, 3)
        y = 0.7 * y / (np.max(np.abs(y)) + 1e-12)
        p = RENDER / f"{name}_{root}.wav"
        pw.write_wav16(p, y)
        out.append((root, p))
    return out


def collect():
    jobs = []
    for gid, name, cat, src, rel, step, mv, sus, ms in NEW_SFZ:
        regs = read_sfz(sfz(rel))
        for root, vlo, vhi, path in pick(regs, step, mv):
            jobs.append(pw.Job(gid, root, vlo, vhi, path, sustain=sus, max_sec=ms, source=src))
    for gid, name, cat, rel in NEW_AKWF:
        for root, p in render_cycle_roots(AK / rel, name):
            jobs.append(pw.Job(gid, root, 1, 127, p, source=AKWF, whole_loop=True))
    return jobs


def main():
    raw = BANK.read_bytes()
    assert raw[:8] == b"PZBN001\0"
    sr, count, ch = struct.unpack_from("<III", raw, 8)
    assert count == BASE_COUNT, f"bank already has {count} waves (expected {BASE_COUNT}); rebuild from v1.0.x bank"
    idx_off = 8 + 12 + 16
    # bank.h: 28-byte records packed at the start of a count*32-byte region.
    E = struct.calcsize("<HBBBBHIIIQ")
    assert E == 28
    data_off = idx_off + count * 32
    old_idx = raw[idx_off:idx_off + count * E]
    assert raw[idx_off + count * E:data_off] == bytes(data_off - idx_off - count * E)
    old_data = raw[data_off:]
    old_frames = len(old_data) // 2

    jobs = collect()
    print(f"{len(jobs)} new waves", flush=True)
    with ProcessPoolExecutor(max_workers=min(8, os.cpu_count() or 4)) as ex:
        results = list(ex.map(pw.process_one, [pw.job_tuple(j) for j in jobs]))
    # v1.1.1: remove DC from looped new waves (NiNi: PWMStr loops up to
    # 0.18, GrowlBass 0.066, DriveGtr 0.046). The loop mean is subtracted
    # as a constant inside the loop (seams unchanged) and ramped in from
    # frame 0 so the attack does not start with a step.
    dc_fixed = 0
    for r in results:
        x = r["pcm"].astype(np.float64)
        ls, le = int(r["loop_start"]), int(r["loop_end"])
        if le > ls + 16 and le <= len(x):
            m = float(np.mean(x[ls:le]))
            if abs(m) > 0.002 * 32768:
                ramp = max(1, min(ls, 2205))
                off = np.full(len(x), m)
                off[:ramp] = m * np.arange(ramp) / ramp
                r["pcm"] = np.clip(np.round(x - off), -32767, 32767).astype(np.int16)
                dc_fixed += 1
    print(f"DC removed from {dc_fixed} looped waves", flush=True)
    # level-match new groups: loudest layer per group at -6 dBFS
    tgt = 10 ** (-6 / 20)
    by_g = {}
    for r in results:
        by_g.setdefault(r["group"], []).append(r)
    for g, rs in by_g.items():
        mx = max(float(np.max(np.abs(r["pcm"].astype(np.float64)))) / 32768 for r in rs)
        if mx > 1e-6:
            gain = tgt / mx
            for r in rs:
                y = np.clip(r["pcm"].astype(np.float64) * gain, -32767, 32767)
                r["pcm"] = y.astype(np.int16)
    results.sort(key=lambda r: (r["group"], r["root"], r["vel_lo"]))

    new_count = count + len(results)
    tmp = BANK.with_suffix(".bin.tmp")
    with open(tmp, "wb") as f:
        f.write(raw[:8])
        f.write(struct.pack("<III", sr, new_count, ch))
        f.write(raw[20:idx_off])
        f.write(old_idx)
        cur = old_frames
        for r in results:
            f.write(struct.pack("<HBBBBHIIIQ", r["group"], r["root"], r["vel_lo"], r["vel_hi"],
                                r["flags"], 0, r["loop_start"], r["loop_end"], r["frames"], cur))
            cur += r["frames"]
        f.write(bytes(new_count * 32 - new_count * E))
        assert f.tell() == idx_off + new_count * 32
        f.write(old_data)
        for r in results:
            f.write(np.ascontiguousarray(r["pcm"]).tobytes())
    os.replace(tmp, BANK)
    sz = BANK.stat().st_size
    print(f"bank {new_count} waves, {sz} bytes ({sz/1048576:.2f} MB) sha256={hashlib.sha256(BANK.read_bytes()).hexdigest()}")
    with open(Path("/home/hatch/workspace/xenology-rebuild/work/pack_summary_v110.txt"), "w") as f:
        for gid, name, cat in NEW_GROUPS:
            rs = by_g.get(gid, [])
            mb = sum(r["frames"] for r in rs) * 2 / 1048576
            src = next((s for s in [x for x in NEW_SFZ if x[0] == gid] for s in [s[3]]), AKWF)
            line = f"group {gid} {name} {len(rs)} {mb:.2f}MB  {src}"
            print(line); f.write(line + "\n")


if __name__ == "__main__":
    main()
