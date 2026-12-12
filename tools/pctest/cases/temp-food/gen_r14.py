# Round 14 (thread 0m92i2): VR cut centred on his chest (arm_move 28) vs flat, burn + swing feed inputs every 0.5 s, his cap power 2.
from gen_r3 import base, write
KEYS = ["burn_int", "stamina", "var:Exhaustion", "var:Aim_Swing_Speed", "var:Nutrients_Due", "var:Body_Liquid", "var:Temperature",
        "vr_aim_r_len", "vr_swing_p_r", "vr_aim_cap", "cap_slow_r"]
def rec(t, tag):
    return [f"{t:.2f}:hsvr.expect {k} >= -1000000 (record) {tag} {k}" for k in KEYS]
def swing(mode):
    s = base(mode) + ["4.00:hsvr.pawn_set Temperature 0", "4.00:hsvr.pawn_set Stamina 100", "4.05:hsvr.burn_watch"]
    t0 = 4.0
    if mode == "vr":
        s += [f"{t0+0.3:.2f}:hsvr.arm_move 28 20", f"{t0+16:.2f}:hsvr.arm_move 1"]
    else:
        t, sg = t0 + 0.3, 1
        while t < t0 + 16:
            s.append(f"{t:.2f}:hsvr.input Left_Mouse {8*sg} 0.3"); t += 0.3; sg = -sg
    for k in range(0, 49):
        s += rec(t0 + 0.1 + k * 0.5, f"t={k*0.5:.1f}")
    s.append(f"{t0+25:.2f}:quit")
    return s
write("steps-r14_flat.txt", swing("flat"))
write("steps-r14_vr28.txt", swing("vr"))
open("list-r14.txt", "w").write("""# temp-food round 14 (thread 0m92i2): chest-centred VR cut (arm_move 28) vs flat, his cap power 2.
r14_flat_1|steps-r14_flat.txt|test_room_foes=0;pose_stamina_cap_power=2
r14_vr28_1|steps-r14_vr28.txt|test_room_foes=0;pose_stamina_cap_power=2
r14_flat_2|steps-r14_flat.txt|test_room_foes=0;pose_stamina_cap_power=2
r14_vr28_2|steps-r14_vr28.txt|test_room_foes=0;pose_stamina_cap_power=2
""")
