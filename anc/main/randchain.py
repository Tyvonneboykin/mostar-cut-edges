# Random large-graph checks of the proof chain (independent Python code, from definitions):
# (1) Mo <= L for connected graphs (BFS distances); (2) rule shift never lowers L; (3) process ends at a threshold graph
# that is split with L <= f(n). Graph = list of neighbour sets.
import random, sys, itertools
from collections import deque
def f(n): return max([a*(n-a)*(n-a-1) for a in range(1,n)] or [0])
def L(G):
    n=len(G); d=[len(s) for s in G]; s=0
    for u in range(n):
        for v in G[u]:
            if u<v: s+= n-2*min(d[u],d[v])+len(G[u]&G[v])
    return s
def mo(G):
    n=len(G); D=[]
    for s in range(n):
        dist=[-1]*n; dist[s]=0; q=deque([s])
        while q:
            u=q.popleft()
            for w in G[u]:
                if dist[w]<0: dist[w]=dist[u]+1; q.append(w)
        if min(dist)<0: return None
        D.append(dist)
    t=0
    for u in range(n):
        for v in G[u]:
            if u<v: t+=abs(sum(1 for w in range(n) if D[w][u]<D[w][v])-sum(1 for w in range(n) if D[w][v]<D[w][u]))
    return t
def incomparable(G,x,y):
    return bool(G[y]-G[x]-{x}) and bool(G[x]-G[y]-{y})
def rule_pair(G):
    n=len(G); d=[len(s) for s in G]
    P=[x for x in range(n) if any(incomparable(G,x,y) for y in range(n) if y!=x)]
    if not P: return None
    md=max(d[x] for x in P)
    for x in P:
        if d[x]!=md: continue
        ys=[y for y in range(n) if y!=x and incomparable(G,x,y)]
        my=max(d[y] for y in ys)
        return x,[y for y in ys if d[y]==my]
def shift(G,x,y):
    H=[set(s) for s in G]; A=G[y]-G[x]-{x}
    for w in A: H[y].discard(w); H[w].discard(y); H[x].add(w); H[w].add(x)
    return H
def is_split(G):
    # Hammer-Simeone: degrees sorted desc, m = max{i: d_i >= i-1}; split iff sum_{i<=m} d_i = m(m-1) + sum_{i>m} d_i
    d=sorted((len(s) for s in G),reverse=True); m=max([i for i in range(1,len(d)+1) if d[i-1]>=i-1] or [0])
    return sum(d[:m])==m*(m-1)+sum(d[m:])
random.seed(int(sys.argv[1]) if len(sys.argv)>1 else 1)
bad=0; trials=0; steps=0
for trial in range(int(sys.argv[2]) if len(sys.argv)>2 else 200):
    n=random.randint(8,30); p=random.choice([0.1,0.2,0.3,0.5,0.7,0.85])
    G=[set() for _ in range(n)]
    for u,v in itertools.combinations(range(n),2):
        if random.random()<p: G[u].add(v); G[v].add(u)
    m=mo(G); l=L(G)
    if m is not None and m>l: print("T1 FAIL",n); bad+=1
    while True:
        r=rule_pair(G)
        if r is None: break
        x,ys=r
        for y in ys:
            if L(shift(G,x,y))<l: print("SHIFT FAIL",n,x,y); bad+=1
        G=shift(G,x,random.choice(ys)); l2=L(G); steps+=1
        l=l2
    if not is_split(G): print("END NOT SPLIT"); bad+=1
    if l>f(n): print("END L>f",n,l,f(n)); bad+=1
    trials+=1
print("trials",trials,"shift steps",steps,"failures",bad)
