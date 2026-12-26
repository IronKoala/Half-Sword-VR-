# Release gate verdict: py -I gate.py <run folder> [--list <list.txt>] [--baseline <baseline.json>] [--write-baseline]
#
# <run folder> = a run-suite.ps1 / run-parallel.ps1 -Out of tools/pctest/cases/release-gate/list.txt.
# Prints one line per case and a verdict, and writes <run folder>\gate.md (paste it into the change list).
#
#   PASS     every listed case passed (a case that failed while sharing a launch but passed in its own launch counts, with a
#            LEAK warning), and no weight-ladder cell moved more than the noise band from the baseline.
#   CHANGED  pass/fail is clean but a ladder cell moved: allowed only when the batch meant to change weight/hold (say so in the
#            change list, and that change must also have run the full ladder, weight-ladder.md).
#   FAIL     a case failed in its own launch, or never ran to its end (TIMEOUT), or is missing. Do not install.
#   RERUN    a case only ever ran SLOW (starved game): run the list again; no verdict.
# Exit code: 0 PASS, 1 FAIL, 2 CHANGED, 3 RERUN.
#
# --write-baseline stores the ladder cells of this run as the new baseline (do it on the INSTALLED build, after a PASS, when a
# batch that changed weight/hold has been installed).
import csv, json, os, re, statistics, sys

here = os.path.dirname(os.path.abspath(__file__))
args = sys.argv[1:]
def opt(name, default):
    if name in args:
        i = args.index(name); v = args[i + 1]; del args[i:i + 2]; return v
    return default
list_file = opt("--list", os.path.join(here, "list.txt"))
base_file = opt("--baseline", os.path.join(here, "baseline.json"))
write_base = "--write-baseline" in args
args = [a for a in args if a != "--write-baseline"]
if len(args) != 1:
    sys.exit("usage: py -I gate.py <run folder> [--list <list.txt>] [--baseline <baseline.json>] [--write-baseline]")
root = args[0]

# Ladder noise band: two runs of the same build moved cells up to ~25% (giga pollaxe, Dec 13 ladder), so 30% plus an
# absolute floor so near-zero readings don't flag on a hair.
BAND = 0.30
FLOOR = {"lag": 1.0, "trail": 2.0, "follow": 0.08}
KEYS1 = {"lag": "one_gap_r_mid", "trail": "one_turn_r_mid", "follow": "follow_r"}
KEYS2 = {"lag": "two_hold_lag_mean", "trail": "two_turn_mean", "follow": "follow2_r"}

listed = []
for line in open(list_file, encoding="utf-8"):
    t = line.strip()
    if t and not t.startswith("#"):
        listed.append(t.split("|", 1)[0].strip())

# results.csv: run-suite (case,run,...) or run-parallel (copy,chunk,case,run,...)
rows = []
tops = [os.path.join(root, "results.csv")] if os.path.isfile(os.path.join(root, "results.csv")) else \
       [os.path.join(dp, "results.csv") for dp, dn, fn in os.walk(root) if "results.csv" in fn]
for p in tops:  # run-parallel's top results.csv already holds every chunk's rows
    with open(p, encoding="ascii", errors="replace") as f:
        rows += list(csv.DictReader(f))
by = {}
for r in rows:
    by.setdefault(r["case"], []).append(r)

lines, worst = [], 0   # 0 pass, 2 changed, 3 rerun, 1 fail (fail wins)
rank = {0: 0, 2: 1, 3: 2, 1: 3}
def bump(code):
    global worst
    if rank[code] > rank[worst]:
        worst = code

for name in listed:
    rs = by.get(name, [])
    shared = [r for r in rs if r["run"] == "shared"]
    fresh = [r for r in rs if r["run"] == "fresh"]
    res = lambda xs: [r["result"] for r in xs]
    if not rs:
        lines.append(f"FAIL    {name}: never ran (missing from results)"); bump(1); continue
    counted = [r for r in rs if r["result"] in ("pass", "FAIL", "TIMEOUT")]
    if not counted:
        lines.append(f"RERUN   {name}: only SLOW runs ({', '.join(res(rs))})"); bump(3); continue
    if any(r["result"] == "pass" for r in shared) and not any(r["result"] != "pass" for r in counted):
        lines.append(f"pass    {name}"); continue
    # The suite re-runs a shared failure in a launch of its own; with -Fresh every run is a fresh one.
    if fresh and all(r["result"] == "pass" for r in fresh if r["result"] != "SLOW") and any(r["result"] == "pass" for r in fresh):
        if any(r["result"] in ("FAIL", "TIMEOUT") for r in shared):
            lines.append(f"pass    {name}  (LEAK: failed sharing a launch, passed alone: a case before it left something behind)")
        else:
            lines.append(f"pass    {name}")
        continue
    bad = [r for r in counted if r["result"] != "pass"]
    lines.append(f"FAIL    {name}: " + "; ".join(f"{r['run']} {r['result']} ({r['passed']} passed, {r['failed']} failed)" for r in bad))
    bump(1)

