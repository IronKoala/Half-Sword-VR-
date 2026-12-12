# 57ijhu r6: pavise lock held while touching a foe (fd80ee4) vs eased (ease_, =fc3360d) vs no lock (old_)

dll fd80ee4 (SHA1 0814857B, CRC AF2DB534), copy H, master ini 0DAFF6F9 (checked again after), list-r6 -Fresh three times
(16:07-16:22Z). No other test games were running and every case ran at 69 fps or more. run-*/summary.txt has, per case: fails, mount_off,
worst drive and forearm lines, foe_dist series, foe cons/health before -> after, Body hit count (by the pavise) and
biggest impulse. bash-lines/ holds the Body hit, Contact, drive and EXPECT lines.

## Bash: foe consciousness before -> after (health after)

| case | run a | run b | run c |
|---|---|---|---|
| bash_heavy_r (locked in contact) | 95 -> 0 KO (0.0) | 95 -> 0 KO (14.4) | 97 -> 0 KO (0.0) |
| bash_light_r (locked in contact) | 97 -> 0 KO (8.2) | 91 -> 0 KO (17.7) | 97 -> 0 KO (0.0) |
| ease_bash_heavy_r | 99 -> 84 (95.5) | 98 -> 50 (87.5) | 100 -> 74 (93.0), foe 343 cm |
| ease_bash_light_r | 96 -> 82 (98.3) | 96 -> 39 (75.6) | 96 -> 76 (96.5), foe 307 cm |
| old_bash_heavy_r | 97 -> 30 (82.8) | 99 -> 39 (84.6) | 97 -> 53 (89.1) |

With the lock held in contact, the FIRST bash alone takes the foe from about 98 to 0-21 health in 0.2-0.4 s.
One continuous press registers a Body hit about every frame (14 ms), each costing 2-46 health (run b heavy 29.10-29.47 s;
run a heavy 29.04-29.33 s; run c light 28.99-29.28 s). The hundreds of later hits (404, 386, 447) are the
knocked-out foe's own body or the floor, at 0-1 health each.
Pavise placement while locked in contact: the angle stays at 0-1 deg, but the distance stretches up to 12-22 cm at the pull cap
(heavy, runs b/c). Eased and no-lock cases: up to 15-37 cm and 6-26 deg.
held_r = 0 fails in almost every bash case, in all three modes (seen since r4).

## sm_two_hand_heavy_l
Fast-swing mount_off_l 3.78 / 11.99 (FAIL, limit 8) / 2.57. The drive was locked 1.00 throughout; the worst drive line was 4.6 cm / 4 deg.
