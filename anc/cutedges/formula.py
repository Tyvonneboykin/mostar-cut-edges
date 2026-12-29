# Conjectured maximum M(n,k): core = complete split S(a,b), a+b = m = n-k, all extra weight K=k on one vertex.
def W_split(a,b,K,place):
    if place=='clique': return a*b*(b-1) + K*(a+b-1)
    # one outer vertex
    if K <= b-1: return a*b*(b-1) + a*(b-2)*K
    return a*(b-1)*(b-2) + a*b*K
def M(n,k):
    if k==n-1: return (n-1)*(n-2)
    m=n-k; best=-1; arg=None
    for a in range(2,m+1):
        b=m-a
        if m<3: continue
        for pl in (['clique','outer'] if b>=1 else ['clique']):
            v=k*(n-2)+W_split(a,b,k,pl)
            if v>best: best=v; arg=(a,b,pl)
    return best,arg
if __name__=="__main__":
    import sys
    for n in range(3,31):
        print(n, [ (k,)+tuple([M(n,k)] if k==n-1 else M(n,k)) for k in range(1,n) if k!=n-2])
