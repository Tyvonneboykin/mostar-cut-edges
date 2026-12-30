from collections import Counter
C=Counter();ex={}
def B(a,b,K):return a*((b-1)*(b-1+K)+abs(b-1-K))
def A(a,b,K):return a*b*(b-1)+K*(a+b-1)
bad=0
for m in range(5,121):
    for K in range(1,m*m//4+10):
        v=[(B(a,m-a,K),a) for a in range(2,m)]
        F=max(x for x,_ in v)
        FA=max(A(a,m-a,K) for a in range(2,m+1))
        opt=[a for x,a in v if x==F] if F>=FA else []
        if FA>=F and m>=8: bad+=1
        if any(a<(m+1)//3 or 2*a>m for a in opt): bad+=1
        if m%2==0 and m>=6:
            if (m//2 in opt)!=(K>=(m//2)*(m//2-1)):bad+=1;print('thr',m,K,opt)
        C[len(opt)]+=1
        t=tuple(y-x for x,y in zip(opt,opt[1:]))
        ex.setdefault(t,(m,K,opt))
print(C,ex,bad)
