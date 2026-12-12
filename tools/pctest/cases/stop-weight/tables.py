# Tables for the stop-weight round: py tables.py <suite folder> [<suite folder> ...]
# Reads each case's HalfSwordVR.log (EXPECT values + held weapon mass); medians over runs.
import os, re, sys, statistics, collections
R = collections.defaultdict(list)   # (variant, size, weapon) -> list of dict
for out in sys.argv[1:]:
    slow = set()
    if os.environ.get("FAST") and os.path.isfile(os.path.join(out, "run.txt")):
        slow = {l.split()[0] for l in open(os.path.join(out, "run.txt"), encoding="ascii", errors="replace") if " SLOW " in l}
    for name in sorted(os.listdir(out)):
        if name in slow:
            continue
        log = os.path.join(out, name, "HalfSwordVR.log")
        if "__" not in name or not os.path.isfile(log):
            continue
        tag, rest = name.split("__", 1)
        size, weap = rest.split("_")[:2]
        var = re.sub(r"^[Lr]\d_?", "", tag) or "base"
        e, mass = {}, ""
        t = open(log, encoding="utf-8", errors="replace").read().splitlines()
        for l in t:
            m = re.search(r"EXPECT \w+: (\w+) .*?\(is ([-\d.e+]+)\)", l)
            if m:
                e[m.group(1)] = float(m.group(2))
            m = re.search(r"Hold: right hand holds (\S+): mass ([\d.]+) kg", l)
            if m and "Fists" not in m.group(1):
                mass = m.group(2)
        if e.get("held_r", 0) < 1:
            print(f"# skipped {out}\\{name}: weapon not held", file=sys.stderr)
            continue
        e["mass"] = float(mass) if mass else 0.0
        R[(var, size, weap)].append(e)
def med(v, s, w, k):
    xs = [e[k] for e in R.get((v, s, w), []) if k in e]
    return statistics.median(xs) if xs else float("nan")
mode = os.environ.get("MODE", "lag")
if mode == "lag":
    print("weapon | mass kg | lag cm | trail mid deg | trail fast deg | n | lag x arming | trail mid x | trail fast x")
    a = [med(os.environ.get("VAR", "base"), "med", "arming", k) for k in ("one_gap_r_mid", "one_turn_r_mid", "one_turn_r_fast")]
    for w in ("arming", "axe1h", "mace1h", "axe2h", "mace2h"):
        v = [med(os.environ.get("VAR", "base"), "med", w, k) for k in ("one_gap_r_mid", "one_turn_r_mid", "one_turn_r_fast")]
        n = len(R.get((os.environ.get("VAR", "base"), "med", w), []))
        print(f"{w} | {med(os.environ.get("VAR", "base"),"med",w,"mass"):.2f} | {v[0]:.1f} | {v[1]:.1f} | {v[2]:.1f} | {n} | {v[0]/a[0]:.2f} | {v[1]/a[1]:.2f} | {v[2]/a[2]:.2f}")
else:
    keys = ("over_deg_r", "over_max_r", "over_back_r", "one_gap_r_mid", "one_turn_r_mid", "one_turn_r_fast")
    variants = sorted({k[0] for k in R})
    print("variant | case | n | over deg | over max | back s | lag cm | trail mid | trail fast | over vs base | lag vs base | trail vs base")
    for s, w in sorted({(k[1], k[2]) for k in R}):
        b = [med("base" if ("base", s, w) in R else "B25_25", s, w, k) for k in keys]
        for v in variants:
            if (v, s, w) not in R:
                continue
            x = [med(v, s, w, k) for k in keys]
            n = len(R[(v, s, w)])
            print(f"{v} | {s}_{w} | {n} | {x[0]:.1f} | {x[1]:.1f} | {x[2]:.2f} | {x[3]:.1f} | {x[4]:.1f} | {x[5]:.1f} | "
                  f"{100*(x[0]/b[0]-1):+.0f}% | {100*(x[3]/b[3]-1):+.0f}% | {100*(x[4]/b[4]-1):+.0f}%")
