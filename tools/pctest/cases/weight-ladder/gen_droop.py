# Droop check (Dec 13 evening playtest: "arm out straight, weapon horizontal, it doesn't droop"). The ladder's one-hand steps
# with a still arm-out hold from his own deep log in place of the swing track: droop-dec13-min.csv (min Willie, rec 12:08-12:24)
# for the min cells and droop-dec13-med.csv (medium Willie, rec 23:28-23:42) for the med cells. Reports one_turn_r_slow =
# median deg the weapon is off the controller while the hand moves under 1 m/s, i.e. how far it sags (and one_gap_r_slow,
# the hand's lag in cm). In play he got 20 deg (min, 2H axe) and 6 deg (med, 2H axe) on those holds (deep log r_turn_deg).
#   py gen_droop.py                -> list-droop.txt (RUNS, default 2)
#   py gen_droop.py table <results> [--base <results>]
import os, re, sys, statistics, collections
here = os.path.dirname(os.path.abspath(__file__))
if len(sys.argv) > 1 and sys.argv[1] == "table":
    a = sys.argv[2:]; base = None
    if "--base" in a: i = a.index("--base"); base = a[i + 1]; del a[i:i + 2]
    def load(root):
        R = collections.defaultdict(list)
        for dp, dn, fn in os.walk(root):
            slow = set()
            if "run.txt" in fn:
                slow = {l.split()[0] for l in open(os.path.join(dp, "run.txt"), encoding="ascii", errors="replace") if " SLOW " in l}
            for d in dn:
                lg = os.path.join(dp, d, "HalfSwordVR.log")
                if not d.startswith("droop") or "__" not in d or not os.path.isfile(lg) or d in slow: continue
                e = {}
                for l in open(lg, encoding="utf-8", errors="replace"):
                    m = re.search(r"EXPECT \w+: (\w+) .*?\(is ([-\d.e+]+)\)", l)
                    if m: e[m.group(1)] = float(m.group(2))
                if e.get("held_r", 0) < 1: continue
                R[d.split("__", 1)[1]].append(e)
        med = lambda es, k: statistics.median([x[k] for x in es if k in x]) if any(k in x for x in es) else float("nan")
        return {c: {"droop": med(es, "one_turn_r_slow"), "lag": med(es, "one_gap_r_slow"), "n_slow": med(es, "one_n_r_slow"), "n": len(es)} for c, es in R.items()}
    cur = {}
    for r in a: cur.update(load(r))
    b = load(base) if base else {}
    print("cell | droop deg (slow turn) | hand lag cm (slow) | slow ticks | n" + (" | droop vs base | base droop" if b else ""))
    for c in sorted(cur, key=lambda c: (c.split("_")[1], ["min", "med"].index(c.split("_")[0]))):
        v = cur[c]; row = f"{c} | {v['droop']:.1f} | {v['lag']:.1f} | {v['n_slow']:.0f} | {v['n']}"
        if c in b and b[c]["droop"] > 0: row += f" | {100 * (v['droop'] / b[c]['droop'] - 1):+.0f}% | {b[c]['droop']:.1f}"
        print(row)
    sys.exit()
src = open(os.path.join(here, "gen.py"), encoding="utf-8").read()
ns = {"__file__": os.path.join(here, "gen.py")}
exec(src.split("variant = os.environ")[0], ns)   # W, SIZES, steps templates from gen.py
REPO, W, SIZES = ns["REPO"], ns["W"], ns["SIZES"]
t1 = open(os.path.join(ns["cases"], "damp-sweep", "steps-med_arming_1h.txt"), encoding="utf-8").read().splitlines()
CELLS = [(s, w) for s in ("min", "med") for w in ("axe2h", "mace2h", "pollaxe", "mace1h")]
def steps(size, weapon):
    v = SIZES[size]; out = []
    for l in t1:
        if l.startswith("#"):
            if out: continue
            l = f"# droop {size}_{weapon}_1h: {size} Willie (MR/Weight/Height {v}), {weapon} one-handed, his arm-out still hold droop-dec13-{size}.csv"
        elif "pawn_set Muscle Rate" in l: l = f"0.7:hsvr.pawn_set Muscle Rate {v}"
        elif "passport_set Weight" in l: l = f"0.7:hsvr.passport_set Weight {v}"
        elif "passport_set Height" in l: l = f"0.7:hsvr.passport_set Height {v}"
        elif "give_weapon" in l: l = l.split("hsvr.give_weapon")[0] + "hsvr.give_weapon " + W[weapon]
        elif "ctl_replay C:" in l:
            t = l.split(":hsvr.ctl_replay ", 1)[0]
            l = f"{t}:hsvr.ctl_replay {REPO}\\tools\\pctest\\cases\\weight\\droop-dec13-{size}.csv 0.5"
        elif "expect one_gap_r_mid" in l:
            p = l.split(":hsvr.")[0]
            out += [f"{p}:hsvr.expect one_turn_r_slow < 1000 (report) droop: median deg the weapon is off the controller under 1 m/s",
                    f"{p}:hsvr.expect one_gap_r_slow < 1000 (report) hand lag: median cm under 1 m/s",
                    f"{p}:hsvr.expect one_n_r_slow >= 0 (record) ticks under 1 m/s"]
        out.append(l)
    name = f"steps-droop-{size}_{weapon}_1h.txt"
    open(os.path.join(here, name), "w", encoding="utf-8", newline="\n").write("\n".join(out) + "\n")
    return name
runs = int(os.environ.get("RUNS", "2"))
rows = [f"droop{r}__{s}_{w}_1h|{steps(s, w)}|dev_overswing=1" for r in range(1, runs + 1) for s, w in CELLS]
open(os.path.join(here, "list-droop.txt"), "w", encoding="utf-8", newline="\n").write(
    "\n".join([f"# droop check: {runs} runs, {len(CELLS)} cells, one hand; run with -BaseIni <ini>"] + rows) + "\n")
print(len(CELLS), "cells,", len(rows), "cases -> list-droop.txt")
