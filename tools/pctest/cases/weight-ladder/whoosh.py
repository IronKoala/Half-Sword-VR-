# Rough VR swing speed per ladder cell: the held weapon's "Whoosh: swing" peaks (m/s, tip relative to the body), p90 over
# all runs of the cell, x1.3 (the whoosh peak is a smoothed tick value; x1.3 brings it to raw per-tick as the flat
# reference's method does). With --flat <table>: the flat reference's tip speed for the same weapon kind, fresh stamina
# (side swing, mean of runs), by size: min -> min (Muscle Rate -1), med -> med (0), giga -> max (2). ROUGH: the flat table
# predates the held-input rig fix and real flat swings run 1.3-1.6x faster than it.
# usage: py whoosh.py --flat <table.txt> <label>=<results folder> ...
import os, re, sys, collections

args = sys.argv[1:]
flat_path = None
if "--flat" in args:
    i = args.index("--flat"); flat_path = args[i + 1]; del args[i:i + 2]
sides = [a.split("=", 1) for a in args]
pk = re.compile(r"Whoosh: swing: your right (\S+) peak ([\d.]+) m/s")

def load(root):
    R = collections.defaultdict(list)
    for dp, dn, fn in os.walk(root):
        name = os.path.basename(dp)
        if "HalfSwordVR.log" not in fn or "__" not in name or name.startswith("droop") or name.startswith("probe"):
            continue
        cell = name.split("__", 1)[1]
        for l in open(os.path.join(dp, "HalfSwordVR.log"), encoding="utf-8", errors="replace"):
            m = pk.search(l)
            if m and "Fists" not in m.group(1):
                R[cell].append(float(m.group(2)))
    return R

def p90(v):
    v = sorted(v)
    return v[min(len(v) - 1, int(0.9 * (len(v) - 1) + 0.5))] if v else None

flat = {}
if flat_path:
    for l in open(flat_path, encoding="utf-8"):
        p = [x.strip() for x in l.split("|")]
        h = p[0].split()
        if len(h) == 3 and h[2] == "fresh":
            m = re.match(r"[\d.]+ \(\s*([\d.]+)\)", p[3])
            if m: flat[(h[0], h[1])] = float(m.group(1))
data = [(lab, load(root)) for lab, root in sides]
cells = sorted({c for _, d in data for c in d}, key=lambda c: (c.endswith("_2h"), ["min", "med", "giga"].index(c.split("_")[0]) if c.split("_")[0] in ("min", "med", "giga") else 9, c))
size_map = {"min": "min", "med": "med", "giga": "max"}
print("cell | " + " | ".join(f"{lab} tip m/s (p90 x1.3, n)" for lab, _ in data) + " | flat ref tip m/s (fresh, side; rough)")
for c in cells:
    size, kind, hands = c.split("_")
    row = []
    for lab, d in data:
        v = d.get(c, [])
        row.append(f"{p90(v) * 1.3:.1f} ({len(v)})" if v else "-")
    f = flat.get((size_map.get(size, size), kind))
    print(f"{c} | " + " | ".join(row) + f" | {f:.1f}" if f is not None else f"{c} | " + " | ".join(row) + " | -")
