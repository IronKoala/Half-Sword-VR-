import os, re, sys, csv
out = sys.argv[1]
rows = []
for name in sorted(os.listdir(out)):
    log = os.path.join(out, name, "HalfSwordVR.log")
    if not os.path.isfile(log) or name.startswith("launch"):
        continue
    t = open(log, encoding="utf-8", errors="replace").read().splitlines()
    exp = {}
    for l in t:
        m = re.search(r"EXPECT (PASS|FAIL)\w*: (\S+) .*?\(is ([^)]*)\)", l)
        if m:
            if m.group(2) == "two_hand" and "two_hand_first" not in exp:
                exp["two_hand_first"] = (m.group(3), m.group(1))
            exp[m.group(2)] = (m.group(3), m.group(1))
    mass = [re.search(r"Hold: right hand holds (\S+): mass ([\d.]+) kg", l) for l in t]
    mass = [m for m in mass if m]
    tier = [l.split("] ", 2)[-1] for l in t if "Tier: his Muscle Rate" in l]
    weight = [l.split("] ", 2)[-1] for l in t if "Weight: right hand" in l]
    gone = [l for l in t if "give_weapon" in l and ("no " in l or "could not" in l)]
    g = lambda k: exp.get(k, ("", ""))[0]
    two = "_2h" in name
    rows.append(dict(case=name, mr=g("var:Muscle_Rate"), mass=(mass[-1].group(2) if mass else ""),
        lag=g("two_hold_lag_mean") if two else g("one_gap_r_mid"),
        trail=g("two_turn_mean") if two else g("one_turn_r_mid"),
        trail_fast="" if two else g("one_turn_r_fast"),
        spin=g("two_spin_max") if two else g("held_spin_max_r"),
        held=g("two_hand") if two else g("held_r"),
        took2=exp.get("two_hand_first", ("", ""))[1] if two else "",
        stamina=g("stamina"),
        tier=(tier[-1] if tier else ""), weight=(weight[-1] if weight else ""), err=";".join(gone)[:120]))
w = csv.DictWriter(sys.stdout, fieldnames=list(rows[0].keys()), delimiter="|")
w.writeheader()
for r in rows:
    w.writerow(r)
