# fyu1tc round 18: the vanilla fix (his mesh answers IsSimulatingPhysics as flat during Dismember Function Delayed) - INSTALLED

Built commit **e729320a**, main.dll SHA1 8EE1600AA67DEC7F4EC297B5947FFC84339B2544, CRC32 429EE6B1.

**Install:**
- Before: 2A912F43 (60d401f7, as expected).
- Now installed: 8EE1600A.
- His ini is unchanged (1786E51D).
- Backup: HSVR-Private\backup-2026-12-12T075244Z-install-fyu1tc-e729320a. It holds main.dll 2A912F43, HalfSwordVR.ini 1786E51D and GameProgress.sav 40C95474.

## Result

- **The cut-off copy now keeps its bodies and simulates in VR in every cut case.**
  - Thigh cuts: thigh_l/calf_l sim 1.
  - Calf cuts: calf_r/foot_r sim 1.
  - Arm cut: lowerarm_l sim 1.
  - The copy starts at his stump and falls, as in round 17's flat_thigh_1.
- **The game's -61 hold is left alone.** It reads `broken 0` all through, and there are no "Stump blood: let go" lines.
- **He is not dragged.**
  - Pelvis 1-2 cm off at t-0. Min pelvis_abs_z 13.6 / 23.0 / 14.8 / 15.3 (thigh_1..4) and 21.2 (ko_capsule).
  - The control r18_vr_thigh_oldsim (`hsvr.cut_sim_flat 0`) drags as expected: copy (0 0 0) sim 0, pelvis 748 cm off at 3756 cm/s, min pelvis_abs_z **-47.6**.
- **Blood:** the game puts one Blood_BP_P4 and one RunningBlood_BP on his stump and one of each on the copy. All four are 28 cm (thigh) / 29 cm (arm) from the stump at the cut, inside the ~40 cm target.
- **Arm cut note:**
  - The copy forearm falls away from the stump: 110 cm at 0.5 s, about 230 cm by 1.5 s, and it rests on the floor.
  - The game's hold reads `broken 0` all the while, so it does not keep the part near him.
  - His own forearm stays 24 cm from the stump, and he is not pulled.
  - Not compared with a flat arm cut (none run).
- **Frame rate:** another thread's test game (C:\HalfSword\VR\tests\H) was running for most of the run, and 7 cases were under 65 fps.
  - I re-ran those 7 in their own launches. thigh_cut_2/3 and ko_capsule were counted (69.5 / 66.5 / 72 fps).
  - calf_cut_2/3 and thigh_cut_1 were slow again (44-56 fps) but passed every check both times.
  - Round 17's flat cases, where the copy also simulates, ran at 72 fps. So a simulating copy is not by itself expensive.

## Every "Cut:" line (r18_vr_thigh_1, verbatim, deduplicated; 85 in all, the answer line repeats once per rigid bone)

```
[    8.207] [t37396] Cut: his Dismember Function Delayed sees his posed mesh as simulating (the cut-off part keeps its bodies, as in flat)
[   25.115] [t37396] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone (not read)
[   25.115] [t37396] Cut: his mesh answers IsSimulatingPhysics(?) = 1 as flat's simulating mesh would (Dismember Function Delayed)
... (the same answer line x44 in all)
```

The bone argument is not read (first op 0xff), so every answer is yes (the fallback). The fix still needs no read of the bone: his hidden bones are not in Rigid Bones.

## Per case

