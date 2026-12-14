import os, re, sys, statistics as st
root = sys.argv[1]
KIND = {"arming": "sword1h", "bastard": "sword2h", "knife": "dagger", "mace1h": "mace1h", "mace2h": "mace2h",
        "axe1h": "axe1h", "axe2h": "axe2h", "pollaxe": "polearm"}
pat = re.compile(r"\(cap ([\d.]+) N m: its weight about the grip ([\d.]+) of his ([\d.]+)")
cells = {}
for d, _, fs in os.walk(root):
    if "HalfSwordVR.log" not in fs: continue
    case = os.path.basename(d)
    if "__" not in case: continue
    cell = case.split("__", 1)[1]
    size, wpn, hands = cell.split("_")
    on = False
    for l in open(os.path.join(d, "HalfSwordVR.log"), encoding="utf-8", errors="replace"):
        if "Script: hsvr.two_reset" in l: on = True
        elif on and "EXPECT" in l and ("one_gap_r_mid" in l or "two_hold_lag_mean" in l): break
        elif on and "Hold:" in l:
            m = pat.search(l)
            if m:
                x, c, f = map(float, m.groups())
                if x > 0: cells.setdefault((KIND[wpn], size, "1", cell), []).append((x - min(c, f)) / x)
print("# kind size hands share   (median (cap - carry)/cap over Hold lines, hsvr.two_reset to the lag read; base-5FC64812 ladder, his ini 4EB895BF, 3 runs)")
print("# all lines are one-hand holds (min_pollaxe_2h: the second hand never took it); 2-hand cells log no cap/carry breakdown, so migrate_turn_whole_cap.py falls back to the kind's one-hand share for them")
for (k, s, h, cell), v in sorted(cells.items(), key=lambda t: (t[0][0], ["min", "med", "giga"].index(t[0][1]), t[0][2])):
    print(f"{k} {s} {h} {st.median(v):.3f}   # {cell}, {len(v)} lines, p25 {st.quantiles(v, n=4)[0]:.3f} p75 {st.quantiles(v, n=4)[2]:.3f}")
