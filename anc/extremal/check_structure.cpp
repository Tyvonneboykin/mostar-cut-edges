// For every connected graph H (graph6 on stdin), x, 1<=K<=Kmax: 
// (1) if W==F: is (H,x) in the claimed list?  (2) if W == bound of Lemma 3.4 for the chosen order: is H in the claimed families?
#include <bits/stdc++.h>
using namespace std; typedef long long ll; typedef unsigned u32;
#define PC __builtin_popcount
int main(int c,char**v){int KM=atoi(v[1]);char ln[128];map<string,ll> cnt;
 while(fgets(ln,128,stdin)){int m=ln[0]-63;vector<u32>N(m,0);int bt=0;for(int j=1;j<m;j++)for(int i=0;i<j;i++){if(((ln[1+bt/6]-63)>>(5-bt%6))&1){N[i]|=1u<<j;N[j]|=1u<<i;}bt++;}
  ln[strcspn(ln,"\n")]=0;int d[16][16];
  for(int s=0;s<m;s++){u32 seen=1u<<s,fr=seen;int L=0;d[s][s]=0;while(fr){L++;u32 nf=0;for(int x=0;x<m;x++)if(fr>>x&1)nf|=N[x];nf&=~seen;seen|=nf;fr=nf;for(int x=0;x<m;x++)if(nf>>x&1)d[s][x]=L;}}
  // bridgeless?
  bool br=false;for(int i=0;i<m&&!br;i++)for(int j=i+1;j<m;j++)if(N[i]>>j&1){u32 se=1u<<i,fr=se;while(fr){u32 nf=0;for(int x=0;x<m;x++)if(fr>>x&1){u32 q=N[x];if(x==i)q&=~(1u<<j);if(x==j)q&=~(1u<<i);nf|=q;}nf&=~se;se|=nf;fr=nf;}if(!(se>>j&1)){br=true;break;}}
  int fm=0;for(int q=1;q<m;q++)fm=max(fm,q*(m-q)*(m-q-1));u32 all=(1u<<m)-1;
  for(int x=0;x<m;x++){int ecc=0;u32 L[17]={0};for(int y=0;y<m;y++){ecc=max(ecc,d[x][y]);L[d[x][y]]|=1u<<y;}
   // family G(a,b,q): I = nonneighbours of x incl x, independent, complete to A; J on A = K_{a-q} v Kbar_q
   u32 A=N[x],I=all&~A;int a=PC(A),b=m-a,q=0;bool fam=true;for(int y=0;y<m;y++)if(I>>y&1)if(N[y]!=A)fam=false;
   if(fam){u32 nu=0;for(int u=0;u<m;u++)if(A>>u&1)if((A&~N[u])!=(1u<<u))nu|=1u<<u;q=max(1,PC(nu));for(int u=0;u<m;u++)if(nu>>u&1)if(N[u]&nu)fam=false;}
   bool split=fam&&(q==1||b==1);
   // e=3 family: A clique, T complete to A, T,R indep, R-T disjoint union of complete bipartite
   bool f3=ecc==3;if(f3){u32 T=L[2],R=L[3];for(int u=0;u<m;u++){if(A>>u&1){if((N[u]|1u<<u)!=(A|T|1u<<x))f3=false;}if((T>>u&1)&&(N[u]&T))f3=false;if((R>>u&1)&&(N[u]&R))f3=false;}
    for(int u=0;u<m;u++)for(int w=0;w<m;w++)if((R>>u&1)&&(R>>w&1)&&(N[u]&N[w])&&N[u]!=N[w])f3=false;}
   bool edgeless=true;for(int u=0;u<m;u++)if((A>>u&1)&&(N[u]&A))edgeless=false;
   for(int K=1;K<=KM;K++){ll W=0;for(int u=0;u<m;u++)for(int w=u+1;w<m;w++)if(N[u]>>w&1){int t=0;for(int y=0;y<m;y++){int z=(y==x)?1+K:1;if(d[u][y]<d[w][y])t+=z;else if(d[u][y]>d[w][y])t-=z;}W+=abs(t);}
    ll F=0;for(int A1=2;A1<=m;A1++){int B=m-A1;F=max(F,(ll)A1*B*(B-1)+K*(m-1));if(B>=1)F=max(F,(ll)A1*((B-1)*(B-1+K)+abs(B-1-K)));}
    char s[300];
    if(W>F&&!(br&&m<=4)){sprintf(s,"ERROR W>F %s",ln);cnt[s]++;}
    if(W==F){bool exc=fam&&q==2&&a==b&&K>=a*(a-1)&&(m>4||K>=4);
      if(split){sprintf(s,"max: complete split%s",br?" (with bridges)":"");cnt[s]++;}
      else if(exc)cnt["max: exception S_{a,a}-e"]++;
      else {sprintf(s,"UNEXPECTED MAX m=%d K=%d %s x=%d br=%d",m,K,ln,x,br);cnt[s]++;}}
    else {if(split&&0)cnt["split nonmax"]++; if(fam&&q==2&&a==b&&K>=a*(a-1)&&(m>4||K>=4)){sprintf(s,"UNEXPECTED NONMAX exc m=%d K=%d",m,K);cnt[s]++;}}
    // Lemma 3.4 with the order: key d-K*lam, ties: layers>=2 by decreasing lam, then x, then L1
    vector<int> o(m);iota(o.begin(),o.end(),0);auto key=[&](int y){return PC(N[y])-K*d[x][y];};auto rk=[&](int y){int l=d[x][y];return l>=2?-l:(l==0?0:1);};
    stable_sort(o.begin(),o.end(),[&](int p,int r){if(key(p)!=key(r))return key(p)<key(r);return rk(p)<rk(r);});
    vector<int>pos(m);for(int i=0;i<m;i++)pos[o[i]]=i;ll Phi=0;
    for(int i=0;i<m;i++){u32 lat=0;for(int j=0;j<m;j++)if((N[i]>>j&1)&&pos[j]>pos[i])lat|=1u<<j;int l=d[x][i];u32 nr=0,fa=0,ef=0;
      for(int j=0;j<m;j++)if(N[i]>>j&1){if(d[x][j]==l-1&&(lat>>j&1))nr|=1u<<j;if(d[x][j]==l+1){if(lat>>j&1)fa|=1u<<j;else ef|=1u<<j;}}
      int p=PC(lat),r=PC(nr);ll S=0;for(int qq=1;qq<=p;qq++)S+=max(0,3*qq-m-1);int mu=0;for(int g=0;g<m;g++)for(int h=g+1;h<m;h++)if((nr>>g&1)&&(nr>>h&1)&&!(N[g]>>h&1))mu++;
      Phi+=K*(r-PC(fa))-S-mu-2*r*PC(ef);}
    if(W>fm+Phi){sprintf(s,"ERROR Lemma3.4 %s",ln);cnt[s]++;}
    if(W==fm+Phi){ if(fam&&q<a+0) cnt["eq3.4: family G(a,b,q), J with edge or a=1.."]++; else if(fam&&q==1)cnt["eq3.4: a=1"]++; else if(f3)cnt["eq3.4: ecc 3 family"]++; else if(edgeless&&m<=5)cnt["eq3.4: L1 edgeless, m<=5"]++; else {sprintf(s,"UNEXPECTED EQ3.4 m=%d K=%d %s x=%d ecc=%d",m,K,ln,x,ecc);cnt[s]++;}}
    if(W==F&&m>=5&&W!=fm+Phi){sprintf(s,"MAX BUT NOT EQ3.4 m=%d K=%d %s x=%d",m,K,ln,x);cnt[s]++;}
   }}}
 int k=0;for(auto&p:cnt){printf("%s: %lld\n",p.first.c_str(),p.second);if(++k>25)break;}}
