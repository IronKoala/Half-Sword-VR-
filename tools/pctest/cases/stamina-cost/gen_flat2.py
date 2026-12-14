# stamina-cost flat round 2 (Dec 13): the flat game again, now that a held test input (the left mouse button, "Right Guard Axis")
# also wins the engine's own call of its event (dll test_input_axis_pre): before, every tick counted as a double-click thrust.
# Three mouse patterns, 4 s each, every tick traced (Lawnmower Rate, R Down, R_Thrusting, Times Pressed R now in the trace):
#   waggle = +-10 every 0.3 s (the old flurry: small fast strokes near the aim centre, the game's "lawnmower")
#   sweep  = one full side-to-side cut every 0.6 s (+-10 for 0.25 s, then 0.35 s still at the side)
#   single = 2 cuts 2.2 s apart (the old single-cut phase, shortened)
import gen
KNIGHT = gen.KNIGHT
def case(size, weapon, pattern):
    v = gen.SIZES[size]
    s = ["0.5:hsvr.wait room_ready = 1 6 0 room revealed", "0.8:hsvr.player_immortal", "1.0:hsvr.input_mode keyboard",
         f"1.1:hsvr.pawn_set Muscle Rate {v}", f"1.1:hsvr.passport_set Weight {v}", f"1.1:hsvr.passport_set Height {v}",
         "1.2:hsvr.player_event Set Character Height", "1.3:hsvr.pawn_call Event Gain Muscle", "1.5:hsvr.pawn_call Event Clear Sheathed Weapon Slots",
         f"2.2:hsvr.give_weapon passport {KNIGHT} {gen.WEAPONS[weapon]}", "3.5:hsvr.wait held_r = 1 3 0 weapon in the right hand",
         "3.6:hsvr.input Right_Guard_Axis 1 40", "3.8:hsvr.pawn_set Temperature 0", "3.9:hsvr.burn_watch",
         "5.8:hsvr.pawn_set Stamina 100", "5.85:hsvr.mark", "5.9:hsvr.arm_trace 0.05", "5.95:hsvr.stamina_trace 0.001"]
    t, sg = 6.0, 1
    step = {"waggle": 0.3, "sweep": 0.6, "single": 2.2}[pattern]
    while t < 9.95:
        s.append(f"{t:.2f}:hsvr.input Left_Mouse {10 * sg} 0.25"); t += step; sg = -sg
    s += gen.rec(10.0, pattern) + ["10.05:hsvr.stamina_trace 0", "10.2:hsvr.expect held_r = 1 still holding", "10.5:quit"]
    s.sort(key=lambda l: float(l.split(":")[0]))
    name = f"flat2_{size}_{weapon}_{pattern}"
    open(f"steps-{name}.txt", "w").write(f"# stamina-cost flat round 2: {size}, {weapon}, {pattern}; see gen_flat2.py\n" + "\n".join(s) + "\n")
    return name
cells = [("med", "mace1h"), ("med", "arming"), ("min", "arming"), ("giga", "arming")]
names = [case(z, w, p) for z, w in cells for p in ("waggle", "sweep", "single")]
out = ["# stamina-cost flat round 2 (Dec 13): flat burn with the held-LMB fix; 3 mouse patterns; -BaseIni his ini; 2 runs."]
for r in (1, 2): out += [f"r{r}__{n}|steps-{n}.txt|test_room_foes=0" for n in names]
open("list-flat2.txt", "w").write("\n".join(out) + "\n")
print(len(names) * 2, "flat2 cases")
