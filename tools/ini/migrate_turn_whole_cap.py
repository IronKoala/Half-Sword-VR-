# Dec 13: pose_kind_<kind>_turn_* / _turn_two_* now scale the hand's WHOLE turn cap (the weight it holds up included); before,
# they scaled only what was left after the weapon's weight about the grip, x the heavy-weapon cut (a medium 1H mace: 1.5 of
# 8.4 N m), so a value t changed the cap by only s x (1 - t), s = that share. This rewrites each turn value so the cap he plays
# today stays where it is: t_new = 1 - s x (1 - t_old), with s measured per kind x size x hands (shares file from the ladder
# logs: "kind size hands share" a line, size min/med/giga, hands 1/2). _med is pinned at the converted medium value.
# Usage: python3 -I migrate_turn_whole_cap.py <ini in> <ini out> <shares file>
import math, sys
src, dst, shares_f = sys.argv[1:4]
lines = open(src, encoding="utf-8", errors="replace").read().split("\n")
def get(key, default=None):
    for l in lines:
        if l.startswith(key + "="):
            return float(l.split("=", 1)[1].split(";")[0])
    return default
def put(key, val):
    for i, l in enumerate(lines):
        if l.startswith(key + "="):
            lines[i] = f"{key}={val:.4g}"
            return
    raise SystemExit(f"{key} not in the ini")
am = min(0.95, max(0.05, get("pose_kind_med_at", 0.46)))
def effective(lo, hi, mid, a):
    lo, hi = max(0.01, lo), max(0.01, hi)
    if mid is None or mid <= 0:
        return math.exp(math.log(lo) + (math.log(hi) - math.log(lo)) * a)
    mid = max(0.01, mid)
    if a <= am:
        return math.exp(math.log(lo) + (math.log(mid) - math.log(lo)) * (a / am))
    return math.exp(math.log(mid) + (math.log(hi) - math.log(mid)) * ((a - am) / (1 - am)))
shares = {}
for raw in open(shares_f, encoding="utf-8"):
    raw = raw.split("#", 1)[0].split()
    if len(raw) == 4:
        shares[(raw[0], raw[1], raw[2])] = float(raw[3])
kinds = ["sword1h", "sword2h", "mace1h", "mace2h", "axe1h", "axe2h", "polearm", "dagger"]
for k in kinds:
    for hands, b in (("1", f"pose_kind_{k}_turn"), ("2", f"pose_kind_{k}_turn_two")):
        ks, kb, km = b + "_small", b + "_big", b + "_med"
        lo, hi, mid = get(ks), get(kb), get(km)
        if lo is None or hi is None:
            continue
        now = {"min": effective(lo, hi, mid, 0.0), "med": effective(lo, hi, mid, am), "giga": effective(lo, hi, mid, 1.0)}
        if all(abs(v - 1.0) < 1e-6 for v in now.values()):
            continue
        new = {}
        for size, v in now.items():
            s = shares.get((k, size, hands))
            if s is None:  # unmeasured cell: the nearest measured size of that kind, else the kind's other hands, else 0.2
                s = next((shares[(k, z, hands)] for z in ("med", "min", "giga") if (k, z, hands) in shares),
                         next((shares[(k, z, h)] for z in ("med", "min", "giga") for h in "12" if (k, z, h) in shares), 0.2))
            new[size] = 1.0 - s * (1.0 - v)
        put(ks, new["min"]); put(kb, new["giga"]); put(km, new["med"])
        print(f"{b}: min {now['min']:.3f}->{new['min']:.3f}, med {now['med']:.3f}->{new['med']:.3f}, giga {now['giga']:.3f}->{new['giga']:.3f}")
open(dst, "w", encoding="utf-8", newline="").write("\n".join(lines))
