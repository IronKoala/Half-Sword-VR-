# True turn torque (the joint's reading x N, N = 3 substeps at ~72 fps: GetConstraintForce is the last substep's impulse over the
# frame dt) against the turn cap, over every Hold log line of the cell's test weapon (one hand), and HoldSpike counts.
# usage: py hold_ratio.py <label>=<results folder> ... [--cells a,b,c] [--n 3]
import os, re, sys, statistics
args = sys.argv[1:]
cells = None; N = 3.0
if "--cells" in args: i = args.index("--cells"); cells = args[i + 1].split(","); del args[i:i + 2]
if "--n" in args: i = args.index("--n"); N = float(args[i + 1]); del args[i:i + 2]
hold = re.compile(r"Hold: right (\S+) \(.*?cap ([\d.]+) N m.*?carried [\d.]+ N, ([\d.]+) N m")
spike = re.compile(r"HoldSpike: right (\S+)")
def q(v, p):
    v = sorted(v); return v[min(len(v) - 1, int(p * (len(v) - 1) + 0.5))] if v else float("nan")
print(f"cell | side | Hold lines | true/cap p50 | p90 | max | HoldSpike lines")
for lab, root in [a.split("=", 1) for a in args]:
    per = {}
    for dp, dn, fn in os.walk(root):
        name = os.path.basename(dp)
        if "HalfSwordVR.log" not in fn or "__" not in name or name.startswith(("droop", "probe", "qc")): continue
        cell = name.split("__", 1)[1]
        if cells and cell not in cells: continue
        r, sp = per.setdefault(cell, ([], [0]))
        for l in open(os.path.join(dp, "HalfSwordVR.log"), encoding="utf-8", errors="replace"):
            m = hold.search(l)
            if m and "Fists" not in m.group(1) and not m.group(1).startswith("ModularWeaponBP_C_") or (m and cell.startswith(("med_mace1h", "min_mace1h", "giga_mace1h", "med_pollaxe", "min_pollaxe", "giga_pollaxe"))):
                cap = float(m.group(2))
                if cap > 0: r.append(N * float(m.group(3)) / cap)
            if spike.search(l): sp[0] += 1
    for cell in sorted(per):
        r, sp = per[cell]
        print(f"{cell} | {lab} | {len(r)} | {q(r, .5):.2f} | {q(r, .9):.2f} | {max(r) if r else float('nan'):.2f} | {sp[0]}")
