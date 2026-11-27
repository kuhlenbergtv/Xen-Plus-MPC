#!/usr/bin/env python3
"""Pure Zen v1.1.3: re-do the DC fix of the PWMStr wave group (73, Pulse Strings).

v1.1.1 subtracted each wave's loop mean as a constant. The PWMStr renders carry
a slow sub-audio drift (about 1 Hz, +/-0.3) rather than a constant offset, so that
moved the drift into the attack and the group re-normalisation dropped the level
2.7-2.9 dB (NiNi v1.1.2 review, S3).

This tool starts from the original v1.1.0 PCM of group 73 and removes the drift with
a gentle one-pole ~10 Hz DC-blocking high-pass:
  * inside the loop the tracker runs to its periodic steady state, so the loop
    stays seamless and DC-free;
  * before the loop it runs backwards from the loop start, so the two meet with no
    step;
  * the correction is ramped in over the first 2205 frames, so the first sample and
    the note-on are unchanged (no click);
  * no re-normalisation: the v1.1.0 group gain is kept (level within 0.5 dB of v1.1.0).
Only group 73's PCM bytes change, in place. Index entries, loop points, frame counts,
every other wave and the bank size are untouched.

usage: fix_pwmstr_dc.py <v1.1.0 bank.bin> [bank.bin to patch]
"""
import hashlib, math, struct, sys
from pathlib import Path
import numpy as np

GROUP, HZ, SR, RAMP = 73, 10.0, 44100.0, 2205


def load(p):
    raw = bytearray(Path(p).read_bytes())
    assert raw[:8] == b"PZBN001\0", p
    _, count, _ = struct.unpack_from("<III", raw, 8)
    recs = [struct.unpack_from("<HBBBBHIIIQ", raw, 36 + i * 28) for i in range(count)]
    return raw, recs, 36 + count * 32


def tracker(x, a, m0):
    m = np.empty_like(x); s = m0
    for n in range(len(x)):
        s += a * (x[n] - s); m[n] = s
    return m


def fix(x, ls, le):
    a = 1.0 - math.exp(-2 * math.pi * HZ / SR)
    loop = x[ls:le]
    s = float(loop.mean())
    for _ in range(3):                       # periodic steady state over the loop
        m_loop = tracker(loop, a, s); s = m_loop[-1]
    m_pre = tracker(x[:ls][::-1], a, m_loop[0])[::-1] if ls > 0 else np.zeros(0)
    m = np.concatenate([m_pre, m_loop, np.full(len(x) - le, m_loop[-1])])
    ramp = np.ones(len(x)); r = max(1, min(ls, RAMP)); ramp[:r] = np.arange(r) / r
    return x - m * ramp


def main():
    ref, recs_r, do_r = load(sys.argv[1])
    dst = Path(sys.argv[2] if len(sys.argv) > 2 else Path(__file__).resolve().parents[1] / "Content/waves/bank.bin")
    raw, recs, do = load(dst)
    assert len(recs) == len(recs_r) and all(recs[i] == recs_r[i] for i in range(len(recs))), "index differs from v1.1.0"
    n = 0
    for i, r in enumerate(recs):
        if r[0] != GROUP:
            continue
        fr, off, ls, le = r[8], r[9], r[6], r[7]
        x = np.frombuffer(bytes(ref[do_r + off * 2: do_r + (off + fr) * 2]), "<i2").astype(np.float64)
        y = fix(x, ls, min(le, fr))
        assert np.max(np.abs(y)) < 32767, "would clip"
        y = np.round(y).astype("<i2")
        assert y[0] == x[0]
        raw[do + off * 2: do + (off + fr) * 2] = y.tobytes()
        n += 1
    dst.write_bytes(bytes(raw))
    print("patched %d PWMStr waves; bank %d bytes sha256=%s" % (n, len(raw), hashlib.sha256(raw).hexdigest()))


if __name__ == "__main__":
    main()
