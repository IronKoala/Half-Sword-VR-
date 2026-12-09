"""Generate the size x class weight-feel cases (Matthew 2026-12-08 10:40Z spec, weapon-weight-spec).

Each case: one Willie size (free-play sliders), one weapon, one- or two-handed, his own recorded swing track replayed.
Records lag (cm the grip is behind the hand) and trail (deg the weapon is off the wrist).
Usage: python gen.py <repo path on the PC, e.g. C:\\dev\\hsvr-wt>  (writes steps-*.txt and list.txt here)
"""
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = sys.argv[1] if len(sys.argv) > 1 else r"C:\dev\hsvr-wt"

# name: (Muscle Rate, passport Weight, passport Height). Filled from the free-mode sliders' ranges (read on the PC).
# Free-mode creator (UI_Tavern_Inventory FreeMode_Height_Sldr / FreeMode_Weight_Sldr, slider 0..1, middle 0.5):
# passport Height/Weight = MapRangeClamped(slider, 0..1 -> -1..2); Muscle Rate = passport Weight.
# Height -> actor scale MapRangeUnclamped(H, 0..1 -> 0.875..1.0) = 0.75 / 0.9375 / 1.125; Mass Scale 0.75 / 1.125 / 1.5.
SIZES = {
    "min": (-1.0, -1.0, -1.0),
    "med": (0.5, 0.5, 0.5),
    "max": (2.0, 2.0, 2.0),
}
K = "passport /Game/Blueprints/DataAssets/Equipment/FreeMode/DA_FreeMode_Inventory_Tier_Knight.DA_FreeMode_Inventory_Tier_Knight"
RW = "/Game/Assets/Weapons/Blueprints/Built_Weapons/Reforged/"
# class: give_weapon argument (path, or "passport <DA> <index>"). "start" = keep the test room's start weapon
# (his free-mode loadout: Blade_D_110 + Grip_15_T3, 3.40 kg, can't be sheathed = the greatsword; the live free-mode
# list is empty in the test room, so "passport gi" can't give it).
WEAPONS = {
    "knife": "/Game/Assets/Weapons/Blueprints/Built_Weapons/Tools/BP_Weapon_Tool_Knife_A.BP_Weapon_Tool_Knife_A_C",  # Beggar 0.62 kg
    "arming": K + " 3",      # Arming Sword, Commoner 1.56 kg
    "axe1h": RW + "ModularWeaponBP_Axe.ModularWeaponBP_Axe_C",  # Commoner 1.28 kg
    "mace1h": K + " 4",      # Mace, ManAtArms ~1.4 kg
    "bastard": K + " 2",     # Bastard Sword (85 cm), Soldier
    "longsword": K + " 1",   # Longsword (100 cm), ManAtArms 2.21 kg
    "axe2h": K + " 5",       # Axe2H, Soldier ~3.5 kg
    "pollaxe": K + " 0",     # Pollaxe (axe + hammer head): the 2H hammer and the heaviest polearm, Knight
    "spear": K + " 9",       # Spear_B, Militia
    "halberd": RW + "ModularWeaponBP_Halberd_B.ModularWeaponBP_Halberd_B_C",  # Militia 2.90 kg
    "greatsword": "start",
}
# (class, two hands?, arm_move 7 offset for the second hand: -12 swords, 30 hafted)
OFF = {"knife": -12, "arming": -12, "bastard": -12, "longsword": -12, "greatsword": -12}
PLAN = [(c, False, OFF.get(c, 30)) for c in WEAPONS] + \
       [(c, True, OFF.get(c, 30)) for c in ("longsword", "axe2h", "pollaxe", "spear", "halberd", "greatsword")]

TRACK_1H = r"tools\pctest\cases\weight\greatsword-dec07-1h.csv"
TRACK_2H = r"tools\pctest\cases\weight\greatsword-dec07-2h.csv"

