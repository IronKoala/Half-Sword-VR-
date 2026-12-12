# fyu1tc round 38: a broken or cut-off arm hangs by the game's physics (test + INSTALLED)

**Result: the forearm hold no longer breaks. 0 of 8 broke on each of three builds (24 of 24 runs), against 15 of 20 in rounds 35-37. Every case passes. I installed it.**

## Builds and install

The installed dll changed twice while I was testing, so I merged each newly installed branch and tested again:

| build | what it adds | SHA1 | forearm holds broken |
|---|---|---|---|
| 0a98c700 | round 38 tip + 3m2zu7 (installed EA011568 at the start) | D775C684 | 0 of 8 |
| 750b5f76 | + z4ujy9 865eccda (installed DFEBD2F4 at 17:10Z) | 8036FCFD | 0 of 8 |
| **0841bdb8** | + nif6dn 4866a490 (installed 596901B7 at 17:32Z, with the new frame order pose_post_physics=0) | **E5EACBF21F6D1666D228188627A894A25FA1874E** | 0 of 8 |

The last build was tested with pose_post_physics=0, the setting now in Matthew's ini. Test copies otherwise carry 1. That run had no other test game running, and every case ran at 69-72 fps.

**INSTALLED 0841bdb8 at 17:48Z** over 596901B7:
- dll E5EACBF2;
- ini unchanged (D9AF2A51);
- backup `backup-2026-12-12T174848Z-install-fyu1tc-0841bdb8` (dll, ini, GameProgress.sav).

Gate (all on the last build):
- every case passed its checks;
- 0 of 8 forearm holds broke;
- posed pelvis and foot speeds were 0 on every traced tick;
- lowest pelvis_abs_z was 14.2;
- fps was 71.3-72 on the VR cases, against 71.4-71.8 in round 34.

## Engine questions (names only)

- **Is SetBodySimulatePhysics callable from Blueprint?** Yes. The mod finds it: every run logs the hang line and none logs a missing-function line.
  - Cut forearm: `Injury: your left arm hangs by the game's physics (broken or cut off)`
  - Broken arm: `Injury: your right arm hangs by the game's physics (broken or cut off)`
- **Does the visible mesh show a simulating body under a posed parent?** Yes. In SkeletalMeshComponentPhysics.cpp, SetBodySimulatePhysics calls FBodyInstance::SetInstanceSimulatePhysics, and in BodyInstance.cpp that sets the body's PhysicsBlendWeight to 1. PhysAnim.cpp (USkeletalMeshComponent::ShouldBlendPhysicsBones / DoAnyPhysicsBodiesHaveWeight, then PerformBlendPhysicsBones) then blends that body's physics pose into the visible bones, even with the component-wide bBlendPhysics off.

## Forearm cut, last build (split frame order), per run

| run | held | peak hold force (lin / ang) | his stump fastest | copy forearm fastest | copy hand to his left thigh, closest | copy distance from the stump at 0 / 0.5 / 1 / 1.5 / 2 s (cm) |
|---|---|---|---|---|---|---|
| 1 | held | 238 / 1351 | 277 | 176 | 16.2 | 24, 23, 20, 22, 22 |
| 2 | held | 241 / 2953 | 312 | 254 | 12.1 | 24, 24, 22, 23, 24 |
| 3 | held | 236 / 1163 | 295 | 165 | 27.3 | 24, 23, 17, 21, 24 |
| 4 | held | 229 / 2066 | 295 | 165 | 15.6 | 24, 22, 24, 22, 22 |
| 5 | held | 265 / 2198 | 353 | 176 | 14.5 | 24, 22, 21, 22, 20 |
| 6 | held | 237 / 1262 | 258 | 154 | 29.1 | 24, 24, 17, 20, 24 |
| 7 | held | 239 / 2785 | 303 | 214 | 18.9 | 24, 24, 22, 24, 25 |
| 8 | held | 296 / 5044 | 359 | 458 | 14.3 | 24, 22, 20, 21, 22 |

The test ends about 2.5 s after the cut, so there is no 4 s reading.

