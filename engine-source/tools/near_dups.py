#!/usr/bin/env python3
"""Find near-duplicate factory programs (v1.1.3 library rule: no duplicate sounds).

Usage: near_dups.py <params.json> <progs.tsv> [--threshold 0.6] [--top 15]
progs.tsv comes from tools/near_dups_dump (one row per program, 864 normalized tone params).

Distance = sum over tone params of 1 per differing choice/bool (and the four
partial wave selectors 59/112/165/218), plus |delta| of every other
normalized value. Skipped: Volume (0), Partial view (17), Category (38),
M1 Preset/Quality/edit helpers (289-291), Part view params and 635-643.
A pair below the threshold is a near-duplicate; exit 1 if any exist."""
import json, sys
args = sys.argv[1:]
thr = float(args[args.index('--threshold') + 1]) if '--threshold' in args else 0.6
top = int(args[args.index('--top') + 1]) if '--top' in args else 15
ps = json.load(open(args[0]))['params']
rows = [l.rstrip('\n').split('\t') for l in open(args[1]) if l.strip()]
names = [r[1] for r in rows]
V = [[float(x) for x in r[2:]] for r in rows]
skip = {0, 17, 38, 289, 290, 291} | {i for i in range(864) if ps[i]['name'].startswith('Part ')} | set(range(635, 644))
disc = {i for i in range(864) if ps[i]['kind'] in ('choice', 'bool')} | {59, 112, 165, 218}
def d(a, b):
    return sum((1.0 if i in disc else abs(a[i] - b[i])) for i in range(864) if i not in skip and a[i] != b[i])
pairs = sorted((d(V[i], V[j]), i, j) for i in range(len(V)) for j in range(i + 1, len(V)))
for s, i, j in pairs[:top]:
    print(f"{s:7.3f}  {i:3d} {names[i]:24s} | {j:3d} {names[j]}")
bad = [p for p in pairs if p[0] < thr]
print(f"programs={len(V)} unique_names={len(set(names))} pairs_below_{thr}={len(bad)}")
sys.exit(1 if bad or len(set(names)) != len(names) else 0)
