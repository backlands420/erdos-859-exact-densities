// exact density of t: product measure over primes; large primes (t/2<p<=t) handled analytically
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned __int128 u128;
typedef uint64_t u64;
static int T, W;
static int sp[64], semax[64], ns; // small primes
static int lp[64], nl; // large primes
static u128 pw[64][16]; // weight of e for prime i
#define HS (1<<22)
static u64 *hk; static u128 *hv; static size_t hused=0;
static u128 wall=0;
static void add(u64 key,u128 w){
  size_t h=(key*0x9E3779B97F4A7C15ULL)>>42; // 22 bits
  while(1){ if(hv[h]==0 && hk[h]==0){hk[h]=key;hv[h]=w;hused++; if(hused>HS*3/4){fprintf(stderr,"hash full\n");exit(2);} return;}
    if(hk[h]==key){hv[h]+=w;return;} h=(h+1)&(HS-1);} }
static inline int getb(u64*b,int i){return (b[i>>6]>>(i&63))&1;}
static void leaf(int *divs,int nd,u128 w){
  u64 R[8]={0}; R[0]=1;
  for(int k=0;k<nd;k++){int d=divs[k]; int ws=d>>6, bs=d&63;
    for(int i=W-1;i>=ws;i--){ u64 v=R[i-ws]<<bs; if(bs && i-ws-1>=0) v|=R[i-ws-1]>>(64-bs); R[i]|=v; } }
  if(getb(R,T)){wall+=w;return;}
  u64 mask=0; for(int j=0;j<nl;j++) if(getb(R,T-lp[j])) mask|=1ULL<<j;
  if(mask) add(mask,w);
}
static void dfs(int i,int *divs,int nd,u128 w){
  if(i==ns){leaf(divs,nd,w);return;}
  int p=sp[i]; int nd2[1]; (void)nd2;
  int buf[400]; memcpy(buf,divs,nd*sizeof(int));
  int n2=nd;
  dfs(i+1,buf,n2,w*pw[i][0]);
  // extend progressively
  int cur=nd; int *b=buf; int lo=0,hi=nd; int e;
  // level j divisors: old*p^j
  int pj=1; int start=nd; int prevstart=0, prevend=nd;
  for(e=1;e<=semax[i];e++){
    int s2=n2;
    for(int k=prevstart;k<prevend;k++){ long v=(long)b[k]*p; if(v<=T) b[n2++]=(int)v; }
    prevstart=s2; prevend=n2;
    dfs(i+1,buf,n2,w*pw[i][e]);
  }
}
int main(int argc,char**argv){
  T=atoi(argv[1]); W=(T>>6)+1;
  hk=calloc(HS,8); hv=calloc(HS,16);
  int isp[1000]={0};
  u128 D=1;
  for(int p=2;p<=T;p++){int ok=1;for(int q=2;q*q<=p;q++)if(p%q==0)ok=0; if(!ok)continue;
    if(2*p>T){lp[nl++]=p;continue;}
    int e=0;long v=1;while(v*p<=T){v*=p;e++;}
    sp[ns]=p;semax[ns]=e;
    for(int j=0;j<=e;j++){ u128 x; if(j==e)x=1; else {x=p-1; for(int k=0;k<e-j-1;k++)x*=p;} pw[ns][j]=x;}
    for(int k=0;k<e;k++){ if(D>((u128)1<<122)){fprintf(stderr,"overflow\n");return 3;} D*=p;}
    ns++; }
  if(nl>60){fprintf(stderr,"too many large\n");return 3;}
  int divs[400]; divs[0]=1;
  // D is prod p^emax
  dfs(0,divs,1,1);
  // output: D, wall, list of (mask,w)
  #define P128(x) do{u128 y=x;char s[60];int l=0;if(y==0)s[l++]='0';while(y){s[l++]='0'+(int)(y%10);y/=10;}while(l)putchar(s[--l]);}while(0)
  P128(D);printf(" ");P128(wall);printf("\n");
  printf("L");for(int j=0;j<nl;j++)printf(" %d",lp[j]);printf("\n");
  for(size_t h=0;h<HS;h++) if(hv[h]){printf("%llu ",(unsigned long long)hk[h]);P128(hv[h]);printf("\n");}
  return 0;
}
