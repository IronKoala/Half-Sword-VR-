# fyu1tc round 16: hold to the cut-off copy broken the first tick (root-cause fix) + test + INSTALL

## INSTALLED

- Built commit **60d401f7**. It merges the installed 0m92i2 11e52d43, per ROUND 16 UPDATE 3.
- New main.dll SHA1 **2A912F43CF06E8F131B72B6E711D6BBEE38109C9**, CRC32 **1A117B2B**. It replaced A3D7B04B (the expected installed build). Half Sword was not running.
- His HalfSwordVR.ini went from SHA1 06A12C2D88425BE688380CC4CD80E3AF8DF8A456 to **1786E51D4309ED3991B9CC27CC1AA6DA2EC1C6E5**. The only change is one line added after line 802 `injury_fall_wait_s=12`: line 803 `injury_held_pelvis_cm=20`. A diff against the backup shows that one line and nothing else.
- Backup: `HSVR-Private\backup-2026-12-12T072134Z-install-fyu1tc-60d401f7`, holding main.dll A3D7B04B, HalfSwordVR.ini 06A12C2D and GameProgress.sav 40C95474.

## How the round ran

The tip moved twice while the round was running:
1. **e7954ca7**: the full list-r16 (14 cases). At that point the installed dll was A3D7B04B's predecessor C9E55385, then A3D7B04B, so this build was test only.
2. **25eccf22** (merges c24f8d80 + 3451d78): the 4 r16 thigh cases and the 3 r6 thigh cuts (temp list list-r16b.txt). Test only.
3. **60d401f7** (merges A3D7B04B's 11e52d43): the same 7 thigh cases. All passed with no pelvis_abs_z below -5, so I installed it.

## Results

- In every cut run, "Stump blood: let go" comes in the cut's own tick. His posed pelvis body stays **1-3 cm** from its bone at 89-126 cm/s at t-0. One step after physics on it is 1 cm off at 118-226 cm/s.
  - In rounds 13-15 it was 500-1100 cm off at up to 63,000 cm/s.
- No run sank. pelvis_abs_z min across all r16 thigh runs is 8.7-22.2.
- The r6/r3 cases record head_z/pelvis_z, not pelvis_abs_z. Their minimums (-58 to -71) are the same as in every earlier round, including round 5's installed build and the knockout.
- e7954ca7 run: everything passed. r6_vr_calf_cut_1 ran SLOW (64.8 fps, not counted), but all its expects passed.

Cells: min (pelvis_abs_z, or head_z / pelvis_z), pelvis body `cm off / cm/s` at t-0 (posed) and at t+0.01x, the let-go line, and failed expects.


### Build e7954ca7 (4D437106), full list

```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
r16_vr_thigh_1,shared,1,1,488,0,pass,24,923 927,,68.9
r16_vr_thigh_2,shared,1,2,488,0,pass,29,722 442,,71.9
r16_vr_thigh_3,shared,1,3,488,0,pass,31,945 490,,72
r16_vr_thigh_4,shared,1,4,488,0,pass,30,460 477,,67.3
r16_vr_ko_capsule,shared,2,1,231,0,pass,17,945 490,,71
r6_vr_calf_cut_1,shared,3,1,256,0,SLOW,53,923 927,,64.8
r6_vr_calf_cut_2,shared,3,2,256,0,pass,59,460 477,,71.1
r6_vr_calf_cut_3,shared,3,3,256,0,pass,59,722 1001,,71.4
r6_vr_thigh_cut_1,shared,3,4,256,0,pass,59,945 490,,70.8
r6_vr_thigh_cut_2,shared,3,5,256,0,pass,59,722 442,,71.1
r6_vr_thigh_cut_3,shared,3,6,256,0,pass,60,460 477,,69.1
r3_vr_legs_low2,shared,4,1,264,0,pass,53,722 1001,,69.3
r3_vr_leg_low1,shared,5,1,259,0,pass,54,945 490,,71.5
r3_vr_legs_broken,shared,6,1,253,0,pass,52,722 1001,,72
```

| case | min | t-0 pelvis | t+0.01x pelvis | let go | FAILED |
|---|---|---|---|---|---|
| r16_vr_ko_capsule | pelvis_abs_z 13.7 | 3 / 97 | 1 / 201 | 0 | 0 |
| r16_vr_thigh_1 | pelvis_abs_z 14.6 | 2 / 117 | 1 / 218 | 1 | 0 |
| r16_vr_thigh_2 | pelvis_abs_z 14.9 | 2 / 101 | 1 / 226 | 1 | 0 |
| r16_vr_thigh_3 | pelvis_abs_z 14.1 | 2 / 107 | - | 1 | 0 |
| r16_vr_thigh_4 | pelvis_abs_z 14.6 | 2 / 110 | 1 / 220 | 1 | 0 |
| r3_vr_leg_low1 | head_z 75.1, pelvis_z 16.4 | - | - | 0 | 0 |
| r3_vr_legs_broken | head_z -58.5, pelvis_z -70 | 3 / 89 | 1 / 197 | 0 | 0 |
| r3_vr_legs_low2 | head_z 75.2, pelvis_z 16.4 | - | - | 0 | 0 |
| r6_vr_calf_cut_1 | head_z -65.1, pelvis_z -67.8 | 2 / 93 | 1 / 213 | 1 | 0 |
| r6_vr_calf_cut_2 | head_z -61.3, pelvis_z -63.8 | 2 / 106 | 1 / 218 | 1 | 0 |
| r6_vr_calf_cut_3 | head_z -70.2, pelvis_z -64 | 2 / 98 | - | 1 | 0 |
| r6_vr_thigh_cut_1 | head_z -69.4, pelvis_z -64.3 | 2 / 110 | - | 1 | 0 |
| r6_vr_thigh_cut_2 | head_z -65.3, pelvis_z -64.4 | 2 / 118 | - | 1 | 0 |
| r6_vr_thigh_cut_3 | head_z -69.4, pelvis_z -64.2 | 2 / 123 | 1 / 218 | 1 | 0 |

### Build 25eccf22 (A65BC112), thigh cases

```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
r16_vr_thigh_1,shared,1,1,488,0,pass,24,433 708,,72
r16_vr_thigh_2,shared,1,2,488,0,pass,30,460 477,,72
r16_vr_thigh_3,shared,1,3,488,0,pass,30,482 958,,68.3
r16_vr_thigh_4,shared,1,4,488,0,pass,30,722 442,,72
r6_vr_thigh_cut_1,shared,1,5,256,0,pass,59,722 442,,71.8
r6_vr_thigh_cut_2,shared,1,6,256,0,pass,59,1010 708,,72
r6_vr_thigh_cut_3,shared,1,7,256,0,pass,59,945 490,,71.5
```

| case | min | t-0 pelvis | t+0.01x pelvis | let go | FAILED |
|---|---|---|---|---|---|
| r16_vr_thigh_1 | pelvis_abs_z 15.3 | 2 / 115 | - | 1 | 0 |
| r16_vr_thigh_2 | pelvis_abs_z 20.8 | 2 / 119 | - | 1 | 0 |
| r16_vr_thigh_3 | pelvis_abs_z 14.5 | 2 / 126 | - | 1 | 0 |
| r16_vr_thigh_4 | pelvis_abs_z 18.7 | 2 / 108 | - | 1 | 0 |
| r6_vr_thigh_cut_1 | head_z -68.4, pelvis_z -66.1 | 2 / 104 | - | 1 | 0 |
| r6_vr_thigh_cut_2 | head_z -66.5, pelvis_z -67.1 | 1 / 111 | 1 / 118 | 1 | 0 |
| r6_vr_thigh_cut_3 | head_z -70.5, pelvis_z -63.7 | 2 / 115 | 1 / 213 | 1 | 0 |

### Build 60d401f7 (2A912F43), thigh cases = INSTALLED build

```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
r16_vr_thigh_1,shared,1,1,488,0,pass,25,722 442,,72
r16_vr_thigh_2,shared,1,2,488,0,pass,30,460 477,,70.6
r16_vr_thigh_3,shared,1,3,488,0,pass,30,460 477,,66.6
r16_vr_thigh_4,shared,1,4,488,0,pass,31,1010 708,,71.9
r6_vr_thigh_cut_1,shared,1,5,256,0,pass,59,460 477,,72
r6_vr_thigh_cut_2,shared,1,6,256,0,pass,59,433 708,,72
r6_vr_thigh_cut_3,shared,1,7,256,0,pass,59,433 708,,72
```

| case | min | t-0 pelvis | t+0.01x pelvis | let go | FAILED |
|---|---|---|---|---|---|
| r16_vr_thigh_1 | pelvis_abs_z 22.2 | 2 / 115 | - | 1 | 0 |
| r16_vr_thigh_2 | pelvis_abs_z 21.5 | 2 / 115 | 1 / 222 | 1 | 0 |
| r16_vr_thigh_3 | pelvis_abs_z 8.7 | 2 / 105 | - | 1 | 0 |
| r16_vr_thigh_4 | pelvis_abs_z 13.5 | 2 / 110 | - | 1 | 0 |
| r6_vr_thigh_cut_1 | head_z -70.9, pelvis_z -64.2 | 2 / 103 | - | 1 | 0 |
| r6_vr_thigh_cut_2 | head_z -65.3, pelvis_z -67.2 | 2 / 110 | - | 1 | 0 |
| r6_vr_thigh_cut_3 | head_z -69.6, pelvis_z -61.6 | 2 / 114 | - | 1 | 0 |

## Verbatim lines, installed build 60d401f7 (every case): Stump blood: let go / Injury: legs / he is up / Injury handover t-0 / t+0.000

### r16_vr_thigh_1
```
[   24.663] [t39264] Stump blood: let go of his cut-off NODE_AddSkeletalMeshComponent-39 (hold NODE_AddPhysicsConstraintComponent-61 broken) so it falls with its blood
[   24.666] [t39264] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.96, Leg R Tonus 0.96)
[   24.666] [t39264] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
[   24.666] [t39264] Injury bodies t-0 (posed): pelvis sim 0 bone z 95 body (723 442 93) 2 cm off, 115 cm/s; spine_03 sim 0 bone z 110 body (724 443 109) 1 cm off, 223 cm/s; thigh_l sim 0 bone z 93 body (728 437 75) 18 cm off, 105 cm/s; calf_l HIDDEN sim 0 bone z 55 body (724 435 37) 19 cm off, 75 cm/s; foot_l HIDDEN sim 0 bone z 19 body (725 435 14) 5 cm off, 59 cm/s; thigh_r sim 0 bone z 93 body (724 449 75) 18 cm off, 105 cm/s; calf_r sim 0 bone z 55 body (720 449 41) 15 cm off, 101 cm/s; foot_r sim 0 bone z 19 body (722 449 24) 5 cm off, 87 cm/s; 
[   24.666] [t39264] Injury handover t-0: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   24.667] [t39264] Injury handover t+0.000: pelvis z 95.1 (capsule z 78.8) v (-19, -8, -113), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
```

### r16_vr_thigh_2
```
[   54.672] [t39264] Stump blood: let go of his cut-off NODE_AddSkeletalMeshComponent-39 (hold NODE_AddPhysicsConstraintComponent-61 broken) so it falls with its blood
[   54.675] [t39264] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
[   54.675] [t39264] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
[   54.675] [t39264] Injury bodies t-0 (posed): pelvis sim 0 bone z 95 body (460 478 93) 2 cm off, 115 cm/s; spine_03 sim 0 bone z 110 body (461 479 109) 1 cm off, 221 cm/s; thigh_l sim 0 bone z 93 body (467 477 75) 18 cm off, 105 cm/s; calf_l HIDDEN sim 0 bone z 55 body (466 473 37) 19 cm off, 78 cm/s; foot_l HIDDEN sim 0 bone z 19 body (466 474 14) 5 cm off, 62 cm/s; thigh_r sim 0 bone z 93 body (456 484 75) 18 cm off, 105 cm/s; calf_r sim 0 bone z 55 body (454 480 41) 15 cm off, 101 cm/s; foot_r sim 0 bone z 19 body (455 482 24) 5 cm off, 87 cm/s; 
[   54.675] [t39264] Injury handover t-0: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   54.675] [t39264] Injury handover t+0.000: pelvis z 95.1 (capsule z 78.8) v (-11, -17, -113), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   54.686] [t39264] Injury bodies t+0.010: pelvis sim 1 bone z 91 body (460 478 90) 1 cm off, 222 cm/s; spine_03 sim 1 bone z 104 body (461 479 107) 3 cm off, 216 cm/s; thigh_l sim 1 bone z 89 body (467 477 73) 17 cm off, 219 cm/s; calf_l HIDDEN sim 0 bone z 53 body (466 473 37) 16 cm off, 0 cm/s; foot_l HIDDEN sim 0 bone z 16 body (466 474 14) 2 cm off, 0 cm/s; thigh_r sim 1 bone z 89 body (456 484 73) 17 cm off, 216 cm/s; calf_r sim 1 bone z 57 body (454 480 39) 18 cm off, 213 cm/s; foot_r sim 1 bone z 25 body (455 482 21) 4 cm off, 212 cm/s; 
```

### r16_vr_thigh_3
```
[   84.669] [t39264] Stump blood: let go of his cut-off NODE_AddSkeletalMeshComponent-39 (hold NODE_AddPhysicsConstraintComponent-61 broken) so it falls with its blood
[   84.672] [t39264] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
[   84.672] [t39264] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
[   84.672] [t39264] Injury bodies t-0 (posed): pelvis sim 0 bone z 95 body (459 478 93) 2 cm off, 105 cm/s; spine_03 sim 0 bone z 110 body (458 479 110) 1 cm off, 185 cm/s; thigh_l sim 0 bone z 93 body (463 484 76) 18 cm off, 94 cm/s; calf_l HIDDEN sim 0 bone z 55 body (466 481 37) 19 cm off, 71 cm/s; foot_l HIDDEN sim 0 bone z 19 body (465 482 14) 5 cm off, 60 cm/s; thigh_r sim 0 bone z 93 body (452 477 76) 18 cm off, 90 cm/s; calf_r sim 0 bone z 55 body (454 473 41) 15 cm off, 92 cm/s; foot_r sim 0 bone z 19 body (453 475 24) 5 cm off, 82 cm/s; 
[   84.673] [t39264] Injury handover t-0: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   84.673] [t39264] Injury handover t+0.000: pelvis z 95.1 (capsule z 78.8) v (15, -28, -100), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
```

### r16_vr_thigh_4
```
[  114.664] [t39264] Stump blood: let go of his cut-off NODE_AddSkeletalMeshComponent-39 (hold NODE_AddPhysicsConstraintComponent-61 broken) so it falls with its blood
[  114.667] [t39264] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.99, Leg R Tonus 0.99)
[  114.667] [t39264] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
[  114.667] [t39264] Injury bodies t-0 (posed): pelvis sim 0 bone z 95 body (1009 708 93) 2 cm off, 110 cm/s; spine_03 sim 0 bone z 110 body (1007 708 109) 1 cm off, 198 cm/s; thigh_l sim 0 bone z 93 body (1007 715 75) 18 cm off, 102 cm/s; calf_l HIDDEN sim 0 bone z 55 body (1011 716 37) 19 cm off, 79 cm/s; foot_l HIDDEN sim 0 bone z 19 body (1010 715 14) 5 cm off, 63 cm/s; thigh_r sim 0 bone z 93 body (1005 702 75) 18 cm off, 99 cm/s; calf_r sim 0 bone z 55 body (1009 701 41) 15 cm off, 93 cm/s; foot_r sim 0 bone z 19 body (1007 701 24) 5 cm off, 81 cm/s; 
[  114.667] [t39264] Injury handover t-0: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[  114.667] [t39264] Injury handover t+0.000: pelvis z 95.1 (capsule z 78.8) v (21, -9, -108), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
```

### r6_vr_thigh_cut_1
```
[  144.669] [t39264] Stump blood: let go of his cut-off NODE_AddSkeletalMeshComponent-39 (hold NODE_AddPhysicsConstraintComponent-61 broken) so it falls with its blood
[  144.672] [t39264] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.99, Leg R Tonus 0.99)
[  144.672] [t39264] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
[  144.672] [t39264] Injury bodies t-0 (posed): pelvis sim 0 bone z 95 body (460 477 93) 2 cm off, 103 cm/s; spine_03 sim 0 bone z 110 body (461 476 110) 1 cm off, 196 cm/s; thigh_l sim 0 bone z 93 body (460 470 76) 18 cm off, 90 cm/s; calf_l HIDDEN sim 0 bone z 55 body (457 470 37) 19 cm off, 66 cm/s; foot_l HIDDEN sim 0 bone z 19 body (458 470 14) 5 cm off, 58 cm/s; thigh_r sim 0 bone z 93 body (465 482 76) 18 cm off, 90 cm/s; calf_r sim 0 bone z 55 body (462 484 42) 15 cm off, 94 cm/s; foot_r sim 0 bone z 19 body (464 483 24) 5 cm off, 84 cm/s; 
[  144.673] [t39264] Injury handover t-0: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[  144.673] [t39264] Injury handover t+0.000: pelvis z 95.1 (capsule z 78.8) v (-32, 8, -98), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
```

### r6_vr_thigh_cut_2
```
[  203.645] [t39264] Stump blood: let go of his cut-off NODE_AddSkeletalMeshComponent-39 (hold NODE_AddPhysicsConstraintComponent-61 broken) so it falls with its blood
[  203.648] [t39264] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.99, Leg R Tonus 0.99)
[  203.648] [t39264] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
[  203.648] [t39264] Injury bodies t-0 (posed): pelvis sim 0 bone z 95 body (434 708 93) 2 cm off, 110 cm/s; spine_03 sim 0 bone z 110 body (435 708 109) 1 cm off, 210 cm/s; thigh_l sim 0 bone z 93 body (437 702 76) 18 cm off, 98 cm/s; calf_l HIDDEN sim 0 bone z 55 body (434 700 37) 19 cm off, 72 cm/s; foot_l HIDDEN sim 0 bone z 19 body (435 701 14) 5 cm off, 61 cm/s; thigh_r sim 0 bone z 93 body (436 715 76) 18 cm off, 97 cm/s; calf_r sim 0 bone z 55 body (432 715 41) 15 cm off, 96 cm/s; foot_r sim 0 bone z 19 body (434 715 24) 5 cm off, 85 cm/s; 
[  203.648] [t39264] Injury handover t-0: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[  203.649] [t39264] Injury handover t+0.000: pelvis z 95.1 (capsule z 78.8) v (-29, -4, -106), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
```

### r6_vr_thigh_cut_3
```
[  262.696] [t39264] Stump blood: let go of his cut-off NODE_AddSkeletalMeshComponent-39 (hold NODE_AddPhysicsConstraintComponent-61 broken) so it falls with its blood
[  262.699] [t39264] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.96, Leg R Tonus 0.96)
[  262.699] [t39264] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
[  262.699] [t39264] Injury bodies t-0 (posed): pelvis sim 0 bone z 95 body (433 709 93) 2 cm off, 114 cm/s; spine_03 sim 0 bone z 110 body (434 710 109) 1 cm off, 220 cm/s; thigh_l sim 0 bone z 93 body (440 710 75) 18 cm off, 104 cm/s; calf_l HIDDEN sim 0 bone z 55 body (440 706 37) 19 cm off, 75 cm/s; foot_l HIDDEN sim 0 bone z 19 body (440 707 14) 5 cm off, 60 cm/s; thigh_r sim 0 bone z 93 body (428 713 75) 18 cm off, 103 cm/s; calf_r sim 0 bone z 55 body (426 710 41) 15 cm off, 99 cm/s; foot_r sim 0 bone z 19 body (427 712 24) 5 cm off, 86 cm/s; 
[  262.699] [t39264] Injury handover t-0: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[  262.699] [t39264] Injury handover t+0.000: pelvis z 95.1 (capsule z 78.8) v (-6, -22, -112), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
```
