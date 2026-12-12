# fyu1tc round 19: flat vs VR, the forearm copy's distance and a foot-then-calf cut (no install)

Built commit **dc3a7d0b**, main.dll SHA1 ADE2E926B3451E1DF2B9E2E7BC7849CB920AED6F (test only). The installed dll is still 8EE1600A (e729320a); nothing was installed. All 6 cases passed their checks at 72 fps. Raw results: HSVR-Private\fyu1tc\round-19\.

## Verdicts

**(a) Forearm copy: NOT like flat.**
- In flat the cut-off forearm **hangs at the stump** on the game's hold: 21 cm at the cut, 23 cm at 0.5 s and 23 cm at 2 s, in both runs. Its hand body moves from z 62 to z 57, and it settles at 1-9 cm/s by 1.5 s.
- In VR it **falls away to the floor**: 24 cm at the cut, then 118-119 cm at 0.5 s, then 161-170 cm at 1 s, then 166-177 cm at 2 s. It falls at 327-337 cm/s and rests at z 1-4.
- The hold reads `broken 0` in all four runs the whole time, so in VR the hold exists but does not hold the forearm.
- His own forearm and body are not pulled in VR: his lowerarm_l stays 24 cm from the stump.
- So round 18's ~230 cm was a VR-only difference, not flat behaviour.
- One more difference: VR cuts it from a raised posed arm (copy starts at z 118-122). Flat cuts it from a lowered arm (z 77-89).

**(b) Foot, then the calf above it: same in flat and VR. Nothing visible differs.**
- In both, the calf copy (`NODE_AddSkeletalMeshComponent-39_0`) keeps a **simulating, not hidden foot_r body** at t+0, 0.5 and 1.5 s.
- In both, ball_r has no body (sim 0, (0 0 0), not HIDDEN), as in the first copy, so that is the physics asset.
- The game itself does not hide or terminate an already-cut foot on the second copy in flat. VR's "yes for every bone" therefore gives the same result here.
- The calf copy stays near the stump in both: flat 30-36 cm, VR 28-33 cm.
- The first (foot) copy differs a little:
  - Flat keeps it 32-34 cm from the calf stump.
  - In VR it drops to the floor, 37 cm at the cut then 55 cm by 0.5 s, and stays there. That is the same hold-not-holding pattern as (a), on a smaller scale.

## (a) Arm cases

Copy lowerarm_l / hand_l body vs his stump (stump joint = his upperarm_l, from the Cut watch line):

| case | t | stump (his upperarm_l) | copy lowerarm_l body (sim, cm/s) | copy hand_l body (sim, cm/s) | copy lowerarm_l from stump (Cut watch) | hold broken |
|---|---|---|---|---|---|---|
| r19_flat_arm_cut_1 | +0 s | 956 480 108 | 961 473 77 (sim 1, 0) | 964 474 62 (sim 1, 0) | 21 cm | 0 |
| r19_flat_arm_cut_1 | +0.5 s | 957 483 107 | 959 494 79 (sim 1, 54) | 957 506 64 (sim 1, 82) | 23 cm | 0 |
| r19_flat_arm_cut_1 | +1.5 s | 959 481 104 | 960 489 74 (sim 1, 2) | 959 497 57 (sim 1, 9) | 23 cm | 0 |
| r19_flat_arm_cut_1 | +2.0 s (last Cut watch) | 959 481 104 | | | 23 cm | 0 |
| r19_flat_arm_cut_2 | +0 s | 470 967 108 | 465 974 77 (sim 1, 0) | 462 973 62 (sim 1, 0) | 21 cm | 0 |
| r19_flat_arm_cut_2 | +0.5 s | 469 965 107 | 467 953 79 (sim 1, 53) | 469 941 64 (sim 1, 80) | 23 cm | 0 |
| r19_flat_arm_cut_2 | +1.5 s | 467 966 104 | 466 958 74 (sim 1, 1) | 467 950 57 (sim 1, 8) | 23 cm | 0 |
| r19_flat_arm_cut_2 | +2.0 s (last Cut watch) | 467 966 104 | | | 23 cm | 0 |
| r19_vr_arm_cut_1 | +0 s | 960 483 140 | 975 484 118 (sim 1, 0) | 985 500 115 (sim 1, 0) | 24 cm | 0 |
| r19_vr_arm_cut_1 | +0.5 s | 957 484 131 | 1011 477 64 (sim 1, 327) | 1008 494 70 (sim 1, 287) | 119 cm | 0 |
| r19_vr_arm_cut_1 | +1.5 s | 959 486 128 | 1060 479 3 (sim 1, 0) | 1060 498 3 (sim 1, 0) | 161 cm | 0 |
| r19_vr_arm_cut_1 | +2.0 s (last Cut watch) | 954 502 128 | | | 166 cm | 0 |
| r19_vr_arm_cut_2 | +0 s | 960 483 140 | 975 483 122 (sim 1, 0) | 984 498 123 (sim 1, 0) | 24 cm | 0 |
| r19_vr_arm_cut_2 | +0.5 s | 957 484 131 | 1016 473 68 (sim 1, 337) | 1006 485 78 (sim 1, 300) | 118 cm | 0 |
| r19_vr_arm_cut_2 | +1.5 s | 959 495 129 | 1058 458 4 (sim 1, 2) | 1042 468 5 (sim 1, 1) | 171 cm | 0 |
| r19_vr_arm_cut_2 | +2.0 s (last Cut watch) | 953 503 128 | | | 177 cm | 0 |

