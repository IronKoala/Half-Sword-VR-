"""27ijkn round 3: list every stick in a VR stab_log case log.

Usage: py -3 -I vr_sticks.py <case log> [<case log> ...]
A stick = a run of "Stab: stuck tick" lines on one Constraint_Weapon_Stuck_BP joint. For each: bone, first/last
tick time, what freed it (the release lines within 0.05 s after its last tick), hold lag at the first and last
tick, and the foe pelvis movement from the "Stab: VR stuck/after foe" lines while it lasted (round-3 r3d dll on).
"""
import gzip
import re
import sys

T = re.compile(r"^\[\s*([\d.]+)\]")
TICK = re.compile(r"Stab: stuck tick: joint (\S+) hitting body (\d), activate (\d), distance ([\d.-]+), force lin (\d+) \+ ang (\d+) .*?hold lag ([\d.]+) cm(?:.*?; thrust (\d))?")
TRACE = re.compile(r"Stab: stuck trace: .*stuck bone (\S+)")
REL = re.compile(r"Stab: release: (\S+)\.(Release All Jammed Bones|GGAGA|Release Constraint)")
YANK = re.compile(r"Hold: (left|right) hand pulls \S+ out of the wound \((?:(thrust|cut)(?:, (pulled|held off))?; pulled (\d+) cm since it stuck, (-?\d+) out along it; hand (\d+) cm from the grip(?: for ([\d.]+) s)?|hand (\d+) cm from the grip, (-?\d+) out)")
CUT = re.compile(r"Stab: (left|right) cut goes through: \S+ let out of (\S+) after ([\d.]+) s, hand (\d+) cm")
FOE = re.compile(r"Stab: VR (stuck|after) foe (\S+) pelvis \(([-\d.]+), ([-\d.]+), ([-\d.]+)\), ([\d.]+) cm from your pelvis .* flat ([\d.]+) cm")
FRONT = re.compile(r"Script: hsvr\.foe_front: \S+ put")
CASE = re.compile(r"hsvr\.case(?:_here)? (\S+)")


