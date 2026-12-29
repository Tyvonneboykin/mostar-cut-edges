// Mostar index scorer used for the n = 12 run (identical to the C embedded in mostar_v4_multi_cell.py).
// Reads graph6 on stdin; prints one summary line, or 'Mo graph6' per graph with -v.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint32_t set;
static int n; static set adj[32]; static int d[32][32];
static void parse(const char *s){
  n=s[0]-63; memset(adj,0,sizeof adj); const char *p=s+1; int bit=5, c=*p-63;
  for(int j=1;j<n;j++) for(int i=0;i<j;i++){
    if(bit<0){p++; c=*p-63; bit=5;}
    if((c>>bit)&1){adj[i]|=1u<<j; adj[j]|=1u<<i;} bit--; }
}
static int apsp(void){ int conn=1;
  for(int s=0;s<n;s++){ set seen=1u<<s, fr=1u<<s; int dist=0;
    for(int v=0;v<n;v++) d[s][v]=99; d[s][s]=0;
    while(fr){ set nx=0; dist++;
      for(set f=fr;f;f&=f-1) nx|=adj[__builtin_ctz(f)];
      nx&=~seen; seen|=nx; fr=nx;
      for(set f=nx;f;f&=f-1) d[s][__builtin_ctz(f)]=dist; }
    if(__builtin_popcount(seen)!=n) conn=0; }
  return conn; }
static long mo(void){ long t=0;
  for(int u=0;u<n;u++) for(set f=adj[u]&~((2u<<u)-1);f;f&=f-1){ int v=__builtin_ctz(f), a=0, b=0;
    for(int w=0;w<n;w++){ if(d[u][w]<d[v][w]) a++; else if(d[v][w]<d[u][w]) b++; }
    t+= a>b?a-b:b-a; }
  return t; }
static long bound(int n){ long best=0; for(int b=0;b<=n;b++){ long v=(long)b*(b-1)*(n-b); if(v>best) best=v; } return best; }
int main(int argc,char**argv){
  int verbose = argc>1 && !strcmp(argv[1],"-v");
  char line[256], bestg[256]="", over[256]=""; long best=-1,cnt=0,tot=0,disc=0,nover=0;
  while(fgets(line,sizeof line,stdin)){
    line[strcspn(line,"\n")]=0; if(!line[0]) continue; parse(line);
    if(!apsp()){disc++; continue;}
    long m=mo(); tot++;
    if(verbose) printf("%ld %s\n",m,line);
    if(m>bound(n)){ nover++; if(!over[0]) strcpy(over,line); }
    if(m>best){best=m;cnt=1;strcpy(bestg,line);} else if(m==best) cnt++;
  }
  if(!verbose) printf("graphs=%ld maxMo=%ld count=%ld bound=%ld over=%ld overex=%s disconnected=%ld example=%s\n",
                      tot,best,cnt,bound(n),nover,over[0]?over:"-",disc,bestg[0]?bestg:"-");
  return 0; }
