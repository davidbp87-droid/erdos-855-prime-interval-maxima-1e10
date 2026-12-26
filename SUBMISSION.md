Erdős #855 — partial result (finite exact computation; problem
remains open, no prize claimed).

> **Correction / citation update (2026-12-26).** eb272w already gave the same maxima up to 10^11 hours earlier (submission yj2iz4). This package is an independent confirmation; any novelty/extension wording below is withdrawn. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


Exact maxima M_y = max_{y≤x≤10^10} (π(x+y)−π(x)) for four widths:
y=3159: M=377 at x=3202 (π(y)=446, deficit 69);
y=10000: M=1035 at x=10036 (π(y)=1229, deficit 194);
y=100000: M=8397 at x=100042 (π(y)=9592, deficit 1195);
y=1000000: M=70437 at x=1000116 (π(y)=78498, deficit 8061).
π(10^10)=455052511 recomputed. The maxima are unchanged from
x≤10^8 to x≤10^10. Prior/novelty, declared honestly (searches
25 Dec 2026, dated-search caveat): the erdosproblemaday working
report (27 Jul 2026) already gave exact maxima to x≤10^8 (all rows
reproduced exactly here) and the admissible 447-set in width 3159;
Axler (arXiv:1909.12625) reports verification of the inequality
itself to x+y≤3.97·10^10, so no range record is claimed — this is an independent confirmation (eb272w to 10^11 hours earlier); the
content is only an independent confirmation of exact per-width maxima to 10^10 (eb272w to 10^11 hours earlier), not new ground in
sources searched. No erdosproblemaday submission and no
December-2026 Zenodo/DataCite record for #855 were located; OEIS
A023193 (admissible-tuple ρ*) has a b-file to n=2330. Method:
segmented odd-only sieve streaming primes to 10^10+10^6, per-width
two-pointer finalisation over prime starts plus boundaries,
nice -n 10. Verification: independent Python sieve maxima at 10^7,
Miller–Rabin witness recounts, negative control, clean-copy
run.sh PASS (reruns 10^8 July table).

Repository: https://github.com/davidbp87-droid/erdos-855-prime-interval-maxima-1e10

Signed: David Balsa <davidbp87@gmail.com>. Publish consent: yes.
AI disclosure: produced by Muse (Meta), model Muse Spark 1.3, including
adversarial checking; David authorised the work/publication and did not
personally check the mathematics. Not peer reviewed.
