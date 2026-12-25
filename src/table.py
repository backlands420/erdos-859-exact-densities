#!/usr/bin/env python3
"""Recompute d_t for a <= t <= b with ./dt6 and print: t, numerator, denominator, decimal.
Build:  g++ -O3 -march=native -pthread -DKS=6 -DKD=2 -DW=9 -o dt6 dt.cpp   (valid for t <= 360)
Run:    python3 table.py 1 360        (about 25 min on 4 cores, up to ~12 GB RAM near t = 360)"""
import sys, subprocess
from fractions import Fraction
sys.set_int_max_str_digits(0)
a, b = int(sys.argv[1]), int(sys.argv[2])
for t in range(a, b + 1):
    if t == 1:
        f = Fraction(1)
    else:
        o = subprocess.run(['./dt6', str(t), '1' if t < 180 else '4'],
                           capture_output=True, text=True, check=True).stdout.split()
        f = Fraction(int(o[1], 16), int(o[2], 16))
    print(t, f.numerator, f.denominator, '%.15f' % float(f), sep='\t', flush=True)
