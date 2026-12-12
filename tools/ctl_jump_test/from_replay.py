#!/usr/bin/env python3
"""Turn a bug-marker replay CSV into ctl_jump_test input for one hand: t, head xyz, controller xyz, quaternion (cm).
Usage: from_replay.py <replay.csv> l|r > track.txt   (rows without a valid controller pose are left out)."""
import csv
import sys

path, side = sys.argv[1], sys.argv[2]
header = None
with open(path, newline="", encoding="utf-8", errors="replace") as f:
    for line in f:
        if line.startswith("#"):
            continue
        row = next(csv.reader([line]))
        if header is None:
            header = {n: i for i, n in enumerate(row)}
            need = ["t", "head_x", "head_y", "head_z"] + ["%s_ctl_%s" % (side, c) for c in ("x", "y", "z", "qx", "qy", "qz", "qw")]
            missing = [n for n in need if n not in header]
            if missing:
                sys.exit("missing columns: %s" % missing)
            continue
        try:
            vals = [float(row[header[n]]) for n in need]
        except (ValueError, IndexError):
            continue
        print(*vals)
