"""27ijkn round 7: per stuck blade in a lying foe, flat or VR: how long, what freed it, and the foe's pelvis path while it was in
and 0.5 s after (cm toward the player), with the velocities logged at the release (round-7 test dll).
Usage: py -3 -I r7_slide.py <HalfSwordVR.log or .log.gz> ..."""
import gzip
import math
import re
import sys

T = re.compile(r"^\[\s*([\d.]+)\]")
PEL = re.compile(r"Stab: (flat|VR)( stuck| after| release)? foe (\S+) pelvis \(([-\d.]+), ([-\d.]+), ([-\d.]+)\), [\d.]+ cm from your pelvis "
                 r"\(([-\d.]+), ([-\d.]+), ([-\d.]+)\) flat ([\d.]+) cm"
                 r"(?:; pelvis vel ([\d.]+) cm/s \((-?[\d.]+) toward you, (-?[\d.]+) up\))?"
                 r"(?:; (\S+) vel ([\d.]+) cm/s \((-?[\d.]+) toward you, (-?[\d.]+) up\))?")
HOLD = re.compile(r"Stab: VR release hold: \w+ hand lag ([\d.]+) cm, force (\d+) N, controller along (\d+) cm/s")
YANK = re.compile(r"Hold: \w+ hand pulls \S+ out of the wound \((thrust|cut), (pulled|held off)")
FLAT_MADE = re.compile(r"Stab: flat stuck joint \S+ \(\w+ hand, \S+\) made: bone (\S+), thrust (\d)")
VR_TICK = re.compile(r"Stab: stuck tick.*?bone (\S+?)[,;) ].*; thrust (\d)")
VR_TICK2 = re.compile(r"Stab: stuck tick.*; thrust (\d)")


def read(path):
    op = gzip.open if path.endswith(".gz") else open
    with op(path, "rt", encoding="utf-8", errors="replace") as f:
        return f.readlines()


def run(path):
    lines = read(path)
    samples = []  # (t, tag, foe, fx, fy, fz, px, py, flat, pv_t, bone, bv, bv_t)
    events = []   # (t, kind, text)
    for ln in lines:
        m = T.match(ln)
        if not m:
            continue
        t = float(m.group(1))
        p = PEL.search(ln)
        if p:
            tag = (p.group(2) or "").strip() or "idle"
            samples.append(dict(t=t, tag=tag, foe=p.group(3), f=(float(p.group(4)), float(p.group(5)), float(p.group(6))),
                                p=(float(p.group(7)), float(p.group(8))), flat=float(p.group(10)),
                                pv=float(p.group(11)) if p.group(11) else None, pvt=float(p.group(12)) if p.group(12) else None,
                                pvz=float(p.group(13)) if p.group(13) else None,
                                bone=p.group(14), bv=float(p.group(15)) if p.group(15) else None,
                                bvt=float(p.group(16)) if p.group(16) else None))
            continue
        if "Script:" in ln and ("hsvr.foe_front" in ln or "hsvr.foe_call" in ln) and " s: " in ln:
            events.append((t, "teleport", ln))
        elif (h := HOLD.search(ln)):
            events.append((t, "hold", h.groups()))
        elif (y := YANK.search(ln)):
            events.append((t, "yank", y.groups()))
        elif "Release All Jammed Bones from" in ln:
            events.append((t, "rajb", ln))
        elif "Call Dismember" in ln and "Stab:" in ln:
            events.append((t, "dismember", ln))
        elif (fm := FLAT_MADE.search(ln)):
            events.append((t, "made", (fm.group(1), fm.group(2))))
        elif "Stab: stuck tick" in ln:
            tm = VR_TICK2.search(ln)
            if tm:
                events.append((t, "tick", tm.group(1)))
    rows = []
    i = 0
    while i < len(samples):
        s = samples[i]
        if s["tag"] != "stuck":
            i += 1
            continue
        j = i
        while j < len(samples) and samples[j]["tag"] == "stuck":
            j += 1
        if j >= len(samples) or samples[j]["tag"] != "release":
            i = j
            continue
        rel = samples[j]
        start = samples[i]
        foe = rel["foe"]
        mode = "flat" if "flat" in path.replace("\\", "/").split("/")[-1] or "_flat" in path else "VR"
        # freed by
        freed = "keep test"
        thrust = "?"
        hold = None
        for (et, k, v) in events:
            if rel["t"] - 0.12 <= et <= rel["t"] + 0.02:
                if k == "yank":
                    freed = f"mod yank ({v[1]})"
                elif k == "rajb" and not freed.startswith("mod"):
                    freed = "game RAJB"
                elif k == "dismember":
                    freed = "dismember"
            if k == "hold" and rel["t"] - 0.01 <= et <= rel["t"] + 0.03:
                hold = v
            if k in ("made", "tick") and start["t"] - 0.15 <= et <= rel["t"]:
                if thrust == "?":
                    thrust = v[1] if k == "made" else v
        # toward-you axis from the start
        dx, dy = start["p"][0] - start["f"][0], start["p"][1] - start["f"][1]
        n = math.hypot(dx, dy) or 1.0
        ux, uy = dx / n, dy / n
        same = [x for x in samples[i:j + 1] if x["foe"] == foe]
        def toward(a, b):
            return (b["f"][0] - a["f"][0]) * ux + (b["f"][1] - a["f"][1]) * uy
        during = max([toward(same[0], x) for x in same] + [0.0]) if same else 0.0
        during_end = toward(same[0], rel) if same else 0.0
        # after: same foe, tag after, within 0.5 s, cut at a teleport
        cut = min([et for (et, k, _) in events if k == "teleport" and et > rel["t"]] + [1e9])
        after = [x for x in samples[j + 1:] if x["foe"] == foe and x["t"] <= rel["t"] + 0.55 and x["t"] < cut and x["tag"] in ("after", "idle")]
        after_move = toward(rel, after[-1]) if after else None
        after_max = max([toward(rel, x) for x in after] + [0.0]) if after else None
        you_moved = math.hypot(rel["p"][0] - start["p"][0], rel["p"][1] - start["p"][1])
        rows.append(dict(t=start["t"], mode=mode, bone=rel["bone"] or "?", thrust=thrust, lasted=rel["t"] - start["t"], freed=freed,
                         z=start["f"][2], during=during, during_end=during_end, after=after_move, after_max=after_max,
                         after_n=len(after), pvt=rel["pvt"], pvz=rel["pvz"], pv=rel["pv"], bvt=rel["bvt"], bv=rel["bv"], hold=hold,
                         you=you_moved, flat0=start["flat"]))
        i = j + 1
    return rows


