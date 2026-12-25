// Exact density d_t of { n : t is a sum of distinct divisors of n }  (Erdos #859).
// DP over primes p<=t in increasing order. State = (reachable subset sums that can
// still be completed, divisors small enough to be multiplied by a later prime).
// Weights are exact big integers; common denominator is prod p^E = lcm(1..t).
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <thread>
#include <algorithm>
typedef uint64_t u64; typedef unsigned __int128 u128;
#ifndef KS
#define KS 8
#endif
#ifndef KD
#define KD 3
#endif
#ifndef W
#define W 10
#endif
#define KW (KS+KD)
struct Ent { u64 k[KW]; u64 w[W]; };
static inline u64 hsh(const u64*k){u64 h=0x9E3779B97F4A7C15ULL;for(int i=0;i<KW;i++){h^=k[i];h*=0xD6E8FEB86659FD93ULL;h^=h>>32;}return h;}
struct Map {
  std::vector<uint32_t> idx; std::vector<Ent*> blk; size_t n=0; u64 mask=0;
  static const size_t B=1<<14;
  Map(){idx.assign(1024,0);mask=1023;}
  ~Map(){for(auto p:blk)free(p);}
  Ent* at(size_t i)const{return blk[i/B]+(i%B);}
  void grow(){size_t ns=idx.size()*2;idx.assign(ns,0);mask=ns-1;
    for(size_t i=0;i<n;i++){u64 h=(hsh(at(i)->k)>>8)&mask;while(idx[h])h=(h+1)&mask;idx[h]=(uint32_t)(i+1);}}
  Ent* get(const u64*k,u64 h0){
    u64 h=(h0>>8)&mask;
    while(idx[h]){Ent*e=at(idx[h]-1);if(!memcmp(e->k,k,sizeof(u64)*KW))return e;h=(h+1)&mask;}
    if(n%B==0){Ent*p=(Ent*)malloc(B*sizeof(Ent));if(!p){fprintf(stderr,"OOM\n");exit(2);}blk.push_back(p);}
    Ent*e=at(n);memcpy(e->k,k,sizeof(u64)*KW);memset(e->w,0,sizeof(e->w));
    idx[h]=(uint32_t)(++n);
    if(n*10>idx.size()*6)grow();
    return e;
  }
};
static inline void addmul(u64*r,const u64*a,u64 m){u64 c=0;for(int i=0;i<W;i++){u128 v=(u128)a[i]*m+r[i]+c;r[i]=(u64)v;c=(u64)(v>>64);}if(c){fprintf(stderr,"overflow\n");exit(3);}}
static inline void mulsmall(u64*r,u64 m){u64 c=0;for(int i=0;i<W;i++){u128 v=(u128)r[i]*m+c;r[i]=(u64)v;c=(u64)(v>>64);}if(c){fprintf(stderr,"overflow\n");exit(3);}}
struct Big{u64 v[W]={0};};
static void phex(const u64*a){for(int i=W-1;i>=0;i--)printf("%016llx",(unsigned long long)a[i]);}
int main(int argc,char**argv){
  int t=atoi(argv[1]); int NT=argc>2?atoi(argv[2]):4;
  std::vector<int>P;for(int p=2;p<=t;p++){bool ok=1;for(int q=2;q*q<=p;q++)if(p%q==0){ok=0;break;}if(ok)P.push_back(p);}
  int NW=t/64+1; if(NW>16){fprintf(stderr,"t too large\n");return 1;}
  std::vector<Map*>cur(NT),nx(NT);for(int i=0;i<NT;i++)cur[i]=new Map();
  Big acc,den;den.v[0]=1;
  // initial state: divisor 1 only: sums {0,1}, D={1}
  if(t==1){printf("%d 1 1 0\n",t);return 0;}
  {u64 k[KW]={0};k[0]=3;k[KS]|=2;u64 h=hsh(k);Ent*e=cur[h%NT]->get(k,h);e->w[0]=1;}
  size_t mx=0;
  for(size_t pi=0;pi<P.size();pi++){
    int p=P[pi];int E=0;long long pe=1;while(pe*p<=t){pe*=p;E++;}
    int nxt=pi+1<P.size()?P[pi+1]:t+1; int lim=t/nxt; int top=t-nxt; // highest sum worth keeping
    if(lim>=KD*64){fprintf(stderr,"KD too small\n");return 1;}
    if(top>=KS*64){fprintf(stderr,"KS too small (top=%d)\n",top);return 1;}
    mulsmall(acc.v,pe);mulsmall(den.v,pe);
    std::vector<Big>part(NT);std::vector<std::thread>th;
    for(int i=0;i<NT;i++)nx[i]=new Map();
    for(int me=0;me<NT;me++)th.emplace_back([&,me]{
      u64 S[17],D0[KD],Dn[KD];std::vector<int>dl,added;
      for(int src=0;src<NT;src++){Map&m=*cur[src];for(size_t n=0;n<m.n;n++){
        Ent*en=m.at(n);
        // S: stored bits (<= t-p); higher bits are irrelevant for this and later primes
        memset(S,0,sizeof(u64)*(NW+1));memcpy(S,en->k,sizeof(u64)*std::min(KS,NW));
        dl.clear();for(int j=0;j<KD;j++){u64 x=en->k[KS+j];D0[j]=0;while(x){int b=__builtin_ctzll(x);x&=x-1;int d=64*j+b;dl.push_back(d);if(d<=lim)D0[j]|=1ULL<<b;}}
        added.clear();long long q=1;
        for(int e=0;e<=E;e++){
          if(e){q*=p;
            for(int d:dl){long long v=q*d;if(v>t)break;
              int ws=v/64,bs=v%64;
              for(int j=NW-1;j>=ws;j--){u64 x=S[j-ws]<<bs;if(bs&&j-ws-1>=0)x|=S[j-ws-1]>>(64-bs);S[j]|=x;}
              if(v<=lim)added.push_back((int)v);}
            if(S[t/64]>>(t%64)&1){ // t representable for every exponent >= e
              if(me==0){u64 f=1;for(int z=0;z<E-e;z++)f*=p;addmul(part[0].v,en->w,f);}
              break;}
          }
          u64 wt=1;if(e<E){wt=p-1;for(int z=0;z<E-e-1;z++)wt*=p;}
          u64 k[KW];
          for(int j=0;j<KS;j++){
            int lo=64*j; u64 x=(j<=NW?S[j]:0);
            if(lo>top)x=0;else if(lo+63>top)x&=(~0ULL)>>(63-(top-lo));
            k[j]=x;}
          k[0]|=1;
          memcpy(Dn,D0,sizeof(Dn));for(int v:added)Dn[v/64]|=1ULL<<(v%64);
          for(int j=0;j<KD;j++)k[KS+j]=Dn[j];
          u64 h=hsh(k);
          if((int)(h%NT)==me){Ent*ne=nx[me]->get(k,h);addmul(ne->w,en->w,wt);}
        }
      }}
    });
    for(auto&x:th)x.join();
    for(int j=0;j<NT;j++)addmul(acc.v,part[j].v,1);
    size_t tot=0;for(int i=0;i<NT;i++){delete cur[i];cur[i]=nx[i];tot+=nx[i]->n;}
    mx=std::max(mx,tot);
  }
  printf("%d ",t);phex(acc.v);printf(" ");phex(den.v);printf(" %zu\n",mx);
  return 0;
}
