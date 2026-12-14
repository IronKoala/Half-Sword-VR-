# fyu1tc round 32: who turns his posed bodies simulating, and why the forearm still breaks (no install)

Built commit **097c262c**, main.dll SHA1 087166EFDC6AD76004503DDD626527B5CA717E9F (test only).
- Installed stays 0B4119A8.
- All 4 cases passed at 71.6-71.8 fps. Half Sword was not running.

## Answers

**(a) Told kinematic once: it comes back on the very next frame.**
- In r32_vr_trace_reassert_once the one-time call ran at 24.785. The "kinematic again" probe shows it took: speed 0 for the pelvis and forearm.
- In the next physics step (frame 2 after it), the pelvis already has a speed again, **+58 cm/s upward**. The forearm drifts 6.4 cm and reads 239 cm/s.
- From there the downward speed builds up frame by frame, like a falling body. After about 15-20 frames (0.2-0.3 s) it settles back at the old values: pelvis about -120 to -135, sink 2.7-3.0 cm per frame; forearm about 600, drift 12 cm.
- So something turns his bodies simulating again in **every** frame, between the end of one frame's pose and the next physics step. It is not a single event.
- No log line sits on frame 2 other than the usual per-frame ones: his capsule, the foot and knee helpers, the mesh placement and the camera.
- The force watch shows **no** force, impulse, velocity or simulate call on his mesh from scripts or through the mod's calls in that window (see b). The switch must come from code that does not go through those calls: engine C++, or the mod's direct C++ work on his bodies. This is not identified yet.
- With the reassert only once, the cut-off forearm drops as in the control: 24, then 128, then 155-164 cm.

**(b) The force watch on his body.** It watches 34 engine physics functions.
- The only call it logged on his mesh was `K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)`, which is the mod's per-frame mesh placement (it logs about 5 a second).
- No `AddForce` / `AddImpulse` / `SetPhysicsLinearVelocity` / `SetSimulatePhysics` / wake calls targeted his mesh, apart from the test's own reassert.
- The 2-second "calls in the last 2 s, any target" summaries count calls on anything (weapons, helpers, his body). Across the 2-second windows they show:
  - K2_SetRelativeLocation about 1300
  - K2_SetWorldLocation about 865
  - K2_SetWorldLocationAndRotation about 288
  - **WakeRigidBody 144-145** (about 72 a second, so one a frame, on some other component; not logged as on his mesh)
  - K2_AttachToComponent about 16 around the cut
  - SetAllBodiesBelowSimulatePhysics 8 around the cut
  - SetAllBodiesSimulatePhysics 1 (the one-time reassert) or 145 (the every-frame reassert)
- The mod calls WakeRigidBody / WakeAllRigidBodies on held items and scabbards. In the engine source, a wake call only acts on a body that is already simulating or asleep, so it cannot switch a kinematic body by itself.

**(c) Forearm with reassert every frame (2 runs).**
- **Run 1 held for the whole 2.5 s:** the copy stayed 24-27 cm from the stump at every 0.5 s check, with the hold force at lin 12 throughout. That is flat's behaviour.
- **Run 2 broke between 0.5 and 1.0 s:** 24, 28, then 130-157 cm, with force lin 704 ang 7418 frozen.
- In run 2 his stump forearm body stayed exactly where it should all along: 11.8 cm from its bone (its normal place) at every "mod tick" probe, with speed 0. So the stump is not jumping.
- What happens just before the break is that **his arm moves**:
  - From 24.62 to 24.69 (t+0.64 to t+0.71 after the cut), his left forearm bone swings about 11 cm in 5 frames, up to 3.6 cm in one frame (about 260 cm/s). Until then it crept 0.4-0.7 cm a frame.
  - In the same window the copy's bodies speed up from about 50-70 cm/s to 145-200 cm/s (at t+0.619), then keep speeding up as it falls away (375 cm/s by t+0.95). It lands on the floor (z about 3) by t+1.12.
