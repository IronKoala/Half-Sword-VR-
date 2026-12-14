# Weight ladder table: py -I table.py <results folder> [--base <baseline results folder>] [--fast]
# Results folder = a run-parallel.ps1 / run-suite.ps1 -Out (chunk folders are searched). Medians over runs per cell.
# Prints every cell (lag cm / trail deg / overswing), his spec's orderings that fail, and, with --base, each cell's change
# against the baseline, flagging any cell that moved more than 15% that the change was not meant for.
import os, re, sys, statistics, collections
args = sys.argv[1:]
base_dir = None
if "--base" in args:
    i = args.index("--base"); base_dir = args[i + 1]; del args[i:i + 2]
fast_only = "--fast" in args
args = [a for a in args if a != "--fast"]
KEYS1 = {"lag": "one_gap_r_mid", "trail": "one_turn_r_mid", "trail_fast": "one_turn_r_fast", "over": "over_deg_r", "follow": "follow_r"}
KEYS2 = {"lag": "two_hold_lag_mean", "trail": "two_turn_mean", "trail_fast": "two_wrist_mean", "over": "over2_deg_r", "follow": "follow2_r"}
def case_dirs(root):
    slow = set()
    for dp, dn, fn in os.walk(root):
        if "run.txt" in fn and fast_only:
            slow |= {l.split()[0] for l in open(os.path.join(dp, "run.txt"), encoding="ascii", errors="replace") if " SLOW " in l}
        for d in dn:
            if "__" in d and not d.startswith("droop") and os.path.isfile(os.path.join(dp, d, "HalfSwordVR.log")) and d not in slow:  # droop cells share cell names
                yield d, os.path.join(dp, d, "HalfSwordVR.log")
def load(root):
    R = collections.defaultdict(list)
    for name, log in case_dirs(root):
        cell = name.split("__", 1)[1]          # size_weapon_Nh
        e, mass = {}, 0.0
        for l in open(log, encoding="utf-8", errors="replace"):
            m = re.search(r"EXPECT \w+: (\w+) .*?\(is ([-\d.e+]+)\)", l)
            if m: e[m.group(1)] = float(m.group(2))
            m = re.search(r"Hold: right hand holds (\S+): mass ([\d.]+) kg", l)
            if m and "Fists" not in m.group(1): mass = float(m.group(2))
        if e.get("held_r", 0) < 1:
            print(f"# skipped {name}: weapon not held", file=sys.stderr); continue
        if cell.endswith("_2h") and e.get("two_hand", 0) < 1:
            print(f"# skipped {name}: second hand never took it", file=sys.stderr); continue
        e["mass"] = mass
        R[cell].append(e)
    out = {}
    for cell, es in R.items():
        keys = KEYS2 if cell.endswith("_2h") else KEYS1
        v = {k: statistics.median([e[x] for e in es if x in e and e[x] >= 0]) if any(x in e and e[x] >= 0 for e in es) else float("nan") for k, x in keys.items()}
        v["mass"] = statistics.median([e["mass"] for e in es]); v["n"] = len(es)
        out[cell] = v
    return out
cur = {}
for a in args: cur.update(load(a))
base = load(base_dir) if base_dir else {}
SIZES = ["min", "med", "giga"]
order = lambda c: (c.endswith("_2h"), SIZES.index(c.split("_")[0]) if c.split("_")[0] in SIZES else 9, c)
print("cell | kg | lag cm | trail deg | trail fast deg | overswing deg | follow | n" + (" | lag vs base | trail vs base | follow vs base" if base else ""))
for c in sorted(cur, key=order):
    v = cur[c]
    row = f"{c} | {v['mass']:.2f} | {v['lag']:.1f} | {v['trail']:.1f} | {v['trail_fast']:.1f} | {v['over']:.1f} | {v.get('follow', float('nan')):.2f} | {v['n']}"
    if base and c in base:
        b = base[c]
        dl = 100 * (v["lag"] / b["lag"] - 1) if b["lag"] > 0 else float("nan")
        dt = 100 * (v["trail"] / b["trail"] - 1) if b["trail"] > 0 else float("nan")
        bf, vf = b.get("follow", float("nan")), v.get("follow", float("nan"))
        df = 100 * (vf / bf - 1) if bf == bf and bf > 0 and vf == vf else float("nan")
        flag = "  <-- moved" if abs(dl) > 15 or abs(dt) > 15 or abs(df) > 15 else ""
        row += f" | {dl:+.0f}% | {dt:+.0f}% | {df:+.0f}%{flag}"
    print(row)
# His spec (weapon-weight-spec, Matthew 2026-12-08) as checks. "heavier" = more lag AND/OR trail; a check passes when the
# heavier cell's trail (deg, 1-3 m/s) is at least the lighter's (5% slack for run noise). 1:1 = his Dec 8 headset numbers:
# about 3 cm and under 10 deg at 1-3 m/s.
fails, passes = [], 0
def get(c, k="trail"):
    return cur.get(c, {}).get(k, float("nan"))
def heavier(a, b, why):
    # "heavier" by follow (the weapon keeps up with less of the top of a swing) where both cells have it: where the turn sits at
    # its strength cap the median trail angle hardly moves (Dec 13), so follow is the reading that does. Else by trail.
    global passes
    fa, fb = get(a, "follow"), get(b, "follow")
    if fa == fa and fb == fb and fa > 0 and fb > 0:
        if fa <= fb * 1.05: passes += 1
        else: fails.append(f"{a} (follow {fa:.2f}) should keep up less than {b} (follow {fb:.2f}): {why}")
        return
    x, y = get(a), get(b)
    if x != x or y != y: return
    if x >= y * 0.95: passes += 1
    else: fails.append(f"{a} ({x:.1f} deg) should trail more than {b} ({y:.1f} deg): {why}")
def one_to_one(c, why):
    global passes
    l, t = get(c, "lag"), get(c, "trail")
    if l != l or t != t: return
    if l <= 3.5 and t < 10.0: passes += 1
    else: fails.append(f"{c} should be about 1:1 (<=3 cm, <10 deg) but is {l:.1f} cm / {t:.1f} deg: {why}")
for s in SIZES:
    heavier(f"{s}_arming_1h", f"{s}_knife_1h", "1H sword > dagger")
    heavier(f"{s}_axe1h_1h", f"{s}_arming_1h", "1H axe > 1H sword")
    heavier(f"{s}_mace1h_1h", f"{s}_axe1h_1h", "1H mace > 1H axe")
    heavier(f"{s}_axe2h_2h", f"{s}_bastard_2h", "2H axe > longsword")
    heavier(f"{s}_mace2h_2h", f"{s}_axe2h_2h", "2H mace/hammer > 2H axe")
    for w, h in (("knife", 1), ("arming", 1), ("axe1h", 1), ("mace1h", 1), ("bastard", 1), ("bastard", 2), ("axe2h", 2), ("mace2h", 2), ("pollaxe", 2)):
        if s != "giga":
            nxt = SIZES[SIZES.index(s) + 1]
            heavier(f"{s}_{w}_{h}h", f"{nxt}_{w}_{h}h", f"a {s} Willie finds it heavier than a {nxt} one")
for w in ("knife", "arming"):
    one_to_one(f"med_{w}_1h", "medium: daggers, small swords 1:1")
for w in ("knife", "arming", "axe1h", "mace1h"):
    one_to_one(f"giga_{w}_1h", "giga: all 1H weapons 1:1")
print(f"\nspec checks: {passes} pass, {len(fails)} fail")
for f in fails: print("  FAIL " + f)
