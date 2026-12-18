#include<bits/stdc++.h>
using namespace std;
unsigned long long seed;
inline unsigned rnd(){seed^=seed<<13;seed^=seed>>7; seed^=seed<<17;return seed>>20;}
int main(int argc,char**argv){
 if(argc<4) return 2;
 int n=atoi(argv[1]),k=atoi(argv[2]),reps=atoi(argv[3]);
 if(n<2||n>512||k<2||k>50||k>n||reps<1)return 2;
 seed=n*1000000LL+k+65537ULL*(argc>4?atoi(argv[4]):0);int D[512][512],a[50],c[512]={};bool used[512]={};
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)D[i][j]=min(abs(i-j),n-abs(i-j));
 int best=9999;
 for(int iter=0;iter<reps;iter++){
 memset(c,0,sizeof(c));memset(used,0,sizeof(used));
 int E=n/2;
 for(int i=0;i<k;i++){int x;do x=rnd()%n;while(used[x]);used[x]=1;a[i]=x;for(int j=0;j<i;j++)E-=!c[D[x][a[j]]]++;}
 for(double T=1.3;T>.115;T*=.96){
 unsigned accept[60]={};for(int i=1;i<k;i++)accept[i]=4294967295.*exp(-i/T);
 for(int z=0;z<1800;z++){
 int j=rnd()%k, x=a[j],y=rnd()%n;if(used[y])continue;
 int de=0;swap(a[j],a[k-1]);
 for(int i=0;i<k-1;i++){de+=!--c[D[x][a[i]]];de-=!c[D[y][a[i]]]++;}
 if(de<=0||rnd()<accept[de]){
 used[x]=0;used[y]=1;a[k-1]=y;E+=de;
 if(E<best){best=E;cout<<n<<" "<<k<<" holes="<<E<<" it="<<iter<<" ";for(int i=0;i<k;i++)cout<<a[i]<<" ";cout<<endl;if(!E)return 0;}
 }else for(int i=0;i<k-1;i++){c[D[x][a[i]]]++;c[D[y][a[i]]]--;}
 }
 }
 }
}
