# 57ijhu r8: ride reverted, no slap fist on a strapped arm kept (2876f20)

dll 2876f20 (SHA1 F9BDABF3, CRC 5509A56A). `git diff fc3360d 2876f20 -- mod/` is only the no-slap change in dllmain.cpp (9+/2-).
Copy H, master ini 0DAFF6F9 (checked again after), list-r8 -Fresh -Window offscreen twice (05:23-05:33Z).
No other test games were running and every case ran at 69-72 fps, so none needed a re-run. His game and SteamVR were closed.

**All 10 cases pass (both runs, 0 fails).**

| case | run a | run b |
|---|---|---|
| bash_heavy_r | 16/16; held_r end 0; mount_off_r 4.06/5.90; foe 96->43 cons, health 85, dist 82/65 | 16/16; held_r 0; mount_off_r 3.94/0.19; foe 97->80, health 95, dist 81/197 |
| bash_light_r | 16/16; held_r 0; mount_off_r 2.23/0.05; foe 95->36, health 84, dist 87/96 | 16/16; held_r 0; mount_off_r 1.92/0.05; foe 99->49, health 87, dist 70/82 |
| sm_grip_heavy_l | 19/19; grip/held mount_off_l 0.01-0.03 | 19/19; 0.01-0.03 |
| sm_two_hand_heavy_l | 22/22; fast swing 2.38 | 22/22; fast swing 2.77 |
| heavy_fingers | 18/18; worst gripped 1.8 cm / 2 deg | 18/18; same |

held_r = 0 at the end of every bash: the first time since r4. Each bash case logs "Fist: right hand no slap (... a shield is
strapped on that forearm)" 3 times. (held_r = 1 in sm_two_hand_heavy_l is the right hand's intended two-hand grip.)
Worst pavise lines in the bashes: 16.6 cm / 7.9 deg (heavy a) and 15.2 cm / 9 deg (light b) while touching the foe, the eased fc3360d behaviour.