HEAD = """0.5:hsvr.fake_head_drop 0
0.6:hsvr.fake_look 0
0.7:hsvr.pawn_set Muscle Rate {mr}
0.7:hsvr.passport_set Weight {w}
0.7:hsvr.passport_set Height {h}
0.8:hsvr.player_event Set Character Height
0.9:hsvr.pawn_call Event Gain Muscle
0.9:hsvr.player_immortal
{drop}2.2:hsvr.expect var:Muscle_Rate > -5 (record) his Muscle Rate
2.2:hsvr.expect var:Mass_Scale_(Set_in_BP) > 0 (record) his Mass Scale
{empty}2.5:hsvr.arm_move 1
2.6:hsvr.pawn_call Event Clear Sheathed Weapon Slots
3:hsvr.squeeze 1 1
{give}5:hsvr.weapon_dump 1
5.5:hsvr.expect held_r = 1 weapon in the right hand
"""
ONE = """6:hsvr.ctl_replay {repo}\\{track} 0.5
7.3:hsvr.two_reset
7.3:hsvr.spin_reset 1
9:hsvr.expect stamina >= 0 (record) the bar 3 s into his swing
12:hsvr.expect stamina >= 0 (record) 6 s
15:hsvr.expect stamina >= 0 (record) 9 s
18:hsvr.expect stamina >= 0 (record) 12 s
21.3:hsvr.expect held_r = 1 still held
21.3:hsvr.expect stamina >= 0 (record) the bar after 14 s
21.3:hsvr.expect one_gap_r_mid < 1000 (report) lag: median cm 1-3 m/s
21.3:hsvr.expect one_turn_r_mid < 1000 (report) trail: median deg 1-3 m/s
21.3:hsvr.expect one_turn_r_fast < 1000 (report) trail: median deg over 3 m/s
21.3:hsvr.expect held_spin_max_r < 100000 (report) worst sustained spin deg/s
21.3:hsvr.expect over_deg_r >= -1 (record) overswing: median deg past the hand after a sharp stop (dev_overswing)
21.3:hsvr.expect over_max_r >= -1 (record) overswing: most deg
21.3:hsvr.expect over_back_r >= -1 (record) overswing: median s back within 3 deg
21.3:hsvr.expect over_n_r >= -1 (record) overswing: sharp stops
21.4:hsvr.ctl_replay off
"""
TWO = """6:hsvr.arm_move 7 {off}
7.7:hsvr.arm_move 7 {off}
8:hsvr.squeeze 0 1
8.8:hsvr.if_free 0 hsvr.squeeze 0 0
9:hsvr.if_free 0 hsvr.arm_move 7 {off}
9.3:hsvr.if_free 0 hsvr.squeeze 0 1
9.5:hsvr.if_free 0 hsvr.squeeze 0 0
9.6:hsvr.if_free 0 hsvr.arm_move 7 {off}
9.85:hsvr.if_free 0 hsvr.squeeze 0 1
10:hsvr.expect two_hand = 1 second hand took it
10.2:hsvr.ctl_replay {repo}\\{track} 0.5
11.3:hsvr.hold_rebase 1
11.5:hsvr.two_reset
21.5:hsvr.expect two_hand >= 0 (record) still held in both hands
21.5:hsvr.expect stamina >= 0 (record) the bar after 10 s
21.5:hsvr.expect two_turn_mean >= 0 (record) trail: mean deg off the main wrist
21.5:hsvr.expect two_hold_lag_mean >= 0 (record) lag: mean cm behind the main hand
21.5:hsvr.expect two_spin_max >= 0 (record) fastest spin deg/s
21.5:hsvr.expect two_jitter >= 0 (record) spin reversals, % of two-hand ticks
21.5:hsvr.expect two_jitter_own >= 0 (record) reversals not his hands' own, %
21.5:hsvr.expect over2_deg_r >= -1 (record) overswing: median deg past the hand after a sharp stop (dev_overswing)
21.5:hsvr.expect over2_max_r >= -1 (record) overswing: most deg
21.5:hsvr.expect over2_back_r >= -1 (record) overswing: median s back within 3 deg
21.5:hsvr.expect over2_n_r >= -1 (record) overswing: sharp stops
21.6:hsvr.ctl_replay off
"""

