#!/usr/bin/env python3
import json
d = json.load(open("results.json"))
july = {3159:(446,377,3202,6361),10000:(1229,1035,10036,20029),
        100000:(9592,8397,100042,200041),1000000:(78498,70437,1000116,2000113)}
assert d["X"] == 10**10 and d["pi_X"] == 455052511  # pi(10^10) known value
for r in d["widths"]:
    piy, mx, argx, last = july[r["y"]]
    assert (r["pi_y"], r["max"], r["argx"], r["last_prime"]) == (piy, mx, argx, last), r
    assert r["deficit"] == piy - mx > 0
    assert r["max_at_1e7"] == r["max_at_1e8"] == r["max"]
    assert r["y"] <= r["argx"] <= d["X"]
    assert r["argx"] < r["last_prime"] <= r["argx"] + r["y"]
print("July table reproduced; maxima unchanged to 1e10; deficits positive")
print("VERIFY PASS")
