# Corollary 1.2 for 5 <= m < 60: lists the exceptions (only m = 5, 6 with K = 1, 2, 3), then checks the remarks in Section 4.
def F(m,K):
    return max([a*(m-a)*(m-a-1)+K*(m-1) for a in range(2,m+1)]+[a*((m-a-1)*(m-a-1+K)+abs(m-a-1-K)) for a in range(2,m)])
def f(n): return max(a*(n-a)*(n-a-1) for a in range(1,n))
bad={}
for m in range(5,60):
    s=(m+1)//3
    for K in list(range(1,4*m))+[m**2]:
        B=max(a*((m-a-1)*(m-a-1+K)+abs(m-a-1-K)) for a in range(s,m//2+1))
        if B!=F(m,K): bad.setdefault(m,[]).append(K)
print(bad)
for n in range(4,60):
    v=[k*(n-2)+F(n-k,k) for k in range(1,n-2)]
    if max(v)>=f(n) and n>4: print('ge',n,max(v),f(n),[k+1 for k,x in enumerate(v) if x==max(v)])
    if any(v[i]<=v[i+1] for i in range(len(v)-1)): print('nonmono',n)
for n in (300,3000):
  for k in (1,2,5): print(n,k,(k*(n-2)+F(n-k,k)-(4*n**3/27-2*(k+1)*n*n/9))/n)
