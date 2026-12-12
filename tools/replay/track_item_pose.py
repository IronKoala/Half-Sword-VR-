#!/usr/bin/env python3
"""Turn a controller track (ctl_track.py output) so the rig's held item sits in the hand the way it sat in a playtest
(marker m20: his sword stood upright beside his shoulder, the rig's lay at 80 deg, so the rig never showed his trail).

Usage: track_item_pose.py <track.csv> <playtest replay.csv> <rig replay.csv> <out.csv> [--side r] [--lag-max CM]

From each replay it takes the held item's pose in the controller's frame (item origin and turn, averaged over ticks
where the hold's trail is under --lag-max, default 3 cm): playtest A_h, p_h and rig A_r, p_r. Each track row's controller
(world q, x) becomes q' = q A_h A_r^-1, x' = x + q p_h - q' p_r, so the rig's item lands where and how his did.
Only the standard library.
"""
import csv
import math
import sys


def qmul(a, b):
    ax, ay, az, aw = a
    bx, by, bz, bw = b
    return (aw * bx + ax * bw + ay * bz - az * by, aw * by - ax * bz + ay * bw + az * bx, aw * bz + ax * by - ay * bx + az * bw,
            aw * bw - ax * bx - ay * by - az * bz)


def qinv(q):
    return (-q[0], -q[1], -q[2], q[3])


def qrot(q, v):
    r = qmul(qmul(q, (v[0], v[1], v[2], 0.0)), qinv(q))
    return r[:3]


def norm(q):
    n = math.sqrt(sum(c * c for c in q))
    return tuple(c / n for c in q)


def read(path):
    lines = [l for l in open(path, encoding="utf-8", errors="replace") if not l.startswith("#")]
    rd = list(csv.reader(lines))
    return rd[0], rd[1:]


def item_in_ctl(path, s, lag_max):
    head, rows = read(path)
    ix = {n: i for i, n in enumerate(head)}

    def f(r, n):
        try:
            return float(r[ix[n]])
        except (ValueError, IndexError, KeyError):
            return float("nan")
    qs, ps = [], []
    for r in rows:
        lag = f(r, s + "_lag_cm")
        if not (lag < lag_max):
            continue
        cq = tuple(f(r, s + "_ctl_q" + c) for c in "xyzw")
        cp = tuple(f(r, s + "_ctl_" + c) for c in "xyz")
        iq = tuple(f(r, s + "_item_q" + c) for c in "xyzw")
        ip = tuple(f(r, s + "_item_" + c) for c in "xyz")
        if any(math.isnan(v) for v in cq + cp + iq + ip):
            continue
        a = norm(qmul(qinv(norm(cq)), norm(iq)))
        p = qrot(qinv(norm(cq)), tuple(ip[k] - cp[k] for k in range(3)))
        if qs and sum(a[k] * qs[0][k] for k in range(4)) < 0:
            a = tuple(-c for c in a)
        qs.append(a)
        ps.append(p)
    if not qs:
        sys.exit("no held ticks with lag < %.1f cm in %s" % (lag_max, path))
    a = norm(tuple(sum(q[k] for q in qs) for k in range(4)))
    p = tuple(sorted(v[k] for v in ps)[len(ps) // 2] for k in range(3))
    spread = sorted(2 * math.degrees(math.acos(min(1.0, abs(sum(q[k] * a[k] for k in range(4)))))) for q in qs)
    print("%s: %d ticks, item in controller frame: origin (%.1f, %.1f, %.1f) cm, turn spread median %.1f deg, p90 %.1f deg"
          % (path, len(qs), p[0], p[1], p[2], spread[len(spread) // 2], spread[int(len(spread) * 0.9)]))
    return a, p


def main():
    a = sys.argv[1:]
    if len(a) < 4:
        print(__doc__)
        return
    track, play, rig, out = a[:4]
    opt = {"--side": "r", "--lag-max": "3"}
    for i in range(4, len(a) - 1, 2):
        opt[a[i]] = a[i + 1]
    s = opt["--side"]
    lag_max = float(opt["--lag-max"])
    ah, ph = item_in_ctl(play, s, lag_max)
    ar, pr = item_in_ctl(rig, s, lag_max)
    c = norm(qmul(ah, qinv(ar)))
    print("turn applied to the %s controller: %.1f deg" % ("right" if s == "r" else "left", 2 * math.degrees(math.acos(min(1.0, abs(c[3]))))))
    head, rows = read(track)
    # track columns: t, ax, ay, az, yaw, lx ly lz lqx lqy lqz lqw, rx ry rz rqx rqy rqz rqw
    base = 5 if s == "l" else 12
    if len(head) < 19 or head[base] != s + "x":
        sys.exit("unexpected track header: %s" % head)
    with open(out, "w", newline="\n") as fo:
        fo.write("# %s with the %s controller turned so the rig's item sits as in %s\n" % (track.replace("\\", "/").split("/")[-1], s,
                 play.replace("\\", "/").split("/")[-1]))
        w = csv.writer(fo, lineterminator="\n")
        w.writerow(head)
        for r in rows:
            v = [float(x) for x in r]
            x = tuple(v[base:base + 3])
            q = norm(tuple(v[base + 3:base + 7]))
            q2 = norm(qmul(q, c))
            hp = qrot(q, ph)
            rp = qrot(q2, pr)
            x2 = tuple(x[k] + hp[k] - rp[k] for k in range(3))
            v[base:base + 3] = x2
            v[base + 3:base + 7] = q2
            w.writerow(["%.4f" % z for z in v])
    print("wrote %s (%d rows)" % (out, len(rows)))


if __name__ == "__main__":
    main()
