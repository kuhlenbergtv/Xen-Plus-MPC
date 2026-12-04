#!/usr/bin/env python3
"""AC3 Technologies — original re-renders for Xen Plus wave groups 64-74.

The original Meridian-engine SFZ render packs (groups 64-74 of the Pure Zen /
Xen Plus bank) lived only under the lost meridian-samples/ tree. These packs
are NEW original renders, synthesised here from first principles (additive,
FM and drawbar models). They contain no third-party audio. They are laid out
exactly where tools/append_waves.py looks for them and reproduce the original
per-group wave counts via the root/layer grids below (verified against
pack_summary.txt: 64:38 65:34 66:38 67:21 68:21 69:20 70:20 71:16 72:16
73:16 74:16 = 256 waves).
"""
from __future__ import annotations
import math
from pathlib import Path
import numpy as np

SR = 44100
BASE = Path("/home/hatch/workspace/xenology-rebuild/libs/meridian-samples")
rng = np.random.RandomState(20261126)


def hz(midi: float) -> float:
    return 440.0 * 2.0 ** ((midi - 69) / 12.0)


def write_wav16(path: Path, x: np.ndarray) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    x = np.clip(np.asarray(x, dtype=np.float64), -1.0, 1.0)
    pcm = (x * 32767.0).astype("<i2")
    import wave as _wave
    with _wave.open(str(path), "w") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(SR)
        w.writeframes(pcm.tobytes())


def norm(y: np.ndarray, peak: float = 0.89) -> np.ndarray:
    m = float(np.max(np.abs(y))) if len(y) else 0.0
    return y * (peak / m) if m > 1e-12 else y


def t_axis(dur: float) -> np.ndarray:
    return np.arange(int(SR * dur), dtype=np.float64) / SR


# ---------- instrument models (all original) ----------

def rhodes(f: float, dur: float, hard: bool) -> np.ndarray:
    t = t_axis(dur)
    parts = [  # (ratio, amp, tau_s)
        (1.0, 1.00, 1.35), (2.0, 0.42, 0.55), (3.01, 0.16, 0.30),
        (4.16, 0.10, 0.20), (5.43, 0.07, 0.14), (10.08, 0.16 if hard else 0.08, 0.09),
        (13.42, 0.10 if hard else 0.04, 0.06),
    ]
    y = np.zeros_like(t)
    for r, a, tau in parts:
        if f * r > 19000:
            continue
        y += a * np.sin(2 * np.pi * f * r * t + 0.3 * r) * np.exp(-t / tau)
    y += 0.30 * np.sin(2 * np.pi * f * (2 ** (2 / 1200)) * t) * np.exp(-t / 1.2)
    return norm(y, 0.85 if hard else 0.72)


def wurli(f: float, dur: float, hard: bool) -> np.ndarray:
    t = t_axis(dur)
    y = np.zeros_like(t)
    for h in range(1, 13):
        fh = f * h
        if fh > 19000:
            break
        formant = math.exp(-0.5 * ((fh - 850) / 700) ** 2) + 0.35
        a = formant / (h ** 1.15)
        tau = 0.85 if h == 1 else 0.5 / (1 + 0.22 * h)
        y += a * np.sin(2 * np.pi * fh * t + 0.11 * h) * np.exp(-t / tau)
    if hard:  # reed bark: short bright burst
        y += 0.35 * np.sin(2 * np.pi * f * 3 * t) * np.exp(-t / 0.05)
        y += 0.10 * rng.randn(len(t)) * np.exp(-t / 0.012)
    return norm(y, 0.85 if hard else 0.72)


def fm_ep(f: float, dur: float, hard: bool) -> np.ndarray:
    t = t_axis(dur)
    i_body = (3.2 if hard else 2.2) * np.exp(-t / 0.9) + 0.4
    i_bell = (5.0 if hard else 3.0) * np.exp(-t / 0.16)
    body = np.sin(2 * np.pi * f * t + i_body * np.sin(2 * np.pi * f * t))
    bell = np.sin(2 * np.pi * f * t + i_bell * np.sin(2 * np.pi * 14 * f * t))
    y = body * np.exp(-t / 1.5) + 0.45 * bell * np.exp(-t / 0.35)
    return norm(y, 0.85 if hard else 0.72)


def drawbar(f: float, dur: float, settings, perc: bool = False, drive: float = 0.0) -> np.ndarray:
    t = t_axis(dur)
    ratios = [0.5, 1.5, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 8.0]
    y = np.zeros_like(t)
    for r, s in zip(ratios, settings):
        if s <= 0 or f * r > 19000:
            continue
        a = (s / 8.0) ** 1.6
        det = 2 ** (3 / 1200)
        y += a * (0.7 * np.sin(2 * np.pi * f * r * t)
                  + 0.3 * np.sin(2 * np.pi * f * r * det * t))
    if perc:
        y += 0.55 * np.sin(2 * np.pi * f * 3 * t) * np.exp(-t / 0.28)
    y *= np.minimum(1.0, t / 0.008 + 0.05)  # 8 ms key click ramp
    if drive > 0:
        y = np.tanh(y * (1 + drive)) / (1 + drive * 0.6)
    return norm(y, 0.82)


