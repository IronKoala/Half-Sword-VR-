# fyu1tc round 34: the fix (posed bodies told every frame they don't simulate): tested and INSTALLED

Built tip **39065391**, main.dll SHA1 104E216E4CB4078BF33C09BE00E9E4B241432396. It contains the latest installed branch (57ijhu).

**Installed 2026-12-12 15:40Z** over 0B4119A8. The ini is unchanged (2C169D51). The dll, ini and save are backed up in the private folder as backup-2026-12-12T154023Z-install-fyu1tc-39065391.

Test conditions:
- Matthew's Half Sword was open from about 14:33Z, and SteamVR until 15:26Z, so the tests waited for both to close.
- A first try stopped itself because SteamVR was still open; nothing ran.
- All 15 cases passed.
- Two leg cases ran below 65 fps in the suite: calf cut 37.5 and legs-low 60.3. Run again alone, both passed at 71.1 and 71.5 fps.

## Gate

| check | result |
|---|---|
| every case passes its checks | yes, 15/15 (the 2 slow ones re-run alone: pass) |
| no pelvis_abs_z below -5 | lowest 14.3 (knockout) |
| lock case speeds under ~20 cm/s standing | pelvis 0, foot 0, forearm 0 reported, every sample |
| foot copies within ~45 cm of the stump through 2 s | 37 to 39 cm through 4 s, both runs |
| fps not lower than round 31 by more than 1 | trace and cut cases 71.6-71.8 now vs 71.5-71.8 in round 31 |

## Reported vs real speed (standing, 1.5 s trace, 108 samples each)

"Reported" is the physics speed of the body. "Real" is how far it actually moved between frames.

| case | body | reported median / max | real median / max | simulating flag |
|---|---|---|---|---|
| lock (the fix) | pelvis | 0 / 0 | 0 / 0 | 0 in all samples |
| lock | forearm | 0 / 0 | 24 / 129 (the hand track moving it) | 0 |
| lock | right foot | 0 / 0 | 0 / 0 | 0 |
| nolock (control) | pelvis | 0 / 0 | 0 / 3 | 0 |
| nolock | forearm | 0 / 0 | 23 / 143 | 0 |
| nolock | right foot | 0 / 0 | 0 / 23 | 0 |

Before the fix (round 23, VR), these were pelvis about 100, foot 75 and forearm 600 reported, against about 2-4 for flat.

**The control did not bring the old speed back.**
- The control case starts with the lock on and only switches it off 15 s into the room, after the lock had run for those 15 s.
- Once broken, the fake speed did not come back on its own in the remaining time.
- That fits round 33's best suspect: a state that keeps itself going once it starts, and stays gone once broken until something starts it again (a spawn, a rescale, a ragdoll).
- So this run does not show the old behaviour. To see it, the control would need the lock off from the start.

At the moment the legs give way (thigh, calf and knockout cases), the pelvis now hands over to the game's falling body at speed **0**. Before, it handed over at about 95-115 cm/s downward (round 16: -113, -113, -94; round 24 calf: -61).

## Cut cases: copy distance from the stump and the hold

Copy distance is measured at the cut-off part's own bone (foot or forearm). The hold force is the game's joint between the cut-off copy and his stump, read about every 0.5 s.

| case | 0 s | 0.5 s | 1.0 s | 1.5 s | 2.0 s | 4 s | hold force | broke? |
|---|---|---|---|---|---|---|---|---|
| foot cut 1 | 37 | 39 | 39 | 39 | 39 | 39 | lin 10 ang 28 throughout | no |
| foot cut 2 | 37 | 39 | 39 | 39 | 39 | 39 | lin 10 ang 28 throughout | no |
| forearm cut 1 | 24 | 27 | **162** | 172 | 174 | - | lin 12 at 0.5 s, then lin 720 ang 17322, frozen | yes, between t+0.62 and t+0.68 |
| forearm cut 2 | 24 | 27 | 27 | 27 | 27 | - | lin 11-12 throughout | no |
| forearm cut 3 | 24 | 27 | 27 | 27 | 27 | - | lin 12 throughout | no |

The foot now hangs like flat's in both runs. Before the fix (round 26 and earlier) the foot copy dropped to the floor.

The forearm held in 2 of 3 runs.

