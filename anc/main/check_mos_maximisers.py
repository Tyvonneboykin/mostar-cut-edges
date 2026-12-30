# Independent check of the Chen-Liu-Ren-Wang (arXiv:2612.45132) description of graphs with Mo**(G) = f(n):
# Mo**(G) = f(n)  iff  for a labelling with d_1 <= ... <= d_n (ties in any order), edges oriented i -> j for i < j,
#   (6) N[i] subset of N[j] for every edge i -> j, and
#   (9) min(floor(n/3), n-i) <= p_i <= min(floor((n+1)/3), n-i) for every i, where p_i = #later neighbours of i.
# Reads graph6 from stdin (all graphs on n vertices, connected or not). Usage: nauty-geng -q n | python3 -I this.py n
import sys, itertools, random
n = int(sys.argv[1])
f = max(a*(n-a)*(n-a-1) for a in range(1, n))
def decode(s):
    s = s.strip(); data = [ord(c)-63 for c in s[1:]]
    bits = []
    for x in data:
        for k in range(5, -1, -1): bits.append((x >> k) & 1)
    adj = [0]*n; t = 0
    for j in range(1, n):
        for i in range(j):
            if bits[t]: adj[i] |= 1 << j; adj[j] |= 1 << i
            t += 1
    return adj
pc = int.bit_count
def mos(adj):
    tot = 0
    for u in range(n):
        for v in range(u+1, n):
            if adj[u] >> v & 1:
                tot += n - 2*min(pc(adj[u]), pc(adj[v])) + pc(adj[u] & adj[v])
    return tot
def cond(adj, order):
    pos = {v: k for k, v in enumerate(order)}  # k = i-1
    lo, hi = n//3, (n+1)//3
    for k, v in enumerate(order):
        i = k+1
        later = [w for w in range(n) if adj[v] >> w & 1 and pos[w] > k]
        p = len(later)
        if not (min(lo, n-i) <= p <= min(hi, n-i)): return False
        for w in later:
            if (adj[v] | 1 << v) & ~(adj[w] | 1 << w): return False
    return True
def orders(adj, allperm):
    deg = [pc(a) for a in adj]
    groups = {}
    for v in range(n): groups.setdefault(deg[v], []).append(v)
    gs = [groups[d] for d in sorted(groups)]
    if allperm:
        for combo in itertools.product(*[itertools.permutations(g) for g in gs]):
            yield [v for g in combo for v in g]
    else:
        yield [v for g in gs for v in g]
        for _ in range(3):
            yield [v for g in gs for v in random.sample(g, len(g))]
allperm = n <= 7
cnt = maxi = mism = tiedep = 0
for line in sys.stdin:
    adj = decode(line); cnt += 1
    m = mos(adj)
    assert m <= f, ("bound fails", line)
    res = [cond(adj, o) for o in orders(adj, allperm)]
    if len(set(res)) > 1: tiedep += 1
    if (m == f) != res[0]: mism += 1; print("MISMATCH", line.strip(), m, res)
    if m == f: maxi += 1
print(f"n={n} graphs={cnt} f={f} maximisers={maxi} mismatches={mism} tie-order-dependent={tiedep} tie-orders={'all' if allperm else 'first+3 random'}")
