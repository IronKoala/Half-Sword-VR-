#!/usr/bin/env python3
"""How well his hips stay under your head, from bug-marker replays (Matthew 2026-12-07: "Willie's spine
still doesn't stay aligned with mine. The hip will step forward or backward ... without me").

Usage: hip_align.py <replay.csv> [<replay.csv> ...] [--episodes N]

Per replay and over all of them:
  - his drawn pelvis (bone_pelvis) on the floor, relative to your head (head_*: the eyes) and to the
    neck base under the head (eyes -> back 8 cm, down 20 cm in the headset's frame, a fixed guess at
    where your own spine starts), split into forward (where you face) and to your right; standing only
    (capsule under 20 cm/s and no stick);
  - "hips on their own": 0.4 s windows where the pelvis moved >= 3 cm across the floor relative to your
    head while your head itself moved < 2 cm, with what the feet did in that window;
  - the solver's own log lines (lean, pitch) in each episode's window.
Standard library only.
"""
import csv
import math
import sys


def load(path):
    header, rows, logs, marks = None, [], [], []
    with open(path, newline="", encoding="utf-8", errors="replace") as f:
        for line in f:
            if line.startswith("#log "):
                logs.append(line[5:].rstrip("\r\n"))
            elif line.startswith("# "):
                k, _, v = line[2:].partition(": ")
                if k.strip() == "mark_t":
                    try:
                        marks.append(float(v))
                    except ValueError:
                        pass
            elif header is None:
                header = next(csv.reader([line]))
            else:
                rows.append(next(csv.reader([line])))
    col = {n: i for i, n in enumerate(header or [])}
    return col, rows, logs, marks


def f(row, col, name):
    i = col.get(name)
    if i is None or i >= len(row) or row[i] == "":
        return None
    try:
        return float(row[i])
    except ValueError:
        return None


def qrot(q, v):
    x, y, z, w = q
    vx, vy, vz = v
    # t = 2 q.xyz x v; v' = v + w t + q.xyz x t
    tx, ty, tz = 2 * (y * vz - z * vy), 2 * (z * vx - x * vz), 2 * (x * vy - y * vx)
    return (vx + w * tx + (y * tz - z * ty), vy + w * ty + (z * tx - x * tz), vz + w * tz + (x * ty - y * tx))


def pct(vals, p):
    if not vals:
        return float("nan")
    s = sorted(vals)
    return s[min(len(s) - 1, int(p / 100.0 * len(s)))]


def bone(row, col, b):
    for pre in ("bone_", ""):
        x, y, z = f(row, col, pre + b + "_x"), f(row, col, pre + b + "_y"), f(row, col, pre + b + "_z")
        if x is not None and y is not None and z is not None:
            return (x, y, z)
    return None