- So the likely trigger is the hand track moving his (now kinematic, infinitely heavy) stump quickly. The game's hold has to drag the hanging part along at that speed, which goes over the game's threshold. This is inferred: the hold force was only sampled every 0.5 s at that point.
- Nothing else stands out in that window: no grab, no hit, and no log line about the copy touching his body. The pose lines read "hands fake/fake": the test hand track is moving the arm.
- Run 1's arm did not make such a quick move in its trace.
- Note: the cut-off copy has simulating upperarm, forearm and hand bodies; the hold sits at its upper end.

## Told once: frames after the reassert (r32_vr_trace_reassert_once)

Drift is measured between "after his tick" and "pose start" in each frame.

```
frame   1 at 24.802: pelvis sink      0 cm, speed (11 -25 -103); forearm drift      0 cm, speed (-140 -63 -655)
frame   2 at 24.816: pelvis sink  -0.08 cm, speed (2 -7 58); forearm drift   6.41 cm, speed (-54 -12 -223)
frame   3 at 24.830: pelvis sink  -0.08 cm, speed (2 -6 52); forearm drift   8.06 cm, speed (-89 -19 -338)
frame   4 at 24.844: pelvis sink  -0.29 cm, speed (2 -5 35); forearm drift   9.22 cm, speed (-111 -25 -405)
frame   5 at 24.858: pelvis sink  -0.56 cm, speed (3 -5 16); forearm drift   9.96 cm, speed (-124 -31 -451)
frame   6 at 24.872: pelvis sink  -0.84 cm, speed (3 -5 -2); forearm drift  10.52 cm, speed (-131 -35 -486)
frame   7 at 24.886: pelvis sink   -1.1 cm, speed (4 -5 -18); forearm drift  10.93 cm, speed (-136 -38 -512)
frame   8 at 24.901: pelvis sink  -1.34 cm, speed (4 -6 -33); forearm drift  11.27 cm, speed (-138 -42 -533)
frame   9 at 24.914: pelvis sink  -1.55 cm, speed (4 -7 -46); forearm drift  11.53 cm, speed (-139 -44 -550)
frame  10 at 24.928: pelvis sink  -1.74 cm, speed (4 -8 -58); forearm drift  11.76 cm, speed (-140 -47 -564)
frame  11 at 24.941: pelvis sink   -1.9 cm, speed (4 -9 -68); forearm drift  11.95 cm, speed (-140 -49 -577)
frame  12 at 24.955: pelvis sink  -2.05 cm, speed (5 -10 -77); forearm drift  12.12 cm, speed (-141 -51 -588)
frame  13 at 24.969: pelvis sink  -2.18 cm, speed (5 -11 -85); forearm drift  12.27 cm, speed (-141 -53 -597)
frame  14 at 24.983: pelvis sink  -2.29 cm, speed (5 -12 -92); forearm drift   12.4 cm, speed (-141 -55 -605)
frame  15 at 24.997: pelvis sink  -2.39 cm, speed (5 -13 -98); forearm drift  12.51 cm, speed (-141 -57 -612)
frame  16 at 25.011: pelvis sink  -2.48 cm, speed (5 -13 -103); forearm drift  12.61 cm, speed (-140 -59 -617)
frame  17 at 25.024: pelvis sink  -2.55 cm, speed (5 -14 -108); forearm drift  12.68 cm, speed (-140 -61 -622)
frame  18 at 25.039: pelvis sink  -2.62 cm, speed (6 -15 -112); forearm drift  12.75 cm, speed (-139 -63 -627)
frame  19 at 25.052: pelvis sink  -2.68 cm, speed (6 -16 -115); forearm drift  12.81 cm, speed (-139 -65 -630)
frame  20 at 25.067: pelvis sink  -2.73 cm, speed (6 -17 -119); forearm drift  12.85 cm, speed (-138 -67 -633)
frame  40 at 25.344: pelvis sink     -3 cm, speed (9 -21 -135); forearm drift  12.93 cm, speed (-181 -81 -627)
frame  60 at 25.622: pelvis sink  -3.01 cm, speed (13 -13 -136); forearm drift  12.22 cm, speed (-80 -220 -584)
frame  80 at 25.900: pelvis sink  -2.86 cm, speed (20 -5 -124); forearm drift  10.86 cm, speed (130 -201 -542)
frame 100 at 26.178: pelvis sink  -2.84 cm, speed (33 11 -123); forearm drift   9.47 cm, speed (176 -130 -506)
frame 120 at 26.455: pelvis sink  -2.65 cm, speed (37 11 -110); forearm drift   8.85 cm, speed (211 -90 -481)
frame 140 at 26.733: pelvis sink  -2.78 cm, speed (26 1 -119); forearm drift   8.58 cm, speed (359 69 -310)
frame 160 at 27.011: pelvis sink  -2.77 cm, speed (28 2 -118); forearm drift   8.08 cm, speed (358 84 -259)
```

