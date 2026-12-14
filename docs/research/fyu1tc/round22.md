# fyu1tc round 22: what stops the hold at t+0.23 s in VR (no install)

Built commit **611e3f1d**, main.dll SHA1 CD6165007E7840D2C12BFEB3F01948159AD5852A (test only). The installed dll is still 617F3CC7; nothing was installed. All 5 cases passed their checks at 71.4-71.6 fps. Half Sword was not running.

## Answer

**At t+0.221-0.223 s the game itself calls `SetLinearBreakable` on the hold (NODE_AddPhysicsConstraintComponent-61), in flat and in VR alike.** Apart from the per-tick capsule/IK moves, it is the only traced call on the hold, the copy or his components after the cut's first 6 ms.
- The calls match in flat and VR: the same functions, in the same order, at the same times (within 2 ms).
- The difference is the load on the hold at that moment:
  - Flat: the force reading is lin 13-79 (arm) / 6-29 (foot), so it does not break.
  - VR: it is lin 702-935 (this round), 797-1100 (round 21), so it breaks within the next tick. The force reading freezes at t+0.229-0.231, while `IsBroken` still reads 0.
- This also explains round 21's "unbreakable" test failing: the mod made the hold unbreakable once at t+0, and the game's own `SetLinearBreakable(true, threshold)` at t+0.22 switched breaking back on.

| case | SetLinearBreakable on the hold | force freezes | force at freeze |
|---|---|---|---|
| r22_flat_arm_cut | t+0.221 | never | max lin 79 over 0.5 s |
| r22_flat_foot_cut | t+0.221 | never | max lin 29 over 0.5 s |
| r22_vr_arm_cut_1 | t+0.223 | t+0.231 | force lin 702 ang 2606, |
| r22_vr_arm_cut_2 | t+0.221 | t+0.229 | force lin 875 ang 3538, |
| r22_vr_foot_cut | t+0.223 | t+0.231 | force lin 935 ang 203, |

## Where the call comes from (behaviour, in my own words)

The trace shows the call came through ProcessEvent with no Blueprint caller. That fits code resuming after a latent delay. In the game's dismember event chain:
- After the cut, the game moves blood to the cut-off part, then **waits 0.2 s**. That 0.2 s plus the tick it resumes in gives the t+0.221-0.223 seen in every case.
- After the wait it skips zombies, checks the hold is still valid, and picks a **break threshold by body part**, multiplied by 1.5.
  - Forearm and calf: 100000 x 1.5 = **150000**. Foot: 50000 x 1.5 = **75000**.
  - One part gets 0, and the upper-body part gets 200000 or 0 depending on which upper-body bits are hidden.
- It then makes the hold **linear-breakable** at that threshold.
- Nothing in that path depends on VR. The same call with the same threshold runs in both modes.
- I found no delay inside the Dismember Function Delayed function itself; the delays are in the event chain around it.

**Why it breaks in VR and not flat:** the hold's load. In VR his stump body is posed (kinematic) and carries a large velocity it does not actually move at: round 21 measured 350-890 cm/s on the forearm while it moves about 50 cm/s. The hold drags the 2.25 kg copy along against it, and the force reading is 10-70x flat's.

**Not verified:** that the logged force and the threshold are in the same units. Taken at face value, the logged VR forces (702-1100) are far below 75000-150000. But the hold breaks in the first tick after breaking is switched on, only in VR, every time. So the load is over the threshold as the engine measures it.

## Cut hold lines around the freeze (verbatim)

### r22_vr_arm_cut_1
```
[   23.605] [t30776] Cut hold t+0.189: force lin 80 ang 311, broken 0, lowerarm_l bodies his (407 684 108) 228 cm/s copy (414 685 106) 231 cm/s, 8.1 cm apart
[   23.619] [t30776] Cut hold t+0.203: force lin 98 ang 372, broken 0, lowerarm_l bodies his (407 684 108) 226 cm/s copy (415 685 105) 228 cm/s, 8.3 cm apart
[   23.634] [t30776] Cut hold t+0.217: force lin 106 ang 384, broken 0, lowerarm_l bodies his (407 685 107) 224 cm/s copy (415 685 104) 226 cm/s, 8.2 cm apart
[   23.634] [t30776] Cut call t+0.223: SetLinearBreakable on NODE_AddPhysicsConstraintComponent-61 from ProcessEvent (C++ or the mod) @-1
[   23.647] [t30776] Cut hold t+0.231: force lin 702 ang 2606, broken 0, lowerarm_l bodies his (408 686 106) 641 cm/s copy (413 686 104) 163 cm/s, 5.6 cm apart
[   23.661] [t30776] Cut hold t+0.244: force lin 702 ang 2606, broken 0, lowerarm_l bodies his (408 686 104) 565 cm/s copy (411 686 103) 161 cm/s, 3.3 cm apart
[   23.676] [t30776] Cut hold t+0.259: force lin 702 ang 2606, broken 0, lowerarm_l bodies his (408 687 104) 498 cm/s copy (409 686 102) 162 cm/s, 2.4 cm apart
```

