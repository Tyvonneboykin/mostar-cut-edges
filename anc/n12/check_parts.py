#!/usr/bin/env python3
"""Re-add the 8,000 per-part result files of the n = 12 run and print the totals.

Usage: python3 check_parts.py path/to/out12 [--parts 8000] [--n 12]
Each file part_<i>_of_<P>.txt holds one line from mostar.c:
graphs=... maxMo=... count=... bound=... over=... overex=... disconnected=... example=...
"""
import argparse, os, re, sys

CONNECTED = {9: 261080, 10: 11716571, 11: 1006700565, 12: 164059830476}

ap = argparse.ArgumentParser()
ap.add_argument("folder"); ap.add_argument("--parts", type=int, default=8000); ap.add_argument("--n", type=int, default=12)
a = ap.parse_args()
bound = max(b * (b - 1) * (a.n - b) for b in range(a.n + 1))
missing, bad, rows = [], [], []
for i in range(a.parts):
    f = os.path.join(a.folder, f"part_{i}_of_{a.parts}.txt")
    if not os.path.exists(f): missing.append(i); continue
    t = open(f).read()
    r = dict(re.findall(r"(\w+)=(\S+)", t))
    if not {"graphs", "maxMo", "count"} <= r.keys(): bad.append(i); continue
    rows.append((i, r))
g = sum(int(r["graphs"]) for _, r in rows)
best = max((int(r["maxMo"]) for _, r in rows), default=-1)
cnt = sum(int(r["count"]) for _, r in rows if int(r["maxMo"]) == best)
over = sum(int(r.get("over", 0)) for _, r in rows)
disc = sum(int(r.get("disconnected", 0)) for _, r in rows)
ex = [r["example"] for _, r in rows if int(r["maxMo"]) == best]
print(f"parts read: {len(rows)} of {a.parts}  missing: {len(missing)}  unreadable: {len(bad)}")
if missing: print("  first missing:", missing[:10])
print(f"graphs scored: {g:,}  expected: {CONNECTED.get(a.n, '?'):,}" if a.n in CONNECTED else f"graphs scored: {g:,}")
print(f"max Mostar: {best}  bound f({a.n}) = {bound}  graphs at max: {cnt}  example: {ex[0] if ex else '-'}")
print(f"graphs above bound: {over}  disconnected graphs passed in: {disc}")
ok = not missing and not bad and g == CONNECTED.get(a.n) and best <= bound and over == 0
print("ALL CHECKS PASS" if ok else "NOT COMPLETE OR A CHECK FAILED")
sys.exit(0 if ok else 1)
