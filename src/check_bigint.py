#!/usr/bin/env python3
"""Same dynamic programme in pure Python with unbounded integers (no fixed-width arithmetic).
Usage: python3 check_bigint.py 170 200 260 330   (compares with ../data/dt_1_360.tsv)"""
import sys, os
from fractions import Fraction
sys.set_int_max_str_digits(0)

def primes(n):
    return [p for p in range(2, n + 1) if all(p % q for q in range(2, int(p ** .5) + 1))]

def d(t):
    if t == 1:
        return Fraction(1)
    P = primes(t)
    states = {(3, (1,)): 1}          # (subset-sum bits, divisors still usable)
    acc, den = 0, 1
    for i, p in enumerate(P):
        E = 0
        while p ** (E + 1) <= t:
            E += 1
        nxt = P[i + 1] if i + 1 < len(P) else t + 1
        lim = t // nxt
        mask = (1 << (t - nxt + 1)) - 1 if t >= nxt else 0
        new = {}
        acc *= p ** E
        den *= p ** E
        for (S, D), w in states.items():
            S2, added = S, []
            for e in range(E + 1):
                if e:
                    q = p ** e
                    for x in D:
                        v = x * q
                        if v > t:
                            break
                        S2 |= S2 << v
                        added.append(v)
                    if S2 >> t & 1:          # t representable whenever v_p(n) >= e
                        acc += w * p ** (E - e)
                        break
                wt = (p - 1) * p ** (E - e - 1) if e < E else 1
                key = (S2 & mask | 1,
                       tuple(sorted([x for x in D if x <= lim] + [x for x in added if x <= lim])))
                new[key] = new.get(key, 0) + w * wt
        states = new
    return Fraction(acc, den)

here = os.path.dirname(os.path.abspath(__file__))
table = {}
for line in open(os.path.join(here, '..', 'data', 'dt_1_360.tsv')):
    a = line.split('\t')
    table[int(a[0])] = Fraction(int(a[1]), int(a[2]))
for t in map(int, sys.argv[1:]):
    print(t, 'OK' if d(t) == table[t] else 'MISMATCH', flush=True)
