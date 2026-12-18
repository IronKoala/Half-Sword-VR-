# Change list for one batch install (safe installs, docs/safe-installs.md step 6).
#
#   py -I tools/install/changelist.py --from <installed sha> --to <candidate sha> [--ini-before <his ini now>]
#        [--ini-after <ini that will be installed>] [--gate <gate run folder or gate.md>] [--review <review.md>] [--out <file.md>]
#
# --from: what is in his game now (main, which == the installed build). --to: the candidate tip being installed.
# Prints Markdown:
#   1. What changed: every commit in from..to (first line), grouped by the thread branch it was merged from.
#   2. Settings: mod defaults that changed (config.hpp code defaults and HalfSwordVR.default.ini), and keys that differ
#      between --ini-before and --ini-after (his own ini; usually none: we never edit it without his ask).
#   3. Switches: "Switch:" lines from commit messages (new behaviour shipped OFF because the rig can't test it).
#   4. What to watch: "Watch:" lines from commit messages (what he should look for while he plays).
#   5. Gate verdict (gate.md) and review verdict, when given.
# Commit message lines this reads (put them in the merge commit into `candidate`, or in any commit of the batch):
#   Watch: <one sentence, what he'll notice and where>
#   Switch: <ini key>=<value that turns it on> <what it does>
import os, re, subprocess, sys

args = sys.argv[1:]
def opt(name, default=None):
    if name in args:
        i = args.index(name); v = args[i + 1]; del args[i:i + 2]; return v
    return default