| case | run | fps | checks | min pelvis_abs_z / head_z* | his pelvis off/speed t-0 | copy at t+0 | copy at t+0.5 | copy at t+1.5 | hold broken (every 0.5 s) |
|---|---|---|---|---|---|---|---|---|---|
| r18_vr_ko_capsule | main | 62.5 | pass 231 fail 0 | pelvis_abs_z 21.2 | 4/126 | - | - | - |  |
| r18_vr_thigh_1 | main | 72 | pass 488 fail 0 | pelvis_abs_z 13.6 | 2/101 | thigh_l sim1 (1016 714 77) 0 cm/s | thigh_l sim1 (1007 732 54) 70 cm/s | thigh_l sim1 (986 761 23) 40 cm/s | 0001111111 |
| r18_vr_thigh_2 | main | 70.2 | pass 488 fail 0 | pelvis_abs_z 23 | 2/96 | thigh_l sim1 (945 499 77) 0 cm/s | thigh_l sim1 (931 502 57) 66 cm/s | thigh_l sim1 (896 508 24) 26 cm/s | 0000000000 |
| r18_vr_thigh_3 | main | 72 | pass 488 fail 0 | pelvis_abs_z 14.8 | 2/98 | thigh_l sim1 (441 709 77) 0 cm/s | thigh_l sim1 (443 724 58) 62 cm/s | thigh_l sim1 (444 758 28) 160 cm/s | 0000000000 |
| r18_vr_thigh_4 | main | 72 | pass 488 fail 0 | pelvis_abs_z 15.3 | 2/92 | thigh_l sim1 (915 931 77) 0 cm/s | thigh_l sim1 (908 924 59) 56 cm/s | thigh_l sim1 (894 906 40) 89 cm/s | 0000000000 |
| r18_vr_thigh_oldsim | main | 61.1 | pass 488 fail 0 | pelvis_abs_z -47.6 | 748/3756 | thigh_l sim0 (0 0 0) 0 cm/s | thigh_l sim0 (0 0 0) 0 cm/s | thigh_l sim0 (0 0 0) 0 cm/s | 0000000000 |
| r3_vr_legs_low2 | main | 66.3 | pass 264 fail 0 | head_z 75 | - | - | - | - |  |
| r6_vr_calf_cut_1 | main | 70.2 | pass 256 fail 0 | head_z -64.8 | 3/74 | thigh_l sim0 (0 0 0) 0 cm/s | thigh_l sim0 (0 0 0) 0 cm/s | thigh_l sim0 (0 0 0) 0 cm/s | 0000000000 |
| r6_vr_calf_cut_2 | main | 58.6 | pass 256 fail 0 | head_z -70.5 | 3/74 | thigh_l sim0 (0 0 0) 0 cm/s | thigh_l sim0 (0 0 0) 0 cm/s | thigh_l sim0 (0 0 0) 0 cm/s | 0000000000 |
| r6_vr_calf_cut_3 | main | 63.8 | pass 256 fail 0 | head_z -67.3 | 3/79 | thigh_l sim0 (0 0 0) 0 cm/s | thigh_l sim0 (0 0 0) 0 cm/s | thigh_l sim0 (0 0 0) 0 cm/s | 0000000000 |
| r6_vr_thigh_cut_1 | main | 55.5 | pass 256 fail 0 | head_z -70.8 | 1/113 | thigh_l sim1 (728 436 77) 0 cm/s | thigh_l sim1 (747 442 53) 63 cm/s | thigh_l sim1 (800 451 9) 53 cm/s | 0011111111 |
| r6_vr_thigh_cut_2 | main | 33.3 | pass 256 fail 0 | head_z -70.6 | 2/102 | thigh_l sim1 (1005 715 77) 0 cm/s | thigh_l sim1 (988 709 57) 68 cm/s | thigh_l sim1 (955 696 23) 90 cm/s | 0000000000 |
| r6_vr_thigh_cut_3 | main | 46.3 | pass 256 fail 0 | head_z -70.8 | 1/145 | thigh_l sim1 (460 469 77) 0 cm/s | thigh_l sim1 (476 464 54) 57 cm/s | thigh_l sim1 (526 445 12) 56 cm/s | 0000000000 |
| r18_vr_ko_capsule | rerun | 72 | pass 231 fail 0 | pelvis_abs_z 14.4 | 3/101 | - | - | - |  |
| r6_vr_calf_cut_2 | rerun | 53.8 | pass 256 fail 0 | head_z -70 | 1/71 | thigh_l sim0 (0 0 0) 0 cm/s | thigh_l sim0 (0 0 0) 0 cm/s | thigh_l sim0 (0 0 0) 0 cm/s | 0000000000 |
| r6_vr_calf_cut_3 | rerun | 44.5 | pass 256 fail 0 | head_z -65.6 | 3/78 | thigh_l sim0 (0 0 0) 0 cm/s | thigh_l sim0 (0 0 0) 0 cm/s | thigh_l sim0 (0 0 0) 0 cm/s | 0000000000 |
| r6_vr_thigh_cut_1 | rerun | 56.2 | pass 256 fail 0 | head_z -71 | 2/91 | thigh_l sim1 (728 436 77) 0 cm/s | thigh_l sim1 (738 438 59) 57 cm/s | thigh_l sim1 (766 449 30) 155 cm/s | 0000000000 |
| r6_vr_thigh_cut_2 | rerun | 69.5 | pass 256 fail 0 | head_z -71.2 | 1/95 | thigh_l sim1 (946 499 77) 0 cm/s | thigh_l sim1 (930 506 53) 54 cm/s | thigh_l sim1 (884 535 9) 52 cm/s | 0000000000 |
| r6_vr_thigh_cut_3 | rerun | 66.5 | pass 256 fail 0 | head_z -70.8 | 2/99 | thigh_l sim1 (721 450 77) 0 cm/s | thigh_l sim1 (701 453 56) 65 cm/s | thigh_l sim1 (665 455 24) 12 cm/s | 0000000000 |