(The Cut watch runs 5 s after the cut, but these cases end about 2 s after the cut. The last Cut watch line, at about 2.0 s, is used for the late value.)

### r19_flat_arm_cut_1, Cut watch + checks (verbatim)
```
[   23.862] [t40292] Cut watch: copy simulating 1 at its lowerarm_l, velocity 0 cm/s, component at 943 485 -10
[   23.862] [t40292] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 956 480 108; his lowerarm_l at 960 472 89 (21 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 960 472 89 (21 cm from the stump)
[   23.863] [t40292] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   24.371] [t40292] Cut watch: copy simulating 1 at its lowerarm_l, velocity 7 cm/s, component at 923 399 63
[   24.371] [t40292] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 957 483 107; his lowerarm_l at 962 488 87 (21 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 959 491 85 (23 cm from the stump)
[   24.371] [t40292] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   24.885] [t40292] Cut watch: copy simulating 1 at its lowerarm_l, velocity 28 cm/s, component at 917 398 60
[   24.885] [t40292] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 956 481 105; his lowerarm_l at 960 484 85 (21 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 959 486 83 (23 cm from the stump)
[   24.885] [t40292] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.385] [t40292] Cut watch: copy simulating 1 at its lowerarm_l, velocity 1 cm/s, component at 904 402 70
[   25.385] [t40292] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 959 481 104; his lowerarm_l at 961 482 84 (21 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 960 485 81 (23 cm from the stump)
[   25.385] [t40292] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.745] [t40292] EXPECT PASS: arm_health_l <= 0.5 (is 0.1) - the game holds a cut-off arm at 0
[   25.885] [t40292] Cut watch: copy simulating 1 at its lowerarm_l, velocity 1 cm/s, component at 902 404 70
[   25.885] [t40292] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 959 481 104; his lowerarm_l at 961 483 83 (21 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 960 486 81 (23 cm from the stump)
[   25.885] [t40292] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
```

### r19_flat_arm_cut_2, Cut watch + checks (verbatim)
```
[   23.794] [t22412] Cut watch: copy simulating 1 at its lowerarm_l, velocity 0 cm/s, component at 483 962 -10
[   23.794] [t22412] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 470 967 108; his lowerarm_l at 466 975 89 (21 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 466 975 89 (21 cm from the stump)
[   23.795] [t22412] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   24.303] [t22412] Cut watch: copy simulating 1 at its lowerarm_l, velocity 10 cm/s, component at 506 1046 62
[   24.303] [t22412] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 469 965 107; his lowerarm_l at 465 959 87 (21 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 467 956 85 (23 cm from the stump)
[   24.304] [t22412] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   24.817] [t22412] Cut watch: copy simulating 1 at its lowerarm_l, velocity 23 cm/s, component at 511 1051 71
[   24.817] [t22412] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 469 966 105; his lowerarm_l at 466 964 84 (21 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 467 961 82 (23 cm from the stump)
[   24.817] [t22412] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.331] [t22412] Cut watch: copy simulating 1 at its lowerarm_l, velocity 2 cm/s, component at 522 1045 71
[   25.331] [t22412] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 467 966 104; his lowerarm_l at 465 965 83 (21 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 467 962 81 (23 cm from the stump)
[   25.331] [t22412] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.677] [t22412] EXPECT PASS: arm_health_l <= 0.5 (is 0.1) - the game holds a cut-off arm at 0
[   25.845] [t22412] Cut watch: copy simulating 1 at its lowerarm_l, velocity 2 cm/s, component at 525 1043 70
[   25.845] [t22412] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 467 966 104; his lowerarm_l at 465 964 83 (21 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 467 961 81 (23 cm from the stump)
[   25.845] [t22412] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
```

