# Round 6 (thread 0m92i2): the game's Stamina Burn summed per tick (hsvr.burn_watch -> burn_int), flat vs VR swings,
# against the nutrient / body liquid / heat costs. Needs the dll with burn_watch.
from gen_r3 import base, write
KEYS = ["burn_int", "burn_max", "stamina", "var:Nutrients_Due", "var:Body_Liquid", "var:Temperature", "var:Aim_Swing_Speed", "var:Rest_Rate"]
def rec(t, tag):
    return [f"{t:.2f}:hsvr.expect {k} >= -1000000 (record) {tag} {k}" for k in KEYS]
def swing(mode):
    s = base(mode) + ["4.00:hsvr.pawn_set Temperature 0", "4.00:hsvr.pawn_set Stamina 100", "4.05:hsvr.burn_watch"]
    t0 = 4.0
    if mode == "vr":
        s += [f"{t0+0.3:.2f}:hsvr.arm_move 21 20", f"{t0+16:.2f}:hsvr.arm_move 1"]
    else:
        t, sg = t0 + 0.3, 1
        while t < t0 + 16:
            s.append(f"{t:.2f}:hsvr.input Left_Mouse {8*sg} 0.3"); t += 0.3; sg = -sg
    for k in range(0, 25):
        s += rec(t0 + 0.1 + k, f"t={k}")
    s.append(f"{t0+25:.2f}:quit")
    return s
write("steps-r6_swing_flat.txt", swing("flat"))
write("steps-r6_swing_vr.txt", swing("vr"))
open("list-r6.txt", "w").write("""# temp-food round 6 (thread 0m92i2): Stamina Burn summed per tick vs nutrient/liquid/heat costs, flat vs VR (rest twist on).
r6_swing_flat_1|steps-r6_swing_flat.txt|test_room_foes=0
r6_swing_vr_1|steps-r6_swing_vr.txt|test_room_foes=0
r6_swing_flat_2|steps-r6_swing_flat.txt|test_room_foes=0
r6_swing_vr_2|steps-r6_swing_vr.txt|test_room_foes=0
r6_swing_flat_3|steps-r6_swing_flat.txt|test_room_foes=0
r6_swing_vr_3|steps-r6_swing_vr.txt|test_room_foes=0
""")
