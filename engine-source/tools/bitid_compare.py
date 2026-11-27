#!/usr/bin/env python3
"""Compare two render_all outputs by program name.
Usage: bitid_compare.py <old_dir> <new_dir> [--expect-diff NAME ...]
Programs only in the old render must be v1.1.3's removed near-duplicates.
Passes when every shared program is bit-identical except the --expect-diff ones."""
import sys, numpy as np, os
old, new = sys.argv[1], sys.argv[2]
exp = set(sys.argv[sys.argv.index('--expect-diff')+1:]) if '--expect-diff' in sys.argv else set()
REMOVED = {"Warm Landing", "Square Fold", "Spiccato Steps", "Tine Velvet"}
on = open(os.path.join(old, 'names.txt')).read().splitlines()
nn = open(os.path.join(new, 'names.txt')).read().splitlines()
ni = {n: i for i, n in enumerate(nn)}
ident = diff = 0; bad = []
for i, n in enumerate(on):
    if n not in ni:
        if n not in REMOVED: bad.append(f"missing {n}")
        continue
    a = np.fromfile(os.path.join(old, f"{i:03d}.f32"), np.float32)
    b = np.fromfile(os.path.join(new, f"{ni[n]:03d}.f32"), np.float32)
    if a.shape == b.shape and np.array_equal(a, b):
        ident += 1
        if n in exp: print(f"  NOTE  {n} expected to differ but is identical")
    else:
        diff += 1
        d = float(np.max(np.abs(a - b))) if a.shape == b.shape else float('nan')
        print(f"  DIFF  {n:24s} maxabs={d:.4g}{'  (expected)' if n in exp else ''}")
        if n not in exp: bad.append(n)
extra = [n for n in nn if n not in set(on)]
if extra: bad.append(f"new names {extra}")
print(f"identical={ident} differ={diff} old={len(on)} new={len(nn)}")
print("PASS" if not bad else f"FAIL {bad}")
sys.exit(1 if bad else 0)
