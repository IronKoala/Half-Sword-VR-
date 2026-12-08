import csv, sys
rows = list(csv.DictReader(open(sys.argv[1], encoding="utf-8"), delimiter="|"))
by = {}
for r in rows:
    tag, case = r["case"].split("__", 1)
    by.setdefault(case, {})[tag] = r
tags = ["bp", "G1", "G2", "G3"]
def f(x, nd=1):
    try:
        return f"{float(x):.{nd}f}"
    except Exception:
        return "-"
order = sorted(by, key=lambda c: ({"min": 0, "med": 1, "max": 2}[c.split("_")[0]], c))
for case in order:
    cells = []
    for t in tags:
        r = by[case].get(t)
        if not r:
            cells.append("n/a")
            continue
        two = "_2h" in case
        s = f"{f(r['lag'])}·{f(r['trail'])}" + ("" if two else f"/{f(r['trail_fast'],0)}") + f" sp{f(r['spin'],0)}"
        if two:
            s += f" j{f(r['jit'])}"
        s += f" st{f(r['stam_min'],0)}"
        if r["held"] not in ("1", "1.0"):
            s += " DROP"
        cells.append(s)
    print(f"{case} | " + " | ".join(cells))
