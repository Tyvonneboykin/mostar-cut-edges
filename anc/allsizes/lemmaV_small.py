# Step 4 of the proof (Lemma 3.7) for 5 <= m <= 11: V* >= 0 for all admissible values; gives Table 1.
# a1 = number of y in A with r_y = 1.  V is non-decreasing in K once K > rho, so K <= rho+sigma+3 is enough; we go further.
rows=[];neg=0
for m in range(5,12):
    ast=(m+1)//3
    for al in range(ast+1,m-2):
        s=3*al-m-1; nu=al-ast; S=sum(max(0,3*q-m-1) for q in range(1,al+1)); P=S+nu*(nu-1)//2
        for rho in range(1,m-2-al+1):
            best=None
            for a1 in range(0,al+1):
                for K in range(max(1,s+(2 if a1 else 0)),60):
                    V=rho*(K*al-P)-2*a1*min(rho,K-1)-K*((rho+1)**2//4)-S+min(2*a1,K)
                    if best is None or V<best[0]: best=(V,K,a1)
            rows.append((m,al,rho,s,S,P)+best); neg+=best[0]<0
for r in rows: print("m=%d alpha=%d rho=%d sigma=%d S=%d P=%d  min V=%d at K=%d a1=%d"%r)
print("negative:",neg)
