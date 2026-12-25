# Adversarial check — Erdős #855

Objections considered and disposition:

1. **Maxima unchanged to 10¹⁰ — bug or expected?** Expected: mean
   count in width y at height x is ~y/log x, decreasing; at
   x = 10¹⁰, y = 10⁶ mean ≈ 43,429 with fluctuations ~10³, far
   below the early record 70,437 at x ≈ 10⁶. Sanity anchors:
   π(10⁸) = 5,761,455 and π(10¹⁰) = 455,052,511 recomputed exactly;
   July-report table (max, argmax, last prime, all four widths)
   reproduced at X = 10⁸; independent Python sieve reproduces
   maxima at X = 10⁷.
2. **Exhaustiveness over integer x**: count only increases when
   x+1…x+y gains a prime at the right end or loses one at the left;
   maximum over x∈[y,X] is attained at x = p−1 (p prime) or
   boundaries x = y, x = X, all evaluated. Starts with x < y are
   excluded by the stated domain (July report used same domain).
3. **Two-pointer finalisation off-by-one**: start p finalises when
   the first prime q > p+y−1 arrives (q ≥ p+y ⇔ p ≤ q−y); count =
   index(q) − index(p). Remaining starts after the stream ends are
   counted by direct buffer scan. Witness intervals recounted by
   Miller–Rabin in alt_verify.py.
4. **Circular buffer overwrite**: buffer 2²² primes; widest window
   y = 10⁶ contains at most ~70,437 primes ≪ 2²², and head indices
   advance monotonically, so no live start is overwritten.
5. **Novelty overclaim**: July report (10⁸ maxima, admissible set)
   and Axler's larger-range inequality verification declared;
   claim is only exact per-width maxima to 10¹⁰. No Dec-2026
   submission/Zenodo for #855 located 25 Dec 2026; OEIS A023193
   b-file n≤2330 checked.
6. **Asymptotic implication**: none. Hensley–Richards + k-tuples
   predict eventual failure at fixed width 3159 via 447-tuples;
   finite scan cannot see it.

Outcome class: PARTIAL (finite exact computation), problem open.
