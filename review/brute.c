#include <stdio.h>
#include <stdint.h>
int main(){ const uint64_t L=232792560ULL; static uint64_t cnt[23];
 for(uint64_t n=1;n<=L;n++){ uint32_t R=1; for(int d=1;d<=22;d++) if(n%d==0) R|=R<<d; for(int t=1;t<=22;t++) cnt[t]+=(R>>t)&1; }
 for(int t=1;t<=22;t++) printf("%d %llu\n",t,(unsigned long long)cnt[t]); }
