import math
from fractions import Fraction
tab={}
for l in open('../data/dt_1_360.tsv'):
    a=l.split('\t'); tab[int(a[0])]=Fraction(int(a[1]),int(a[2]))
L=open('samp.out').read().split('\n'); N=int(L[0]); 
zs=[]
for l in L[1:]:
    if not l: continue
    t,c=map(int,l.split()); p=float(tab[t]); 
    if p in(0.0,1.0): continue
    se=math.sqrt(p*(1-p)/N); z=(c/N-p)/se; zs.append((t,z,c/N-p))
big=sorted(zs,key=lambda x:-abs(x[1]))[:6]
print('N',N,'n_t',len(zs),'chi2',sum(z*z for _,z,_ in zs if _>1),'(expect ~%d)'%(len(zs)-1))
print('max|z|',[(t,round(z,2),'%.1e'%d) for t,z,d in big])
print('max abs diff', max(abs(d) for _,_,d in zs))