The copy now stays 17-25 cm from the stump, where it hangs. In rounds 35-37 it was flung 100-212 cm away whenever the hold broke.

What changed in the numbers:
- **His stump now has a real speed.** Before, the posed stump read 0 cm/s while being moved at up to 175-295 cm/s, infinitely heavy to the physics. Now it simulates, reads its own speed (peaks 258-359 cm/s while swinging down), and gives way to the copy as flat's does.
- **The spikes are survived.** Every run has a spike of about 230-300 (lin) on the first or second tick after the cut, and some have smaller ones (100-200) later, including at t+0.58-0.65. None became a break. In rounds 35-37 a single tick of 596-921 broke the hold and froze it.
- Rounds 35-37 broke 15 of 20 VR runs, at t+0.23-1.38. Flat held 4 of 4, with its stump peaking at about 110 cm/s.

On the first build (in the default post-physics order), the elbow sat 16-33 cm above the pelvis and 21-28 cm out to the side. That is beside him, not out in front.

## Leg and body regression (last build)

- Body trace:
  - pelvis and foot_r sim 0 on all 108 traced ticks, with reported speed 0;
  - visible move up to 3 cm/s for the pelvis and 24 cm/s for the foot. That is the posed body following the hand track, not a body speed.
  - lowerarm_l is also sim 0 in this case (no injury), with speed 0.
- Foot cut: the copy holds 37-39 cm from the stump through the trace.
- Thigh and knockout capsule: lowest pelvis_abs_z 14.6 and 14.2; handover speed (0, 0, 0).

## results (verbatim)