### r19_vr_arm_cut_1, Cut watch + checks (verbatim)
```
[   23.775] [t02420] Cut watch: copy simulating 1 at its lowerarm_l, velocity 0 cm/s, component at 945 490 11
[   23.775] [t02420] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 960 483 140; his lowerarm_l at 967 475 118 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 967 475 118 (24 cm from the stump)
[   23.775] [t02420] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   24.284] [t02420] Cut watch: copy simulating 1 at its lowerarm_l, velocity 377 cm/s, component at 1086 553 39
[   24.284] [t02420] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 957 484 131; his lowerarm_l at 955 479 107 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 1022 464 34 (119 cm from the stump)
[   24.284] [t02420] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   24.798] [t02420] Cut watch: copy simulating 1 at its lowerarm_l, velocity 8 cm/s, component at 1057 509 -98
[   24.798] [t02420] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 957 482 129; his lowerarm_l at 958 485 105 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 1059 469 4 (161 cm from the stump)
[   24.798] [t02420] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.312] [t02420] Cut watch: copy simulating 1 at its lowerarm_l, velocity 0 cm/s, component at 1087 531 -82
[   25.312] [t02420] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 959 486 128; his lowerarm_l at 958 480 105 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 1058 467 3 (161 cm from the stump)
[   25.312] [t02420] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.657] [t02420] EXPECT PASS: arm_health_l <= 0.5 (is 0.1) - the game holds a cut-off arm at 0
[   25.768] [t02420] EXPECT PASS: inj_arm_l = 2 (is 2) - a cut-off arm hangs
[   25.825] [t02420] Cut watch: copy simulating 1 at its lowerarm_l, velocity 0 cm/s, component at 1088 530 -83
[   25.825] [t02420] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 954 502 128; his lowerarm_l at 952 503 104 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 1058 467 3 (166 cm from the stump)
[   25.826] [t02420] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
```

### r19_vr_arm_cut_2, Cut watch + checks (verbatim)
```
[   24.045] [t49980] Cut watch: copy simulating 1 at its lowerarm_l, velocity 0 cm/s, component at 945 490 11
[   24.045] [t49980] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 960 483 140; his lowerarm_l at 969 473 120 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 969 473 120 (24 cm from the stump)
[   24.045] [t49980] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   24.553] [t49980] Cut watch: copy simulating 1 at its lowerarm_l, velocity 373 cm/s, component at 1063 544 114
[   24.553] [t49980] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 957 484 131; his lowerarm_l at 956 480 107 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 1031 465 41 (118 cm from the stump)
[   24.553] [t49980] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.055] [t49980] Cut watch: copy simulating 1 at its lowerarm_l, velocity 13 cm/s, component at 1085 537 71
[   25.055] [t49980] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 957 482 129; his lowerarm_l at 958 484 104 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 1065 452 1 (170 cm from the stump)
[   25.055] [t49980] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.568] [t49980] Cut watch: copy simulating 1 at its lowerarm_l, velocity 2 cm/s, component at 1082 457 112
[   25.568] [t49980] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 959 495 129; his lowerarm_l at 959 497 104 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 1065 453 1 (171 cm from the stump)
[   25.568] [t49980] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.926] [t49980] EXPECT PASS: arm_health_l <= 0.5 (is 0.1) - the game holds a cut-off arm at 0
[   26.037] [t49980] EXPECT PASS: inj_arm_l = 2 (is 2) - a cut-off arm hangs
[   26.081] [t49980] Cut watch: copy simulating 1 at its lowerarm_l, velocity 0 cm/s, component at 1081 451 112
[   26.081] [t49980] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 953 503 128; his lowerarm_l at 958 501 105 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 1065 453 1 (177 cm from the stump)
[   26.081] [t49980] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
```

## (b) Foot then calf: the copy lines after each cut (verbatim)

