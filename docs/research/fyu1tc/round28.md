# fyu1tc round 28: does the stuck speed move the bodies? (no install)

Built commit **d6bbf3c7**, main.dll SHA1 370A09576A6045C1CF93868CF016F0F5A8DE94C8 (test only).
- Installed stays 0B4119A8.
- All 7 cases passed their own checks at 71.3-71.8 fps. Half Sword was not running.

## Answer

**Yes: the stuck speed is what makes the pelvis sink each frame.** Zeroing it every frame stops the sink. But the speed comes back during every physics step, so the cut-off parts still drop. **Placing the mesh by teleport instead of a move changes nothing.**

**zero (`hsvr.posed_zero_v 1`):**
- "speeds zeroed" reads 0 0 0 for the pelvis and forearm on all 109 frames, so the zeroing takes.
- The pelvis no longer sinks between "after his tick" and "pose start": the drift is +0.1 cm on average (-0.1 to +0.5). The control sinks 2.4 cm (2.2 to 5).
- The forearm drifts less, 5.7 cm (3.7 to 8) against the control's 12 cm (8 to 15).
- **The speed is back by the next frame's "pose start" anyway.** The pelvis now reads **about +100 cm/s upward** (+48 to +115, opposite in sign to the control's -96), and the forearm reads about 200 cm/s (control 610).
  - The physics step gives the bodies a new speed every frame, even from 0.
  - The upward pelvis speed is the size of the control's downward one. A likely reading: it comes from the bodies being moved back to their place each frame. This is not proven.
- The body trace reads 0 because it runs after the zeroing, so it says nothing about the real speed in this case.

**tp (`pose_move_bodies=0`, mesh placed by teleport):**
- The same as the control: pelvis sinks 2.3 cm, forearm drifts 11.5 cm.
- Reported speeds are pelvis 96, forearm 590, hand 555, foot 75 (control 99 / 609 / 592 / 77).

**Cut-off parts: no better in either variant.**
- Forearm: zero 24, then 119, then 183-188 cm; tp 24, then 103, then 153-160.
- Foot: zero 37, then 57-64; tp 37, then 43-50.
- Flat keeps them at 21-23 cm (forearm) and 32-35 cm (foot). Round 26's control was forearm 136-139 and foot 48-50.
- The hold force still jumps and freezes the tick after the game makes the hold breakable (t+0.230-0.231) in all four:
  - forearm 33-47 before, then 806-1103
  - foot 105-292 before, then 926-1271

**His mesh's settings, logged once (verbatim):**
```
[   24.032] [t03800] Body trace: his mesh KinematicBonesUpdateType 0, PhysicsTransformUpdateMode 0, bUpdateJointsFromAnimation 0, bUpdateMeshWhenKinematic 0, bEnablePhysicsOnDedicatedServer 1, bDeferKinematicBoneUpdate 0, bLocalSpaceSimulation ?, bBlendPhysics 0, PrimaryComponentTick tick group 4, 

```
All the kinematic-update options are off or default, and he ticks in tick group 4.

## Per case

| case | pelvis drift after his tick to pose start, dz cm (range) | forearm drift cm (range) | speed at pose start | zeroed reads | body trace reported / moved (pelvis, forearm, hand, foot) | copy distance every ~0.5 s (cm) | hold force before breakable | freezes |
|---|---|---|---|---|---|---|---|---|
| r28_vr_arm_cut_tp | - (-) | - (-) | pelvis vz - (-), arm |v| - |  |  | 24,103,153,156,160 | lin 47 ang 212 | t+0.230, lin 1103 ang 2782 |
| r28_vr_arm_cut_zero | - (-) | - (-) | pelvis vz - (-), arm |v| - |  |  | 24,119,186,183,188 | lin 33 ang 71 | t+0.230, lin 806 ang 4060 |
| r28_vr_body_trace_ctl | -2.4 (-5..-2.2) | 12 (8..15.1) | pelvis vz -96.1 (-221..-85), arm |v| 609.6 |  | 99/1 | 609/41 | 592/35 | 77/4 |  |  | - |
| r28_vr_body_trace_tp | -2.3 (-3.3..-1.9) | 11.5 (9.3..15.7) | pelvis vz -91.3 (-194..-61), arm |v| 590.1 |  | 96/1 | 590/57 | 555/87 | 75/7 |  |  | - |
| r28_vr_body_trace_zero | 0.1 (-0.1..0.5) | 5.7 (3.7..8) | pelvis vz 100.5 (48..115), arm |v| 210.5 | 0 0 0 / 0 0 0 x109 | 0/1 | 0/57 | 0/87 | 0/7 |  |  | - |
| r28_vr_foot_cut_tp | - (-) | - (-) | pelvis vz - (-), arm |v| - |  |  | 37,50,43,47,47,47,47,47,47 | lin 292 ang 1590 | t+0.230, lin 926 ang 282 |
| r28_vr_foot_cut_zero | 0.2 (-0.4..0.6) | 5.9 (4.4..6.7) | pelvis vz 106.7 (48..128), arm |v| 191 | 0 0 0 / 0 0 0 x109 | 0/1 | 0/45 | 0/48 | 0/4 | 37,57,64,62,60,60,60,60,60 | lin 105 ang 945 | t+0.231, lin 1271 ang 350 |

