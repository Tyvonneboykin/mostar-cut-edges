// simulated annealing: maximise W(H,1+K e_x) (mode 0) or relaxed Phi (mode 1), root x=0; mode +2: require ecc(x)>=3 ; exact scoring
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
typedef uint64_t U;
static int m;static long K;static U a[64];static int ecc;
static uint64_t s_[2];static inline uint64_t rn(){uint64_t x=s_[0],y=s_[1];s_[0]=y;x^=x<<23;s_[1]=x^y^(x>>17)^(y>>26);return s_[1]+y;}
static double ru(){return (rn()>>11)*(1.0/9007199254740992.0);}
static long F(int m,long K,int amin,char*w){long b=-1;for(int a=amin;a<=m;a++){int q=m-a;long A=(long)a*q*(q-1)+K*(m-1);if(A>b){b=A;if(w)sprintf(w,"A%d",a);}if(q>=1){long B=(long)a*((q-1)*(q-1+K)+labs(q-1-K));if(B>b){b=B;if(w)sprintf(w,"B%d",a);}}}return b;}
static long W(){static int d[64][64];U all=m==64?~0ULL:(1ULL<<m)-1;static U ball[64][64];int D[64];
 for(int s=0;s<m;s++){U seen=1ULL<<s,fr=seen;int k=0;ball[s][0]=seen;while(1){U nx=0;for(U t=fr;t;t&=t-1)nx|=a[__builtin_ctzll(t)];fr=nx&~seen;if(!fr)break;seen|=fr;ball[s][++k]=seen;}if(seen!=all)return -1;D[s]=k;}
 int mx=0;for(int s=0;s<m;s++)if(D[s]>mx)mx=D[s];for(int s=0;s<m;s++)for(int k=D[s]+1;k<=mx;k++)ball[s][k]=all;
 ecc=D[0];long tot=0;
 // n_u-n_v = sum_w (d(v,w)-d(u,w)) for adjacent u,v = tr_w(v)-tr_w(u)
 long tr[64];for(int s=0;s<m;s++){long t=0;for(int k=0;k<mx;k++){U o=all&~ball[s][k];t+=__builtin_popcountll(o)+((o&1)?K:0);}tr[s]=t;}
 for(int u=0;u<m;u++)for(U t=a[u]>>u>>1<<u<<1;t;t&=t-1){int v=__builtin_ctzll(t);tot+=labs(tr[u]-tr[v]);}
 return tot;}
static long Phi(){U all=(1ULL<<m)-1;int l[64];U seen=1,fr=1;l[0]=0;int L=0;while(1){U nx=0;for(U t=fr;t;t&=t-1)nx|=a[__builtin_ctzll(t)];fr=nx&~seen;if(!fr)break;L++;seen|=fr;for(U t=fr;t;t&=t-1)l[__builtin_ctzll(t)]=L;}
 if(seen!=all)return -1;ecc=L;long s=0;for(int u=0;u<m;u++)for(U t=a[u]>>u>>1<<u<<1;t;t&=t-1){int v=__builtin_ctzll(t);U C=a[u]&a[v],P=(a[u]&~a[v]&~(1ULL<<v))|1ULL<<u,Q=(a[v]&~a[u]&~(1ULL<<u))|1ULL<<v;int sg=(l[u]<l[v])-(l[v]<l[u]);
  s+=labs((long)__builtin_popcountll(P&~1ULL)-__builtin_popcountll(Q&~1ULL)+(K+1)*sg)+__builtin_popcountll(all&~(C|P|Q|1ULL));}return s;}
int main(int c,char**v){m=atoi(v[1]);K=atol(v[2]);int mode=atoi(v[3]);int runs=atoi(v[4]);long it=atol(v[5]);s_[0]=atol(v[6])*7919+m*1000003+K*17+1;s_[1]=0x9E3779B97F4A7C15ULL;for(int i=0;i<20;i++)rn();
 char w[16];long f=F(m,K,m>=5?1:2,w);long gb=-1;U gg[64];int ge=0;
 for(int r=0;r<runs;r++){double p=0.1+0.85*ru();
  do{memset(a,0,sizeof a);if(mode&2){for(int i=1;i<m;i++){int lay=i<=1?1:(i==2?2:(i==3?3:0));(void)lay;}for(int i=1;i<4;i++){a[i]|=1ULL<<(i-1);a[i-1]|=1ULL<<i;}for(int i=4;i<m;i++){int j=1+rn()%(i-1);a[i]|=1ULL<<j;a[j]|=1ULL<<i;}}
   else for(int i=0;i<m;i++)for(int j=i+1;j<m;j++)if(ru()<p){a[i]|=1ULL<<j;a[j]|=1ULL<<i;}}while((mode&1?Phi():W())<0);
  long cur=mode&1?Phi():W();double T0=m*1.5+K,T1=0.4;
  for(long q=0;q<it;q++){double T=T0*pow(T1/T0,(double)q/it);U sv[64];memcpy(sv,a,sizeof(U)*m);
   int nk=ru();nk=1;double z=ru();
   if(z<0.6){if(ru()<.2)nk=2;for(int k=0;k<nk;k++){int i=rn()%m,j=rn()%(m-1);if(j>=i)j++;a[i]^=1ULL<<j;a[j]^=1ULL<<i;}}
   else if(z<0.8){// make i a clone of j
     int i=rn()%m,j=rn()%(m-1);if(j>=i)j++;U nb=a[j]&~(1ULL<<i);int adj=ru()<.5;for(int k=0;k<m;k++)a[k]&=~(1ULL<<i);if(adj)nb|=1ULL<<j;else nb&=~(1ULL<<j);a[i]=nb;for(U t=nb;t;t&=t-1)a[__builtin_ctzll(t)]|=1ULL<<i;}
   else {// move edge endpoint
     int i=rn()%m;if(a[i]){U t=a[i];int k=rn()%__builtin_popcountll(t);while(k--)t&=t-1;int j=__builtin_ctzll(t);int n=rn()%m;if(n!=i&&!(a[i]>>n&1)){a[i]^=1ULL<<j|1ULL<<n;a[j]^=1ULL<<i;a[n]^=1ULL<<i;}}}
   long nw=mode&1?Phi():W();if(nw>=0&&(mode&2)&&ecc<3)nw=-1;
   if(nw>=0&&(nw>=cur||ru()<exp((nw-cur)/T)))cur=nw;else memcpy(a,sv,sizeof(U)*m);
   if(cur>gb){gb=cur;memcpy(gg,a,sizeof gg);ge=ecc;}}}
 memcpy(a,gg,sizeof a);if(mode&1)Phi();else W();
 printf("m%d K%ld mode%d F=%ld(%s) best=%ld gap=%ld ecc=%d deg:",m,K,mode,f,w,gb,f-gb,ecc);for(int i=0;i<m;i++)printf(" %d",__builtin_popcountll(a[i]));printf(gb>f?" VIOL ":" ");if(gb>f||(mode&2)){for(int i=0;i<m;i++)for(int j=i+1;j<m;j++)if(a[i]>>j&1)printf("%d-%d,",i,j);}puts("");}
