# 30kwe8 round 2: door-fist rig test of 2d3fe72

Test dll: built from 2d3fe72, main.dll SHA1 f53ea9b0345f0612d8c07560cbd8425c4aa6efe1.
Run: run-suite.ps1 -List tools\pctest\cases\door-fist\list.txt on a test copy (offscreen, one case per launch), 2026-12-14 ~06:36-06:38Z.
Files: <case>-extract.txt = every "Script:", "EXPECT", "Fist:" and "Blocker: hit other BP_Door" line of that case's HalfSwordVR.log, verbatim
(the "Fist trace" lines are left out). results.csv = the suite's summary. Full logs stay on the PC (C:\dev\hsvr-30kwe8-out\r2).

| case | result |
|---|---|
| door_pat (new rule, hand 3 cm in the leaf) | FAIL: fists_made 2 (want 0), fist_waits_moving 0 (want > 0) |
| door_pat_away (hand 40 cm off) | pass: fists_made 2 |
| door_pat_old (pose_fist_clear_moving=0) | pass: fists_made 2 |
