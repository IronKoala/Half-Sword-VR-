# Blade-on-blade research (Matthew 2026-12-09): the same steady sideways push on a held weapon, VR hold vs flat Half Sword's
# own hold (mouse and keyboard), by Willie size and weapon, near the hand and far out. Writes steps-*.txt and list.txt.
# Read the "Script: hsvr.weapon_push: RESULT" lines of each case's log. python gen.py
KNIGHT = "/Game/Blueprints/DataAssets/Equipment/FreeMode/DA_FreeMode_Inventory_Tier_Knight.DA_FreeMode_Inventory_Tier_Knight"
SIZES = {"small": ("-1", "-1", "-1"), "med": ("0.5", "0", "0"), "big": ("2", "2", "1")}  # Muscle Rate, Weight, Height
WEAPONS = {
    "knife": ("/Game/Assets/Weapons/Blueprints/Built_Weapons/Tools/BP_Weapon_Tool_Knife_A.BP_Weapon_Tool_Knife_A_C", [5, 15]),
    "sword": (f"passport {KNIGHT} 2", [10, 40, 75]),
    "pollaxe": (f"passport {KNIGHT} 0", [10, 60, 120]),
}
FORCES = [30, 100, 300]  # N
lines = ["# blade-push: name|steps. One launch each mode (input_mode keyboard is set inside the flat cases)."]
for mode in ("vr", "flat"):
    for size, (mr, w, h) in SIZES.items():
        for wname, (give, levers) in WEAPONS.items():
            name = f"{mode}_{size}_{wname}"
            s = [f"# {name}: {mode} hold, {size} Willie (Muscle Rate {mr}, Weight {w}, Height {h}), {wname} in the right hand",
                 "0.5:hsvr.wait room_ready = 1 6 0 room revealed",
                 "0.6:hsvr.fake_head_drop 0", "0.6:hsvr.fake_look 0",
                 f"0.7:hsvr.pawn_set Muscle Rate {mr}", f"0.7:hsvr.passport_set Weight {w}", f"0.7:hsvr.passport_set Height {h}",
                 "0.8:hsvr.player_event Set Character Height", "0.9:hsvr.pawn_call Event Gain Muscle", "0.9:hsvr.player_immortal",
                 "1.0:hsvr.passive_foe"]
            if mode == "vr":
                s += ["1.1:hsvr.squeeze 0 1", "1.1:hsvr.squeeze 1 1", "1.6:hsvr.squeeze 0 0", "1.6:hsvr.squeeze 1 0",
                      "2.5:hsvr.arm_move 1", "2.6:hsvr.pawn_call Event Clear Sheathed Weapon Slots", "3.0:hsvr.squeeze 1 1",
                      f"3.5:hsvr.give_weapon {give}"]
            else:
                s += ["1.2:hsvr.input_mode keyboard", "2.6:hsvr.pawn_call Event Clear Sheathed Weapon Slots", f"3.0:hsvr.give_weapon {give}"]
            s += ["4.0:hsvr.wait held_r = 1 3 0 weapon in the right hand",
                  "6.0:hsvr.expect var:Muscle_Rate > -5 (record) his Muscle Rate",
                  "6.0:hsvr.expect var:Mass_Scale_(Set_in_BP) > 0 (record) his Mass Scale",
                  "6.0:hsvr.expect held_l >= 0 (record) left hand holds something (flat: the game's two-handed grip)"]
            t = 6.5
            for cm in levers:
                for n in FORCES:
                    s.append(f"{t:.1f}:hsvr.weapon_push me 1 {n} {cm} 1.0")
                    s.append(f"{t + 1.1:.1f}:hsvr.expect push_end_cm > -1000 (record) {n} N at {cm} cm: settled give, cm")
                    s.append(f"{t + 1.1:.1f}:hsvr.expect push_peak_deg > -1000 (record) {n} N at {cm} cm: most blade turn, deg")
                    t += 2.0
            if size == "med" and wname == "sword":
                for n in FORCES:  # the passive foe's own weapon on the game's hold, as a cross-check of the flat player
                    s.append(f"{t:.1f}:hsvr.weapon_push foe 1 {n} 40 1.0")
                    t += 2.0
            s.append(f"{t:.1f}:hsvr.expect held_r = 1 still held after the pushes")
            open(f"steps-{name}.txt", "w").write("\n".join(s) + "\n")
            lines.append(f"{name}|steps-{name}.txt")
open("list.txt", "w").write("\n".join(lines) + "\n")