The probe lines around the one-time reassert (verbatim):
```
[   24.788] [t30364] Frame probe 39 mesh placed (move): mesh (1009.89 708.00 11.25); pelvis bone (1009.89 708.00 95.15) body (1009.63 709.00 92.39) v (11 -25 -103); lowerarm_l bone (1048.35 719.63 133.84) body (1035.85 726.95 127.73) v (-140 -63 -655); 
[   24.789] [t30364] Frame probe 40 kinematic again: mesh (1009.89 708.00 11.25); pelvis bone (1009.89 708.00 95.15) body (1009.63 709.00 92.39) v (0 0 0); lowerarm_l bone (1048.35 719.63 133.84) body (1035.85 726.95 127.73) v (0 0 0); 
[   24.799] [t30364] Frame probe 41 mod tick: mesh (1009.89 708.00 11.25); pelvis bone (1009.89 708.00 95.15) body (1009.56 709.06 94.84) v (0 0 0); lowerarm_l bone (1048.31 719.85 134.01) body (1042.05 728.54 138.99) v (0 0 0); 
[   24.800] [t30364] Frame probe 42 before his tick: mesh (1009.89 708.00 11.25); pelvis bone (1009.89 708.00 95.15) body (1009.56 709.06 94.84) v (0 0 0); lowerarm_l bone (1048.31 719.85 134.01) body (1042.05 728.54 138.99) v (0 0 0); 
[   24.800] [t30364] Frame probe 43 after his tick: mesh (1009.89 708.00 11.25); pelvis bone (1009.89 708.00 95.15) body (1009.56 709.06 94.84) v (0 0 0); lowerarm_l bone (1048.31 719.85 134.01) body (1042.05 728.54 138.99) v (0 0 0); 
[   24.802] [t30364] Frame probe 44 pose start: mesh (1009.89 708.00 11.25); pelvis bone (1009.89 708.00 95.15) body (1009.56 709.06 94.84) v (11 -25 -103); lowerarm_l bone (1048.31 719.85 134.01) body (1042.05 728.54 138.99) v (-140 -63 -655); 
[   24.802] [t30364] Frame probe 45 mesh placed (move): mesh (1009.89 708.00 11.25); pelvis bone (1009.89 708.00 95.15) body (1009.56 709.06 94.84) v (11 -25 -103); lowerarm_l bone (1048.31 719.85 134.01) body (1042.05 728.54 138.99) v (-140 -63 -655); 
[   24.813] [t30364] Frame probe 46 mod tick: mesh (1009.89 708.00 11.25); pelvis bone (1009.89 708.00 95.15) body (1009.56 709.06 94.84) v (11 -25 -103); lowerarm_l bone (1048.28 720.07 134.17) body (1042.00 728.75 139.17) v (-140 -63 -655); 
[   24.814] [t30364] Frame probe 47 before his tick: mesh (1009.89 708.00 11.25); pelvis bone (1009.89 708.00 95.15) body (1009.56 709.06 94.84) v (11 -25 -103); lowerarm_l bone (1048.28 720.07 134.17) body (1042.00 728.75 139.17) v (-140 -63 -655); 
[   24.814] [t30364] Frame probe 48 after his tick: mesh (1009.89 708.00 11.25); pelvis bone (1009.89 708.00 95.15) body (1009.56 709.06 94.84) v (11 -25 -103); lowerarm_l bone (1048.28 720.07 134.17) body (1042.00 728.75 139.17) v (-140 -63 -655); 
```

