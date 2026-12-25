#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O2 -o solve solve.c -lm
nice -n 10 ./solve 100000000 > /tmp/erdos855_small.log
grep -q "y=3159 pi_y=446 max=377 argx=3202" /tmp/erdos855_small.log
grep -q "y=1000000 pi_y=78498 max=70437 argx=1000116" /tmp/erdos855_small.log
grep -q "piX=5761455" /tmp/erdos855_small.log
python3 alt_verify.py results.json
python3 verify.py
echo "RUN.SH PASS"
