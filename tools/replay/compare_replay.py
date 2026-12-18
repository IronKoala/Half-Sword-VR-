#!/usr/bin/env python3
"""Per-tick flat vs VR comparison for the stamina replay round (hsvr.weapon_replay, Dec 14).

Reads the stamina trace (hsvr.stamina_trace) of one flat log and one or more VR logs of the same weapon path and prints, per log:
the hand joint's raw load (flat: the game's PhysicsConstraint R Hand, "jointR"; VR: the mod's hold joint before the arm cap,
"holdR", and after it), the weapon's turn rate and angular acceleration (from its traced pose), and the game's own stamina terms
(R Hand Stamina Burn Rate, Stamina Burn Swing R, Stamina Burn, Aim Swing Speed). VR with pose_stamina_rigid also logs
"rigidR" (rig_lin / rig_ang): the rigid-grip load the stamina rule reads, in the same units as flat's jointR. Means and p90 over the first trace stretch, plus
the VR / flat ratio of each mean. Raw joint units are the game's (what its hand burn reads): the same for both sides.

Usage: compare_replay.py <flat log> <vr log> [<vr log> ...] [--from S] [--to S] [--inertia KGM2]
  --inertia  the weapon's inertia across its grip (kg m^2): adds ang_nm (the joint's angular load in N m over the physics substep,
             frame / ceil(frame / 5 ms)) and ia_nm (inertia x the weapon's angular acceleration: the torque its motion alone needs)
"""
import argparse
import math
import re

T = re.compile(r"StaminaTrace: ([0-9.]+) ")
JOINT = re.compile(r"jointR lin=([-0-9.]+) ang=([-0-9.]+);")
HOLD = re.compile(r"holdR lin=([-0-9.]+) ang=([-0-9.]+) capped=([-0-9.]+),([-0-9.]+);")
WEAPON = re.compile(r"weapon=([-0-9.,]+);")
RIGID = re.compile(r"rigidR lin=([-0-9.]+) ang=([-0-9.]+);")
VARS = {"hand_burn": "R Hand Stamina Burn Rate", "swing_r": "Stamina Burn Swing R", "burn": "Stamina Burn", "aim": "Aim Swing Speed",
        "stamina": "Stamina"}


def var(line, name):
    m = re.search(r"(?:^|; )" + re.escape(name) + r"=([-0-9.e+]+);", line)
    return float(m.group(1)) if m else None


def ticks(path):
    rows, last = [], None
    with open(path, encoding="utf-8", errors="replace") as f:
        for ln in f:
            m = T.search(ln)
            if not m or "weaponR" not in ln:
                continue
            t = float(m.group(1))
            if last is not None and t - last > 0.5:
                break  # first stretch only
            last = t
            body = ln[m.end():]
            r = {"t": t}
            j = JOINT.search(body)
            h = HOLD.search(body)
            if h:
                r["lin"], r["ang"], r["lin_cap"], r["ang_cap"] = (float(h.group(i)) for i in range(1, 5))
            elif j:
                r["lin"], r["ang"] = float(j.group(1)), float(j.group(2))
            rg = RIGID.search(body)
            if rg:
                r["rig_lin"], r["rig_ang"] = float(rg.group(1)), float(rg.group(2))
            w = WEAPON.search(body)
            if w:
                v = [float(x) for x in w.group(1).split(",")]
                if len(v) == 7:
                    r["q"] = v[3:]
            i = body.find("; ")
            vb = "; " + body[i + 2:] if i >= 0 else body
            for k, n in VARS.items():
                x = var(vb, n)
                if x is not None:
                    r[k] = x
            rows.append(r)
    t0 = rows[0]["t"] if rows else 0.0
    for r in rows:
        r["t"] -= t0
    # weapon turn rate (deg/s) and angular acceleration (rad/s^2, from the change of the spin VECTOR) from the poses
    def qmul(a, b):
        ax, ay, az, aw = a
        bx, by, bz, bw = b
        return (aw * bx + ax * bw + ay * bz - az * by, aw * by - ax * bz + ay * bw + az * bx, aw * bz + ax * by - ay * bx + az * bw,
                aw * bw - ax * bx - ay * by - az * bz)
    prev_w = None
    for a, b in zip(rows, rows[1:]):
        if "ang" in b and b["t"] > a["t"]:
            dt = b["t"] - a["t"]
            sub = dt / min(16, max(1, math.ceil(dt / 0.005 - 1e-6)))
            b["ang_nm"] = b["ang"] / 1e4 / sub
        if "q" in a and "q" in b and b["t"] > a["t"]:
            dt = b["t"] - a["t"]
            d = qmul(b["q"], (-a["q"][0], -a["q"][1], -a["q"][2], a["q"][3]))
            if d[3] < 0:
                d = tuple(-c for c in d)
            sn = math.sqrt(d[0] ** 2 + d[1] ** 2 + d[2] ** 2)
            ang = 2 * math.atan2(sn, d[3])
            w = tuple(c / sn * ang / dt for c in d[:3]) if sn > 1e-12 else (0.0, 0.0, 0.0)
            b["turn"] = math.sqrt(sum(c * c for c in w)) * 57.2958
            if prev_w is not None and b["t"] > prev_w[1]:
                b["alpha"] = math.sqrt(sum((x - y) ** 2 for x, y in zip(w, prev_w[0]))) / (b["t"] - prev_w[1])
            prev_w = (w, b["t"])
    return rows


def stats(vals):
    vals = sorted(v for v in vals if v is not None)
    if not vals:
        return None, None
    return sum(vals) / len(vals), vals[min(len(vals) - 1, int(0.9 * len(vals)))]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("flat")
    ap.add_argument("vr", nargs="+")
    ap.add_argument("--from", dest="t0", type=float, default=0.0)
    ap.add_argument("--to", dest="t1", type=float, default=1e9)
    ap.add_argument("--inertia", type=float, default=0.0)
    a = ap.parse_args()
    keys = ["lin", "ang", "lin_cap", "ang_cap", "rig_lin", "rig_ang", "turn", "alpha", "hand_burn", "swing_r", "burn", "aim"]
    if a.inertia > 0.0:
        keys += ["ang_nm", "ia_nm"]
    flat_means = {}
    print("log | ticks | " + " | ".join(f"{k} mean/p90" for k in keys))
    for n, path in enumerate([a.flat] + a.vr):
        rows = [r for r in ticks(path) if a.t0 <= r["t"] <= a.t1]
        for r in rows:
            if a.inertia > 0.0 and "alpha" in r:
                r["ia_nm"] = a.inertia * r["alpha"]
        cells = []
        for k in keys:
            m, p = stats([r.get(k) for r in rows])
            if n == 0:
                flat_means[k] = m
            if m is None:
                cells.append("-")
            else:
                ratio = f" (x{m / flat_means[k]:.2f})" if n > 0 and flat_means.get(k) else ""
                cells.append(f"{m:.1f}/{p:.1f}{ratio}")
        name = path.replace("\\", "/").split("/")[-2] if "/" in path.replace("\\", "/") else path
        print(f"{'FLAT ' if n == 0 else 'VR '}{name} | {len(rows)} | " + " | ".join(cells))


if __name__ == "__main__":
    main()
