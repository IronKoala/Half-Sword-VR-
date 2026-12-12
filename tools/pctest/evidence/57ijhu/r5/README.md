# 57ijhu r5: lock on vs off, twist / bash / grip, 2 runs planned (Dec 11) - STOPPED, runner false positive

dll 654a628f (bcbeccb), runner at e9bcbce (3163d21's "his game" stop), copy H, master ini 0DAFF6F9. His own game was not running
(checked before each run: no Half Sword outside C:\HSTest, no vrserver).

## What happened

- run-a (14:12Z): stopped before its first case: `RUN ERROR: HIS GAME started mid-run: HalfSwordUE5-Win64-Shipping.exe pid 53864 (); stopping`.
- run-b: ran 5 of 7 cases, then `RUN ERROR: HIS GAME started mid-run: HalfSwordUE5-Win64-Shipping.exe pid 53164 (); stopping`.
- pid 53164 is **C:\HSTest\pjl86y\...\HalfSwordUE5-Win64-Shipping.exe -RenderOffScreen**, another session's test copy, started 14:19:15Z.
  The path in the message is empty: Win32_Process gives no ExecutablePath for a game that has only just started, and 3163d21's check
  `-not ($p.ExecutablePath -and $p.ExecutablePath -like "C:\HSTest\*")` counts an empty path as his game. Not his game: a false positive.
  Fix: when ExecutablePath is empty, read the path again (Get-Process -Id .Path, or CommandLine) or wait a second before deciding.
- run-b's 5 cases were all SLOW (min fps 39, 37.6, 14.8, 36.9, 7.1): three other test copies (C, pjl86y, F) were running at the same
  time. Their numbers are below but do not count.

## run-b (SLOW, not counted)

| case | pass/fail | values |
|---|---|---|
| grip_twist_fist (lock on) | 13/0 | mount_twist_l 0.00005 |
| bash_heavy_r (on) | 15/1 (held_r) | foe_dist 80.0 -> 33.1 -> 33.1 / 33.1 -> 67.3 -> 132.5; mount_off_r 9.4, 1.1; cons 97.9 -> 19.9; health 74.7; 260 Body hit lines, 1 Contact |
| bash_light_r (on) | 15/1 (held_r) | foe_dist 80.1 -> 36.7 -> 73.3 -> 223.1; mount_off_r 5.0, 2.8; cons 97.1 -> 77.6; health 95.3; 9 Body hit, 2 Contact |
| sm_grip_heavy_l (on) | 19/0 | strap hand-over passed this time; mount_off_l 0.04 / 2.95 / 0.03 / 0.02 / 0.01 / 0.06 |
| old_grip_twist_fist (off) | 13/0 | mount_twist_l 0.00006 |
| old_bash_heavy_r, old_bash_light_r | not run (stop) | |

## Twist window (twist-window/)

hand_roll 0 40 to 1 s after the squeeze. In all three logs (r5b on, r5b off, r4 on at 72 fps) the same lines: the shield slides 3.0-4.2 cm along
the arm to the top handle (eased), "Wrist: left fist turned 73-74 deg onto the line of the handle", "Wrist: left wrist locked to its forearm and
the shield (bend 37 deg off the forearm, twist 67 deg into it; the forearm keeps its 34)", drive 0.4-1.9 cm / 0-2 deg, "on the left forearm"
0.5-1.7 cm / 0.0-2.1 deg. r4 (72 fps, lock on) measured mount_twist_l 20.45 while the shield was only 2.1 deg off its place on the forearm;
r5b on and off (slow) measured ~0. So the 20 deg is not the shield turning on the forearm; with only one 72-fps sample it is not yet clear
whether it depends on the lock or on frame rate. Needs the A/B at full fps.

## Files

run-a/run.txt; run-b/: results.csv, run.txt, expects/, lines-<case>.txt (Pavise, Contact, Body hit, Wrist, script, EXPECT), twist-window/
(r5b grip_twist_fist, old_grip_twist_fist, and r4's 72-fps grip_twist_fist for comparison).
