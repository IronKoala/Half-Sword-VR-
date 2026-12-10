# Round 6 generator: flat top speed per size x weapon x stamina (fresh / half), from steps-min_arming_fresh.txt.
import re
K = "passport /Game/Blueprints/DataAssets/Equipment/FreeMode/DA_FreeMode_Inventory_Tier_Knight.DA_FreeMode_Inventory_Tier_Knight"
W = {"knife": "/Game/Assets/Weapons/Blueprints/Built_Weapons/Tools/BP_Weapon_Tool_Knife_A.BP_Weapon_Tool_Knife_A_C",
     "arming": K + " 3", "mace1h": K + " 4",
     "axe1h": "/Game/Assets/Weapons/Blueprints/Built_Weapons/Reforged/ModularWeaponBP_Axe.ModularWeaponBP_Axe_C",
     "axe2h": K + " 5", "pollaxe": K + " 0"}
S = {"min": "-1", "med": "0", "max": "2"}
T = open("steps-min_arming_fresh.txt").read().splitlines()
out = ["# Round 6 (2026-12-10): flat top speed, 3 sizes x knife/arming/1H mace/1H axe/2H axe/pollaxe (2H hammer = the 2H mace stand-in) x fresh/half stamina, 3 runs"]
for size, v in S.items():
    for w, g in W.items():
        for st in ("fresh", "half"):
            L = []
            for l in T:
                if l.startswith("#"):
                    l = l.replace("min Willie (sliders -> -1)", f"{size} Willie (sliders -> {v})").replace("arming, stamina 100", f"{w}, stamina {'100' if st == 'fresh' else 'held at 50'}")
                l = re.sub(r"(Muscle Rate|Weight|Height) -1$", lambda m: f"{m.group(1)} {v}", l)
                if "give_weapon" in l: l = "2.0:hsvr.give_weapon " + g
                L.append(l)
                if l.startswith("5.1:hsvr.mark"): L.append("5.15:hsvr.arm_trace 0.05")
                if l.startswith("9.50:hsvr.input Down_Mouse"): L.insert(len(L) - 1, "9.40:hsvr.arm_trace 0.05")
                m2 = re.match(r"([\d.]+):hsvr\.expect var:Aim_Swing_Speed .* end of the (\w+) set", l)
                if m2:
                    for k, what in (("arm_trace_hand_speed", "right hand vs his capsule"), ("arm_trace_tip_speed", "weapon's fastest end vs his capsule"), ("arm_trace_tip_world", "weapon's fastest end, world")):
                        L.append(f"{m2.group(1)}:hsvr.expect {k} >= 0 (record) {m2.group(2)} set: top speed, {what}, cm/s")
                    L.append(f"{m2.group(1)}:hsvr.expect var:R_Weapon_Length_Default > -1 (record) weapon length used for the tip")
                if st == "half":
                    m = re.match(r"([\d.]+):hsvr\.input (Left|Down)_Mouse", l)
                    if m: L.append(f"{float(m.group(1)) + 0.15:.2f}:hsvr.pawn_set Stamina 50")
                    if l.startswith("5.0:hsvr.input Right_Guard_Axis"): L.insert(len(L) - 1, "4.9:hsvr.pawn_set Stamina 50")
            name = f"{size}_{w}_{st}"
            open(f"steps-{name}.txt", "w").write("\n".join(L) + "\n")
            for r in (1, 2, 3): out.append(f"{name}_r{r}|steps-{name}.txt|test_room_foes=0")
open("list-r6.txt", "w").write("\n".join(out) + "\n")
print(len(out) - 1)
