# What the turn drive did during a ladder case's swing (hsvr.spin_reset .. the one_turn_r_mid read): one line per log.
# py -I turn_read.py <case folder or log> ...
# Kind line (lag/trail/turn x), Hold lines (turn k, cap, carried torque), "point held" lines (deg behind the controller),
# HoldSpike lines (the joint read over 1.5x the turn cap and 20 N m: x over, deg off, item rate vs its target rate).
import re, sys, os, statistics as st
def med(v): return st.median(v) if v else float("nan")
for a in sys.argv[1:]:
    L = os.path.join(a, "HalfSwordVR.log") if os.path.isdir(a) else a
    t0 = t1 = None; kind = ""; hold = []; held = []; spk = []
    lines = open(L, encoding="utf-8", errors="replace").read().splitlines()
    for l in lines:
        m = re.match(r"\[\s*([\d.]+)\]", l)
        if not m: continue
        t = float(m.group(1))
        if t0 is None and ("hsvr.spin_reset" in l or "hsvr.two_reset" in l): t0 = t
        if t0 is not None and t1 is None and ("hsvr.expect one_turn_r_mid" in l or "hsvr.expect two_spin_max" in l): t1 = t
    for l in lines:
        m = re.match(r"\[\s*([\d.]+)\]", l)
        if not m: continue
        t = float(m.group(1))
        if "Kind: right hand" in l and "lag (pull" in l: kind = l.split("(one hand): ")[-1]
        if t0 is None or t1 is None or not (t0 <= t <= t1): continue
        m = re.search(r"\(flat arm, one hand on its grip\).*?turn ([\d.]+) N m/rad.*?\(cap ([\d.]+) N m.*?carried \d+ N, ([\d.]+) N m", l)
        if m: hold.append(tuple(map(float, m.groups())))
        m = re.search(r"Hold: right point held ([\d.]+) cm and ([\d.]+) deg.*?torque ([\d.]+) N m", l)
        if m: held.append(tuple(map(float, m.groups())))
        m = re.search(r"HoldSpike: (?:right|left) .*?joint read \d+ N, ([\d.]+) N m .*?/ ([\d.]+) N m \(x([\d.]+)\); turn ([\d.]+) N m/rad.*?, (\d+) deg off.*?grip stretch ([\d.]+) cm; item turning ([\d.]+) rad/s, its target ([\d.]+) rad/s", l)
        if m: spk.append(tuple(map(float, m.groups())))
    n = os.path.basename(os.path.dirname(L)) if not os.path.isdir(a) else os.path.basename(a.rstrip("/\\"))
    print(f"{n}: swing log {t0}..{t1}; Kind {kind}")
    if hold: print(f"  Hold ({len(hold)}): turn k {med([h[0] for h in hold]):.1f} N m/rad, cap {med([h[1] for h in hold]):.1f} N m, carried {med([h[2] for h in hold]):.1f} N m (max {max(h[2] for h in hold):.1f})")
    if held: print(f"  point held ({len(held)}): {med([h[1] for h in held]):.1f} deg behind (p90 {sorted(h[1] for h in held)[int(len(held)*.9)]:.1f}), hand torque {med([h[2] for h in held]):.1f} N m (max {max(h[2] for h in held):.1f})")
    if spk: print(f"  HoldSpike ({len(spk)} ticks over 1.5x cap & 20 N m; logs at most 20/s): joint {med([s[0] for s in spk]):.0f} N m vs cap {med([s[1] for s in spk]):.1f} (x{med([s[2] for s in spk]):.1f}, max x{max(s[2] for s in spk):.1f}), {med([s[4] for s in spk]):.0f} deg off, item {med([s[6] for s in spk]):.1f} rad/s vs target {med([s[7] for s in spk]):.1f}, grip stretch {med([s[5] for s in spk]):.1f} cm")
    else: print("  HoldSpike: none")
