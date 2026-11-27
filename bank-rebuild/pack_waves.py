#!/usr/bin/env python3
"""Pack a curated Pure Zen Core wave ROM.

Bank format (little-endian), version PZBN001:
  magic:       8 bytes "PZBN001\\0"
  sample_rate: u32   (44100)
  count:       u32
  channels:    u32   (1 = mono)
  reserved:    16 bytes zero
  then `count` index entries of 32 bytes:
    group:      u16
    root_key:   u8
    vel_lo:     u8
    vel_hi:     u8
    flags:      u8     (bit 0 = looped)
    reserved:   u16
    loop_start: u32    (frames)
    loop_end:   u32    (frames, exclusive)
    frames:     u32
    offset:     u64    (into the data section, in int16 units)
  then raw int16 mono PCM at 44.1 kHz.

Sources are restricted to the allow-list in zenology-study/SAMPLES.md:
  VSCO-2-CE (CC0), VCSL (CC0), Meta Steel Guitar (CC0),
  FreePats Upright Piano KW (CC0), Salamander Grand Piano (CC BY 3.0).
Iowa MIS is allowed but was not on disk for this pack.
v0.3 adds further VCSL / VSCO-2-CE instruments, fills Timpani,
and packs synthesised single-cycle / additive waves (original, AC3).

Conversion: fold to mono, resample to 44.1 kHz, 16-bit, trim, optional loop.
"""
from __future__ import annotations

import os
import re
import struct
import subprocess
import sys
import time
import hashlib
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor, as_completed
from pathlib import Path

import numpy as np

TARGET_SR = 44100
TRIM_DB = -56.0
FADE_MS = 30.0
HEAD_MS = 6.0
MAX_BANK_MB = 240.0  # stay under the validator's 256 MB warning

VSCO = Path("/home/hatch/workspace/xenology-rebuild/libs/meridian-samples/multi/VSCO-2-CE")
VCSL = Path("/home/hatch/workspace/xenology-rebuild/libs/meridian-samples/multi/VCSL")
UPRIGHT = Path("/home/hatch/workspace/xenology-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW")
SALAMANDER = Path("/home/hatch/workspace/xenology-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand")
GUITAR = Path("/home/hatch/workspace/xenology-rebuild/libs/santana/samples-candidates/meta-steel-guitar")

# Frozen group IDs — must match src/waves.h
WAVE_GROUPS = [
    (0,  "Upright"),
    (1,  "Grand"),
    (2,  "SteelGtr"),
    (3,  "EnsStr"),
    (4,  "Pizzicato"),
    (5,  "Cello"),
    (6,  "Violin"),
    (7,  "Flute"),
    (8,  "Clarinet"),
    (9,  "Oboe"),
    (10, "Bassoon"),
    (11, "Trumpet"),
    (12, "Horn"),
    (13, "Trombone"),
    (14, "Harp"),
    (15, "Marimba"),
    (16, "Organ"),
    (17, "ReedTenor"),
    (18, "Kalimba"),
    (19, "Tubes"),
    (20, "Glock"),
    (21, "BassDrum"),
    (22, "Snare"),
    (23, "Hat"),
    (24, "Tom"),
    (25, "Cymbal"),
    (26, "Conga"),
    (27, "Timpani"),
    (28, "Contrabass"),
    (29, "Piccolo"),
    # v0.3 — append-only. Existing 0–29 IDs stay frozen.
    (30, "Viola"),
    (31, "Tuba"),
    (32, "Vibes"),
    (33, "Xylo"),
    (34, "Harpsi"),
    (35, "FMPiano"),
    (36, "Recorder"),
    (37, "Ocarina"),
    (38, "Harmonica"),
    (39, "Saxello"),
    (40, "Balafon"),
    (41, "Chimes"),
    (42, "Glasses"),
    (43, "DanTranh"),
    (44, "RenOrgan"),
    (45, "MuteTpt"),
    (46, "Spiccato"),
    (47, "Clavi"),
    (48, "StrumStk"),
    (49, "Gong"),
    (50, "KitXtra"),
    (51, "ChoirAh"),
    (52, "ChoirOo"),
    (53, "ChoirMm"),
    (54, "TineEP"),
    (55, "BellAdd"),
    (56, "Drawbar"),
    (57, "SynBras"),
    (58, "VocalPad"),
    (59, "WindNs"),
]
GROUP_NAME = {i: n for i, n in WAVE_GROUPS}

NOTE_I = {"C": 0, "D": 2, "E": 4, "F": 5, "G": 7, "A": 9, "B": 11}
# last-note token, allowing C4v12 and F#6vH and A#3 and Cs4
NOTE_RE = re.compile(
    r"(?:^|[^A-Za-z])([A-Ga-g])([#bS♯♭s])?(-?1?[0-9])(?:$|[^0-9]|(?=v))"
)
VEL_NUM_RE = re.compile(r"(?:Vel|vl|_v|v)(\d{1,2})(?:_|$|\.)", re.I)
VEL_WORD_RE = re.compile(r"(?:^|_|-|(?<=[0-9]))(pp|p|mp|mf|f|ff|fff|vL|vH|soft|medium|loud|Low|High)(?:_|-|$|\.)", re.I)


def note_to_midi(letter: str, acc: str | None, octv: str) -> int:
    n = NOTE_I[letter.upper()]
    if acc in ("#", "s", "S", "♯"):
        n += 1
    elif acc in ("b", "♭"):
        n -= 1
    return (int(octv) + 1) * 12 + n


def parse_note(name: str) -> int | None:
    hits = list(NOTE_RE.finditer(name.replace("sharp", "#")))
    if not hits:
        # try Cs4 style already covered by s acc; try F#6
        return None
    # Prefer the last note-like token (usually the pitch)
    m = hits[-1]
    try:
        midi = note_to_midi(m.group(1), m.group(2), m.group(3))
    except Exception:
        return None
    if midi < 0 or midi > 127:
        return None
    return midi


def parse_vel(name: str, default: int = 64) -> int:
    # Salamander C4v12: 1-16 -> map to 1-127
    m = VEL_NUM_RE.search(name)
    if m:
        v = int(m.group(1))
        if 1 <= v <= 4:
            # 4-layer centres (VSCO / VCSL / Meta Vel01-04)
            return {1: 28, 2: 56, 3: 88, 4: 112}[v]
        if 5 <= v <= 16:
            # Salamander-style 16 layers
            return int(round((v - 0.5) * (127.0 / 16.0)))
        return max(1, min(127, v))
    m = VEL_WORD_RE.search(name)
    if m:
        w = m.group(1).lower()
        return {
            "pp": 16, "p": 32, "mp": 48, "mf": 72, "f": 96, "ff": 112, "fff": 124,
            "vl": 40, "vh": 100, "soft": 36, "medium": 72, "loud": 108,
            "low": 40, "high": 100,
        }.get(w, default)
    return default


def parse_rr(name: str) -> int:
    m = re.search(r"(?:rr|RR|_)(\d+)$", Path(name).stem)
    if not m:
        m = re.search(r"[Rr]{2}(\d+)", name)
    return int(m.group(1)) if m else 1


def parse_loop_hint(name: str) -> int | None:
    m = re.search(r"_lp(\d+)", name)
    return int(m.group(1)) if m else None


