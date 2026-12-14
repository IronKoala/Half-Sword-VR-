# Apply playtest feel notes to the per-kind values of his ini, one cell at a time (thread "Stabilize weapon weight tuning").
# A note is (kind, size, param, change): size min / med / giga; param lag, trail, stop, turn, lag_two, trail_two, stop_two
# (x the matching pose_kind_<kind>_<param>_<small|med|big>) or cap, cap_two (pose_kind_<kind>_cap[_two]_<...>).
# change: "+X%" more lag / trail / overshoot (value / (1 + X)), "-X%" for a cap (value x (1 - X)).
# Before a min or giga value changes, the medium value is pinned (_med set to what a medium Willie gets now), so a min note
# never moves medium and a medium note never moves min or giga: each cell of the ladder moves alone.
# Usage: python3 -I apply_kind_notes.py <ini in> <ini out> <notes file: one "kind size param change" a line, # comments>
#        [--gain lag=2.5,trail=3,stop=3] [--turn-kinds mace1h,mace2h,axe1h,axe2h,sword2h,polearm]
# --turn-kinds: for these kinds a trail note goes on turn (one hand) / turn_two (two hands), the turn's strength cap, as
# "+X%" = value / (1 + X), never above 1. The Dec 13 ladder logs (saturation.md) showed their turn sits at that cap for most of
# a swing (maces/axes 50-86% one hand, medium/giga 2H 98-100%), where the trail stiffness barely moves anything. Since Dec 13
# turn scales the whole cap (migrate_turn_whole_cap.py converts an older ini first).
# --gain: the weapon ladder (Dec 13) showed a stiffness step moves the measured feel far less than the step itself (trail keys
# cut 9-12% moved the measured trail 0-7%; lag 10-15% moved the gap 4-7%): the hold's other limits (turn strength cap, swing
# cap, the two hands' own spacing) carry most of it. So a note "+X%" is applied as +gain*X% to that param (and its _two), so
# that what he feels moves by about X. Caps are a speed limit taken directly and are never scaled.
import math, re, sys
gain = {}
for i, a in enumerate(sys.argv):
    if a == "--gain":
        for kv in sys.argv[i + 1].split(","):
            k_, v_ = kv.split("=")
            gain[k_.strip()] = float(v_)
turn_kinds = set()
for i, a in enumerate(sys.argv):
    if a == "--turn-kinds":
        turn_kinds = set(sys.argv[i + 1].split(","))
args = [a for a in sys.argv[1:] if not a.startswith("--") and "=" not in a and "," not in a]
src, dst, notes = args[0:3]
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
    m = re.match(r"pose_kind_(\w+?)_turn_two_(small|big|med)$", key)
    if m:  # new in Dec 13 (turn_two): goes after that kind's trail_two_med, 1 / 1 / -1 = as before
        anchor = f"pose_kind_{m.group(1)}_trail_two_med="
        for i, l in enumerate(lines):
            if l.startswith(anchor):
                b = f"pose_kind_{m.group(1)}_turn_two_"
                lines[i + 1:i + 1] = [b + "small=1", b + "big=1", b + "med=-1"]
                return put(key, val)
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
    asked = param
    if param == "droop":  # Dec 13 droop test: a still hold sags by its weight / the turn STIFFNESS (the cap never binds there),
        param = "trail"   # so "+X% droop" = trail stiffness / (1 + X), as asked (no --gain, never routed to turn)
        x_raw_droop = True
    else:
        x_raw_droop = False
    if not x_raw_droop and kind in turn_kinds and param in ("trail", "trail_two"):
        param = "turn" if param == "trail" else "turn_two"
    ks, kb, km = keys(kind, param)
    lo, hi, mid = get(ks, 1.0), get(kb, 1.0), get(km, -1.0)
    now = {"min": effective(lo, hi, mid, 0.0), "med": effective(lo, hi, mid, am), "giga": effective(lo, hi, mid, 1.0)}
    x = float(change.strip("+-%")) / 100.0
    capped = param.startswith("cap") or param.startswith("turn")
    if not capped and not x_raw_droop:
        x *= gain.get(param[:-4] if param.endswith("_two") else param, 1.0)
    new = now[size] * (1 - x) if param.startswith("cap") else now[size] / (1 + x)
    if capped:
        new = min(1.0, new)
    if mid <= 0:
        put(km, now["med"])   # pin medium where it is before an end moves
    put({"min": ks, "med": km, "giga": kb}[size], new)
    log.append(f"{kind} {size} {asked} {change}{' as ' + param if param != asked else ''} (applied {x * 100:.0f}%): {({'min': ks, 'med': km, 'giga': kb}[size])} {now[size]:.3f} -> {new:.3f}")
open(dst, "w", encoding="utf-8", newline="").write("\n".join(lines))
print("\n".join(log))
