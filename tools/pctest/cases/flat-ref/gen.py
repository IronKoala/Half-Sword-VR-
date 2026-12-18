# Flat reference (dec14-flat-ref): the FLAT game (VR off, keyboard/mouse rig with the held-input fix, pghcej 8a6e8e2c) on the
# weight ladder's own Willies (min -1 / med 0.5 / giga 2, MR = Weight = Height) and weapons (weight-ladder/gen.py W), 3 runs.
# Per case:
#   guard  : 5 s idle (no input, mouse still), then 5 s with attack held and the mouse still; hsvr.arm_trace 0.05 logs
#            "ArmTrace aim:" = the weapon's long axis vs where it would point were the hand on its animated target, and for a
#            two-handed hold how far the off-hand grip is from weapon_lSocket (the game attaches the left hand at <= 10).
#   swings : 12 side cuts then 12 overheads, mouse at the clamp for 0.25 s each way, attack held (round 6's rig):
#            "Whoosh: swing" peaks for the tip-speed column (p90 x1.3, same as VR) and arm_trace_tip_speed.
# The flat game picks one or two hands itself (R Two Handed Grip): the trace logs which.
#   py gen.py -> list.txt
import os
here = os.path.dirname(os.path.abspath(__file__))
KN = "passport /Game/Blueprints/DataAssets/Equipment/FreeMode/DA_FreeMode_Inventory_Tier_Knight.DA_FreeMode_Inventory_Tier_Knight "
W = {"knife": "/Game/Assets/Weapons/Blueprints/Built_Weapons/Tools/BP_Weapon_Tool_Knife_A.BP_Weapon_Tool_Knife_A_C",
     "arming": KN + "3", "axe1h": "/Game/Assets/Weapons/Blueprints/Built_Weapons/Reforged/ModularWeaponBP_Axe.ModularWeaponBP_Axe_C",
     "mace1h": KN + "4", "bastard": KN + "2", "axe2h": KN + "5",
     "mace2h": "/Game/Assets/Weapons/Blueprints/Built_Weapons/Tools/BP_Weapon_Tool_Maul.BP_Weapon_Tool_Maul_C", "pollaxe": KN + "0"}
SIZES = {"min": "-1.0", "med": "0.5", "giga": "2.0"}
def steps(size, weapon):
    v = SIZES[size]
    L = [f"# flat reference {size}_{weapon}: {size} Willie (MR/Weight/Height {v}), {weapon}; guard 5 s idle + 5 s attack held still, then 12 side + 12 overhead cuts",
         "0.5:hsvr.wait room_ready = 1 6 0 room revealed", "0.8:hsvr.player_immortal", "0.9:hsvr.input_mode keyboard",
         f"1.0:hsvr.pawn_set Muscle Rate {v}", f"1.0:hsvr.passport_set Weight {v}", f"1.0:hsvr.passport_set Height {v}",
         "1.1:hsvr.player_event Set Character Height", "1.2:hsvr.pawn_call Event Gain Muscle",
         "1.5:hsvr.pawn_call Event Clear Sheathed Weapon Slots", "2.0:hsvr.give_weapon " + W[weapon],
         "3.0:hsvr.wait held_r = 1 3 0 weapon in the right hand", "3.5:hsvr.weapon_dump 1",
         "4.0:hsvr.expect input_kbm = 1 on mouse and keyboard", "4.1:hsvr.expect var:Muscle_Rate > -5 (record) Muscle Rate",
         "4.2:hsvr.expect var:R_Weapon_Length_Default > -1 (record) weapon length",
         "5.0:hsvr.pawn_set Stamina 100",
         "5.5:hsvr.arm_trace 0.05",          # guard idle 5.5-10.5
         "10.5:hsvr.arm_trace 0",
         "10.6:hsvr.input Right_Guard_Axis 1 21",
         "11.0:hsvr.arm_trace 0.05",         # attack held, mouse still 11.0-16.0
         "16.0:hsvr.arm_trace 0",
         "16.1:hsvr.pawn_set Stamina 100", "16.2:hsvr.mark", "16.25:hsvr.arm_trace 0.05"]
    t = 16.4
    for axis, n in (("Left_Mouse", 12), ("Down_Mouse", 12)):
        for i in range(n):
            L.append(f"{t:.2f}:hsvr.input {axis} {10 if i % 2 == 0 else -10} 0.25"); t += 0.3
        L.append(f"{t:.2f}:hsvr.expect arm_trace_tip_speed >= 0 (record) {axis} set: top speed, weapon's fastest end vs his capsule, cm/s")
        L.append(f"{t:.2f}:hsvr.expect stamina >= 0 (record) bar after the {axis} set")
        t += 0.4
        if axis == "Left_Mouse": L.append(f"{t - 0.1:.2f}:hsvr.pawn_set Stamina 100")
    L += [f"{t:.2f}:hsvr.arm_trace 0", f"{t + 0.5:.2f}:quit"]
    return L
out = ["# dec14-flat-ref: flat game on the ladder's Willies and weapons, 3 runs; -BaseIni his ini; dll with the held-input fix"]
for r in (1, 2, 3):
    for s in SIZES:
        for w in W:
            name = f"{s}_{w}"
            open(os.path.join(here, f"steps-{name}.txt"), "w", newline="\n").write("\n".join(steps(s, w)) + "\n")
            out.append(f"flat{r}__{name}|steps-{name}.txt|test_room_foes=0")
open(os.path.join(here, "list.txt"), "w", newline="\n").write("\n".join(out) + "\n")
print(len(out) - 1)