**Forearm cut 1, what happened just before the break:**
- At t+0.620 the copy's parts were moving slowly: upper arm 105, forearm 23, hand 91 cm/s. By t+0.675 they moved at 331 / 309 / 245 cm/s, heading away from his body. They were on the floor by t+1.0.
- **His arm did not swing fast this time.** His stump forearm moved at most 1.9 cm a frame between t+0.1 and t+1.0. Run 2, which held, had faster moves of up to 2.8 cm a frame.
- His stump forearm body stayed in place with speed 0 every frame.
- So round 32's idea that a fast arm swing yanks the copy off does not explain this run.
- One thing seen: at t+0.62 the copy's hand was about 6 cm from the centre of his left thigh body, so they may have touched. But in the two runs that held, the copy's hand also came within 5-8 cm of that thigh.
- No other log line marks that moment: no grab, no hit. The right hand held its weapon as usual.
- **The cause is not found.** Per the queue, this does not block the install.

## Leg cases vs earlier rounds

| case | now | earlier |
|---|---|---|
| thigh 1 | pelvis_abs_z min 14.5; game Fallen 1.3 s after his legs gave way; pelvis speed at handover 0 | r16: min 22.2, Fallen 1.3 s, handover -113 |
| thigh 2 | min 26.0; Fallen 1.4 s; handover 0 | r16: min 21.5, Fallen 1.3 s, handover -113 |
| knockout (capsule) | min 14.3; Fallen first seen at t+3.55; handover 0 | r16: min 13.7, Fallen at t+3.3, handover -94 |
| calf cut | head_z min -66.9, pelvis_z min -63.5; Fallen 3.9 s; handover 0. Alone: -69.8 / -63.7, 4.0 s | r24: -64.2 / -64.2, Fallen 4.1 s, handover -61 |
| legs low | head_z min 75.2, pelvis_z min 16.4; posed again at t+2 (he stays up). Alone: 75.0 / 16.4 | r24: 75.1 / 16.4 |
| thigh get-up | head_z min -70.7, pelvis_z min -64.3; Fallen from t+2 to the end (t+44); not posed again; Get Up Rate 0 throughout | only run before in round 4, an old build (not comparable) |

- The thigh, calf and knockout cases fall the same way and at the same times as before. The only difference is that he hands over with no stored downward speed.
- In the get-up case he stays down for the whole 44 s; the game's get-up rate stays 0, with the left leg cut off at the thigh.
- This is unchanged from the earlier thigh cases, which never posed him again either.

## fps (CPU cost)

| round | cases | min fps |
|---|---|---|
| 31 (every-frame re-mark as a test) | 5 trace/cut cases | 71.5-71.8 |
| 32 | 4 cases | 71.6-71.8 |
| 34 (the fix) | trace, foot and forearm cuts | 71.4-71.8 (one forearm run 69.2) |
| 34 | leg falls | 68.5-72 (two slow suite runs re-run alone at 71.1 and 71.5) |

No measurable cost from telling his bodies every frame.

## results (verbatim)

```nr34_vr_body_trace                        shared  pass      pass 1 fail 0   10 s spawn 1010 708 fps 71.7
r34_vr_body_trace_nolock                 shared  pass      pass 1 fail 0   11 s spawn 722 1001 fps 71.7
r34_vr_foot_cut_1                        shared  pass      pass 1 fail 0   12 s spawn 482 958 fps 71.8
r34_vr_foot_cut_2                        shared  pass      pass 1 fail 0   12 s spawn 722 1001 fps 71.6
r34_vr_thigh_1                           shared  pass      pass 488 fail 0   25 s spawn 722 1001 fps 68.5
r34_vr_thigh_2                           shared  pass      pass 488 fail 0   30 s spawn 1010 708 fps 71
r34_vr_calf_cut                          shared  SLOW      pass 256 fail 0   59 s spawn 1010 708 fps 37.5
r34_vr_ko_capsule                        shared  pass      pass 231 fail 0   17 s spawn 945 490 fps 72
r34_vr_legs_low2                         shared  SLOW      pass 264 fail 0   53 s spawn 722 1001 fps 60.3
r34_vr_thigh_getup                       shared  pass      pass 254 fail 0   53 s spawn 945 490 fps 69
r34_vr_arm_cut_1                         shared  pass      pass 2 fail 0   10 s spawn 923 927 fps 71.6
r34_vr_arm_cut_2                         shared  pass      pass 2 fail 0   10 s spawn 482 958 fps 69.2
r34_vr_arm_cut_3                         shared  pass      pass 2 fail 0   10 s spawn 722 1001 fps 71.4
r34_arm_low_health                       shared  pass      pass 8 fail 0   17 s spawn 460 477 fps 72
r34_arm_broken_swing                     shared  pass      pass 4 fail 0   19 s spawn 433 708 fps 71.8
r34_vr_calf_cut_r                        shared  pass      pass 256 fail 0   53 s spawn 945 490 fps 71.1
r34_vr_legs_low2_r                       shared  pass      pass 264 fail 0   53 s spawn 923 927 fps 71.5
```n