// For every connected graph on m vertices (file g<m>.bin from main/gen.c), every root x and 0 <= K <= 2m+6:
// checks W(H,x,K) <= f(m)+Theta(C) <= F(m,K) for the configuration C of Lemma 3.5.
#include "theta.h"
typedef uint16_t row;
int main(int c,char**v){m=atoi(v[1]);initS();char fn[64];sprintf(fn,"g%d.bin",m);FILE*fp=fopen(fn,"rb");row a[16];long n=0,b1=0,b2=0,b0=0;long f=fm();long Fk[64];int KM=2*m+6;for(K=0;K<=KM;K++)Fk[K]=Fv();
 while(fread(a,2,m,fp)==m)for(int x=0;x<m;x++){
  // relabel x->0
  row g[16];for(int i=0;i<m;i++)g[i]=a[i];if(x){for(int i=0;i<m;i++){int p=g[i]&1,q=g[i]>>x&1;g[i]=(g[i]&~(1|1<<x))|q|p<<x;}row t=g[0];g[0]=g[x];g[x]=t;}
  int l[16];row seen=1,fr=1;l[0]=0;int L=0;while(fr){row nx=0;for(row t=fr;t;t&=t-1)nx|=g[__builtin_ctz(t)];fr=nx&~seen;seen|=nx;L++;for(row t=fr;t;t&=t-1)l[__builtin_ctz(t)]=L;}
  if(seen!=(1<<m)-1)break;
  int d[16];static int D[16][16];for(int i=0;i<m;i++){d[i]=__builtin_popcount(g[i]);memset(D[i],-1,64);D[i][i]=0;row s=1<<i,h=s;int k=0;while(h){row nx=0;for(row t=h;t;t&=t-1)nx|=g[__builtin_ctz(t)];h=nx&~s;s|=nx;k++;for(row t=h;t;t&=t-1)D[i][__builtin_ctz(t)]=k;}}
  for(K=0;K<=KM;K++){
   long W=0;for(int u=0;u<m;u++)for(int w=u+1;w<m;w++)if(g[u]>>w&1){long s=0;for(int z=0;z<m;z++)s+=((D[z][w]-D[z][u]))*(z==0?1+K:1);W+=labs(s);}
   // order by d-K*lay ; pos descending index: later vertex gets smaller index => out[i] contains j<i. relabel non-root by order (last=1)
   int ord[16];for(int i=0;i<m;i++)ord[i]=i;for(int i=1;i<m;i++){int y=ord[i],j=i;while(j&&(d[ord[j-1]]-K*l[ord[j-1]]<d[y]-K*l[y])){ord[j]=ord[j-1];j--;}ord[j]=y;}
   // ord[0]=latest. 
   int pos[16];for(int i=0;i<m;i++)pos[ord[i]]=i;
   int id[16],cnt=1;for(int i=0;i<m;i++)if(ord[i]!=0)id[ord[i]]=cnt++;
   int lay[64];U A[64]={0},out[64]={0};
   for(int i=1;i<m;i++){lay[id[i]]=l[i];for(int j=1;j<m;j++)if((g[i]>>j&1)&&pos[j]<pos[i]){if(l[j]==l[i])out[id[i]]|=1ULL<<id[j];else if(l[j]==l[i]-1)A[id[i]]|=1ULL<<id[j];}}
   long T=Theta(lay,A,out);n++;if(W>f+T)b1++;if(f+T>Fk[K]){b2++;if(b2<4)printf("cfg>F m%d K%d\n",m,(int)K);}if(W>Fk[K])b0++;}}
 printf("m=%d checked %ld  W>f+Theta:%ld  f+Theta>F:%ld W>F:%ld\n",m,n,b1,b2,b0);}
