# Summarise dev_inertia_probe lines (InertiaProbe:) per case folder: the held test weapon's read conditioning vs the
# engine's formula, its extents, the joints that set them and the solver's inertia over the mod's.
# usage: py probe_table.py <results root>
import os, re, sys

root = sys.argv[1]
num = r"(-?[\d.]+(?:e-?\d+)?)"
main = re.compile(r"\[\s*([\d.]+)\].*InertiaProbe: (right|left) (\S+?)( \(picked up\))?: M ([\d.]+) kg.*?InvI .*?\(I ([\d]+)/([\d]+)/([\d]+) kg cm\^2\), s read ([\d.]+)/([\d.]+)/([\d.]+), s by formula ([\d.]+)/([\d.]+)/([\d.]+);.*?"
                  r"half in the mass frame ([\d.]+)/([\d.]+)/([\d.]+); E ([\d.]+)/([\d.]+)/([\d.]+).*?solver ([\d]+)/([\d]+)/([\d]+) kg cm\^2, mod's ([\d]+)/([\d]+)/([\d]+) -> solver/mod ([\d.]+)/([\d.]+)/([\d.]+), raw/mod ([\d.]+)/([\d.]+)/([\d.]+); (\d+) constraints")
joint = re.compile(r"InertiaProbe:   (right|left) (\S+) constraint (\d+): joint #(\d+) side (\d), other (.*?) \(InvM ([^)]*)\), connector \(([^)]*)\) item, \(([^)]*)\) from CoM")
cases = []
for dp, dn, fn in os.walk(root):
    if "HalfSwordVR.log" in fn and "__" in os.path.basename(dp):
        cases.append(dp)
for dp in sorted(cases):
    name = os.path.basename(dp)
    lines = open(os.path.join(dp, "HalfSwordVR.log"), encoding="utf-8", errors="replace").read().splitlines()
    reads = []
    for i, l in enumerate(lines):
        m = main.search(l)
        if not m: continue
        g = m.groups()
        js = []
        for l2 in lines[i + 1:i + 1 + int(g[-1])]:
            mj = joint.search(l2)
            if mj: js.append(mj.groups())
        reads.append((g, js))
    # the test weapon: the right hand's last weapon (the case gives it after the start weapon)
    right = reads  # either hand (g_jh side 0 = left; logs before the label fix said the opposite)
    if not right:
        print(f"== {name}: no right-hand reads"); continue
    from collections import Counter
    cnt = Counter(r[0][2] for r in right if "Fists" not in r[0][2])
    if not cnt:
        print(f"== {name}: no right-hand weapon reads"); continue
    w = cnt.most_common(1)[0][0]
    rw = [r for r in right if r[0][2] == w]
    print(f"== {name}: {w}, {len(rw)} reads")
    worst = 0.0
    for g, js in rw:
        for a, b in zip(g[8:11], g[11:14]):
            a, b = float(a), float(b)
            worst = max(worst, abs(a - b) / max(b, 1e-6))
    g0, js0 = rw[0]
    print(f"   M {g0[4]} kg, raw I {g0[5]}/{g0[6]}/{g0[7]}; s read vs formula: worst rel diff {worst:.4f} over all reads")
    seen = set()
    for g, js in rw:
        key = (g[14:20], tuple(j[7] for j in js))
        if key in seen: continue
        seen.add(key)
        print(f"   t {g[0]}{g[3] or ''}: half-bounds {g[14]}/{g[15]}/{g[16]}, E {g[17]}/{g[18]}/{g[19]}, s {g[8]}/{g[9]}/{g[10]}, solver {g[20]}/{g[21]}/{g[22]}, mod {g[23]}/{g[24]}/{g[25]}, solver/mod X/Y {g[26]}/{g[27]}, raw/mod {g[29]}/{g[30]}; {g[-1]} constraints")
        for j in js:
            print(f"      #{j[3]} side {j[4]} other {j[5]} (InvM {j[6]}), connector item ({j[7]}), from CoM mass frame ({j[8]})")
