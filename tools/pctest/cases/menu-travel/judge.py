"""py -I judge.py <HalfSwordVR.log>: after each trip out of the tavern, was the menu's picture laid over the eyes (fixed to the
head) before the new fighter was there? Exit 1 if it was, or if no trip was found."""
import re, sys
t_of = lambda l: float(re.match(r"\[\s*([\d.]+)\]", l).group(1)) if re.match(r"\[\s*([\d.]+)\]", l) else None
trips, tavern, over = [], None, []
for line in open(sys.argv[1], encoding="utf-8", errors="replace"):
    t = t_of(line)
    if t is None: continue
    if "Player pawn:" in line:
        if "Map_Hub_Tavern" in line: tavern, over = t, []
        elif "Willie_BP_C" in line and tavern is not None:
            trips.append((tavern, t, over)); tavern = None
    elif tavern is not None and "flat picture now goes" in line:
        if "over the eyes" in line: over.append([t, None])
        elif over and over[-1][1] is None: over[-1][1] = t
bad = 0
for a, b, o in trips:
    s = sum((e if e else b) - s0 for s0, e in o)
    bad += bool(o)
    print(f"tavern {a:.2f} s, fighter {b:.2f} s: over the eyes for {s:.2f} s in {len(o)} stretch(es) {'FAIL' if o else 'ok'}")
print(f"{len(trips)} trip(s), {bad} bad")
sys.exit(1 if bad or not trips else 0)
