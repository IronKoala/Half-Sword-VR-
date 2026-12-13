# Weight ladder results, 2026-12-13

Each cell was run 2 times (`RUNS=2 gen.py`) with `tools/pctest/run-quiet-ladder.ps1`. The driver starts a chunk of 8 cases only after 60 s with no compiler and no other Half Sword running. It reruns SLOW (<65 fps) cases until every case has a counted run. SLOW runs are moved out of the results, so table.txt and table-fast.txt hold the same data.

- base-5FC64812: the installed dll 5FC64812 (zwpk9v ce96a40) with his ini as of 11:57Z (SHA1 4EB895BF), on copy WL1.
- tuned-dec13: branch dll c5207539 (F5C431B9, includes the dagger kind) with tuned-dec13.ini, on copy WL2. tuned-dec13.ini = his ini 4EB895BF + 27 `pose_kind_dagger_*` defaults (C92177AC) run through `apply_kind_notes.py notes-dec13.txt` (36 changes, SHA1 91F03EBC).
- min_pollaxe_2h is skipped in both: the rig's second hand never took the pollaxe.
- The test's "min" Willie sits a little above size 0: `Kind:` shows sword1h swing cap x0.85 where the min key is 0.8.

## Round 2 (afternoon)

- base-5FC64812 now has 3 runs per cell (98/105 counted; 7 cells kept 2 when run 3 was stopped to give tuned-t the PC). Its table replaces the 2-run one.
- tuned-dec13-t: branch dll 10b6e778 (SHA1 4397D337) with tuned-dec13-t.ini (94A1D6C3) = C92177AC through `apply_kind_notes.py notes-dec13.txt --gain lag=2.5,trail=3 --turn-kinds mace1h,mace2h,axe1h,axe2h,sword2h,polearm`. Trail asks on those kinds go on `turn` / `turn_two` (the strength cap), lag x2.5 steps. 3 runs, copy WL2.
- No-change check: dll 10b6e778 with his untouched ini logs `Kind:` lines identical to 5FC64812 on med_mace2h_2h and min_axe2h_2h (nochange-10b6e778).
- tuned-dec13-g (trail x3 on stiffness) was stopped after 1 chunk as superseded; not tabled.
- saturation.md: per cell, % of hold samples at the turn cap, force cap, wrist edge and swing cap (saturation.py), for base, tuned and tuned-t.
- The test's "giga" Willie is not at the top of the size line either. A `_med` pin moves its factors (giga 2H axe two-hand lag x0.88 -> x0.77, turn x0.96), so some giga "moves" come from medium keys.