def analyse(path, n_ep, agg):
    col, rows, logs, marks = load(path)
    mark = marks[0] if marks else None
    fr = []
    for r in rows:
        t = f(r, col, "t")
        hx, hy, hz = f(r, col, "head_x"), f(r, col, "head_y"), f(r, col, "head_z")
        q = tuple(f(r, col, "head_q" + c) for c in "xyzw")
        pel = bone(r, col, "pelvis")
        if t is None or hx is None or None in q or pel is None:
            continue
        fwd = qrot(q, (1, 0, 0))
        up = qrot(q, (0, 0, 1))
        facing = (fwd[0] - up[0] * fwd[2], fwd[1] - up[1] * fwd[2])
        n = math.hypot(*facing) or 1.0
        facing = (facing[0] / n, facing[1] / n)
        right = (-facing[1], facing[0])
        pitch = math.degrees(math.asin(max(-1.0, min(1.0, -fwd[2]))))
        nb = qrot(q, (-8.0, 0.0, -20.0))
        neck = (hx + nb[0], hy + nb[1], hz + nb[2])
        sticks = [f(r, col, s + "_stick_" + a) or 0.0 for s in "lr" for a in "xy"]
        fz = [b[2] for b in (bone(r, col, "foot_l"), bone(r, col, "foot_r")) if b]
        fr.append(dict(eye_h=(hz - min(fz)) if fz else None, t=t, head=(hx, hy, hz), neck=neck, facing=facing, right=right, pitch=pitch, pel=pel,
                       fl=bone(r, col, "foot_l"), frr=bone(r, col, "foot_r"), actor=(f(r, col, "actor_x"), f(r, col, "actor_y")),
                       stick=max(abs(s) for s in sticks), flags=int(f(r, col, "flags") or 0)))
    if len(fr) < 10:
        print(f"{path}: too few frames ({len(fr)})")
        return
    # Standing: capsule slow and no stick.
    for i, a in enumerate(fr):
        j = max(0, i - 6)
        b = fr[j]
        dt = a["t"] - b["t"]
        sp = 0.0
        if dt > 1e-3 and a["actor"][0] is not None and b["actor"][0] is not None:
            sp = math.hypot(a["actor"][0] - b["actor"][0], a["actor"][1] - b["actor"][1]) / dt
        a["speed"] = sp
        a["standing"] = sp < 20.0 and a["stick"] < 0.2 and not (a["flags"] & 8)
        for key, ref in (("head", a["head"]), ("neck", a["neck"])):
            dx, dy = a["pel"][0] - ref[0], a["pel"][1] - ref[1]
            a[key + "_f"] = dx * a["facing"][0] + dy * a["facing"][1]
            a[key + "_s"] = dx * a["right"][0] + dy * a["right"][1]
    st = [a for a in fr if a["standing"]]
    print(f"\n=== {path}\n  frames {len(fr)} ({fr[-1]['t'] - fr[0]['t']:.1f} s), standing {len(st)}, mark at t={mark}")
    if st:
        for key in ("head", "neck"):
            fv = [a[key + "_f"] for a in st]
            sv = [a[key + "_s"] for a in st]
            dv = [math.hypot(a[key + "_f"], a[key + "_s"]) for a in st]
            print(f"  pelvis vs your {key:4s} standing: fwd p5/50/95 {pct(fv,5):6.1f} {pct(fv,50):6.1f} {pct(fv,95):6.1f}  side {pct(sv,5):6.1f} {pct(sv,50):6.1f} {pct(sv,95):6.1f}"
                  f"  dist p50/95/max {pct(dv,50):5.1f} {pct(dv,95):5.1f} {max(dv):5.1f}  over 5 cm {100.0*sum(d>5 for d in dv)/len(dv):4.0f}%")
            agg.setdefault(key, []).extend(dv)
            agg.setdefault(key + "_f", []).extend(fv)
        pv = [a["pitch"] for a in st]
        print(f"  head pitch standing (down +): p5/50/95 {pct(pv,5):.0f} {pct(pv,50):.0f} {pct(pv,95):.0f}")
    # Where the pelvis sits by head pitch and eye height (eyes above the lower ankle bone; standing ~160).
    agg.setdefault("rows", []).extend((a["pitch"], a["eye_h"], a["head_f"], a["head_s"], a["neck_f"]) for a in st if a["eye_h"] is not None)
    if TS:
        print("  time series (every 0.25 s): t | eye height | head pitch | pelvis fwd/side vs head | vs neck | foot_l, foot_r fwd vs head | capsule speed | standing")
        last = -9.0
        for a in fr:
            if a["t"] - last < 0.25:
                continue
            last = a["t"]
            ff = []
            for k in ("fl", "frr"):
                if a[k]:
                    ff.append((a[k][0] - a["head"][0]) * a["facing"][0] + (a[k][1] - a["head"][1]) * a["facing"][1])
            tm = a["t"] - (mark or 0.0)
            eh = a["eye_h"] if a["eye_h"] is not None else float("nan")
            print(f"    {tm:+6.2f} | {eh:5.0f} | {a['pitch']:4.0f} | {a['head_f']:6.1f} {a['head_s']:6.1f} | {a['neck_f']:6.1f} | "
                  + " ".join(f"{x:6.1f}" for x in ff) + f" | {a['speed']:4.0f} | {int(a['standing'])}")
    # Episodes: pelvis moves vs the head while the head is still.
    eps = []
    i = 0
    while i < len(fr):
        a = fr[i]
        j = i
        while j + 1 < len(fr) and fr[j + 1]["t"] - a["t"] <= 0.4:
            j += 1
        b = fr[j]
        if j > i and a["standing"] and b["standing"]:
            head_mv = math.dist(a["head"][:2], b["head"][:2])
            rel_a = (a["pel"][0] - a["head"][0], a["pel"][1] - a["head"][1])
            rel_b = (b["pel"][0] - b["head"][0], b["pel"][1] - b["head"][1])
            rel_mv = math.dist(rel_a, rel_b)
            if rel_mv >= 3.0 and head_mv < 2.0:
                feet = 0.0
                for k in ("fl", "frr"):
                    if a[k] and b[k]:
                        feet = max(feet, math.dist(a[k][:2], b[k][:2]))
                dpitch = b["pitch"] - a["pitch"]
                df = (rel_b[0] - rel_a[0]) * a["facing"][0] + (rel_b[1] - rel_a[1]) * a["facing"][1]
                eps.append((rel_mv, a["t"], b["t"], head_mv, feet, dpitch, df, a["pitch"]))
                i = j
                continue
        i += 1
    agg.setdefault("eps", 0)
    agg["eps"] += len(eps)
    agg.setdefault("eps_feet", 0)
    agg["eps_feet"] += sum(1 for e in eps if e[4] >= 3.0)
    agg.setdefault("stand_s", 0.0)
    if st:
        agg["stand_s"] += len(st) / max(1, len(fr)) * (fr[-1]["t"] - fr[0]["t"])
    print(f"  hips moving on their own (>=3 cm vs head in 0.4 s, head < 2 cm): {len(eps)}; with a foot moving >=3 cm: {sum(1 for e in eps if e[4] >= 3.0)}")
    for e in sorted(eps, reverse=True)[:n_ep]:
        rel_mv, t0, t1, head_mv, feet, dpitch, df, p0 = e
        tm = f"{t0 - mark:+.2f}" if mark is not None else f"{t0:.2f}"
        print(f"    t {tm} s: hips {rel_mv:4.1f} cm (fwd {df:+.1f}), head {head_mv:.1f} cm, feet {feet:4.1f} cm, head pitch {p0:.0f} -> {p0 + dpitch:.0f}")
        for line in logs:
            if line.find("Body:") >= 0 and ("lean" in line or "step" in line):
                pass
    body = [l for l in logs if "Body: spine pitch" in l]
    if body:
        print(f"  solver log lines in window: {len(body)}; first/last:")
        print("    " + body[0][:300])
        print("    " + body[-1][:300])