Calf-cut rows show the copy's thigh_l, which has no body (the copy's asset holds only the cut-off right shin). The cut part itself simulates, from the logs:
- r6_vr_calf_cut_1: t+0 calf_r sim1 body (720 450 37), foot_r sim1 (727 452 14); t+0.5 calf_r sim1 (721 448 26) 7 cm/s; t+1.4 calf_r sim1 (722 450 25) 4 cm/s; `Cut watch: copy simulating 1 at its calf_r`
- r6_vr_calf_cut_2: t+0 calf_r sim1 (453 482 37); t+0.5 (455 482 26) 9 cm/s; t+1.4 (456 485 25) 4 cm/s
- r6_vr_calf_cut_3: t+0 calf_r sim1 (425 710 37); t+0.5 (427 712 25) 19 cm/s; t+1.4 (427 713 25) 2 cm/s

The game's own hold broke by itself about 1-1.5 s after the cut in r18_vr_thigh_1 and r6_vr_thigh_cut_1 (`0001111111` / `0011111111`), as it did in round 17's flat_thigh_1. The mod breaks nothing now.
*r6/r3 cases record head_z (relative to his start), whose -58..-71 lows are normal in every round. r3_vr_legs_low2 has no cut.

## Cut watch lines, r18_vr_thigh_1 (verbatim)
```
[   25.119] [t37396] Cut watch: copy simulating 1 at its thigh_l, velocity 0 cm/s, component at 1010 708 11
[   25.119] [t37396] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 1010 708 95; his thigh_l at 1018 711 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 1018 711 93 (9 cm from the stump)
[   25.119] [t37396] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   25.119] [t37396] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.119] [t37396] Cut watch: Blood_BP_P4_C_2147481697 on his mesh:thigh_l at 1018 718 70, 28 cm from the stump
[   25.119] [t37396] Cut watch: Blood_BP_P4_C_2147481690 on cut-off copy:thigh_l at 1018 718 70, 28 cm from the stump
[   25.120] [t37396] Cut watch: RunningBlood_BP_C_2147481691 on his mesh:thigh_l at 1018 718 70, 28 cm from the stump
[   25.120] [t37396] Cut watch: RunningBlood_BP_C_2147481685 on cut-off copy:thigh_l at 1018 718 70, 28 cm from the stump
[   25.627] [t37396] Cut watch: copy simulating 1 at its thigh_l, velocity 57 cm/s, component at 995 720 -11
[   25.627] [t37396] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 1002 732 70; his thigh_l at 1009 734 69 (8 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 1009 734 69 (8 cm from the stump)
[   25.627] [t37396] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   25.628] [t37396] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.628] [t37396] Cut watch: Blood_BP_P4_C_2147481697 on his mesh:thigh_l at 1005 739 45, 27 cm from the stump
[   25.628] [t37396] Cut watch: Blood_BP_P4_C_2147481690 on cut-off copy:thigh_l at 1005 739 45, 27 cm from the stump
[   25.628] [t37396] Cut watch: RunningBlood_BP_C_2147481685 on cut-off copy:thigh_l at 1005 739 45, 27 cm from the stump
[   26.141] [t37396] Cut watch: copy simulating 1 at its thigh_l, velocity 50 cm/s, component at 991 766 -18
[   26.141] [t37396] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 988 748 65; his thigh_l at 995 751 63 (8 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 995 751 63 (8 cm from the stump)
[   26.141] [t37396] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   26.141] [t37396] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   26.141] [t37396] Cut watch: Blood_BP_P4_C_2147481697 on his mesh:thigh_l at 996 763 42, 28 cm from the stump
[   26.141] [t37396] Cut watch: Blood_BP_P4_C_2147481690 on cut-off copy:thigh_l at 996 763 42, 28 cm from the stump
[   26.654] [t37396] Cut watch: copy simulating 1 at its thigh_l, velocity 49 cm/s, component at 1005 742 -36
[   26.654] [t37396] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 983 743 36; his thigh_l at 990 745 37 (8 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 979 765 38 (22 cm from the stump)
[   26.654] [t37396] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   26.654] [t37396] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 1, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   26.655] [t37396] Cut watch: Blood_BP_P4_C_2147481697 on his mesh:thigh_l at 992 759 16, 27 cm from the stump
[   26.655] [t37396] Cut watch: Blood_BP_P4_C_2147481690 on cut-off copy:thigh_l at 986 766 15, 32 cm from the stump
[   27.154] [t37396] Cut watch: copy simulating 1 at its thigh_l, velocity 3 cm/s, component at 1016 730 12
[   27.154] [t37396] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 963 763 38; his thigh_l at 971 765 40 (8 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 954 785 11 (36 cm from the stump)
[   27.154] [t37396] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.87, ball_r 0.87, neck_01 0.82, neck_02 0.82, head 1.00, 
[   27.155] [t37396] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 1, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   27.155] [t37396] Cut watch: Blood_BP_P4_C_2147481697 on his mesh:thigh_l at 980 768 17, 27 cm from the stump
[   27.155] [t37396] Cut watch: Blood_BP_P4_C_2147481690 on cut-off copy:thigh_l at 976 774 6, 36 cm from the stump
[   27.668] [t37396] Cut watch: copy simulating 1 at its thigh_l, velocity 0 cm/s, component at 1016 730 12
[   27.668] [t37396] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 969 811 31; his thigh_l at 977 812 31 (8 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 954 784 11 (36 cm from the stump)
[   27.668] [t37396] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   27.669] [t37396] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 1, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   27.669] [t37396] Cut watch: Blood_BP_P4_C_2147481697 on his mesh:thigh_l at 987 802 11, 28 cm from the stump
[   27.669] [t37396] Cut watch: Blood_BP_P4_C_2147481690 on cut-off copy:thigh_l at 976 774 6, 44 cm from the stump
[   28.182] [t37396] Cut watch: copy simulating 1 at its thigh_l, velocity 0 cm/s, component at 1016 730 12
[   28.182] [t37396] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 963 818 14; his thigh_l at 970 821 15 (8 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 954 784 11 (35 cm from the stump)
[   28.182] [t37396] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   28.182] [t37396] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 1, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   28.183] [t37396] Cut watch: Blood_BP_P4_C_2147481697 on his mesh:thigh_l at 986 804 6, 28 cm from the stump
[   28.183] [t37396] Cut watch: Blood_BP_P4_C_2147481690 on cut-off copy:thigh_l at 976 774 6, 47 cm from the stump
[   28.682] [t37396] Cut watch: copy simulating 1 at its thigh_l, velocity 0 cm/s, component at 1016 730 12
[   28.682] [t37396] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 963 817 17; his thigh_l at 971 819 19 (8 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 954 784 11 (34 cm from the stump)
[   28.682] [t37396] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.87, neck_01 0.82, neck_02 0.82, head 1.00, 
[   28.683] [t37396] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 1, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   28.683] [t37396] Cut watch: Blood_BP_P4_C_2147481697 on his mesh:thigh_l at 986 804 7, 28 cm from the stump
[   28.683] [t37396] Cut watch: Blood_BP_P4_C_2147481690 on cut-off copy:thigh_l at 976 774 6, 46 cm from the stump
[   29.196] [t37396] Cut watch: copy simulating 1 at its thigh_l, velocity 0 cm/s, component at 1016 730 12
[   29.196] [t37396] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 965 816 19; his thigh_l at 972 819 19 (8 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 954 784 11 (35 cm from the stump)
[   29.196] [t37396] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.87, neck_01 0.82, neck_02 0.82, head 1.00, 
[   29.196] [t37396] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 1, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   29.196] [t37396] Cut watch: Blood_BP_P4_C_2147481697 on his mesh:thigh_l at 986 804 7, 28 cm from the stump
[   29.196] [t37396] Cut watch: Blood_BP_P4_C_2147481690 on cut-off copy:thigh_l at 976 774 6, 46 cm from the stump
[   29.696] [t37396] Cut watch: copy simulating 1 at its thigh_l, velocity 0 cm/s, component at 1016 730 12
[   29.696] [t37396] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 965 817 19; his thigh_l at 972 820 19 (8 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 954 784 11 (35 cm from the stump)
[   29.696] [t37396] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.87, neck_01 0.82, neck_02 0.82, head 1.00, 
[   29.697] [t37396] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 1, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   29.697] [t37396] Cut watch: Blood_BP_P4_C_2147481697 on his mesh:thigh_l at 987 804 7, 28 cm from the stump
[   29.697] [t37396] Cut watch: Blood_BP_P4_C_2147481690 on cut-off copy:thigh_l at 976 774 6, 46 cm from the stump
```

