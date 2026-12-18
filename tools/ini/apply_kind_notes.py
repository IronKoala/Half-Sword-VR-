# Apply playtest feel notes to the per-kind values of his ini, one cell at a time (thread "Stabilize weapon weight tuning").
# A note is (kind, size, param, change): size min / med / giga; param lag, trail, stop, turn, lag_two, trail_two, stop_two
# (x the matching pose_kind_<kind>_<param>_<small|med|big>) or cap, cap_two (pose_kind_<kind>_cap[_two]_<...>).
# change: "+X%" more lag / trail / overshoot / droop (value / (1 + X)), "-X%" less (value / (1 - X)); a cap note is the cap's own
# change (value x (1 +- X)).
# Before a min or giga value changes, the medium value is pinned (_med set to what a medium Willie gets now), so a min note
# never moves medium and a medium note never moves min or giga: each cell of the ladder moves alone.
# Usage: python3 -I apply_kind_notes.py <ini in> <ini out> <notes file: one "kind size param change" a line, # comments>
#        [--gain lag=2.5,trail=3,stop=3] [--turn-kinds mace1h,mace2h,axe1h,axe2h,sword2h,polearm]
# --turn-kinds: for these kinds a trail note goes on turn (one hand) / turn_two (two hands), the turn's strength cap, as
# "+X%" = value / (1 + X), at most 10 (the mod reads 0.01-10; above 1 since Dec 14, up to 10 since Dec 18). The Dec 13 ladder logs (saturation.md) showed their turn sits at that cap for most of
# a swing (maces/axes 50-86% one hand, medium/giga 2H 98-100%), where the trail stiffness barely moves anything. Since Dec 13
# turn scales the whole cap (migrate_turn_whole_cap.py converts an older ini first).
# --gain: the weapon ladder (Dec 13) showed a stiffness step moves the measured feel far less than the step itself (trail keys
# cut 9-12% moved the measured trail 0-7%; lag 10-15% moved the gap 4-7%): the hold's other limits (turn strength cap, swing
# cap, the two hands' own spacing) carry most of it. So a note "+X%" is applied as +gain*X% to that param (and its _two), so
# that what he feels moves by about X. Caps are a speed limit taken directly and are never scaled.
# --at min=0.14,giga=0.77: where on the size line (a = (size - 0.58) / 1.17, the mod's flat_kind_tuning) the "min" and "giga"
# Willies of the notes stand. Default 0 / 1 = the _small / _big ends (the old behaviour). The ladder's Willies (Dec 14 PC read of
# the gain lines) stand at min 0.137, med 0.453, giga 0.770, his own min Willie at 0.00-0.16 and medium at 0.43-0.48. With the
# ends at 0 / 1 a medium note moved the giga cell too (giga sits between _med and _big: eve2's med trail cuts showed up on giga
# mace2h +34%, pollaxe +25%, mace1h +16%). With --at, each note sets the value at its own Willie's spot and holds the value at
# the other two spots: _med is the medium value, _small / _big are solved so the min / giga spots keep theirs.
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
at = {"min": 0.0, "giga": 1.0}
for i, a in enumerate(sys.argv):
    if a == "--at":
        for kv in sys.argv[i + 1].split(","):
            k_, v_ = kv.split("=")
            at[k_.strip()] = float(v_)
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
    pos = {"min": at["min"], "med": am, "giga": at["giga"]}
    now = {k_: effective(lo, hi, mid, a_) for k_, a_ in pos.items()}
    x = float(change.strip("+-%")) / 100.0
    capped = param.startswith("cap") or param.startswith("turn")
    if not capped and not x_raw_droop:
        x *= gain.get(param[:-4] if param.endswith("_two") else param, 1.0)
    # Sign: a cap note is the cap's own change ("-20%" = x0.8, "+20%" = x1.2). Any other note is more (+) or less (-) of what he
    # feels: "+X%" = value / (1 + X), "-X%" = value / (1 - X) ("droop -50%" = twice as stiff, half the droop).
    neg = change.strip().startswith("-")
    if param.startswith("cap"):
        new = now[size] * (1 - x if neg else 1 + x)
    else:
        new = now[size] / (1 - min(0.95, x) if neg else 1 + x)
    if param.startswith("turn"):  # x his arm's whole turn: the mod reads 0.01-10 (above 1 since Dec 14)
        new = min(10.0, new)
    want = dict(now)
    want[size] = new
    # Solve the three stored values so each spot gets want[]: _med = medium; _small / _big from the min / giga spot on the log line
    # through _med (a spot at the end itself is the end value). Unchanged keys are written back unchanged.
    m_ = want["med"]
    def end(v, t):  # value at the end when the spot a fraction t of the way from _med to that end has v
        return math.exp(math.log(m_) + (math.log(max(0.01, v)) - math.log(m_)) / t)
    t_min, t_giga = (am - pos["min"]) / am, (pos["giga"] - am) / (1 - am)
    lo_n, hi_n = end(want["min"], t_min), end(want["giga"], t_giga)
    if param.startswith("turn"):
        lo_n, hi_n, m_ = min(10.0, lo_n), min(10.0, hi_n), min(10.0, m_)
    lo_n, hi_n = max(0.01, lo_n), max(0.01, hi_n)
    if pos["min"] == 0.0 and pos["giga"] == 1.0:   # old behaviour exactly: only the asked key (and the _med pin) are written
        if mid <= 0:
            put(km, now["med"])
        put({"min": ks, "med": km, "giga": kb}[size], new)
    else:
        put(km, m_)
        if abs(lo_n - lo) > 1e-4 * lo: put(ks, lo_n)
        if abs(hi_n - hi) > 1e-4 * hi: put(kb, hi_n)
    log.append(f"{kind} {size} {asked} {change}{' as ' + param if param != asked else ''} (applied {x * 100:.0f}%): {({'min': ks, 'med': km, 'giga': kb}[size])} {now[size]:.3f} -> {new:.3f}"
               + (f" (small {lo:.3f}->{lo_n:.3f}, med {(mid if mid > 0 else now['med']):.3f}->{m_:.3f}, big {hi:.3f}->{hi_n:.3f})"
                  if (pos["min"], pos["giga"]) != (0.0, 1.0) else ""))
open(dst, "w", encoding="utf-8", newline="").write("\n".join(lines))
print("\n".join(log))
