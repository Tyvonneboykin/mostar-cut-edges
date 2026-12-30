import sys
# read graph6 on m vertices, output graph6 on m+1 vertices with vertex m universal
for line in sys.stdin:
    s=line.strip(); m=ord(s[0])-63; data=[ord(c)-63 for c in s[1:]]
    bits=[]
    for x in data:
        for k in range(5,-1,-1): bits.append((x>>k)&1)
    n=m+1; out=[]; t=0
    for j in range(1,n):
        for i in range(j):
            if j<m: out.append(bits[t]); t+=1
            else: out.append(1)
    while len(out)%6: out.append(0)
    print(chr(n+63)+''.join(chr(63+int(''.join(map(str,out[k:k+6])),2)) for k in range(0,len(out),6)))