## (b) Force watch lines (verbatim, r32_vr_trace_reassert_once)
```
[   22.587] [t30364] Force: watching 34 engine physics functions for calls on his weapons and his body
[   22.587] [t30364] Force: calls in the last 2 s, any target: K2_SetRelativeLocation (ProcessEvent) 1, 
[   22.590] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   22.792] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   23.001] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   23.210] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   23.417] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   23.626] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   23.834] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   24.045] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   24.252] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   24.460] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   24.596] [t30364] Force: calls in the last 2 s, any target: K2_SetRelativeLocation (ProcessEvent) 1292, K2_SetWorldLocation (ProcessEvent) 870, K2_SetWorldLocationAndRotation (ProcessEvent) 290, WakeRigidBody (ProcessEvent) 145, 
[   24.668] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   24.872] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   25.081] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   25.288] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   25.497] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   25.706] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   25.914] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   26.122] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   26.331] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   26.539] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   26.605] [t30364] Force: calls in the last 2 s, any target: K2_SetRelativeLocation (ProcessEvent) 1296, K2_SetWorldLocation (ProcessEvent) 864, K2_SetWorldLocationAndRotation (ProcessEvent) 288, SetAllBodiesSimulatePhysics (ProcessEvent) 1, WakeRigidBody (ProcessEvent) 144, 
[   26.747] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   26.955] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   27.164] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   27.372] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   27.581] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
[   27.789] [t30364] Force: K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++)
```

Force watch lines per function, all four cases:

| case | logged on his mesh | count |
|---|---|---|
| r32_vr_arm_reassert_once | K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++) | 18 |
| r32_vr_arm_reassert_watch_1 | K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++) | 18 |
| r32_vr_arm_reassert_watch_2 | K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++) | 18 |
| r32_vr_trace_reassert_once | K2_SetWorldLocationAndRotation on his mesh through ProcessEvent (the mod or C++) | 26 |

## (c) Forearm with reassert every frame

### r32_vr_arm_reassert_watch_1

Copy distance from the stump every ~0.5 s: 24, 27, 27, 26, 26 cm; hold force: force lin 0 ang 0 | force lin 12 ang 40 | force lin 12 ang 66 | force lin 12 ang 34 | force lin 12 ang 83

Cut-off copy bodies (upperarm, forearm, hand: body position, speed cm/s):
```
t+0.217  upperarm_l (935 951 118) 91 | lowerarm_l (927 958 111) 95 | hand_l (916 969 101) 165
t+0.273  upperarm_l (932 952 115) 32 | lowerarm_l (926 958 105) 69 | hand_l (917 968 92) 155
t+0.328  upperarm_l (931 951 112) 75 | lowerarm_l (927 956 102) 92 | hand_l (921 963 86) 156
t+0.384  upperarm_l (931 949 109) 74 | lowerarm_l (928 952 99) 88 | hand_l (924 958 82) 130
t+0.439  upperarm_l (932 946 107) 68 | lowerarm_l (929 948 97) 82 | hand_l (926 952 79) 108
t+0.495  upperarm_l (933 943 106) 55 | lowerarm_l (931 944 96) 74 | hand_l (927 947 78) 99
t+0.550  upperarm_l (934 940 106) 47 | lowerarm_l (932 941 96) 65 | hand_l (928 941 77) 94
t+0.606  upperarm_l (935 941 107) 74 | lowerarm_l (933 939 96) 20 | hand_l (929 936 77) 97
t+0.662  upperarm_l (931 942 107) 55 | lowerarm_l (932 938 95) 15 | hand_l (932 933 78) 69
t+0.717  upperarm_l (930 940 107) 27 | lowerarm_l (932 937 96) 21 | hand_l (936 933 78) 63
t+0.773  upperarm_l (930 939 107) 13 | lowerarm_l (933 937 96) 9 | hand_l (938 932 79) 39
t+0.829  upperarm_l (930 939 106) 11 | lowerarm_l (933 937 95) 12 | hand_l (940 932 79) 15
t+0.884  upperarm_l (930 939 105) 12 | lowerarm_l (934 937 95) 12 | hand_l (940 932 78) 21
t+0.940  upperarm_l (930 940 105) 15 | lowerarm_l (934 937 94) 12 | hand_l (940 933 77) 29
t+0.995  upperarm_l (930 940 104) 20 | lowerarm_l (933 938 94) 19 | hand_l (939 935 76) 30
t+1.051  upperarm_l (930 941 104) 25 | lowerarm_l (933 939 94) 25 | hand_l (938 936 76) 28
t+1.106  upperarm_l (929 940 104) 75 | lowerarm_l (932 939 94) 41 | hand_l (937 937 76) 31
t+1.161  upperarm_l (930 936 104) 82 | lowerarm_l (932 937 94) 31 | hand_l (936 939 76) 31
t+1.217  upperarm_l (934 936 104) 53 | lowerarm_l (933 938 94) 24 | hand_l (935 941 76) 42
t+1.273  upperarm_l (935 937 104) 30 | lowerarm_l (934 939 94) 21 | hand_l (933 943 75) 55
t+1.329  upperarm_l (935 938 104) 18 | lowerarm_l (933 940 94) 18 | hand_l (931 944 76) 50
t+1.384  upperarm_l (934 939 104) 15 | lowerarm_l (932 940 94) 17 | hand_l (928 944 76) 33
t+1.439  upperarm_l (933 940 104) 28 | lowerarm_l (931 941 94) 24 | hand_l (927 943 75) 16
t+1.495  upperarm_l (932 941 104) 29 | lowerarm_l (930 942 94) 21 | hand_l (927 943 75) 7
```

