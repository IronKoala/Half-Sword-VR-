#!/usr/bin/env python3
"""Turn the flat game's weapon path into a track for the test aid hsvr.weapon_replay (stamina rework, Dec 14).

The stamina trace (hsvr.stamina_trace) logs, per tick, "pose actor=x,y,z,yaw; weapon=x,y,z,qx,qy,qz,qw;" (world, cm). This
keeps the ticks of one trace stretch (the first, or --nth) and writes the hsvr.ctl_replay track format with the weapon's pose
in the right-hand columns: t, actor x y z yaw, left x y z qx qy qz qw (unused: identity at the actor), right = the weapon.
In VR, hsvr.weapon_replay puts the right controller where the hold must be for the weapon to follow that path, so flat and
VR stamina cost can be compared on the same weapon motion.

Usage: weapon_to_ctl.py <HalfSwordVR.log> <out.csv> [--from S] [--to S] [--nth N] [--lead S] [--tail S]
  --from/--to  seconds from the stretch's first traced tick (default: all of it)
  --nth        which trace stretch (a gap of > 0.5 s between ticks starts a new one), from 1
  --lead/--tail  seconds the first / last pose is held before / after the path (the replay loops: a tail keeps the loop's
               jump back to the start out of the measured window; a lead lets the replay ease in before the path starts)
"""
import argparse
import math
import re

LINE = re.compile(r"StaminaTrace: ([0-9.]+) .*?pose actor=([-0-9.,]+); weapon=([-0-9.,]+);")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("log")
    ap.add_argument("out")
    ap.add_argument("--from", dest="t0", type=float, default=0.0)
    ap.add_argument("--to", dest="t1", type=float, default=1e9)
    ap.add_argument("--nth", type=int, default=1)
    ap.add_argument("--lead", type=float, default=0.0)
    ap.add_argument("--tail", type=float, default=0.0)
    a = ap.parse_args()
    stretches, last = [], None
    with open(a.log, encoding="utf-8", errors="replace") as f:
        for ln in f:
            m = LINE.search(ln)
            if not m:
                continue
            t = float(m.group(1))
            act = [float(v) for v in m.group(2).split(",")]
            w = [float(v) for v in m.group(3).split(",")]
            if len(act) != 4 or len(w) != 7:
                continue
            if last is None or t - last > 0.5:
                stretches.append([])
            stretches[-1].append((t, act, w))
            last = t
    if len(stretches) < a.nth:
        raise SystemExit(f"{len(stretches)} trace stretch(es) with poses in {a.log}; asked for #{a.nth}")
    rows = stretches[a.nth - 1]
    start = rows[0][0]
    rows = [r for r in rows if a.t0 <= r[0] - start <= a.t1]
    if len(rows) < 2:
        raise SystemExit("fewer than 2 ticks in that window")
    out, prev, turn = [], None, []
    for t, act, w in rows:
        if prev and t > prev[0]:
            q0, q1 = prev[1][3:], w[3:]
            d = abs(sum(x * y for x, y in zip(q0, q1)))
            turn.append(2 * math.acos(min(1.0, d)) / (t - prev[0]) * 57.2958)
        prev = (t, w)
        out.append([t - rows[0][0]] + act + act[:3] + [0.0, 0.0, 0.0, 1.0] + w)
    if a.lead > 0.0:
        out = [[0.0] + out[0][1:]] + [[r[0] + a.lead] + r[1:] for r in out]
    if a.tail > 0.0:
        out.append([out[-1][0] + a.tail] + out[-1][1:])
    with open(a.out, "w") as f:
        f.write("t,ax,ay,az,yaw,lx,ly,lz,lqx,lqy,lqz,lqw,rx,ry,rz,rqx,rqy,rqz,rqw\n")
        for r in out:
            f.write(",".join(f"{v:.6f}" for v in r) + "\n")
    turn.sort()
    p = lambda q: turn[min(len(turn) - 1, int(q * len(turn)))] if turn else 0.0
    print(f"{len(out)} ticks, {out[-1][0]:.2f} s; weapon turn deg/s mean {sum(turn) / max(1, len(turn)):.0f}, p50 {p(0.5):.0f}, p90 {p(0.9):.0f}")


if __name__ == "__main__":
    main()
