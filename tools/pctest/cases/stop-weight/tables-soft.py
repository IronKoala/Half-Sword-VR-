# Table for the softer-stopping round: py tables-soft.py <suite folder> [...]  (FAST=1 skips SLOW cases)
import os, re, sys, statistics, collections
R = collections.defaultdict(list)
for out in sys.argv[1:]:
    slow = set()
    if os.environ.get("FAST") and os.path.isfile(os.path.join(out, "run.txt")):
        slow = {l.split()[0] for l in open(os.path.join(out, "run.txt"), encoding="ascii", errors="replace") if " SLOW " in l}
    for name in sorted(os.listdir(out)):
        log = os.path.join(out, name, "HalfSwordVR.log")
        if name in slow or "__" not in name or not os.path.isfile(log):
            continue
        tag, cell = name.split("__", 1)
        cfg = tag.split("_", 1)[1]
        e = {}
        for l in open(log, encoding="utf-8", errors="replace"):
            m = re.search(r"EXPECT \w+: (\w+) .*?\(is ([-\d.e+]+)\)", l)
            if m:
                e.setdefault(m.group(1) + "_first", float(m.group(2)))
                e[m.group(1)] = float(m.group(2))
        e["name"] = name
        R[(cfg, cell)].append(e)
def med(xs):
    xs = [x for x in xs if x == x]
    return statistics.median(xs) if xs else float("nan")
print("cfg | cell | n | over deg | over max | lag cm | trail mid | trail fast | spin max | held | over vs A | lag vs A | trail vs A")
for cell in sorted({k[1] for k in R}, key=lambda c: (["min", "med", "giga"].index(c.split("_")[0]), c)):
    two = cell.endswith("_2h")
    K = (("over2_deg_r", "over2_max_r", "two_hold_lag_mean", "two_turn_mean", None, "two_spin_max", "two_hand") if two else
         ("over_deg_r", "over_max_r", "one_gap_r_mid", "one_turn_r_mid", "one_turn_r_fast", "held_spin_max_r", "held_r"))
    def row(cfg):
        es = R.get((cfg, cell), [])
        return [med([e.get(k, float("nan")) for e in es]) if k else float("nan") for k in K], es
    b, _ = row("A")
    for cfg in os.environ.get("CFGS", "A,C,D,E").split(","):
        x, es = row(cfg)
        if not es:
            continue
        held = sum(1 for e in es if e.get(K[6], 0) >= 1)
        pct = lambda i: f"{100*(x[i]/b[i]-1):+.0f}%" if b[i] == b[i] and b[i] else "-"
        print(f"{cfg} | {cell} | {len(es)} | {x[0]:.1f} | {x[1]:.1f} | {x[2]:.1f} | {x[3]:.1f} | {x[4]:.1f} | {x[5]:.0f} | {held}/{len(es)} | "
              f"{pct(0)} | {pct(2)} | {pct(3)}")
