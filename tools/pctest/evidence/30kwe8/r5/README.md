# 30kwe8 round 5: door + loose rock rig test of bf66815

Test dll: built from bf66815 (no mod source change since 54ee3b84, so the same dll as round 4), main.dll SHA1 021c946d42a6ee6ae162cf3b60596f16a13b0c33.
Run: run-suite.ps1 -List tools\pctest\cases\door-fist\list.txt -NoConfirm on test copy M (offscreen, one case per launch), 2026-12-14 06:57-07:02Z.
Files: <case>-extract.txt = every "Script:", "EXPECT", "Fist:", "Sweep (moving only)" and "Blocker: hit" line, verbatim. results.csv = suite summary.

| case | result | fist_hit_max | fist_waits_moving / fists_made |
|---|---|---|---|
| door_pat | pass 3/3 | 65.4 | waits 196 |
| door_pat_locked | pass 3/3 | 0 | waits 247 |
| door_pat_away | pass 2/2 | (not expected) | made 2 |
| door_pat_old | FAIL: fist_hit_max > 1000 | 176.4 | made 3 |
| prop_pat | pass 3/3 | 0 | waits 1 |
| prop_pat_away | pass 2/2 | (not expected) | made 3 |
| prop_pat_old | FAIL: fist_hit_max > 1000 | 0 | made 4 |

New-rule cases all pass: no fist thrown out of the door or the rock. The two old-rule cases fail only because the rig still can't
reproduce the Dec 13 throw (61k-77k): the door leaf takes hits of 5-56 and the rock logs no fist hit at all.
hand_to_scenery found the rock's part as "Mesh" in all three rock cases (no step fix needed). In prop_pat the right hand waited one
frame ("would be inside BP_Physical_Clutter_Spawner_C_..., which moves") and made its fist 40 ms later once the shake moved it clear.
In prop_pat_old the rock had rolled about 1.2 m from where it was spawned before the hand was put into it.