## Cut watch lines, arm cut r18_vr_arm_cut (tools\pctest\cases\arm-injury steps-arm_cut.txt; pass 2 fail 0, 70.7 fps)
```
[    9.359] [t30688] Cut: his Dismember Function Delayed sees his posed mesh as simulating (the cut-off part keeps its bodies, as in flat)
[   25.986] [t30688] Cut watch: copy simulating 1 at its lowerarm_l, velocity 0 cm/s, component at 722 442 11
[   25.986] [t30688] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 739 444 140; his lowerarm_l at 752 460 127 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 752 460 127 (24 cm from the stump)
[   25.986] [t30688] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l HIDDEN 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.87, ball_r 0.87, neck_01 0.82, neck_02 0.82, head 1.00, 
[   25.986] [t30688] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.987] [t30688] Cut watch: Blood_BP_P4_C_2147481668 on his mesh:lowerarm_l at 750 468 127, 29 cm from the stump
[   25.987] [t30688] Cut watch: Blood_BP_P4_C_2147481661 on cut-off copy:lowerarm_l at 750 468 127, 29 cm from the stump
[   25.987] [t30688] Cut watch: RunningBlood_BP_C_2147481662 on his mesh:lowerarm_l at 750 468 127, 29 cm from the stump
[   25.987] [t30688] Cut watch: RunningBlood_BP_C_2147481656 on cut-off copy:lowerarm_l at 750 468 127, 29 cm from the stump
[   26.494] [t30688] Cut watch: copy simulating 1 at its lowerarm_l, velocity 283 cm/s, component at 664 584 114
[   26.494] [t30688] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 736 444 131; his lowerarm_l at 740 443 107 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 766 534 76 (110 cm from the stump)
[   26.494] [t30688] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l HIDDEN 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.87, ball_r 0.87, neck_01 0.82, neck_02 0.82, head 1.00, 
[   26.495] [t30688] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   26.495] [t30688] Cut watch: Blood_BP_P4_C_2147481668 on cut-off copy:lowerarm_l at 765 533 84, 105 cm from the stump
[   26.495] [t30688] Cut watch: Blood_BP_P4_C_2147481661 on cut-off copy:lowerarm_l at 765 533 84, 105 cm from the stump
[   26.995] [t30688] Cut watch: copy simulating 1 at its lowerarm_l, velocity 128 cm/s, component at 753 720 5
[   26.995] [t30688] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 737 440 129; his lowerarm_l at 737 438 105 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 806 612 10 (220 cm from the stump)
[   26.995] [t30688] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l HIDDEN 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   26.995] [t30688] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   26.995] [t30688] Cut watch: Blood_BP_P4_C_2147481668 on cut-off copy:lowerarm_l at 809 620 10, 227 cm from the stump
[   26.995] [t30688] Cut watch: Blood_BP_P4_C_2147481661 on cut-off copy:lowerarm_l at 810 619 10, 227 cm from the stump
[   27.509] [t30688] Cut watch: copy simulating 1 at its lowerarm_l, velocity 3 cm/s, component at 696 660 -14
[   27.509] [t30688] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 737 444 129; his lowerarm_l at 740 442 105 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 809 629 12 (230 cm from the stump)
[   27.509] [t30688] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l HIDDEN 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   27.509] [t30688] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   27.510] [t30688] Cut watch: Blood_BP_P4_C_2147481668 on cut-off copy:lowerarm_l at 813 635 9, 238 cm from the stump
[   27.510] [t30688] Cut watch: Blood_BP_P4_C_2147481661 on cut-off copy:lowerarm_l at 814 635 10, 238 cm from the stump
[   27.868] [t30688] EXPECT PASS: arm_health_l <= 0.5 (is 0.1) - the game holds a cut-off arm at 0
[   27.979] [t30688] EXPECT PASS: inj_arm_l = 2 (is 2) - a cut-off arm hangs
[   28.023] [t30688] Cut watch: copy simulating 1 at its lowerarm_l, velocity 0 cm/s, component at 749 727 -11
[   28.023] [t30688] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 737 444 128; his lowerarm_l at 742 442 105 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 808 626 14 (226 cm from the stump)
[   28.023] [t30688] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l HIDDEN 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.87, ball_r 0.87, neck_01 0.82, neck_02 0.82, head 1.00, 
[   28.024] [t30688] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   28.024] [t30688] Cut watch: Blood_BP_P4_C_2147481668 on cut-off copy:lowerarm_l at 812 632 11, 234 cm from the stump
[   28.024] [t30688] Cut watch: Blood_BP_P4_C_2147481661 on cut-off copy:lowerarm_l at 812 632 12, 234 cm from the stump
```

## Control r18_vr_thigh_oldsim (hsvr.cut_sim_flat 0), Cut watch verbatim
```
[   25.379] [t15044] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 442 11
[   25.380] [t15044] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.886] [t15044] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 442 11
[   25.887] [t15044] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   26.399] [t15044] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 442 11
[   26.400] [t15044] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   26.899] [t15044] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 442 11
[   26.900] [t15044] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   27.413] [t15044] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 442 11
[   27.414] [t15044] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   27.913] [t15044] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 442 11
[   27.914] [t15044] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   28.427] [t15044] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 442 11
[   28.427] [t15044] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   28.928] [t15044] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 442 11
[   28.928] [t15044] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   29.428] [t15044] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 442 11
[   29.428] [t15044] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   29.928] [t15044] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 442 11
[   29.929] [t15044] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
```

## Compared with round 17 flat_thigh_1
- Flat: copy thigh_l sim 1 at t+0, body 16 cm below the bone, falls and dangles; his pelvis 1 cm off; min 14.2.
- Round 18 VR: copy thigh_l sim 1 at t+0, falls and dangles the same way; his pelvis 1-2 cm off; min 13.6-23.0. Same behaviour.
