# Stopping (damping) + weight check, thread "Tune weapon stopping and weight" (2026-12-10).
# Writes steps-*.txt and list-*.txt next to this file. Base = Matthew's installed ini values (V7) with the swing cap on (dll default).
# Weapons: Knight passport slots 2 bastard, 3 arming, 4 mace1h, 5 axe2h; axe1h = ModularWeaponBP_Axe;
# mace2h = MACE2H below (fill in on the PC once found: a 2H mace/hammer class path or "passport <asset> <slot>").
import os
here = os.path.dirname(os.path.abspath(__file__))
tmpl = open(os.path.join(here, "..", "damp-sweep", "steps-med_arming_1h.txt"), encoding="utf-8").read().splitlines()
KN = "passport /Game/Blueprints/DataAssets/Equipment/FreeMode/DA_FreeMode_Inventory_Tier_Knight.DA_FreeMode_Inventory_Tier_Knight "
MACE2H = os.environ.get("MACE2H", "/Game/Assets/Weapons/Blueprints/Built_Weapons/Tools/BP_Weapon_Tool_Maul.BP_Weapon_Tool_Maul_C")  # 2H maul (2.26 kg); from Git Bash set MSYS_NO_PATHCONV=1 or the path gets mangled
weapons = {"arming": KN + "3", "bastard": KN + "2", "mace1h": KN + "4", "axe2h": KN + "5",
           "axe1h": "/Game/Assets/Weapons/Blueprints/Built_Weapons/Reforged/ModularWeaponBP_Axe.ModularWeaponBP_Axe_C"}
if MACE2H:
    weapons["mace2h"] = MACE2H
sizes = {"min": "-1.0", "med": "0.5", "giga": "2.0"}
def steps(size, weapon):
    v = sizes[size]
    out = []
    for l in tmpl:
        if l.startswith("#"):
            l = f"# {size}_{weapon}_1h: {size} Willie (MR {v}, Weight {v}, Height {v}), {weapon}, one hand, track greatsword-dec07-1h.csv"
        elif "pawn_set Muscle Rate" in l: l = f"0.7:hsvr.pawn_set Muscle Rate {v}"
        elif "passport_set Weight" in l: l = f"0.7:hsvr.passport_set Weight {v}"
        elif "passport_set Height" in l: l = f"0.7:hsvr.passport_set Height {v}"
        elif "give_weapon" in l: l = "3.5:hsvr.give_weapon " + weapons[weapon]
        out.append(l)
    name = f"steps-{size}_{weapon}_1h.txt"
    open(os.path.join(here, name), "w", encoding="utf-8", newline="\n").write("\n".join(out) + "\n")
    return name
# His installed ini (V7) for the hold; stamina x4 as installed. dev_overswing = test-only measure.
BASE = ("pose_tier_drive_power=0.2;pose_tier_stamina_gain=3;pose_hold_flat_weight_two_cm=25;pose_hold_flat_weight_one_handers=1;"
        "pose_two_hand_far_strength=0.8;pose_hold_flat_weight_max_from=1.0;pose_hold_flat_weight_max_floor=0.1;pose_stamina_scale=4;dev_overswing=1;"
        "pose_hold_flat_gain_small=1.05;pose_hold_flat_gain_big=25")
def case(tag, size, weapon, extra=""):
    return f"{tag}__{size}_{weapon}_1h|{steps(size, weapon)}|{BASE}{';' + extra if extra else ''}"
def write(name, head, rows):
    open(os.path.join(here, name), "w", encoding="utf-8", newline="\n").write("\n".join(["# " + head] + rows) + "\n")
# 1) Lag check under the cap: medium arming vs 1H axe/mace and 2H axe/mace held in one hand, 3 runs.
lag = [case(f"L{r}", "med", w) for r in (1, 2, 3) for w in ("arming", "axe1h", "mace1h", "axe2h") + (("mace2h",) if MACE2H else ())]
write("list-lag.txt", "medium lag/trail vs arming sword under the swing cap, V7 ini, 3 runs", lag)
# 2) Stopping, small end (min Willie; medium takes ~1/3 of it): baseline + damping alone + two softer-spring/higher-damping pairs, 5 runs.
small = {"base": "", "S1.05_1.6": "pose_hold_flat_damp_small=1.6", "S0.9_1.6": "pose_hold_flat_gain_small=0.9;pose_hold_flat_damp_small=1.6",
         "S0.8_2.1": "pose_hold_flat_gain_small=0.8;pose_hold_flat_damp_small=2.1"}
damp = [case(f"r{r}_{k}", s, w, v) for r in range(1, 6) for k, v in small.items() for s, w in (("min", "arming"), ("min", "bastard"), ("med", "bastard"))]
write("list-damp.txt", "stopping, small-end pairs (gain_small, damp_small) on min arming/bastard + med bastard, 5 runs", damp)
# 3) Only if medium bastard still keeps going: big-end pairs, checked on giga too (giga must stay as is). BEST_SMALL set on the PC.
best = os.environ.get("BEST_SMALL", "")
big = {"B25_25": "", "B25_37": "pose_hold_flat_damp_big=37", "B20_37": "pose_hold_flat_gain_big=20;pose_hold_flat_damp_big=37"}
dbig = [case(f"r{r}_{k}", s, w, ";".join(x for x in (best, v) if x)) for r in range(1, 6) for k, v in big.items()
        for s, w in (("med", "bastard"), ("giga", "arming"), ("giga", "bastard"))]
write("list-damp-big.txt", f"stopping, big-end pairs on med bastard + giga arming/bastard, 5 runs, small end: {best or 'his ini'}", dbig)
print(len(lag), len(damp), len(dbig))