### r22_flat_arm_cut
```
[   24.603] [t43748] Cut hold t+0.188: force lin 19 ang 90, broken 0, lowerarm_l bodies his (464 967 76) 50 cm/s copy (464 967 76) 50 cm/s, 0.1 cm apart
[   24.617] [t43748] Cut hold t+0.202: force lin 18 ang 108, broken 0, lowerarm_l bodies his (464 966 76) 50 cm/s copy (464 966 76) 50 cm/s, 0.1 cm apart
[   24.630] [t43748] Cut hold t+0.216: force lin 17 ang 105, broken 0, lowerarm_l bodies his (464 966 76) 52 cm/s copy (464 966 76) 52 cm/s, 0.1 cm apart
[   24.630] [t43748] Cut call t+0.221: SetLinearBreakable on NODE_AddPhysicsConstraintComponent-61 from ProcessEvent (C++ or the mod) @-1
[   24.644] [t43748] Cut hold t+0.230: force lin 17 ang 100, broken 0, lowerarm_l bodies his (463 965 77) 53 cm/s copy (464 965 76) 53 cm/s, 0.1 cm apart
[   24.658] [t43748] Cut hold t+0.243: force lin 17 ang 95, broken 0, lowerarm_l bodies his (463 964 77) 55 cm/s copy (463 964 77) 55 cm/s, 0.1 cm apart
[   24.672] [t43748] Cut hold t+0.257: force lin 16 ang 91, broken 0, lowerarm_l bodies his (463 964 77) 57 cm/s copy (463 964 77) 57 cm/s, 0.1 cm apart
```

### r22_vr_foot_cut
```
[   23.800] [t48000] Cut hold t+0.189: force lin 317 ang 1722, broken 0, foot_r bodies his (464 483 14) 72 cm/s copy (469 480 23) 39 cm/s, 10.6 cm apart
[   23.814] [t48000] Cut hold t+0.203: force lin 312 ang 1693, broken 0, foot_r bodies his (464 483 14) 74 cm/s copy (469 480 23) 40 cm/s, 10.5 cm apart
[   23.827] [t48000] Cut hold t+0.216: force lin 321 ang 1742, broken 0, foot_r bodies his (464 483 14) 74 cm/s copy (469 480 23) 40 cm/s, 10.5 cm apart
[   23.827] [t48000] Cut call t+0.223: SetLinearBreakable on NODE_AddPhysicsConstraintComponent-61 from ProcessEvent (C++ or the mod) @-1
[   23.842] [t48000] Cut hold t+0.231: force lin 935 ang 203, broken 0, foot_r bodies his (464 483 14) 137 cm/s copy (469 481 17) 460 cm/s, 6.2 cm apart
[   23.855] [t48000] Cut hold t+0.244: force lin 935 ang 203, broken 0, foot_r bodies his (464 483 14) 95 cm/s copy (469 481 10) 468 cm/s, 6.6 cm apart
[   23.870] [t48000] Cut hold t+0.259: force lin 935 ang 203, broken 0, foot_r bodies his (464 483 14) 83 cm/s copy (468 481 6) 53 cm/s, 10.2 cm apart
```

## Calls in t+0.18..0.26 in VR that flat does not have

None. Both have exactly one call there besides the capsule/foot/knee IK moves, which come every tick in both: `SetLinearBreakable on NODE_AddPhysicsConstraintComponent-61` (flat t+0.221, VR t+0.221 / 0.223).

