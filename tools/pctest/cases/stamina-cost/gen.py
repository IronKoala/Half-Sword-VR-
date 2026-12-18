# stamina-cost (Dec 13, thread "Rework the stamina system with me", step 1): what the flat game and VR each charge for
# (a) holding a weapon still 10 s, (b) 5 single cuts with rests (one every 2.2 s, 11 s), (c) a 4 s nonstop flurry,
# for min / medium / giga Willies (sliders -1 / 0 / 2) with the arming sword (Knight 3) and the 1H mace (Knight 4).
# Measure: the game's own Stamina Burn summed over each phase (burn_int, hsvr.mark resets it), so regen and the immortal
# bar don't hide anything. Bar set to 100 at each phase start. Run with -BaseIni his installed ini.
KNIGHT = "/Game/Blueprints/DataAssets/Equipment/FreeMode/DA_FreeMode_Inventory_Tier_Knight.DA_FreeMode_Inventory_Tier_Knight"
SIZES = {"min": "-1", "med": "0", "giga": "2"}
WEAPONS = {"arming": "3", "mace1h": "4"}
KEYS = ["burn_int", "burn_max", "stamina", "var:Aim_Swing_Speed", "var:Muscle_Rate", "arm_trace_tip_speed", "arm_trace_hand_speed", "hold_n_r"]

def rec(t, tag):
    return [f"{t:.2f}:hsvr.expect {k} >= -1000000 (record) {tag} {k}" for k in KEYS]

def phase_start(t):
    return [f"{t:.2f}:hsvr.pawn_set Stamina 100", f"{t+0.02:.2f}:hsvr.mark", f"{t+0.04:.2f}:hsvr.arm_trace 0.05"]

def case(mode, size, weapon):
    v = SIZES[size]
    s = ["0.5:hsvr.wait room_ready = 1 6 0 room revealed", "0.8:hsvr.player_immortal"]
    s += ["1.0:hsvr.input_mode keyboard"] if mode == "flat" else ["0.6:hsvr.fake_head_drop 0", "0.6:hsvr.fake_look 0"]
    s += [f"1.1:hsvr.pawn_set Muscle Rate {v}", f"1.1:hsvr.passport_set Weight {v}", f"1.1:hsvr.passport_set Height {v}",
          "1.2:hsvr.player_event Set Character Height", "1.3:hsvr.pawn_call Event Gain Muscle",
          "1.5:hsvr.pawn_call Event Clear Sheathed Weapon Slots"]
    if mode == "vr":
        s += ["1.7:hsvr.arm_move 1", "2.0:hsvr.squeeze 1 1"]
    s += [f"2.2:hsvr.give_weapon passport {KNIGHT} {WEAPONS[weapon]}", "3.5:hsvr.wait held_r = 1 3 0 weapon in the right hand"]
    if mode == "flat":
        s.append("3.6:hsvr.input Right_Guard_Axis 1 40")  # attack held, as flat play (temp-food rounds)
    s += ["3.8:hsvr.pawn_set Temperature 0", "3.9:hsvr.burn_watch"]
    # (a) hold still 10 s
    s += phase_start(4.0) + rec(14.0, "hold")
    # (b) 5 single cuts, one every 2.2 s
    s += phase_start(14.2)
    if mode == "vr":
        s += ["14.30:hsvr.arm_move 27 250", "25.30:hsvr.arm_move 1"]
    else:
        for k in range(5):
            s.append(f"{14.3 + 2.2 * k:.2f}:hsvr.input Left_Mouse {10 if k % 2 == 0 else -10} 0.25")
    s += rec(25.3, "single")
    # rest 2 s, then (c) 4 s flurry
    s += phase_start(27.3)
    if mode == "vr":
        s += ["27.40:hsvr.arm_move 28 20", "31.40:hsvr.arm_move 1"]
    else:
        t, sg = 27.4, 1
        while t < 31.35:
            s.append(f"{t:.2f}:hsvr.input Left_Mouse {10 * sg} 0.25"); t += 0.3; sg = -sg
    s += rec(31.4, "flurry")
    s += ["31.6:hsvr.expect held_r = 1 still holding", "32.0:quit"]
    s.sort(key=lambda l: float(l.split(":")[0]))
    name = f"{mode}_{size}_{weapon}"
    open(f"steps-{name}.txt", "w").write(f"# stamina-cost: {mode}, {size} Willie (sliders {v}), {weapon}; see gen.py\n" + "\n".join(s) + "\n")
    return name

out = ["# stamina-cost (Dec 13): flat vs VR stamina burn for hold still / single cuts / flurry; run with -BaseIni his ini. 2 runs."]
names = [case(m, z, w) for m in ("flat", "vr") for z in SIZES for w in WEAPONS]
for r in (1, 2):
    out += [f"r{r}__{n}|steps-{n}.txt|test_room_foes=0" for n in names]
open("list.txt", "w").write("\n".join(out) + "\n")
print(len(names) * 2, "cases")
