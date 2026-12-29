// Rule tests + check of the closed formula for dL under the Kelmans shift x<-y.
// Rule M: x = max degree among vertices having an incomparable partner; some y works.
// Rule MM: x as in M (every such x tried? no: require ALL max-degree x to have a working y), y = max degree among partners of x (all ties tried? require some tie works / all ties work)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint16_t row;
static int n;
static long Lval(const row *a){ int d[16]; for(int v=0;v<n;v++) d[v]=__builtin_popcount(a[v]); long L=0;
  for(int u=0;u<n;u++) for(row f=a[u]&~((row)((2u<<u)-1)); f; f&=f-1){ int v=__builtin_ctz(f); int mn=d[u]<d[v]?d[u]:d[v];
    L+= n-2*mn+__builtin_popcount(a[u]&a[v]); } return L; }
static long shiftL(const row*g,int x,int y){ row h[16]; for(int i=0;i<n;i++) h[i]=g[i]; row bx=(row)~((1u<<x)|(1u<<y));
  row A=g[y]&~g[x]&bx; for(row f=A; f; f&=f-1){ int w=__builtin_ctz(f); h[y]&=~(1u<<w); h[w]&=~(1u<<y); h[x]|=1u<<w; h[w]|=1u<<x; } return Lval(h); }
static int clampi(int v,int lo,int hi){ return v<lo?lo:(v>hi?hi:v); }
static long formula(const row*g,int x,int y,const int*d){ row bx=(row)~((1u<<x)|(1u<<y)); row A=g[y]&~g[x]&bx, B=g[x]&~g[y]&bx, C=g[x]&g[y]&bx; int p=__builtin_popcount(A); int eps=(g[x]>>y)&1;
  long eAB=0; for(row f=A; f; f&=f-1){int a=__builtin_ctz(f); eAB+=__builtin_popcount(g[a]&B);}
  long dS=0; int dx=d[x],dy=d[y];
  for(row f=B; f; f&=f-1){int b=__builtin_ctz(f); dS+= (dx+p<d[b]?dx+p:d[b]) - (dx<d[b]?dx:d[b]);}
  for(row f=C; f; f&=f-1){int c=__builtin_ctz(f); dS+= (dx+p<d[c]?dx+p:d[c]) - (dx<d[c]?dx:d[c]) + (dy-p<d[c]?dy-p:d[c]) - (dy<d[c]?dy:d[c]);}
  for(row f=A; f; f&=f-1){int a=__builtin_ctz(f); dS+= (dx+p<d[a]?dx+p:d[a]) - (dy<d[a]?dy:d[a]);}
  if(eps){ int m1=dx+p<dy-p?dx+p:dy-p, m0=dx<dy?dx:dy; dS+=m1-m0; }
  return 3*eAB-2*dS; }
int main(int argc,char**argv){ n=atoi(argv[2]); char fn[256]; snprintf(fn,256,"%s/g%d.bin",argv[1],n); FILE*in=fopen(fn,"rb");
  long sh=getenv("SHARD")?atol(getenv("SHARD")):0, nsh=getenv("NSHARD")?atol(getenv("NSHARD")):1, rec=-1;
  row g[16]; long nt=0, fM=0, fMallx=0, fMM_any=0, fMM_all=0, formbad=0, shown=0;
  while(fread(g,2,n,in)==(size_t)n){ rec++; if(rec%nsh!=sh) continue; long L=Lval(g); int d[16]; for(int v=0;v<n;v++) d[v]=__builtin_popcount(g[v]);
    row inc[16]; int any=0; for(int x=0;x<n;x++){ inc[x]=0; for(int y=0;y<n;y++){ if(x==y)continue; row bx=(row)~((1u<<x)|(1u<<y)); if((g[y]&~g[x]&bx)&&(g[x]&~g[y]&bx)) inc[x]|=1u<<y; } if(inc[x]) any=1; }
    if(!any) continue; nt++;
    int maxd=-1; for(int x=0;x<n;x++) if(inc[x]&&d[x]>maxd) maxd=d[x];
    int okM=0, allx=1, mmany=0, mmall=1;
    for(int x=0;x<n;x++){ if(!inc[x]||d[x]!=maxd) continue; int okx=0; int my=-1; for(row f=inc[x];f;f&=f-1){int y=__builtin_ctz(f); if(d[y]>my)my=d[y];}
      for(row f=inc[x];f;f&=f-1){ int y=__builtin_ctz(f); long dl=shiftL(g,x,y)-L; long fo=formula(g,x,y,d); if(fo!=dl){formbad++;}
        if(dl>=0){okx=1;} if(d[y]==my){ if(dl>=0) mmany=1; else mmall=0; } }
      if(okx) okM=1; else allx=0; }
    if(!okM){ fM++; if(shown++<3){for(int i=0;i<n;i++)printf("%x ",g[i]);printf("\n");} } if(!allx) fMallx++; if(!mmany) fMM_any++; if(!mmall) fMM_all++;
  }
  printf("n=%d nonthr=%ld | M(some maxdeg x works)=fail %ld | every maxdeg x works: fail %ld | y=maxdeg partner: some works fail %ld, all work fail %ld | formula mismatches %ld\n",n,nt,fM,fMallx,fMM_any,fMM_all,formbad); }