## Every Cut call line, r22_vr_arm_cut_1 (verbatim)
```
[   23.412] [t30776] Cut call t+0.000: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-39 from ProcessEvent (C++ or the mod) @-1
[   23.412] [t30776] Cut call t+0.000: SetPhysicsAsset on NODE_AddSkeletalMeshComponent-39 from ProcessEvent (C++ or the mod) @-1
[   23.412] [t30776] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31 from ProcessEvent (C++ or the mod) @-1
[   23.412] [t30776] Cut call t+0.001: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31 from ProcessEvent (C++ or the mod) @-1
[   23.412] [t30776] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31_0 from ProcessEvent (C++ or the mod) @-1
[   23.412] [t30776] Cut call t+0.001: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31_0 from ProcessEvent (C++ or the mod) @-1
[   23.412] [t30776] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31_1 from ProcessEvent (C++ or the mod) @-1
[   23.412] [t30776] Cut call t+0.001: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31_1 from ProcessEvent (C++ or the mod) @-1
[   23.412] [t30776] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31_2 from ProcessEvent (C++ or the mod) @-1
[   23.412] [t30776] Cut call t+0.001: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31_2 from ProcessEvent (C++ or the mod) @-1
[   23.412] [t30776] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31_3 from ProcessEvent (C++ or the mod) @-1
[   23.412] [t30776] Cut call t+0.001: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31_3 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31_4 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.001: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31_4 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31_5 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31_5 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetSimulatePhysics on NODE_AddSkeletalMeshComponent-39 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetAllBodiesSimulatePhysics on NODE_AddSkeletalMeshComponent-39 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetConstraintProfileForAll on NODE_AddSkeletalMeshComponent-39 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetConstrainedComponents on NODE_AddPhysicsConstraintComponent-61 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: HideBoneByName on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetAllBodiesBelowPhysicsDisabled on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetAllBodiesBelowSimulatePhysics on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: HideBoneByName on SK_Skeleton from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetAllBodiesBelowPhysicsDisabled on SK_Skeleton from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetAllBodiesBelowSimulatePhysics on SK_Skeleton from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: HideBoneByName on CharacterMesh_Head from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetAllBodiesBelowPhysicsDisabled on CharacterMesh_Head from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetAllBodiesBelowSimulatePhysics on CharacterMesh_Head from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: HideBoneByName on NODE_AddSkeletalMeshComponent-13 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetAllBodiesBelowPhysicsDisabled on NODE_AddSkeletalMeshComponent-13 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetAllBodiesBelowSimulatePhysics on NODE_AddSkeletalMeshComponent-13 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: HideBoneByName on NODE_AddSkeletalMeshComponent-13_0 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetAllBodiesBelowPhysicsDisabled on NODE_AddSkeletalMeshComponent-13_0 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetAllBodiesBelowSimulatePhysics on NODE_AddSkeletalMeshComponent-13_0 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: HideBoneByName on NODE_AddSkeletalMeshComponent-13_1 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetAllBodiesBelowPhysicsDisabled on NODE_AddSkeletalMeshComponent-13_1 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetAllBodiesBelowSimulatePhysics on NODE_AddSkeletalMeshComponent-13_1 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: HideBoneByName on NODE_AddSkeletalMeshComponent-13_2 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetAllBodiesBelowPhysicsDisabled on NODE_AddSkeletalMeshComponent-13_2 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetAllBodiesBelowSimulatePhysics on NODE_AddSkeletalMeshComponent-13_2 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: HideBoneByName on NODE_AddSkeletalMeshComponent-13_3 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetAllBodiesBelowPhysicsDisabled on NODE_AddSkeletalMeshComponent-13_3 from ProcessEvent (C++ or the mod) @-1
[   23.413] [t30776] Cut call t+0.002: SetAllBodiesBelowSimulatePhysics on NODE_AddSkeletalMeshComponent-13_3 from ProcessEvent (C++ or the mod) @-1
[   23.416] [t30776] Cut call t+0.005: K2_AttachToComponent on NODE_AddSceneComponent-2 from ProcessEvent (C++ or the mod) @-1
[   23.416] [t30776] Cut call t+0.005: K2_AttachToComponent on NODE_AddSceneComponent-3 from ProcessEvent (C++ or the mod) @-1
[   23.425] [t30776] Cut call t+0.014: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.426] [t30776] Cut call t+0.015: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.426] [t30776] Cut call t+0.015: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.426] [t30776] Cut call t+0.015: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.426] [t30776] Cut call t+0.015: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.438] [t30776] Cut call t+0.027: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.438] [t30776] Cut call t+0.027: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.438] [t30776] Cut call t+0.027: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.438] [t30776] Cut call t+0.027: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.438] [t30776] Cut call t+0.027: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.452] [t30776] Cut call t+0.041: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.452] [t30776] Cut call t+0.041: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.452] [t30776] Cut call t+0.041: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.452] [t30776] Cut call t+0.041: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.452] [t30776] Cut call t+0.041: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.465] [t30776] Cut call t+0.054: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.466] [t30776] Cut call t+0.054: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.466] [t30776] Cut call t+0.054: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.466] [t30776] Cut call t+0.054: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.466] [t30776] Cut call t+0.054: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.481] [t30776] Cut call t+0.069: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.481] [t30776] Cut call t+0.070: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.481] [t30776] Cut call t+0.070: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.481] [t30776] Cut call t+0.070: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.481] [t30776] Cut call t+0.070: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.493] [t30776] Cut call t+0.082: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.494] [t30776] Cut call t+0.082: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.494] [t30776] Cut call t+0.082: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.494] [t30776] Cut call t+0.082: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.494] [t30776] Cut call t+0.083: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.508] [t30776] Cut call t+0.097: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.508] [t30776] Cut call t+0.097: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.508] [t30776] Cut call t+0.097: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.508] [t30776] Cut call t+0.097: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.508] [t30776] Cut call t+0.097: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.521] [t30776] Cut call t+0.110: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.521] [t30776] Cut call t+0.110: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.521] [t30776] Cut call t+0.110: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.521] [t30776] Cut call t+0.110: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.521] [t30776] Cut call t+0.110: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.535] [t30776] Cut call t+0.124: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.535] [t30776] Cut call t+0.124: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.535] [t30776] Cut call t+0.124: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.535] [t30776] Cut call t+0.124: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.535] [t30776] Cut call t+0.124: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.549] [t30776] Cut call t+0.138: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.549] [t30776] Cut call t+0.138: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.549] [t30776] Cut call t+0.138: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.549] [t30776] Cut call t+0.138: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.549] [t30776] Cut call t+0.138: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.563] [t30776] Cut call t+0.152: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.563] [t30776] Cut call t+0.152: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.563] [t30776] Cut call t+0.152: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.563] [t30776] Cut call t+0.152: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.563] [t30776] Cut call t+0.152: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.577] [t30776] Cut call t+0.166: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.577] [t30776] Cut call t+0.166: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.577] [t30776] Cut call t+0.166: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.577] [t30776] Cut call t+0.166: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.577] [t30776] Cut call t+0.166: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.591] [t30776] Cut call t+0.180: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.591] [t30776] Cut call t+0.180: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.591] [t30776] Cut call t+0.180: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.591] [t30776] Cut call t+0.180: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.591] [t30776] Cut call t+0.180: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.604] [t30776] Cut call t+0.193: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.605] [t30776] Cut call t+0.193: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.605] [t30776] Cut call t+0.193: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.605] [t30776] Cut call t+0.193: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.605] [t30776] Cut call t+0.193: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.619] [t30776] Cut call t+0.208: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.619] [t30776] Cut call t+0.208: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.619] [t30776] Cut call t+0.208: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.619] [t30776] Cut call t+0.208: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.619] [t30776] Cut call t+0.208: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.633] [t30776] Cut call t+0.222: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.633] [t30776] Cut call t+0.222: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.633] [t30776] Cut call t+0.222: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.633] [t30776] Cut call t+0.222: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.633] [t30776] Cut call t+0.222: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.634] [t30776] Cut call t+0.223: SetLinearBreakable on NODE_AddPhysicsConstraintComponent-61 from ProcessEvent (C++ or the mod) @-1
[   23.646] [t30776] Cut call t+0.235: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.647] [t30776] Cut call t+0.235: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.647] [t30776] Cut call t+0.235: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.647] [t30776] Cut call t+0.235: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.647] [t30776] Cut call t+0.235: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.660] [t30776] Cut call t+0.249: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.660] [t30776] Cut call t+0.249: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.660] [t30776] Cut call t+0.249: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.660] [t30776] Cut call t+0.249: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.660] [t30776] Cut call t+0.249: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.675] [t30776] Cut call t+0.264: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.675] [t30776] Cut call t+0.264: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.675] [t30776] Cut call t+0.264: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.675] [t30776] Cut call t+0.264: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.675] [t30776] Cut call t+0.264: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.688] [t30776] Cut call t+0.276: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.688] [t30776] Cut call t+0.277: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.688] [t30776] Cut call t+0.277: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.688] [t30776] Cut call t+0.277: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.688] [t30776] Cut call t+0.277: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.703] [t30776] Cut call t+0.291: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.703] [t30776] Cut call t+0.291: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.703] [t30776] Cut call t+0.291: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.703] [t30776] Cut call t+0.292: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.703] [t30776] Cut call t+0.292: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.715] [t30776] Cut call t+0.304: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.716] [t30776] Cut call t+0.304: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.716] [t30776] Cut call t+0.304: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.716] [t30776] Cut call t+0.305: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.716] [t30776] Cut call t+0.305: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.730] [t30776] Cut call t+0.319: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.730] [t30776] Cut call t+0.319: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.730] [t30776] Cut call t+0.319: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.730] [t30776] Cut call t+0.319: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.730] [t30776] Cut call t+0.319: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.744] [t30776] Cut call t+0.333: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.744] [t30776] Cut call t+0.333: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.744] [t30776] Cut call t+0.333: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.744] [t30776] Cut call t+0.333: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.744] [t30776] Cut call t+0.333: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.758] [t30776] Cut call t+0.347: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.758] [t30776] Cut call t+0.347: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.758] [t30776] Cut call t+0.347: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.758] [t30776] Cut call t+0.347: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.758] [t30776] Cut call t+0.347: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.771] [t30776] Cut call t+0.360: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.771] [t30776] Cut call t+0.360: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.771] [t30776] Cut call t+0.360: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.771] [t30776] Cut call t+0.360: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.771] [t30776] Cut call t+0.360: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.785] [t30776] Cut call t+0.374: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.786] [t30776] Cut call t+0.374: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.786] [t30776] Cut call t+0.374: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.786] [t30776] Cut call t+0.374: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.786] [t30776] Cut call t+0.374: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.799] [t30776] Cut call t+0.388: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.799] [t30776] Cut call t+0.388: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.799] [t30776] Cut call t+0.388: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.799] [t30776] Cut call t+0.388: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.799] [t30776] Cut call t+0.388: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.813] [t30776] Cut call t+0.402: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.813] [t30776] Cut call t+0.402: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.813] [t30776] Cut call t+0.402: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.813] [t30776] Cut call t+0.402: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.813] [t30776] Cut call t+0.402: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.827] [t30776] Cut call t+0.415: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.827] [t30776] Cut call t+0.416: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.827] [t30776] Cut call t+0.416: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.827] [t30776] Cut call t+0.416: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.827] [t30776] Cut call t+0.416: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.842] [t30776] Cut call t+0.430: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.842] [t30776] Cut call t+0.431: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.842] [t30776] Cut call t+0.431: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.842] [t30776] Cut call t+0.431: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.842] [t30776] Cut call t+0.431: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.855] [t30776] Cut call t+0.443: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.855] [t30776] Cut call t+0.444: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.855] [t30776] Cut call t+0.444: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.855] [t30776] Cut call t+0.444: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.855] [t30776] Cut call t+0.444: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.869] [t30776] Cut call t+0.458: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.869] [t30776] Cut call t+0.458: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.869] [t30776] Cut call t+0.458: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.869] [t30776] Cut call t+0.458: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.869] [t30776] Cut call t+0.458: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.882] [t30776] Cut call t+0.471: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.882] [t30776] Cut call t+0.471: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.882] [t30776] Cut call t+0.471: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.882] [t30776] Cut call t+0.471: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.882] [t30776] Cut call t+0.471: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.897] [t30776] Cut call t+0.485: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.897] [t30776] Cut call t+0.486: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.897] [t30776] Cut call t+0.486: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.897] [t30776] Cut call t+0.486: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.897] [t30776] Cut call t+0.486: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.910] [t30776] Cut call t+0.499: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.910] [t30776] Cut call t+0.499: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.910] [t30776] Cut call t+0.499: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.910] [t30776] Cut call t+0.499: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.910] [t30776] Cut call t+0.499: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.924] [t30776] Cut call t+0.513: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.925] [t30776] Cut call t+0.513: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.925] [t30776] Cut call t+0.513: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.925] [t30776] Cut call t+0.513: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.925] [t30776] Cut call t+0.513: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.938] [t30776] Cut call t+0.526: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.938] [t30776] Cut call t+0.527: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.938] [t30776] Cut call t+0.527: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.938] [t30776] Cut call t+0.527: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.938] [t30776] Cut call t+0.527: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.952] [t30776] Cut call t+0.541: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.952] [t30776] Cut call t+0.541: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.952] [t30776] Cut call t+0.541: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.952] [t30776] Cut call t+0.541: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.952] [t30776] Cut call t+0.541: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.965] [t30776] Cut call t+0.554: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.965] [t30776] Cut call t+0.554: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.965] [t30776] Cut call t+0.554: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.965] [t30776] Cut call t+0.554: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.965] [t30776] Cut call t+0.554: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.979] [t30776] Cut call t+0.568: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.979] [t30776] Cut call t+0.568: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.979] [t30776] Cut call t+0.568: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.980] [t30776] Cut call t+0.568: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.980] [t30776] Cut call t+0.568: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.994] [t30776] Cut call t+0.583: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   23.994] [t30776] Cut call t+0.583: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.994] [t30776] Cut call t+0.583: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   23.994] [t30776] Cut call t+0.583: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   23.994] [t30776] Cut call t+0.583: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.007] [t30776] Cut call t+0.596: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.007] [t30776] Cut call t+0.596: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.007] [t30776] Cut call t+0.596: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.007] [t30776] Cut call t+0.596: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.007] [t30776] Cut call t+0.596: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
```

