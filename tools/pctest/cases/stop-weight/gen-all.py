# Every weapon he tried in his Dec 10 5:50 AM field test (min / medium / giga): A (his ini) vs E, 1 run each.
# E = gain_small 1.15, damp_small 0.6, pose_hold_flat_weight_max_power 5. Stand-ins as in gen-soft.py, plus:
#   min beak axe 1H -> ModularWeaponBP_Axe; polearm -> Knight pollaxe (slot 0); med long-haft axe 1H -> Great Axe (slot 5).
# From Git Bash run with MSYS_NO_PATHCONV=1.
import os, importlib.util
here = os.path.dirname(os.path.abspath(__file__))
def load(n):
    spec = importlib.util.spec_from_file_location(n, os.path.join(here, n + ".py"))
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m
soft = load("gen-soft")   # rewrites its own lists (unchanged)
gen = soft.gen
gen.weapons["pollaxe"] = gen.KN + "0"
soft.W["pollaxe"] = gen.KN + "0"
E = "pose_hold_flat_gain_small=1.15;pose_hold_flat_damp_small=0.6;pose_hold_flat_weight_max_power=5"
cells = [("min", "arming", 1), ("min", "bastard", 1), ("min", "bastard", 2), ("min", "mace1h", 1), ("min", "mace2h", 2),
         ("min", "axe1h", 1), ("min", "pollaxe", 2),
         ("med", "arming", 1), ("med", "bastard", 1), ("med", "bastard", 2), ("med", "mace1h", 1), ("med", "mace2h", 1),
         ("med", "axe2h", 1), ("med", "pollaxe", 2),
         ("giga", "bastard", 2), ("giga", "mace2h", 1), ("giga", "mace2h", 2), ("giga", "pollaxe", 1)]
rows = []
for k, v in (("A", ""), ("E", E)):
    for s, w, h in cells:
        rows.append(f"s1_{k}__{s}_{w}_{h}h|{soft.stepfile(s, w, h)}|{soft.BASE}{';' + v if v else ''}")
open(os.path.join(here, "list-all.txt"), "w", encoding="utf-8", newline="\n").write(
    "\n".join(["# every weapon of his 5:50 AM field test, A vs E, 1 run"] + rows) + "\n")
print(len(rows))
