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
    stam = [float(m.group(1)) for l in t for m in [re.search(r"EXPECT \w+: stamina >= 0 \(is ([\d.]+)\)", l)] if m]
    onw = [float(m.group(1)) for l in t for m in [re.search(r"Two hands: .* for ([\d.]+) cm on the weapon", l)] if m]
    apart = [float(m.group(1)) for l in t for m in [re.search(r"Two hands trail: hands ([\d.]+) cm apart", l)] if m]
    pulls = [float(m.group(1)) for l in t for m in [re.search(r"Two hands trail: .* pull (\d+) N", l)] if m]
    far = [m.group(1) for l in t for m in [re.search(r"apart \(a pole arm\): both arms' drive x([\d.]+)", l)] if m]
    w2 = [m.group(1) for l in t for m in [re.search(r"Weight: .*turn strength x([\d.]+)", l)] if m]
    tl = [m for l in t for m in [re.search(r"reaches .*?: ([\d.]+) tiers over him -> arm's drive on it x([\d.]+), its stamina x([\d.]+)", l)] if m]
    g = lambda k: exp.get(k, ("", ""))[0]
    two = "_2h" in name
    rows.append(dict(case=name, mr=g("var:Muscle_Rate"), mass=(mass[-1].group(2) if mass else ""),
        lag=g("two_hold_lag_mean") if two else g("one_gap_r_mid"),
        trail=g("two_turn_mean") if two else g("one_turn_r_mid"),
        trail_fast="" if two else g("one_turn_r_fast"),
        spin=g("two_spin_max") if two else g("held_spin_max_r"),
        held=g("two_hand") if two else g("held_r"),
        took2=exp.get("two_hand_first", ("", ""))[1] if two else "",
        jit=g("two_jitter"), jit_own=g("two_jitter_own"),
        stamina=g("stamina"), stam_min=(f"{min(stam):.0f}" if stam else ""),
        on_weapon=(f"{onw[-1]:.1f}" if onw else ""), hands_apart=(f"{sum(apart)/len(apart):.1f}" if apart else ""),
        pull_mean=(f"{sum(pulls)/len(pulls):.0f}" if pulls else ""), far=(far[-1] if far else ""),
        turn_x=(w2[-1] if w2 else ""),
        over=g("over2_deg_r") if two else g("over_deg_r"), over_max=g("over2_max_r") if two else g("over_max_r"),
        over_back=g("over2_back_r") if two else g("over_back_r"), over_n=g("over2_n_r") if two else g("over_n_r"),
        tier_s=(f"+{float(tl[-1].group(1)):.0f} d{tl[-1].group(2)} s{tl[-1].group(3)}" if tl else ""),
        tier=(tier[-1] if tier else ""), weight=(weight[-1] if weight else ""), err=";".join(gone)[:120]))
w = csv.DictWriter(sys.stdout, fieldnames=list(rows[0].keys()), delimiter="|")
w.writeheader()
for r in rows:
    w.writerow(r)