## Every Cut call line, r22_flat_arm_cut (verbatim)
```
[   24.410] [t43748] Cut call t+0.000: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-39 from ProcessEvent (C++ or the mod) @-1
[   24.410] [t43748] Cut call t+0.000: SetPhysicsAsset on NODE_AddSkeletalMeshComponent-39 from ProcessEvent (C++ or the mod) @-1
[   24.410] [t43748] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31 from ProcessEvent (C++ or the mod) @-1
[   24.410] [t43748] Cut call t+0.001: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31 from ProcessEvent (C++ or the mod) @-1
[   24.410] [t43748] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31_0 from ProcessEvent (C++ or the mod) @-1
[   24.410] [t43748] Cut call t+0.001: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31_0 from ProcessEvent (C++ or the mod) @-1
[   24.410] [t43748] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31_1 from ProcessEvent (C++ or the mod) @-1
[   24.410] [t43748] Cut call t+0.001: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31_1 from ProcessEvent (C++ or the mod) @-1
[   24.410] [t43748] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31_2 from ProcessEvent (C++ or the mod) @-1
[   24.410] [t43748] Cut call t+0.001: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31_2 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31_3 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.001: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31_3 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31_4 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.001: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31_4 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31_5 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31_5 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetSimulatePhysics on NODE_AddSkeletalMeshComponent-39 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetAllBodiesSimulatePhysics on NODE_AddSkeletalMeshComponent-39 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetConstraintProfileForAll on NODE_AddSkeletalMeshComponent-39 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetConstrainedComponents on NODE_AddPhysicsConstraintComponent-61 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: HideBoneByName on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetAllBodiesBelowPhysicsDisabled on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetAllBodiesBelowSimulatePhysics on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: HideBoneByName on SK_Skeleton from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetAllBodiesBelowPhysicsDisabled on SK_Skeleton from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetAllBodiesBelowSimulatePhysics on SK_Skeleton from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: HideBoneByName on CharacterMesh_Head from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetAllBodiesBelowPhysicsDisabled on CharacterMesh_Head from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetAllBodiesBelowSimulatePhysics on CharacterMesh_Head from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: HideBoneByName on NODE_AddSkeletalMeshComponent-13 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetAllBodiesBelowPhysicsDisabled on NODE_AddSkeletalMeshComponent-13 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetAllBodiesBelowSimulatePhysics on NODE_AddSkeletalMeshComponent-13 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: HideBoneByName on NODE_AddSkeletalMeshComponent-13_0 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetAllBodiesBelowPhysicsDisabled on NODE_AddSkeletalMeshComponent-13_0 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetAllBodiesBelowSimulatePhysics on NODE_AddSkeletalMeshComponent-13_0 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: HideBoneByName on NODE_AddSkeletalMeshComponent-13_1 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetAllBodiesBelowPhysicsDisabled on NODE_AddSkeletalMeshComponent-13_1 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetAllBodiesBelowSimulatePhysics on NODE_AddSkeletalMeshComponent-13_1 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: HideBoneByName on NODE_AddSkeletalMeshComponent-13_2 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetAllBodiesBelowPhysicsDisabled on NODE_AddSkeletalMeshComponent-13_2 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetAllBodiesBelowSimulatePhysics on NODE_AddSkeletalMeshComponent-13_2 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: HideBoneByName on NODE_AddSkeletalMeshComponent-13_3 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetAllBodiesBelowPhysicsDisabled on NODE_AddSkeletalMeshComponent-13_3 from ProcessEvent (C++ or the mod) @-1
[   24.411] [t43748] Cut call t+0.002: SetAllBodiesBelowSimulatePhysics on NODE_AddSkeletalMeshComponent-13_3 from ProcessEvent (C++ or the mod) @-1
[   24.414] [t43748] Cut call t+0.005: K2_AttachToComponent on NODE_AddSceneComponent-2 from ProcessEvent (C++ or the mod) @-1
[   24.414] [t43748] Cut call t+0.005: K2_AttachToComponent on NODE_AddSceneComponent-3 from ProcessEvent (C++ or the mod) @-1
[   24.422] [t43748] Cut call t+0.012: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.422] [t43748] Cut call t+0.012: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.422] [t43748] Cut call t+0.013: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.422] [t43748] Cut call t+0.013: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.422] [t43748] Cut call t+0.013: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.435] [t43748] Cut call t+0.026: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.435] [t43748] Cut call t+0.026: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.435] [t43748] Cut call t+0.026: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.435] [t43748] Cut call t+0.026: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.435] [t43748] Cut call t+0.026: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.450] [t43748] Cut call t+0.040: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.450] [t43748] Cut call t+0.040: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.450] [t43748] Cut call t+0.040: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.450] [t43748] Cut call t+0.040: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.450] [t43748] Cut call t+0.040: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.463] [t43748] Cut call t+0.054: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.463] [t43748] Cut call t+0.054: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.463] [t43748] Cut call t+0.054: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.463] [t43748] Cut call t+0.054: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.463] [t43748] Cut call t+0.054: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.477] [t43748] Cut call t+0.068: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.477] [t43748] Cut call t+0.068: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.477] [t43748] Cut call t+0.068: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.477] [t43748] Cut call t+0.068: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.477] [t43748] Cut call t+0.068: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.490] [t43748] Cut call t+0.081: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.491] [t43748] Cut call t+0.081: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.491] [t43748] Cut call t+0.081: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.491] [t43748] Cut call t+0.081: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.491] [t43748] Cut call t+0.081: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.505] [t43748] Cut call t+0.096: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.505] [t43748] Cut call t+0.096: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.505] [t43748] Cut call t+0.096: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.505] [t43748] Cut call t+0.096: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.505] [t43748] Cut call t+0.096: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.519] [t43748] Cut call t+0.109: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.519] [t43748] Cut call t+0.109: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.519] [t43748] Cut call t+0.109: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.519] [t43748] Cut call t+0.109: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.519] [t43748] Cut call t+0.109: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.533] [t43748] Cut call t+0.123: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.533] [t43748] Cut call t+0.123: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.533] [t43748] Cut call t+0.123: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.533] [t43748] Cut call t+0.124: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.533] [t43748] Cut call t+0.124: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.547] [t43748] Cut call t+0.137: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.547] [t43748] Cut call t+0.137: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.547] [t43748] Cut call t+0.137: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.547] [t43748] Cut call t+0.137: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.547] [t43748] Cut call t+0.137: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.561] [t43748] Cut call t+0.151: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.561] [t43748] Cut call t+0.152: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.561] [t43748] Cut call t+0.152: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.561] [t43748] Cut call t+0.152: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.561] [t43748] Cut call t+0.152: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.574] [t43748] Cut call t+0.165: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.574] [t43748] Cut call t+0.165: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.574] [t43748] Cut call t+0.165: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.574] [t43748] Cut call t+0.165: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.574] [t43748] Cut call t+0.165: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.589] [t43748] Cut call t+0.179: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.589] [t43748] Cut call t+0.179: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.589] [t43748] Cut call t+0.179: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.589] [t43748] Cut call t+0.179: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.589] [t43748] Cut call t+0.179: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.602] [t43748] Cut call t+0.193: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.602] [t43748] Cut call t+0.193: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.602] [t43748] Cut call t+0.193: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.602] [t43748] Cut call t+0.193: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.602] [t43748] Cut call t+0.193: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.616] [t43748] Cut call t+0.207: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.616] [t43748] Cut call t+0.207: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.616] [t43748] Cut call t+0.207: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.616] [t43748] Cut call t+0.207: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.616] [t43748] Cut call t+0.207: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.630] [t43748] Cut call t+0.220: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.630] [t43748] Cut call t+0.220: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.630] [t43748] Cut call t+0.220: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.630] [t43748] Cut call t+0.220: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.630] [t43748] Cut call t+0.220: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.630] [t43748] Cut call t+0.221: SetLinearBreakable on NODE_AddPhysicsConstraintComponent-61 from ProcessEvent (C++ or the mod) @-1
[   24.644] [t43748] Cut call t+0.234: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.644] [t43748] Cut call t+0.234: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.644] [t43748] Cut call t+0.234: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.644] [t43748] Cut call t+0.234: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.644] [t43748] Cut call t+0.234: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.657] [t43748] Cut call t+0.248: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.658] [t43748] Cut call t+0.248: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.658] [t43748] Cut call t+0.248: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.658] [t43748] Cut call t+0.248: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.658] [t43748] Cut call t+0.248: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.671] [t43748] Cut call t+0.262: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.671] [t43748] Cut call t+0.262: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.671] [t43748] Cut call t+0.262: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.671] [t43748] Cut call t+0.262: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.671] [t43748] Cut call t+0.262: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.685] [t43748] Cut call t+0.276: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.685] [t43748] Cut call t+0.276: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.685] [t43748] Cut call t+0.276: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.685] [t43748] Cut call t+0.276: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.685] [t43748] Cut call t+0.276: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.699] [t43748] Cut call t+0.290: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.699] [t43748] Cut call t+0.290: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.699] [t43748] Cut call t+0.290: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.699] [t43748] Cut call t+0.290: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.699] [t43748] Cut call t+0.290: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.713] [t43748] Cut call t+0.303: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.713] [t43748] Cut call t+0.303: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.713] [t43748] Cut call t+0.303: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.713] [t43748] Cut call t+0.303: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.713] [t43748] Cut call t+0.303: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.727] [t43748] Cut call t+0.317: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.727] [t43748] Cut call t+0.318: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.727] [t43748] Cut call t+0.318: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.727] [t43748] Cut call t+0.318: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.727] [t43748] Cut call t+0.318: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.741] [t43748] Cut call t+0.331: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.741] [t43748] Cut call t+0.331: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.741] [t43748] Cut call t+0.331: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.741] [t43748] Cut call t+0.331: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.741] [t43748] Cut call t+0.331: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.755] [t43748] Cut call t+0.346: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.755] [t43748] Cut call t+0.346: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.755] [t43748] Cut call t+0.346: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.755] [t43748] Cut call t+0.346: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.755] [t43748] Cut call t+0.346: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.769] [t43748] Cut call t+0.359: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.769] [t43748] Cut call t+0.359: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.769] [t43748] Cut call t+0.359: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.769] [t43748] Cut call t+0.359: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.769] [t43748] Cut call t+0.359: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.782] [t43748] Cut call t+0.373: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.782] [t43748] Cut call t+0.373: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.782] [t43748] Cut call t+0.373: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.782] [t43748] Cut call t+0.373: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.782] [t43748] Cut call t+0.373: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.797] [t43748] Cut call t+0.388: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.797] [t43748] Cut call t+0.388: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.797] [t43748] Cut call t+0.388: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.797] [t43748] Cut call t+0.388: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.797] [t43748] Cut call t+0.388: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.810] [t43748] Cut call t+0.401: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.810] [t43748] Cut call t+0.401: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.810] [t43748] Cut call t+0.401: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.810] [t43748] Cut call t+0.401: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.810] [t43748] Cut call t+0.401: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.824] [t43748] Cut call t+0.415: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.824] [t43748] Cut call t+0.415: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.824] [t43748] Cut call t+0.415: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.824] [t43748] Cut call t+0.415: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.824] [t43748] Cut call t+0.415: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.838] [t43748] Cut call t+0.428: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.838] [t43748] Cut call t+0.428: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.838] [t43748] Cut call t+0.428: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.838] [t43748] Cut call t+0.428: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.838] [t43748] Cut call t+0.428: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.852] [t43748] Cut call t+0.442: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.852] [t43748] Cut call t+0.442: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.852] [t43748] Cut call t+0.442: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.852] [t43748] Cut call t+0.442: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.852] [t43748] Cut call t+0.442: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.865] [t43748] Cut call t+0.456: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.866] [t43748] Cut call t+0.456: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.866] [t43748] Cut call t+0.456: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.866] [t43748] Cut call t+0.456: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.866] [t43748] Cut call t+0.456: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.879] [t43748] Cut call t+0.470: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.879] [t43748] Cut call t+0.470: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.880] [t43748] Cut call t+0.470: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.880] [t43748] Cut call t+0.470: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.880] [t43748] Cut call t+0.470: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.894] [t43748] Cut call t+0.484: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.894] [t43748] Cut call t+0.484: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.894] [t43748] Cut call t+0.484: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.894] [t43748] Cut call t+0.484: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.894] [t43748] Cut call t+0.484: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.907] [t43748] Cut call t+0.498: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.907] [t43748] Cut call t+0.498: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.907] [t43748] Cut call t+0.498: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.907] [t43748] Cut call t+0.498: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.908] [t43748] Cut call t+0.498: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.921] [t43748] Cut call t+0.512: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.922] [t43748] Cut call t+0.512: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.922] [t43748] Cut call t+0.512: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.922] [t43748] Cut call t+0.512: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.922] [t43748] Cut call t+0.512: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.935] [t43748] Cut call t+0.526: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.935] [t43748] Cut call t+0.526: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.935] [t43748] Cut call t+0.526: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.935] [t43748] Cut call t+0.526: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.935] [t43748] Cut call t+0.526: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.949] [t43748] Cut call t+0.540: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.949] [t43748] Cut call t+0.540: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.949] [t43748] Cut call t+0.540: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.949] [t43748] Cut call t+0.540: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.949] [t43748] Cut call t+0.540: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.964] [t43748] Cut call t+0.555: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.964] [t43748] Cut call t+0.555: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.964] [t43748] Cut call t+0.555: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.964] [t43748] Cut call t+0.555: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.964] [t43748] Cut call t+0.555: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.976] [t43748] Cut call t+0.567: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.977] [t43748] Cut call t+0.567: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.977] [t43748] Cut call t+0.567: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.977] [t43748] Cut call t+0.567: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.977] [t43748] Cut call t+0.567: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.991] [t43748] Cut call t+0.581: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.991] [t43748] Cut call t+0.581: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.991] [t43748] Cut call t+0.581: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   24.991] [t43748] Cut call t+0.581: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   24.991] [t43748] Cut call t+0.581: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
[   25.004] [t43748] Cut call t+0.595: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   25.005] [t43748] Cut call t+0.595: K2_SetWorldLocation on R Foot IK from ProcessEvent (C++ or the mod) @-1
[   25.005] [t43748] Cut call t+0.595: K2_SetWorldLocation on L Foot IK from ProcessEvent (C++ or the mod) @-1
[   25.005] [t43748] Cut call t+0.595: K2_SetRelativeLocation on R Knee IK from ProcessEvent (C++ or the mod) @-1
[   25.005] [t43748] Cut call t+0.595: K2_SetRelativeLocation on L Knee IK from ProcessEvent (C++ or the mod) @-1
```

## results
```
r22_flat_arm_cut                         shared  pass      pass 1 fail 0   10 s spawn 482 958 fps 71.5
r22_vr_arm_cut_1                         shared  pass      pass 2 fail 0    9 s spawn 433 708 fps 71.5
r22_vr_arm_cut_2                         shared  pass      pass 2 fail 0   10 s spawn 433 708 fps 71.6
r22_vr_foot_cut                          shared  pass      pass 1 fail 0   11 s spawn 460 477 fps 71.4
r22_flat_foot_cut                        shared  pass      pass 1 fail 0   12 s spawn 482 958 fps 71.4
```
