/* For every 2-edge-connected graph H on m vertices (graph6 on stdin, connected graphs; bridged ones skipped)
   and every vertex x, the weighted core score g_{H,x}(K) = sum over edges uv of H of
   | sum_{y closer to u} w(y) - sum_{y closer to v} w(y) |, with w = 1 everywhere except w(x) = 1+K.
   g(K) = sum_e |c_e + K s_e|, c_e = signed unweighted imbalance, s_e = +1/-1/0 (x closer to u / v / tie).
   Output: best value for each K = 0..KMAX (exact, integer K), and for the tail the best intercept for each slope.
   Lines: for K >= max|c_e| (<= m-2), g = sigma*K + beta. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAXN 16
#define KMAX 64
typedef unsigned int u32;
static int n; static u32 nb[MAXN]; static int d[MAXN][MAXN];
static int tin[MAXN],low[MAXN],timer_,nbr;
static void dfs(int v,int p){tin[v]=low[v]=timer_++;u32 m=nb[v];while(m){int w=__builtin_ctz(m);m&=m-1;if(w==p)continue;
 if(tin[w]>=0){if(tin[w]<low[v])low[v]=tin[w];}else{dfs(w,v);if(low[w]<low[v])low[v]=low[w];if(low[w]>tin[v])nbr++;}}}
static void dist(void){for(int s=0;s<n;s++){u32 seen=1u<<s,fr=1u<<s;for(int i=0;i<n;i++)d[s][i]=99;d[s][s]=0;int L=0;
 while(fr){L++;u32 nf=0;u32 f=fr;while(f){int x=__builtin_ctz(f);f&=f-1;nf|=nb[x];}nf&=~seen;seen|=nf;fr=nf;u32 g=nf;while(g){int x=__builtin_ctz(g);g&=g-1;d[s][x]=L;}}}}
int main(void){char line[256]; long best[KMAX+1]; char bestg[KMAX+1][40]; int bestx[KMAX+1];
 long bmax[200]; int has[200]; char tg[200][40]; int tx[200]; long cnt=0;
 for(int i=0;i<=KMAX;i++)best[i]=-1; for(int i=0;i<200;i++){has[i]=0;}
 int eu[200],ev[200];
 while(fgets(line,sizeof line,stdin)){line[strcspn(line,"\n")]=0;n=line[0]-63;memset(nb,0,sizeof nb);
  int bit=0;for(int j=1;j<n;j++)for(int i=0;i<j;i++){int c=line[1+bit/6]-63;if((c>>(5-bit%6))&1){nb[i]|=1u<<j;nb[j]|=1u<<i;}bit++;}
  for(int i=0;i<n;i++)tin[i]=-1;timer_=0;nbr=0;dfs(0,-1);if(nbr)continue; cnt++;
  dist(); int E=0; for(int u=0;u<n;u++){u32 m=nb[u]>>(u+1);while(m){int v=__builtin_ctz(m)+u+1;m&=m-1;eu[E]=u;ev[E]=v;E++;}}
  int c[200]; for(int e=0;e<E;e++){int a=0,b=0;for(int w=0;w<n;w++){if(d[eu[e]][w]<d[ev[e]][w])a++;else if(d[ev[e]][w]<d[eu[e]][w])b++;}c[e]=a-b;}
  for(int x=0;x<n;x++){int s[200];int sig=0;long beta=0;
   for(int e=0;e<E;e++){int du=d[eu[e]][x],dv=d[ev[e]][x];s[e]=du<dv?1:(dv<du?-1:0);
     if(s[e]){sig++;beta+=s[e]*c[e];}else beta+=abs(c[e]);}
   for(int K=0;K<=KMAX;K++){long g=0;for(int e=0;e<E;e++)g+=labs((long)c[e]+(long)K*s[e]);
     if(g>best[K]){best[K]=g;strncpy(bestg[K],line,39);bestx[K]=x;}}
   if(!has[sig]||beta>bmax[sig]){has[sig]=1;bmax[sig]=beta;strncpy(tg[sig],line,39);tx[sig]=x;}
  }}
 printf("m=%d twoedgeconnected=%ld\n",n,cnt);
 for(int K=0;K<=KMAX;K++)printf("K=%d best=%ld g6=%s x=%d\n",K,best[K],bestg[K],bestx[K]);
 for(int s=0;s<200;s++)if(has[s])printf("line sigma=%d beta=%ld g6=%s x=%d\n",s,bmax[s],tg[s],tx[s]);
 return 0;}
