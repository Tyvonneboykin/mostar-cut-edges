# Lemma 3.7 for 12 <= m < 200: the bounds on S and P and the inequality V >= 0. Prints: cases checked, failures.
from fractions import Fraction as Fr
from math import comb
bad=0;cnt=0
for m in range(12,200):
    a=(m+1)//3
    sig=lambda q:max(0,3*q-m-1)
    for al in range(a+1,m-2):
        s=sig(al);nu=al-a;S=sum(sig(q) for q in range(al+1));P=S+comb(nu,2)
        if not(6*S<=(s+1)*(s+2) and 9*P<=(s+2)*(2*s+1)): bad+=1;print('SP',m,al)
        for ep in(0,1):
            for K in (s+2*ep,s+2*ep+1,s+2*ep+7,3*m):
                for r in range(1,m-2-al+1):
                    cnt+=1
                    V=4*(r*(K*al-P)-2*ep*al*min(r,K-1)-S)-K*(r+1)**2
                    if V<0: bad+=1;print('V',m,al,ep,K,r,V)
print(cnt,bad)
