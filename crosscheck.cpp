// Independent check for 144. Uses rotations only, no multiplier symmetry.
// g++ -std=c++17 -O3 crosscheck.cpp -o check && ./check
#include <cstdio>
#include <cstdlib>
#include <algorithm>
using namespace std;
constexpr int H=72;
int a[10],b[8],p,q,delta[H][H],freq[37];
long long candidates,completed;
void verify(){
 ++completed;
 for(int t=0;t<H;t++){
  bool ok[36]={};
  for(int i=0;i<p;i++)for(int j=0;j<q;j++){
   int d=abs(2*a[i]-((2*(b[j]+t)+1)%144));
   ok[min(d,144-d)/2]=true;
  }
  if(all_of(ok,ok+36,[](bool x){return x;})){
   printf("Found a solution!\n");exit(1);
  }
 }
}
void addB(int k,int lo,int missing){
 if(k>=q||k>=7){if(!missing&&k==q)verify();return;}
 for(int x=lo;x<=H-(q-k);x++){
  if(k>=2&&x==b[1])continue;
  int left=missing;
  for(int i=0;i<k;i++)left-=freq[delta[x][b[i]]]++==0;
  if(left<=(q*(q-1)-k*(k+1))/2){
   b[k]=x;addB(k+1,x+1,left);
  }
  for(int i=0;i<k;i++)--freq[delta[x][b[i]]];
 }
}
void addA(int k,int missing){
 if(k>=10)abort();
 if(k==p){
  // Break ties between equal shortest gaps by comparing cyclic gap lists.
  for(int j=1;j<p;j++){
   for(int i=1;i<p;i++){
    int v=(a[(i+j)%p]-a[j]+H)%H;
    if(v<a[i])return;
    if(v>a[i])break;
   }
  }
  ++candidates;
  if(!missing){addB(1,1,0);return;}
  int d=1;while(freq[d])d++;
  b[1]=d;freq[d]++;addB(2,1,missing-1);freq[d]--;return;
 }
 for(int x=a[k-1]+a[1];x<=H-(p-k)*a[1];x++){
  int left=missing;
  for(int i=0;i<k;i++)left-=freq[delta[x][a[i]]]++==0;
  if(left<=(p*(p-1)-k*(k+1)+q*(q-1))/2){
   a[k]=x;addA(k+1,left);
  }
  for(int i=0;i<k;i++)--freq[delta[x][a[i]]];
 }
}
int main(){
 for(int i=0;i<H;i++)for(int j=0;j<H;j++)delta[i][j]=min(abs(i-j),H-abs(i-j));
 for(p=7;p<=9;p++){
  q=13-p;candidates=completed=0;
  for(a[1]=1;a[1]*p<=H;a[1]++){
   freq[a[1]]++;addA(2,35);freq[a[1]]--;
  }
  printf("%d+%d  A=%lld  tested pairs=%lld  no cover\n",p,q,candidates,completed);fflush(stdout);
 }
}
