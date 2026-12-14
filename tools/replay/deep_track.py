#!/usr/bin/env python3
"""Cut a deep-log frames.csv (logs/deep-*/frames.csv) down to a controller track for hsvr.ctl_replay, picking the
stillest stretch of the right controller inside a window (for still holds such as the arm-out droop check).

Usage: deep_track.py <frames.csv> <out.csv> --from LOG_T --to LOG_T [--min 6] [--max 8] [--note TEXT]
The deep log has no actor rotation, so yaw = the median head yaw over the kept stretch (as greatsword-dec07-1h.csv).
Columns written: t, actor x y z yaw(deg), left controller x y z qx qy qz qw, right controller x y z qx qy qz qw (world, cm).
"""
import argparse, csv, math, statistics as st

def yaw_of(q):
    x, y, z, w = q
    return math.degrees(math.atan2(2 * (w * z + x * y), 1 - 2 * (y * y + z * z)))

def ang(q0, q1):
    d = abs(sum(a * b for a, b in zip(q0, q1)))
    return math.degrees(2 * math.acos(min(1.0, d)))

def fwd(q):  # controller's forward (x) axis in world
    x, y, z, w = q
    return (1 - 2 * (y * y + z * z), 2 * (x * y + w * z), 2 * (x * z - w * y))

ap = argparse.ArgumentParser()
ap.add_argument("frames"); ap.add_argument("out")
ap.add_argument("--from", dest="t0", type=float, required=True); ap.add_argument("--to", dest="t1", type=float, required=True)
ap.add_argument("--min", type=float, default=6.0); ap.add_argument("--max", type=float, default=8.0)
ap.add_argument("--note", default="")
a = ap.parse_args()
rows = []
with open(a.frames, encoding="utf-8", errors="replace") as f:
    rd = csv.reader(f); head = next(rd); ix = {n: i for i, n in enumerate(head)}
    def g(r, n):
        try: return float(r[ix[n]])
        except (ValueError, IndexError): return None
    for r in rd:
        t = g(r, "t")
        if t is None or t < a.t0: continue
        if t > a.t1: break
        v = [g(r, n) for n in ("actor_x", "actor_y", "actor_z")] + [g(r, "head_q" + c) for c in "xyzw"] + \
            [g(r, s + "_ctl_" + c) for s in "lr" for c in ("x", "y", "z", "qx", "qy", "qz", "qw")]
        if None in v: continue
        rows.append((t, v))
# stillness: right controller speed (cm/s) + turn rate (deg/s / 10), per frame
sp = [0.0]
for (t0, v0), (t1, v1) in zip(rows, rows[1:]):
    dt = max(1e-3, t1 - t0)
    d = math.dist(v0[14:17], v1[14:17]) / dt + ang(v0[17:21], v1[17:21]) / dt / 10
    sp.append(d)
best = None
for i in range(len(rows)):
    for j in range(i, len(rows)):
        dur = rows[j][0] - rows[i][0]
        if dur < a.min: continue
        if dur > a.max: break
        m = st.mean(sp[i + 1:j + 1])
        if best is None or m < best[0]: best = (m, i, j)
        break  # shortest window >= min from i
m, i, j = best
# extend to max if stillness holds
while j + 1 < len(rows) and rows[j + 1][0] - rows[i][0] <= a.max and sp[j + 1] < 2 * m + 5: j += 1
keep = rows[i:j + 1]
yaw = st.median(yaw_of(v[3:7]) for _, v in keep)
t0 = keep[0][0]
fw = [fwd(v[17:21]) for _, v in keep]
pitch = st.median(math.degrees(math.asin(max(-1, min(1, f[2])))) for f in fw)
hdg = st.median(math.degrees(math.atan2(f[1], f[0])) for f in fw)
spd = st.median(sp[i + 1:j + 1])
with open(a.out, "w", encoding="utf-8", newline="") as o:
    o.write(f"# controller track from {a.frames.replace(chr(92), '/').split('/logs/')[-1].split('/mod/')[-1]}, t {keep[0][0]:.0f}..{keep[-1][0]:.0f} s ({a.note}); yaw = median head yaw\n")
    w = csv.writer(o); w.writerow("t,ax,ay,az,yaw,lx,ly,lz,lqx,lqy,lqz,lqw,rx,ry,rz,rqx,rqy,rqz,rqw".split(","))
    for t, v in keep:
        w.writerow([f"{t - t0:.4f}"] + [f"{x:.4f}" for x in v[:3]] + [f"{yaw:.4f}"] + [f"{x:.4f}" for x in v[7:21]])
print(f"kept log {keep[0][0]:.2f}..{keep[-1][0]:.2f} ({keep[-1][0]-t0:.1f} s, {len(keep)} frames); right ctl motion median {spd:.1f} (cm/s + deg/s/10), "
      f"ctl forward pitch {pitch:.0f} deg, heading {hdg:.0f} vs head yaw {yaw:.0f}")
