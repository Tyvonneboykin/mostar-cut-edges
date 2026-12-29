"""Rigorous comparison, for each core size m, of the true best weighted core score best1(m,K)
(max over all 2-edge-connected H on m vertices and vertices x, from envelope.c output) with the
formula F(m,K) (complete split cores S(a,b), weight on one clique or one outer vertex), for EVERY integer K >= 0.
Also checks the multi-block relaxation: sum of best1(m_i, n - m_i) over >= 2 blocks with sum(m_i-1) = m-1
never exceeds best1(m, n-m)."""
import re, sys, glob
from fractions import Fraction
def F(m,K):
    best=-1
    for a in range(2,m+1):
        b=m-a
        A=a*b*(b-1)+K*(m-1)
        best=max(best,A)
        if b>=1:
            B=a*b*(b-1)+a*(b-2)*K+2*a*max(0,K-b+1); best=max(best,B)
    return best
def Flines(m):
    # lines valid for K >= m-2 (all breakpoints K=b-1 <= m-3)
    L=[]
    for a in range(2,m+1):
        b=m-a; L.append((m-1,a*b*(b-1)))
        if b>=1: L.append((a*b,a*(b-1)*(b-2)))
    return L
def load(m):
    vals={}; lines={}
    files=glob.glob(f'env_m{m}.txt')+glob.glob(f'env_m{m}_p*.txt')
    total=0
    for f in files:
        for ln in open(f):
            r=re.match(r'm=\d+ twoedgeconnected=(\d+)',ln)
            if r: total+=int(r.group(1))
            r=re.match(r'K=(\d+) best=(-?\d+)',ln)
            if r: K,v=map(int,r.groups()); vals[K]=max(vals.get(K,-1),v)
            r=re.match(r'line sigma=(\d+) beta=(-?\d+)',ln)
            if r: s,b=map(int,r.groups()); lines[s]=max(lines.get(s,-10**9),b)
    # robustness: every block was seen (known counts of 2-edge-connected graphs for m<=10), constants small
    EXPECTED={3:1,4:3,5:11,6:60,7:502,8:7403,9:197442,10:9804368}
    if m in EXPECTED: assert total==EXPECTED[m], (m,total)
    LOADED_COUNTS[m]=total
    assert all(abs(b)<700 for b in lines.values()), m
    return vals,lines
LOADED_COUNTS={}
def best1(m,K,cache={}):
    if m not in cache: cache[m]=load(m)
    vals,lines=cache[m]
    if K>=m-2: return max(s*K+b for s,b in lines.items())
    return vals[K]
def check_single(m):
    vals,lines=load(m)
    assert vals, m
    # exact region K <= KMAX: direct values
    bad=[]
    for K in sorted(vals):
        if vals[K]!=F(m,K): bad.append((K,vals[K],F(m,K)))
    # tail: each true line s*K+b must be <= F(K) for all K >= m-2. F(K) >= every formula line, F convex.
    # A line is dominated on [K0,inf) iff it is <= the upper envelope of formula lines there; check at
    # K0 and at every breakpoint of the formula envelope and compare slopes at infinity.
    FL=Flines(m); K0=m-2
    pts={K0}
    for i in range(len(FL)):
        for j in range(len(FL)):
            if FL[i][0]!=FL[j][0]:
                x=Fraction(FL[j][1]-FL[i][1],FL[i][0]-FL[j][0])
                if x>K0: pts.add(x)
    smax=max(s for s,_ in FL); bmax=max(b for s,b in FL if s==smax)
    for s,b in lines.items():
        for x in pts:
            if s*x+b > max(fs*x+fb for fs,fb in FL): bad.append(('tail',s,b,float(x)))
        if s>smax or (s==smax and b>bmax): bad.append(('slope',s,b))
    return bad
def partitions(r,minpart=2):
    # parts p_i = m_i - 1 >= 2, sum = r, nonincreasing
    def rec(rem,mx):
        if rem==0: yield []; return
        for p in range(min(rem,mx),1,-1):
            for rest in rec(rem-p,p): yield [p]+rest
    return [P for P in rec(r,r) if len(P)>=2]
def check_multi(mmax, Kcheck=3000):
    bad=[]
    for m in range(3,mmax+1):
        r=m-1
        for P in partitions(r):
            ms=[p+1 for p in P]
            # n >= m; compare for n in range up to Kcheck, then slopes
            for n in range(m, m+Kcheck):
                lhs=sum(best1(mi,n-mi) for mi in ms); rhs=best1(m,n-m)
                if lhs>rhs: bad.append((m,ms,n,lhs,rhs)); break
            # tail slopes: sum of max slopes vs max slope
            _,L=load(m); s_single=max(L)
            s_multi=sum(max(load(mi)[1]) for mi in ms)
            if s_multi>s_single: bad.append(('slope',m,ms,s_multi,s_single))
    return bad
if __name__=="__main__":
    mmax=int(sys.argv[1])
    for m in range(3,mmax+1):
        b=check_single(m); print('m',m,'single-core mismatches:',b if b else 'none')
    print('multi-block violations:',check_multi(mmax) or 'none')
    print('blocks checked per m:',LOADED_COUNTS)
