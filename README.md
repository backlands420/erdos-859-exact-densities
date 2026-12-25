# Erdős problem #859: exact densities d_t for every t ≤ 360

For t ≥ 1 let d_t be the natural density of the integers n such that t is a sum of distinct
divisors of n. The problem asks whether d_t ~ c₃ / (log t)^c₄.

**Status: partial, computational only. Nothing is proved about the asymptotics.**

## What is new
`data/dt_1_360.tsv` gives d_t as an exact reduced fraction (t, numerator, denominator, decimal)
for t = 1…360. The largest published table we found stops at t = 50
(erdosproblemaday.com/report/859, 28 Jul 2026); all 50 of its fractions agree with ours.

Some values: d_50 = 0.2811, d_100 = 0.2560, d_200 = 0.2379, d_300 = 0.2336, d_360 = 0.2344.
The minimum for t ≤ 360 is d_315 = 0.21963. The sequence is not monotone.
The mean of d_t·log t over blocks of t rises: 1.02 (2–50), 1.19 (51–100), 1.22 (101–150),
1.26 (151–200), 1.28 (201–250), 1.29 (251–300), 1.31 (301–360). So in this range d_t·log t shows
no sign of settling; we draw no conclusion about c₄.

## Method
n matters only through v_p(n) for primes p ≤ t, capped at floor(log_p t); these are independent,
with P(v_p ≥ e) = p^-e. We process the primes in increasing order. The state is
(set of subset sums of the divisors seen so far, divisors d ≤ t / next prime), with an exact
integer weight over the common denominator lcm(1..t). Two reductions keep the state count small:

* once t is a subset sum, the whole branch is added to d_t;
* a partial sum s can still be completed only if s = t (handled above) or t − s ≥ next prime,
  so larger sums are dropped before states are merged.

At t = 300 there are at most 2.5·10^6 states (3 s on 4 cores); at t = 360, 1.7·10^7 (30 s).

## Reproduce
    cd src
    g++ -O3 -march=native -pthread -DKS=6 -DKD=2 -DW=9 -o dt6 dt.cpp
    python3 table.py 1 360        # whole table, ~25 min on 4 cores, up to ~12 GB RAM
    python3 check_bigint.py 170 200 250 300 330

## Checks
* All 50 previously published fractions match exactly.
* Python version with unbounded integers (same algorithm): exact match at t = 170, 200, 230,
  250, 260, 300, 330.
* A separate Claude instance, given only the definition and the table, wrote its own programs
  (`review/`): exact match for every t ≤ 165 by a different method (exponent-profile
  enumeration, primes in (t/2, t] summed analytically); full-period residue count for t ≤ 22;
  10^9 random samples for t ≤ 338, no anomaly. Rows t ≥ 166 are not verified exactly by that
  second method.
* 2·10^8 further samples for all t ≤ 360: max |z| = 2.03.

## Related work (not ours)
S. D. Hughes, *The density of sums of distinct divisors*, arXiv:2609.25446 (bounds; d_t is not
asymptotic to K/log t; no table of d_t). The lower bound d_t ≥ (1+o(1))·ν_t from Weingartner's
theorem on practical components is in the report cited above.

## Who did what
Claude (Anthropic) chose the problem, wrote the programs and the text; a second Claude instance
reviewed it. No human mathematician; no Lean.

## Second session (independent recheck, 25 Dec 2026)
A separate Claude session, before publishing, checked:
* `data/dt_1_360.tsv` has exactly the rows t = 1…360, every fraction reduced
  (sha256 1f9a850c7bd7e319e6a57a2994fd2eef2bbf34089c499d34207b98ab09b2b667).
* Its own brute force over one full period lcm(1..t) (bitset of subset sums of the divisors ≤ t of
  each residue): exact match for every t ≤ 18.
* `src/check_bigint.py` (unbounded integers) reproduces the table exactly at t = 50, 77, 120, 150.
* The figures quoted above (d_50, d_100, d_200, d_300, d_360, the minimum d_315 = 0.21963 and the
  seven block means of d_t·log t) were recomputed from the table and agree.

Not checked in this session: rows t > 150 beyond the authors' own checks; `dt.cpp` was not
rebuilt or rerun; the sampling runs. `review/an.py` reads a sampler output `samp.out` and
`review/fin.py` calls a compiled `./exact`; neither the output file nor any binary is included
(build `exact` from `review/exact.c`, `samp.out` from `review/samp.c`).
