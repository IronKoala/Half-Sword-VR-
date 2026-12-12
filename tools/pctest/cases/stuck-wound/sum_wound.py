"""Sum the stuck joint's per-tick wound in a pctest run (thread tk00rr, "Make stuck blades pull like a flat hand").
Usage: python sum_wound.py <run folder>   (reads every <case>/HalfSwordVR.log below it, or one log file)
Per case: stuck ticks, the game's joint force F (median / 90th / max), ticks over 150 (lock-in-bone line), ticks with raw > 100
(the game's Get Damage gate), foe health lost while stuck, his hold's force (VR only), and the gain lines (Stuck: ...)."""
import os, re, statistics, sys

TICK = re.compile(r"Stab: (flat )?stuck tick: .*?game F (\d+) .*?in bone (\d), raw (-?\d+); victim health (-?[\d.]+)")
HOLD = re.compile(r"hold lag ([\d.]+) cm, force (\d+) N, torque ([\d.]+) N m")
GAIN = re.compile(r"Stuck: .* lodged .*gain ([\d.]+)")


def pct(v, q):
    if not v:
        return float("nan")
    v = sorted(v)
    return v[min(len(v) - 1, int(q * (len(v) - 1) + 0.5))]


def one(path):
    F, raw_hits, inbone, hold, torque, lost, gains = [], 0, 0, [], [], 0.0, set()
    last_hp = None
    with open(path, errors="replace") as fh:
        for line in fh:
            g = GAIN.search(line)
            if g:
                gains.add(g.group(1))
            m = TICK.search(line)
            if not m:
                continue
            f, ib, raw, hp = int(m.group(2)), int(m.group(3)), int(m.group(4)), float(m.group(5))
            F.append(f)
            inbone += ib
            raw_hits += raw > 100
            if last_hp is not None and 0 <= hp < last_hp:
                lost += last_hp - hp
            last_hp = hp if hp >= 0 else last_hp
            h = HOLD.search(line)
            if h:
                hold.append(float(h.group(2)))
                torque.append(float(h.group(3)))
    if not F:
        return "no stuck ticks"
    s = f"ticks {len(F)}, F median {statistics.median(F):.0f} p90 {pct(F, .9):.0f} max {max(F)}, F>150 {sum(x > 150 for x in F)}, in bone {inbone}, raw>100 {raw_hits}, health lost while stuck {lost:.1f}"
    if hold:
        s += f"; hold force median {statistics.median(hold):.0f} N p90 {pct(hold, .9):.0f}, torque median {statistics.median(torque):.1f} N m"
    if gains:
        s += f"; stuck gain {','.join(sorted(gains))}"
    return s


def main(root):
    if os.path.isfile(root):
        print(one(root))
        return
    for d in sorted(os.listdir(root)):
        log = os.path.join(root, d, "HalfSwordVR.log")
        if os.path.isfile(log):
            print(f"{d}: {one(log)}")


if __name__ == "__main__":
    main(sys.argv[1])
