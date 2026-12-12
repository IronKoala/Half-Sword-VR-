# Round 9 (thread 0m92i2): why VR's Aim Swing Speed falls once the bar is empty (41-65) while flat's stays 75 - the aim/swing
# rule's inputs every 0.25 s, flat vs VR, his cap power 2.
from gen_r3 import base, write
KEYS = ["burn_int", "stamina", "var:Exhaustion", "var:Aim_Swing_Speed", "var:Swing_Velocity_proxy", "game_aim_len", "game_aim_x",
        "r_down", "vr_aim_r_len", "vr_swing_p_r", "vr_swing_v_r", "vr_aim_cap", "hand_speed_r"]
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
    for k in range(0, 73):
        s += rec(t0 + 0.1 + k * 0.25, f"t={k*0.25:.2f}")
    s.append(f"{t0+19:.2f}:quit")
    return s
write("steps-r9_aim_flat.txt", swing("flat"))
write("steps-r9_aim_vr.txt", swing("vr"))
open("list-r9.txt", "w").write("""# temp-food round 9 (thread 0m92i2): aim/swing-speed rule inputs every 0.25 s, flat vs VR (his cap power 2).
r9_aim_flat_1|steps-r9_aim_flat.txt|test_room_foes=0;pose_stamina_cap_power=2
r9_aim_vr_1|steps-r9_aim_vr.txt|test_room_foes=0;pose_stamina_cap_power=2
""")
