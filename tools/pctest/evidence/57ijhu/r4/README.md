# 57ijhu r4: strapped shield locked like flat up to the arm's caps (bcbeccb) vs pose_mount_locked_cm=0 (Dec 11)

Build: bcbeccb7, Release, main.dll SHA1 `654a628f7fe6dfd651e6b910708f0d76a988c537` (private\main.dll.57ijhu-bcbeccb). Clean compile. Not installed.
Run: list-r4.txt -Fresh on copy H, master ini 0DAFF6F9 as before, 13:26-13:39Z; sm_two_hand_light_l was SLOW (64.3 fps) and re-run alone (light-rerun/, 71.4 fps).

**Caveat:** Matthew's own Half Sword (C:\Games\Steam\...\Half Sword) and SteamVR started at 13:27:46Z, during launch 1-2 of this run.
run-suite.ps1 -Copy did not stop for it (it checks his game only before starting), so launches 2-13 and the light re-run ran while he
played. The test games were offscreen; fps stayed 69-72 except the SLOW light launch. I stopped after that and did not re-run
sm_grip_heavy_l. A runner fix should re-check His-GameRuns between launches in -Copy mode.

## Results (summary.txt has every EXPECT line, the worst drive line and the drive / on-forearm series per case)

| case | pass/fail | key values |
|---|---|---|
| sm_two_hand_heavy_l | 22/0 pass | two_line_max 2.12 / 15.19 / 8.96; mount_off_l B3 0.02, two hands 0.01, static 0.01, slow 0.20, fast 3.44 |
| sm_two_hand_light_l | 19/0 (SLOW 64.3) | two_line_max 20.63 / 19.13 / 21.61; mount_off_l 0.02 / 0.02 / 0.60 / 3.27 |
| sm_two_hand_light_l re-run | 19/0 pass | two_line_max 3.40 / 7.82 / 22.08; mount_off_l 0.02 / 0.32 / 4.40 |
| two_hand_strapped | 20/0 pass | two_line_max 4.81 / 8.33 / 22.60; mount_off_l 0.005 / 0.06 / 3.55; beside_two 1 |
| bash_heavy_r | 15/1 FAIL (held_r) | foe_dist 80.0 -> 36.7 -> 36.7 / 36.7 -> 54.4 -> 185.2; mount_off_r 6.63 after 1st, 0.42 end; cons 95.4 -> 27.8; health 100 -> 80.6 |
| bash_light_r | 15/1 FAIL (held_r) | foe_dist 80.0 -> 36.8 -> 36.8 / 36.8 -> 76.9 -> 146.8; mount_off_r 3.96, 0.25; cons 95.7 -> 81.9; health 99.1 |
| spawn_strapped_heavy | 2/0 pass | mount_off_l 0.22 |
| grip_twist_fist | 12/1 FAIL | mount_twist_l **20.45** (<4) (r3 133.6); mount_off_l 0.02 throughout |
| sm_grip_heavy_l | 9/11 FAIL | B2 hand-over failed before the mount: "right grip squeezed 10.4 cm ... (13.5 by his drawn hand, held off it) ... (needs 10)"; so never strapped (mount_off_l -1) |
| sm_unmount_light_l | 12/0 pass | mount_off_l 0.02 / 0.01 |
| heavy_fingers | 18/0 pass | wrap 1 |
| old_sm_two_hand_heavy_l (cm=0) | 22/0 pass | two_line_max 1.90 / 18.35 / 11.73; mount_off_l 2.66 / 3.68 / 2.42 / 6.25 |
| old_bash_heavy_r (cm=0) | 15/1 FAIL (held_r) | foe_dist 80.0 -> 36.7 -> 87.6 -> 188.5; mount_off_r 8.50, 3.29; cons 96.1 -> 88.1; health 99.6 |
| old_bash_light_r (cm=0) | 15/1 FAIL (held_r) | foe_dist 80.0 -> 36.7 -> 83.2 -> 284.6; mount_off_r 2.88, 1.93; cons 96.5 -> 65.4; health 95.4 |

held_r = 0 fails in every bash case, old_ too: the right hand ends holding Weapon_Fists after the punches (not this change).

## Worst "on his arm's drive" line per case

- sm_two_hand_heavy_l: 4.5 cm / 16 deg off; pull 616340 x3 N/m (cap 6163 N), turn 2288.3 N m/rad (cap 79.9 N m); ... locked 1.00
- sm_two_hand_light_l: 4.1 cm / 8 deg; pull 418978 x3 (cap 4190 N), turn 1505.8 (cap 52.6); locked 1.00 (re-run: 2.9 cm / 3 deg)
- two_hand_strapped: 3.9 cm / 3 deg; locked 1.00
- bash_heavy_r: 7.5 cm / 13 deg; pull 1691/658/996 N/m (cap 5919 N), turn 90.1 (cap 76.3); locked 0.00 (in contact)
- bash_light_r: 1.9 cm / 1 deg; locked 1.00
- spawn_strapped_heavy: 0.4 cm / 1 deg; locked 1.00
- grip_twist_fist 1.9 / 2, sm_unmount_light_l 1.9 / 2, sm_grip_heavy_l 0.8 / 1, heavy_fingers 0.3 / 0 (all locked 1.00)
- old_sm_two_hand_heavy_l: 10.6 cm / 16 deg; pull 1658/700/800 N/m, turn 58.3; locked 0.00
- old_bash_heavy_r: 20.5 cm / 6 deg; old_bash_light_r: 7.4 cm / 0 deg (locked 0.00)

## Contact and hits (bash)

| case | pavise Contact lines | Body hit lines | foe cons before -> after 3 | foe health after 3 | max foe_dist |
|---|---|---|---|---|---|
| bash_heavy_r | 3 | **101** | 95.4 -> 27.8 | 80.6 | 185.2 |
| old_bash_heavy_r | 1 | 6 | 96.1 -> 88.1 | 99.6 | 188.5 |
| bash_light_r | 1 | 9 | 95.7 -> 81.9 | 99.1 | 146.8 |
| old_bash_light_r | 1 | 14 | 96.5 -> 65.4 | 95.4 | 284.6 |

First heavy hit: `31.609 Body hit: ... last hit impulse 171, health 100.0 -> 96.7, consciousness 95 -> 89, ... by Shield_Pavise_Heavy_C_2147481733.Pavise`.
**Flags:** old_bash_light_r threw the foe 2.85 m (> 2.5 m; cm=0 path). The locked heavy bash still gives many more body hits (101 vs 6) and a much
bigger consciousness drop (95 -> 28 vs 96 -> 88), though far below r3's knock-out.

## Drift / oscillation

No standing-still drift: spawn_strapped_heavy drive 0.0 -> 0.4 -> 0.3 -> 0.4 cm, on the forearm 0.3-0.4 cm. In the swings the locked runs
peak at 4-6 cm and return to 0.0 by the case's end (series in summary.txt); no growing oscillation in any case.

## Files

results.csv, run.txt, list.txt, summary.txt; expects/<case>.txt; pavise-lines/<case>.txt; light-rerun/ (results, run.txt, summary, expects, pavise-lines). No full logs.