# Hafted weapons two-handed on his own polearm flurry (Dec 6 7:38 PM): the greatsword 2H track's hands are ~20-26 cm
# apart while these grips sit ~30 cm apart on the weapon, so on it the hands fought the spacing (1-2 kN pulls), not the
# weight. Cases "<size>_<class>_2hp" (round 1 a, the 2H-hafted baseline).
TRACK_2HP = r"tools\pctest\cases\tier\polearm-flurry-dec06.csv"
HAFTED = ("axe2h", "pollaxe", "spear", "halberd")
PLAN_POLE = [(c, True, 30) for c in HAFTED]

# Round 1 (2026-12-08, sensitivity sweep): (tag, extra ini keys, sizes, case suffixes). Written to list-r1.txt.
R1_B = ["arming_1h", "axe1h_1h", "mace1h_1h", "bastard_1h", "longsword_1h", "greatsword_1h", "pollaxe_1h", "halberd_1h"]
R1_D = ["bastard_1h", "longsword_1h", "axe2h_1h", "pollaxe_1h", "spear_1h", "halberd_1h", "greatsword_1h"]
R1_A = [f"{c}_2hp" for c in HAFTED]
ALL = list(SIZES)
ROUND1 = [
    ("a", "", ALL, R1_A),
    ("b1", "pose_tier_drive_power=0.15", ["min"], R1_B),
    ("b2", "pose_tier_drive_power=0.2;pose_tier_stamina_gain=3", ["min"], R1_B),
    ("c", "pose_hold_flat_weight_two_cm=8", ALL, ["longsword_2h", "greatsword_2h"]),
    ("d", "pose_hold_flat_weight_max_power=2;pose_hold_flat_weight_max_floor=0.3", ALL, R1_D),
    ("e16", "pose_two_hand_far_strength=1.6", ALL, R1_A),
    ("e22", "pose_two_hand_far_strength=2.2", ALL, R1_A),
]

# Round 2 (2026-12-08, diagnosis): dev_cap_diag=1 logs one CapDiag line per tick (drives, caps, joint loads; changes nothing).
# (tag, extra ini keys, cases, repeats). Written to list-r2.txt.
DIAG = "dev_cap_diag=1"
ROUND2 = [
    ("p", DIAG, ["max_halberd_2hp", "max_pollaxe_2hp", "max_axe2h_2hp"], 2),
    ("s", DIAG + ";pose_hold_flat_weight_two_cm=8", ["max_greatsword_2h", "max_longsword_2h"], 2),
    ("n", DIAG, ["med_halberd_2hp", "med_axe1h_1h", "med_mace1h_1h"], 3),
    ("g", DIAG, ["med_knife_1h", "med_arming_1h", "med_bastard_1h"], 1),
]

# Round 3 (2026-12-08): size gain (pull stiffness) on top of base+ (tier drive 0.2, stamina gain 3, two_cm 8). Written to list-r3.txt.
BASEP = "pose_tier_drive_power=0.2;pose_tier_stamina_gain=3;pose_hold_flat_weight_two_cm=8"
R3_CASES = [f"{c}_1h" for c in ("knife", "arming", "axe1h", "mace1h", "longsword", "greatsword", "halberd", "pollaxe", "spear", "axe2h")] + \
           ["longsword_2h", "greatsword_2h"] + [f"{c}_2hp" for c in ("halberd", "pollaxe", "spear", "axe2h")]
ROUND3 = [
    ("bp", BASEP),
    ("G1", BASEP + ";pose_hold_flat_gain_small=3;pose_hold_flat_gain_big=60"),
    ("G2", BASEP + ";pose_hold_flat_gain_small=5;pose_hold_flat_gain_big=60"),
    ("G3", BASEP + ";pose_hold_flat_gain_small=5;pose_hold_flat_gain_big=100"),
]

