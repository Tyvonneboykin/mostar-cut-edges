// lib.h: exact graph quantities for small graphs (n <= 16), adjacency as uint16 bitmask rows.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint16_t row;
typedef struct { int n; row a[16]; int d[16][16]; int deg[16]; long tr[16]; int conn; int diam; long mo, irr, X; int e[16]; long m; } G;
static inline void compute(G *g){
  int n=g->n; g->conn=1; g->diam=0; g->m=0;
  for(int v=0;v<n;v++){ g->deg[v]=__builtin_popcount(g->a[v]); g->m+=g->deg[v]; }
  g->m/=2;
  row all=(row)((1u<<n)-1);
  for(int s=0;s<n;s++){
    for(int t=0;t<n;t++) g->d[s][t]=-1;
    row seen=1u<<s, fr=1u<<s; int k=0; g->d[s][s]=0; long tr=0;
    while(fr){ row nx=0; for(row f=fr; f; f&=f-1){ int v=__builtin_ctz(f); nx|=g->a[v]; } nx&=~seen; k++; seen|=nx;
      for(row f=nx; f; f&=f-1){int v=__builtin_ctz(f); g->d[s][v]=k; tr+=k;} fr=nx; if(nx && k>g->diam) g->diam=k; }
    if(seen!=all) g->conn=0;
    g->tr[s]=tr;
  }
  g->mo=0; g->irr=0; g->X=0;
  if(!g->conn) return;
  for(int v=0;v<n;v++){ int e=0; for(int w=0;w<n;w++) if(g->d[v][w]>2) e+=g->d[v][w]-2; g->e[v]=e; }
  for(int u=0;u<n;u++) for(row f=g->a[u]&~((row)((2u<<u)-1)); f; f&=f-1){ int v=__builtin_ctz(f);
    g->mo+=labs(g->tr[u]-g->tr[v]); g->irr+=abs(g->deg[u]-g->deg[v]); g->X+=abs(g->e[u]-g->e[v]); }
}
static inline long fmax_n(int n){ long b=0; for(int a=1;a<n;a++){ long v=(long)a*(n-a)*(n-a-1); if(v>b) b=v; } return b; }
// iterate over all graphs on n vertices: if n<=9 read list g{n}.bin; for n=10/11 extend g{n-1}.bin by all neighbourhoods of a new vertex (duplicates included)
// callback(G*) ; uses only connected graphs.
#define FOR_ALL_GRAPHS(n, dir, ...) do{ \
  char fn[256]; int direct = ((n)<=10); \
  if(direct){ snprintf(fn,256,"%s/g%d.bin",dir,(n)); } else snprintf(fn,256,"%s/g%d.bin",dir,(n)-1); \
  FILE *fin=fopen(fn,"rb"); if(!fin){fprintf(stderr,"no %s\n",fn);exit(1);} \
  long shi_=getenv("SHARD")?atol(getenv("SHARD")):0, shk_=getenv("NSHARD")?atol(getenv("NSHARD")):1, rec_=-1; \
  int m_ = direct? (n):(n)-1; row buf_[16]; \
  while(fread(buf_,2,m_,fin)==(size_t)m_){ rec_++; if(rec_%shk_!=shi_) continue; \
    uint32_t lim_ = direct?1:(1u<<((n)-1)); \
    for(uint32_t s_=0;s_<lim_;s_++){ G g_; g_.n=(n); \
      for(int i_=0;i_<m_;i_++) g_.a[i_]=buf_[i_]; \
      if(!direct){ for(int i_=0;i_<(n)-1;i_++) if(s_>>i_&1) g_.a[i_]|=1u<<((n)-1); g_.a[(n)-1]=s_; if(!s_) continue; } \
      compute(&g_); if(!g_.conn) continue; G *g=&g_; __VA_ARGS__ } } fclose(fin); }while(0)