def load_mono_441(path: str) -> np.ndarray:
    """Return float64 mono at 44.1 kHz, -1..1. Uses a built-in WAV reader or ffmpeg."""
    p = Path(path)
    if p.suffix.lower() == ".wav":
        try:
            x, sr = read_wav_mono(path)
            if sr == TARGET_SR:
                return x
            return resample(x, sr, TARGET_SR)
        except Exception:
            pass
    # flac / ogg / aiff / fallback
    cmd = [
        "ffmpeg", "-v", "error", "-nostdin", "-i", path,
        "-f", "f32le", "-acodec", "pcm_f32le", "-ac", "1", "-ar", str(TARGET_SR),
        "pipe:1",
    ]
    r = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, check=False)
    if r.returncode != 0 or not r.stdout:
        raise RuntimeError(f"ffmpeg failed on {path}: {r.stderr[-200:]}")
    return np.frombuffer(r.stdout, dtype="<f4").astype(np.float64)


def read_wav_mono(path: str) -> tuple[np.ndarray, int]:
    with open(path, "rb") as f:
        hdr = f.read(12)
        if hdr[:4] != b"RIFF" or hdr[8:12] != b"WAVE":
            raise ValueError("not WAVE")
        fmt = None
        data = None
        while True:
            chunk = f.read(8)
            if len(chunk) < 8:
                break
            cid, sz = struct.unpack("<4sI", chunk)
            body = f.read(sz)
            if sz % 2 == 1:
                f.read(1)
            if cid == b"fmt ":
                fmt = body
            elif cid == b"data":
                data = body
                break
    if not fmt or data is None:
        raise ValueError("bad wav")
    audio_fmt, ch, sr, _br, _ba, bits = struct.unpack("<HHIIHH", fmt[:16])
    is_float = audio_fmt == 3
    if is_float and bits == 32:
        raw = np.frombuffer(data, dtype="<f4").astype(np.float64)
    elif bits == 24:
        b = np.frombuffer(data, dtype=np.uint8).reshape(-1, 3)
        v = (
            b[:, 0].astype(np.int32)
            | (b[:, 1].astype(np.int32) << 8)
            | (b[:, 2].astype(np.int32) << 16)
        )
        v = np.where(v >= 0x800000, v - 0x1000000, v)
        raw = v.astype(np.float64) / 8388608.0
    elif bits == 16:
        raw = np.frombuffer(data, dtype="<i2").astype(np.float64) / 32768.0
    elif bits == 32 and not is_float:
        raw = np.frombuffer(data, dtype="<i4").astype(np.float64) / 2147483648.0
    else:
        raise ValueError(f"unsupported {bits}-bit fmt {audio_fmt}")
    if ch > 1:
        frames = raw.reshape(-1, ch)
        raw = frames.mean(axis=1)
    return raw, int(sr)


def resample(x: np.ndarray, src_sr: int, dst_sr: int) -> np.ndarray:
    if src_sr == dst_sr or len(x) < 2:
        return x.astype(np.float64)
    new_len = max(2, int(round(len(x) * dst_sr / src_sr)))
    t_old = np.linspace(0.0, 1.0, len(x), endpoint=False)
    t_new = np.linspace(0.0, 1.0, new_len, endpoint=False)
    return np.interp(t_new, t_old, x).astype(np.float64)


