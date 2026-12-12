# Round K2: per-kind keys adjusted after K1 (cells that missed or that the changed keys touch), 1 run each.
import os, importlib.util
here = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("gen-soft", os.path.join(here, "gen-soft.py"))
soft = importlib.util.module_from_spec(spec); spec.loader.exec_module(soft)
soft.gen.weapons["pollaxe"] = soft.gen.KN + "0"; soft.W["pollaxe"] = soft.gen.KN + "0"
K2 = ";".join([
    "pose_kind_sword1h_stiff_small=1.25", "pose_kind_sword1h_stop_big=0.85", "pose_kind_sword1h_turn_big=0.8",
    "pose_kind_sword2h_stiff_small=1.25", "pose_kind_sword2h_stop_big=0.6",
    "pose_kind_mace1h_stiff_small=0.95", "pose_kind_mace1h_stop_small=0.6",
    "pose_kind_mace2h_stiff_big=0.7", "pose_kind_mace2h_turn_big=0.6", "pose_kind_mace2h_stop_small=0.6", "pose_kind_mace2h_stiff_two_small=0.8",
    "pose_kind_axe2h_stiff_big=0.7", "pose_kind_axe2h_turn_big=0.7", "pose_kind_axe2h_stiff_two_big=0.85",
    "pose_kind_polearm_stiff_two_big=1.5"])
cells = [("min", "arming", 1), ("min", "bastard", 1), ("min", "mace1h", 1), ("min", "mace2h", 1), ("min", "mace2h", 2),
         ("med", "arming", 1), ("med", "bastard", 1), ("med", "mace1h", 1), ("med", "mace2h", 1), ("med", "axe2h", 1),
         ("med", "axe2h", 2), ("med", "pollaxe", 2), ("giga", "bastard", 1), ("giga", "mace2h", 1)]
rows = [f"k0_A__min_mace2h_1h|{soft.stepfile('min', 'mace2h', 1)}|{soft.BASE}"]
rows += [f"k2_K2__{s}_{w}_{h}h|{soft.stepfile(s, w, h)}|{soft.BASE};{K2}" for s, w, h in cells]
open(os.path.join(here, "list-k2.txt"), "w", encoding="utf-8", newline="\n").write("\n".join(["# round K2"] + rows) + "\n")
print(len(rows))
