# fyu1tc round 27: where his posed body is inside a frame (no install)

Built commit **2c9e17aa**, main.dll SHA1 0CE85B3DF734B6BA58282CF2CF5F29CF2127559D (test only).
- Installed stays 0B4119A8.
- Both cases passed at 71.5-71.7 fps. Half Sword was not running.

## Answer

**The posed body jumps back and forth inside every frame. The bone stays put.**

Order of the probe points in a frame: before his tick, after his tick, pose start, mesh placed, mod tick, then the next frame.
- **Between "after his tick" and "pose start" (the start of the mod's pose, inside his animation update), the bodies move away from their bones. The bones do not move.**
  - Pelvis body: 2.3-3.6 cm straight down, every frame.
  - In r27_vr_body_trace, the left forearm body drops 10-15 cm, mostly down, from 11.8 cm off its bone to 16-19 cm off.
  - In r27_vrcut_body_trace (standing, before the cut in the traced frames), the forearm body moves 4.3 cm, 3.1 of it up, and comes closer to its bone (11.8 to 8.2 cm off).
- **Then they are put back exactly where they were** (pelvis z back to 94.84 to 0.01 cm, forearm back to 11.8 cm off its bone):
  - In r27_vr_body_trace, the return happens at "mesh placed". That is the `K2_SetWorldLocationAndRotation on CharacterMesh0` call, with **bTeleport=0**: a move, not a teleport.
  - In r27_vrcut_body_trace, nothing changes at "mesh placed". The return happens between "mesh placed" and "mod tick".
- From "mod tick" through "before his tick" and "after his tick", nothing moves (0.00 cm), apart from the forearm's real slow motion of about 0.1-0.5 cm a frame.

So the body really sits 2-15 cm away for part of each frame and is pulled back once a frame, at least once by a non-teleport move. The reported speed stays the same at every probe point inside a frame, for example pelvis v (-19 -13 -93). It changes only from frame to frame.
- A sink of 2.3-3.6 cm in one 14 ms frame is about 170-260 cm/s. The pelvis reports about 95 cm/s down.
- The direction fits (down), but the size does not match one-to-one.
- What moves the body away at that point is not a traced call: nothing in the call log happens between "after his tick" and "pose start".

**Body vs bone:** at the steady points the pelvis body sits 0.3 cm below its bone, and the forearm body 11.8 cm from its bone. The forearm body's centre is not at the bone's start, so 11.8 cm is its normal place. At "pose start" the pelvis is 2.6-3.9 cm below its bone; the forearm is 16-19 cm off in one case and 8.2 cm in the other.

**Calls that move his mesh, capsule or actor each frame** (every one from ProcessEvent, so the game's script or the mod). Each happens exactly once a frame (109 frames; 151-152 in the cut case, which traces longer):
- `K2_SetWorldRotation on CollisionCylinder`, bTeleport=0.
- `K2_SetWorldLocation on CollisionCylinder` to z 68.75, bTeleport=0. This is the 10 cm low placement from round 25.
- `K2_SetActorLocation on Willie_BP_C_...` to z 78.75, **bTeleport=1**. This is the call that lifts him back up the 10 cm, which round 25 could not see.
- `K2_SetWorldLocationAndRotation on CharacterMesh0`, bTeleport=0. This is "mesh placed" (a **move**). Its location and rotation are the same every frame, for example (722.00 442.11 11.25), yaw -72.87, so it moves the mesh 0 cm.

No SetRelative*, AddOffset, SetActorTransform or TeleportTo calls on his mesh, capsule or pawn were logged.

## Per frame: how the bodies moved between probe points (cm), first ~5 frames

### r27_vr_body_trace
```
1   before his tick                                                                                  forearm off bone 11.8, pelvis below bone 0.31
2   after his tick       pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
3   pose start           pelvis body dz -2.34, forearm body moved 13.21 (dz -10.72)                  forearm off bone 16.1, pelvis below bone 2.65
4   mesh placed (move)   pelvis body dz 2.34, forearm body moved 12.6 (dz 10.72)                     forearm off bone 11.8, pelvis below bone 0.31
5   mod tick             pelvis body dz 0, forearm body moved 0.49 (dz -0.31)                        forearm off bone 11.8, pelvis below bone 0.31
6   before his tick      pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
7   after his tick       pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
8   pose start           pelvis body dz -3.57, forearm body moved 17.19 (dz -14.57)                  forearm off bone 18.8, pelvis below bone 3.88
9   mesh placed (move)   pelvis body dz 3.57, forearm body moved 17.03 (dz 14.57)                    forearm off bone 11.8, pelvis below bone 0.31
10  mod tick             pelvis body dz 0, forearm body moved 0.12 (dz -0.08)                        forearm off bone 11.8, pelvis below bone 0.31
11  before his tick      pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
12  after his tick       pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
13  pose start           pelvis body dz -3.26, forearm body moved 12.85 (dz -10.53)                  forearm off bone 15.8, pelvis below bone 3.57
14  mesh placed (move)   pelvis body dz 3.26, forearm body moved 12.5 (dz 10.53)                     forearm off bone 11.8, pelvis below bone 0.31
15  mod tick             pelvis body dz 0, forearm body moved 0.22 (dz -0.15)                        forearm off bone 11.8, pelvis below bone 0.31
16  before his tick      pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
17  after his tick       pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
18  pose start           pelvis body dz -2.58, forearm body moved 12.72 (dz -10.29)                  forearm off bone 15.8, pelvis below bone 2.89
19  mesh placed (move)   pelvis body dz 2.58, forearm body moved 12.36 (dz 10.29)                    forearm off bone 11.8, pelvis below bone 0.31
20  mod tick             pelvis body dz 0, forearm body moved 0.24 (dz -0.16)                        forearm off bone 11.8, pelvis below bone 0.31
21  before his tick      pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
22  after his tick       pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
23  pose start           pelvis body dz -2.43, forearm body moved 12.86 (dz -10.38)                  forearm off bone 15.9, pelvis below bone 2.74
24  mesh placed (move)   pelvis body dz 2.43, forearm body moved 12.47 (dz 10.38)                    forearm off bone 11.8, pelvis below bone 0.31
25  mod tick             pelvis body dz 0, forearm body moved 0.25 (dz -0.18)                        forearm off bone 11.8, pelvis below bone 0.31
```

### r27_vrcut_body_trace
```
1   before his tick                                                                                  forearm off bone 11.8, pelvis below bone 0.31
2   after his tick       pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
3   pose start           pelvis body dz -2.31, forearm body moved 4.37 (dz 3.08)                     forearm off bone 8.2, pelvis below bone 2.62
4   mesh placed (move)   pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 8.2, pelvis below bone 2.62
5   mod tick             pelvis body dz 2.31, forearm body moved 4.41 (dz -3.18)                     forearm off bone 11.8, pelvis below bone 0.31
6   before his tick      pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
7   after his tick       pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
8   pose start           pelvis body dz -2.35, forearm body moved 4.36 (dz 3.17)                     forearm off bone 8.1, pelvis below bone 2.66
9   mesh placed (move)   pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 8.1, pelvis below bone 2.66
10  mod tick             pelvis body dz 2.35, forearm body moved 4.4 (dz -3.28)                      forearm off bone 11.8, pelvis below bone 0.31
11  before his tick      pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
12  after his tick       pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
13  pose start           pelvis body dz -2.36, forearm body moved 4.27 (dz 3.11)                     forearm off bone 8.2, pelvis below bone 2.67
14  mesh placed (move)   pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 8.2, pelvis below bone 2.67
15  mod tick             pelvis body dz 2.36, forearm body moved 4.3 (dz -3.22)                      forearm off bone 11.8, pelvis below bone 0.31
16  before his tick      pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
17  after his tick       pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
18  pose start           pelvis body dz -2.37, forearm body moved 4.27 (dz 3.12)                     forearm off bone 8.2, pelvis below bone 2.68
19  mesh placed (move)   pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 8.2, pelvis below bone 2.68
20  mod tick             pelvis body dz 2.37, forearm body moved 4.29 (dz -3.23)                     forearm off bone 11.8, pelvis below bone 0.31
21  before his tick      pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
22  after his tick       pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 11.8, pelvis below bone 0.31
23  pose start           pelvis body dz -2.39, forearm body moved 4.31 (dz 3.14)                     forearm off bone 8.2, pelvis below bone 2.7
24  mesh placed (move)   pelvis body dz 0, forearm body moved 0 (dz 0)                               forearm off bone 8.2, pelvis below bone 2.7
25  mod tick             pelvis body dz 2.39, forearm body moved 4.31 (dz -3.25)                     forearm off bone 11.8, pelvis below bone 0.31
```

## About 8 frames, every Frame probe and Cut call line in order (verbatim; foot/knee helper lines left out)

### r27_vr_body_trace
```
[   25.436] [t38652] Frame probe 1 before his tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.57 707.21 94.84) v (-11 21 -94); lowerarm_l bone (410.80 675.33 135.62) body (420.00 669.58 140.29) v (161 149 -593); 
[   25.436] [t38652] Cut call t+-0.899: K2_SetWorldRotation on Ass Scene Z from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 -45.85 0.00) bSweep=0 bTeleport=0 
[   25.436] [t38652] Cut call t+-0.899: K2_SetWorldRotation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 -66.71 0.00) bSweep=0 bTeleport=0 
[   25.436] [t38652] Cut call t+-0.899: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 68.75) bSweep=0 bTeleport=0 
[   25.436] [t38652] Frame probe 2 after his tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.57 707.21 94.84) v (-11 21 -94); lowerarm_l bone (410.80 675.33 135.62) body (420.00 669.58 140.29) v (161 149 -593); 
[   25.436] [t38652] Cut call t+-0.898: K2_SetActorLocation on Willie_BP_C_2147482023 from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 78.75) bSweep=0 bTeleport=1 ReturnValue=0 
[   25.436] [t38652] Cut call t+-0.898: SetLinearXLimit on NODE_AddPhysicsConstraintComponent-77 from ProcessEvent (C++ or the mod) @-1 
[   25.437] [t38652] Cut call t+-0.898: K2_SetWorldLocationAndRotation on SphereComponent_2147481953 from ProcessEvent (C++ or the mod) @-1 NewLocation=(485.07 701.81 117.82) NewRotation=(41.08 138.79 4.33) bSweep=0 bTeleport=0 
[   25.438] [t38652] Frame probe 3 pose start: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.62 707.27 92.50) v (-12 20 -97); lowerarm_l bone (410.80 675.33 135.62) body (425.76 674.73 129.57) v (158 156 -593); 
[   25.438] [t38652] Cut call t+-0.896: K2_SetWorldLocationAndRotation on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 11.25) NewRotation=(-0.00 -131.35 -0.00) bSweep=0 bTeleport=0 
[   25.439] [t38652] Frame probe 4 mesh placed (move): mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.63 707.27 94.84) v (-12 20 -97); lowerarm_l bone (413.43 673.70 135.62) body (423.06 668.69 140.29) v (158 156 -593); 
[   25.440] [t38652] Frame probe 5 mod tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.63 707.27 94.84) v (-12 20 -97); lowerarm_l bone (413.80 673.65 135.37) body (423.40 668.53 139.98) v (158 156 -593); 
[   25.441] [t38652] Cut call t+-0.894: K2_SetRelativeRotation on FollowCamera from ProcessEvent (C++ or the mod) @-1 NewRotation=(-20.00 0.00 -0.00) bSweep=0 bTeleport=0 
[   25.442] [t38652] Frame probe 6 before his tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.63 707.27 94.84) v (-12 20 -97); lowerarm_l bone (413.80 673.65 135.37) body (423.40 668.53 139.98) v (158 156 -593); 
[   25.442] [t38652] Cut call t+-0.893: K2_SetWorldRotation on Ass Scene Z from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 -41.35 0.00) bSweep=0 bTeleport=0 
[   25.442] [t38652] Cut call t+-0.893: K2_SetWorldRotation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 -64.79 0.00) bSweep=0 bTeleport=0 
[   25.442] [t38652] Cut call t+-0.892: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 68.75) bSweep=0 bTeleport=0 
[   25.442] [t38652] Frame probe 7 after his tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.63 707.27 94.84) v (-12 20 -97); lowerarm_l bone (413.80 673.65 135.37) body (423.40 668.53 139.98) v (158 156 -593); 
[   25.442] [t38652] Cut call t+-0.892: K2_SetActorLocation on Willie_BP_C_2147482023 from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 78.75) bSweep=0 bTeleport=1 ReturnValue=0 
[   25.443] [t38652] Cut call t+-0.892: SetLinearXLimit on NODE_AddPhysicsConstraintComponent-77 from ProcessEvent (C++ or the mod) @-1 
[   25.443] [t38652] Cut call t+-0.892: K2_SetWorldLocationAndRotation on SphereComponent_2147481953 from ProcessEvent (C++ or the mod) @-1 NewLocation=(485.17 702.60 116.85) NewRotation=(41.08 139.70 4.33) bSweep=0 bTeleport=0 
[   25.445] [t38652] Frame probe 8 pose start: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.65 707.43 91.27) v (-6 16 -200); lowerarm_l bone (413.80 673.65 135.37) body (429.72 675.11 125.41) v (122 117 -514); 
[   25.445] [t38652] Cut call t+-0.889: K2_SetWorldLocationAndRotation on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 11.25) NewRotation=(-0.00 -130.44 -0.00) bSweep=0 bTeleport=0 
[   25.445] [t38652] Frame probe 9 mesh placed (move): mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.64 707.28 94.84) v (-6 16 -200); lowerarm_l bone (414.34 673.35 135.37) body (424.03 668.38 139.98) v (122 117 -514); 
[   25.454] [t38652] Frame probe 10 mod tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.64 707.28 94.84) v (-6 16 -200); lowerarm_l bone (414.42 673.31 135.31) body (424.11 668.33 139.90) v (122 117 -514); 
[   25.454] [t38652] Cut call t+-0.880: K2_SetRelativeRotation on FollowCamera from ProcessEvent (C++ or the mod) @-1 NewRotation=(-20.00 0.00 -0.00) bSweep=0 bTeleport=0 
[   25.455] [t38652] Frame probe 11 before his tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.64 707.28 94.84) v (-6 16 -200); lowerarm_l bone (414.42 673.31 135.31) body (424.11 668.33 139.90) v (122 117 -514); 
[   25.455] [t38652] Cut call t+-0.879: K2_SetWorldRotation on Ass Scene Z from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 -40.44 0.00) bSweep=0 bTeleport=0 
[   25.455] [t38652] Cut call t+-0.879: K2_SetWorldRotation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 -63.55 0.00) bSweep=0 bTeleport=0 
[   25.455] [t38652] Cut call t+-0.879: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 68.75) bSweep=0 bTeleport=0 
[   25.456] [t38652] Frame probe 12 after his tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.64 707.28 94.84) v (-6 16 -200); lowerarm_l bone (414.42 673.31 135.31) body (424.11 668.33 139.90) v (122 117 -514); 
[   25.456] [t38652] Cut call t+-0.879: K2_SetActorLocation on Willie_BP_C_2147482023 from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 78.75) bSweep=0 bTeleport=1 ReturnValue=0 
[   25.456] [t38652] Cut call t+-0.879: SetLinearXLimit on NODE_AddPhysicsConstraintComponent-77 from ProcessEvent (C++ or the mod) @-1 
[   25.456] [t38652] Cut call t+-0.879: K2_SetWorldLocationAndRotation on SphereComponent_2147481953 from ProcessEvent (C++ or the mod) @-1 NewLocation=(485.50 704.23 116.46) NewRotation=(41.08 141.69 4.33) bSweep=0 bTeleport=0 
[   25.458] [t38652] Frame probe 13 pose start: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.75 707.39 91.58) v (-10 22 -119); lowerarm_l bone (414.42 673.31 135.31) body (429.09 673.76 129.37) v (119 158 -544); 
[   25.458] [t38652] Cut call t+-0.877: K2_SetWorldLocationAndRotation on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 11.25) NewRotation=(-0.00 -128.45 -0.00) bSweep=0 bTeleport=0 
[   25.458] [t38652] Frame probe 14 mesh placed (move): mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.66 707.31 94.84) v (-10 22 -119); lowerarm_l bone (415.64 672.70 135.31) body (425.49 668.06 139.90) v (119 158 -544); 
[   25.468] [t38652] Frame probe 15 mod tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.66 707.31 94.84) v (-10 22 -119); lowerarm_l bone (415.79 672.69 135.20) body (425.63 667.99 139.75) v (119 158 -544); 
[   25.468] [t38652] Cut call t+-0.866: K2_SetRelativeRotation on FollowCamera from ProcessEvent (C++ or the mod) @-1 NewRotation=(-20.00 0.00 -0.00) bSweep=0 bTeleport=0 
[   25.469] [t38652] Frame probe 16 before his tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.66 707.31 94.84) v (-10 22 -119); lowerarm_l bone (415.79 672.69 135.20) body (425.63 667.99 139.75) v (119 158 -544); 
[   25.469] [t38652] Cut call t+-0.865: K2_SetWorldRotation on Ass Scene Z from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 -38.45 0.00) bSweep=0 bTeleport=0 
[   25.469] [t38652] Cut call t+-0.865: K2_SetWorldRotation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 -62.21 0.00) bSweep=0 bTeleport=0 
[   25.469] [t38652] Cut call t+-0.865: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 68.75) bSweep=0 bTeleport=0 
[   25.470] [t38652] Frame probe 17 after his tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.66 707.31 94.84) v (-10 22 -119); lowerarm_l bone (415.79 672.69 135.20) body (425.63 667.99 139.75) v (119 158 -544); 
[   25.470] [t38652] Cut call t+-0.865: K2_SetActorLocation on Willie_BP_C_2147482023 from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 78.75) bSweep=0 bTeleport=1 ReturnValue=0 
[   25.470] [t38652] Cut call t+-0.865: SetLinearXLimit on NODE_AddPhysicsConstraintComponent-77 from ProcessEvent (C++ or the mod) @-1 
[   25.470] [t38652] Cut call t+-0.865: K2_SetWorldLocationAndRotation on SphereComponent_2147481953 from ProcessEvent (C++ or the mod) @-1 NewLocation=(485.72 705.99 115.96) NewRotation=(41.08 143.77 4.33) bSweep=0 bTeleport=0 
[   25.472] [t38652] Frame probe 18 pose start: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.74 707.40 92.26) v (-13 19 -97); lowerarm_l bone (415.79 672.69 135.20) body (430.42 673.74 129.46) v (124 167 -570); 
[   25.472] [t38652] Cut call t+-0.863: K2_SetWorldLocationAndRotation on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 11.25) NewRotation=(-0.00 -126.37 -0.00) bSweep=0 bTeleport=0 
[   25.472] [t38652] Frame probe 19 mesh placed (move): mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.69 707.34 94.84) v (-13 19 -97); lowerarm_l bone (417.09 672.10 135.20) body (427.09 667.76 139.75) v (124 167 -570); 
[   25.483] [t38652] Frame probe 20 mod tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.69 707.34 94.84) v (-13 19 -97); lowerarm_l bone (417.26 672.08 135.07) body (427.26 667.70 139.59) v (124 167 -570); 
[   25.483] [t38652] Cut call t+-0.851: K2_SetRelativeRotation on FollowCamera from ProcessEvent (C++ or the mod) @-1 NewRotation=(-20.00 0.00 -0.00) bSweep=0 bTeleport=0 
[   25.484] [t38652] Frame probe 21 before his tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.69 707.34 94.84) v (-13 19 -97); lowerarm_l bone (417.26 672.08 135.07) body (427.26 667.70 139.59) v (124 167 -570); 
[   25.484] [t38652] Cut call t+-0.851: K2_SetWorldRotation on Ass Scene Z from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 -36.37 0.00) bSweep=0 bTeleport=0 
[   25.484] [t38652] Cut call t+-0.851: K2_SetWorldRotation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 -60.77 0.00) bSweep=0 bTeleport=0 
[   25.484] [t38652] Cut call t+-0.850: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 68.75) bSweep=0 bTeleport=0 
[   25.484] [t38652] Frame probe 22 after his tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.69 707.34 94.84) v (-13 19 -97); lowerarm_l bone (417.26 672.08 135.07) body (427.26 667.70 139.59) v (124 167 -570); 
[   25.484] [t38652] Cut call t+-0.850: K2_SetActorLocation on Willie_BP_C_2147482023 from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 78.75) bSweep=0 bTeleport=1 ReturnValue=0 
[   25.485] [t38652] Cut call t+-0.850: SetLinearXLimit on NODE_AddPhysicsConstraintComponent-77 from ProcessEvent (C++ or the mod) @-1 
[   25.485] [t38652] Cut call t+-0.850: K2_SetWorldLocationAndRotation on SphereComponent_2147481953 from ProcessEvent (C++ or the mod) @-1 NewLocation=(485.88 707.91 115.41) NewRotation=(41.08 146.00 4.33) bSweep=0 bTeleport=0 
[   25.487] [t38652] Frame probe 23 pose start: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.77 707.41 92.41) v (-13 18 -100); lowerarm_l bone (417.26 672.08 135.07) body (431.93 673.69 129.21) v (126 178 -579); 
[   25.487] [t38652] Cut call t+-0.848: K2_SetWorldLocationAndRotation on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 11.25) NewRotation=(-0.00 -124.13 -0.00) bSweep=0 bTeleport=0 
[   25.487] [t38652] Frame probe 24 mesh placed (move): mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.71 707.38 94.84) v (-13 18 -100); lowerarm_l bone (418.67 671.51 135.07) body (428.84 667.51 139.59) v (126 178 -579); 
[   25.496] [t38652] Frame probe 25 mod tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.71 707.38 94.84) v (-13 18 -100); lowerarm_l bone (418.86 671.50 134.93) body (429.01 667.45 139.41) v (126 178 -579); 
[   25.496] [t38652] Cut call t+-0.838: K2_SetRelativeRotation on FollowCamera from ProcessEvent (C++ or the mod) @-1 NewRotation=(-20.00 0.00 -0.00) bSweep=0 bTeleport=0 
[   25.497] [t38652] Frame probe 26 before his tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.71 707.38 94.84) v (-13 18 -100); lowerarm_l bone (418.86 671.50 134.93) body (429.01 667.45 139.41) v (126 178 -579); 
[   25.497] [t38652] Cut call t+-0.838: K2_SetWorldRotation on Ass Scene Z from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 -34.13 0.00) bSweep=0 bTeleport=0 
[   25.497] [t38652] Cut call t+-0.838: K2_SetWorldRotation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 -59.26 0.00) bSweep=0 bTeleport=0 
[   25.497] [t38652] Cut call t+-0.838: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 68.75) bSweep=0 bTeleport=0 
[   25.497] [t38652] Frame probe 27 after his tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.71 707.38 94.84) v (-13 18 -100); lowerarm_l bone (418.86 671.50 134.93) body (429.01 667.45 139.41) v (126 178 -579); 
[   25.497] [t38652] Cut call t+-0.837: K2_SetActorLocation on Willie_BP_C_2147482023 from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 78.75) bSweep=0 bTeleport=1 ReturnValue=0 
[   25.497] [t38652] Cut call t+-0.837: SetLinearXLimit on NODE_AddPhysicsConstraintComponent-77 from ProcessEvent (C++ or the mod) @-1 
[   25.497] [t38652] Cut call t+-0.837: K2_SetWorldLocationAndRotation on SphereComponent_2147481953 from ProcessEvent (C++ or the mod) @-1 NewLocation=(485.98 709.53 114.81) NewRotation=(41.08 147.92 4.33) bSweep=0 bTeleport=0 
[   25.499] [t38652] Frame probe 28 pose start: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.80 707.44 92.39) v (-13 17 -103); lowerarm_l bone (418.86 671.50 134.93) body (433.52 673.68 128.96) v (126 186 -583); 
[   25.499] [t38652] Cut call t+-0.835: K2_SetWorldLocationAndRotation on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 11.25) NewRotation=(-0.00 -122.21 -0.00) bSweep=0 bTeleport=0 
[   25.499] [t38652] Frame probe 29 mesh placed (move): mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.73 707.41 94.84) v (-13 17 -103); lowerarm_l bone (420.09 671.06 134.93) body (430.37 667.35 139.41) v (126 186 -583); 
[   25.510] [t38652] Frame probe 30 mod tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.73 707.41 94.84) v (-13 17 -103); lowerarm_l bone (420.24 671.06 134.80) body (430.53 667.30 139.25) v (126 186 -583); 
[   25.510] [t38652] Cut call t+-0.824: K2_SetRelativeRotation on FollowCamera from ProcessEvent (C++ or the mod) @-1 NewRotation=(-20.00 0.00 -0.00) bSweep=0 bTeleport=0 
[   25.511] [t38652] Frame probe 31 before his tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.73 707.41 94.84) v (-13 17 -103); lowerarm_l bone (420.24 671.06 134.80) body (430.53 667.30 139.25) v (126 186 -583); 
[   25.511] [t38652] Cut call t+-0.823: K2_SetWorldRotation on Ass Scene Z from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 -32.21 0.00) bSweep=0 bTeleport=0 
[   25.511] [t38652] Cut call t+-0.823: K2_SetWorldRotation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 -57.66 0.00) bSweep=0 bTeleport=0 
[   25.511] [t38652] Cut call t+-0.823: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 68.75) bSweep=0 bTeleport=0 
[   25.512] [t38652] Frame probe 32 after his tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.73 707.41 94.84) v (-13 17 -103); lowerarm_l bone (420.24 671.06 134.80) body (430.53 667.30 139.25) v (126 186 -583); 
[   25.512] [t38652] Cut call t+-0.823: K2_SetActorLocation on Willie_BP_C_2147482023 from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 78.75) bSweep=0 bTeleport=1 ReturnValue=0 
[   25.512] [t38652] Cut call t+-0.823: SetLinearXLimit on NODE_AddPhysicsConstraintComponent-77 from ProcessEvent (C++ or the mod) @-1 
[   25.512] [t38652] Cut call t+-0.823: K2_SetWorldLocationAndRotation on SphereComponent_2147481953 from ProcessEvent (C++ or the mod) @-1 NewLocation=(486.03 711.35 114.26) NewRotation=(41.08 150.07 4.33) bSweep=0 bTeleport=0 
[   25.514] [t38652] Frame probe 33 pose start: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.83 707.48 92.36) v (-13 17 -105); lowerarm_l bone (420.24 671.06 134.80) body (434.82 673.69 128.75) v (118 192 -586); 
[   25.515] [t38652] Cut call t+-0.820: K2_SetWorldLocationAndRotation on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 11.25) NewRotation=(-0.00 -120.06 -0.00) bSweep=0 bTeleport=0 
[   25.515] [t38652] Frame probe 34 mesh placed (move): mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.76 707.45 94.84) v (-13 17 -105); lowerarm_l bone (421.64 670.62 134.80) body (432.05 667.25 139.25) v (118 192 -586); 
[   25.524] [t38652] Frame probe 35 mod tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.76 707.45 94.84) v (-13 17 -105); lowerarm_l bone (421.82 670.64 134.64) body (432.24 667.20 139.05) v (118 192 -586); 
[   25.524] [t38652] Cut call t+-0.811: K2_SetRelativeRotation on FollowCamera from ProcessEvent (C++ or the mod) @-1 NewRotation=(-20.00 0.00 -0.00) bSweep=0 bTeleport=0 
[   25.525] [t38652] Frame probe 36 before his tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.76 707.45 94.84) v (-13 17 -105); lowerarm_l bone (421.82 670.64 134.64) body (432.24 667.20 139.05) v (118 192 -586); 
[   25.525] [t38652] Cut call t+-0.810: K2_SetWorldRotation on Ass Scene Z from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 -30.06 0.00) bSweep=0 bTeleport=0 
[   25.525] [t38652] Cut call t+-0.810: K2_SetWorldRotation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 -56.01 0.00) bSweep=0 bTeleport=0 
[   25.525] [t38652] Cut call t+-0.810: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 68.75) bSweep=0 bTeleport=0 
[   25.525] [t38652] Frame probe 37 after his tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.76 707.45 94.84) v (-13 17 -105); lowerarm_l bone (421.82 670.64 134.64) body (432.24 667.20 139.05) v (118 192 -586); 
[   25.525] [t38652] Cut call t+-0.809: K2_SetActorLocation on Willie_BP_C_2147482023 from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 78.75) bSweep=0 bTeleport=1 ReturnValue=0 
[   25.525] [t38652] Cut call t+-0.809: SetLinearXLimit on NODE_AddPhysicsConstraintComponent-77 from ProcessEvent (C++ or the mod) @-1 
[   25.525] [t38652] Cut call t+-0.809: K2_SetWorldLocationAndRotation on SphereComponent_2147481953 from ProcessEvent (C++ or the mod) @-1 NewLocation=(486.02 713.04 113.64) NewRotation=(41.08 152.10 4.33) bSweep=0 bTeleport=0 
[   25.527] [t38652] Frame probe 38 pose start: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.84 707.52 92.33) v (-14 16 -106); lowerarm_l bone (421.82 670.64 134.64) body (436.26 673.76 128.53) v (112 197 -588); 
[   25.527] [t38652] Cut call t+-0.807: K2_SetWorldLocationAndRotation on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 NewLocation=(432.80 708.00 11.25) NewRotation=(-0.00 -118.04 -0.00) bSweep=0 bTeleport=0 
[   25.527] [t38652] Frame probe 39 mesh placed (move): mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.77 707.48 94.84) v (-14 16 -106); lowerarm_l bone (423.15 670.27 134.64) body (433.68 667.21 139.05) v (112 197 -588); 
[   25.537] [t38652] Frame probe 40 mod tick: mesh (432.80 708.00 11.25); pelvis bone (432.80 708.00 95.15) body (433.77 707.48 94.84) v (-14 16 -106); lowerarm_l bone (423.30 670.29 134.51) body (433.83 667.18 138.87) v (112 197 -588); 
```

### r27_vrcut_body_trace
```
[   25.077] [t23512] Frame probe 1 before his tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-19 -13 -93); lowerarm_l bone (724.75 425.82 106.17) body (719.76 427.03 95.52) v (151 -120 -6); 
[   25.077] [t23512] Cut call t+-0.899: K2_SetWorldRotation on Ass Scene Z from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 17.13 0.00) bSweep=0 bTeleport=0 
[   25.077] [t23512] Cut call t+-0.899: K2_SetWorldRotation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 17.14 0.00) bSweep=0 bTeleport=0 
[   25.077] [t23512] Cut call t+-0.899: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 68.75) bSweep=0 bTeleport=0 
[   25.077] [t23512] Frame probe 2 after his tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-19 -13 -93); lowerarm_l bone (724.75 425.82 106.17) body (719.76 427.03 95.52) v (151 -120 -6); 
[   25.078] [t23512] Cut call t+-0.898: K2_SetActorLocation on Willie_BP_C_2147481978 from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 78.75) bSweep=0 bTeleport=1 ReturnValue=0 
[   25.078] [t23512] Cut call t+-0.898: K2_SetWorldLocationAndRotation on SphereComponent_2147481906 from ProcessEvent (C++ or the mod) @-1 NewLocation=(754.85 483.16 129.51) NewRotation=(41.08 -162.74 4.33) bSweep=0 bTeleport=0 
[   25.080] [t23512] Frame probe 3 pose start: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.10 442.37 92.53) v (-19 -13 -93); lowerarm_l bone (724.75 425.82 106.17) body (721.90 424.78 98.60) v (142 -106 -5); 
[   25.080] [t23512] Cut call t+-0.896: K2_SetWorldLocationAndRotation on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 11.25) NewRotation=(-0.00 -72.87 -0.00) bSweep=0 bTeleport=0 
[   25.080] [t23512] Frame probe 4 mesh placed (move): mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.10 442.37 92.53) v (-19 -13 -93); lowerarm_l bone (724.75 425.82 106.17) body (721.90 424.78 98.60) v (142 -106 -5); 
[   25.090] [t23512] Frame probe 5 mod tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-19 -13 -93); lowerarm_l bone (724.82 425.89 106.06) body (719.78 426.98 95.42) v (142 -106 -5); 
[   25.090] [t23512] Cut call t+-0.886: K2_SetRelativeRotation on FollowCamera from ProcessEvent (C++ or the mod) @-1 NewRotation=(-20.00 0.00 -0.00) bSweep=0 bTeleport=0 
[   25.091] [t23512] Frame probe 6 before his tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-19 -13 -93); lowerarm_l bone (724.82 425.89 106.06) body (719.78 426.98 95.42) v (142 -106 -5); 
[   25.091] [t23512] Cut call t+-0.885: K2_SetWorldRotation on Ass Scene Z from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 17.13 0.00) bSweep=0 bTeleport=0 
[   25.091] [t23512] Cut call t+-0.885: K2_SetWorldRotation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 17.14 0.00) bSweep=0 bTeleport=0 
[   25.091] [t23512] Cut call t+-0.885: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 68.75) bSweep=0 bTeleport=0 
[   25.091] [t23512] Frame probe 7 after his tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-19 -13 -93); lowerarm_l bone (724.82 425.89 106.06) body (719.78 426.98 95.42) v (142 -106 -5); 
[   25.091] [t23512] Cut call t+-0.885: K2_SetActorLocation on Willie_BP_C_2147481978 from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 78.75) bSweep=0 bTeleport=1 ReturnValue=0 
[   25.091] [t23512] Cut call t+-0.884: K2_SetWorldLocationAndRotation on SphereComponent_2147481906 from ProcessEvent (C++ or the mod) @-1 NewLocation=(754.39 482.92 128.82) NewRotation=(41.08 -162.74 4.33) bSweep=0 bTeleport=0 
[   25.094] [t23512] Frame probe 8 pose start: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.12 442.37 92.49) v (-17 -13 -99); lowerarm_l bone (724.82 425.89 106.06) body (721.87 424.84 98.59) v (137 -95 6); 
[   25.094] [t23512] Cut call t+-0.882: K2_SetWorldLocationAndRotation on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 11.25) NewRotation=(-0.00 -72.87 -0.00) bSweep=0 bTeleport=0 
[   25.094] [t23512] Frame probe 9 mesh placed (move): mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.12 442.37 92.49) v (-17 -13 -99); lowerarm_l bone (724.82 425.89 106.06) body (721.87 424.84 98.59) v (137 -95 6); 
[   25.104] [t23512] Frame probe 10 mod tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-17 -13 -99); lowerarm_l bone (724.88 425.96 105.95) body (719.82 426.93 95.31) v (137 -95 6); 
[   25.104] [t23512] Cut call t+-0.871: K2_SetRelativeRotation on FollowCamera from ProcessEvent (C++ or the mod) @-1 NewRotation=(-20.00 0.00 -0.00) bSweep=0 bTeleport=0 
[   25.105] [t23512] Frame probe 11 before his tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-17 -13 -99); lowerarm_l bone (724.88 425.96 105.95) body (719.82 426.93 95.31) v (137 -95 6); 
[   25.105] [t23512] Cut call t+-0.871: K2_SetWorldRotation on Ass Scene Z from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 17.13 0.00) bSweep=0 bTeleport=0 
[   25.105] [t23512] Cut call t+-0.871: K2_SetWorldRotation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 17.14 0.00) bSweep=0 bTeleport=0 
[   25.105] [t23512] Cut call t+-0.871: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 68.75) bSweep=0 bTeleport=0 
[   25.105] [t23512] Frame probe 12 after his tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-17 -13 -99); lowerarm_l bone (724.88 425.96 105.95) body (719.82 426.93 95.31) v (137 -95 6); 
[   25.106] [t23512] Cut call t+-0.870: K2_SetActorLocation on Willie_BP_C_2147481978 from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 78.75) bSweep=0 bTeleport=1 ReturnValue=0 
[   25.106] [t23512] Cut call t+-0.870: K2_SetWorldLocationAndRotation on SphereComponent_2147481906 from ProcessEvent (C++ or the mod) @-1 NewLocation=(755.75 483.11 128.84) NewRotation=(41.08 -162.74 4.33) bSweep=0 bTeleport=0 
[   25.108] [t23512] Frame probe 13 pose start: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.14 442.36 92.48) v (-18 -13 -96); lowerarm_l bone (724.88 425.96 105.95) body (721.89 424.86 98.42) v (133 -89 -4); 
[   25.108] [t23512] Cut call t+-0.868: K2_SetWorldLocationAndRotation on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 11.25) NewRotation=(-0.00 -72.87 -0.00) bSweep=0 bTeleport=0 
[   25.108] [t23512] Frame probe 14 mesh placed (move): mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.14 442.36 92.48) v (-18 -13 -96); lowerarm_l bone (724.88 425.96 105.95) body (721.89 424.86 98.42) v (133 -89 -4); 
[   25.117] [t23512] Frame probe 15 mod tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-18 -13 -96); lowerarm_l bone (724.96 426.02 105.84) body (719.88 426.88 95.20) v (133 -89 -4); 
[   25.118] [t23512] Cut call t+-0.858: K2_SetRelativeRotation on FollowCamera from ProcessEvent (C++ or the mod) @-1 NewRotation=(-20.00 0.00 -0.00) bSweep=0 bTeleport=0 
[   25.118] [t23512] Frame probe 16 before his tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-18 -13 -96); lowerarm_l bone (724.96 426.02 105.84) body (719.88 426.88 95.20) v (133 -89 -4); 
[   25.119] [t23512] Cut call t+-0.857: K2_SetWorldRotation on Ass Scene Z from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 17.13 0.00) bSweep=0 bTeleport=0 
[   25.119] [t23512] Cut call t+-0.857: K2_SetWorldRotation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 17.14 0.00) bSweep=0 bTeleport=0 
[   25.119] [t23512] Cut call t+-0.857: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 68.75) bSweep=0 bTeleport=0 
[   25.119] [t23512] Frame probe 17 after his tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-18 -13 -96); lowerarm_l bone (724.96 426.02 105.84) body (719.88 426.88 95.20) v (133 -89 -4); 
[   25.119] [t23512] Cut call t+-0.857: K2_SetActorLocation on Willie_BP_C_2147481978 from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 78.75) bSweep=0 bTeleport=1 ReturnValue=0 
[   25.119] [t23512] Cut call t+-0.857: K2_SetWorldLocationAndRotation on SphereComponent_2147481906 from ProcessEvent (C++ or the mod) @-1 NewLocation=(754.98 482.80 128.28) NewRotation=(41.08 -162.74 4.33) bSweep=0 bTeleport=0 
[   25.121] [t23512] Frame probe 18 pose start: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.13 442.36 92.47) v (-17 -13 -99); lowerarm_l bone (724.96 426.02 105.84) body (721.96 424.83 98.32) v (133 -85 2); 
[   25.121] [t23512] Cut call t+-0.854: K2_SetWorldLocationAndRotation on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 11.25) NewRotation=(-0.00 -72.87 -0.00) bSweep=0 bTeleport=0 
[   25.121] [t23512] Frame probe 19 mesh placed (move): mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.13 442.36 92.47) v (-17 -13 -99); lowerarm_l bone (724.96 426.02 105.84) body (721.96 424.83 98.32) v (133 -85 2); 
[   25.131] [t23512] Frame probe 20 mod tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-17 -13 -99); lowerarm_l bone (725.05 426.07 105.73) body (719.96 426.82 95.09) v (133 -85 2); 
[   25.132] [t23512] Cut call t+-0.844: K2_SetRelativeRotation on FollowCamera from ProcessEvent (C++ or the mod) @-1 NewRotation=(-20.00 0.00 -0.00) bSweep=0 bTeleport=0 
[   25.132] [t23512] Frame probe 21 before his tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-17 -13 -99); lowerarm_l bone (725.05 426.07 105.73) body (719.96 426.82 95.09) v (133 -85 2); 
[   25.132] [t23512] Cut call t+-0.843: K2_SetWorldRotation on Ass Scene Z from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 17.13 0.00) bSweep=0 bTeleport=0 
[   25.132] [t23512] Cut call t+-0.843: K2_SetWorldRotation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 17.14 0.00) bSweep=0 bTeleport=0 
[   25.133] [t23512] Cut call t+-0.843: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 68.75) bSweep=0 bTeleport=0 
[   25.133] [t23512] Frame probe 22 after his tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-17 -13 -99); lowerarm_l bone (725.05 426.07 105.73) body (719.96 426.82 95.09) v (133 -85 2); 
[   25.133] [t23512] Cut call t+-0.843: K2_SetActorLocation on Willie_BP_C_2147481978 from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 78.75) bSweep=0 bTeleport=1 ReturnValue=0 
[   25.133] [t23512] Cut call t+-0.843: K2_SetWorldLocationAndRotation on SphereComponent_2147481906 from ProcessEvent (C++ or the mod) @-1 NewLocation=(755.15 482.70 128.07) NewRotation=(41.08 -162.74 4.33) bSweep=0 bTeleport=0 
[   25.135] [t23512] Frame probe 23 pose start: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.14 442.35 92.45) v (-17 -14 -100); lowerarm_l bone (725.05 426.07 105.73) body (722.08 424.77 98.23) v (134 -84 4); 
[   25.135] [t23512] Cut call t+-0.840: K2_SetWorldLocationAndRotation on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 11.25) NewRotation=(-0.00 -72.87 -0.00) bSweep=0 bTeleport=0 
[   25.135] [t23512] Frame probe 24 mesh placed (move): mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.14 442.35 92.45) v (-17 -14 -100); lowerarm_l bone (725.05 426.07 105.73) body (722.08 424.77 98.23) v (134 -84 4); 
[   25.145] [t23512] Frame probe 25 mod tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-17 -14 -100); lowerarm_l bone (725.16 426.12 105.62) body (720.06 426.76 94.98) v (134 -84 4); 
[   25.146] [t23512] Cut call t+-0.830: K2_SetRelativeRotation on FollowCamera from ProcessEvent (C++ or the mod) @-1 NewRotation=(-20.00 0.00 -0.00) bSweep=0 bTeleport=0 
[   25.147] [t23512] Frame probe 26 before his tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-17 -14 -100); lowerarm_l bone (725.16 426.12 105.62) body (720.06 426.76 94.98) v (134 -84 4); 
[   25.147] [t23512] Cut call t+-0.829: K2_SetWorldRotation on Ass Scene Z from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 17.13 0.00) bSweep=0 bTeleport=0 
[   25.147] [t23512] Cut call t+-0.829: K2_SetWorldRotation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 17.14 0.00) bSweep=0 bTeleport=0 
[   25.147] [t23512] Cut call t+-0.829: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 68.75) bSweep=0 bTeleport=0 
[   25.147] [t23512] Frame probe 27 after his tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-17 -14 -100); lowerarm_l bone (725.16 426.12 105.62) body (720.06 426.76 94.98) v (134 -84 4); 
[   25.147] [t23512] Cut call t+-0.828: K2_SetActorLocation on Willie_BP_C_2147481978 from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 78.75) bSweep=0 bTeleport=1 ReturnValue=0 
[   25.148] [t23512] Cut call t+-0.828: K2_SetWorldLocationAndRotation on SphereComponent_2147481906 from ProcessEvent (C++ or the mod) @-1 NewLocation=(755.41 482.62 127.82) NewRotation=(41.08 -162.74 4.33) bSweep=0 bTeleport=0 
[   25.150] [t23512] Frame probe 28 pose start: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.15 442.34 92.44) v (-18 -14 -100); lowerarm_l bone (725.16 426.12 105.62) body (722.23 424.68 98.10) v (136 -84 3); 
[   25.150] [t23512] Cut call t+-0.826: K2_SetWorldLocationAndRotation on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 11.25) NewRotation=(-0.00 -72.87 -0.00) bSweep=0 bTeleport=0 
[   25.150] [t23512] Frame probe 29 mesh placed (move): mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.15 442.34 92.44) v (-18 -14 -100); lowerarm_l bone (725.16 426.12 105.62) body (722.23 424.68 98.10) v (136 -84 3); 
[   25.159] [t23512] Frame probe 30 mod tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-18 -14 -100); lowerarm_l bone (725.28 426.16 105.51) body (720.19 426.71 94.86) v (136 -84 3); 
[   25.159] [t23512] Cut call t+-0.816: K2_SetRelativeRotation on FollowCamera from ProcessEvent (C++ or the mod) @-1 NewRotation=(-20.00 0.00 -0.00) bSweep=0 bTeleport=0 
[   25.160] [t23512] Frame probe 31 before his tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-18 -14 -100); lowerarm_l bone (725.28 426.16 105.51) body (720.19 426.71 94.86) v (136 -84 3); 
[   25.160] [t23512] Cut call t+-0.816: K2_SetWorldRotation on Ass Scene Z from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 17.13 0.00) bSweep=0 bTeleport=0 
[   25.160] [t23512] Cut call t+-0.816: K2_SetWorldRotation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 17.15 0.00) bSweep=0 bTeleport=0 
[   25.160] [t23512] Cut call t+-0.815: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 68.75) bSweep=0 bTeleport=0 
[   25.161] [t23512] Frame probe 32 after his tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-18 -14 -100); lowerarm_l bone (725.28 426.16 105.51) body (720.19 426.71 94.86) v (136 -84 3); 
[   25.161] [t23512] Cut call t+-0.815: K2_SetActorLocation on Willie_BP_C_2147481978 from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 78.75) bSweep=0 bTeleport=1 ReturnValue=0 
[   25.161] [t23512] Cut call t+-0.815: K2_SetWorldLocationAndRotation on SphereComponent_2147481906 from ProcessEvent (C++ or the mod) @-1 NewLocation=(755.68 482.54 127.54) NewRotation=(41.08 -162.74 4.33) bSweep=0 bTeleport=0 
[   25.163] [t23512] Frame probe 33 pose start: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.15 442.33 92.44) v (-18 -14 -100); lowerarm_l bone (725.28 426.16 105.51) body (722.42 424.58 97.96) v (138 -85 2); 
[   25.163] [t23512] Cut call t+-0.812: K2_SetWorldLocationAndRotation on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 11.25) NewRotation=(-0.00 -72.87 -0.00) bSweep=0 bTeleport=0 
[   25.163] [t23512] Frame probe 34 mesh placed (move): mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.15 442.33 92.44) v (-18 -14 -100); lowerarm_l bone (725.28 426.16 105.51) body (722.42 424.58 97.96) v (138 -85 2); 
[   25.173] [t23512] Frame probe 35 mod tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-18 -14 -100); lowerarm_l bone (725.40 426.20 105.40) body (720.32 426.66 94.73) v (138 -85 2); 
[   25.173] [t23512] Cut call t+-0.802: K2_SetRelativeRotation on FollowCamera from ProcessEvent (C++ or the mod) @-1 NewRotation=(-20.00 0.00 -0.00) bSweep=0 bTeleport=0 
[   25.174] [t23512] Frame probe 36 before his tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-18 -14 -100); lowerarm_l bone (725.40 426.20 105.40) body (720.32 426.66 94.73) v (138 -85 2); 
[   25.174] [t23512] Cut call t+-0.801: K2_SetWorldRotation on Ass Scene Z from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 17.13 0.00) bSweep=0 bTeleport=0 
[   25.174] [t23512] Cut call t+-0.801: K2_SetWorldRotation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewRotation=(0.00 17.15 0.00) bSweep=0 bTeleport=0 
[   25.175] [t23512] Cut call t+-0.801: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 68.75) bSweep=0 bTeleport=0 
[   25.175] [t23512] Frame probe 37 after his tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-18 -14 -100); lowerarm_l bone (725.40 426.20 105.40) body (720.32 426.66 94.73) v (138 -85 2); 
[   25.175] [t23512] Cut call t+-0.801: K2_SetActorLocation on Willie_BP_C_2147481978 from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 78.75) bSweep=0 bTeleport=1 ReturnValue=0 
[   25.175] [t23512] Cut call t+-0.801: K2_SetWorldLocationAndRotation on SphereComponent_2147481906 from ProcessEvent (C++ or the mod) @-1 NewLocation=(755.95 482.45 127.29) NewRotation=(41.08 -162.74 4.33) bSweep=0 bTeleport=0 
[   25.177] [t23512] Frame probe 38 pose start: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.15 442.32 92.44) v (-18 -15 -100); lowerarm_l bone (725.40 426.20 105.40) body (722.62 424.48 97.85) v (142 -86 3); 
[   25.177] [t23512] Cut call t+-0.798: K2_SetWorldLocationAndRotation on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 NewLocation=(722.00 442.11 11.25) NewRotation=(-0.00 -72.87 -0.00) bSweep=0 bTeleport=0 
[   25.177] [t23512] Frame probe 39 mesh placed (move): mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.15 442.32 92.44) v (-18 -15 -100); lowerarm_l bone (725.40 426.20 105.40) body (722.62 424.48 97.85) v (142 -86 3); 
[   25.187] [t23512] Frame probe 40 mod tick: mesh (722.00 442.11 11.25); pelvis bone (722.00 442.11 95.15) body (723.06 442.44 94.84) v (-18 -15 -100); lowerarm_l bone (725.21 424.93 105.36) body (720.33 425.97 94.65) v (142 -86 3); 
```

## results
```
r27_vr_body_trace                        shared  pass      pass 1 fail 0   11 s spawn 433 708 fps 71.7
r27_vrcut_body_trace                     shared  pass      pass 1 fail 0   11 s spawn 722 442 fps 71.5
```
