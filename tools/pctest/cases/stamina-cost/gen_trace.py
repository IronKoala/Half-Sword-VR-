# stamina-cost trace round (Dec 13, step 2): the 4 s flurry only, every tick traced (hsvr.stamina_trace 0.001): the game's hand
# burn (R Hand Stamina Burn Rate: flat = the game's own from its hand joint; VR = what the mod wrote from its hold joint), Stamina Burn,
# Aim Swing Speed, and in flat the game's hand joint |lin| / |ang|. VR's hold-joint split is in the once-a-second "Stamina: right hand" lines.
import gen  # rebuilds the main cases too (same files)
KNIGHT = gen.KNIGHT
def case(mode, size, weapon):
    v = gen.SIZES[size]
    s = ["0.5:hsvr.wait room_ready = 1 6 0 room revealed", "0.8:hsvr.player_immortal"]
    s += ["1.0:hsvr.input_mode keyboard"] if mode == "flat" else ["0.6:hsvr.fake_head_drop 0", "0.6:hsvr.fake_look 0"]
    s += [f"1.1:hsvr.pawn_set Muscle Rate {v}", f"1.1:hsvr.passport_set Weight {v}", f"1.1:hsvr.passport_set Height {v}",
          "1.2:hsvr.player_event Set Character Height", "1.3:hsvr.pawn_call Event Gain Muscle", "1.5:hsvr.pawn_call Event Clear Sheathed Weapon Slots"]
    if mode == "vr": s += ["1.7:hsvr.arm_move 1", "2.0:hsvr.squeeze 1 1"]
    s += [f"2.2:hsvr.give_weapon passport {KNIGHT} {gen.WEAPONS[weapon]}", "3.5:hsvr.wait held_r = 1 3 0 weapon in the right hand"]
    if mode == "flat": s.append("3.6:hsvr.input Right_Guard_Axis 1 40")
    s += ["3.8:hsvr.pawn_set Temperature 0", "3.9:hsvr.burn_watch", "5.8:hsvr.pawn_set Stamina 100", "5.85:hsvr.mark", "5.9:hsvr.arm_trace 0.05",
          "5.95:hsvr.stamina_trace 0.001"]
    if mode == "vr":
        s += ["6.00:hsvr.arm_move 28 20", "10.00:hsvr.arm_move 1"]
    else:
        t, sg = 6.0, 1
        while t < 9.95:
            s.append(f"{t:.2f}:hsvr.input Left_Mouse {10 * sg} 0.25"); t += 0.3; sg = -sg
    s += gen.rec(10.0, "flurry") + ["10.05:hsvr.stamina_trace 0", "10.2:hsvr.expect held_r = 1 still holding", "10.5:quit"]
    s.sort(key=lambda l: float(l.split(":")[0]))
    name = f"trace_{mode}_{size}_{weapon}"
    open(f"steps-{name}.txt", "w").write(f"# stamina-cost trace: {mode}, {size}, {weapon}; see gen_trace.py\n" + "\n".join(s) + "\n")
    return name
cells = [("med", "mace1h"), ("med", "arming"), ("min", "arming"), ("giga", "arming")]
names = [case(m, z, w) for z, w in cells for m in ("flat", "vr")]
out = ["# stamina-cost trace (Dec 13 step 2): per-tick hand burn / joint, 4 s flurry, flat vs VR; -BaseIni his ini; 2 runs."]
for r in (1, 2): out += [f"r{r}__{n}|steps-{n}.txt|test_room_foes=0" for n in names]
open("list-trace.txt", "w").write("\n".join(out) + "\n")
print(len(names) * 2, "trace cases")
