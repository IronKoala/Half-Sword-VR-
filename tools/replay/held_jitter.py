#!/usr/bin/env python3
"""Held-weapon jitter in a bug-marker replay (or a pctest case's replay).

Matthew 2026-12-07: "weapons are constantly jittering ... like micro teleports" (falchion held out
level while walking). In his play log the held item moved a steady ~3 cm a tick while walking and then,
about every half second, moved 0.1 cm for one tick (stopped dead) and caught up over the next few.

Per hand, over the ticks it holds the same item:
  freeze   a tick whose step is under FREEZE_FRAC of the median step of the 6 ticks around it, while
           those move at least MOVING_CM a tick (the item stopped while everything around it moved)
  view_p95 95th percentile of the item's tick-to-tick acceleration in the headset's frame (cm per
           tick^2): what the eye sees as shake
  ctl_p95  the same for the controller (his real hand, for comparison)
Usage: held_jitter.py <replay.csv> [...]   (prints one line per hand and file; exit 0)
"""
import csv
import math
import sys

FREEZE_FRAC = 0.3
MOVING_CM = 1.5


def rows_of(path):
    with open(path, newline="") as f:
        lines = [l for l in f if not l.startswith("#")]
    r = csv.reader(lines)
    head = next(r)
    col = {n: i for i, n in enumerate(head)}
    out = []
    for row in r:
        if len(row) < len(head):
            continue
        out.append(row)
    return col, out


def fnum(row, col, name):
    try:
        return float(row[col[name]])
    except (KeyError, ValueError):
        return float("nan")


def qrot_inv(q, v):
    # rotate v by the inverse of unit quaternion q (x, y, z, w)
    x, y, z, w = q
    x, y, z = -x, -y, -z
    tx = 2 * (y * v[2] - z * v[1])
    ty = 2 * (z * v[0] - x * v[2])
    tz = 2 * (x * v[1] - y * v[0])
    return (v[0] + w * tx + (y * tz - z * ty), v[1] + w * ty + (z * tx - x * tz), v[2] + w * tz + (x * ty - y * tx))


def pct(vals, p):
    v = sorted(x for x in vals if not math.isnan(x))
    if not v:
        return float("nan")
    return v[min(len(v) - 1, int(p / 100.0 * len(v)))]


def analyse(path):
    col, rows = rows_of(path)
    out = []
    for s in "lr":
        ids = [fnum(r, col, s + "_hold_item") for r in rows]
        P = lambda r, p: (fnum(r, col, p + "_x"), fnum(r, col, p + "_y"), fnum(r, col, p + "_z"))
        H = lambda r: (fnum(r, col, "head_qx"), fnum(r, col, "head_qy"), fnum(r, col, "head_qz"), fnum(r, col, "head_qw"))
        steps, view, ctl, freezes, moving = [], [], [], [], 0
        i = 0
        while i < len(rows):
            if ids[i] < 0 or math.isnan(ids[i]):
                i += 1
                continue
            j = i
            while j + 1 < len(rows) and ids[j + 1] == ids[i]:
                j += 1
            seg = rows[i:j + 1]
            it = [P(r, s + "_item") for r in seg]
            st = [math.dist(it[k], it[k - 1]) for k in range(1, len(it))]
            for k in range(3, len(st) - 3):
                around = sorted(st[k - 3:k] + st[k + 1:k + 4])
                med = (around[2] + around[3]) / 2
                if med >= MOVING_CM:
                    moving += 1
                    if st[k] < FREEZE_FRAC * med:
                        freezes.append((fnum(seg[k + 1], col, "t"), st[k], med))
            hp = [P(r, "head") for r in seg]
            cp = [P(r, s + "_ctl") for r in seg]
            iv = [qrot_inv(H(r), tuple(a - b for a, b in zip(it[k], hp[k]))) for k, r in enumerate(seg)]
            cv = [qrot_inv(H(r), tuple(a - b for a, b in zip(cp[k], hp[k]))) for k, r in enumerate(seg)]
            for k in range(1, len(seg) - 1):
                view.append(math.dist((0, 0, 0), tuple(iv[k + 1][a] - 2 * iv[k][a] + iv[k - 1][a] for a in range(3))))
                ctl.append(math.dist((0, 0, 0), tuple(cv[k + 1][a] - 2 * cv[k][a] + cv[k - 1][a] for a in range(3))))
            steps += st
            i = j + 1
        if not steps:
            continue
        out.append("%s %s: %d ticks held, %d moving, %d freeze(s) %s; in view p95 %.2f cm/tick^2 (controller %.2f), max %.1f"
                   % (path, "left" if s == "l" else "right", len(steps), moving, len(freezes),
                      " ".join("t%+.2f %.1f/%.1f" % f for f in freezes[:12]), pct(view, 95), pct(ctl, 95), max(view) if view else float("nan")))
    return out


if __name__ == "__main__":
    for p in sys.argv[1:]:
        for line in analyse(p):
            print(line)