### r32_vr_arm_reassert_watch_2

Copy distance from the stump every ~0.5 s: 24, 28, 130, 157, 154 cm; hold force: force lin 0 ang 0 | force lin 12 ang 45 | force lin 704 ang 7418 | force lin 704 ang 7418 | force lin 704 ang 7418

Cut-off copy bodies (upperarm, forearm, hand: body position, speed cm/s):
```
t+0.230  upperarm_l (964 479 117) 78 | lowerarm_l (974 486 111) 79 | hand_l (988 496 105) 180
t+0.286  upperarm_l (965 482 114) 36 | lowerarm_l (974 487 106) 72 | hand_l (987 495 95) 171
t+0.342  upperarm_l (964 482 112) 67 | lowerarm_l (971 486 102) 96 | hand_l (981 491 87) 178
t+0.397  upperarm_l (962 482 110) 61 | lowerarm_l (967 485 99) 88 | hand_l (975 488 83) 140
t+0.452  upperarm_l (960 481 107) 62 | lowerarm_l (964 484 97) 78 | hand_l (969 486 79) 109
t+0.508  upperarm_l (958 480 106) 61 | lowerarm_l (960 483 96) 76 | hand_l (964 485 78) 90
t+0.563  upperarm_l (955 479 106) 51 | lowerarm_l (956 481 96) 69 | hand_l (959 485 77) 85
t+0.619  upperarm_l (949 483 107) 202 | lowerarm_l (951 483 95) 145 | hand_l (954 484 77) 112
t+0.675  upperarm_l (940 487 104) 179 | lowerarm_l (943 485 92) 163 | hand_l (948 485 74) 133
t+0.731  upperarm_l (932 489 98) 202 | lowerarm_l (936 488 86) 197 | hand_l (942 486 69) 166
t+0.785  upperarm_l (924 491 89) 248 | lowerarm_l (928 490 77) 236 | hand_l (936 487 60) 213
t+0.841  upperarm_l (916 493 76) 295 | lowerarm_l (921 492 65) 278 | hand_l (929 489 48) 265
t+0.896  upperarm_l (908 495 60) 337 | lowerarm_l (914 494 50) 325 | hand_l (923 491 34) 317
t+0.952  upperarm_l (900 497 42) 380 | lowerarm_l (907 496 32) 375 | hand_l (916 493 16) 368
t+1.008  upperarm_l (890 501 27) 323 | lowerarm_l (898 499 20) 231 | hand_l (912 495 8) 90
t+1.064  upperarm_l (878 505 14) 313 | lowerarm_l (888 502 11) 234 | hand_l (905 497 8) 141
t+1.119  upperarm_l (870 508 3) 111 | lowerarm_l (881 505 4) 73 | hand_l (899 499 5) 64
t+1.174  upperarm_l (866 511 4) 64 | lowerarm_l (878 506 4) 56 | hand_l (896 500 4) 56
t+1.230  upperarm_l (864 512 3) 23 | lowerarm_l (876 507 3) 24 | hand_l (894 501 3) 25
t+1.285  upperarm_l (864 512 3) 5 | lowerarm_l (876 508 3) 6 | hand_l (893 501 3) 3
t+1.342  upperarm_l (864 512 3) 5 | lowerarm_l (876 508 3) 5 | hand_l (893 501 3) 3
t+1.397  upperarm_l (864 512 3) 6 | lowerarm_l (876 508 3) 3 | hand_l (894 502 3) 2
t+1.452  upperarm_l (864 512 3) 5 | lowerarm_l (876 508 3) 1 | hand_l (894 502 3) 1
```

