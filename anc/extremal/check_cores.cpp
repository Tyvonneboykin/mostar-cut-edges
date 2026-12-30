// stdin graph6: list every (H,x,K), 1<=K<=KM, H 2-edge-connected, with W(H,x,K)=F(m,K); classify
#include <bits/stdc++.h>
using namespace std;typedef unsigned u32;typedef long long ll;
#define PC __builtin_popcount
int main(int c,char**v){int KM=atoi(v[1]);char ln[64];map<string,ll>cnt;ll blocks=0;static int F[65];int Fm=0;
 while(fgets(ln,64,stdin)){int m=ln[0]-63;if(Fm!=m){Fm=m;for(int K=1;K<=KM;K++){F[K]=0;for(int a=2;a<=m;a++){int b=m-a;F[K]=max(F[K],a*b*(b-1)+K*(m-1));if(b)F[K]=max(F[K],a*((b-1)*(b-1+K)+abs(b-1-K)));}}}
  u32 N[12]={0};int bt=0;for(int j=1;j<m;j++)for(int i=0;i<j;i++){if(((ln[1+bt/6]-63)>>(5-bt%6))&1){N[i]|=1u<<j;N[j]|=1u<<i;}bt++;}
  signed char sg[12][64];int base[64],ne=0;u32 lay[12][12];memset(lay,0,sizeof lay);
  for(int s=0;s<m;s++){u32 se=1u<<s,f=se;int L=0;lay[s][0]=f;while(f){u32 nf=0,g=f;while(g){int x=__builtin_ctz(g);g&=g-1;nf|=N[x];}nf&=~se;se|=nf;f=nf;if(f)lay[s][++L]=f;}}
  bool br=false;
  for(int i=0;i<m&&!br;i++)for(int j=i+1;j<m;j++)if(N[i]>>j&1){u32 ci=0,cj=0;for(int L=0;L+1<m;L++){ci|=lay[i][L]&lay[j][L+1];cj|=lay[j][L]&lay[i][L+1];}
    if(PC(ci)+PC(cj)==m){bool cross=false;for(int y=0;y<m;y++)if(ci>>y&1){u32 t=N[y]&cj;if(y==i)t&=~(1u<<j);if(t){cross=true;break;}}if(!cross){br=true;break;}}
    for(int y=0;y<m;y++)sg[y][ne]=(ci>>y&1)-(cj>>y&1);base[ne]=PC(ci)-PC(cj);ne++;}
  if(br)continue;blocks++;
  for(int x=0;x<m;x++)for(int K=1;K<=KM;K++){int W=0;for(int e=0;e<ne;e++)W+=abs(base[e]+K*sg[x][e]);
   if(W>=F[K]){u32 A=N[x],I=((1u<<m)-1)&~A;int a=PC(A);bool f=true;int miss=0;for(int y=0;y<m;y++){if((I>>y&1)&&N[y]!=A)f=false;if(A>>y&1)miss+=PC(A&~N[y])-1;}
    string t=W>F[K]?"ABOVE F!!":f&&miss==0?"split, x independent, a="+to_string(a):f&&miss==2&&2*a==m&&K>=a*(a-1)?"exception, a="+to_string(a)+" K="+to_string(K):string("OTHER ")+ln;cnt[t]++;}}
 }
 printf("blocks %lld\n",blocks);for(auto&p:cnt)printf("  %s: %lld\n",p.first.c_str(),p.second);}