# Ini-only pick (Matthew 2026-12-08 19:14Z: ini values only): base+ with the big-body gain raised (min keeps gain 3).
PICK_S1 = BASEP + ";pose_hold_flat_gain_small=3;pose_hold_flat_gain_big=100"

# Round 4 (2026-12-08, his 4:54-5:18 PM playtest on S1): variants on S1, all with dev_overswing=1. Written to list-r4.txt.
def keys(base, **kw):
    d = dict(x.split("=", 1) for x in base.split(";"))
    d.update({k: str(v) for k, v in kw.items()})
    return ";".join(f"{k}={v}" for k, v in d.items())
OVS = {"dev_overswing": 1}
ROUND4 = [
    ("S1", keys(PICK_S1, **OVS)),
    ("V1", keys(PICK_S1, pose_hold_flat_gain_small=1.2, **OVS)),
    ("V2", keys(PICK_S1, pose_hold_flat_gain_small=1.2, pose_hold_flat_weight_one_handers=1, **OVS)),
    ("V3", keys(PICK_S1, pose_hold_flat_gain_small=1.2, pose_hold_flat_weight_one_handers=1, pose_hold_flat_weight_two_cm=25, pose_two_hand_far_strength=0.8, **OVS)),
    ("V4", keys(PICK_S1, pose_hold_flat_gain_small=1.1, pose_hold_flat_gain_big=200, pose_hold_flat_weight_one_handers=1, pose_hold_flat_weight_two_cm=25, pose_two_hand_far_strength=0.8, **OVS)),
    ("V5", keys(PICK_S1, pose_hold_flat_gain_small=1.2, pose_hold_flat_weight_one_handers=1, pose_hold_flat_weight_two_cm=25, pose_two_hand_far_strength=0.8, pose_hold_flat_weight_max_from=1.0, pose_hold_flat_weight_max_floor=0.1, **OVS)),
    ("V6", keys(PICK_S1, pose_hold_flat_gain_small=1.05, pose_hold_flat_weight_one_handers=1, pose_hold_flat_weight_two_cm=25, pose_two_hand_far_strength=0.8, pose_hold_flat_weight_max_from=1.0, pose_hold_flat_weight_max_floor=0.1, **OVS)),
    ("V7", keys(PICK_S1, pose_hold_flat_gain_small=1.05, pose_hold_flat_gain_big=25, pose_hold_flat_weight_one_handers=1, pose_hold_flat_weight_two_cm=25, pose_two_hand_far_strength=0.8, pose_hold_flat_weight_max_from=1.0, pose_hold_flat_weight_max_floor=0.1, **OVS)),
    ("V8", keys(PICK_S1, pose_hold_flat_gain_small=1.05, pose_hold_flat_gain_big=12, pose_hold_flat_weight_one_handers=1, pose_hold_flat_weight_two_cm=25, pose_two_hand_far_strength=0.8, pose_hold_flat_weight_max_from=1.0, pose_hold_flat_weight_max_floor=0.1, **OVS)),
]
EXTRA_R4 = [l.strip() for l in open(os.path.join(HERE, "r4-extra.txt"))] if os.path.isfile(os.path.join(HERE, "r4-extra.txt")) else []

def write_round(fname, variants, title):
    out = [f"# {title}. <variant>__<case>|steps|ini keys. Generated by gen.py."]
    for tag, k in variants:
        for size in SIZES:
            for cls, two, off in PLAN:
                case = f"{size}_{cls}_{'2h' if two else '1h'}"
                out.append(f"{tag}__{case}|steps-{case}.txt|{k}")
            for cls, two, off in PLAN_POLE:
                case = f"{size}_{cls}_2hp"
                out.append(f"{tag}__{case}|steps-{case}.txt|{k}")
    with open(os.path.join(HERE, fname), "w", newline="\n") as f:
        f.write("\n".join(out) + "\n")

