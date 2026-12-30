# Lemma 3.8: f(m)+Gamma(alpha) <= F(m,K) for 5 <= m < 60, 1 <= alpha <= m-2, 0 <= K < 4m and some larger K. Prints the number of failures.
import sys
def run(ms,Ks):
    bad=0
    for m in ms:
        sig=[max(0,3*q-m-1) for q in range(m+2)]
        S=[0]*(m+2)
        for q in range(1,m+2): S[q]=S[q-1]+sig[q]
        f=max(a*(m-a)*(m-a-1) for a in range(1,m))
        def g(j,n): return sum(min(sig[q],n) for q in range(1,j+1))
        G={}
        for a in range(1,m-1):
            t=m-1-a; G[a]=sum(g(j,t) for j in range(1,a+1))
        for K in Ks(m):
            F=max([K*(m-1)+a*(m-a)*(m-a-1) for a in range(2,m+1)]+[a*((m-a-1)*(m-a-1+K)+abs(m-a-1-K)) for a in range(2,m)])
            for a in range(1,m-1):
                t=m-1-a
                v=f+t*(K*a-S[a])-G[a]+a*max(K-2*t,-K)
                if v>F: bad+=1; print("Gamma viol",m,K,a,v,F)
    return bad
print(run(range(5,60),lambda m:list(range(0,4*m))+[10*m,100*m,m**3]))