# ---- ladder cells ----------------------------------------------------------------------------------------------------------
def ladder(root):
    cells = {}
    for dp, dn, fn in os.walk(root):
        for d in dn:
            if "__" not in d or d.endswith("-fresh") and os.path.isdir(os.path.join(dp, d[:-6])):
                continue
            log = os.path.join(dp, d, "HalfSwordVR.log")
            if not os.path.isfile(log):
                continue
            cell = d.split("__", 1)[1].replace("-fresh", "")
            e = {}
            for l in open(log, encoding="utf-8", errors="replace"):
                m = re.search(r"EXPECT \w+: (\w+) .*?\(is ([-\d.e+]+)\)", l)
                if m:
                    e[m.group(1)] = float(m.group(2))
            if e.get("held_r", 0) < 1 or (cell.endswith("_2h") and e.get("two_hand", 0) < 1):
                cells.setdefault(cell, {"runs": []})["not_held"] = True; continue  # a held run of it elsewhere (its own-launch rerun) still counts
            keys = KEYS2 if cell.endswith("_2h") else KEYS1
            cells.setdefault(cell, {"runs": []})["runs"].append({k: e[x] for k, x in keys.items() if x in e and e[x] >= 0})
    out = {}
    for c, v in cells.items():
        if not v["runs"]:
            out[c] = {"not_held": True}; continue
        out[c] = {k: statistics.median([r[k] for r in v["runs"] if k in r]) for k in ("lag", "trail", "follow") if any(k in r for r in v["runs"])}
    return out

cur = ladder(root)
base = json.load(open(base_file, encoding="utf-8")) if os.path.isfile(base_file) and not write_base else {}
for c in sorted(cur):
    v = cur[c]
    if v.get("not_held"):
        lines.append(f"FAIL    ladder {c}: the weapon was not held (or the second hand never took it)"); bump(1); continue
    nums = ", ".join(f"{k} {v[k]:.2f}" for k in ("lag", "trail", "follow") if k in v)
    if not base.get(c):
        lines.append(f"info    ladder {c}: {nums} (no baseline)"); continue
    moved = []
    for k, b in base[c].items():
        if k in v and b > 0 and abs(v[k] - b) > max(BAND * b, FLOOR[k]):
            moved.append(f"{k} {b:.2f} -> {v[k]:.2f} ({100 * (v[k] / b - 1):+.0f}%)")
    if moved:
        lines.append(f"CHANGED ladder {c}: " + "; ".join(moved)); bump(2)
    else:
        lines.append(f"pass    ladder {c}: {nums}")

verdict = {0: "PASS", 1: "FAIL", 2: "CHANGED", 3: "RERUN"}[worst]
dll = ""
for dp, dn, fn in os.walk(root):
    if "run.txt" in fn:
        m = re.search(r"test dll ([0-9a-f]{40})", open(os.path.join(dp, "run.txt"), encoding="ascii", errors="replace").read())
        if m:
            dll = m.group(1); break
report = [f"# Release gate: {verdict}", "", f"- run folder: {root}", f"- dll sha1: {dll or '?'}",
          f"- cases: {len(listed)} listed, {sum(1 for l in lines if l.startswith('pass'))} pass lines", "", "```"] + lines + ["```"]
print("\n".join(report))
open(os.path.join(root, "gate.md"), "w", encoding="utf-8", newline="\n").write("\n".join(report) + "\n")
if write_base:
    good = {c: v for c, v in cur.items() if not v.get("not_held")}
    json.dump(good, open(base_file, "w", encoding="utf-8", newline="\n"), indent=1, sort_keys=True)
    print(f"baseline written: {base_file} ({len(good)} cells, dll {dll[:8]})")
sys.exit(worst)
