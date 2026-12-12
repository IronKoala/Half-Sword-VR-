# 57ijhu r9: ride v3 (060fa24, TEST dll only) vs noride_ (pose_mount_arm_rides=0)

dll 060fa24 (built from the branch tip 074b51b1, which has no mod/ changes since 060fa24): SHA1 AF79F4AF, CRC DD5DD916. Not installed.
Copy H, master ini 0DAFF6F9 (checked again after). list-r9 -Fresh -Window offscreen twice: run a 06:07-06:15Z, run b 06:41-06:49Z.
Between the runs the script waited for other test copies' games to end. The wait lines were not logged (a script bug), but the
wait only continues while his own game runs or other test copies run, and the check for his game ran before each run.
Below 60 fps: only grip_twist_fist in run b (16 fps, mount_twist_l 62.6 FAIL); I re-ran it alone in run-slow/ at 06:53Z: 72 fps, 13/13 pass.
run-*/summary.txt has, per case: fails, every mount_off/mount_lag/mount_rides/held_r value, the goes-with series, worst drive and forearm
lines, comes-off lines, and flags (** lines) for: mount_off over 30 cm, drive/forearm lines over 45 deg, and free-air goes-with lines
over 5 cm (no pavise touch in the 1 s before). bash-lines/ holds the Body hit, Contact, Stab, drive, goes-with and Fist lines.

## The flagged items

- **Grip (fixed vs r7):** sm_grip_heavy_l passes both runs; the grip and held checks are 0.01-0.02 cm off (one 0.90 at B3).
  heavy_fingers passes both runs; while gripped the worst is 1.7 cm / 2.1 deg (r7: 20-25 cm / 53-66 deg).
  grip_twist_fist mount_off_l is 0.00-0.02 cm. While gripping, the goes-with lines stay at 1.4-1.7 cm with rides 0.3: no cycling.
- **mount_off over 30 cm:** only in the riding bashes.
  - bash_heavy_r run a: 152 cm (worst "on the right forearm 162.7 cm, 133.9 deg"); the shield came back (0.15 at the end).
  - bash_heavy_r run b: 151 cm, came back.
  - bash_light_r run a: 229 cm. The mod then released it: "comes off the right forearm (it was 3 m from him)".
    held_r was then 1 and the foe went 340 cm (FAIL). Note the order: mount_off_r was already 228.7 at 30.093 s, BEFORE the contact
    at 30.097 s. 0.12 s earlier it was 0.7 cm off. So the shield was 2.3 m from the drawn forearm before it touched him.
  - So 3 of 4 riding bash runs put the shield 1.5-2.3 m off, and 1 of 4 lost it. noride_: at most 39 cm, never lost (4 of 4).
- **Free-air goes-with over 5 cm:** bash_heavy_r run b, 2 lines (worst 35.9 cm / 45 deg, at 32.68 s, with no pavise touch in
  the second before). None in any other case.
- **Over 45 deg:** riding bashes only, 1-3 lines each (worst 133.9 deg). Grip cases: none.

## Bash numbers (foe cons before -> after, health after, foe_dist after 1 / 3 pushes, Body hits by the pavise)

| case | run a | run b |
|---|---|---|
| bash_heavy_r (ride) | 99 -> 0 KO, 77.5, 103 / 160, 7 of 16 | 95 -> 41, 94.0, 57 / 181, 3 of 10 |
| bash_light_r (ride) | 96 -> 30, 93.1, 187 / 340 FAIL, 6 of 7, pavise lost | 96 -> 29, 89.6, 64 / 36, 11 of 20 |
| noride_bash_heavy_r | 97 -> 47, 85.3, 91 / 61, 13 of 30 | 97 -> 29, 82.7, 60 / 60, 6 of 20 |
| noride_bash_light_r | 98 -> 49, 88.7, 63 / 52, 14 of 25 | 96 -> 86, 100, 83 / 134, 2 of 7 |

mount_lag_r while riding: 10-48 cm (rides 1.00). held_r = 0 at the end of every bash except the one that lost the pavise.
sm_two_hand_heavy_l and spawn_strapped_heavy pass both runs (fast swing 0.88 / 4.34 cm).
