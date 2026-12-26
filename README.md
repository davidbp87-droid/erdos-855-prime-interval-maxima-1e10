# Erdős #855 — exact prime-interval maxima for four widths, x ≤ 10¹⁰

> **Correction / citation update (2026-12-26).** eb272w already gave the same maxima up to 10^11 hours earlier (submission yj2iz4). This package is an independent confirmation; any novelty/extension wording below is withdrawn. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


Finite partial result only. Erdős problem #855 (second
Hardy–Littlewood conjecture: π(x+y) ≤ π(x)+π(y) for large x, y)
remains open — Hensley–Richards showed it is incompatible with the
prime k-tuples conjecture, so it is expected to be false, but no
counterexample is known. No prize is claimed; this does not solve it.

## Result (exact exhaustive scan, integer x, y ≤ x ≤ 10¹⁰)

M_y := max_{y≤x≤10¹⁰} (π(x+y) − π(x)):

| y | π(y) | M_y | argmax x | last prime | deficit π(y)−M_y |
|---|---|---|---|---|---|
| 3,159 | 446 | 377 | 3,202 | 6,361 | 69 |
| 10,000 | 1,229 | 1,035 | 10,036 | 20,029 | 194 |
| 100,000 | 9,592 | 8,397 | 100,042 | 200,041 | 1,195 |
| 1,000,000 | 78,498 | 70,437 | 1,000,116 | 2,000,113 | 8,061 |

Also π(10¹⁰) = 455,052,511 (recomputed by the scan). The maxima are
attained at small x and are **unchanged from x ≤ 10⁸ to x ≤ 10¹⁰**:
no interval (x, x+y] with y ≤ x ≤ 10¹⁰ contains more primes than
the early record, for these four widths. In particular the
inequality π(x+y) ≤ π(x)+π(y) holds with the stated margins for
these widths on the whole range. This is finite data only; the
expected counterexample (via admissible 447-tuples in width 3159)
lies far beyond feasible search.

## Method

`solve.c`: segmented odd-only sieve streams all primes to
10¹⁰+10⁶; per width, a two-pointer finalisation over a circular
prime buffer evaluates, for every prime start p (x = p−1), the exact
count of primes in [p, p+y−1] = π(x+y)−π(x). Exhaustiveness: for
fixed y the count π(x+y)−π(x) is maximised at x = p−1 for some prime
p or at the boundaries x = y, x = X (moving x right until just
before a prime cannot lose primes from (x, x+y]); boundaries are
evaluated from π thresholds tracked in-stream. Run under
`nice -n 10` (user time ≈ 57 s).

## Novelty / prior-work check (25 Dec 2026, dated-search caveat)

Declared honestly: this problem is not untouched by anyone.
- erdosproblemaday has a PARTIAL working report (27 Jul 2026) with
  the explicit admissible 447-set in width 3159 (π(3159) = 446) and
  exact maxima for six widths over y ≤ x ≤ 10⁸. Its four rows
  overlapping this package are reproduced exactly (including argmax
  and last prime); the content is an independent confirmation of the exact (eb272w, hours earlier, to 10^11; see correction)
  maxima to x ≤ 10¹⁰, confirming eb272w (same maxima to 10^11, hours earlier).
- Axler (arXiv:1909.12625) reports computer verification of the
  inequality itself for x+y ≤ 3.97·10¹⁰ — a larger range for the
  inequality, but not exact maxima per width; no record over Axler
  is claimed.
- No erdosproblemaday submission for #855 and no December-2026
  Zenodo/DataCite record for #855 were located in searches on
  25 Dec 2026.
- OEIS A023193 (largest admissible k-tuple in [0,n), the ρ*(n)
  function; a(3159) ≥ 447 > π(3159)) has a b-file for n = 1..2330
  per its OEIS page (checked 25 Dec 2026). No OEIS record claimed.

## Verification

- `alt_verify.py`: independent Python bytearray sieve + two-pointer
  reproduces all four maxima at X = 10⁷; deterministic Miller–Rabin
  recounts the witness intervals for y = 3159, 10000; π(y) checked;
  negative control reported.
- `verify.py`: July-report rows, deficits, π(10¹⁰) known value.
- Clean-copy: `./run.sh` compiles, reruns at X = 10⁸ reproducing
  the July table and π(10⁸) = 5,761,455, runs both verifiers.

## Reproduce full run

    gcc -O2 -o solve solve.c -lm
    nice -n 10 ./solve 10000000000
    python3 alt_verify.py results.json && python3 verify.py

Dependencies: gcc, Python 3 standard library.