def parse(path):
    lines = (gzip.open(path, "rt", encoding="utf-8", errors="replace") if path.endswith(".gz") else open(path, encoding="utf-8", errors="replace")).read().splitlines()
    sticks = {}
    order = []
    events = []  # (t, kind, text)
    foe = []
    fronts = []
    last_bone = None
    for ln in lines:
        m = T.match(ln)
        if not m:
            continue
        t = float(m.group(1))
        if (mm := TRACE.search(ln)):
            last_bone = mm.group(1)
        if (mm := TICK.search(ln)):
            j = mm.group(1)
            if j not in sticks:
                sticks[j] = {"joint": j, "t0": t, "t1": t, "bone": last_bone, "lag0": float(mm.group(7)), "lag1": float(mm.group(7)), "ticks": 0, "hit0": 0, "thrust": mm.group(8) if mm.group(8) is not None else "?"}
                order.append(j)
            s = sticks[j]
            s["t1"] = t
            s["lag1"] = float(mm.group(7))
            s["ticks"] += 1
            if mm.group(2) == "0":
                s["hit0"] += 1
        elif (mm := YANK.search(ln)):
            if mm.group(2):
                how = mm.group(3) or "pulled"
                extra = f", hand {mm.group(6)} cm off for {mm.group(7)} s" if mm.group(7) else ""
                events.append((t, "yank", f"{'HELD OFF' if how == 'held off' else 'yank'} ({mm.group(2)}; pulled {mm.group(4)} cm since stuck, {mm.group(5)} out{extra})"))
            else:
                events.append((t, "yank", f"yank (hand {mm.group(8)} cm, {mm.group(9)} out)"))
        elif (mm := CUT.search(ln)):
            events.append((t, "cut", f"cut_follow_through ({mm.group(2)}, {mm.group(3)} s, hand {mm.group(4)} cm)"))
        elif (mm := REL.search(ln)):
            events.append((t, mm.group(2), mm.group(1)))
        elif FRONT.search(ln):
            fronts.append(t)
        elif (mm := FOE.search(ln)):
            foe.append((t, float(mm.group(3)), float(mm.group(4)), float(mm.group(5)), mm.group(2), float(mm.group(7))))
    out = []
    for j in order:
        s = sticks[j]
        near = [e for e in events if s["t1"] - 0.001 <= e[0] <= s["t1"] + 0.06]
        kinds = [e[1] for e in near]
        if "yank" in kinds:
            why = next(e[2] for e in near if e[1] == "yank")
            if s["ticks"] <= 1:
                why += " **on its first tick**"
        elif "cut" in kinds:
            why = next(e[2] for e in near if e[1] == "cut")
        elif "Release All Jammed Bones" in kinds:
            why = "RAJB (not the mod's yank/cut)"
        elif "Call Dismember" in kinds:
            why = "dismember"
        elif "Release Constraint" in kinds or "GGAGA" in kinds:
            why = "joint's own keep test (trace/hit body lost)" if s["hit0"] else "joint released (keep test)"
        else:
            why = "no release line (log end / weapon dropped?)"
        # Pelvis movement while stuck (+0.3 s), up to the first hsvr.foe_front teleport of the test inside it.
        cut = min([ft for ft in fronts if s["t0"] <= ft <= s["t1"] + 0.3], default=None)
        fs = [f for f in foe if s["t0"] <= f[0] <= (cut if cut is not None else s["t1"] + 0.3)]
        if fs:
            fs = [f for f in fs if f[4] == fs[0][4]]  # the same foe all through (the log takes the first Willie it finds)
        if len(fs) >= 2:
            x0, y0 = fs[0][1], fs[0][2]
            drag = max(((f[1] - x0) ** 2 + (f[2] - y0) ** 2) ** 0.5 for f in fs)
            dz = min(f[3] - fs[0][3] for f in fs)
            dn = fs[-1][5] - fs[0][5] if len(fs[0]) > 5 else 0.0
            drag_s = f"{drag:.0f} cm" + (f" (and {-dz:.0f} cm down)" if dz < -10 else "") + (f", {-dn:.0f} cm closer to you" if dn < -5 else "")
            if cut is not None:
                drag_s += f" (until the test moved him {cut - s['t0']:.2f} s in)"
        else:
            drag_s = "-"
        out.append((s["bone"], s["t1"] - s["t0"], why, s["lag0"], s["lag1"], drag_s, s["t0"], s["thrust"]))
    used = set()
    for j in order:
        st = sticks[j]
        for e in events:
            if e[1] == "yank" and st["t1"] - 0.001 <= e[0] <= st["t1"] + 0.06:
                used.add(e[0])
    for e in events:
        if e[1] == "yank" and e[0] not in used:
            out.append(("?", 0.0, e[2] + " **before any stuck tick was logged (first tick)**", 0.0, 0.0, "-", e[0], "?"))
    out.sort(key=lambda r: r[6])
    return out


if __name__ == "__main__":
    for p in sys.argv[1:]:
        rows = parse(p)
        print(f"## {p}\n")
        print("| at s | bone | Thrust? | lasted s | freed by | hold lag at stick / release cm | foe pelvis moved |")
        print("|---|---|---|---|---|---|---|")
        for bone, dur, why, l0, l1, drag, t0, th in rows:
            print(f"| {t0:.2f} | {bone} | {th} | {dur:.2f} | {why} | {l0:.0f} / {l1:.0f} | {drag} |")
        if rows:
            ds = sorted(r[1] for r in rows)
            print(f"\n{len(rows)} sticks; lasted min {ds[0]:.2f}, median {ds[len(ds)//2]:.2f}, max {ds[-1]:.2f} s\n")
        else:
            print("\nno sticks\n")
