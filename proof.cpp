// Exhaustive decision procedure for selected even cyclic groups.
// Example g++ -std=c++17 -O3 -DMODULUS=144 -DSIZE=13 proof.cpp -o proof
// Run for each s from ceil(SIZE/2) to SIZE-2. Smaller odd classes
// cannot give enough odd differences for the parameters in this study.
#ifndef MODULUS
#define MODULUS 144
#endif
#ifndef SIZE
#define SIZE 13
#endif
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
using U=unsigned long long;
using Wide=__uint128_t;
constexpr int H=MODULUS/2;
constexpr U full=(1ULL<<(H/2))-1;
U bit[H][H],anybit[H][H];
int mul[H][H],A[13],B[13],s,h,gap;
vector<int> maps[H][H];
long long countA=0,countB=0,leaves=0;
inline int dist(int x,int y){int d=abs(x-y);return min(d,H-d);}
// Is A lexicographically smallest among all normalized images?
bool canonical(int m){
 for(int i=0;i<m;i++)for(int j=0;j<m;j++)if(i!=j){
  int d=(A[j]-A[i]+H)%H;
  for(int u:maps[gap][d]){
   if(!i && u==1)continue;
   int a[13],k=0;
   for(int l=0;l<m;l++)if(l!=i&&l!=j){
    int r=mul[u][(A[l]-A[i]+H)%H];
    if(r<A[2])return false;
    a[k++]=r;
   }
   sort(a,a+k);
   if(lexicographical_compare(a,a+k,A+2,A+m))return false;
  }
 }
 return true;
}
void oddCheck(){
 ++countB;
 // Odd differences indexed by t for 2t+1. If B is shifted by b,
 // B-A moves by b. Negation is t -> H-1-t.
 Wide f=0,r=0,all=(Wide(1)<<H)-1;
 for(int i=0;i<s;i++)for(int j=0;j<h;j++){
  int t=(B[j]-A[i]+H)%H;
  f|=Wide(1)<<t;r|=Wide(1)<<(H-1-t);
 }
 if(__builtin_popcountll(f)+__builtin_popcountll(f>>64)<(H+1)/2)return;
 for(int b=0;b<H;b++){
  if((f|r)==all){
   cout<<"COVER FOUND ";
   for(int i=0;i<s;i++)cout<<2*A[i]<<" ";
   for(int i=0;i<h;i++)cout<<2*((B[i]+b)%H)+1<<" ";
   cout<<endl;exit(1);
  }
  f=((f<<1)&all)|(f>>(H-1));r=(r>>1)|((r&1)<<(H-1));
 }
}
void smaller(int m,int start,U seen,int spare){
 if(m==h){if(seen==full)oddCheck();return;}
 for(int x=start;x<=H-(h-m);x++){
  if(m>=2&&x==B[1])continue;
  int left=spare;U z=seen;
  for(int i=0;i<m;i++){
   U b=anybit[x][B[i]];
   if((z&b)&&--left<0)break;
   z|=b;
  }
  if(left>=0){B[m]=x;smaller(m+1,x+1,z,left);}
 }
}
void larger(int m,int start,U seen,int spare){
 if(m==s){
  leaves++;
  if(!canonical(m))return;
  countA++;
  U holes=full^seen;
  B[0]=0;
  // If a difference is missing, B must have this pair after translation.
  if(holes){
   B[1]=64-__builtin_clzll(holes);
   smaller(2,1,seen|anybit[0][B[1]],spare);
  }else smaller(1,1,seen,spare);
  return;
 }
 for(int x=start;x<=H-gap*(s-m);x++){
  int left=spare;U z=seen;
  for(int i=0;i<m;i++){
   U b=bit[x][A[i]];
   if(!b||((z&b)&&--left<0)){left=-1;break;}
   z|=b;
  }
  if(left<0)continue;
  A[m]=x;
  // Every normalized image of a prefix is contained in the corresponding
  // image of the full set. Its third point cannot beat A[2].
  bool reject=false;
  if(A[2]>2*gap){
   for(int i=0;i<=m&&!reject;i++)for(int j=0;j<=m&&!reject;j++)if(i!=j && (i==m||j==m)){
    for(int u:maps[gap][(A[j]-A[i]+H)%H]){
     for(int l=0;l<=m;l++)if(l!=i&&l!=j&&mul[u][(A[l]-A[i]+H)%H]<A[2]){reject=true;break;}
     if(reject)break;
    }
   }
  }
  if(!reject)larger(m+1,x+gap,z,left);
 }
}
int main(int argc,char**argv){
 if(argc<2||(s=atoi(argv[1]))<(SIZE+1)/2||s>SIZE-2)return 2;
 h=SIZE-s;
 if(2*s*h<H || s*(s-1)/2+h*(h-1)/2<H/2){cout<<"Excluded by counting"<<endl;return 0;}
 for(int u=1;u<H;u++)if(gcd(u,H)==1){

  for(int d=0;d<H;d++){mul[u][d]=u*d%H;maps[mul[u][d]][d].push_back(u);}
 }
 for(gap=1;gap<=H/s;gap++)if(H%gap==0){
  for(int x=0;x<H;x++)for(int y=0;y<H;y++)if(x!=y)
   anybit[x][y]=1ULL<<(dist(x,y)-1), bit[x][y]=gcd(abs(x-y),H)<gap?0:(1ULL<<(dist(x,y)-1));
  // Restore all distances for B via a separate table (independent of gap).
  A[0]=0;A[1]=gap;
  larger(2,2*gap,bit[0][gap],s*(s-1)/2+h*(h-1)/2-H/2);
  cout<<s<<" gap "<<gap<<" leaves "<<leaves<<" canonical "<<countA<<" pairs "<<countB<<endl;
 }
 cout<<"NO COVER "<<s<<"+"<<h<<endl;
}
