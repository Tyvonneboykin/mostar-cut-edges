// annealing over ALL configurations (not only those from graphs): is f+Theta<=F ?
#include "theta.h"
static uint64_t s0,s1;static inline uint64_t rn(){uint64_t x=s0,y=s1;s0=y;x^=x<<23;s1=x^y^(x>>17)^(y>>26);return s1+y;}
static double ru(){return (rn()>>11)*(1.0/9007199254740992.0);}
int main(int c,char**v){m=atoi(v[1]);K=atol(v[2]);int runs=atoi(v[3]);long it=atol(v[4]);int deep=c>5?atoi(v[5]):0;s0=m*1000003+K*17+7;s1=0x9E3779B97F4A7C15ULL;for(int i=0;i<20;i++)rn();initS();long f=fm(),F=Fv(),gb=-1e15;int bl[64];U bA[64],bo[64];
 for(int q=0;q<runs;q++){int lay[64];U A[64]={0},o[64]={0};int E=deep?3+rn()%2:1+rn()%4;for(int i=1;i<m;i++)lay[i]=1+rn()%E;
  if(deep)for(int e=1;e<=3;e++)lay[e]=e;
  U L[8];
  #define LAYS memset(L,0,sizeof L);for(int i=1;i<m;i++)L[lay[i]]|=1ULL<<i;
  LAYS; double p=ru(),p2=ru();for(int i=1;i<m;i++){for(int j=1;j<m;j++){if(lay[j]==lay[i]-1&&ru()<p)A[i]|=1ULL<<j;if(lay[j]==lay[i]&&j<i&&ru()<p2)o[i]|=1ULL<<j;}}
  long cur=Theta(lay,A,o);double T0=m*1.5+K,T1=.3;
  for(long z=0;z<it;z++){double T=T0*pow(T1/T0,(double)z/it);int l2[64];U A2[64],o2[64];memcpy(l2,lay,sizeof lay);memcpy(A2,A,sizeof A);memcpy(o2,o,sizeof o);
   double w=ru();int i=1+rn()%(m-1),j=1+rn()%(m-1);
   if(w<.35){if(lay[i]>=2){U t=L[lay[i]-1];if(t){int k=rn()%PC(t);while(k--)t&=t-1;A[i]^=t&-t;}}}
   else if(w<.6){if(i<j){int t=i;i=j;j=t;}if(i!=j&&lay[i]==lay[j])o[i]^=1ULL<<j;}
   else if(w<.8&&i!=j){ // i becomes clone of j
     for(int k=1;k<m;k++){A[k]&=~(1ULL<<i);o[k]&=~(1ULL<<i);if(A[k]>>j&1)A[k]|=1ULL<<i;}lay[i]=lay[j];A[i]=A[j];o[i]=0;int ad=ru()<.7;
     for(int k=1;k<m;k++)if(k!=i&&k!=j){int aj=(k<j?o[j]>>k&1:o[k]>>j&1);if(aj){if(k<i)o[i]|=1ULL<<k;else o[k]|=1ULL<<i;}}if(ad){if(j<i)o[i]|=1ULL<<j;else o[j]|=1ULL<<i;}}
   else {int nl=1+rn()%4;for(int k=1;k<m;k++){A[k]&=~(1ULL<<i);o[k]&=~(1ULL<<i);}lay[i]=nl;A[i]=0;o[i]=0;if(nl>1)A[i]=L[nl-1]&~(1ULL<<i);if(ru()<.5)for(int k=1;k<m;k++)if(lay[k]==nl+1&&ru()<.7)A[k]|=1ULL<<i;}
   int ok=1;if(deep){LAYS;ok=L[1]&&L[2]&&L[3]&&1;if(ok){int g=0;for(int k=1;k<m;k++)if(lay[k]==3&&A[k])g=1;ok=g;}}
   long nw=Theta(lay,A,o);if(ok&&(nw>=cur||ru()<exp((nw-cur)/T)))cur=nw;else{memcpy(lay,l2,sizeof lay);memcpy(A,A2,sizeof A);memcpy(o,o2,sizeof o);}
   LAYS;if(cur>gb){gb=cur;memcpy(bl,lay,sizeof lay);memcpy(bA,A,sizeof A);memcpy(bo,o,sizeof o);}}}
 int cnt[8]={0};for(int i=1;i<m;i++)cnt[bl[i]]++;printf("m%d K%ld F=%ld best=%ld gap=%ld layers %d %d %d %d %s\n",m,K,F,f+gb,F-f-gb,cnt[1],cnt[2],cnt[3],cnt[4],f+gb>F?"VIOL":"");}