## First frames of the zero case (verbatim Frame probe lines)
```
[   24.887] [t37064] Frame probe 1 before his tick: mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.94 1000.68 94.84) v (0 0 0); lowerarm_l bone (709.69 1039.38 134.85) body (700.98 1033.21 139.91) v (0 0 0); 
[   24.887] [t37064] Frame probe 2 after his tick: mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.94 1000.68 94.84) v (0 0 0); lowerarm_l bone (709.69 1039.38 134.85) body (700.98 1033.21 139.91) v (0 0 0); 
[   24.889] [t37064] Frame probe 3 pose start: mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.77 1000.65 95.07) v (8 5 113); lowerarm_l bone (709.69 1039.38 134.85) body (701.39 1027.41 136.20) v (22 -93 -214); 
[   24.889] [t37064] Frame probe 4 mesh placed (move): mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.77 1000.65 95.07) v (8 5 113); lowerarm_l bone (709.69 1039.38 134.85) body (701.39 1027.41 136.20) v (22 -93 -214); 
[   24.889] [t37064] Frame probe 5 speeds zeroed: mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.77 1000.65 95.07) v (0 0 0); lowerarm_l bone (709.69 1039.38 134.85) body (701.39 1027.41 136.20) v (0 0 0); 
[   24.891] [t37064] Frame probe 6 mod tick: mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.94 1000.68 94.84) v (0 0 0); lowerarm_l bone (709.29 1039.28 135.11) body (700.59 1033.10 140.20) v (0 0 0); 
[   24.892] [t37064] Frame probe 7 before his tick: mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.94 1000.68 94.84) v (0 0 0); lowerarm_l bone (709.29 1039.28 135.11) body (700.59 1033.10 140.20) v (0 0 0); 
[   24.893] [t37064] Frame probe 8 after his tick: mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.94 1000.68 94.84) v (0 0 0); lowerarm_l bone (709.29 1039.28 135.11) body (700.59 1033.10 140.20) v (0 0 0); 
[   24.895] [t37064] Frame probe 9 pose start: mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.80 1000.67 95.34) v (5 3 48); lowerarm_l bone (709.29 1039.28 135.11) body (701.12 1026.91 135.23) v (11 -62 -206); 
[   24.896] [t37064] Frame probe 10 mesh placed (move): mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.80 1000.67 95.34) v (5 3 48); lowerarm_l bone (709.29 1039.28 135.11) body (701.12 1026.91 135.23) v (11 -62 -206); 
[   24.896] [t37064] Frame probe 11 speeds zeroed: mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.80 1000.67 95.34) v (0 0 0); lowerarm_l bone (709.29 1039.28 135.11) body (701.12 1026.91 135.23) v (0 0 0); 
[   24.905] [t37064] Frame probe 12 mod tick: mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.94 1000.68 94.84) v (0 0 0); lowerarm_l bone (709.19 1039.25 135.16) body (700.49 1033.07 140.25) v (0 0 0); 
[   24.906] [t37064] Frame probe 13 before his tick: mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.94 1000.68 94.84) v (0 0 0); lowerarm_l bone (709.19 1039.25 135.16) body (700.49 1033.07 140.25) v (0 0 0); 
[   24.907] [t37064] Frame probe 14 after his tick: mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.94 1000.68 94.84) v (0 0 0); lowerarm_l bone (709.19 1039.25 135.16) body (700.49 1033.07 140.25) v (0 0 0); 
[   24.909] [t37064] Frame probe 15 pose start: mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.76 1000.65 95.02) v (8 5 111); lowerarm_l bone (709.19 1039.25 135.16) body (700.93 1027.28 136.53) v (18 -96 -205); 
[   24.909] [t37064] Frame probe 16 mesh placed (move): mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.76 1000.65 95.02) v (8 5 111); lowerarm_l bone (709.19 1039.25 135.16) body (700.93 1027.28 136.53) v (18 -96 -205); 
[   24.909] [t37064] Frame probe 17 speeds zeroed: mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.76 1000.65 95.02) v (0 0 0); lowerarm_l bone (709.19 1039.25 135.16) body (700.93 1027.28 136.53) v (0 0 0); 
[   24.919] [t37064] Frame probe 18 mod tick: mesh (722.00 1000.99 11.25); pelvis bone (722.00 1000.99 95.15) body (720.94 1000.68 94.84) v (0 0 0); lowerarm_l bone (708.99 1039.19 135.27) body (700.30 1033.01 140.37) v (0 0 0); 
```

## results
```
r28_vr_body_trace_ctl                    shared  pass      pass 1 fail 0   10 s spawn 482 958 fps 71.4
r28_vr_body_trace_zero                   shared  pass      pass 1 fail 0   11 s spawn 722 1001 fps 71.8
r28_vr_foot_cut_zero                     shared  pass      pass 1 fail 0   11 s spawn 945 490 fps 71.4
r28_vr_body_trace_tp                     shared  pass      pass 1 fail 0   11 s spawn 923 927 fps 71.7
r28_vr_foot_cut_tp                       shared  pass      pass 1 fail 0   12 s spawn 722 442 fps 71.5
r28_vr_arm_cut_zero                      shared  pass      pass 2 fail 0   10 s spawn 1010 708 fps 71.3
r28_vr_arm_cut_tp                        shared  pass      pass 2 fail 0   10 s spawn 1010 708 fps 71.3
```
