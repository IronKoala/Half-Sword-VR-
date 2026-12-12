# Extra cells for round K2: medium Great Axe two hands, medium pollaxe one hand. Writes steps files only.
import os, importlib.util
here = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("gen-soft", os.path.join(here, "gen-soft.py"))
soft = importlib.util.module_from_spec(spec); spec.loader.exec_module(soft)
soft.gen.weapons["pollaxe"] = soft.gen.KN + "0"
soft.W["pollaxe"] = soft.gen.KN + "0"
soft.W.setdefault("axe2h", soft.gen.weapons["axe2h"])
for s, w, h in (("med", "axe2h", 2), ("med", "pollaxe", 1)):
    print(soft.stepfile(s, w, h))
