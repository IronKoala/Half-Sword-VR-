#!/usr/bin/env python3
"""How close a held item's length comes to his own body bones, tick by tick, against the hold's trail (marker m20).

Usage: blade_body_gap.py <replay.csv> [--side r|l] [--from S] [--to S] [--lo CM] [--hi CM]
                         [--along A..B] (cm along the item's +Z sampled, default -20..100)

Per tick: the hold's trail (lag_cm), the hand target's speed, his capsule's speed, and for each body bone the
nearest distance from that bone's joint point to the item's axis (sampled every 2 cm). Prints a table of the
nearest bones per tick (every Nth), then the median nearest distance per bone for trailing ticks (lag >= --hi)
vs held-close ticks (lag <= --lo) while the target moves, and a least-squares fit lag = a * target speed.
Only the standard library.
"""
import math
import statistics
import sys

sys.path.insert(0, __import__("os").path.dirname(__file__))
from replay import load  # noqa: E402


def qrot(q, v):
    x, y, z, w = q
    vx, vy, vz = v
    # t = 2 * cross(q.xyz, v); v' = v + w t + cross(q.xyz, t)
    tx, ty, tz = 2 * (y * vz - z * vy), 2 * (z * vx - x * vz), 2 * (x * vy - y * vx)
    return (vx + w * tx + (y * tz - z * ty), vy + w * ty + (z * tx - x * tz), vz + w * tz + (x * ty - y * tx))


def main():
    a = sys.argv[1:]
    if not a:
        print(__doc__)
        return
    path = a[0]
    opt = {"--side": "r", "--from": None, "--to": None, "--lo": "6", "--hi": "15", "--along": "-20..100", "--every": "10"}
    i = 1
    while i < len(a):
        opt[a[i]] = a[i + 1]
        i += 2
    s = opt["--side"]
    meta, logs, cols, col, rows, items, marks = load(path)
    t0 = None

    def f(r, c):
        i = col.get(c)
        try:
            return float(r[i])
        except (TypeError, ValueError, IndexError):
            return float("nan")
    bones = sorted({c[5:-2] for c in cols if c.startswith("bone_") and c.endswith("_x")})
    lo_a, hi_a = (float(x) for x in opt["--along"].split(".."))
    samples = [lo_a + k * 2.0 for k in range(int((hi_a - lo_a) / 2.0) + 1)]
    tcol = "t" if "t" in col else cols[0]
    mark = marks[0] if marks else None
    prev = None
    out = []
    for r in rows:
        t = f(r, tcol)
        if t0 is None:
            t0 = t
        ix, iy, iz = f(r, s + "_item_x"), f(r, s + "_item_y"), f(r, s + "_item_z")
        q = (f(r, s + "_item_qx"), f(r, s + "_item_qy"), f(r, s + "_item_qz"), f(r, s + "_item_qw"))
        if any(math.isnan(v) for v in (ix, iy, iz) + q):
            prev = None
            continue
        ax = qrot(q, (0.0, 0.0, 1.0))
        tg = (f(r, s + "_target_x"), f(r, s + "_target_y"), f(r, s + "_target_z"))
        ac = (f(r, "actor_x"), f(r, "actor_y"), f(r, "actor_z"))
        tv = av = float("nan")
        if prev and t - prev[0] > 1e-4:
            dt = t - prev[0]
            tv = math.dist(tg, prev[1]) / dt
            av = math.dist(ac, prev[2]) / dt
        prev = (t, tg, ac)
        near = {}
        # The hold's pull: from where the item's grip is to where the hand wants it (the target is the grip's target).
        pull = (tg[0] - ix, tg[1] - iy, tg[2] - iz)
        pl = math.sqrt(sum(c * c for c in pull))
        pull = tuple(c / pl for c in pull) if pl > 1e-6 else (0.0, 0.0, 0.0)
        ahead = {}
        for b in bones:
            p = (f(r, "bone_" + b + "_x"), f(r, "bone_" + b + "_y"), f(r, "bone_" + b + "_z"))
            if any(math.isnan(v) for v in p):
                continue
            best = None
            for u in samples:
                q_ = (ix + ax[0] * u, iy + ax[1] * u, iz + ax[2] * u)
                d = math.dist(p, q_)
                if best is None or d < best[0]:
                    best = (d, q_, u)
            near[b] = best[0]
            # how far the bone's joint lies along the pull from the item's nearest point (> 0: the bone is on the side
            # the hand pulls toward, where a body would block it), and where along the item that point is (cm from the grip)
            ahead[b] = (sum((p[k] - best[1][k]) * pull[k] for k in range(3)), best[2])
        tilt = math.degrees(math.acos(max(-1.0, min(1.0, ax[2]))))
        out.append((t, f(r, s + "_lag_cm"), tv, av, tilt, near, ahead))
    rel = (lambda t: t - mark) if mark is not None else (lambda t: t - t0)
    fr = float(opt["--from"]) if opt["--from"] else -1e9
    to = float(opt["--to"]) if opt["--to"] else 1e9
    out = [o for o in out if fr <= rel(o[0]) <= to]
    ev = int(opt["--every"])
    print("t(rel)  lag  tgt_v  cap_v  tilt  nearest bones (cm)")
    print("(each bone: nearest cm / its joint's distance along the pull from the item, + = on the hand's side / where on the item, cm from grip)")
    for k, (t, lag, tv, av, tilt, near, ahead) in enumerate(out):
        if k % ev:
            continue
        nb = sorted(near.items(), key=lambda kv: kv[1])[:5]
        print("%7.2f %5.1f %6.0f %6.0f %5.0f  %s" % (rel(t), lag, tv, av, tilt,
              ", ".join("%s %.0f/%+.0f/@%.0f" % (b, d, ahead[b][0], ahead[b][1]) for b, d in nb)))
    lo, hi = float(opt["--lo"]), float(opt["--hi"])
    trail = [o for o in out if o[1] >= hi]
    close = [o for o in out if o[1] <= lo and o[2] > 80]
    print("\nticks: trailing (lag >= %.0f) %d, close while target moves > 80 cm/s (lag <= %.0f) %d" % (hi, len(trail), lo, len(close)))
    print("bone             median nearest cm: trailing / close")
    for b in bones:
        a1 = [o[5][b] for o in trail if b in o[5]]
        a2 = [o[5][b] for o in close if b in o[5]]
        if a1 and a2:
            print("  %-16s %6.1f / %6.1f" % (b, statistics.median(a1), statistics.median(a2)))
    pts = [(o[2], o[1]) for o in out if not math.isnan(o[2]) and not math.isnan(o[1])]
    if pts:
        sxx = sum(v * v for v, _ in pts)
        sxy = sum(v * l for v, l in pts)
        if sxx > 0:
            print("\nfit lag = a * target speed: a = %.3f s over %d ticks" % (sxy / sxx, len(pts)))


if __name__ == "__main__":
    main()
