# 57ijhu r7: drawn forearm rides a pushed strapped shield (81de23f, pose_mount_arm_rides=1) vs noride_ (=0, = installed fc3360d)

dll 81de23f (SHA1 87247412, CRC BD21F7B7), copy H, master ini 0DAFF6F9 (no stale pose_mount_locked/rides keys; checked again after),
list-r7 -Fresh -Window offscreen twice: run a 04:11-04:20Z, run b 04:30-04:39Z. His game and SteamVR were closed throughout.
Run b ran alongside test copies J, A and K. Six cases were SLOW (30-65 fps): run a sm_grip_heavy_l and grip_twist_fist, run b bash_heavy_r, bash_light_r and sm_grip_heavy_l.
I re-ran those four cases once more at 05:10-05:13Z in `run-slow/`, at 71-72 fps; one other test copy (J) was running at the start.
run-*/summary.txt has, per case: fails, every mount_off/mount_lag/mount_rides/held_r value, worst drive, forearm and
"goes with" lines, the "goes with" cm series, no-slap lines, foe_dist series, foe cons/health, and Body hits.
bash-lines/ also holds the goes-with and Fist lines.

## Findings

1. **The pavise comes off the forearm in 2 of 4 riding bash runs** (bash_heavy_r run a, bash_light_r run b).
   On the third push the strapped shield hit the foe's head (Stab impulse 3802 / 2034). In the next tick it was 274 / 164 cm
   off the drawn forearm, while the player did not move. The mod then released it
   ("Pavise: ... comes off the right forearm (it was 3 m from him)"). After that held_r = 1 (the slap fist), and the foe went
   503 / 363 cm (fails foe_dist < 300). noride_ never dropped it (4 of 4).
   Alone re-run (run-slow, 72 fps): bash_heavy_r flung it 209 cm / 43 deg off the forearm at the third push. It stayed strapped
   and came back to 0.18 cm, but the foe went 338 cm (FAIL). bash_light_r passed 25/25 (foe 78 cm).
   So in 3 of 5 riding bash runs the shield was flung 1.4-3 m off the forearm.
2. **Gripping the handle now pulls the shield well off its place, and the arm fights it while still.**
   - sm_grip_heavy_l: grip mount_off_l 19.7 / 23.4 / 23.8 (alone) cm (FAIL < 4) in all three runs, so the fps is not the cause; r5b (no ride) was 0.01.
   - grip_twist_fist: mount_off_l 16 cm at the end; worst "on the left forearm 16.3 cm, 57 deg (gripped)".
   - heavy_fingers (passes): for as long as the fist holds the handle, with the hand still, the shield sits 20-25 cm / 53-66 deg
     off its place. The "goes with" line switches between about 1 cm (ride 0.0-0.5) and about 10-11 cm (ride 1.00) every 0.25-0.5 s.
     It does not grow; it repeats until the hand opens, and then the shield is back at 0.0 cm / 0 deg.
     This is the runaway pattern: the ride cycling while the arm is still. Up to 18 drive/forearm lines over 45 deg per run.
3. **Bash while riding:** mount_lag_r 11-30 cm in contact (rides 1.00). mount_off_r at the checks was 3-22 cm (noride_ 0.5-40).
   Foe outcomes are in the table below.
4. **No slap fist on a strapped arm works:** each bash case logs "Fist: right hand no slap (... a shield is strapped on that
   forearm)" 3 times. held_r stays 0 in every bash run except the two where the pavise came off.
5. sm_two_hand_heavy_l and spawn_strapped_heavy pass in both runs (fast swing 2.99 / 3.31 cm).

| case | run | foe cons before -> after | health after | foe_dist after 3 | hits (by pavise) | biggest impulse |
|---|---|---|---|---|---|---|
| bash_heavy_r | a | 95 -> 0 | 92.0 | 503 | 10 (8) | 473 |
| bash_heavy_r | b | 95 -> 29 | 93.4 | 94 | 11 (6) | 462 |
| bash_light_r | a | 96 -> 24 | 92.0 | 157 | 11 (2) | 672 |
| bash_light_r | b | 99 -> 25 | 90.0 | 363 | 16 (13) | 376 |
| noride_bash_heavy_r | a | 97 -> 37 | 82.5 | 53 | 25 (10) | 1500 |
| noride_bash_heavy_r | b | 99 -> 0 | 69.0 | 114 | 19 (9) | 415 |
| noride_bash_light_r | a | 98 -> 78 | 99.4 | 181 | 8 (1) | 944 |
| noride_bash_light_r | b | 95 -> 0 | 79.4 | 26 | 269 (29) | 1500 |

grip_twist_fist mount_twist_l 29.7 / 30.9 (FAIL); this measure was already shown unreliable in r5b.
