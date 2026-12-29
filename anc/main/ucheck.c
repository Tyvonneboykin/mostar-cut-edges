// ucheck.c: exhaustive checks for the uniqueness argument, every graph (connected or not) on n vertices from g{n}.bin.
// For each graph: L(G); if L==f(n): does it have a universal vertex? does the rule-shift chain keep eps=0, dL=0?
// For connected graphs: Mo==f(n) => complete split S(a,n-a) with a a maximiser of a(n-a)(n-a-1);
// diam<=2 & Mo==L  <=> complete multipartite (every edge dominating).
#include "lib.h"
static int n;
static long Lof(const row *a){ int d[16]; for(int v=0;v<n;v++) d[v]=__builtin_popcount(a[v]); long L=0;
  for(int u=0;u<n;u++) for(int v=u+1;v<n;v++) if(a[u]>>v&1){ int mn=d[u]<d[v]?d[u]:d[v]; L+=n-2*mn+__builtin_popcount(a[u]&a[v]); } return L; }
static int universal(const row *a){ for(int v=0;v<n;v++) if(__builtin_popcount(a[v])==n-1) return 1; return 0; }
static int incomp(const row *a,int x,int y){ row bx=a[x]|(1u<<x), by=a[y]|(1u<<y); return (a[y]&~bx) && (a[x]&~by); }
// one rule shift; returns 0 if P empty. sets eps.
static int shift(row *a,int *eps){ int d[16]; for(int v=0;v<n;v++) d[v]=__builtin_popcount(a[v]);
  int x=-1; for(int u=0;u<n;u++){ int inP=0; for(int w=0;w<n;w++) if(w!=u&&incomp(a,u,w)){inP=1;break;} if(inP&&(x<0||d[u]>d[x])) x=u; }
  if(x<0) return 0; int y=-1; for(int w=0;w<n;w++) if(w!=x&&incomp(a,x,w)&&(y<0||d[w]>d[y])) y=w;
  *eps=(a[x]>>y)&1; row A=a[y]&~(a[x]|(1u<<x));
  for(int w=0;w<n;w++) if(A>>w&1){ a[y]&=~(1u<<w); a[w]&=~(1u<<y); a[x]|=1u<<w; a[w]|=1u<<x; }
  return 1; }
static int is_complete_split(const row *a,int *pa){ // K_a join independent set of size n-a, a>=1, n-a>=2
  int a_=0; row K=0; for(int v=0;v<n;v++) if(__builtin_popcount(a[v])==n-1){a_++;K|=1u<<v;}
  row S=((row)((1u<<n)-1))&~K; for(int v=0;v<n;v++) if(S>>v&1){ if(a[v]!=K) return 0; }
  *pa=a_; return a_>=1 && n-a_>=2; }
static int is_cmp(const row *a){ // complete multipartite: non-adjacency is an equivalence relation, i.e. no edge uv with w adjacent to neither
  for(int u=0;u<n;u++) for(int v=u+1;v<n;v++) if(a[u]>>v&1){ row cov=a[u]|a[v]; if((cov|(1u<<u)|(1u<<v))!=(row)((1u<<n)-1)) return 0; } return 1; }
int main(int argc,char**argv){ n=atoi(argv[1]); long f=fmax_n(n); char fn[512]; snprintf(fn,512,"%s/g%d.bin",argc>2?argv[2]:".",n);
  FILE *in=fopen(fn,"rb"); row b[16]; long tot=0,Leq=0,Leq_nouni=0,chainbad=0,moeq=0,moeq_bad=0,d2moL=0,d2moL_notcmp=0,cmp_mo_L_notd2=0,Lgt=0;
  long ga[64]; for(int a=1;a<n;a++) ga[a]=(long)a*(n-a)*(n-a-1);
  while(fread(b,2,n,in)==(size_t)n){ tot++; long L=Lof(b); if(L>f) Lgt++;
    if(L==f){ Leq++; if(!universal(b)) Leq_nouni++;
      row c[16]; memcpy(c,b,sizeof(row)*n); int eps; long Lc=L; int uni=universal(c), steps=0;
      while(shift(c,&eps)){ long L2=Lof(c); if(eps||L2!=Lc) chainbad++; Lc=L2; steps++; if(steps>1000){chainbad++;break;} }
      if(Lc!=f) chainbad++;
      if(argc>2){ for(int v=0;v<n;v++) printf("%04x ",b[v]); printf(" uni=%d\n",uni);} }
    G g; g.n=n; memcpy(g.a,b,sizeof(row)*n); compute(&g); if(!g.conn) continue;
    if(g.mo==f){ moeq++; int a_; if(!is_complete_split(b,&a_)||ga[a_]!=f) moeq_bad++; }
    if(g.diam<=2 && g.mo==L){ d2moL++; if(!is_cmp(b)) d2moL_notcmp++; }
    if(is_cmp(b) && g.diam>2) cmp_mo_L_notd2++;
  }
  printf("n=%d f=%ld graphs=%ld L>f:%ld | L=f:%ld without_universal:%ld chain_violations:%ld | Mo=f(conn):%ld not_correct_split:%ld | diam<=2&Mo=L:%ld not_complete_multipartite:%ld | cmp_with_diam>2:%ld\n",
    n,f,tot,Lgt,Leq,Leq_nouni,chainbad,moeq,moeq_bad,d2moL,d2moL_notcmp,cmp_mo_L_notd2);
}
