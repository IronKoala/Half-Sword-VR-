# Round 3 (thread 0m92i2): dense samples (every 0.25 s) of the burn chain during swings, flat vs VR hard cuts,
# and the Rest Rate inputs while just holding a sword (flat with and without the RMB guard, VR guard).
KNIGHT = "/Game/Blueprints/DataAssets/Equipment/FreeMode/DA_FreeMode_Inventory_Tier_Knight.DA_FreeMode_Inventory_Tier_Knight"
DENSE = ["Stamina", "Stamina_Burn", "Stamina_Burn_Swing_R", "R_Hand_Stamina_Burn_Rate", "Temperature", "Nutrients_Due", "Body_Liquid",
         "Fat_Rate", "Aim_Swing_Speed", "Exhaustion", "Rest_Rate"]
REST = ["Rest_Rate", "Rest", "Upper_Body_Tonus", "Arm_R_Tonus", "Arm_L_Tonus", "Leg_R_Tonus", "Leg_L_Tonus", "SMH_Energy", "Stamina",
        "Aim_Swing_Speed", "Dodge_Rate", "Pain", "Temperature", "In_Light_Meter_(Pre_Armor)", "Nutrients_Due", "Drunk", "Asleep",
        "Arm_R_Dislocation_State", "Neck_Dislocation_State", "Back_Dislocation_State", "Muscles_Growth_Rate", "Health"]

def rec(t, tag, names):
    return [f"{t:.2f}:hsvr.expect var:{v} >= -1000000 (record) {tag} {v}" for v in names]

def base(mode, guard=True):
    s = ["0.5:hsvr.wait room_ready = 1 6 0 room revealed", "0.8:hsvr.player_immortal",
         "1.0:hsvr.input_mode keyboard" if mode == "flat" else "0.9:hsvr.fake_look 0",
         f"2.0:hsvr.give_weapon passport {KNIGHT} 3"]
    if mode == "vr":
        s += ["2.5:hsvr.squeeze 1 1", "3.0:hsvr.wait held_r = 1 3 0 sword in the right hand", "3.5:hsvr.arm_move 1"]
    else:
        s += ["3.0:hsvr.wait held_r = 1 3 0 sword in the right hand"]
        if guard: s.append("3.5:hsvr.input Right_Guard_Axis 1 40")
    return s

def swing(mode):
    s = base(mode) + ["4.00:hsvr.pawn_set Temperature 0", "4.00:hsvr.pawn_set Stamina 100"]
    t0 = 4.0
    if mode == "vr":
        s += [f"{t0+0.3:.2f}:hsvr.arm_move 21 20", f"{t0+16:.2f}:hsvr.arm_move 1"]
    else:
        t, sg = t0 + 0.3, 1
        while t < t0 + 16:
            s.append(f"{t:.2f}:hsvr.input Left_Mouse {8*sg} 0.3"); t += 0.3; sg = -sg
    k = 0.0
    while k <= 24.0:
        s += rec(t0 + 0.1 + k, f"t={k:.2f}", DENSE); k += 0.25
    s.append(f"{t0+25:.2f}:quit")
    return s

def hold(mode, guard):
    s = base(mode, guard)
    for k in range(0, 31, 3):
        s += rec(4.0 + k, f"t={k}", REST)
    s.append("35.5:quit")
    return s

def write(name, lines):
    lines.sort(key=lambda l: float(l.split(":")[0]))
    open(name, "w").write("\n".join(lines) + "\n")

if __name__ == "__main__":
  write("steps-r3_swing_flat.txt", swing("flat"))
  write("steps-r3_swing_vr.txt", swing("vr"))
  write("steps-r3_hold_flat_guard.txt", hold("flat", True))
  write("steps-r3_hold_flat_noguard.txt", hold("flat", False))
  write("steps-r3_hold_vr.txt", hold("vr", True))
  open("list-r3.txt", "w").write("""# temp-food round 3 (thread 0m92i2): dense burn-chain samples during swings; Rest Rate inputs while holding a sword.
  r3_swing_flat_1|steps-r3_swing_flat.txt|test_room_foes=0
  r3_swing_vr_1|steps-r3_swing_vr.txt|test_room_foes=0
  r3_swing_flat_2|steps-r3_swing_flat.txt|test_room_foes=0
  r3_swing_vr_2|steps-r3_swing_vr.txt|test_room_foes=0
  r3_hold_flat_guard|steps-r3_hold_flat_guard.txt|test_room_foes=0
  r3_hold_flat_noguard|steps-r3_hold_flat_noguard.txt|test_room_foes=0
  r3_hold_vr|steps-r3_hold_vr.txt|test_room_foes=0
  """)
