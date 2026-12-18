# Weapon weight ladder (thread "Stabilize weapon weight tuning", 2026-12-13): every cell of Matthew's weight spec
# (weapon-weight-spec: min / medium / giga Willie x weapon class x one or two hands) measured the same way every time,
# so a change to the hold or to a weight value shows what it did to EVERY cell, not only the one it was made for.
#
# No ini values in the cases: run with run-parallel.ps1 / run-suite.ps1 -BaseIni <his installed HalfSwordVR.ini>, so the
# ladder measures the hold he plays (test copies' own inis drift). A variant (VARIANT="k=v;k=v") is the only difference.
#
#   py gen.py                          -> list-base.txt (3 runs)
#   VARIANT="pose_kind_mace1h_trail_med=0.8" TAG=m8 py gen.py   -> list-m8.txt
#   REPO=C:\HalfSword\VR\dev\hsvr-cg7trt sets where the swing tracks are read from on the PC (default below).
# From Git Bash run with MSYS_NO_PATHCONV=1.
import os
here = os.path.dirname(os.path.abspath(__file__))
cases = os.path.dirname(here)
REPO = os.environ.get("REPO", r"C:\HalfSword\VR\dev\hsvr-cg7trt")
KN = "passport /Game/Blueprints/DataAssets/Equipment/FreeMode/DA_FreeMode_Inventory_Tier_Knight.DA_FreeMode_Inventory_Tier_Knight "
W = {  # stand-ins confirmed by held mass in the Dec 10 stop-weight round
    "knife": "/Game/Assets/Weapons/Blueprints/Built_Weapons/Tools/BP_Weapon_Tool_Knife_A.BP_Weapon_Tool_Knife_A_C",
    "arming": KN + "3",    # 1.56 kg, sword 1H
    "axe1h": "/Game/Assets/Weapons/Blueprints/Built_Weapons/Reforged/ModularWeaponBP_Axe.ModularWeaponBP_Axe_C",  # 1.28 kg
    "mace1h": KN + "4",    # 1.68 kg
    "bastard": KN + "2",   # 1.87 kg, sword 2H (hand-and-a-half / longsword)
    "axe2h": KN + "5",     # 3.31 kg
    "mace2h": "/Game/Assets/Weapons/Blueprints/Built_Weapons/Tools/BP_Weapon_Tool_Maul.BP_Weapon_Tool_Maul_C",  # 2.26 kg
    "pollaxe": KN + "0",   # polearm
}
SIZES = {"min": "-1.0", "med": "0.5", "giga": "2.0"}
# (weapon, hands) per size; the spec's classes. Pollaxe one-handed only where the spec speaks of it (medium, giga).
ONE = ["knife", "arming", "axe1h", "mace1h", "bastard", "axe2h", "mace2h"]
TWO = ["bastard", "axe2h", "mace2h", "pollaxe"]
CELLS = [(s, w, 1) for s in SIZES for w in ONE] + [("med", "pollaxe", 1), ("giga", "pollaxe", 1)] + [(s, w, 2) for s in SIZES for w in TWO]
t1 = open(os.path.join(cases, "damp-sweep", "steps-med_arming_1h.txt"), encoding="utf-8").read().splitlines()
t2 = open(os.path.join(cases, "weight", "steps-med_ls2h.txt"), encoding="utf-8").read().splitlines()
# ONLINE=1: the left hand reaches for the weapon where it actually hangs (hsvr.arm_move 7 <cm> 1, from the held weapon's grip
# point and axis), as a player reaches for the handle he sees. Without it the left hand goes to the line through the right
# controller, so a heavy weapon lagging the right hand by 10 cm (min Willie, 2H axe, Dec 18) reads as a missed grab.
online = os.environ.get("ONLINE", "") == "1"
def steps(size, weapon, hands):
    v = SIZES[size]
    out = []
    for l in (t1 if hands == 1 else t2):
        if l.startswith("#"):
            if out:  # keep only one header line
                continue
            l = f"# ladder {size}_{weapon}_{hands}h: {size} Willie (MR/Weight/Height {v}), {weapon}, {hands} hand(s)"
        elif "pawn_set Muscle Rate" in l: l = f"0.7:hsvr.pawn_set Muscle Rate {v}"
        elif "passport_set Weight" in l: l = f"0.7:hsvr.passport_set Weight {v}"
        elif "passport_set Height" in l: l = f"0.7:hsvr.passport_set Height {v}"
        elif "give_weapon" in l: l = l.split("hsvr.give_weapon")[0] + "hsvr.give_weapon " + W[weapon]
        elif "ctl_replay C:" in l:
            t, rest = l.split(":hsvr.ctl_replay ", 1)
            track = rest.split("\\")[-1]
            l = f"{t}:hsvr.ctl_replay {REPO}\\tools\\pctest\\cases\\weight\\{track}"
        elif "expect one_turn_r_fast" in l:
            out.append(l)
            l = l.split(":hsvr.")[0] + ":hsvr.expect follow_r >= -1 (record) follow: weapon's top turn rate / the controller's (p90)"
        elif l.startswith("21.5:hsvr.expect two_spin_max"):
            out.append("21.5:hsvr.expect follow2_r >= -1 (record) follow 2H: weapon's top turn rate / the controller's (p90)")
            out.append("21.5:hsvr.expect two_wrist_mean >= 0 (record) mean deg the weapon is off the main wrist's aim")
            out.append(l)
            l = ("21.5:hsvr.expect over2_deg_r >= -1 (record) overswing 2H: median deg past the hands after a sharp stop\n"
                 "21.5:hsvr.expect over2_max_r >= -1 (record) overswing 2H: most deg")
        if online and "hsvr.arm_move 7 " in l and not l.rstrip().endswith(" 1"):
            l = l.rstrip() + " 1"
        out.append(l)
    name = f"steps-{size}_{weapon}_{hands}h{'_on' if online and hands == 2 else ''}.txt"
    open(os.path.join(here, name), "w", encoding="utf-8", newline="\n").write("\n".join(out) + "\n")
    return name
variant = os.environ.get("VARIANT", "")
tag = os.environ.get("TAG", "base")
runs = int(os.environ.get("RUNS", "3"))
extra = "dev_overswing=1" + (";" + variant if variant else "")
rows = [f"{tag}{r}__{s}_{w}_{h}h|{steps(s, w, h)}|{extra}" for r in range(1, runs + 1) for s, w, h in CELLS]
open(os.path.join(here, f"list-{tag}.txt"), "w", encoding="utf-8", newline="\n").write(
    "\n".join([f"# weight ladder, {tag}: {variant or 'his ini as is'}, {runs} runs, {len(CELLS)} cells; run with -BaseIni <his ini>"] + rows) + "\n")
print(len(CELLS), "cells,", len(rows), "cases ->", f"list-{tag}.txt")
