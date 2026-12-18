# Weight ladder saturation: per cell, is the trail set by the turn's stiffness or by a cap?
# py -I saturation.py <results folder> [<results folder> ...]  -> markdown on stdout
# Window per case: from "hsvr.two_reset" (else the "weapon in the right hand" expect) to the first measured result
# (one_gap_r_mid / two_hold_lag_mean). In it, per case:
#   torque@cap  % of the window's "Hold: right <weapon> (...cap C N m ... carried F N, T N m)" lines whose TRUE turn torque
#               (3 x T: the joint reads the last of 3 substeps at ~72 fps, as hold_ratio.py) is at least 0.95 x C. Dec 18: the
#               old count of "(at its cap)" texts read 0% on the honest hold (the joint hold never prints it), while hold_ratio.py
#               showed true/cap p50 1.0-1.4 on the heavy 1H cells.
#   true/cap    median of those 3 x T / C. Two-hand windows log "Hold: <weapon> (flat arms, two hands ...)" lines with no cap,
#               so their torque@cap and true/cap read nan (hold_ratio.py reads the one-hand lines around the window instead).
#   force@cap   % of those lines whose hand force is "(at its cap)" (the pull's force cap)
#   edge        mean "% into the wrist's edge" of the "(flat arm ...)" lines (the wrist's angle limit)
#   swingcap    capped ticks / window ticks, from the "SwingCap: ... N tick(s) capped" lines (window ticks = seconds / mean hold dt)
#   K turn      median turn stiffness N m/rad and its cap N m from the "(flat arm" lines
# plus the last "Kind:" multipliers, the swing cap's kind factor and the body ("Strength: body size", "tuning gain for his size").
# Medians over the cell's runs.
import os, re, sys, statistics, collections

def cases(roots):
    for root in roots:
        for dp, dn, fn in os.walk(root):
            for d in dn:
                if "__" in d and os.path.isfile(os.path.join(dp, d, "HalfSwordVR.log")):
                    yield d.split("__", 1)[1], os.path.join(dp, d, "HalfSwordVR.log")

HOLD = re.compile(r"Hold: right (\S+) \(.*?cap ([\d.]+) N m.*?carried [\d.]+ N, ([\d.]+) N m")
T = lambda l: float(re.match(r"\[\s*([\d.]+)\]", l).group(1)) if re.match(r"\[\s*([\d.]+)\]", l) else None

def one(log):
    L = open(log, encoding="utf-8", errors="replace").read().splitlines()
    s = next((i for i, l in enumerate(L) if "Script: hsvr.two_reset" in l), None)
    if s is None: s = next((i for i, l in enumerate(L) if "EXPECT" in l and "held_r = 1" in l), None)
    if s is None: return None
    e = next((i for i in range(s, len(L)) if "EXPECT" in L[i] and re.search(r"one_gap_r_mid|two_hold_lag_mean", L[i])), None)
    if e is None: return None
    W = L[s:e]
    held = [l for l in W if re.search(r"Hold: (left|right) point held", l)]
    tr = [3.0 * float(m.group(3)) / float(m.group(2)) for l in W for m in [HOLD.search(l)]
          if m and "Fists" not in m.group(1) and float(m.group(2)) > 0]
    tq = sum(1 for x in tr if x >= 0.95)
    fc = sum(1 for l in held if re.search(r"hand force [\d.]+ N \(at its cap\)", l))
    dts = [float(m.group(1)) for l in held for m in [re.search(r"dt ([\d.]+)", l)] if m]
    flat = [l for l in W if "(flat arm" in l]
    edge = [float(m.group(1)) for l in flat for m in [re.search(r"(\d+)% into the wrist's edge", l)] if m]
    kt = [float(m.group(1)) for l in flat for m in [re.search(r"turn ([\d.]+) N m/rad", l)] if m]
    kc = [float(m.group(1)) for l in flat for m in [re.search(r"\(cap ([\d.]+) N m", l)] if m]
    capped = sum(int(m.group(1)) for l in W if "SwingCap:" in l for m in [re.search(r"(\d+) tick\(s\) capped", l)] if m)
    t0, t1 = T(W[0]), T(L[e])
    secs = (t1 - t0) if t0 is not None and t1 is not None else 0
    ticks = secs / statistics.median(dts) if dts and secs > 0 else 0
    kind = [l for l in L[:e] if re.search(r"Kind: right hand, .*\((one|two) hands?\): lag", l)]
    kcap = [l for l in L[:e] if re.search(r"Kind: right hand, .*swing cap x", l)]
    kind_s = re.sub(r"^.*\((one hand|two hands)\): ", r"\1: ", kind[-1]) if kind else "-"
    kind_s = kind_s.replace(" (pull stiffness)", "").replace(" (turn stiffness)", "")
    kcap_s = re.search(r"swing cap (x[\d.]+)", kcap[-1]).group(1) if kcap else "x1"
    body = [l for l in L[:e] if "Strength: body size" in l]
    gain = [m.group(1) for l in flat for m in [re.search(r"x ([\d.]+) tuning gain for his size", l)] if m]
    body_s = re.sub(r"^.*body size: ", "", body[-1]) if body else "-"
    return dict(tq=100 * tq / len(tr) if tr else float("nan"), tr=statistics.median(tr) if tr else float("nan"), fc=100 * fc / len(held) if held else float("nan"),
                edge=statistics.mean(edge) if edge else float("nan"), sc=100 * capped / ticks if ticks else float("nan"),
                kt=statistics.median(kt) if kt else float("nan"), kc=statistics.median(kc) if kc else float("nan"),
                kind=kind_s, kcap=kcap_s, body=body_s, gain=gain[-1] if gain else "-", n_hold=len(held))

R = collections.defaultdict(list)
for cell, log in cases(sys.argv[1:]):
    r = one(log)
    if r: R[cell].append(r)
SIZES = ["min", "med", "giga"]
order = lambda c: (c.endswith("_2h"), SIZES.index(c.split("_")[0]) if c.split("_")[0] in SIZES else 9, c)
med = lambda rs, k: statistics.median([r[k] for r in rs if r[k] == r[k]]) if any(r[k] == r[k] for r in rs) else float("nan")
print("| cell | n | torque@cap % | true/cap p50 | force@cap % | wrist edge % | swing cap clamped % | turn K N m/rad | turn cap N m | verdict | Kind | swing cap kind | size gain | body |")
print("|---|---|---|---|---|---|---|---|---|---|---|---|---|")
for c in sorted(R, key=order):
    rs = R[c]
    tq, fc, ed, sc = med(rs, "tq"), med(rs, "fc"), med(rs, "edge"), med(rs, "sc")
    lim = []
    if tq >= 25: lim.append("turn cap")
    if sc >= 25: lim.append("swing cap")
    if fc >= 25: lim.append("force cap")
    if ed >= 25: lim.append("wrist edge")
    verdict = " + ".join(lim) if lim else "stiffness"
    print(f"| {c} | {len(rs)} | {tq:.0f} | {med(rs,'tr'):.2f} | {fc:.0f} | {ed:.0f} | {sc:.0f} | {med(rs,'kt'):.1f} | {med(rs,'kc'):.1f} | {verdict} | {rs[-1]['kind']} | {rs[-1]['kcap']} | x{rs[-1]['gain']} | {rs[-1]['body']} |")
