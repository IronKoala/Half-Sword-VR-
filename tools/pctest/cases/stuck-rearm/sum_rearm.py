"""Thread c6c8qm: per case, the "Stuck:" lodge / let-go / out lines of the held weapon's stretch stop.
Usage: python sum_rearm.py <run folder or log>. Per case: lodges, let-gos, and for each let-go the item's distance at let-go,
the most it was off until back inside, and how long that took; lodges that start while the item was still out (re-lodge = hammering)."""
import os, re, sys

LODGE = re.compile(r"Stuck: (\S+) lodged: .*stop is off")
LETGO = re.compile(r"Stuck: (\S+) let go: .*\(item (-?[\d.]+) cm off")
OUT = re.compile(r"Stuck: (\S+) out: .*\(item (-?[\d.]+) cm off; ([\d.]+) s after the game let it go, at most (-?[\d.]+) cm off")


def one(path):
    lodges = letgos = relodge = 0
    outs, out_open = [], False
    with open(path, errors="replace") as fh:
        for line in fh:
            if LODGE.search(line):
                lodges += 1
                relodge += out_open
                out_open = False
            elif (m := LETGO.search(line)):
                letgos += 1
                out_open = float(m.group(2)) > 40.0
                outs.append((float(m.group(2)), None, None))
            elif (m := OUT.search(line)):
                out_open = False
                if outs and outs[-1][1] is None:
                    outs[-1] = (outs[-1][0], float(m.group(4)), float(m.group(3)))
    far = [o for o in outs if o[0] > 40.0]
    return lodges, letgos, relodge, outs, far


def main(root):
    logs = []
    if os.path.isfile(root):
        logs = [root]
    else:
        for d, _, fs in os.walk(root):
            if "HalfSwordVR.log" in fs and "launch-" not in os.path.basename(d):
                logs.append(os.path.join(d, "HalfSwordVR.log"))
    print("case | lodges | let-gos | let-go past 40 cm | re-lodged while out | worst at let-go / most off / s to back inside")
    for p in sorted(logs):
        lodges, letgos, relodge, outs, far = one(p)
        worst = max(far, key=lambda o: o[0]) if far else None
        w = "-" if not worst else f"{worst[0]:.0f} / {worst[1] if worst[1] is not None else '?'} / {worst[2] if worst[2] is not None else 'never'}"
        slow = [o for o in far if o[2] is None or o[2] > 1.0]
        print(f"{os.path.basename(os.path.dirname(p))} | {lodges} | {letgos} | {len(far)} | {relodge} | {w} | >1 s out: {len(slow)}")


if __name__ == "__main__":
    main(sys.argv[1])