TS = False


def main():
    global TS
    args = sys.argv[1:]
    if "--series" in args:
        TS = True
        args.remove("--series")
    n_ep = 8
    if "--episodes" in args:
        k = args.index("--episodes")
        n_ep = int(args[k + 1])
        del args[k:k + 2]
    agg = {}
    for p in args:
        try:
            analyse(p, n_ep, agg)
        except Exception as ex:  # one bad file must not stop the rest
            print(f"{p}: {ex}")
    print("\n=== all replays")
    for key in ("head", "neck"):
        dv = agg.get(key, [])
        fv = agg.get(key + "_f", [])
        if dv:
            print(f"  pelvis vs your {key} standing: dist p50/90/95/max {pct(dv,50):.1f} {pct(dv,90):.1f} {pct(dv,95):.1f} {max(dv):.1f}; fwd p5/50/95 {pct(fv,5):.1f} {pct(fv,50):.1f} {pct(fv,95):.1f}; over 5 cm {100.0*sum(d>5 for d in dv)/len(dv):.0f}%")
    rows = agg.get("rows", [])
    if rows:
        print("  standing: median pelvis fwd vs head [vs neck] (cm, + = ahead of you), by head pitch (rows) and eye height (cols); n in ()")
        eb = [(0, 120), (120, 140), (140, 150), (150, 160), (160, 175), (175, 300)]
        pb = [(-90, 0), (0, 20), (20, 35), (35, 50), (50, 65), (65, 91)]
        print("    pitch \\ eyes " + " ".join(f"{a:>4d}-{b:<4d}       " for a, b in eb))
        for p0, p1 in pb:
            cells = []
            for e0, e1 in eb:
                sel = [r for r in rows if p0 <= r[0] < p1 and e0 <= r[1] < e1]
                if sel:
                    cells.append(f"{pct([r[2] for r in sel],50):6.1f} [{pct([r[4] for r in sel],50):5.1f}]({len(sel):4d})")
                else:
                    cells.append(" " * 19)
            print(f"    {p0:4d}..{p1:<4d}  " + " ".join(cells))
        eh = [r[1] for r in rows]
        print(f"  eye height standing p5/25/50/75/95: {pct(eh,5):.0f} {pct(eh,25):.0f} {pct(eh,50):.0f} {pct(eh,75):.0f} {pct(eh,95):.0f}")
    if agg.get("stand_s"):
        print(f"  hips moving on their own: {agg.get('eps', 0)} in {agg['stand_s']:.0f} s standing ({agg.get('eps_feet', 0)} with a foot stepping)")


if __name__ == "__main__":
    main()