def write_case(size, cls, two, off, track, suffix):
    mr, w, h = SIZES[size]
    name = f"{size}_{cls}_{suffix}"
    start = WEAPONS[cls] == "start"
    body = HEAD.format(mr=mr, w=w, h=h,
                       drop="" if start else "1:hsvr.squeeze 0 1\n1:hsvr.squeeze 1 1\n1.5:hsvr.squeeze 0 0\n1.5:hsvr.squeeze 1 0\n",
                       empty="" if start else "2.4:hsvr.expect held_r = 0 right hand empty\n",
                       give="" if start else f"3.5:hsvr.give_weapon {WEAPONS[cls]}\n")
    body += (TWO.format(off=off, repo=REPO, track=track) if two else ONE.format(repo=REPO, track=track))
    if start:  # the test room's start weapon: a shared launch has used it up by then
        body = "# fresh (uses the test room start weapon)\n" + body
    with open(os.path.join(HERE, f"steps-{name}.txt"), "w", newline="\n") as f:
        f.write(f"# {name}: {size} Willie (MR {mr}, Weight {w}, Height {h}), {cls}, {'two' if two else 'one'} hand(s), track {os.path.basename(track)}\n" + body)
    return name

def main():
    lines = ["# Weight feel by Willie size x weapon class (Matthew 2026-12-08). Generated by gen.py."]
    for size in SIZES:
        for cls, two, off in PLAN:
            name = write_case(size, cls, two, off, TRACK_2H if two else TRACK_1H, "2h" if two else "1h")
            lines.append(f"{name}|steps-{name}.txt")
        for cls, two, off in PLAN_POLE:
            write_case(size, cls, two, off, TRACK_2HP, "2hp")
    with open(os.path.join(HERE, "list.txt"), "w", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
    r1 = ["# Round 1 sensitivity sweep (2026-12-08). <variant>__<case>|steps|ini keys. Generated by gen.py."]
    for tag, keys, sizes, suffixes in ROUND1:
        for size in sizes:
            for s in suffixes:
                case = f"{size}_{s}"
                r1.append(f"{tag}__{case}|steps-{case}.txt" + (f"|{keys}" if keys else ""))
    with open(os.path.join(HERE, "list-r1.txt"), "w", newline="\n") as f:
        f.write("\n".join(r1) + "\n")
    r2 = ["# Round 2 diagnosis (2026-12-08). <tag><repeat>__<case>|steps|ini keys. Generated by gen.py."]
    for tag, keys, cases, reps in ROUND2:
        for k in range(1, reps + 1):
            for case in cases:
                r2.append(f"{tag}{k}__{case}|steps-{case}.txt|{keys}")
    with open(os.path.join(HERE, "list-r2.txt"), "w", newline="\n") as f:
        f.write("\n".join(r2) + "\n")
    r3 = ["# Round 3 size gain (2026-12-08). <variant>__<case>|steps|ini keys. Generated by gen.py."]
    for tag, keys in ROUND3:
        for size in SIZES:
            for s in R3_CASES:
                case = f"{size}_{s}"
                r3.append(f"{tag}__{case}|steps-{case}.txt|{keys}")
    with open(os.path.join(HERE, "list-r3.txt"), "w", newline="\n") as f:
        f.write("\n".join(r3) + "\n")
    s1 = ["# Ini-only pick S1 (2026-12-08): the whole ladder + the 2H-hafted polearm-track cases. Generated by gen.py."]
    for size in SIZES:
        for cls, two, off in PLAN:
            case = f"{size}_{cls}_{'2h' if two else '1h'}"
            s1.append(f"S1__{case}|steps-{case}.txt|{PICK_S1}")
        for cls, two, off in PLAN_POLE:
            case = f"{size}_{cls}_2hp"
            s1.append(f"S1__{case}|steps-{case}.txt|{PICK_S1}")
    with open(os.path.join(HERE, "list-s1.txt"), "w", newline="\n") as f:
        f.write("\n".join(s1) + "\n")

    for tag, k in ROUND4:
        write_round(f"list-r4-{tag}.txt", [(tag, k)], f"Round 4 {tag}")

if __name__ == "__main__":
    main()
