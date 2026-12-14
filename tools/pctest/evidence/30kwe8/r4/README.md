# 30kwe8 round 4: unlocked-door rig test of 54ee3b84

Test dll: built from 54ee3b84, main.dll SHA1 021c946d42a6ee6ae162cf3b60596f16a13b0c33.
Run: run-suite.ps1 -List tools\pctest\cases\door-fist\list.txt on a test copy (offscreen, one case per launch), 2026-12-14 ~06:50-06:53Z.
Files: <case>-extract.txt = every "Script:", "EXPECT", "Fist:", "Sweep (moving only)" and "Blocker: hit other BP_Door" line, verbatim. results.csv = suite summary.

| case | result | fist_hit_max |
|---|---|---|
| door_pat | pass 3/3 (waits 22) | 69.3 |
| door_pat_locked | pass 3/3 | (not expected) |
| door_pat_away | pass 2/2 | (not expected) |
| door_pat_old | FAIL: fist_hit_max > 1000 | 82.1 |

actor_call "Event Unlock Door" was called on 1 of 1, but the leaf still logs "simulating 0" afterwards: the door never became unlocked-and-simulating,
so the old-rule throw could not be reproduced.
