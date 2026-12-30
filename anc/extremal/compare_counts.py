# compares the number of extremal graphs in anc/cutedges/data (n<=11) with Theorem 1.3
import re,sys
from functools import lru_cache
def B(a,b,K):return a*((b-1)*(b-1+K)+abs(b-1-K))
def A(a,b,K):return a*b*(b-1)+K*(a+b-1)
def F(m,K):return max([A(a,m-a,K) for a in range(2,m+1)]+[B(a,m-a,K) for a in range(2,m)])
@lru_cache(None)
def parts(n,k):          # partitions of n into at most k parts
    if n==0:return 1
    if n<0 or k==0:return 0
    return parts(n,k-1)+parts(n-k,k)
def count(n,k):
    m=n-k;f=F(m,k)
    if m==3:return 1
    c=0
    for a in range(2,m-1):
        b=m-a
        if B(a,b,k)==f:c+=1 if k>=b else parts(k,b)
    if m%2==0 and k>=(4 if m==4 else (m//2)*(m//2-1)):c+=1
    if 4<=m<=6 and k<=4:c+=1
    if m==7 and k<=3:c+=sum(parts(k-j,5) for j in range(1,k+1))
    return c
if __name__=="__main__":
    ok=True
    for n in range(4,12):
        for l in open(f"{sys.argv[1]}/allmax_n{n}.txt"):
            g=re.match(r"n=(\d+) k=(\d+) max=(\d+) count=(\d+)",l)
            if g:
                n_,k,mx,c=map(int,g.groups())
                if 1<=k<=n-3:
                    good=(mx==k*(n-2)+F(n-k,k) and c==count(n,k));ok&=good
                    print(n,k,"computer",c,"theorem",count(n,k),"" if good else "MISMATCH")
    print("all agree" if ok else "MISMATCH")
