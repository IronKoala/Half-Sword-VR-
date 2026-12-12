# Round 4 (thread 0m92i2): the Rest Rate twist rule during swings, flat vs VR. Needs a dll with the rest_twist expect keys.
from gen_r3 import base, write
KEYS = ["var:Rest_Rate", "rest_twist", "pelvis_yaw", "control_yaw", "look_yaw", "var:SMH_Energy", "var:Aim_Swing_Speed", "stamina"]
def rec(t, tag):
    return [f"{t:.2f}:hsvr.expect {k} >= -1000000 (record) {tag} {k}" for k in KEYS]
def swing(mode):
    s = base(mode) + ["4.00:hsvr.pawn_set Stamina 100"]
    t0 = 4.0
    if mode == "vr":
        s += [f"{t0+1.0:.2f}:hsvr.arm_move 21 20", f"{t0+9:.2f}:hsvr.arm_move 1"]
    else:
        t, sg = t0 + 1.0, 1
        while t < t0 + 9:
            s.append(f"{t:.2f}:hsvr.input Left_Mouse {8*sg} 0.3"); t += 0.3; sg = -sg
    k = 0.0
    while k <= 12.0:
        s += rec(t0 + k, f"t={k:.1f}"); k += 0.1 if k < 4.0 else 0.5
    s.append(f"{t0+13:.2f}:quit")
    return s
write("steps-r4_swing_flat.txt", swing("flat"))
write("steps-r4_swing_vr.txt", swing("vr"))
open("list-r4.txt", "w").write("""# temp-food round 4 (thread 0m92i2): Rest Rate's pelvis-vs-control twist rule during swings.
r4_swing_flat_1|steps-r4_swing_flat.txt|test_room_foes=0
r4_swing_vr_1|steps-r4_swing_vr.txt|test_room_foes=0
r4_swing_flat_2|steps-r4_swing_flat.txt|test_room_foes=0
r4_swing_vr_2|steps-r4_swing_vr.txt|test_room_foes=0
""")
