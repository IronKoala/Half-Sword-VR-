# 57ijhu r5b: lock on vs off (old_), list-r5 twice

dll 654A628F (bcbeccb), copy H, master ini 0DAFF6F9 (lock on by default; old_ cases add pose_mount_locked_cm=0).
Copy H's ini was checked again after the runs: still 0DAFF6F9.

- `invalid-lock-off/`: the first two runs. They are NOT valid. An earlier stopped run left H's ini with
  pose_mount_locked_cm=0 ("RESTORE PENDING ... nothing restored"), and the runner took that as master,
  so every case ran with the lock off (no `locked 1` drive lines). Kept only for the record.
  H was restored from the r5b master backup before the valid runs (dirty files kept in
  C:\HSTest\H\backup-2026-12-11T1510Z-dirty-after-r5\).
- `run-c-a/`, `run-c-b/`: the valid runs (15:15-15:28Z). The other test copies F, G and E were running
  throughout (I waited 30 min first). Only old_grip_twist_fist in run a was SLOW (62.1 fps); I re-ran it alone at 15:29Z in `run-c-slow/`, with no other games running: 71.7 fps, 13/13 pass.
  Lock confirmed: the on-cases have `pull 418978` (light) / `591919` (heavy) and `locked 1.00` lines,
  and the old_ cases show only `locked 0.00`.

Each run folder has results.csv, run.txt, summary.txt, expects/ (all EXPECT lines),
twist-window/ (hand_roll to 1 s after squeeze: Wrist/Pavise lines) and bash-lines/ (Body hit, Contact, drive lines).

## Twist (mount_twist_l, needs < 4)

| case | run a | run b |
|---|---|---|
| grip_twist_fist (lock on) | 81.27 FAIL | 0.00 pass |
| old_grip_twist_fist (off) | 37.41 FAIL (SLOW) | 45.88 FAIL |
| old_grip_twist_fist (off), alone | 0.00 pass | |

The two lock-on runs print the same Wrist/Pavise lines: fist turned 73 deg onto the top handle,
wrist locked (bend 37, twist 67, forearm keeps 34), drive 0.2-0.3 cm / 0 deg off, locked 1,
and "on the left forearm 0.2/0.3 cm, 0.0 deg off its place". Even so, they measure 81 and 0.
In every twist run (both modes) the body yaws about 80 deg (about -67 to +15 off the view) within 1 s of the squeeze.
The alone off-run also measured 0.00, with the drive at 1.1 cm / 0 deg, locked 0, and the forearm 1.0 cm / 0.2 deg off.
So twist passes or fails in both modes. My reading: mount_twist_l is not the shield's angle on the forearm, which reads 0 deg in both runs.

## Bash (lock on vs old_)

| case | run | cons before -> after | health after | dist after 1st / after 3 | hits (by pavise) | max impulse |
|---|---|---|---|---|---|---|
| bash_heavy_r | a | 95.8 -> 10.2 | 77.6 | 63.6 / 56.5 | 27 (17) | 890 |
| bash_heavy_r | b | 96.5 -> 59.3 | 90.4 | 63.9 / 79.7 | 12 (7) | 586 |
| old_bash_heavy_r | a | 95.0 -> 58.0 | 91.5 | 73.7 / 268.5 | 15 (4) | 478 |
| old_bash_heavy_r | b | 96.9 -> 35.3 | 84.4 | 52.6 / 76.4 | 15 (6) | 928 |
| bash_light_r | a | 95.7 -> 45.2 | 90.7 | 70.4 / 192.3 | 16 (8) | 660 |
| bash_light_r | b | 96.8 -> 67.7 | 97.8 | 66.8 / 250.6 | 10 (6) | 706 |
| old_bash_light_r | a | 96.1 -> 81.3 | 99.1 | 78.7 / 128.5 | 8 (1) | 616 |
| old_bash_light_r | b | 97.1 -> 82.3 | 96.3 | 45.0 / 161.4 | 13 (1) | 737 |

In the lock-on cases the drive is locked (pull 591919/418978 N/m, 0-0.8 cm off) only until the punching starts.
From the first touch ("Contact: ... flat's own spring while they touch"), the drive lines show the
old ~1400-8000 N/m spring with 4-19 cm off and `locked 0.00` (heavy), or they switch between the two (light).
So during the hits the lock is mostly off in both modes. Heavy run-to-run spread (cons after 10 vs 59) is bigger than on-vs-off.
held_r=0 fails in bash_light_r and old_bash_heavy_r (both runs) and passes in the other two, so it is not tied to the lock.

## sm_grip_heavy_l

run b: 19/19 pass. run a: 9 pass, 11 fail. Every fail follows from a missed B2 hand-over. At the squeeze (42.22 s) the body
yawed from 95 to 20 deg within 0.5 s (view stayed at 90), so the right hand was 14.7 cm from the strap ("needs 10")
and "nothing to grab". The pavise then went onto the right forearm when the left hand opened. r4's miss was 0.4 cm;
this one is the body turn.
