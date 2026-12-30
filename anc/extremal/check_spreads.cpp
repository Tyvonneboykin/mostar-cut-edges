// every 2-edge-connected H (graph6 stdin), every distribution p of K pendants on V(H), 1<=K<=KM: W(H,1+p)=F(m,K) iff claimed
#include <bits/stdc++.h>
using namespace std; typedef unsigned u32;typedef long long ll;
#define PC __builtin_popcount
int m;vector<array<int,3>> E;int KM;
int main(int c,char**v){KM=atoi(v[1]);char ln[128];ll ok=0,badc=0,blocks=0,tests=0;map<string,ll> ty;
 while(fgets(ln,128,stdin)){m=ln[0]-63;vector<u32>N(m,0);int bt=0;for(int j=1;j<m;j++)for(int i=0;i<j;i++){if(((ln[1+bt/6]-63)>>(5-bt%6))&1){N[i]|=1u<<j;N[j]|=1u<<i;}bt++;}
  bool br=false;for(int i=0;i<m&&!br;i++)for(int j=i+1;j<m;j++)if(N[i]>>j&1){u32 se=1u<<i,fr=se;while(fr){u32 nf=0;for(int x=0;x<m;x++)if(fr>>x&1){u32 q=N[x];if(x==i)q&=~(1u<<j);if(x==j)q&=~(1u<<i);nf|=q;}nf&=~se;se|=nf;fr=nf;}if(!(se>>j&1)){br=true;break;}}
  if(br)continue;blocks++;ln[strcspn(ln,"\n")]=0;int d[16][16];
  for(int s=0;s<m;s++){u32 seen=1u<<s,fr=seen;int L=0;d[s][s]=0;while(fr){L++;u32 nf=0;for(int x=0;x<m;x++)if(fr>>x&1)nf|=N[x];nf&=~seen;seen|=nf;fr=nf;for(int x=0;x<m;x++)if(nf>>x&1)d[s][x]=L;}}
  vector<vector<signed char>> sg;for(int i=0;i<m;i++)for(int j=i+1;j<m;j++)if(N[i]>>j&1){vector<signed char> s(m);for(int y=0;y<m;y++)s[y]=(d[i][y]<d[j][y])-(d[i][y]>d[j][y]);sg.push_back(s);}
  int ne=sg.size();vector<int> base(ne);for(int e=0;e<ne;e++)for(int y=0;y<m;y++)base[e]+=sg[e][y];
  u32 U=0,all=(1u<<m)-1;for(int y=0;y<m;y++)if((N[y]|1u<<y)==all)U|=1u<<y;bool sp=PC(U)>=2;for(int y=0;y<m;y++)if(!(U>>y&1)&&N[y]!=U)sp=false;int a=PC(U),b=m-a;
  // exception: I_a independent, complete to A, A=K_a minus an edge
  u32 XI=0;for(int y=0;y<m;y++){u32 A=N[y],I=all&~A;if(PC(A)*2!=m)continue;bool f=true;for(int w=0;w<m;w++)if((I>>w&1)&&N[w]!=A)f=false;int miss=0;for(int w=0;w<m;w++)if(A>>w&1)miss+=PC(A&~N[w])-1;if(f&&miss==2)XI|=1u<<y;}
  for(int K=1;K<=KM;K++){ll F=0;for(int A1=2;A1<=m;A1++){int B=m-A1;F=max(F,(ll)A1*B*(B-1)+K*(m-1));if(B>=1)F=max(F,(ll)A1*((B-1)*(B-1+K)+abs(B-1-K)));}
   ll BK=b>=1?(ll)a*((b-1)*(b-1+K)+abs(b-1-K)):-1,AK=(ll)a*b*(b-1)+K*(m-1);
   vector<int>p(m,0);vector<int> t(base);
   function<void(int,int)> rec=[&](int i,int left){if(i==m-1){tests++;p[i]=left;ll W=0;for(int e=0;e<ne;e++)W+=abs(t[e]+sg[e][i]*left);
      u32 su=0;for(int y=0;y<m;y++)if(p[y])su|=1u<<y;bool cl=false;string T;
      if(sp){if(!(su&U)){ if(BK==F&&(PC(su)==1||K<=b-1)){cl=true;T="independent side";} }
        else if(!(su&~U)){ if(AK==F&&PC(su)==1){cl=true;T="one clique vertex";} }
        else if(a==2&&b==5&&K<=3&&PC(su&U)==1){cl=true;T="mixed m=7";}}
      if(PC(su)==1&&(su&XI)&&K>=(m/2)*(m/2-1)&&(m>4||K>=4)){cl=true;T="exception";}
      if(W>F||(W==F)!=cl){badc++;if(badc<10){printf("BAD %s K=%d W=%lld F=%lld cl=%d p=",ln,K,W,F,cl);for(int y:p)printf("%d ",y);puts("");}}
      else if(cl){ok++;ty[T+" m="+to_string(m)]++;}
      p[i]=0;return;}
     for(int z=0;z<=left;z++){p[i]=z;for(int e=0;e<ne;e++)t[e]+=sg[e][i]*z;rec(i+1,left-z);for(int e=0;e<ne;e++)t[e]-=sg[e][i]*z;}p[i]=0;};
   rec(0,K);}
 }
 printf("blocks %lld, weightings %lld, maximal %lld, mismatches %lld\n",blocks,tests,ok,badc);for(auto&q:ty)printf("   %s: %lld\n",q.first.c_str(),q.second);}
