# 30kwe8 round 3: door-fist rig test of 3a9e1f80 (Movable parts count, sweep logged)

Test dll: built from 3a9e1f80, main.dll SHA1 54e7eafef4f1c14d0c2c48768dfec04b5b469592.
Run: run-suite.ps1 -List tools\pctest\cases\door-fist\list.txt on a test copy (offscreen, one case per launch), 2026-12-14 ~06:47Z.
Files: <case>-extract.txt = every "Script:", "EXPECT", "Fist:", "Sweep (moving only)" and "Blocker: hit other BP_Door" line, verbatim. results.csv = suite summary.

| case | result |
|---|---|
| door_pat | FAIL 1 of 3: fist_waits_moving 16 (pass), fists_made 2 (want 0): both fists made at 31.95 s once the shake took the balls clear, then the shake drove them back into the leaf (21 door hits, impulse 2-62) |
| door_pat_away | pass: fists_made 2, 0 door hits |
| door_pat_old | pass: fists_made 2, 23 door hits |
