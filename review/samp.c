#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
typedef uint64_t u64;
static u64 s[4];
static inline u64 rotl(u64 x,int k){return (x<<k)|(x>>(64-k));}
static inline u64 nxt(void){u64 r=rotl(s[1]*5,7)*9,t=s[1]<<17;s[2]^=s[0];s[3]^=s[1];s[1]^=s[2];s[0]^=s[3];s[2]^=t;s[3]=rotl(s[3],45);return r;}
#define T 338
#define W 6
int main(int argc,char**argv){
  u64 N=strtoull(argv[1],0,10); u64 seed=strtoull(argv[2],0,10);
  u64 z=seed*0x9E3779B97F4A7C15ULL+12345; for(int i=0;i<4;i++){z+=0x9E3779B97F4A7C15ULL;u64 x=z;x=(x^(x>>30))*0xBF58476D1CE4E5B9ULL;x=(x^(x>>27))*0x94D049BB133111EBULL;s[i]=x^(x>>31);}
  int pr[100],np=0; for(int p=2;p<=T;p++){int ok=1;for(int q=2;q*q<=p;q++)if(p%q==0)ok=0;if(ok)pr[np++]=p;}
  static u64 cnt[T+1];
  for(u64 it=0;it<N;it++){
    int divs[400];int nd=1;divs[0]=1;
    for(int i=0;i<np;i++){int p=pr[i]; if(nxt()%p) continue;
      int e=1; while(nxt()%p==0) e++;
      int ps=0,pe=nd; for(int j=1;j<=e;j++){int s2=nd; for(int k=ps;k<pe;k++){long v=(long)divs[k]*p; if(v<=T) divs[nd++]=v;} ps=s2;pe=nd; if(ps==pe)break;}
    }
    u64 R[W]={1,0,0,0,0,0};
    for(int k=0;k<nd;k++){int d=divs[k],ws=d>>6,bs=d&63;
      for(int i=W-1;i>=ws;i--){u64 v=R[i-ws]<<bs; if(bs&&i-ws-1>=0)v|=R[i-ws-1]>>(64-bs);R[i]|=v;}}
    for(int t=1;t<=T;t++) cnt[t]+=(R[t>>6]>>(t&63))&1;
  }
  printf("%llu\n",(unsigned long long)N);
  for(int t=1;t<=T;t++)printf("%d %llu\n",t,(unsigned long long)cnt[t]);
}