Run 2: his stump forearm at each mod tick around the break (bone position; the body stayed 11.8 cm from its bone with speed 0 throughout):
```
24.514  bone (954.70 479.19 106.81)  moved 0.67 cm since last frame, body speed (0 0 0)
24.527  bone (954.04 478.95 106.89)  moved 0.71 cm since last frame, body speed (0 0 0)
24.541  bone (953.50 478.67 106.98)  moved 0.61 cm since last frame, body speed (0 0 0)
24.555  bone (953.27 478.17 107.08)  moved 0.56 cm since last frame, body speed (0 0 0)
24.569  bone (953.04 477.75 107.17)  moved 0.49 cm since last frame, body speed (0 0 0)
24.583  bone (952.75 477.38 107.26)  moved 0.48 cm since last frame, body speed (0 0 0)
24.596  bone (952.52 477.04 107.35)  moved 0.42 cm since last frame, body speed (0 0 0)
24.61  bone (952.55 476.64 107.42)  moved 0.41 cm since last frame, body speed (0 0 0)
24.624  bone (953.01 476.17 107.44)  moved 0.66 cm since last frame, body speed (0 0 0)
24.638  bone (953.87 475.77 107.41)  moved 0.95 cm since last frame, body speed (0 0 0)
24.652  bone (955.59 475.72 107.26)  moved 1.73 cm since last frame, body speed (0 0 0)
24.666  bone (958.38 477.44 106.87)  moved 3.3 cm since last frame, body speed (0 0 0)
24.68  bone (959.50 480.85 106.53)  moved 3.61 cm since last frame, body speed (0 0 0)
24.694  bone (958.86 482.99 106.43)  moved 2.24 cm since last frame, body speed (0 0 0)
24.708  bone (958.17 483.80 106.42)  moved 1.06 cm since last frame, body speed (0 0 0)
24.722  bone (957.58 484.21 106.42)  moved 0.72 cm since last frame, body speed (0 0 0)
24.735  bone (957.14 484.39 106.43)  moved 0.48 cm since last frame, body speed (0 0 0)
24.749  bone (956.79 484.48 106.44)  moved 0.36 cm since last frame, body speed (0 0 0)
24.763  bone (956.50 484.51 106.45)  moved 0.29 cm since last frame, body speed (0 0 0)
24.777  bone (956.46 484.40 106.44)  moved 0.12 cm since last frame, body speed (0 0 0)
24.791  bone (956.43 484.30 106.44)  moved 0.1 cm since last frame, body speed (0 0 0)
```

## results
```
r32_vr_trace_reassert_once               shared  pass      pass 1 fail 0   12 s spawn 1010 708 fps 71.6
r32_vr_arm_reassert_once                 shared  pass      pass 2 fail 0   10 s spawn 722 442 fps 71.7
r32_vr_arm_reassert_watch_1              shared  pass      pass 2 fail 0   10 s spawn 923 927 fps 71.8
r32_vr_arm_reassert_watch_2              shared  pass      pass 2 fail 0   10 s spawn 945 490 fps 71.7
```
