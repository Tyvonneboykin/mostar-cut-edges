#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
typedef uint64_t U;
#define PC __builtin_popcountll
static int m; static long K; static long S_[200];
static void initS(){S_[0]=0;for(int q=1;q<200;q++){long s=3*q-m-1;S_[q]=S_[q-1]+(s>0?s:0);}}
static long fm(){long b=0;for(long a=1;a<m;a++){long v=a*(m-a)*(m-a-1);if(v>b)b=v;}return b;}
static long Fv(){long b=-1;for(long a=2;a<=m;a++){long q=m-a;long A=a*q*(q-1)+K*(m-1);if(A>b)b=A;if(q>=1){long B=a*((q-1)*(q-1+K)+labs(q-1-K));if(B>b)b=B;}}return b;}
// configuration: vertices 1..m-1, lay[i]>=1, A[i] subset of layer lay[i]-1 (for lay>=2), out[i] = same-layer later neighbours (acyclic: only j<i allowed), 
// intra adjacency adj derived from out. value Theta.
static long Theta(const int*lay,const U*A,const U*out){
  U adj[64]={0};for(int i=1;i<m;i++){adj[i]|=out[i];for(U t=out[i];t;t&=t-1)adj[__builtin_ctzll(t)]|=1ULL<<i;}
  long T=0;long phi[64]={0};int r[64];
  for(int i=1;i<m;i++){r[i]=lay[i]>=2?PC(A[i]):0;if(lay[i]>=2)for(U t=A[i];t;t&=t-1)phi[__builtin_ctzll(t)]++;}
  for(int i=1;i<m;i++){
    if(lay[i]==1){long a=K-2*phi[i];T+=a>-K?a:-K;T-=S_[PC(out[i])+1];}
    else{T+=r[i]?K*r[i]:-K;T-=S_[r[i]]+S_[PC(out[i])];
      long miss=0;for(U t=A[i];t;t&=t-1){int u=__builtin_ctzll(t);miss+=PC((A[i]&~adj[u])>>u>>1);if(lay[u]>=2)T-=2*r[u];}
      T-=miss;}
  }
  return T;}
