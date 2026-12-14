# dec14-flat-ref table: per ladder cell, the flat game's tip speed (Whoosh: swing peaks of the right-hand weapon, p90 x1.3,
# the VR method) beside VR base / A / B from the same method (weight-ladder/whoosh.py), and the flat guard sag:
#   idle  = 5 s, no input; attack = 5 s, attack held, mouse still. Median over every "ArmTrace aim:" line of all runs:
#   weapon deg off its animated aim, and how far the end the animation holds higher sits below it (deg).
#   two-handed cells: off-hand grip cm from weapon_lSocket (median), and the share of guard ticks the game had it attached.
# usage: py table.py <flat results> [label=<VR results> ...]
import os, re, sys, statistics, collections
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "weight-ladder"))
flat_root = sys.argv[1]
vr = [a.split("=", 1) for a in sys.argv[2:]]
pk = re.compile(r"Whoosh: swing: your right (\S+) peak ([\d.]+) m/s")
aim = re.compile(r"ArmTrace aim: weapon ([\d.-]+) deg off its animated aim, raised end ([\d.-]+) deg below it \| off hand: grip ([\d.-]+) cm from weapon_lSocket, attached (-?\d), two-handed (-?\d)")
step = re.compile(r"Script: [\d.]+ s: hsvr\.(arm_trace [\d.]+|input Right_Guard_Axis)")
tipx = re.compile(r"arm_trace_tip_speed >= 0 \(is ([\d.]+)\)")
def p90(v):
    v = sorted(v); return v[min(len(v) - 1, int(0.9 * (len(v) - 1) + 0.5))] if v else None
def med(v): return statistics.median(v) if v else None
def load_vr(root):
    R = collections.defaultdict(list)
    for dp, dn, fn in os.walk(root):
        name = os.path.basename(dp)
        if "HalfSwordVR.log" not in fn or "__" not in name or name.startswith(("droop", "probe", "qc")): continue
        for l in open(os.path.join(dp, "HalfSwordVR.log"), encoding="utf-8", errors="replace"):
            m = pk.search(l)
            if m and "Fists" not in m.group(1): R[name.split("__", 1)[1]].append(float(m.group(2)))
    return R
F = collections.defaultdict(lambda: {"pk": [], "tip": [], "idle": [], "att": [], "two": [], "runs": 0})
for dp, dn, fn in os.walk(flat_root):
    name = os.path.basename(dp)
    if "HalfSwordVR.log" not in fn or "__" not in name: continue
    d = F[name.split("__", 1)[1]]; d["runs"] += 1
    win = None; nstart = 0
    for l in open(os.path.join(dp, "HalfSwordVR.log"), encoding="utf-8", errors="replace"):
        s = step.search(l)
        if s:
            if s.group(1).startswith("arm_trace 0.05"):
                nstart += 1; win = {1: "idle", 2: "att", 3: "swing"}.get(nstart)
            elif s.group(1).startswith("arm_trace 0"): win = None
            continue
        m = pk.search(l)
        if m and "Fists" not in m.group(1) and win == "swing": d["pk"].append(float(m.group(2)))
        t = tipx.search(l)
        if t and "EXPECT" in l and "Down_Mouse set" in l: d["tip"].append(float(t.group(1)) / 100.0)
        a = aim.search(l)
        if a and win in ("idle", "att"):
            d[win].append((float(a.group(1)), float(a.group(2))))
            if int(a.group(5)) == 1: d["two"].append((float(a.group(3)), int(a.group(4))))
V = [(lab, load_vr(root)) for lab, root in vr]
order = lambda c: (["min", "med", "giga"].index(c.split("_")[0]), ["knife", "arming", "axe1h", "mace1h", "bastard", "axe2h", "mace2h", "pollaxe"].index(c.split("_")[1]))
print("cell | runs | flat tip m/s (p90 x1.3, n) | flat raw top tip m/s (median of runs) | " + " | ".join(f"VR {lab} 1h / 2h" for lab, _ in V) +
      " | flat guard idle: off aim / below deg | attack held still: off aim / below deg | flat hands | off-hand cm (attached share)")
for c in sorted(F, key=order):
    d = F[c]
    ft = f"{p90(d['pk']) * 1.3:.1f} ({len(d['pk'])})" if d["pk"] else "-"
    vcols = []
    for lab, R in V:
        x = [f"{p90(R[c + h]) * 1.3:.1f}" if R.get(c + h) else "-" for h in ("_1h", "_2h")]
        vcols.append(" / ".join(x))
    g = lambda k: f"{med([x[0] for x in d[k]]):.1f} / {med([x[1] for x in d[k]]):.1f}" if d[k] else "-"
    tw = d["two"]; nt = len(d["idle"]) + len(d["att"])
    hands = f"2H {len(tw) / nt:.0%}" if nt and tw else ("1H" if nt else "-")
    oh = f"{med([x[0] for x in tw]):.1f} ({sum(x[1] for x in tw) / len(tw):.0%})" if tw else "-"
    rt = f"{med(d['tip']):.1f}" if d["tip"] else "-"
    print(f"{c} | {d['runs']} | {ft} | {rt} | " + " | ".join(vcols) + f" | {g('idle')} | {g('att')} | {hands} | {oh}")