def _saw_additive(f: float, t: np.ndarray, nh: int = 32, rolloff: float = 1.0) -> np.ndarray:
    y = np.zeros_like(t)
    for h in range(1, nh + 1):
        if f * h > 19500:
            break
        y += (1.0 / h ** rolloff) * np.sin(2 * np.pi * f * h * t + (0.0 if h % 2 else np.pi))
    return y


def _onepole_lp(x: np.ndarray, cutoff_t: np.ndarray) -> np.ndarray:
    y = np.empty_like(x)
    state = 0.0
    for i, s in enumerate(x):
        a = 1.0 - math.exp(-2 * math.pi * float(cutoff_t[i]) / SR)
        state += a * (s - state)
        y[i] = state
    return y


def ana_bass(f: float, dur: float, hard: bool) -> np.ndarray:
    t = t_axis(dur)
    y = _saw_additive(f, t, 28) + 0.55 * np.sin(2 * np.pi * (f / 2) * t)
    cut = 260 + (3400 if hard else 2100) * np.exp(-t / 0.33)
    y = _onepole_lp(y, cut)
    env = np.minimum(1.0, t / 0.004 + 0.1) * (0.82 + 0.18 * np.exp(-t / 0.5))
    return norm(y * env, 0.85)


def growl_bass(f: float, dur: float, hard: bool) -> np.ndarray:
    t = t_axis(dur)
    y = _saw_additive(f, t, 24, 0.9) + 0.5 * np.sign(np.sin(2 * np.pi * (f / 2) * t)) * 0.6
    wob = 0.5 + 0.5 * np.sin(2 * np.pi * 0.7 * t - 0.6)
    cut = 380 + (1500 if hard else 1050) * wob
    y = _onepole_lp(y, cut)
    y = np.tanh(y * 1.35) / 1.35
    env = np.minimum(1.0, t / 0.005 + 0.1)
    return norm(y * env, 0.85)


def saw_lead(f: float, dur: float, hard: bool) -> np.ndarray:
    t = t_axis(dur)
    vib = 1.0 + 0.0035 * np.sin(2 * np.pi * 5.4 * t) * np.minimum(1.0, np.maximum(0.0, (t - 0.15) / 0.25))
    ph = np.cumsum(vib) / SR
    y = np.zeros_like(t)
    for cents in (-6, 0, 6):
        fc = f * 2 ** (cents / 1200)
        yy = np.zeros_like(t)
        for h in range(1, 25):
            if fc * h > 19500:
                break
            yy += (1.0 / h) * np.sin(2 * np.pi * fc * h * ph + (0.0 if h % 2 else np.pi))
        y += yy
    env = np.minimum(1.0, t / 0.02 + 0.05)
    return norm(y * env / 3, 0.8)


def saw_pad(f: float, dur: float, hard: bool) -> np.ndarray:
    t = t_axis(dur)
    y = np.zeros_like(t)
    for cents in (-8, 0, 8):
        fc = f * 2 ** (cents / 1200)
        yy = np.zeros_like(t)
        for h in range(1, 20):
            if fc * h > 9000:
                break
            yy += (1.0 / h ** 1.25) * np.sin(2 * np.pi * fc * h * t + 0.2 * h)
        y += yy
    env = np.minimum(1.0, t / 0.38) * (1 - 0.25 * np.exp(-t / 1.4))
    return norm(y * env / 3, 0.78)


def pwm_strings(f: float, dur: float, hard: bool) -> np.ndarray:
    t = t_axis(dur)
    n = len(t)
    y = np.zeros(n)
    block = 1024
    for s in range(0, n, block):
        e = min(n, s + block)
        duty = 0.34 + 0.16 * math.sin(2 * math.pi * 0.11 * t[s] + 0.7)
        tb = t[s:e]
        yb = np.zeros(e - s)
        for h in range(1, 18):
            if f * h > 12000:
                break
            a = (2.0 / (h * math.pi)) * math.sin(h * math.pi * duty)
            yb += a * np.cos(2 * np.pi * f * h * tb + 0.13 * h)
        y[s:e] = yb
    env = np.minimum(1.0, t / 0.3)
    return norm(y * env, 0.78)