a, b = opt("--from"), opt("--to")
ini_before, ini_after = opt("--ini-before"), opt("--ini-after")
gate, review, out = opt("--gate"), opt("--review"), opt("--out")
repo = opt("--repo", os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
if not a or not b:
    sys.exit("usage: py -I changelist.py --from <installed sha> --to <candidate sha> [--ini-before f] [--ini-after f] [--gate dir|gate.md] [--review f] [--out f]")

def git(*xs):
    return subprocess.run(["git", "-C", repo, *xs], capture_output=True, text=True, encoding="utf-8", errors="replace", check=True).stdout
def show(rev, path):
    try:
        return git("show", f"{rev}:{path}")
    except subprocess.CalledProcessError:
        return ""

full_a, full_b = git("rev-parse", a).strip(), git("rev-parse", b).strip()
if subprocess.run(["git", "-C", repo, "merge-base", "--is-ancestor", full_a, full_b]).returncode != 0:
    print(f"WARNING: {a} is not an ancestor of {b}: the candidate does not contain the installed build. Merge main into candidate first.\n")

# ---- 1. commits, grouped by the branch named in their merge into candidate -------------------------------------------------
log = git("log", "--reverse", "--format=%H%x1f%P%x1f%s%x1f%b%x1e", f"{full_a}..{full_b}")
commits = []
for rec in log.split("\x1e"):
    rec = rec.strip("\n")
    if not rec:
        continue
    h, parents, subj, body = (rec.split("\x1f") + ["", "", "", ""])[:4]
    commits.append({"h": h, "merge": len(parents.split()) > 1, "subj": subj.strip(), "body": body})
groups, order = {}, []
def add(g, c):
    if g not in groups:
        groups[g] = []; order.append(g)
    groups[g].append(c)
by_hash = {c["h"]: c for c in commits}
seen = set()
# candidate's own line (first parents): a merge brings in a thread branch (named in its subject), a plain commit is direct.
for h in git("rev-list", "--first-parent", "--reverse", f"{full_a}..{full_b}").split():
    c = by_hash.get(h)
    if not c:
        continue
    if c["merge"]:
        m = re.search(r"claude/project-thread-([a-z0-9]+)", c["subj"] + " " + c["body"])
        g = m.group(1) if m else c["subj"]
        p1, p2 = git("rev-parse", f"{h}^1", f"{h}^2").split()[:2]
        for x in git("rev-list", "--reverse", "--no-merges", f"{p1}..{p2}").split():
            if x in by_hash and x not in seen:
                seen.add(x); add(g, by_hash[x])
    elif h not in seen:
        seen.add(h); add("direct on candidate", c)
for c in commits:  # anything left (merges of merges)
    if not c["merge"] and c["h"] not in seen:
        seen.add(c["h"]); add("other", c)

# ---- 2. settings ---------------------------------------------------------------------------------------------------------
HPP = "mod/HalfSwordVR/src/config.hpp"
INI = "mod/HalfSwordVR/HalfSwordVR.default.ini"
def hpp_defaults(text):
    d = {}
    for l in text.splitlines():
        m = re.match(r"\s*(?:bool|int|float|double|std::string|uint32_t|int32_t)\s+(\w+)(\[[^=]*\])?\s*=\s*(.+?);\s*(//.*)?$", l)
        if m:
            d[m.group(1)] = re.sub(r"\s+", " ", m.group(3))
    return d
def ini_keys(text):
    d = {}
    for l in text.splitlines():
        l = l.strip()
        if l and not l.startswith((";", "#", "[")) and "=" in l:
            k, v = l.split("=", 1); d[k.strip()] = v.strip()
    return d
def diff(x, y):
    rows = []
    for k in sorted(set(x) | set(y)):
        if k not in x: rows.append(f"`{k}` new = `{y[k]}`")
        elif k not in y: rows.append(f"`{k}` removed (was `{x[k]}`)")
        elif x[k] != y[k]: rows.append(f"`{k}` `{x[k]}` -> `{y[k]}`")
    return rows
code_rows = diff(hpp_defaults(show(full_a, HPP)), hpp_defaults(show(full_b, HPP)))
dini_rows = diff(ini_keys(show(full_a, INI)), ini_keys(show(full_b, INI)))
his_rows = []
if ini_before and ini_after:
    rd = lambda p: open(p, encoding="utf-8", errors="replace").read()
    his_rows = diff(ini_keys(rd(ini_before)), ini_keys(rd(ini_after)))

# ---- 3/4. switches and watch lines ---------------------------------------------------------------------------------------
watch, switch = [], []
for c in commits:
    for l in (c["subj"] + "\n" + c["body"]).splitlines():
        l = l.strip()
        if l.lower().startswith("watch:") and l[6:].strip() not in watch: watch.append(l[6:].strip())
        if l.lower().startswith("switch:") and l[7:].strip() not in switch: switch.append(l[7:].strip())

# ---- output ----------------------------------------------------------------------------------------------------------------
o = [f"# Install change list: {full_a[:8]} -> {full_b[:8]}", ""]
o.append(f"{sum(len(v) for v in groups.values())} commits from {len(order)} thread(s).")
o += ["", "## What changed", ""]
for g in order:
    o.append(f"**{g}**")
    for c in groups[g]:
        o.append(f"- {c['subj']} ({c['h'][:8]})")
    o.append("")
o += ["## Settings", ""]
o.append("Mod defaults in code (apply when his ini has no line for the key):" if code_rows else "Mod defaults in code: no change.")
o += [f"- {r}" for r in code_rows]
o.append("")
o.append("Default ini (new installs / missing keys):" if dini_rows else "Default ini: no change.")
o += [f"- {r}" for r in dini_rows]
o.append("")
if ini_before and ini_after:
    o.append("His ini:" if his_rows else "His ini: untouched.")
    o += [f"- {r}" for r in his_rows]
else:
    o.append("His ini: not compared (no --ini-before/--ini-after given).")
# Only switches that really ship OFF (their key's default in code at --to is false/0); commits also write "Switch:" for
# rollback hints on keys that ship on, which belong elsewhere.
defaults_b = hpp_defaults(show(full_b, HPP))
off = []
for sw in switch:
    m = re.match(r"\s*(\w+)\s*=", sw)
    if m and defaults_b.get(m.group(1), "").strip().lower().rstrip("f") in ("false", "0", "0.0") and sw not in off:
        off.append(sw)
o += ["", "## Off by default (the rig can't test these yet)", ""]
o += [f"- {s}" for s in off] if off else ["- none"]
o += ["", "## What to watch while you play", ""]
o += [f"- {w}" for w in watch] if watch else ["- (no Watch: lines in the batch's commits: write them before installing)"]
if gate:
    gp = os.path.join(gate, "gate.md") if os.path.isdir(gate) else gate
    first = open(gp, encoding="utf-8").readline().strip() if os.path.isfile(gp) else "gate.md not found"
    o += ["", "## Checks", "", f"- {first.lstrip('# ')} ({gp})"]
if review:
    first = open(review, encoding="utf-8").readline().strip() if os.path.isfile(review) else "review file not found"
    if not gate: o += ["", "## Checks", ""]
    o.append(f"- Independent {first.lstrip('# ')} ({review})")
text = "\n".join(o) + "\n"
if out:
    open(out, "w", encoding="utf-8", newline="\n").write(text)
print(text)
