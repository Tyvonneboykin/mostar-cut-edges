// thresh.c: every threshold graph on n vertices (built by adding isolated(0)/dominating(1) vertices; 2^(n-1) labelled sequences).
// Reports max L, the number attaining f(n), how many of those lack a universal vertex, and max L among those with an isolated vertex.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
int main(int argc,char**argv){ int n=atoi(argv[1]); long f=0; for(int a=1;a<n;a++){ long v=(long)a*(n-a)*(n-a-1); if(v>f) f=v; }
  long maxL=-1, eq=0, eq_nouni=0, maxIso=-1;
  for(uint64_t s=0;s<(1ULL<<(n-1));s++){ uint32_t A[32]={0}; // vertex i (i>=1) added with bit s>>(i-1)
    for(int i=1;i<n;i++) if(s>>(i-1)&1) for(int j=0;j<i;j++){A[i]|=1u<<j;A[j]|=1u<<i;}
    int d[32]; for(int v=0;v<n;v++) d[v]=__builtin_popcount(A[v]);
    long L=0; for(int u=0;u<n;u++) for(int v=u+1;v<n;v++) if(A[u]>>v&1){ int mn=d[u]<d[v]?d[u]:d[v]; L+=n-2*mn+__builtin_popcount(A[u]&A[v]); }
    int uni=0, iso=0; for(int v=0;v<n;v++){ if(d[v]==n-1) uni=1; if(d[v]==0) iso=1; }
    if(L>maxL) maxL=L; if(L==f){eq++; if(!uni) eq_nouni++;} if(iso && L>maxIso) maxIso=L; }
  printf("n=%d f=%ld maxL=%ld eq_labelled=%ld eq_without_universal=%ld max_L_with_isolated=%ld (f-that=%ld)\n",n,f,maxL,eq,eq_nouni,maxIso,f-maxIso);
}