### r19_flat_foot_then_calf
```
[   24.256] [t52756] Script: hsvr.player_dismember: Dismember Function Delayed(part 11, bone foot_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   24.257] [t52756] Injury copy bodies cut t+0.000: NODE_AddSkeletalMeshComponent-39: pelvis sim 0 bone (484 966 8) body (0 0 0) 0 cm/s; thigh_l sim 0 bone (484 966 8) body (0 0 0) 0 cm/s; calf_l sim 0 bone (484 966 8) body (0 0 0) 0 cm/s; foot_l sim 0 bone (484 966 8) body (0 0 0) 0 cm/s; thigh_r sim 1 bone (484 966 8) body (484 965 6) 0 cm/s; calf_r sim 1 bone (484 966 8) body (484 966 6) 0 cm/s; foot_r sim 1 bone (484 966 8) body (482 959 3) 0 cm/s; ball_r sim 0 bone (481 953 1) body (0 0 0) 0 cm/s; upperarm_l sim 0 bone (484 966 8) body (0 0 0) 0 cm/s; lowerarm_l sim 0 bone (484 966 8) body (0 0 0) 0 cm/s; hand_l sim 0 bone (484 966 8) body (0 0 0) 0 cm/s; 
[   24.257] [t52756] Cut watch: copy simulating 1 at its foot_r, velocity 0 cm/s, component at 484 965 -10
[   24.257] [t52756] Cut watch: Spawn Bone foot_r, stump joint calf_r at 485 957 38; his foot_r at 484 966 8 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its foot_r at 484 966 8 (32 cm from the stump)
[   24.765] [t52756] Cut watch: copy simulating 1 at its foot_r, velocity 1 cm/s, component at 493 958 19
[   24.765] [t52756] Cut watch: Spawn Bone foot_r, stump joint calf_r at 484 955 38; his foot_r at 484 965 8 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its foot_r at 485 969 7 (34 cm from the stump)
[   24.808] [t52756] Injury copy bodies cut t+0.551: NODE_AddSkeletalMeshComponent-39: pelvis sim 0 bone (485 969 7) body (0 0 0) 0 cm/s; thigh_l sim 0 bone (485 969 7) body (0 0 0) 0 cm/s; calf_l sim 0 bone (485 969 7) body (0 0 0) 0 cm/s; foot_l sim 0 bone (485 969 7) body (0 0 0) 0 cm/s; thigh_r sim 1 bone (485 969 7) body (486 968 8) 6 cm/s; calf_r sim 1 bone (485 969 7) body (486 966 9) 1 cm/s; foot_r sim 1 bone (485 969 7) body (482 958 3) 1 cm/s; ball_r sim 0 bone (481 956 0) body (0 0 0) 0 cm/s; upperarm_l sim 0 bone (485 969 7) body (0 0 0) 0 cm/s; lowerarm_l sim 0 bone (485 969 7) body (0 0 0) 0 cm/s; hand_l sim 0 bone (485 969 7) body (0 0 0) 0 cm/s; 
[   25.265] [t52756] Cut watch: copy simulating 1 at its foot_r, velocity 1 cm/s, component at 492 958 19
[   25.265] [t52756] Cut watch: Spawn Bone foot_r, stump joint calf_r at 480 954 37; his foot_r at 483 965 8 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its foot_r at 485 969 7 (34 cm from the stump)
[   25.696] [t52756] Injury copy bodies cut t+1.439: NODE_AddSkeletalMeshComponent-39: pelvis sim 0 bone (484 969 7) body (0 0 0) 0 cm/s; thigh_l sim 0 bone (484 969 7) body (0 0 0) 0 cm/s; calf_l sim 0 bone (484 969 7) body (0 0 0) 0 cm/s; foot_l sim 0 bone (484 969 7) body (0 0 0) 0 cm/s; thigh_r sim 1 bone (484 969 7) body (485 968 8) 1 cm/s; calf_r sim 1 bone (484 969 7) body (485 966 8) 1 cm/s; foot_r sim 1 bone (484 969 7) body (481 958 3) 1 cm/s; ball_r sim 0 bone (481 956 0) body (0 0 0) 0 cm/s; upperarm_l sim 0 bone (484 969 7) body (0 0 0) 0 cm/s; lowerarm_l sim 0 bone (484 969 7) body (0 0 0) 0 cm/s; hand_l sim 0 bone (484 969 7) body (0 0 0) 0 cm/s; 
[   25.765] [t52756] Cut watch: copy simulating 1 at its foot_r, velocity 1 cm/s, component at 492 958 19
[   25.765] [t52756] Cut watch: Spawn Bone foot_r, stump joint calf_r at 478 953 36; his foot_r at 483 965 7 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its foot_r at 484 969 7 (34 cm from the stump)
[   26.279] [t52756] Cut watch: copy simulating 1 at its foot_r, velocity 1 cm/s, component at 492 958 18
[   26.279] [t52756] Cut watch: Spawn Bone foot_r, stump joint calf_r at 472 953 35; his foot_r at 483 965 7 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its foot_r at 484 969 7 (34 cm from the stump)
[   26.793] [t52756] Cut watch: copy simulating 1 at its foot_r, velocity 117 cm/s, component at 477 954 27
[   26.793] [t52756] Cut watch: Spawn Bone foot_r, stump joint calf_r at 457 939 20; his foot_r at 475 964 14 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its foot_r at 475 967 15 (34 cm from the stump)
[   27.256] [t52756] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 91.4, Currently Dismembered Mesh CharacterMesh0
[   27.256] [t52756] Injury copy bodies cut t+0.000: NODE_AddSkeletalMeshComponent-39_0: pelvis sim 0 bone (451 942 20) body (0 0 0) 0 cm/s; thigh_l sim 0 bone (451 942 20) body (0 0 0) 0 cm/s; calf_l sim 0 bone (451 942 20) body (0 0 0) 0 cm/s; foot_l sim 0 bone (451 942 20) body (0 0 0) 0 cm/s; thigh_r sim 1 bone (451 942 20) body (451 941 19) 0 cm/s; calf_r sim 1 bone (451 942 20) body (459 958 16) 0 cm/s; foot_r sim 1 bone (466 968 9) body (471 962 5) 0 cm/s; ball_r sim 0 bone (474 957 3) body (0 0 0) 0 cm/s; upperarm_l sim 0 bone (451 942 20) body (0 0 0) 0 cm/s; lowerarm_l sim 0 bone (451 942 20) body (0 0 0) 0 cm/s; hand_l sim 0 bone (451 942 20) body (0 0 0) 0 cm/s; 
[   27.256] [t52756] Cut watch: copy simulating 1 at its calf_r, velocity 0 cm/s, component at 441 967 -36
[   27.256] [t52756] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 449 964 44; his calf_r at 451 942 20 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 451 942 20 (32 cm from the stump)
[   27.766] [t52756] Cut watch: copy simulating 1 at its calf_r, velocity 7 cm/s, component at 475 955 -28
[   27.766] [t52756] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 462 956 30; his calf_r at 461 924 22 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 459 927 24 (30 cm from the stump)
[   27.807] [t52756] Injury copy bodies cut t+0.551: NODE_AddSkeletalMeshComponent-39_0: pelvis sim 0 bone (459 926 24) body (0 0 0) 0 cm/s; thigh_l sim 0 bone (459 926 24) body (0 0 0) 0 cm/s; calf_l sim 0 bone (459 926 24) body (0 0 0) 0 cm/s; foot_l sim 0 bone (459 926 24) body (0 0 0) 0 cm/s; thigh_r sim 1 bone (459 926 24) body (460 925 23) 10 cm/s; calf_r sim 1 bone (459 926 24) body (470 940 19) 8 cm/s; foot_r sim 1 bone (478 957 15) body (481 948 6) 6 cm/s; ball_r sim 0 bone (479 946 5) body (0 0 0) 0 cm/s; upperarm_l sim 0 bone (459 926 24) body (0 0 0) 0 cm/s; lowerarm_l sim 0 bone (459 926 24) body (0 0 0) 0 cm/s; hand_l sim 0 bone (459 926 24) body (0 0 0) 0 cm/s; 
[   28.279] [t52756] Cut watch: copy simulating 1 at its calf_r, velocity 6 cm/s, component at 472 970 -16
[   28.279] [t52756] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 462 954 31; his calf_r at 460 923 20 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 457 924 23 (31 cm from the stump)
[   28.696] [t52756] Injury copy bodies cut t+1.439: NODE_AddSkeletalMeshComponent-39_0: pelvis sim 0 bone (452 924 17) body (0 0 0) 0 cm/s; thigh_l sim 0 bone (452 924 17) body (0 0 0) 0 cm/s; calf_l sim 0 bone (452 924 17) body (0 0 0) 0 cm/s; foot_l sim 0 bone (452 924 17) body (0 0 0) 0 cm/s; thigh_r sim 1 bone (452 924 17) body (454 924 16) 29 cm/s; calf_r sim 1 bone (452 924 17) body (469 938 18) 12 cm/s; foot_r sim 1 bone (479 949 19) body (483 946 10) 12 cm/s; ball_r sim 0 bone (479 941 6) body (0 0 0) 0 cm/s; upperarm_l sim 0 bone (452 924 17) body (0 0 0) 0 cm/s; lowerarm_l sim 0 bone (452 924 17) body (0 0 0) 0 cm/s; hand_l sim 0 bone (452 924 17) body (0 0 0) 0 cm/s; 
[   28.793] [t52756] Cut watch: copy simulating 1 at its calf_r, velocity 8 cm/s, component at 464 984 24
[   28.793] [t52756] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 464 953 28; his calf_r at 455 925 14 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 451 924 15 (34 cm from the stump)
[   29.307] [t52756] Cut watch: copy simulating 1 at its calf_r, velocity 14 cm/s, component at 451 977 42
[   29.307] [t52756] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 463 948 29; his calf_r at 450 926 9 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 446 925 8 (35 cm from the stump)
[   29.821] [t52756] Cut watch: copy simulating 1 at its calf_r, velocity 1 cm/s, component at 452 975 43
[   29.821] [t52756] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 463 946 29; his calf_r at 450 925 9 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 446 924 8 (35 cm from the stump)
[   30.321] [t52756] Cut watch: copy simulating 1 at its calf_r, velocity 0 cm/s, component at 450 974 44
[   30.321] [t52756] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 463 946 30; his calf_r at 450 925 9 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 446 924 8 (36 cm from the stump)
[   30.821] [t52756] Cut watch: copy simulating 1 at its calf_r, velocity 0 cm/s, component at 449 973 45
[   30.821] [t52756] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 463 946 30; his calf_r at 450 925 9 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 446 924 8 (36 cm from the stump)
[   31.139] [t52756] EXPECT PASS: leg_health_r <= 0.5 (is 0.1) - cut leg held at 0
[   31.335] [t52756] Cut watch: copy simulating 1 at its calf_r, velocity 0 cm/s, component at 448 972 46
[   31.335] [t52756] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 462 946 30; his calf_r at 450 925 9 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 446 923 8 (36 cm from the stump)
```