def trim_fade(x: np.ndarray, sr: int, max_sec: float | None = None) -> np.ndarray:
    if len(x) == 0:
        return x
    peak = float(np.max(np.abs(x)))
    if peak < 1e-12:
        return x[: int(sr * 0.05)]
    thresh = peak * (10.0 ** (TRIM_DB / 20.0))
    absx = np.abs(x)
    head = int(sr * HEAD_MS / 1000.0)
    nz = np.where(absx > thresh)[0]
    if len(nz) == 0:
        return x[: max(head, int(sr * 0.1))]
    start = max(0, int(nz[0]) - head)
    end = int(nz[-1]) + 1
    fade = int(sr * FADE_MS / 1000.0)
    end = min(len(x), end + fade)
    y = x[start:end].copy()
    if max_sec is not None and len(y) > int(max_sec * sr):
        y = y[: int(max_sec * sr)]
    flen = min(fade, max(1, len(y) // 6), len(y))
    if flen > 1:
        y[-flen:] *= np.linspace(1.0, 0.0, flen)
    return y


def apply_loop(x: np.ndarray, sr: int, loop_start: int, loop_end: int, xf_ms: float = 25.0) -> tuple[np.ndarray, int, int]:
    """Crossfade so the approach to loop_end matches the approach to loop_start.

    Playback wraps from x[le-1] to x[ls]. The old target x[ls:ls+xf] made
    x[le-1] ≈ x[ls+xf-1], a near-random phase jump over a 25 ms fade.
    Fading into x[ls-xf:ls] makes x[le-1] ≈ x[ls-1], so the wrap is a
    one-sample step, the same size as a normal in-loop difference.
    """
    xf = int(sr * xf_ms / 1000.0)
    if loop_end <= loop_start + xf + 8 or loop_end > len(x) or loop_start < 0:
        return x, 0, 0
    # Need xf samples *before* loop_start.
    xf = min(xf, (loop_end - loop_start) // 3, loop_start)
    if xf < 4:
        return x[:loop_end], loop_start, loop_end
    y = x[:loop_end].copy()
    a = y[loop_end - xf : loop_end]
    b = y[loop_start - xf : loop_start]
    ramp = np.linspace(0.0, 1.0, xf)
    y[loop_end - xf : loop_end] = a * (1.0 - ramp) + b * ramp
    return y, loop_start, loop_end


def find_loop(x: np.ndarray, sr: int) -> tuple[int, int] | None:
    if len(x) < int(sr * 0.7):
        return None
    min_start = int(0.18 * sr)
    target_L = int(0.55 * sr)
    xf = int(0.025 * sr)
    best_err, best_ls, best_L = 1e9, 0, 0
    for d_ls in range(-int(0.06 * sr), int(0.10 * sr), 48):
        for d_L in range(-int(0.18 * sr), int(0.22 * sr), 96):
            ls = min_start + d_ls
            L = target_L + d_L
            le = ls + L
            if ls < int(0.10 * sr) or le + 4 > len(x) or L < int(0.28 * sr):
                continue
            n = min(xf, L // 4, ls)
            if n < 8:
                continue
            w1 = x[ls : ls + n]
            w2 = x[le - n : le]
            # normalize to ignore level drift
            e1 = np.sqrt(np.mean(w1 * w1)) + 1e-9
            e2 = np.sqrt(np.mean(w2 * w2)) + 1e-9
            err = float(np.mean((w1 / e1 - w2 / e2) ** 2))
            if err < best_err:
                best_err, best_ls, best_L = err, ls, L
    if best_L <= 0:
        return None
    return best_ls, best_ls + best_L


def to_pcm16(x: np.ndarray) -> np.ndarray:
    x = np.clip(x, -1.0, 1.0)
    # leave a little headroom
    return np.round(x * 32767.0 * 0.98).astype(np.int16)


# ---------- collection -------------------------------------------------------

class Job:
    __slots__ = ("group", "root", "vel_lo", "vel_hi", "path", "sustain", "max_sec", "loop_hint", "source", "whole_loop")

    def __init__(self, group, root, vel_lo, vel_hi, path, sustain=False, max_sec=3.5, loop_hint=None, source="", whole_loop=False):
        self.group = group
        self.root = root
        self.vel_lo = vel_lo
        self.vel_hi = vel_hi
        self.path = str(path)
        self.sustain = sustain
        self.max_sec = max_sec
        self.loop_hint = loop_hint
        self.source = source
        self.whole_loop = whole_loop


def list_audio(folder: Path, pattern: str = "*") -> list[Path]:
    if not folder.exists():
        return []
    out = []
    for ext in ("*.wav", "*.WAV", "*.flac", "*.FLAC", "*.ogg", "*.OGG", "*.aiff", "*.aif", "*.AIFF"):
        out.extend(folder.rglob(ext) if pattern == "*" else folder.glob(pattern + ext if False else ext))
    # unique, skip releases
    seen = set()
    clean = []
    for p in out:
        if p in seen:
            continue
        seen.add(p)
        n = p.name.lower()
        if n.startswith("rel") and "v" not in n[:4]:
            continue
        if "release" in n or "/rel/" in str(p).lower() or "_rel" in n:
            continue
        if "gliss" in n or "buzz" in n or "fall" in n:
            continue
        clean.append(p)
    return clean


def collect_from_dir(group: int, folder: Path, source: str, sustain: bool,
                     step: int = 3, max_vels: int = 2, only_rr1: bool = True,
                     max_sec: float = 3.0, name_filter=None, prefer_sub: str | None = None) -> list[Job]:
    files = list_audio(folder)
    if prefer_sub:
        preferred = [f for f in files if prefer_sub.lower() in str(f).lower()]
        if preferred:
            files = preferred
    items = []
    for p in files:
        if name_filter and not name_filter(p.name):
            continue
        midi = parse_note(p.name)
        if midi is None:
            continue
        vel = parse_vel(p.name)
        rr = parse_rr(p.name)
        lp = parse_loop_hint(p.name)
        items.append((midi, vel, rr, p, lp))
    if not items:
        return []
    # Prefer rr1 when present; otherwise keep the lowest RR for each (midi, vel).
    best = {}
    for it in items:
        k = (it[0], it[1])
        if k not in best or it[2] < best[k][2]:
            best[k] = it
    items = list(best.values())
    # pick vels per midi
    by_midi: dict[int, list] = defaultdict(list)
    for it in items:
        by_midi[it[0]].append(it)
    midis = sorted(by_midi)
    # thin by semitone step, keep ends
    keep_m = set()
    if midis:
        lo, hi = midis[0], midis[-1]
        for m in range(lo, hi + 1, step):
            # nearest available
            nearest = min(midis, key=lambda x: (abs(x - m), x))
            keep_m.add(nearest)
        keep_m.add(lo)
        keep_m.add(hi)
    jobs = []
    for m in sorted(keep_m):
        layers = by_midi[m]
        # unique by vel
        by_vel = {}
        for it in layers:
            by_vel.setdefault(it[1], it)
        vels = sorted(by_vel)
        if len(vels) > max_vels:
            # pick evenly including ends
            idx = np.linspace(0, len(vels) - 1, max_vels).round().astype(int)
            vels = [vels[i] for i in sorted(set(idx))]
        # assign vel ranges as midpoints
        for i, v in enumerate(vels):
            if len(vels) == 1:
                vlo, vhi = 1, 127
            elif i == 0:
                mid = (vels[i] + vels[i + 1]) // 2
                vlo, vhi = 1, mid
            elif i == len(vels) - 1:
                mid = (vels[i - 1] + vels[i]) // 2 + 1
                vlo, vhi = mid, 127
            else:
                vlo = (vels[i - 1] + vels[i]) // 2 + 1
                vhi = (vels[i] + vels[i + 1]) // 2
            it = by_vel[v]
            jobs.append(Job(group, m, vlo, vhi, it[3], sustain=sustain,
                            max_sec=max_sec, loop_hint=it[4], source=source))
    return jobs


def collect_unpitched(group: int, files: list[Path], source: str, roots: list[int],
                      max_sec: float = 2.0, max_n: int = 6) -> list[Job]:
    """Map a handful of one-shots onto given root keys (or sequential)."""
    files = files[:max_n]
    jobs = []
    for i, p in enumerate(files):
        root = roots[i] if i < len(roots) else (roots[-1] + i)
        vel = parse_vel(p.name, 80)
        jobs.append(Job(group, root, 1, 127, p, sustain=False, max_sec=max_sec, source=source))
    return jobs



def write_wav16(path: Path, x: np.ndarray, sr: int = TARGET_SR) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    x = np.clip(np.asarray(x, dtype=np.float64), -1.0, 1.0)
    pcm = (x * 32767.0).astype(np.int16)
    import wave as _wave
    with _wave.open(str(path), "w") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(sr)
        w.writeframes(pcm.tobytes())


def _period_n(freq: float, sr: int, dur: float) -> int:
    cycles = max(1, int(round(dur * freq)))
    return int(round(cycles * sr / freq))


def _normalize(y: np.ndarray, peak: float = 0.89) -> np.ndarray:
    m = np.max(np.abs(y)) if len(y) else 0.0
    if m < 1e-12:
        return y.astype(np.float64)
    return (y * (peak / m)).astype(np.float64)


def render_additive(freq: float, sr: int, dur: float, partials) -> np.ndarray:
    """Integer-cycle loop of sine partials. partials: (ratio, amp, [phase])."""
    n = _period_n(freq, sr, dur)
    t = np.arange(n, dtype=np.float64) / sr
    y = np.zeros(n, dtype=np.float64)
    for item in partials:
        ratio, amp = item[0], item[1]
        ph = item[2] if len(item) > 2 else 0.0
        f = freq * ratio
        if f >= sr * 0.49:
            continue
        y += amp * np.sin(2 * np.pi * f * t + ph)
    return _normalize(y)


def render_formant(freq: float, sr: int, dur: float, formants, n_harm: int = 48,
                   detune: float = 0.0) -> np.ndarray:
    """Additive voice/choir with resonant formants. Loops on an integer cycle."""
    n = _period_n(freq, sr, dur)
    t = np.arange(n, dtype=np.float64) / sr
    y = np.zeros(n, dtype=np.float64)
    for h in range(1, n_harm + 1):
        f = freq * h
        if f >= sr * 0.49:
            break
        amp = 0.0
        for Fc, Q, G in formants:
            # two-pole formant response
            bw = max(40.0, Fc / max(Q, 0.5))
            amp += G * np.exp(-0.5 * ((f - Fc) / bw) ** 2)
        amp *= 1.0 / (h ** 0.65)
        y += amp * np.sin(2 * np.pi * f * t + 0.15 * h)
        if detune > 0:
            f2 = f * (1.0 + detune)
            if f2 < sr * 0.49:
                y += amp * 0.55 * np.sin(2 * np.pi * f2 * t + 0.7 * h)
    return _normalize(y)


def render_noise_wind(sr: int, dur: float, centre: float, q: float = 4.0) -> np.ndarray:
    """Looped band-pass noise. Cross-faded so the seam is quiet."""
    n = int(sr * dur)
    rng = np.random.RandomState(int(centre) ^ 0xA5C3)
    x = rng.randn(n).astype(np.float64)
    # biquad band-pass, two passes
    w0 = 2 * np.pi * centre / sr
    alpha = np.sin(w0) / (2 * q)
    b0 = alpha
    b1 = 0.0
    b2 = -alpha
    a0 = 1 + alpha
    a1 = -2 * np.cos(w0)
    a2 = 1 - alpha
    b0, b1, b2, a1, a2 = b0 / a0, b1 / a0, b2 / a0, a1 / a0, a2 / a0
    def bq(sig):
        y = np.zeros_like(sig)
        z1 = z2 = 0.0
        for i, s in enumerate(np.r_[sig, sig[: int(0.05 * sr)]]):  # run-in
            v = s - a1 * z1 - a2 * z2
            o = b0 * v + b1 * z1 + b2 * z2
            z2, z1 = z1, v
            if i >= 0 and i < len(y):
                pass
            if i < len(sig):
                y[i] = o
            elif i - len(sig) < len(y):
                # overwrite start with wrapped run-in? skip, we'll xf below
                pass
        return y
    y = bq(bq(x))
    xf = int(0.08 * sr)
    if xf * 2 < n:
        fade = np.linspace(0, 1, xf)
        y[:xf] = y[:xf] * fade + y[-xf:] * (1 - fade)
        y[-xf:] = y[:xf]
    return _normalize(y)


SYNTH_DIR = Path("/home/hatch/workspace/xenology-rebuild/work/synth")
SYNTH_SRC = "Synthesised (AC3 Technologies, original)"


def collect_synth() -> list:
    """Original additive / formant / noise waves for choir, EP, bells, organ, brass."""
    jobs = []
    SYNTH_DIR.mkdir(parents=True, exist_ok=True)
    roots = [36, 48, 60, 72, 84]  # C2–C6
    midi_hz = lambda m: 440.0 * (2.0 ** ((m - 69) / 12.0))

    # Choir formants (Ah, Oo, Mm) — longer loops for a living ensemble feel
    specs = {
        51: ("ChoirAh", [(700, 8, 1.0), (1220, 10, 0.85), (2600, 12, 0.55), (3200, 10, 0.28)], 0.0035),
        52: ("ChoirOo", [(300, 10, 1.0), (870, 9, 0.7), (2240, 11, 0.35), (2800, 8, 0.18)], 0.003),
        53: ("ChoirMm", [(250, 9, 1.0), (1100, 8, 0.45), (2100, 10, 0.22), (2900, 8, 0.1)], 0.0025),
    }
    for gid, (name, formants, det) in specs.items():
        for m in roots:
            y = render_formant(midi_hz(m), TARGET_SR, 1.25, formants, n_harm=40, detune=det)
            # a second quieter voice a few cents away, already in detune
            path = SYNTH_DIR / f"{name}_{m}.wav"
            write_wav16(path, y)
            jobs.append(Job(gid, m, 1, 127, path, sustain=True, max_sec=1.6, source=SYNTH_SRC, whole_loop=True))

    # Tine EP — Rhodes-like inharmonic partials.
    # The 5.2 partial pulls apparent pitch (YIN / autocorr) ~25 cents sharp
    # of the fundamental. Generate 25 cents low so perceived pitch matches
    # the claimed root. Do not "correct" Grand stretch the same way.
    tine = [(1.0, 1.0), (2.0, 0.45), (3.0, 0.12), (4.0, 0.08),
            (5.2, 0.22), (6.8, 0.08), (8.0, 0.04), (10.5, 0.07), (13.4, 0.03)]
    tine_shift = 2.0 ** (-25.0 / 1200.0)
    for m in roots:
        y = render_additive(midi_hz(m) * tine_shift, TARGET_SR, 1.1, tine)
        path = SYNTH_DIR / f"TineEP_{m}.wav"
        write_wav16(path, y)
        jobs.append(Job(54, m, 1, 127, path, sustain=True, max_sec=1.4, source=SYNTH_SRC, whole_loop=True))

    # Bell additive — classic inharmonic series
    bell = [(1.0, 1.0), (2.76, 0.55), (5.40, 0.35), (8.93, 0.22),
            (11.3, 0.12), (14.1, 0.08), (19.6, 0.04)]
    for m in [48, 60, 72, 84, 96]:
        y = render_additive(midi_hz(m), TARGET_SR, 1.2, bell)
        path = SYNTH_DIR / f"BellAdd_{m}.wav"
        write_wav16(path, y)
        jobs.append(Job(55, m, 1, 127, path, sustain=True, max_sec=1.5, source=SYNTH_SRC, whole_loop=True))

    # Hammond-style drawbar: 16' 5 1/3' 8' 4' 2 2/3' 2' 1 3/5' 1 1/3' 1'
    # harmonic numbers 1, 3, 2, 4, 6, 8, 10, 12, 16 relative to 8' — we take 16' as fund.
    draw = [(1, 0.85), (2, 0.55), (3, 0.7), (4, 0.5), (5, 0.22),
            (6, 0.45), (8, 0.4), (10, 0.18), (12, 0.25), (16, 0.2)]
    for m in roots:
        y = render_additive(midi_hz(m), TARGET_SR, 1.0, draw)
        path = SYNTH_DIR / f"Drawbar_{m}.wav"
        write_wav16(path, y)
        jobs.append(Job(56, m, 1, 127, path, sustain=True, max_sec=1.3, source=SYNTH_SRC, whole_loop=True))

    # Synth brass — bright odd/even mix with a slight buzz
    brass = [(1, 1.0), (2, 0.55), (3, 0.7), (4, 0.28), (5, 0.45),
             (6, 0.16), (7, 0.28), (8, 0.1), (9, 0.16), (10, 0.07),
             (11, 0.1), (13, 0.06), (15, 0.04)]
    for m in roots:
        y = render_additive(midi_hz(m), TARGET_SR, 1.0, brass)
        path = SYNTH_DIR / f"SynBras_{m}.wav"
        write_wav16(path, y)
        jobs.append(Job(57, m, 1, 127, path, sustain=True, max_sec=1.3, source=SYNTH_SRC, whole_loop=True))

    # Vocal pad — slower Ah with more detune and a quiet Oo layer
    pad_f = [(650, 7, 1.0), (1180, 9, 0.75), (2480, 11, 0.45), (3400, 9, 0.2)]
    for m in roots:
        y = render_formant(midi_hz(m), TARGET_SR, 1.4, pad_f, n_harm=36, detune=0.006)
        path = SYNTH_DIR / f"VocalPad_{m}.wav"
        write_wav16(path, y)
        jobs.append(Job(58, m, 1, 127, path, sustain=True, max_sec=1.7, source=SYNTH_SRC, whole_loop=True))

    # Wind noise — band-pass noise at a few centres, mapped to C2–C5
    centres = [(36, 400), (48, 800), (60, 1400), (72, 2400), (84, 4000)]
    for m, c in centres:
        y = render_noise_wind(TARGET_SR, 1.6, c, q=3.2)
        path = SYNTH_DIR / f"WindNs_{m}.wav"
        write_wav16(path, y)
        jobs.append(Job(59, m, 1, 127, path, sustain=True, max_sec=1.8, source=SYNTH_SRC, whole_loop=True))

    return jobs


def collect_all() -> list[Job]:
    jobs: list[Job] = []

    # 0 Upright KW — almost the whole compact set (2 vel, many keys)
    jobs += collect_from_dir(0, UPRIGHT / "samples", "FreePats Upright Piano KW (CC0)",
                             sustain=False, step=1, max_vels=2, max_sec=4.5)

    # 1 Salamander — every minor third is already how it's sampled; take 4 of 16 vels
    jobs += collect_from_dir(1, SALAMANDER / "samples", "Salamander Grand Piano (CC BY 3.0, Alexander Holm)",
                             sustain=False, step=1, max_vels=4, max_sec=5.0,
                             name_filter=lambda n: not n.lower().startswith("rel"))

    # 2 Meta Steel Guitar — every other note, vel 1 and 3
    if GUITAR.exists():
        gfiles = list(GUITAR.glob("INSGuitarSteel_*.wav"))
        items = []
        for p in gfiles:
            midi = parse_note(p.name)
            if midi is None:
                continue
            vm = re.search(r"_Vel(\d+)_", p.name)
            layer = int(vm.group(1)) if vm else 2
            if layer == 2:
                continue  # keep Vel01 (soft) and Vel03 (hard)
            items.append((midi, 40 if layer == 1 else 100, 1, p, None))
        by_m = defaultdict(list)
        for it in items:
            by_m[it[0]].append(it)
        midis = sorted(by_m)
        for i, m in enumerate(midis):
            if i % 2 != 0 and m != midis[0] and m != midis[-1]:
                continue
            for it in by_m[m]:
                vlo, vhi = (1, 72) if it[1] < 70 else (73, 127)
                jobs.append(Job(2, m, vlo, vhi, it[3], sustain=False, max_sec=2.4,
                                source="Meta Steel Guitar (CC0, Meta Open Sound)"))

    # 3 Ensemble strings — violin + viola + cello section sustains, mixed into one group
    #    (we'll take violin section as the body; a few cello lows)
    jobs += collect_from_dir(3, VSCO / "Strings/Violin Section/susVib", "VSCO-2-CE (CC0)",
                             sustain=True, step=3, max_vels=2, max_sec=1.8)
    jobs += collect_from_dir(3, VSCO / "Strings/Viola Section/susvib", "VSCO-2-CE (CC0)",
                             sustain=True, step=5, max_vels=1, max_sec=1.8)
    jobs += collect_from_dir(3, VSCO / "Strings/Cello Section/susvib", "VSCO-2-CE (CC0)",
                             sustain=True, step=5, max_vels=1, max_sec=1.8)

    # 4 Pizzicato
    jobs += collect_from_dir(4, VSCO / "Strings/Violin Section/Pizz", "VSCO-2-CE (CC0)",
                             sustain=False, step=3, max_vels=2, max_sec=2.0)
    jobs += collect_from_dir(4, VSCO / "Strings/Cello Section/pizzT", "VSCO-2-CE (CC0)",
                             sustain=False, step=5, max_vels=1, max_sec=2.0)

    # 5 Cello section sus
    jobs += collect_from_dir(5, VSCO / "Strings/Cello Section/susvib", "VSCO-2-CE (CC0)",
                             sustain=True, step=3, max_vels=2, max_sec=1.8)

    # 6 Solo violin
    jobs += collect_from_dir(6, VSCO / "Strings/Solo Violin/Arco Vib", "VSCO-2-CE (CC0)",
                             sustain=True, step=3, max_vels=2, max_sec=1.8)

    # 7 Flute sus (non-vib preferred)
    fl = VSCO / "Woodwinds/Flute/susNV"
    if not fl.exists():
        fl = VSCO / "Woodwinds/Flute/susvib"
    jobs += collect_from_dir(7, fl, "VSCO-2-CE (CC0)",
                             sustain=True, step=3, max_vels=2, max_sec=1.8)

    # 8 Clarinet
    jobs += collect_from_dir(8, VSCO / "Woodwinds/Clarinet/susLong", "VSCO-2-CE (CC0)",
                             sustain=True, step=3, max_vels=2, max_sec=1.8)

    # 9 Oboe
    jobs += collect_from_dir(9, VSCO / "Woodwinds/Oboe/Sus", "VSCO-2-CE (CC0)",
                             sustain=True, step=3, max_vels=2, max_sec=1.8)

    # 10 Bassoon
    jobs += collect_from_dir(10, VSCO / "Woodwinds/Bassoon/sus", "VSCO-2-CE (CC0)",
                              sustain=True, step=3, max_vels=2, max_sec=1.8)

    # 11 Trumpet
    jobs += collect_from_dir(11, VSCO / "Brass/Trumpet/sus", "VSCO-2-CE (CC0)",
                              sustain=True, step=3, max_vels=2, max_sec=1.8)

    # 12 Horn
    jobs += collect_from_dir(12, VSCO / "Brass/F Horn/sus", "VSCO-2-CE (CC0)",
                              sustain=True, step=3, max_vels=2, max_sec=1.8)

    # 13 Trombone
    jobs += collect_from_dir(13, VSCO / "Brass/Tenor Trombone/sus", "VSCO-2-CE (CC0)",
                              sustain=True, step=3, max_vels=2, max_sec=1.8)

    # 14 Concert harp (VCSL)
    jobs += collect_from_dir(14, VCSL / "Chordophones/Composite Chordophones/Concert Harp",
                              "VCSL (CC0, Versilian Studios)",
                              sustain=False, step=2, max_vels=2, max_sec=3.0)
    if not any(j.group == 14 for j in jobs):
        jobs += collect_from_dir(14, VSCO / "Strings/Harp", "VSCO-2-CE (CC0)",
                                  sustain=False, step=2, max_vels=2, max_sec=3.0)

    # 15 Marimba
    jobs += collect_from_dir(15, VSCO / "Percussion/Marimba", "VSCO-2-CE (CC0)",
                              sustain=False, step=2, max_vels=2, max_sec=3.0)
    xy = VCSL / "Idiophones/Struck Idiophones/Xylophone"
    if not any(j.group == 15 for j in jobs):
        jobs += collect_from_dir(15, xy, "VCSL (CC0, Versilian Studios)",
                                  sustain=False, step=2, max_vels=2, max_sec=2.5)

    # 16 Pipe organ — Loud only, sparse, looped (these WAVs are long)
    jobs += collect_from_dir(16, VCSL / "Aerophones/Edge-blown Aerophones/Pipe Organ/Loud",
                              "VCSL (CC0, Versilian Studios)",
                              sustain=True, step=5, max_vels=1, max_sec=1.6)

    # 17 Tenor sax, non-vibrato
    jobs += collect_from_dir(17, VCSL / "Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato",
                              "VCSL (CC0, Versilian Studios)",
                              sustain=True, step=3, max_vels=2, max_sec=1.8)

    # 18 Kalimba Tanzania
    jobs += collect_from_dir(18, VCSL / "Idiophones/Plucked Idiophones/Kalimba, Tanzania",
                              "VCSL (CC0, Versilian Studios)",
                              sustain=False, step=1, max_vels=2, max_sec=2.5)

    # 19 Tubular bells
    for cand in [
        VCSL / "Idiophones/Struck Idiophones/Tubular Bells 3 - Legacy",
        VSCO / "Percussion",
    ]:
        got = collect_from_dir(19, cand, "VCSL / VSCO-2-CE (CC0)",
                               sustain=False, step=2, max_vels=1, max_sec=4.0,
                               name_filter=lambda n: "tub" in n.lower() or "bell" in n.lower() or True if "Tubular" in str(cand) else ("tub" in n.lower() or "bell" in n.lower()))
        if got:
            jobs += got
            break

    # 20 Glock
    jobs += collect_from_dir(20, VSCO / "Percussion/Glock", "VSCO-2-CE (CC0)",
                              sustain=False, step=1, max_vels=2, max_sec=3.0)
    if not any(j.group == 20 for j in jobs):
        jobs += collect_from_dir(20, VCSL / "Idiophones/Struck Idiophones/Glockenspiel",
                                  "VCSL (CC0, Versilian Studios)",
                                  sustain=False, step=2, max_vels=1, max_sec=3.0)

    # Percussion one-shots, mapped near typical GM-ish roots so a tone can split them.
    def first_files(folder: Path, n=4, pred=None):
        fs = list_audio(folder)
        if pred:
            fs = [f for f in fs if pred(f.name)]
        # prefer rr1, mid vel
        fs = [f for f in fs if parse_rr(f.name) == 1] or fs
        fs = sorted(fs, key=lambda p: (parse_vel(p.name), p.name))
        # pick a mid and a loud if many
        if len(fs) > n:
            idx = np.linspace(0, len(fs) - 1, n).round().astype(int)
            fs = [fs[i] for i in sorted(set(idx))]
        return fs

    jobs += collect_unpitched(21, first_files(VCSL / "Membranophones/Struck Membranophones/Bass Drum 1", 4),
                              "VCSL (CC0, Versilian Studios)", roots=[36, 35, 34], max_sec=2.0)
    jobs += collect_unpitched(22, first_files(VCSL / "Membranophones/Struck Membranophones/Snare Drum, Modern 3", 4),
                              "VCSL (CC0, Versilian Studios)", roots=[38, 40], max_sec=1.5)
    jobs += collect_unpitched(23, first_files(VCSL / "Idiophones/Struck Idiophones/Hi-Hat Cymbal", 6),
                              "VCSL (CC0, Versilian Studios)", roots=[42, 44, 46], max_sec=1.5)
    jobs += collect_unpitched(24, first_files(VCSL / "Membranophones/Struck Membranophones/Tom 1", 4),
                              "VCSL (CC0, Versilian Studios)", roots=[45, 47, 48, 50], max_sec=1.8)
    jobs += collect_unpitched(25, first_files(VCSL / "Idiophones/Struck Idiophones/Suspended Cymbal 1", 3),
                              "VCSL (CC0, Versilian Studios)", roots=[49, 51, 57], max_sec=3.5)
    jobs += collect_unpitched(26, first_files(VCSL / "Membranophones/Struck Membranophones/Conga", 4),
                              "VCSL (CC0, Versilian Studios)", roots=[62, 63, 64], max_sec=1.5)
    # 27 Timpani — source filenames are Timpani1..5 without MIDI notes.
    # Map each drum onto a typical timpani pitch (C2, F2, A2, D3, F3).
    timp_dir = VSCO / "Percussion/Timpani"
    timp_roots = [("Timpani1", 36), ("Timpani2", 41), ("Timpani3", 45),
                  ("Timpani4", 50), ("Timpani5", 53)]
    for label, root in timp_roots:
        fs = first_files(timp_dir, 8, pred=lambda n, lb=label: n.startswith(lb + "_Hit") or n.startswith(lb + "_"))
        # prefer the loudest velocity
        if fs:
            fs = sorted(fs, key=lambda p: parse_vel(p.name, 0), reverse=True)
            jobs += collect_unpitched(27, fs[:1], "VSCO-2-CE (CC0)", roots=[root], max_sec=2.8)

    # 28 Contrabass
    jobs += collect_from_dir(28, VSCO / "Strings/Solo Contrabass/SusNV", "VSCO-2-CE (CC0)",
                              sustain=True, step=3, max_vels=2, max_sec=1.8)

    # 29 Piccolo
    jobs += collect_from_dir(29, VSCO / "Woodwinds/Piccolo/Sus", "VSCO-2-CE (CC0)",
                              sustain=True, step=3, max_vels=2, max_sec=1.8)


    # ----- v0.3 new groups (append-only IDs 30+) -----
    VCSL_SRC = "VCSL (CC0, Versilian Studios)"
    VSCO_SRC = "VSCO-2-CE (CC0)"

    # 30 Viola section sustains
    jobs += collect_from_dir(30, VSCO / "Strings/Viola Section/susvib", VSCO_SRC,
                              sustain=True, step=3, max_vels=2, max_sec=1.8)

    # 31 Tuba
    jobs += collect_from_dir(31, VSCO / "Brass/Tuba/sus", VSCO_SRC,
                              sustain=True, step=3, max_vels=2, max_sec=1.8)

    # 32 Vibraphone (soft mallets)
    jobs += collect_from_dir(32, VCSL / "Idiophones/Struck Idiophones/Vibraphone/Soft Mallets",
                              VCSL_SRC, sustain=False, step=3, max_vels=2, max_sec=2.4)

    # 33 Xylophone (VSCO compact set)
    jobs += collect_from_dir(33, VSCO / "Percussion/Xylo", VSCO_SRC,
                              sustain=False, step=1, max_vels=1, max_sec=2.0)
    if not any(j.group == 33 for j in jobs):
        jobs += collect_from_dir(33, VCSL / "Idiophones/Struck Idiophones/Xylophone",
                                  VCSL_SRC, sustain=False, step=3, max_vels=1, max_sec=2.0)

    # 34 Harpsichord (Flemish, high manual, no releases)
    jobs += collect_from_dir(34, VCSL / "Chordophones/Zithers/Harpsichord, Flemish/Sustains",
                              VCSL_SRC, sustain=False, step=3, max_vels=1, max_sec=2.0,
                              prefer_sub="High")

    # 35 TX81Z FM Piano
    jobs += collect_from_dir(35, VCSL / "Electrophones/TX81Z/FM Piano",
                              VCSL_SRC, sustain=True, step=1, max_vels=2, max_sec=2.2)

    # 36 Baroque alto recorder
    jobs += collect_from_dir(36, VCSL / "Aerophones/Edge-blown Aerophones/Baroque Alto Recorder/Sustain",
                              VCSL_SRC, sustain=True, step=2, max_vels=1, max_sec=1.8)

    # 37 Ocarina (sustains, not releases or vib)
    jobs += collect_from_dir(37, VCSL / "Aerophones/Edge-blown Aerophones/Ocarina, Typical/Sustains/Sus",
                              VCSL_SRC, sustain=True, step=2, max_vels=1, max_sec=1.8)

    # 38 Harmonica C, normal sustains
    jobs += collect_from_dir(38, VCSL / "Aerophones/Free Aerophones/Harmonica-Hohner-Special20-C/Sustains/Normal",
                              VCSL_SRC, sustain=True, step=1, max_vels=1, max_sec=1.8)

    # 39 Saxello
    jobs += collect_from_dir(39, VCSL / "Aerophones/Reed Aerophones/Saxello/Non-Vibrato",
                              VCSL_SRC, sustain=True, step=3, max_vels=2, max_sec=1.8)

    # 40 Balafon
    jobs += collect_from_dir(40, VCSL / "Idiophones/Struck Idiophones/Balafon/Traditional Mallet",
                              VCSL_SRC, sustain=False, step=2, max_vels=2, max_sec=2.0)

    # 41 Hand chimes
    jobs += collect_from_dir(41, VCSL / "Idiophones/Struck Idiophones/Hand Chimes",
                              VCSL_SRC, sustain=False, step=2, max_vels=1, max_sec=2.6)

    # 42 Wine glasses (slow friction sustains)
    jobs += collect_from_dir(42, VCSL / "Idiophones/Friction Idiophones/Wine Glasses/Sustains/Slow",
                              VCSL_SRC, sustain=True, step=1, max_vels=1, max_sec=2.4)

    # 43 Đàn tranh
    jobs += collect_from_dir(43, VCSL / "Chordophones/Zithers/Dan Tranh/Normal",
                              VCSL_SRC, sustain=False, step=3, max_vels=2, max_sec=2.0)

    # 44 Renaissance organ, full stop
    jobs += collect_from_dir(44, VCSL / "Aerophones/Edge-blown Aerophones/Renaissance Organ/Full",
                              VCSL_SRC, sustain=True, step=3, max_vels=1, max_sec=1.8)

    # 45 Harmon-muted trumpet
    jobs += collect_from_dir(45, VSCO / "Brass/Trumpet/harmonM-sus", VSCO_SRC,
                              sustain=True, step=3, max_vels=2, max_sec=1.8)

    # 46 Violin-section spiccato (short, for arps)
    jobs += collect_from_dir(46, VSCO / "Strings/Violin Section/Spic", VSCO_SRC,
                              sustain=False, step=3, max_vels=2, max_sec=1.2)

    # 47 TX81Z Clavisynth
    jobs += collect_from_dir(47, VCSL / "Electrophones/TX81Z/Clavisynth",
                              VCSL_SRC, sustain=True, step=1, max_vels=2, max_sec=2.0)

    # 48 Strumstick
    jobs += collect_from_dir(48, VCSL / "Chordophones/Composite Chordophones/Strumstick/Finger",
                              VCSL_SRC, sustain=False, step=3, max_vels=2, max_sec=2.0)

    # 49 Gong (unpitched, a few dynamics)
    gong_files = first_files(VCSL / "Idiophones/Struck Idiophones/Gong 1", 3,
                             pred=lambda n: "scrape" not in n.lower())
    jobs += collect_unpitched(49, gong_files, VCSL_SRC, roots=[36, 43, 48], max_sec=3.2)

    # 50 Extra kit: bongos, cajon, cowbell, woodblock, agogo — one-shots on distinct roots
    jobs += collect_unpitched(50, first_files(VCSL / "Membranophones/Struck Membranophones/Bongos", 2),
                              VCSL_SRC, roots=[60, 62], max_sec=1.4)
    jobs += collect_unpitched(50, first_files(VCSL / "Idiophones/Struck Idiophones/Cajon", 2),
                              VCSL_SRC, roots=[48, 50], max_sec=1.4)
    jobs += collect_unpitched(50, first_files(VCSL / "Idiophones/Struck Idiophones/Cowbells", 2),
                              VCSL_SRC, roots=[72, 74], max_sec=1.2)
    jobs += collect_unpitched(50, first_files(VCSL / "Idiophones/Struck Idiophones/Woodblock", 2),
                              VCSL_SRC, roots=[76, 77], max_sec=1.0)
    agogo = VCSL / "Idiophones/Struck Idiophones/Agogo Bells"
    if agogo.is_dir():
        jobs += collect_unpitched(50, first_files(agogo, 2), VCSL_SRC, roots=[79, 81], max_sec=1.4)

    # 51–59 synthesised waves
    jobs += collect_synth()

    # Dedup (same group, root, vel_lo)
    seen = set()
    uniq = []
    for j in jobs:
        key = (j.group, j.root, j.vel_lo, j.path)
        if key in seen:
            continue
        if not Path(j.path).is_file():
            continue
        seen.add(key)
        uniq.append(j)
    return uniq


def process_one(job_t: tuple) -> dict:
    group, root, vel_lo, vel_hi, path, sustain, max_sec, loop_hint, source, whole_loop = job_t
    x = load_mono_441(path)
    loop_s, loop_e = 0, 0
    flags = 0
    if whole_loop and len(x) >= 64:
        # Integer-period synthesised cycle. loop_start cannot be 0: apply_loop
        # needs a preamble so the wrap is a one-sample step. Detuned choir
        # layers are not exact integer cycles, so the fade is required.
        xf = min(int(0.025 * TARGET_SR), len(x) // 8)
        xf = max(xf, 16)
        loop_s, loop_e = xf, int(len(x))
        x, loop_s, loop_e = apply_loop(x, TARGET_SR, loop_s, loop_e)
        flags = 1 if loop_e > loop_s + 8 else 0
    elif sustain:
        x = trim_fade(x, TARGET_SR, max_sec=max(max_sec + 0.8, 2.2))
        found = find_loop(x, TARGET_SR)
        if found:
            x, loop_s, loop_e = apply_loop(x, TARGET_SR, found[0], found[1])
            flags = 1
        else:
            # force a mid-body loop so sustains can hold
            ls = min(int(0.22 * TARGET_SR), len(x) // 4)
            le = min(len(x) - 4, ls + int(0.55 * TARGET_SR))
            if le > ls + 64:
                x, loop_s, loop_e = apply_loop(x, TARGET_SR, ls, le)
                flags = 1
            x = trim_fade(x, TARGET_SR, max_sec=max_sec)
    else:
        x = trim_fade(x, TARGET_SR, max_sec=max_sec)
        if loop_hint and 8 < loop_hint < len(x) - 64:
            # hint is in original sample frames; we already resampled to 44.1 so
            # only trust it if it looks like a 44.1 index (Upright _lp2500 is).
            ls = int(loop_hint)
            if ls < len(x) * 0.7:
                le = len(x) - int(0.02 * TARGET_SR)
                if le > ls + 128:
                    x, loop_s, loop_e = apply_loop(x, TARGET_SR, ls, le)
                    flags = 1
    # v0.3: lift very quiet new groups (timpani + IDs 30+) so factory
    # programs stay audible. Never touch groups 0–26, 28, 29 (v0.1/v0.2).
    peak = float(np.max(np.abs(x))) if len(x) else 0.0
    if (group == 27 or group >= 30) and 1e-6 < peak < 0.15:
        x = x * (0.35 / peak)
        peak = 0.35
    pcm = to_pcm16(x)
    return {
        "group": group, "root": root, "vel_lo": vel_lo, "vel_hi": vel_hi,
        "flags": flags, "loop_start": loop_s, "loop_end": loop_e,
        "frames": int(len(pcm)), "pcm": pcm, "path": path, "source": source,
        "peak": peak,
    }


def job_tuple(j: Job) -> tuple:
    return (j.group, j.root, j.vel_lo, j.vel_hi, j.path, j.sustain, j.max_sec, j.loop_hint, j.source, j.whole_loop)


def write_waves_header(dest: Path, counts: dict[int, int]):
    lines = [
        "#pragma once",
        "// Generated by tools/pack_waves.py — wave group IDs for Pure Zen.",
        "// If the product is renamed, leave these identifiers; they are internal.",
        "namespace purezen {",
        "inline constexpr int kNumWaveGroups = %d;" % len(WAVE_GROUPS),
        "inline constexpr const char* kWaveGroupNames[] = {",
    ]
    for i, n in WAVE_GROUPS:
        lines.append('    "%s", // %d  (%d samples)' % (n, i, counts.get(i, 0)))
    lines += [
        "};",
        "} // namespace purezen",
        "",
    ]
    dest.write_text("\n".join(lines))


def write_manifest(dest: Path, results: list[dict], bank_path: Path, bank_bytes: int):
    by_g = defaultdict(list)
    for r in results:
        by_g[r["group"]].append(r)
    lines = [
        "# Pure Zen Core wave ROM — MANIFEST",
        "",
        "Packed bank: `bank.bin` (PZBN001, 16-bit mono 44.1 kHz, mmap-shared).",
        "Size: **%.2f MB** (%d bytes), %d waves, %d groups."
        % (bank_bytes / 1024 / 1024, bank_bytes, len(results), len(by_g)),
        "",
        "Every source file is listed with its licence. See also `ATTRIBUTION.md` and `LICENSE`.",
        "",
        "| Group | Our name | Waves | Looped | Source / licence |",
        "|---|---|---|---|---|",
    ]
    for i, n in WAVE_GROUPS:
        rs = by_g.get(i, [])
        if not rs:
            continue
        srcs = sorted(set(r["source"] for r in rs))
        looped = sum(1 for r in rs if r["flags"] & 1)
        lines.append("| %d | %s | %d | %d | %s |" % (i, n, len(rs), looped, "; ".join(srcs)))
    lines += ["", "## File list", "", "| Group | Root | Vel | Frames | Loop | Source file |", "|---|---|---|---|---|---|"]
    for r in results:
        loop = "%d-%d" % (r["loop_start"], r["loop_end"]) if r["flags"] & 1 else "—"
        lines.append("| %s | %d | %d–%d | %d | %s | `%s` |" % (
            GROUP_NAME[r["group"]], r["root"], r["vel_lo"], r["vel_hi"], r["frames"],
            loop, r["path"]))
    dest.write_text("\n".join(lines))


def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def main() -> int:
    dest = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(
        "/workspace/purezen-mpc/plugins/PureZen/Content/waves/bank.bin"
    )
    dest.parent.mkdir(parents=True, exist_ok=True)
    jobs = collect_all()
    print("collected %d candidate waves across %d groups" % (
        len(jobs), len(set(j.group for j in jobs))), flush=True)
    by_g = defaultdict(int)
    for j in jobs:
        by_g[j.group] += 1
    for i, n in WAVE_GROUPS:
        if by_g[i]:
            print("  %2d %-12s %d" % (i, n, by_g[i]), flush=True)
    if not jobs:
        print("ERROR: no waves collected", file=sys.stderr)
        return 1

    t0 = time.time()
    results = []
    failed = []
    with ProcessPoolExecutor(max_workers=min(8, os.cpu_count() or 4)) as ex:
        futs = {ex.submit(process_one, job_tuple(j)): j for j in jobs}
        done = 0
        for fut in as_completed(futs):
            done += 1
            try:
                results.append(fut.result())
            except Exception as e:
                failed.append((futs[fut].path, str(e)))
            if done % 25 == 0 or done == len(jobs):
                print("  %d/%d converted (%d failed)" % (done, len(jobs), len(failed)), flush=True)
    if failed:
        print("FAILED %d, e.g." % len(failed), failed[:5], flush=True)
    if not results:
        return 1

    results.sort(key=lambda r: (r["group"], r["root"], r["vel_lo"]))

    # Peak-normalise quiet orchestral groups with one gain per group so
    # the loudest layer sits at -6 dBFS (near Grand's louder takes) and
    # velocity dynamics are preserved. EnsStr was ~20 dB below Grand.
    TARGET_PK = 10.0 ** (-6.0 / 20.0)  # -6 dBFS
    QUIET_GROUPS = {3, 7, 12, 13, 28}  # EnsStr, Flute, Horn, Trombone, Contrabass
    by_g_res = defaultdict(list)
    for r in results:
        by_g_res[r["group"]].append(r)
    for g in sorted(QUIET_GROUPS):
        rs = by_g_res.get(g, [])
        if not rs:
            continue
        mx = max(float(r["peak"]) for r in rs)
        if mx < 1e-9:
            continue
        gain = TARGET_PK / mx
        if gain < 1.02:
            print("  group %d already near target (max %.1f dBFS)" % (
                g, 20.0 * np.log10(mx + 1e-12)), flush=True)
            continue
        print("  normalise group %d (%s): %+0.1f dB  (max %.1f -> -6.0 dBFS)" % (
            g, GROUP_NAME.get(g, "?"), 20.0 * np.log10(gain), 20.0 * np.log10(mx + 1e-12)), flush=True)
        for r in rs:
            f = r["pcm"].astype(np.float64) * gain
            np.clip(f, -32767, 32767, out=f)
            r["pcm"] = f.astype(np.int16)
            r["peak"] = min(1.0, float(r["peak"]) * gain)

    frames_total = sum(r["frames"] for r in results)
    bytes_pcm = frames_total * 2
    print("total frames %d (%.1f MB i16 mono) in %.1fs" % (
        frames_total, bytes_pcm / 1024 / 1024, time.time() - t0), flush=True)

    # If over budget, drop longest non-essential perc / second vels of some groups
    if bytes_pcm / 1024 / 1024 > MAX_BANK_MB:
        print("over budget, trimming longest samples...", flush=True)
        # sort by frames descending, shrink max of non-piano groups
        budget = int(MAX_BANK_MB * 1024 * 1024)
        # drop highest-duration samples from groups 19+ first, then thin
        results.sort(key=lambda r: (0 if r["group"] <= 6 else 1, -r["frames"]))
        acc = 0
        kept = []
        for r in results:
            sz = r["frames"] * 2
            if acc + sz > budget and r["group"] >= 30:
                continue
            kept.append(r)
            acc += sz
        results = kept
        results.sort(key=lambda r: (r["group"], r["root"], r["vel_lo"]))
        frames_total = sum(r["frames"] for r in results)
        bytes_pcm = frames_total * 2
        print("trimmed to %d waves, %.1f MB" % (len(results), bytes_pcm / 1024 / 1024), flush=True)

    tmp = dest.with_suffix(".bin.tmp")
    with open(tmp, "wb") as f:
        f.write(b"PZBN001\0")
        f.write(struct.pack("<III", TARGET_SR, len(results), 1))
        f.write(b"\0" * 16)
        index_off = f.tell()
        f.write(b"\0" * (len(results) * 32))
        data_off = f.tell()
        offsets = []
        cur = 0
        for r in results:
            offsets.append(cur)
            f.write(np.ascontiguousarray(r["pcm"]).tobytes())
            cur += r["frames"]
        f.seek(index_off)
        for r, off in zip(results, offsets):
            f.write(struct.pack("<HBBBBHIIIQ",
                                r["group"], r["root"], r["vel_lo"], r["vel_hi"],
                                r["flags"], 0,
                                r["loop_start"], r["loop_end"], r["frames"],
                                off))
    os.replace(tmp, dest)
    sz = dest.stat().st_size
    print("wrote %s (%.2f MB, %d bytes, sha256=%s)" % (
        dest, sz / 1024 / 1024, sz, sha256(dest)), flush=True)

    counts = defaultdict(int)
    for r in results:
        counts[r["group"]] += 1
    # Loop-seam report: jump = |x[le-1] - x[ls]| (le exclusive).
    jumps = []
    for r in results:
        if not (r["flags"] & 1):
            continue
        x = r["pcm"].astype(np.float64) / 32768.0
        ls, le = int(r["loop_start"]), int(r["loop_end"])
        if le <= ls + 1 or le > len(x) or ls < 0:
            continue
        j = abs(float(x[le - 1]) - float(x[ls]))
        # mean in-loop step for context
        seg = x[ls:le]
        step = float(np.mean(np.abs(np.diff(seg)))) if len(seg) > 2 else 0.0
        jumps.append((j, step, r["group"], r["root"], GROUP_NAME.get(r["group"], "?"), ls, le))
    if jumps:
        jumps.sort(reverse=True)
        flagged = [j for j in jumps if j[0] > 0.05 and (j[1] < 1e-12 or j[0] > 8.0 * j[1])]
        print("loop seams: %d looped, max jump=%.4f (%s root %d), flagged %d (jump>0.05 and >8x step)" % (
            len(jumps), jumps[0][0], jumps[0][4], jumps[0][3], len(flagged)), flush=True)
        for j in jumps[:8]:
            print("    jump=%.4f step=%.5f  %s root %d" % (j[0], j[1], j[4], j[3]), flush=True)

    src_dir = Path("/home/hatch/workspace/xenology-rebuild/work/gen-src")
    write_waves_header(src_dir / "waves.h", counts)
    write_manifest(dest.parent / "MANIFEST.md", results, dest, sz)

    # sources used, for the parent report
    with open(dest.parent / "pack_summary.txt", "w") as f:
        f.write("waves %d\nsize %d\n" % (len(results), sz))
        for i, n in WAVE_GROUPS:
            if counts[i]:
                fr = sum(r["frames"] for r in results if r["group"] == i)
                f.write("group %d %s %d %.2fMB\n" % (i, n, counts[i], fr * 2 / 1024 / 1024))
    print("groups:", dict(counts), flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
