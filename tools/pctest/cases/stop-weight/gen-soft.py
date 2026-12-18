# Softer-stopping round (2026-12-10, after his 5:50 AM playtest): his asks tested together, 3 runs per cell.
# Base A = his installed ini (gain_small 1.05, gain_big 25, damp -1 = gain, weight_max_power 3.7), swing cap v3 as installed.
# His weapons were random free-mode builds that no passport holds, so stand-ins (nearest grip type / mass):
#   min messer 1.44 kg          -> Knight arming (slot 3, 1.56 kg)
#   min longsword F_70+Grip_15  -> Knight bastard (slot 2, Grip_15, 1.87 kg), one hand
#   min mace H+Grip_B_S         -> Knight mace (slot 4, 1.68 kg), one hand
#   min mace H+Grip_C_L 2H      -> maul (2.26 kg), two hands
#   med arming E_60             -> Knight arming
#   med bastard E_70 1H         -> Knight bastard, one hand
#   med mace A+Grip_A_L 1H      -> maul, one hand
#   med polearm 2H (PA 2.67 kg) -> Knight pollaxe (slot 0), two hands
#   giga longsword 2H           -> Knight bastard, two hands;  giga mace F+Grip_A_L 1H -> maul, one hand
# From Git Bash run with MSYS_NO_PATHCONV=1.
import os, importlib.util
here = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("gen", os.path.join(here, "gen.py"))
gen = importlib.util.module_from_spec(spec)
spec.loader.exec_module(gen)   # also rewrites gen.py's own lists (unchanged content)
W = dict(gen.weapons)
W["pollaxe"] = gen.KN + "0"
sizes = {"min": "-1.0", "med": "0.5", "giga": "2.0"}
two_tmpl = open(os.path.join(here, "..", "weight", "steps-med_ls2h.txt"), encoding="utf-8").read().splitlines()
def steps2(size, weapon):
    v = sizes[size]
    out = []
    for l in two_tmpl:
        if l.startswith("#"):
            l = f"# {size}_{weapon}_2h: {size} Willie (MR {v}, Weight {v}, Height {v}), {weapon}, two hands, his Dec 6 2H flurry track"
        elif "pawn_set Muscle Rate" in l: l = f"0.7:hsvr.pawn_set Muscle Rate {v}"
        elif "passport_set Weight" in l: l = f"0.7:hsvr.passport_set Weight {v}"
        elif "passport_set Height" in l: l = f"0.7:hsvr.passport_set Height {v}"
        elif "give_weapon" in l: l = "3.5:hsvr.give_weapon " + W[weapon]
        elif "ctl_replay C:" in l: l = l.replace(r"C:\HalfSword\VR\dev\hsvr-weak", r"C:\HalfSword\VR\dev\hsvr-wt")
        elif l.startswith("21.5:hsvr.expect two_spin_max"):
            out.append(l)
            l = ("21.5:hsvr.expect over2_deg_r >= -1 (record) overswing 2H: median deg past the hands after a sharp stop\n"
                 "21.5:hsvr.expect over2_max_r >= -1 (record) overswing 2H: most deg\n"
                 "21.5:hsvr.expect over2_back_r >= -1 (record) overswing 2H: median s back within 3 deg")
        out.append(l)
    name = f"steps-{size}_{weapon}_2h.txt"
    open(os.path.join(here, name), "w", encoding="utf-8", newline="\n").write("\n".join(out) + "\n")
    return name
BASE = ("pose_tier_drive_power=0.2;pose_hold_flat_weight_two_cm=25;pose_hold_flat_weight_one_handers=1;pose_two_hand_far_strength=0.8;"
        "pose_hold_flat_weight_max_from=1.0;pose_hold_flat_weight_max_floor=0.1;pose_stamina_scale=3;dev_overswing=1;"
        "pose_hold_flat_gain_small=1.05;pose_hold_flat_gain_big=25;pose_swing_cap=1;pose_swing_cap_scale=1;pose_swing_cap_free_from_mr=1.99")
D = "pose_hold_flat_gain_small=1.15;pose_hold_flat_damp_small=0.6"
configs = {"A": "", "C": "pose_hold_flat_damp_small=0.5", "D": D, "E": D + ";pose_hold_flat_weight_max_power=5"}
cells = [("min", "arming", 1), ("min", "bastard", 1), ("min", "mace1h", 1), ("min", "mace2h", 2),
         ("med", "arming", 1), ("med", "bastard", 1), ("med", "mace2h", 1), ("med", "pollaxe", 2)]
giga = [("giga", "bastard", 2), ("giga", "mace2h", 1)]
def stepfile(s, w, h):
    return gen.steps(s, w) if h == 1 else steps2(s, w)
rows = []
for r in (1, 2, 3):
    for k, v in configs.items():
        for s, w, h in cells + (giga if k in ("A", "E") else []):
            rows.append(f"s{r}_{k}__{s}_{w}_{h}h|{stepfile(s, w, h)}|{BASE}{';' + v if v else ''}")
def write(name, rs):
    open(os.path.join(here, name), "w", encoding="utf-8", newline="\n").write("\n".join(["# softer stopping round, configs A/C/D/E, 3 runs"] + rs) + "\n")
write("list-soft.txt", rows)
write("list-softE.txt", rows[0::2])
write("list-softF.txt", rows[1::2])
print(len(rows))