def fmt(x, f="%.0f"):
    return "-" if x is None else f % x


def main():
    allrows = []
    for path in sys.argv[1:]:
        rows = run(path)
        name = path.replace("\\", "/").split("/")[-1].replace(".log.gz", "")
        if "HalfSwordVR" in name:
            name = path.replace("\\", "/").split("/")[-2]
        print(f"\n## {name}\n")
        print("| at s | bone | Thrust? | lasted s | freed by | foe pelvis z | you moved cm | toward you while in (max / at release) cm | "
              "toward you 0.5 s after (end / max) cm | at release: pelvis vel toward you (up) | stuck bone vel toward you | hold lag / force / ctl |")
        print("|---|---|---|---|---|---|---|---|---|---|---|---|")
        for r in rows:
            h = r["hold"]
            print(f"| {r['t']:.2f} | {r['bone']} | {r['thrust']} | {r['lasted']:.2f} | {r['freed']} | {r['z']:.0f} | {r['you']:.0f} | "
                  f"{r['during']:.0f} / {r['during_end']:.0f} | {fmt(r['after'])} / {fmt(r['after_max'])} | {fmt(r['pvt'])} cm/s ({fmt(r['pvz'])}) | "
                  f"{fmt(r['bvt'])} of {fmt(r['bv'])} cm/s | {(h[0] + ' cm / ' + h[1] + ' N / ' + h[2] + ' cm/s') if h else '-'} |")
        allrows += [dict(r, case=name) for r in rows]
    for mode in ("flat", "VR"):
        rs = [r for r in allrows if r["mode"] == mode]
        if not rs:
            continue
        aft = [r["after"] for r in rs if r["after"] is not None]
        print(f"\n{mode}: {len(rs)} sticks; lasted {min(r['lasted'] for r in rs):.2f}-{max(r['lasted'] for r in rs):.2f} s; "
              f"toward you while in max {max(r['during'] for r in rs):.0f} cm; after release {min(aft) if aft else 0:.0f} to {max(aft) if aft else 0:.0f} cm; "
              f"pelvis vel toward you at release {min(r['pvt'] or 0 for r in rs):.0f} to {max(r['pvt'] or 0 for r in rs):.0f} cm/s")


if __name__ == "__main__":
    main()
