#!/usr/bin/env python3
"""Cut the per-tick table of docs/notes/m13-tracking.md into the ctl_jump_test input (t, head xyz, r_ctl xyz, r_ctl q)."""
import sys
for line in open(sys.argv[1]):
    if not line.startswith("| 363"):
        continue
    c = [x.strip() for x in line.strip().strip("|").split("|")]
    t, head, rc, rq = c[0], c[3], c[5], c[6]
    print(t, *head.split(","), *rc.split(","), *rq.split(","))
