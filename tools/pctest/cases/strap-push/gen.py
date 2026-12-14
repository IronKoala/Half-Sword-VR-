# Strapped light pavise under a steady push (Dec 13 evening marker 4: "light pavise hovering, doesn't keep up"): flat Half Sword's
# own strapped shield (input_mode keyboard: the game's forearm grip, the shield its Weapon L) against the VR mount, free (sm =
# locked drive) and as touching a foe (smc = pose_contact_flat), by Willie size, near and far out on the shield.
# Read each case's "Script: hsvr.weapon_push: RESULT" lines and the "Pavise:" drive lines. python gen.py
PAVISE = "/Game/Assets/Weapons/Blueprints/Built_Weapons/Shield_Pavise_Light.Shield_Pavise_Light_C"
SIZES = {"small": ("-1", "-1", "-1"), "med": ("0.5", "0", "0"), "big": ("2", "2", "1")}  # Muscle Rate, Weight, Height
LEVERS = [10, 30]
FORCES = [30, 100, 300]  # N
lines = ["# strap-push: name|steps. flat_* set input_mode keyboard inside."]
for mode, who in (("flat", "me"), ("vr", "sm"), ("vrc", "smc")):
    for size, (mr, w, h) in SIZES.items():
        name = f"{mode}_{size}"
        s = [f"# {name}: {mode} strapped light pavise on the left forearm, {size} Willie (Muscle Rate {mr}, Weight {w}, Height {h}), push '{who}'",
             "0.5:hsvr.wait room_ready = 1 6 0 room revealed",
             "0.6:hsvr.fake_head_drop 0", "0.6:hsvr.fake_look 0",
             f"0.7:hsvr.pawn_set Muscle Rate {mr}", f"0.7:hsvr.passport_set Weight {w}", f"0.7:hsvr.passport_set Height {h}",
             "0.8:hsvr.player_event Set Character Height", "0.9:hsvr.pawn_call Event Gain Muscle", "0.9:hsvr.player_immortal",
             "1.0:hsvr.passive_foe"]
        if mode == "flat":
            s += ["1.2:hsvr.input_mode keyboard", "2.6:hsvr.pawn_call Event Clear Sheathed Weapon Slots",
                  f"3.0:hsvr.give_weapon loadout left {PAVISE}",
                  "4.0:hsvr.wait held_l = 1 3 0 the pavise is his Weapon L (the game's own forearm grip)",
                  "4.5:hsvr.expect var:L_GripType_Current >= 0 (record) the game's grip type on it (6/7 = forearm)"]
        else:
            s += ["1.1:hsvr.squeeze 0 1", "1.1:hsvr.squeeze 1 1", "1.6:hsvr.squeeze 0 0", "1.6:hsvr.squeeze 1 0",
                  "2.5:hsvr.arm_move 1", "2.6:hsvr.clear_belt",
                  f"3.0:hsvr.give_weapon loadout left {PAVISE}",
                  "4.0:hsvr.wait mount_off_l >= 0 3 0 strapped on the left forearm (the mod's mount)"]
        s += ["6.0:hsvr.expect var:Muscle_Rate > -5 (record) his Muscle Rate",
              "6.0:hsvr.expect var:Mass_Scale_(Set_in_BP) > 0 (record) his Mass Scale"]
        if mode != "flat":
            s.append("6.0:hsvr.expect mount_off_l >= 0 (record) at rest: cm off its place on the drawn forearm")
        t = 6.5
        for cm in LEVERS:
            for n in FORCES:
                s.append(f"{t:.1f}:hsvr.weapon_push {who} 0 {n} {cm} 1.5")
                if mode != "flat":
                    s.append(f"{t + 1.2:.1f}:hsvr.expect mount_off_l >= 0 (record) {n} N at {cm} cm: cm off its place on the drawn forearm")
                s.append(f"{t + 1.6:.1f}:hsvr.expect push_end_cm > -1000 (record) {n} N at {cm} cm: settled give, cm")
                s.append(f"{t + 1.6:.1f}:hsvr.expect push_peak_deg > -1000 (record) {n} N at {cm} cm: most turn, deg")
                t += 2.5
        # A slow lean (a slumped Willie on the shield): 100 N at 30 cm for 4 s.
        s.append(f"{t:.1f}:hsvr.weapon_push {who} 0 100 30 4.0")
        if mode != "flat":
            s.append(f"{t + 3.5:.1f}:hsvr.expect mount_off_l >= 0 (record) 4 s lean: cm off its place on the drawn forearm")
        s.append(f"{t + 4.1:.1f}:hsvr.expect push_end_cm > -1000 (record) 4 s lean 100 N at 30 cm: settled give, cm")
        s.append(f"{t + 4.1:.1f}:hsvr.expect push_peak_deg > -1000 (record) 4 s lean: most turn, deg")
        t += 5.0
        s.append(f"{t:.1f}:quit")
        open(f"steps-{name}.txt", "w").write("\n".join(s) + "\n")
        lines.append(f"{name}|steps-{name}.txt")
lines += ["# Strapped shield aim and look (steps-drawn_l.txt is hand-written): drive on this frame's skeleton (pose_mount_on_skeleton) and",
          "# visible forearm drawn on the shield (pose_mount_drawn_on_shield), each on/off, in his frame order.",
          "drawn_l|steps-drawn_l.txt|pose_post_physics=0;pose_visible_post_physics=1;pose_mount_on_skeleton=1;pose_mount_drawn_on_shield=1",
          "drawn_l_skel|steps-drawn_l.txt|pose_post_physics=0;pose_visible_post_physics=1;pose_mount_on_skeleton=1;pose_mount_drawn_on_shield=0",
          "drawn_l_noskel|steps-drawn_l.txt|pose_post_physics=0;pose_visible_post_physics=1;pose_mount_on_skeleton=0;pose_mount_drawn_on_shield=1",
          "drawn_l_old|steps-drawn_l.txt|pose_post_physics=0;pose_visible_post_physics=1;pose_mount_on_skeleton=0;pose_mount_drawn_on_shield=0"]
open("list.txt", "w").write("\n".join(lines) + "\n")