```
# run38arm
r38_vr_arm_cut_1                         shared  pass      pass 2 fail 0   10 s spawn 1010 708 fps 71.2
r38_vr_arm_cut_2                         shared  pass      pass 2 fail 0   10 s spawn 722 442 fps 70.2
r38_vr_arm_cut_3                         shared  pass      pass 2 fail 0   10 s spawn 460 477 fps 68.8
r38_vr_arm_cut_4                         shared  pass      pass 2 fail 0    9 s spawn 722 1001 fps 70.6
r38_vr_arm_cut_5                         shared  SLOW      pass 2 fail 0   10 s spawn 923 927 fps 63.9
r38_vr_arm_cut_6                         shared  pass      pass 2 fail 0   10 s spawn 1010 708 fps 66.3
r38_vr_arm_cut_7                         shared  pass      pass 2 fail 0   10 s spawn 1010 708 fps 71.5
r38_vr_arm_cut_8                         shared  pass      pass 2 fail 0   10 s spawn 1010 708 fps 68.7
r38_arm_low_health                       shared  pass      pass 8 fail 0   16 s spawn 482 958 fps 71.9
r38_arm_broken_swing                     shared  pass      pass 4 fail 0   19 s spawn 460 477 fps 68.1
r38_arm_cut                              shared  pass      pass 2 fail 0   11 s spawn 1010 708 fps 70.8
# run38leg
r38_vr_body_trace                        shared  pass      pass 1 fail 0   11 s spawn 433 708 fps 71.4
r38_vr_foot_cut                          shared  pass      pass 1 fail 0   11 s spawn 460 477 fps 71
r38_vr_thigh                             shared  pass      pass 488 fail 0   24 s spawn 433 708 fps 68.4
r38_vr_ko_capsule                        shared  SLOW      pass 231 fail 0   17 s spawn 1010 708 fps 52
# run38slow
r38_vr_ko_capsule_r                      shared  pass      pass 231 fail 0   17 s spawn 722 442 fps 72
r38_vr_arm_cut_5_r                       shared  pass      pass 2 fail 0   10 s spawn 482 958 fps 71.8
# run38armB
r38_vr_arm_cut_1                         shared  SLOW      pass 2 fail 0   10 s spawn 482 958 fps 56.2
r38_vr_arm_cut_2                         shared  pass      pass 2 fail 0   10 s spawn 945 490 fps 71.2
r38_vr_arm_cut_3                         shared  SLOW      pass 2 fail 0   10 s spawn 945 490 fps 12
r38_vr_arm_cut_4                         shared  SLOW      pass 2 fail 0   10 s spawn 460 477 fps 32.7
r38_vr_arm_cut_5                         shared  SLOW      pass 2 fail 0   10 s spawn 1010 708 fps 31.4
r38_vr_arm_cut_6                         shared  pass      pass 2 fail 0   10 s spawn 482 958 fps 71.6
r38_vr_arm_cut_7                         shared  pass      pass 2 fail 0   10 s spawn 722 442 fps 71.6
r38_vr_arm_cut_8                         shared  pass      pass 2 fail 0   10 s spawn 1010 708 fps 71.3
r38_arm_low_health                       shared  pass      pass 8 fail 0   15 s spawn 945 490 fps 69.4
r38_arm_broken_swing                     shared  pass      pass 4 fail 0   19 s spawn 722 442 fps 72
r38_arm_cut                              shared  pass      pass 2 fail 0   10 s spawn 460 477 fps 70.6
# run38legB
r38_vr_body_trace                        shared  pass      pass 1 fail 0   11 s spawn 433 708 fps 71.5
r38_vr_foot_cut                          shared  pass      pass 1 fail 0   12 s spawn 433 708 fps 71.6
r38_vr_thigh                             shared  pass      pass 488 fail 0   24 s spawn 923 927 fps 71.2
r38_vr_ko_capsule                        shared  pass      pass 231 fail 0   17 s spawn 945 490 fps 72
# run38slowB
r38_vr_arm_cut_1_r                       shared  pass      pass 2 fail 0   10 s spawn 433 708 fps 71.7
r38_vr_arm_cut_3_r                       shared  pass      pass 2 fail 0   10 s spawn 482 958 fps 70.5
r38_vr_arm_cut_4_r                       shared  pass      pass 2 fail 0   10 s spawn 945 490 fps 70.8
r38_vr_arm_cut_5_r                       shared  pass      pass 2 fail 0   10 s spawn 923 927 fps 69.3
# runr38armS
r38_vr_arm_cut_1                         shared  pass      pass 2 fail 0   10 s spawn 722 442 fps 71.8
r38_vr_arm_cut_2                         shared  pass      pass 2 fail 0   10 s spawn 722 1001 fps 71.8
r38_vr_arm_cut_3                         shared  pass      pass 2 fail 0   10 s spawn 923 927 fps 71.8
r38_vr_arm_cut_4                         shared  pass      pass 2 fail 0   10 s spawn 460 477 fps 71.7
r38_vr_arm_cut_5                         shared  pass      pass 2 fail 0   10 s spawn 722 442 fps 71.8
r38_vr_arm_cut_6                         shared  pass      pass 2 fail 0   10 s spawn 1010 708 fps 71.8
r38_vr_arm_cut_7                         shared  pass      pass 2 fail 0   10 s spawn 722 1001 fps 71.8
r38_vr_arm_cut_8                         shared  pass      pass 2 fail 0   10 s spawn 722 442 fps 71.7
r38_arm_low_health                       shared  pass      pass 8 fail 0   16 s spawn 1010 708 fps 72
r38_arm_broken_swing                     shared  pass      pass 4 fail 0   18 s spawn 1010 708 fps 69
r38_arm_cut                              shared  pass      pass 2 fail 0    9 s spawn 433 708 fps 71.6
# runr38legS
r38_vr_body_trace                        shared  pass      pass 1 fail 0   11 s spawn 460 477 fps 71.8
r38_vr_foot_cut                          shared  pass      pass 1 fail 0   12 s spawn 722 1001 fps 71.5
r38_vr_thigh                             shared  pass      pass 488 fail 0   24 s spawn 433 708 fps 71.3
r38_vr_ko_capsule                        shared  pass      pass 231 fail 0   17 s spawn 482 958 fps 72
```

The cases marked SLOW (under 65 fps) ran while other sessions' test games were open. Each was rerun alone and passed (`r38slow`, `r38slowB`). The last build ran alone throughout.