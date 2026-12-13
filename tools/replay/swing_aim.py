#!/usr/bin/env python3
"""Re-run the mod's swing speed feed (swing_speed_before_tick, ttgwhd 6c0fcd1: the game's aim rule) on real replays.

Usage: swing_aim.py <replay.csv> [more.csv ...] [--cm 60,40,30] [--ref capsule|chest]

--ref: the aim's centre. capsule (default) = his actor location, which the mod uses while pose_swing_from_chest=0 (its default);
chest = bone spine_03 (pose_swing_from_chest=1). Before Dec 13 this tool always used the chest, the mod the capsule.

For each file and each aim size (cm from his chest to the aim's 90 edge): right hand only, ticks where it holds an item.
Prints: held seconds, share of held time with Aim Swing Speed >= 35 (where the game's swing charge starts), its max, and for
the fast-hand ticks (target >= 5 m/s against his chest): Aim Swing Speed median, share of the target past the 90 edge, and
how much of the hand's speed is sideways/up (what the aim sees) against forward/back (what it does not).
Only the standard library; reads files with replay.py's loader.
"""
import math
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from replay import load, num  # noqa: E402


def mrc(v, a, b, x, y):
    t = (v - a) / (b - a)
    t = min(1.0, max(0.0, t))
    return x + (y - x) * t


def yaw_of(qx, qy, qz, qw):
    return math.atan2(2.0 * (qw * qz + qx * qy), 1.0 - 2.0 * (qy * qy + qz * qz))


def pick(col, *names):
    for n in names:
        if n in col:
            return n
    return None


def run(path, sizes, ref="capsule"):
    meta, logs, header, col, rows, items, marks = load(path)
    tcol = pick(col, "t", "time", "tick_t")
    tx, ty, tz = (pick(col, "r_target_" + a) for a in "xyz")
    if ref == "chest":
        cx, cy, cz = (pick(col, "bone_spine_03_" + a, "spine_03_" + a) for a in "xyz")
    else:
        cx, cy, cz = (pick(col, "actor_" + a) for a in "xyz")
    q = [pick(col, "actor_q" + a, "actor_" + a) for a in ("x", "y", "z", "w")]
    held = pick(col, "r_hold_item", "r_slot_item")
    sta = pick(col, "stamina")
    missing = [n for n, v in (("time", tcol), ("r_target", tx), ("aim centre (" + ref + ")", cx), ("actor quat", q[3]), ("hold", held)) if v is None]
    if missing:
        print(path, "missing columns:", missing)
        print("columns:", ", ".join(header[:120]))
        return
    for cm in sizes:
        per_cm = 90.0 / cm
        ax = ay = proxy = 0.0
        have = False
        last = None
        held_s = hot_s = mult_s = 0.0
        best = 0.0
        fast = []
        prev_rel = None
        for r in rows:
            t = num(r, col, tcol)
            vals = [num(r, col, c) for c in (tx, ty, tz, cx, cy, cz)] + [num(r, col, c) for c in q]
            if t is None or None in vals:
                continue
            dt = t - last if last is not None else 0.0
            last = t
            hx, hy, hz, sx, sy, sz, qx, qy, qz, qw = vals
            rel = (hx - sx, hy - sy, hz - sz)
            yaw = yaw_of(qx, qy, qz, qw)
            right = (-math.sin(yaw), math.cos(yaw), 0.0)
            fwd = (math.cos(yaw), math.sin(yaw), 0.0)
            hi = num(r, col, held)
            holds = hi is not None and hi >= 0
            if not (0.0 < dt < 0.1):
                have = False
                prev_rel = rel
                continue
            if not holds:
                have = False
                proxy = max(0.0, proxy * (1.0 - min(1.0, dt * 10.0)))
                prev_rel = rel
                continue
            st = num(r, col, sta) if sta else 100.0
            one = mrc(st if st is not None else 100.0, 100.0, 0.0, 175.0, 100.0)
            cap = one * 5.0 * dt
            gx = (rel[0] * right[0] + rel[1] * right[1]) * per_cm
            gy = rel[2] * per_cm
            gn = math.hypot(gx, gy)
            past = gn > 90.0
            if past:
                gx, gy = gx * 90.0 / gn, gy * 90.0 / gn
            if not have:
                ax, ay, have = gx, gy, True
                prev_rel = rel
                continue
            dx, dy = gx - ax, gy - ay
            dn = math.hypot(dx, dy)
            if dn > cap:
                dx, dy = dx * cap / dn, dy * cap / dn
            px, py = ax, ay
            ax, ay = ax + dx, ay + dy
            an = math.hypot(ax, ay)
            if an > 90.0:
                ax, ay, an = ax * 90.0 / an, ay * 90.0 / an, 90.0
            vx, vy = ax - px, ay - py
            vn, pn = math.hypot(vx, vy), math.hypot(px, py)
            d = (vx * -px + vy * -py) / (vn * pn) if vn > 1e-9 and pn > 1e-9 else 0.0
            g = mrc(an, 0.0, 90.0, 2.0, mrc(d, 0.0, 1.0, 0.1, 1.5))
            decay = mrc(an, 0.0, 90.0, 1.25, 1.5)
            proxy = min(75.0, max(0.0, (proxy + 0.3 * vn * g) * (1.0 - min(1.0, dt * decay))))
            ass = 0.0 if proxy <= 25.0 else (proxy - 25.0) * 1.5
            held_s += dt
            mult_s += mrc(ass, 35.0, 70.0, 10.0, 85.0) * dt  # the game's swing burn multiplier on the hand's burn
            if ass >= 35.0:
                hot_s += dt
            best = max(best, ass)
            if prev_rel is not None:
                v = [(rel[i] - prev_rel[i]) / dt / 100.0 for i in range(3)]
                sp = math.sqrt(sum(c * c for c in v))
                if sp >= 5.0:
                    side = abs(v[0] * right[0] + v[1] * right[1])
                    fw = abs(v[0] * fwd[0] + v[1] * fwd[1])
                    fast.append((ass, past, math.hypot(side, v[2]) / sp, fw / sp))
            prev_rel = rel
        fast.sort()
        n = len(fast)
        med = fast[n // 2][0] if n else None
        print("%s  [%s] aim edge %d cm: held %.1f s, ASS>=35 %.0f%% (%.1f s), max %.0f, mean swing-burn multiplier x%.1f (10 at rest, 85 at ASS 70) | fast-hand ticks %d: ASS median %s, target past the edge %.0f%%, "
              "sideways+up share of speed %.2f, forward/back %.2f" % (
                  os.path.basename(path), ref, cm, held_s, 100.0 * hot_s / held_s if held_s else 0.0, hot_s, best, mult_s / held_s if held_s else 0.0, n,
                  "%.0f" % med if med is not None else "-", 100.0 * sum(1 for f in fast if f[1]) / n if n else 0.0,
                  sum(f[2] for f in fast) / n if n else 0.0, sum(f[3] for f in fast) / n if n else 0.0))


def main():
    args = sys.argv[1:]
    sizes = [60.0, 40.0, 30.0]
    if "--cm" in args:
        i = args.index("--cm")
        sizes = [float(x) for x in args[i + 1].split(",")]
        del args[i:i + 2]
    ref = "capsule"
    if "--ref" in args:
        i = args.index("--ref")
        ref = args[i + 1]
        del args[i:i + 2]
    for p in args:
        run(p, sizes, ref)


if __name__ == "__main__":
    main()
