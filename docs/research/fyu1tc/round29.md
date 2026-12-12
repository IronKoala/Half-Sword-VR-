# fyu1tc round 29: can the stuck speed be made to stay gone? (no install)

Built commit **0b6d2124**, main.dll SHA1 A60925F58ECBA8C1E9E25FB511F541F558250F79 (test only).
- Installed stays 0B4119A8.
- All 8 cases passed their own checks. Half Sword was not running.
- r29_vr_arm_teleport ran SLOW the first time (9.1 fps; no other game was running when I checked afterwards). I re-ran it alone at 71.7 fps, and its numbers below are from the re-run.
- r29_vr_arm_take_once ran at 66 fps.

## Answer

**No. Neither variant keeps the speed anywhere near flat's 2-4 cm/s, and the cut-off forearm and foot still drop.** Every forearm and foot hold still freezes right after the game makes it breakable.

**take + zero-once** (`hsvr.capsule_take 1` plus `hsvr.posed_zero_once`):
- Standing trace: reported pelvis 84, forearm 620, hand 593, foot 67 cm/s (real moves 1 / 57 / 86 / 7). Control (rounds 26 and 28): pelvis 96-99, forearm 590-637.
- Pelvis sinks 2.1 cm per frame between "after his tick" and "pose start"; the forearm drifts 11.7 cm. Control: 2.4 and 12.
- So one zeroing with the capsule move switched off does not stay gone. The speed is back at the control's size within the traced 1.5 s.
- One odd case: in r29_vr_arm_take_once the pelvis did not sink at all (0.0 cm) and the forearm drifted only 0.8 cm, but its reported speeds stayed high (pelvis 127, forearm 326). The foot and trace cases with the same switches sink normally. I cannot explain the difference from these logs. This case spawned at the same spot as r29_vr_trace_take_once, and it ran at 66 fps.

**teleport** (`hsvr.posed_teleport 1`; the "teleported in place" probe fires every frame):
- Standing trace: pelvis 94, forearm 580, hand 500, foot 76. Drift 2.2 / 10.9 cm.
- Practically the control.

**take + teleport:** pelvis 81, forearm 575, hand 504, foot 67. Drift 2.0 / 10.9 cm. Also practically the control.

**Cut-off parts** (cm from the stump; flat: forearm 21-23, foot 32-35):
- Forearm:
  - take + zero-once: 24, then 79, then 143-158
  - teleport: 24, then 103, then 138-142
  - take + teleport: 24, then 65, then 131-134
- Foot:
  - take + zero-once: 37, then 59-61
  - teleport: 37, then 56-57
- Hold force just before the game makes it breakable is forearm 63-140 and foot 274-315. Every case then **freezes** at t+0.230-0.235, at forearm 734-840 and foot 948-969.

## Per case

| case | switches | pelvis drift after his tick to pose start, dz cm (range) | forearm drift cm (range) | speed at pose start | reported / moved: pelvis, forearm, hand, foot | copy distance every ~0.5 s (cm) | hold force before breakable | freezes |
|---|---|---|---|---|---|---|---|---|
| r29_vr_arm_take_once | hsvr.capsule_take 1, hsvr.posed_zero_once | 0 (0..0) | 0.8 (0.1..3.7) | pelvis vz -124.1 (-153..-105), arm |v| 325.3 | 127/0 | 326/61 | 584/26 | 105/0 | 24,79,143,158,158 | lin 105 ang 283 | yes t+0.235, lin 734 ang 4661 |
| r29_vr_arm_take_teleport | hsvr.capsule_take 1, hsvr.posed_teleport 1 | -2.2 (-3..-2) | 6.8 (4.3..12.2) | pelvis vz -85.4 (-178..-73), arm |v| 324.2 | 89/0 | 325/53 | 591/37 | 69/2 | 24,65,134,131,133 | lin 63 ang 244 | yes t+0.230, lin 796 ang 4520 |
| r29_vr_arm_teleport (re-run) | hsvr.posed_teleport 1 | -2.4 (-3.2..-2) | 6.2 (3.2..12.8) | pelvis vz -98.8 (-190..-81), arm |v| 292.7 | 102/0 | 294/45 | 611/59 | 77/0 | 24,103,142,139,138 | lin 140 ang 652 | yes t+0.231, lin 840 ang 2151 |
| r29_vr_foot_take_once | hsvr.capsule_take 1, hsvr.posed_zero_once | -2.6 (-3.3..-1.9) | 10 (7.6..13.6) | pelvis vz -114.9 (-161..-66), arm |v| 546.8 | 118/0 | 545/24 | 584/33 | 87/0 | 37,60,59,60,61,61,61,61,61 | lin 274 ang 1513 | yes t+0.230, lin 969 ang 276 |
| r29_vr_foot_teleport | hsvr.posed_teleport 1 | -2.9 (-3.7..-2.2) | 12.4 (9.4..13.6) | pelvis vz -131.2 (-195..-87), arm |v| 649 | 134/1 | 649/54 | 596/56 | 99/6 | 37,56,57,57,56,56,56,56,56 | lin 315 ang 1725 | yes t+0.231, lin 948 ang 199 |
| r29_vr_trace_take_once | hsvr.capsule_take 1, hsvr.posed_zero_once | -2.1 (-3..-1.8) | 11.7 (9.1..16.1) | pelvis vz -78.9 (-180..-59), arm |v| 619.9 | 84/1 | 620/57 | 593/86 | 67/7 |  |  | - |
| r29_vr_trace_take_teleport | hsvr.capsule_take 1, hsvr.posed_teleport 1 | -2 (-3.3..-1.6) | 10.9 (8..17.5) | pelvis vz -74.1 (-185..-44), arm |v| 573.9 | 81/1 | 575/60 | 504/91 | 67/7 |  |  | - |
| r29_vr_trace_teleport | hsvr.posed_teleport 1 | -2.2 (-3.3..-1.9) | 10.9 (8.2..16.9) | pelvis vz -88.1 (-199..-62), arm |v| 579.2 | 94/1 | 580/60 | 500/91 | 76/7 |  |  | - |

## results
```
r29_vr_trace_take_once                   shared  pass      pass 1 fail 0   11 s spawn 433 708 fps 71.7
r29_vr_trace_teleport                    shared  pass      pass 1 fail 0   11 s spawn 923 927 fps 71.7
r29_vr_trace_take_teleport               shared  pass      pass 1 fail 0   11 s spawn 923 927 fps 71.7
r29_vr_foot_take_once                    shared  pass      pass 1 fail 0   11 s spawn 722 442 fps 71.9
r29_vr_foot_teleport                     shared  pass      pass 1 fail 0   12 s spawn 923 927 fps 71.7
r29_vr_arm_take_once                     shared  pass      pass 2 fail 0   14 s spawn 433 708 fps 66
r29_vr_arm_teleport                      shared  SLOW      pass 2 fail 0   13 s spawn 923 927 fps 9.1
r29_vr_arm_take_teleport                 shared  pass      pass 2 fail 0   10 s spawn 433 708 fps 71.7
SLOW (game below 65 fps, not counted): r29_vr_arm_teleport
r29_vr_arm_teleport                      shared  pass      pass 2 fail 0   10 s spawn 722 1001 fps 71.7
```