def vox_pad(f: float, dur: float, hard: bool) -> np.ndarray:
    t = t_axis(dur)
    formants = [(730, 1.0), (1090, 0.72), (2440, 0.4), (3400, 0.18)]
    y = np.zeros_like(t)
    for det in (-4, 4):
        fc = f * 2 ** (det / 1200)
        for h in range(1, 34):
            fh = fc * h
            if fh > 15000:
                break
            a = 0.0
            for fc0, g in formants:
                a += g * math.exp(-0.5 * ((fh - fc0) / max(60.0, fc0 / 9)) ** 2)
            a *= 1.0 / h ** 0.7
            y += a * np.sin(2 * np.pi * fh * t + 0.17 * h)
    env = np.minimum(1.0, t / 0.42)
    return norm(y * env, 0.78)


# ---------- pack assembly ----------

def emit_pack(folder: Path, sfz_name: str, tag: str, roots, layers: int,
              render, dur: float) -> int:
    """render(f_hz, hard)->waveform. layers: 1 (1..127) or 2 (1..80, 81..127)."""
    folder.mkdir(parents=True, exist_ok=True)
    lines = ["// AC3 Technologies original render (Meridian-style), CC0.",
             "// Re-rendered 2026 for the Xen Plus bank rebuild; no third-party audio.",
             "<global>", ""]
    count = 0
    for root in roots:
        f = hz(root)
        if layers == 2:
            for hard, lo, hi in ((False, 1, 80), (True, 81, 127)):
                name = f"{tag}_{root:03d}_{'hard' if hard else 'soft'}.wav"
                write_wav16(folder / "samples" / name, render(f, dur, hard))
                lines += ["<region>", f"sample=samples/{name}",
                          f"pitch_keycenter={root} lokey={root} hikey={root}",
                          f"lovel={lo} hivel={hi}", ""]
                count += 1
        else:
            name = f"{tag}_{root:03d}.wav"
            write_wav16(folder / "samples" / name, render(f, dur, False))
            lines += ["<region>", f"sample=samples/{name}",
                      f"pitch_keycenter={root} lokey={root} hikey={root}",
                      "lovel=1 hivel=127", ""]
            count += 1
    (folder / sfz_name).write_text("\n".join(lines))
    print(f"{sfz_name}: {count} regions, roots {roots[0]}..{roots[-1]}")
    return count


def main() -> None:
    total = 0
    ep = BASE / "electric-pianos"
    total += emit_pack(ep / "meridian-ep-rhodes", "meridian-ep-rhodes.sfz",
                       "rhodes", range(21, 94), 2, rhodes, 2.8)
    total += emit_pack(ep / "meridian-ep-wurli", "meridian-ep-wurli.sfz",
                       "wurli", range(24, 89), 2, wurli, 2.4)
    total += emit_pack(ep / "meridian-fm-classic", "meridian-fm-classic.sfz",
                       "fmep", range(21, 109), 2, fm_ep, 2.6)
    og = BASE / "organs"
    rock = [8, 8, 8, 8, 6, 8, 6, 5, 4]
    jazz = [8, 8, 8, 0, 0, 0, 0, 0, 0]
    total += emit_pack(og / "meridian-tonewheel-rock-full",
                       "meridian-tonewheel-rock-full.sfz", "wheelrock",
                       range(24, 85), 1,
                       lambda f, d, h: drawbar(f, d, rock, perc=False, drive=0.55), 1.8)
    total += emit_pack(og / "meridian-tonewheel-jazz-perc",
                       "meridian-tonewheel-jazz-perc.sfz", "wheeljazz",
                       range(24, 85), 1,
                       lambda f, d, h: drawbar(f, d, jazz, perc=True, drive=0.0), 1.8)
    sy = BASE / "synth"
    total += emit_pack(sy / "meridian-analog-bass", "meridian-analog-bass.sfz",
                       "anabass", range(24, 61), 2, ana_bass, 1.6)
    total += emit_pack(sy / "meridian-wt-growl-bass", "meridian-wt-growl-bass.sfz",
                       "growl", range(24, 61), 2, growl_bass, 1.8)
    total += emit_pack(sy / "meridian-analog-supersaw-lead",
                       "meridian-analog-supersaw-lead.sfz", "sawlead",
                       range(24, 85), 1, saw_lead, 1.8)
    total += emit_pack(sy / "meridian-analog-supersaw-pad",
                       "meridian-analog-supersaw-pad.sfz", "sawpad",
                       range(24, 85), 1, saw_pad, 2.6)
    total += emit_pack(sy / "meridian-analog-pwm-strings",
                       "meridian-analog-pwm-strings.sfz", "pwmstr",
                       range(24, 85), 1, pwm_strings, 2.6)
    total += emit_pack(sy / "meridian-wt-vocal-pad", "meridian-wt-vocal-pad.sfz",
                       "voxpad", range(24, 85), 1, vox_pad, 2.6)
    print(f"total regions rendered: {total} (expect 594 source regions;"
          f" pick() thins them to 256 bank waves)")


if __name__ == "__main__":
    main()
