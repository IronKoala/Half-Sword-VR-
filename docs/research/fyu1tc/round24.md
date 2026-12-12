# fyu1tc round 24: posed bodies start from rest - NOT installed

Built commit **fac5c957**, main.dll SHA1 86CF2734AE43ABFB2FE627B198B4CD3CE793CEF0.
- Installed before and after: 0B4119A8, as expected. **Not installed: the gate failed.**
- All 11 cases passed their own checks at 70.7-71.8 fps. Half Sword was not running.

## Answer

**The fix does not change the reported speed.** With the fix on, standing still, his bodies still report the same speeds they don't move at:
- pelvis 99 cm/s (moves 1)
- forearm 639 (moves 57)
- right hand 605 (moves 85)
- foot 77 (moves 7)

The control with `hsvr.posed_rest 0` reads pelvis 100, forearm 652, hand 598, foot 77, which is the same.

So either the reset never runs while he stands, or the speed is put back every tick. The mod's reset only runs when the mod switches his physics off. Nothing logs when that happens, so this round cannot tell which. Zeroing the speed once does not stick.

**The cut-off forearm and foot still drop:**
- Forearm: 24 cm at the cut, 77-124 at 0.5 s, 134-160 after.
- Foot: 37, then 56 cm and stays there.

Flat (rounds 19-21) keeps them at 21-23 cm and 32-35 cm. The thigh and calf copies stay near the stump as before (thigh 8-54 cm, calf 28-38 cm).

**The hold force, before and after the game makes it breakable (t+0.221-0.222):**
- Forearm: lin 43-93 just before. That is about flat's level (rounds 21-22: 13-79). It jumps to lin 799-1026 at the first tick after, then freezes there (t+0.229-0.230), so the hold has stopped acting.
- Foot: lin 280 before, then 927 and frozen.
- Thigh and calf: no freeze.
- `broken` reads 0 throughout, as before.

This changes the round 22 reading. The forearm hold is not heavily loaded before the game makes it breakable: its force is in flat's range. The big number appears in the tick right after the call. So the call itself, or what the engine does to the joint when breaking is switched on, comes with the spike in VR.

Gate (step 4):
- Every case passed: yes.
- pelvis_abs_z never below -5: yes (min 13.9).
- Reported speed matches motion: **no**.
- Forearm and foot within ~45 cm through 1.5 s: **no**.

So: not installed.

## Body trace: reported speed vs real move, averaged over 1.5 s (cm/s)

| case | pelvis | left forearm | right hand | right foot |
|---|---|---|---|---|
| r24_vr_body_trace | reported 99 / moved 1 | reported 639 / moved 57 | reported 605 / moved 85 | reported 77 / moved 7 |
| r24_vr_body_trace_old | reported 100 / moved 1 | reported 652 / moved 58 | reported 598 / moved 70 | reported 77 / moved 7 |
| r24_vrcut_body_trace | reported 110 / moved 1 | reported 239 / moved 31 | reported 623 / moved 90 | reported 97 / moved 7 |

## Cut cases

| case | copy distance from stump every ~0.5 s (cm) | hold force just before breakable | breakable at | force freezes | broken (every 0.5 s) | min pelvis_abs_z |
|---|---|---|---|---|---|---|
| r24_vr_arm_cut_1 | 24, 77, 138, 134, 135 | lin 43 ang 326 | t+0.221 | t+0.229 at lin 799 ang 3235 | 00000 | - |
| r24_vr_arm_cut_2 | 24, 109, 149, 146, 149 | lin 64 ang 318 | t+0.221 | t+0.230 at lin 1026 ang 1875 | 00000 | - |
| r24_vr_foot_cut | 37, 56, 56, 56, 56, 56, 56, 56, 56 | lin 280 ang 1728 | t+0.221 | t+0.230 at lin 927 ang 439 | 000000000 | - |
| r24_vr_ko_capsule |  |  | - | - |  | 28.1 |
| r24_vr_thigh_1 | 9, 8, 8, 25, 44, 30, 34, 34, 35, 36 | lin 185 ang 2617 | t+0.221 | never | 0000000000 | 13.9 |
| r24_vr_thigh_2 | 9, 8, 18, 54, 52, 50, 44, 39, 33, 27 | lin 505 ang 7916 | t+0.222 | never | 0000000000 | 21.1 |
| r3_vr_legs_low2 |  |  | - | - |  | - |
| r6_vr_calf_cut_1 | 38, 33, 33, 33, 31, 32, 28, 28, 29, 32 | lin 35 ang 457 | t+0.222 | never | 0000000000 | - |

## results
```
r24_vr_body_trace                        shared  pass      pass 1 fail 0   11 s spawn 722 1001 fps 71.7
r24_vr_body_trace_old                    shared  pass      pass 1 fail 0   11 s spawn 433 708 fps 71.7
r24_vrcut_body_trace                     shared  pass      pass 1 fail 0   11 s spawn 722 442 fps 71.5
r24_vr_foot_cut                          shared  pass      pass 1 fail 0   12 s spawn 482 958 fps 71.4
r24_vr_thigh_1                           shared  pass      pass 488 fail 0   25 s spawn 433 708 fps 70.9
r24_vr_thigh_2                           shared  pass      pass 488 fail 0   30 s spawn 1010 708 fps 71.8
r6_vr_calf_cut_1                         shared  pass      pass 256 fail 0   59 s spawn 482 958 fps 70.7
r24_vr_ko_capsule                        shared  pass      pass 231 fail 0   17 s spawn 923 927 fps 71.7
r3_vr_legs_low2                          shared  pass      pass 264 fail 0   53 s spawn 945 490 fps 71.3
r24_vr_arm_cut_1                         shared  pass      pass 2 fail 0   10 s spawn 433 708 fps 71.5
r24_vr_arm_cut_2                         shared  pass      pass 2 fail 0   10 s spawn 923 927 fps 71.5
```
