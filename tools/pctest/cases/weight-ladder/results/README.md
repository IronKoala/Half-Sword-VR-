# Weight ladder results, 2026-12-13

Each cell was run 2 times (`RUNS=2 gen.py`) with `tools/pctest/run-quiet-ladder.ps1`. The driver starts a chunk of 8 cases only after 60 s with no compiler and no other Half Sword running. It reruns SLOW (<65 fps) cases until every case has a counted run. SLOW runs are moved out of the results, so table.txt and table-fast.txt hold the same data.

- base-5FC64812: the installed dll 5FC64812 (zwpk9v ce96a40) with his ini as of 11:57Z (SHA1 4EB895BF), on copy WL1.
- tuned-dec13: branch dll c5207539 (F5C431B9, includes the dagger kind) with tuned-dec13.ini, on copy WL2. tuned-dec13.ini = his ini 4EB895BF + 27 `pose_kind_dagger_*` defaults (C92177AC) run through `apply_kind_notes.py notes-dec13.txt` (36 changes, SHA1 91F03EBC).
- min_pollaxe_2h is skipped in both: the rig's second hand never took the pollaxe.
- The test's "min" Willie sits a little above size 0: `Kind:` shows sword1h swing cap x0.85 where the min key is 0.8.
