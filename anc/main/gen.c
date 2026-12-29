// gen.c: list all graphs (connected or not) on n vertices up to isomorphism,
// by adding one vertex to every graph on n-1 vertices and deduplicating by a canonical code.
// Usage: gen n infile outfile   (infile = binary list for n-1; for n=1 use "-")
// Binary format: sequence of uint16 adjacency rows, n rows per graph.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint16_t row;
static int N;
static uint64_t best;
static int bestset;
static uint64_t code_of(const row *a,const int *perm){ // perm[newpos]=oldvertex
  uint64_t c=0; int b=0;
  for(int i=0;i<N;i++)for(int j=i+1;j<N;j++){ if(a[perm[i]]>>perm[j]&1) c|=1ULL<<b; b++; }
  return c;
}
static void refine(const row *a,int *col){
  // iterate: signature = (col, sorted neighbor colors)
  int changed=1;
  while(changed){
    changed=0;
    uint64_t sig[16][17]; int ord[16];
    for(int v=0;v<N;v++){ int cnt[17]={0}; for(int w=0;w<N;w++) if(a[v]>>w&1) cnt[col[w]]++;
      sig[v][0]=col[v]; for(int k=0;k<16;k++) sig[v][k+1]=cnt[k]; ord[v]=v; }
    // sort vertices by sig
    for(int i=1;i<N;i++){int x=ord[i],j=i; while(j>0 && memcmp(sig[ord[j-1]],sig[x],sizeof(sig[0]))>0){ord[j]=ord[j-1];j--;} ord[j]=x;}
    int nc[16]; int c=0; nc[ord[0]]=0;
    for(int i=1;i<N;i++){ if(memcmp(sig[ord[i-1]],sig[ord[i]],sizeof(sig[0]))) c++; nc[ord[i]]=c; }
    int oldn=0,newn=c+1; {int seen[17]={0}; for(int v=0;v<N;v++) if(!seen[col[v]]){seen[col[v]]=1;oldn++;}}
    for(int v=0;v<N;v++) col[v]=nc[v];
    if(newn>oldn) changed=1;
  }
}
static void search(const row *a,int *col){
  refine(a,col);
  int cnt[16]={0}; for(int v=0;v<N;v++) cnt[col[v]]++;
  int target=-1; for(int c=0;c<N;c++) if(cnt[c]>1){target=c;break;}
  if(target<0){ int perm[16]; for(int v=0;v<N;v++) perm[col[v]]=v; uint64_t c=code_of(a,perm);
    if(!bestset||c<best){best=c;bestset=1;} return; }
  int tried[16]; int nt=0;
  for(int v=0;v<N;v++) if(col[v]==target){
    // skip twins of already-tried vertices (same nbhd apart from each other)
    int skip=0; for(int k=0;k<nt;k++){int u=tried[k]; row mu=(row)~((1u<<u)|(1u<<v)); if((a[u]&mu)==(a[v]&mu)){skip=1;break;}}
    if(skip) continue; tried[nt++]=v;
    int c2[16]; for(int w=0;w<N;w++) c2[w]=col[w]*2+ (col[w]>target?0:0);
    // individualize v: give it color target, others in cell target+0.5 -> encode by doubling
    for(int w=0;w<N;w++) c2[w]=col[w]*2+1; c2[v]=target*2;
    search(a,c2);
  }
}
static uint64_t canon(const row *a){ int col[16]; for(int v=0;v<N;v++) col[v]=0; bestset=0; search(a,col); return best; }
// hash set
static uint64_t *H; static size_t HS; static size_t count;
static int insert(uint64_t k){ k+=1; size_t h=(k*0x9E3779B97F4A7C15ULL)>>(64-__builtin_ctzll(HS)) ; while(H[h]){ if(H[h]==k) return 0; h=(h+1)&(HS-1);} H[h]=k; count++; return 1; }
int main(int argc,char**argv){
  int n=atoi(argv[1]); N=n;
  HS=1; while(HS< (n<=9?(1u<<20):(1u<<25))) HS<<=1; H=calloc(HS,8);
  FILE *out=fopen(argv[3],"wb");
  if(n==1){ row r=0; fwrite(&r,2,1,out); fclose(out); printf("1\n"); return 0; }
  FILE *in=fopen(argv[2],"rb"); row g[16];
  while(fread(g,2,n-1,in)==(size_t)(n-1)){
    for(uint32_t s=0;s<(1u<<(n-1));s++){
      row a[16]; for(int i=0;i<n-1;i++) a[i]=g[i] | (((s>>i)&1)? (1u<<(n-1)):0); a[n-1]=s;
      uint64_t c=canon(a);
      if(insert(c)){ // write canonical relabelled graph: decode c
        row b[16]={0}; int bit=0; for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){ if(c>>bit&1){b[i]|=1u<<j;b[j]|=1u<<i;} bit++; }
        fwrite(b,2,n,out);
      }
    }
  }
  fclose(out); printf("%zu\n",count); return 0;
}
