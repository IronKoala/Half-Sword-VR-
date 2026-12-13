# Apply playtest feel notes to the per-kind values of his ini, one cell at a time (thread "Stabilize weapon weight tuning").
# A note is (kind, size, param, change): size min / med / giga; param lag, trail, stop, turn, lag_two, trail_two, stop_two
# (x the matching pose_kind_<kind>_<param>_<small|med|big>) or cap, cap_two (pose_kind_<kind>_cap[_two]_<...>).
# change: "+X%" more lag / trail / overshoot (value / (1 + X)), "-X%" for a cap (value x (1 - X)).
# Before a min or giga value changes, the medium value is pinned (_med set to what a medium Willie gets now), so a min note
# never moves medium and a medium note never moves min or giga: each cell of the ladder moves alone.
# Usage: python3 -I apply_kind_notes.py <ini in> <ini out> <notes file: one "kind size param change" a line, # comments>
import math, re, sys
src, dst, notes = sys.argv[1:4]
text = open(src, encoding="utf-8", errors="replace").read()
lines = text.split("\n")
def get(key, default=None):
    for l in lines:
        if l.startswith(key + "="):
            return float(l.split("=", 1)[1].split(";")[0])
    return default
def put(key, val):
    s = f"{key}={val:.4g}"
    for i, l in enumerate(lines):
        if l.startswith(key + "="):
            lines[i] = s
            return
    raise SystemExit(f"{key} not in the ini (run the mod once so it adds its new settings)")
am = min(0.95, max(0.05, get("pose_kind_med_at", 0.46)))
def effective(lo, hi, mid, a):
    lo, hi = max(0.01, lo), max(0.01, hi)
    if mid is None or mid <= 0:
        return math.exp(math.log(lo) + (math.log(hi) - math.log(lo)) * a)
    mid = max(0.01, mid)
    if a <= am:
        return math.exp(math.log(lo) + (math.log(mid) - math.log(lo)) * (a / am))
    return math.exp(math.log(mid) + (math.log(hi) - math.log(mid)) * ((a - am) / (1 - am)))
def keys(kind, param):
    if param.startswith("cap"):
        two = param == "cap_two"
        b = f"pose_kind_{kind}_cap{'_two' if two else ''}"
        return b + "_small", b + "_big", b + "_med"
    two = param.endswith("_two")
    p = param[:-4] if two else param
    b = f"pose_kind_{kind}_{p}{'_two' if two else ''}"
    return b + "_small", b + "_big", b + "_med"
log = []
for raw in open(notes, encoding="utf-8"):
    raw = raw.split("#", 1)[0].strip()
    if not raw:
        continue
    kind, size, param, change = raw.split()
    ks, kb, km = keys(kind, param)
    lo, hi, mid = get(ks, 1.0), get(kb, 1.0), get(km, -1.0)
    now = {"min": effective(lo, hi, mid, 0.0), "med": effective(lo, hi, mid, am), "giga": effective(lo, hi, mid, 1.0)}
    x = float(change.strip("+-%")) / 100.0
    new = now[size] * (1 - x) if param.startswith("cap") else now[size] / (1 + x)
    if param.startswith("cap"):
        new = min(1.0, new)
    if mid <= 0:
        put(km, now["med"])   # pin medium where it is before an end moves
    put({"min": ks, "med": km, "giga": kb}[size], new)
    log.append(f"{kind} {size} {param} {change}: {({'min': ks, 'med': km, 'giga': kb}[size])} {now[size]:.3f} -> {new:.3f}")
open(dst, "w", encoding="utf-8", newline="").write("\n".join(lines))
print("\n".join(log))
