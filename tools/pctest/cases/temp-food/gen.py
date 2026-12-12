# Generates the temperature/nutrient flat-vs-VR cases (thread 0m92i2). python gen.py
VARS = ["Temperature", "Wetness", "Shivers", "Stamina", "Stamina_Burn", "Rest_Rate", "Nutrients_Due", "Body_Liquid",
        "In_Light_Meter_(Pre_Armor)", "Heat_Retention_Overall", "Fat_Rate", "Energy_Spent", "Health", "Muscle_Rate", "Aim_Swing_Speed", "Dodge_Rate", "Get_Up_Rate", "Dehydration"]
import sys
HARD = 8
KNIGHT = "/Game/Blueprints/DataAssets/Equipment/FreeMode/DA_FreeMode_Inventory_Tier_Knight.DA_FreeMode_Inventory_Tier_Knight"

def head(mode, title):
    s = [f"# temp-food {title}, {mode.upper()}: the game's own temperature/nutrient tick, nothing forced after the start.",
         "0.5:hsvr.wait room_ready = 1 6 0 room revealed", "0.8:hsvr.player_immortal"]
    s.append("1.0:hsvr.input_mode keyboard" if mode == "flat" else "0.9:hsvr.fake_look 0")
    return s

def sample(t, tag):
    return [f"{t:.2f}:hsvr.expect var:{v} >= -1000000 (record) {tag} {v}" for v in VARS]

def case(mode, kind):
    s = head(mode, kind)
    t0 = 3.0
    if kind == "swing":
        s.append(f"2.0:hsvr.give_weapon passport {KNIGHT} 3")
        if mode == "vr":
            s += ["2.5:hsvr.squeeze 1 1", "3.0:hsvr.wait held_r = 1 3 0 sword in the right hand", "3.5:hsvr.arm_move 1"]
        else:
            s += ["3.0:hsvr.wait held_r = 1 3 0 sword in the right hand", "3.5:hsvr.input Right_Guard_Axis 1 40"]
        t0 = 4.0
    sets = {"cold": [("Wetness", 1), ("Temperature", 0)],
            "hot": [("Temperature", 6), ("Stamina", 30)],
            "starve": [("Nutrients Due", 0), ("Body Liquid", 0.3), ("Stamina", 40)],
            "swing": [("Temperature", 0), ("Stamina", 100)]}[kind]
    for n, v in sets:
        s.append(f"{t0:.2f}:hsvr.pawn_set {n} {v}")
    s += sample(t0 + 0.1, "t=0")
    dur = 36
    if kind == "swing":
        if mode == "vr":
            s.append(f"{t0 + 0.3:.2f}:hsvr.arm_move 21 {HARD}")
            s.append(f"{t0 + 24:.2f}:hsvr.arm_move 1")
        else:
            t, sign = t0 + 0.3, 1
            while t < t0 + 24:
                s.append(f"{t:.2f}:hsvr.input Left_Mouse {8 * sign} 0.3")
                t += 0.3
                sign = -sign
    for k in range(3, dur + 1, 3):
        s += sample(t0 + k, f"t={k}")
    s.append(f"{t0 + dur + 0.5:.2f}:quit")
    s.sort(key=lambda l: float(l.split(":")[0]) if not l.startswith("#") else -1)
    return s

lines = ["# temp-food (thread 0m92i2): temperature/nutrient tick flat vs VR, idle and swinging. No foes."]
for kind in ["cold", "hot", "starve", "swing"]:
    for mode in ["flat", "vr"]:
        open(f"steps-{kind}_{mode}.txt", "w").write("\n".join(case(mode, kind)) + "\n")
HARD = 20  # stamina-aim's hard cuts (hand peak ~11 m/s), closer to the flat Left_Mouse 8 set
open("steps-swing_vr_hard.txt", "w").write("\n".join(case("vr", "swing")) + "\n")
for r in (1, 2):
    for kind in ["cold", "hot", "starve", "swing"]:
        for mode in ["flat", "vr"]:
            lines.append(f"{kind}_{mode}_r{r}|steps-{kind}_{mode}.txt|test_room_foes=0")
open("list.txt", "w").write("\n".join(lines) + "\n")
