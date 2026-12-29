# multipartite.py: every complete multipartite graph on n vertices (= every partition of n into >= 2 parts).
# There Mo = L = irr = sum_{i<j} p_i p_j |p_i - p_j|. Checks L <= f(n), with equality exactly for parts (n-a, 1^a), a a maximiser.
import sys
def parts(n, mx=None):
    if mx is None: mx = n
    if n == 0: yield []; return
    for k in range(min(n, mx), 0, -1):
        for r in parts(n - k, k): yield [k] + r
N = int(sys.argv[1])
for n in range(3, N + 1):
    f = max(a*(n-a)*(n-a-1) for a in range(1, n))
    best = 0; eq = []; cnt = 0
    for p in parts(n):
        if len(p) < 2: continue
        cnt += 1
        L = sum(p[i]*p[j]*abs(p[i]-p[j]) for i in range(len(p)) for j in range(i+1, len(p)))
        assert L <= f, (n, p)
        if L == f: eq.append(p)
    ok = all(p[1:] == [1]*(len(p)-1) for p in eq)
    print(n, f, cnt, "equality:", [(p[0], len(p)-1) for p in eq], "only complete split:", ok)
