/* For graph6 input (connected graphs), group by k = number of bridges and print ALL graphs
   attaining the max Mo for each k (cap 500). Mo strict-inequality definition. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAXN 32
typedef unsigned int u32;
static int n; static u32 nb[MAXN]; static int d[MAXN][MAXN];
static int tin[MAXN],low[MAXN],timer_,nbr;
static void dfs(int v,int p){tin[v]=low[v]=timer_++;u32 m=nb[v];while(m){int w=__builtin_ctz(m);m&=m-1;if(w==p)continue;
 if(tin[w]>=0){if(tin[w]<low[v])low[v]=tin[w];}else{dfs(w,v);if(low[w]<low[v])low[v]=low[w];if(low[w]>tin[v])nbr++;}}}
static void dist(void){for(int s=0;s<n;s++){u32 seen=1u<<s,fr=1u<<s;for(int i=0;i<n;i++)d[s][i]=99;d[s][s]=0;int L=0;
 while(fr){L++;u32 nf=0;u32 f=fr;while(f){int x=__builtin_ctz(f);f&=f-1;nf|=nb[x];}nf&=~seen;seen|=nf;fr=nf;u32 g=nf;while(g){int x=__builtin_ctz(g);g&=g-1;d[s][x]=L;}}}}
#define CAP 500
int main(void){char line[256];long mx[MAXN*MAXN];int cnt[MAXN*MAXN];static char ex[MAXN*MAXN][CAP][40];
 for(int i=0;i<MAXN*MAXN;i++){mx[i]=-1;cnt[i]=0;}
 while(fgets(line,sizeof line,stdin)){line[strcspn(line,"\n")]=0;n=line[0]-63;memset(nb,0,sizeof nb);
  int bit=0;for(int j=1;j<n;j++)for(int i=0;i<j;i++){int c=line[1+bit/6]-63;if((c>>(5-bit%6))&1){nb[i]|=1u<<j;nb[j]|=1u<<i;}bit++;}
  for(int i=0;i<n;i++)tin[i]=-1;timer_=0;nbr=0;dfs(0,-1);int k=nbr;
  dist();long mo=0;for(int u=0;u<n;u++){u32 m=nb[u]>>(u+1);while(m){int v=__builtin_ctz(m)+u+1;m&=m-1;int a=0,b=0;
   for(int w=0;w<n;w++){if(d[u][w]<d[v][w])a++;else if(d[v][w]<d[u][w])b++;}mo+=abs(a-b);}}
  if(mo>mx[k]){mx[k]=mo;cnt[k]=0;}
  if(mo==mx[k]){if(cnt[k]<CAP)strncpy(ex[k][cnt[k]],line,39);cnt[k]++;}}
 for(int k=0;k<MAXN*MAXN;k++)if(mx[k]>=0){printf("n=%d k=%d max=%ld count=%d\n",n,k,mx[k],cnt[k]);for(int i=0;i<cnt[k]&&i<CAP;i++)printf("  %s\n",ex[k][i]);}
 return 0;}
