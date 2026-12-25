import sys,subprocess
from fractions import Fraction
def dens(t):
    out=subprocess.run(['./exact',str(t)],capture_output=True,text=True,check=True).stdout.split('\n')
    D,wall=map(int,out[0].split()); L=list(map(int,out[1].split()[1:]))
    tot=wall
    for line in out[2:]:
        if not line.strip(): continue
        m,w=line.split(); m=int(m); w=int(w)
        q=Fraction(1)
        for j,p in enumerate(L):
            if m>>j&1: q*=Fraction(p-1,p)
        tot_part=w*(1-q)
        tot+=tot_part
    return Fraction(tot)/D
if __name__=='__main__':
    tab={}
    for l in open('../data/dt_1_360.tsv'):
        a=l.split('\t'); tab[int(a[0])]=Fraction(int(a[1]),int(a[2]))
    import time
    for t in range(int(sys.argv[1]),int(sys.argv[2])+1):
        t0=time.time(); d=dens(t)
        print(t,d, 'OK' if tab.get(t)==d else ('MISMATCH table=%s'%tab.get(t)), '%.1fs'%(time.time()-t0),flush=True)