### r19_vr_foot_then_calf
```
[   24.316] [t37104] Script: hsvr.player_dismember: Dismember Function Delayed(part 11, bone foot_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   24.316] [t37104] Injury copy bodies cut t+0.000: NODE_AddSkeletalMeshComponent-39: pelvis sim 0 bone (462 483 19) body (0 0 0) 0 cm/s; thigh_l sim 0 bone (462 483 19) body (0 0 0) 0 cm/s; calf_l sim 0 bone (462 483 19) body (0 0 0) 0 cm/s; foot_l sim 0 bone (462 483 19) body (0 0 0) 0 cm/s; thigh_r sim 1 bone (462 483 19) body (463 483 17) 0 cm/s; calf_r sim 1 bone (462 483 19) body (462 483 17) 0 cm/s; foot_r sim 1 bone (462 483 19) body (469 481 14) 0 cm/s; ball_r sim 0 bone (475 479 12) body (0 0 0) 0 cm/s; upperarm_l sim 0 bone (462 483 19) body (0 0 0) 0 cm/s; lowerarm_l sim 0 bone (462 483 19) body (0 0 0) 0 cm/s; hand_l sim 0 bone (462 483 19) body (0 0 0) 0 cm/s; 
[   24.316] [t37104] Cut watch: copy simulating 1 at its foot_r, velocity 0 cm/s, component at 460 477 11
[   24.316] [t37104] Cut watch: Spawn Bone foot_r, stump joint calf_r at 467 483 55; his foot_r at 462 483 19 (37 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its foot_r at 462 483 19 (37 cm from the stump)
[   24.825] [t37104] Injury copy bodies cut t+0.508: NODE_AddSkeletalMeshComponent-39: pelvis sim 0 bone (461 476 2) body (0 0 0) 0 cm/s; thigh_l sim 0 bone (461 476 2) body (0 0 0) 0 cm/s; calf_l sim 0 bone (461 476 2) body (0 0 0) 0 cm/s; foot_l sim 0 bone (461 476 2) body (0 0 0) 0 cm/s; thigh_r sim 1 bone (461 476 2) body (460 474 2) 12 cm/s; calf_r sim 1 bone (461 476 2) body (461 474 3) 1 cm/s; foot_r sim 1 bone (461 476 2) body (470 477 5) 0 cm/s; ball_r sim 0 bone (475 478 3) body (0 0 0) 0 cm/s; upperarm_l sim 0 bone (461 476 2) body (0 0 0) 0 cm/s; lowerarm_l sim 0 bone (461 476 2) body (0 0 0) 0 cm/s; hand_l sim 0 bone (461 476 2) body (0 0 0) 0 cm/s; 
[   24.825] [t37104] Cut watch: copy simulating 1 at its foot_r, velocity 0 cm/s, component at 464 467 -1
[   24.825] [t37104] Cut watch: Spawn Bone foot_r, stump joint calf_r at 467 483 55; his foot_r at 463 483 19 (37 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its foot_r at 461 476 2 (55 cm from the stump)
[   25.338] [t37104] Cut watch: copy simulating 1 at its foot_r, velocity 0 cm/s, component at 465 468 -1
[   25.338] [t37104] Cut watch: Spawn Bone foot_r, stump joint calf_r at 465 484 55; his foot_r at 461 483 19 (37 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its foot_r at 460 476 1 (55 cm from the stump)
[   25.769] [t37104] Injury copy bodies cut t+1.452: NODE_AddSkeletalMeshComponent-39: pelvis sim 0 bone (460 476 1) body (0 0 0) 0 cm/s; thigh_l sim 0 bone (460 476 1) body (0 0 0) 0 cm/s; calf_l sim 0 bone (460 476 1) body (0 0 0) 0 cm/s; foot_l sim 0 bone (460 476 1) body (0 0 0) 0 cm/s; thigh_r sim 1 bone (460 476 1) body (460 474 1) 1 cm/s; calf_r sim 1 bone (460 476 1) body (461 474 3) 0 cm/s; foot_r sim 1 bone (460 476 1) body (470 477 5) 0 cm/s; ball_r sim 0 bone (474 478 2) body (0 0 0) 0 cm/s; upperarm_l sim 0 bone (460 476 1) body (0 0 0) 0 cm/s; lowerarm_l sim 0 bone (460 476 1) body (0 0 0) 0 cm/s; hand_l sim 0 bone (460 476 1) body (0 0 0) 0 cm/s; 
[   25.853] [t37104] Cut watch: copy simulating 1 at its foot_r, velocity 0 cm/s, component at 465 468 -1
[   25.853] [t37104] Cut watch: Spawn Bone foot_r, stump joint calf_r at 455 485 55; his foot_r at 454 481 19 (37 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its foot_r at 460 476 1 (55 cm from the stump)
[   26.366] [t37104] Cut watch: copy simulating 1 at its foot_r, velocity 0 cm/s, component at 466 469 -1
[   26.366] [t37104] Cut watch: Spawn Bone foot_r, stump joint calf_r at 455 485 55; his foot_r at 454 481 19 (37 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its foot_r at 459 476 1 (55 cm from the stump)
[   26.880] [t37104] Cut watch: copy simulating 1 at its foot_r, velocity 0 cm/s, component at 466 469 -1
[   26.880] [t37104] Cut watch: Spawn Bone foot_r, stump joint calf_r at 455 485 55; his foot_r at 454 481 19 (37 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its foot_r at 459 476 1 (55 cm from the stump)
[   27.317] [t37104] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 92.7, Currently Dismembered Mesh CharacterMesh0
[   27.317] [t37104] Injury copy bodies cut t+0.000: NODE_AddSkeletalMeshComponent-39_0: pelvis sim 0 bone (455 485 55) body (0 0 0) 0 cm/s; thigh_l sim 0 bone (455 485 55) body (0 0 0) 0 cm/s; calf_l sim 0 bone (455 485 55) body (0 0 0) 0 cm/s; foot_l sim 0 bone (455 485 55) body (0 0 0) 0 cm/s; thigh_r sim 1 bone (455 485 55) body (456 486 54) 0 cm/s; calf_r sim 1 bone (455 485 55) body (453 481 37) 0 cm/s; foot_r sim 1 bone (454 481 19) body (457 488 14) 0 cm/s; ball_r sim 0 bone (460 493 12) body (0 0 0) 0 cm/s; upperarm_l sim 0 bone (455 485 55) body (0 0 0) 0 cm/s; lowerarm_l sim 0 bone (455 485 55) body (0 0 0) 0 cm/s; hand_l sim 0 bone (455 485 55) body (0 0 0) 0 cm/s; 
[   27.317] [t37104] Cut watch: copy simulating 1 at its calf_r, velocity 0 cm/s, component at 460 477 11
[   27.317] [t37104] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 452 482 93; his calf_r at 455 485 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 455 485 55 (38 cm from the stump)
[   27.825] [t37104] Injury copy bodies cut t+0.507: NODE_AddSkeletalMeshComponent-39_0: pelvis sim 0 bone (455 474 41) body (0 0 0) 0 cm/s; thigh_l sim 0 bone (455 474 41) body (0 0 0) 0 cm/s; calf_l sim 0 bone (455 474 41) body (0 0 0) 0 cm/s; foot_l sim 0 bone (455 474 41) body (0 0 0) 0 cm/s; thigh_r sim 1 bone (455 474 41) body (455 475 42) 15 cm/s; calf_r sim 1 bone (455 474 41) body (454 479 25) 7 cm/s; foot_r sim 1 bone (454 482 5) body (458 492 3) 0 cm/s; ball_r sim 0 bone (460 494 -2) body (0 0 0) 0 cm/s; upperarm_l sim 0 bone (455 474 41) body (0 0 0) 0 cm/s; lowerarm_l sim 0 bone (455 474 41) body (0 0 0) 0 cm/s; hand_l sim 0 bone (455 474 41) body (0 0 0) 0 cm/s; 
[   27.825] [t37104] Cut watch: copy simulating 1 at its calf_r, velocity 7 cm/s, component at 478 508 59
[   27.825] [t37104] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 448 459 69; his calf_r at 456 477 43 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 455 474 41 (33 cm from the stump)
[   28.325] [t37104] Cut watch: copy simulating 1 at its calf_r, velocity 7 cm/s, component at 482 503 63
[   28.325] [t37104] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 455 454 67; his calf_r at 462 474 42 (33 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 461 471 39 (33 cm from the stump)
[   28.770] [t37104] Injury copy bodies cut t+1.452: NODE_AddSkeletalMeshComponent-39_0: pelvis sim 0 bone (466 467 36) body (0 0 0) 0 cm/s; thigh_l sim 0 bone (466 467 36) body (0 0 0) 0 cm/s; calf_l sim 0 bone (466 467 36) body (0 0 0) 0 cm/s; foot_l sim 0 bone (466 467 36) body (0 0 0) 0 cm/s; thigh_r sim 1 bone (466 467 36) body (467 468 37) 34 cm/s; calf_r sim 1 bone (466 467 36) body (460 475 23) 15 cm/s; foot_r sim 1 bone (454 482 4) body (458 491 3) 1 cm/s; ball_r sim 0 bone (459 494 -2) body (0 0 0) 0 cm/s; upperarm_l sim 0 bone (466 467 36) body (0 0 0) 0 cm/s; lowerarm_l sim 0 bone (466 467 36) body (0 0 0) 0 cm/s; hand_l sim 0 bone (466 467 36) body (0 0 0) 0 cm/s; 
[   28.825] [t37104] Cut watch: copy simulating 1 at its calf_r, velocity 27 cm/s, component at 498 497 51
[   28.825] [t37104] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 466 447 60; his calf_r at 471 469 38 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 468 467 35 (32 cm from the stump)
[   29.339] [t37104] Cut watch: copy simulating 1 at its calf_r, velocity 18 cm/s, component at 506 505 36
[   29.339] [t37104] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 483 438 34; his calf_r at 485 470 30 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 482 467 29 (30 cm from the stump)
[   29.853] [t37104] Cut watch: copy simulating 1 at its calf_r, velocity 30 cm/s, component at 509 504 16
[   29.853] [t37104] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 512 434 18; his calf_r at 501 464 12 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 499 460 11 (30 cm from the stump)
[   30.366] [t37104] Cut watch: copy simulating 1 at its calf_r, velocity 12 cm/s, component at 507 501 -8
[   30.366] [t37104] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 521 435 20; his calf_r at 516 465 10 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 516 461 11 (28 cm from the stump)
[   30.880] [t37104] Cut watch: copy simulating 1 at its calf_r, velocity 77 cm/s, component at 537 506 5
[   30.881] [t37104] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 527 435 22; his calf_r at 532 467 19 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 530 463 20 (28 cm from the stump)
[   31.198] [t37104] EXPECT PASS: leg_health_r <= 0.5 (is 0.1) - cut leg held at 0
[   31.394] [t37104] Cut watch: copy simulating 1 at its calf_r, velocity 2 cm/s, component at 553 498 -2
[   31.394] [t37104] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 528 435 22; his calf_r at 533 464 9 (32 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39_0, its calf_r at 530 461 10 (29 cm from the stump)
```

## results
```
r19_flat_arm_cut_1                       shared  pass      pass 1 fail 0   10 s spawn 945 490 fps 72
r19_flat_arm_cut_2                       shared  pass      pass 1 fail 0   10 s spawn 482 958 fps 72
r19_vr_arm_cut_1                         shared  pass      pass 2 fail 0   10 s spawn 945 490 fps 72
r19_vr_arm_cut_2                         shared  pass      pass 2 fail 0   10 s spawn 945 490 fps 72
r19_flat_foot_then_calf                  shared  pass      pass 1 fail 0   15 s spawn 482 958 fps 71.9
r19_vr_foot_then_calf                    shared  pass      pass 1 fail 0   15 s spawn 460 477 fps 72
```
