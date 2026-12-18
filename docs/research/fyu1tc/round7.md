# fyu1tc round 7: held-pelvis check for the never-Fallen timeout (test only)

Built commit **fd82a109** (branch claude/project-thread-fyu1tc), main.dll SHA1 **D4AF5273** (D4AF52739769B4A43E2FF824352A027B7D06365B). Test copy C:\HalfSword\VR\tests\fyu1tc, tools\pctest\run-suite.ps1 -Copy, list tools\pctest\cases\leg-injury\list-r6.txt.
Raw results: HSVR-Private\fyu1tc\round-7\ (copy of suite-fyu1tc-r7-2026-12-12T044637Z).

## What it shows

- Build fd82a109 compiled clean. No install this round.
- **No stand-up on the stump in any run:** there is no "Injury: legs down over" or "Injury: he is up" line in any of the 10 runs. In all 7 cut runs the game set Fallen 0.0-0.2 s after the cut, and he stayed down.
- r6 calf_cut_1/2/3, thigh_cut_1/2 pass 256/256. r6_vr_thigh_cut_3 passes 256/256 on its fresh re-run.
- **Shared r6_vr_thigh_cut_3 failed 29 checks because he fell out of the world, not because of the stump.** These are all the recorded head_z/pelvis_z failures below -100000 cm (t+18..t+44). At the cut, the capsule was flung: "Knock sample: capsule 77177 cm/s, stumble 0 cm, lean 97 deg, Fallen 0, moved 964 cm". At t+2 the body was at actor z -2770 (head -30). Between t+2 and t+4 the physics body dropped through the floor: Body: actor (244, 25, -2408) pelvis (241, 39, -5700), then pelvis -9474 one second later, head_z -6927 at t+4 and -97687 at t+16. This is the third cut at the same spawn (923 927) in one launch. Round 4's r3_vr_thigh_getup (head_z -70 -> -506) looks like the same thing more slowly. Follow-up: guard the body while the game holds him (e.g. re-seat it on the floor or keep the capsule under the pelvis).
- Extra list: r3_vr_legs_broken 253/253 (game set Fallen 12.8 s after both legs broke), r3_vr_legs_low2 264/264, r3_vr_leg_low1 259/259; all three were SLOW (50.3-64.4 fps min, other test games running at the same time).
## results.csv
```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
r6_vr_calf_cut_1,shared,1,1,256,0,pass,53,722 1001,,69.2
r6_vr_calf_cut_2,shared,1,2,256,0,pass,59,923 927,,69.4
r6_vr_calf_cut_3,shared,1,3,256,0,pass,59,945 490,,72
r6_vr_thigh_cut_1,shared,1,4,256,0,pass,59,482 958,,71.9
r6_vr_thigh_cut_2,shared,1,5,256,0,pass,59,923 927,,68.3
r6_vr_thigh_cut_3,shared,1,6,227,29,FAIL,72,923 927,,71.8
r6_vr_thigh_cut_3,fresh,2,1,256,0,pass,53,433 708,,71.5
```

## r6_vr_calf_cut_1

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 100 | 0.1 | 0.93365 | 0.653748 | 0 | 99.6884 | -52.1896 | -47.2439 | 0 | 1 |
| t+2 s | 1 | 100 | 0.1 | 0.482328 | 0.105387 | 0 | 100 | -61.0141 | -61.3965 | 0 | 1 |
| t+4 s | 1 | 100 | 0.1 | 0.299833 | 0.0260592 | 0 | 100 | -64.6493 | -61.8829 | 0 | 1 |
| t+6 s | 1 | 100 | 0.1 | 0.259156 | 0.0146521 | 0 | 100 | -64.9641 | -62.0711 | 0 | 1 |
| t+8 s | 1 | 100 | 0.1 | 0.251553 | 0.0130205 | 0 | 100 | -65.1445 | -62.2189 | 0 | 1 |
| t+10 s | 1 | 100 | 0.1 | 0.250225 | 0.01275 | 0 | 100 | -65.212 | -62.2635 | 0 | 1 |
| t+12 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.2433 | -62.2867 | 0 | 1 |
| t+14 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.241 | -62.2975 | 0 | 1 |
| t+16 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.2339 | -62.309 | 0 | 1 |
| t+18 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.225 | -62.3183 | 0 | 1 |
| t+20 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.2189 | -62.3258 | 0 | 1 |
| t+22 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.2155 | -62.3272 | 0 | 1 |
| t+24 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.2148 | -62.3282 | 0 | 1 |
| t+26 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.2136 | -62.3305 | 0 | 1 |
| t+28 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.2135 | -62.3329 | 0 | 1 |
| t+30 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.111 | -62.3644 | 0 | 1 |
| t+32 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.1037 | -62.4195 | 0 | 1 |
| t+34 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.0969 | -62.418 | 0 | 1 |
| t+36 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.1246 | -62.4148 | 0 | 1 |
| t+38 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.0942 | -62.4116 | 0 | 1 |
| t+40 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.1095 | -62.4101 | 0 | 1 |
| t+42 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.0981 | -62.4067 | 0 | 1 |
| t+44 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.1261 | -62.4083 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   70.276] [t52828] Perf: game has 80269 objects, 833 actors, 2 Willies, 12 weapons, 2 AIs, 192 decals, 1626 primitives (191 simulating, 2 of them skeletal); counted in 5.5 ms (once a minute)
[   70.276] [t52828] Perf: 69.2 fps (frame 14.4 ms mean, 35 worst) over 2 s; mod 0.50 ms a frame, tick 0.28 (1 calls), before tick 0.12 (451 calls), after tick 0.04 (451 calls), pose 0.03 (451 calls), fingers 0.01 (451 calls), feet 0.01 (451 calls), finger copy 0.01 (451 calls), body hit 0.00 (81 calls); config reads 494 a frame; log 0 lines a frame, 0.005 ms
[   70.276] [t52828] Perf game thread: 5.85 ms CPU a frame (40% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   24.858] [t52828] Script: hsvr.player_dismember: Dismember Function Initiate(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   24.976] [t52828] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   24.976] [t52828] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 722 1001 11
[   24.976] [t52828] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 724 993 93; his calf_r at 720 992 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 720 992 55 (38 cm from the stump)
[   24.976] [t52828] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   24.977] [t52828] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   24.977] [t52828] Cut watch: Blood_BP_P4_C_2147481639 on his mesh:calf_r at 723 991 40, 54 cm from the stump
[   24.977] [t52828] Cut watch: Blood_BP_P4_C_2147481632 on cut-off copy:calf_r at 723 991 40, 54 cm from the stump
[   24.977] [t52828] Cut watch: RunningBlood_BP_C_2147481633 on his mesh:calf_r at 723 991 40, 54 cm from the stump
[   24.977] [t52828] Cut watch: RunningBlood_BP_C_2147481627 on cut-off copy:calf_r at 723 991 40, 54 cm from the stump
[   24.980] [t52828] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.96, Leg R Tonus 0.96)
[   24.980] [t52828] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[   24.980] [t52828] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   25.028] [t52828] Injury: the game has him Fallen 0.0 s after his legs gave way
[   26.985] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[   28.999] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   30.999] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   33.014] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   35.027] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   37.028] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   39.029] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   41.041] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   43.041] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   45.042] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   47.042] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   49.055] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   51.055] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   53.069] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   55.083] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   57.083] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   59.084] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   61.097] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   63.097] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   65.111] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   67.115] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   69.122] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r6_vr_calf_cut_2

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 100 | 0.1 | 0.958949 | 0.659639 | 0 | 100 | -83.8748 | -36.6539 | 0 | 1 |
| t+2 s | 1 | 100 | 0.1 | 0.503152 | 0.107053 | 0 | 100 | -49.8643 | -54.7992 | 0 | 1 |
| t+4 s | 1 | 100 | 0.1 | 0.305737 | 0.0264378 | 0 | 100 | -58.4597 | -62.3374 | 0 | 1 |
| t+6 s | 1 | 100 | 0.1 | 0.260368 | 0.014724 | 0 | 100 | -58.8363 | -62.9028 | 0 | 1 |
| t+8 s | 1 | 100 | 0.1 | 0.251774 | 0.0130331 | 0 | 100 | -58.9354 | -63.0224 | 0 | 1 |
| t+10 s | 1 | 100 | 0.1 | 0.250262 | 0.01275 | 0 | 100 | -58.9452 | -63.0403 | 0 | 1 |
| t+12 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -58.9022 | -63.0586 | 0 | 1 |
| t+14 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -58.8986 | -63.074 | 0 | 1 |
| t+16 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -58.8851 | -63.0837 | 0 | 1 |
| t+18 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -58.874 | -63.087 | 0 | 1 |
| t+20 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -58.8672 | -63.0727 | 0 | 1 |
| t+22 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -58.8586 | -63.0653 | 0 | 1 |
| t+24 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -58.8496 | -63.0573 | 0 | 1 |
| t+26 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -58.8452 | -63.0511 | 0 | 1 |
| t+28 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -58.845 | -63.0569 | 0 | 1 |
| t+30 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -58.8437 | -63.0675 | 0 | 1 |
| t+32 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -58.839 | -63.076 | 0 | 1 |
| t+34 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -58.8358 | -63.0777 | 0 | 1 |
| t+36 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -67.0555 | -57.6367 | 0 | 1 |
| t+38 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -64.9141 | -63.4897 | 0 | 1 |
| t+40 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -40.3409 | -68.1826 | 0 | 1 |
| t+42 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -65.9522 | -44.2067 | 0 | 1 |
| t+44 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.2635 | -63.3903 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[  128.418] [t52828] Perf find all (ms a frame, calls a frame): 0.072 ms, 0.32 calls in all: Willie_BP_C 0.020 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.018 (0.06), AI_BP_C 0.015 (0.06), UI_WIN_C 0.006 (0.03), UI_NextFIght_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.002 (0.01)
[  128.418] [t52828] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.42 ms a frame, tick 0.22 (1 calls), before tick 0.11 (453 calls), after tick 0.04 (453 calls), pose 0.03 (453 calls), fingers 0.01 (453 calls), feet 0.01 (453 calls), finger copy 0.01 (453 calls), body hit 0.00 (83 calls); config reads 497 a frame; log 0 lines a frame, 0.004 ms
[  128.418] [t52828] Perf game thread: 7.16 ms CPU a frame (52% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   83.888] [t52828] Script: hsvr.player_dismember: Dismember Function Initiate(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   84.006] [t52828] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   84.006] [t52828] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 923 927 11
[   84.006] [t52828] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 931 932 93; his calf_r at 932 928 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 932 928 55 (38 cm from the stump)
[   84.006] [t52828] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   84.006] [t52828] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   84.007] [t52828] Cut watch: Blood_BP_P4_C_2147480638 on his mesh:calf_r at 933 931 40, 54 cm from the stump
[   84.007] [t52828] Cut watch: Blood_BP_P4_C_2147480631 on cut-off copy:calf_r at 933 931 40, 54 cm from the stump
[   84.007] [t52828] Cut watch: RunningBlood_BP_C_2147480632 on his mesh:calf_r at 933 931 40, 54 cm from the stump
[   84.007] [t52828] Cut watch: RunningBlood_BP_C_2147480626 on cut-off copy:calf_r at 933 931 40, 54 cm from the stump
[   84.011] [t52828] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
[   84.011] [t52828] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[   84.011] [t52828] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   84.228] [t52828] Injury: the game has him Fallen 0.2 s after his legs gave way
[   86.017] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.81; DOWN (legs gave way: the game's body until it has him up)
[   88.017] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.79; DOWN (legs gave way: the game's body until it has him up)
[   90.018] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   92.031] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   94.045] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   96.059] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   98.064] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  100.066] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  102.067] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  104.070] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  106.081] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  108.094] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  110.096] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  112.097] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  114.110] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  116.110] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  118.114] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  120.115] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  122.115] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  124.130] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  126.144] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  128.144] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r6_vr_calf_cut_3

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 100 | 0.1 | 0.907004 | 0.646098 | 0 | 100 | -32.3826 | -48.4623 | 0 | 1 |
| t+2 s | 1 | 100 | 0.1 | 0.402958 | 0.100491 | 0 | 100 | -53.9815 | -50.6228 | 0 | 1 |
| t+4 s | 1 | 100 | 0.1 | 0.282549 | 0.0250434 | 0 | 100 | -60.8035 | -50.7493 | 0 | 1 |
| t+6 s | 1 | 100 | 0.1 | 0.256023 | 0.0144732 | 0 | 100 | -60.2791 | -50.8847 | 0 | 1 |
| t+8 s | 1 | 100 | 0.1 | 0.25103 | 0.0129911 | 0 | 100 | -59.7018 | -51.4657 | 0 | 1 |
| t+10 s | 1 | 100 | 0.1 | 0.25015 | 0.01275 | 0 | 100 | -61.4154 | -51.5962 | 0 | 1 |
| t+12 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -61.4674 | -51.8466 | 0 | 1 |
| t+14 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -61.4349 | -51.9248 | 0 | 1 |
| t+16 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -62.6664 | -52.1611 | 0 | 1 |
| t+18 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -62.3703 | -52.4838 | 0 | 1 |
| t+20 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -62.3425 | -52.7281 | 0 | 1 |
| t+22 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -62.3193 | -52.7854 | 0 | 1 |
| t+24 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -62.3358 | -52.9149 | 0 | 1 |
| t+26 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -62.3283 | -52.9962 | 0 | 1 |
| t+28 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -62.3287 | -53.0681 | 0 | 1 |
| t+30 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -62.3155 | -53.1293 | 0 | 1 |
| t+32 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -62.3239 | -53.1723 | 0 | 1 |
| t+34 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -48.4361 | -50.0844 | 0 | 1 |
| t+36 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -62.6915 | -50.7003 | 0 | 1 |
| t+38 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -62.4249 | -51.194 | 0 | 1 |
| t+40 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -62.4084 | -51.1933 | 0 | 1 |
| t+42 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -62.429 | -51.1917 | 0 | 1 |
| t+44 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -62.446 | -51.1907 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[  187.278] [t52828] Perf find all (ms a frame, calls a frame): 0.063 ms, 0.31 calls in all: Willie_BP_C 0.020 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.013 (0.05), AI_BP_C 0.008 (0.05), UI_WIN_C 0.007 (0.03), UI_DeathDoor_C 0.004 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.002 (0.01)
[  187.278] [t52828] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.42 ms a frame, tick 0.21 (1 calls), before tick 0.11 (557 calls), after tick 0.04 (557 calls), pose 0.03 (557 calls), fingers 0.01 (557 calls), feet 0.01 (557 calls), finger copy 0.01 (557 calls), body hit 0.00 (183 calls); config reads 601 a frame; log 0 lines a frame, 0.003 ms
[  187.278] [t52828] Perf game thread: 5.10 ms CPU a frame (37% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[  143.039] [t52828] Script: hsvr.player_dismember: Dismember Function Initiate(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  143.155] [t52828] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  143.155] [t52828] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 945 490 11
[  143.155] [t52828] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 938 485 93; his calf_r at 936 489 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 936 489 55 (38 cm from the stump)
[  143.155] [t52828] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[  143.155] [t52828] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[  143.156] [t52828] Cut watch: Blood_BP_P4_C_2147479574 on his mesh:calf_r at 935 486 40, 54 cm from the stump
[  143.156] [t52828] Cut watch: Blood_BP_P4_C_2147479567 on cut-off copy:calf_r at 935 486 40, 54 cm from the stump
[  143.156] [t52828] Cut watch: RunningBlood_BP_C_2147479568 on his mesh:calf_r at 935 486 40, 54 cm from the stump
[  143.156] [t52828] Cut watch: RunningBlood_BP_C_2147479562 on cut-off copy:calf_r at 935 486 40, 54 cm from the stump
[  143.160] [t52828] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
[  143.160] [t52828] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[  143.160] [t52828] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[  143.237] [t52828] Injury: the game has him Fallen 0.1 s after his legs gave way
[  145.169] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[  147.182] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[  149.183] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  151.184] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  153.199] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  155.212] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  157.226] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  159.240] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  161.240] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  163.240] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  165.241] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  167.255] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  169.268] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  171.283] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  173.297] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  175.310] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  177.310] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  179.324] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  181.324] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  183.338] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  185.338] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  187.352] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r6_vr_thigh_cut_1

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 0.1 | 100 | 0.672823 | 0.945542 | 0 | 100 | 23.8704 | -30.9933 | 0 | 1 |
| t+2 s | 1 | 0.1 | 100 | 0.10729 | 0.470713 | 0 | 100 | 19.2929 | -31.5354 | 0 | 1 |
| t+4 s | 1 | 0.1 | 100 | 0.02596 | 0.290865 | 0 | 100 | 19.5087 | -31.4398 | 0 | 1 |
| t+6 s | 1 | 0.1 | 100 | 0.0143047 | 0.251308 | 0 | 100 | 19.5665 | -31.4152 | 0 | 1 |
| t+8 s | 1 | 0.1 | 100 | 0.0121116 | 0.243946 | 0 | 100 | 19.4844 | -31.4315 | 0 | 1 |
| t+10 s | 1 | 0.1 | 100 | 0.012103 | 0.243131 | 0 | 100 | 19.5135 | -31.4368 | 0 | 1 |
| t+12 s | 1 | 0.1 | 100 | 0.012103 | 0.24313 | 0 | 100 | 19.4932 | -31.4296 | 0 | 1 |
| t+14 s | 1 | 0.1 | 100 | 0.012103 | 0.243131 | 0 | 100 | 19.5729 | -31.4416 | 0 | 1 |
| t+16 s | 1 | 0.1 | 100 | 0.0121029 | 0.243131 | 0 | 100 | 19.4967 | -31.4361 | 0 | 1 |
| t+18 s | 1 | 0.1 | 100 | 0.012103 | 0.243129 | 0 | 100 | 19.5964 | -31.4514 | 0 | 1 |
| t+20 s | 1 | 0.1 | 100 | 0.012103 | 0.243131 | 0 | 100 | 19.4601 | -31.4511 | 0 | 1 |
| t+22 s | 1 | 0.1 | 100 | 0.012103 | 0.243131 | 0 | 100 | 19.5229 | -31.4564 | 0 | 1 |
| t+24 s | 1 | 0.1 | 100 | 0.012103 | 0.243131 | 0 | 100 | 19.4917 | -31.4578 | 0 | 1 |
| t+26 s | 1 | 0.1 | 100 | 0.012103 | 0.243131 | 0 | 100 | 19.5592 | -31.4656 | 0 | 1 |
| t+28 s | 1 | 0.1 | 100 | 0.012103 | 0.243131 | 0 | 100 | 19.6171 | -31.4381 | 0 | 1 |
| t+30 s | 1 | 0.1 | 100 | 0.012103 | 0.243131 | 0 | 100 | 19.5508 | -31.4572 | 0 | 1 |
| t+32 s | 1 | 0.1 | 100 | 0.0121029 | 0.243131 | 0 | 100 | 19.6517 | -31.4477 | 0 | 1 |
| t+34 s | 1 | 0.1 | 100 | 0.012103 | 0.243131 | 0 | 100 | 19.6427 | -31.4415 | 0 | 1 |
| t+36 s | 1 | 0.1 | 100 | 0.012103 | 0.243131 | 0 | 100 | 18.4334 | -31.4339 | 0 | 1 |
| t+38 s | 1 | 0.1 | 100 | 0.012103 | 0.243131 | 0 | 100 | 18.5775 | -31.4291 | 0 | 1 |
| t+40 s | 1 | 0.1 | 100 | 0.012103 | 0.243131 | 0 | 100 | 18.5065 | -31.4518 | 0 | 1 |
| t+42 s | 1 | 0.1 | 100 | 0.012103 | 0.243131 | 0 | 100 | 18.5661 | -31.4434 | 0 | 1 |
| t+44 s | 1 | 0.1 | 100 | 0.012103 | 0.243131 | 0 | 100 | 18.5007 | -31.4455 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[  247.322] [t52828] Perf find all (ms a frame, calls a frame): 0.065 ms, 0.32 calls in all: Willie_BP_C 0.018 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.015 (0.06), AI_BP_C 0.011 (0.06), UI_WIN_C 0.006 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.002 (0.01)
[  247.322] [t52828] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.39 ms a frame, tick 0.20 (1 calls), before tick 0.10 (485 calls), after tick 0.04 (485 calls), pose 0.02 (485 calls), fingers 0.01 (485 calls), feet 0.01 (485 calls), finger copy 0.01 (485 calls), body hit 0.00 (106 calls); config reads 529 a frame; log 0 lines a frame, 0.005 ms
[  247.322] [t52828] Perf game thread: 7.05 ms CPU a frame (51% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[  202.152] [t52828] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  202.271] [t52828] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  202.271] [t52828] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 482 958 11
[  202.271] [t52828] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 482 958 95; his thigh_l at 477 950 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 477 950 93 (9 cm from the stump)
[  202.271] [t52828] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[  202.271] [t52828] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[  202.271] [t52828] Cut watch: Blood_BP_P4_C_2147478604 on his mesh:thigh_l at 483 945 70, 28 cm from the stump
[  202.271] [t52828] Cut watch: Blood_BP_P4_C_2147478597 on cut-off copy:thigh_l at 483 945 70, 28 cm from the stump
[  202.271] [t52828] Cut watch: RunningBlood_BP_C_2147478598 on his mesh:thigh_l at 483 945 70, 28 cm from the stump
[  202.271] [t52828] Cut watch: RunningBlood_BP_C_2147478592 on cut-off copy:thigh_l at 483 945 70, 28 cm from the stump
[  202.275] [t52828] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.99, Leg R Tonus 0.99)
[  202.275] [t52828] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[  202.275] [t52828] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[  202.338] [t52828] Injury: the game has him Fallen 0.1 s after his legs gave way
[  204.285] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[  206.297] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[  208.298] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  210.298] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  212.299] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  214.312] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  216.313] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  218.326] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  220.326] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  222.327] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  224.327] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  226.340] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  228.341] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  230.354] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  232.355] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  234.370] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  236.383] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  238.397] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  240.410] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  242.424] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  244.438] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  246.438] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r6_vr_thigh_cut_2

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 0.1 | 100 | 0.663303 | 0.933692 | 0 | 100 | -55.5684 | -78.7399 | 0 | 1 |
| t+2 s | 1 | 0.1 | 100 | 0.105471 | 0.474549 | 0 | 100 | -52.9063 | -78.7707 | 0 | 1 |
| t+4 s | 1 | 0.1 | 100 | 0.0260067 | 0.297674 | 0 | 100 | -52.5208 | -78.7242 | 0 | 1 |
| t+6 s | 1 | 0.1 | 100 | 0.0146416 | 0.258735 | 0 | 100 | -52.4304 | -78.7246 | 0 | 1 |
| t+8 s | 1 | 0.1 | 100 | 0.0130188 | 0.251482 | 0 | 100 | -52.4356 | -78.724 | 0 | 1 |
| t+10 s | 1 | 0.1 | 100 | 0.01275 | 0.250213 | 0 | 100 | -52.4042 | -78.7198 | 0 | 1 |
| t+12 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -52.3545 | -78.7232 | 0 | 1 |
| t+14 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -52.3444 | -78.7225 | 0 | 1 |
| t+16 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -52.3101 | -78.7232 | 0 | 1 |
| t+18 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -52.375 | -78.7233 | 0 | 1 |
| t+20 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -52.3661 | -78.7232 | 0 | 1 |
| t+22 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -52.3338 | -78.7231 | 0 | 1 |
| t+24 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -52.2858 | -78.7232 | 0 | 1 |
| t+26 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -52.2818 | -78.7233 | 0 | 1 |
| t+28 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -52.2522 | -78.7233 | 0 | 1 |
| t+30 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -52.2402 | -78.7233 | 0 | 1 |
| t+32 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -52.1763 | -78.7232 | 0 | 1 |
| t+34 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -52.1256 | -78.7233 | 0 | 1 |
| t+36 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -52.3465 | -78.7223 | 0 | 1 |
| t+38 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -51.4795 | -78.7159 | 0 | 1 |
| t+40 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -51.483 | -78.7164 | 0 | 1 |
| t+42 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -51.4961 | -78.7155 | 0 | 1 |
| t+44 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -51.5009 | -78.7161 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[  305.430] [t52828] Perf find all (ms a frame, calls a frame): 0.071 ms, 0.31 calls in all: Willie_BP_C 0.018 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.016 (0.06), AI_BP_C 0.015 (0.06), UI_WIN_C 0.006 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.004 (0.01), UI_DeathDoor_C 0.004 (0.03)
[  305.430] [t52828] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.39 ms a frame, tick 0.21 (1 calls), before tick 0.09 (460 calls), after tick 0.03 (460 calls), pose 0.02 (460 calls), fingers 0.01 (460 calls), feet 0.01 (460 calls), finger copy 0.01 (460 calls), body hit 0.00 (88 calls); config reads 504 a frame; log 0 lines a frame, 0.003 ms
[  305.430] [t52828] Perf game thread: 7.05 ms CPU a frame (51% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[  261.197] [t52828] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  261.314] [t52828] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  261.314] [t52828] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 923 927 11
[  261.314] [t52828] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 923 927 95; his thigh_l at 916 922 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 916 922 93 (9 cm from the stump)
[  261.314] [t52828] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[  261.315] [t52828] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[  261.315] [t52828] Cut watch: Blood_BP_P4_C_2147477634 on his mesh:thigh_l at 919 915 70, 28 cm from the stump
[  261.315] [t52828] Cut watch: Blood_BP_P4_C_2147477628 on cut-off copy:thigh_l at 919 915 70, 28 cm from the stump
[  261.315] [t52828] Cut watch: RunningBlood_BP_C_2147477629 on his mesh:thigh_l at 919 915 70, 28 cm from the stump
[  261.315] [t52828] Cut watch: RunningBlood_BP_C_2147477623 on cut-off copy:thigh_l at 919 915 70, 28 cm from the stump
[  261.319] [t52828] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.97, Leg R Tonus 0.97)
[  261.319] [t52828] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[  261.319] [t52828] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[  261.354] [t52828] Injury: the game has him Fallen 0.0 s after his legs gave way
[  263.331] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[  265.345] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[  267.348] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[  269.360] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  271.361] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  273.364] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  275.377] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  277.378] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  279.391] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  281.391] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  283.392] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  285.405] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  287.405] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  289.419] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  291.434] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  293.448] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  295.448] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  297.448] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  299.462] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  301.475] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  303.475] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  305.476] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r6_vr_thigh_cut_3

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 0.1 | 100 | 0.671428 | 0.914249 | 0 | 100 | -68.4668 | -44.7721 | 0 | 1 |
| t+2 s | 1 | 0.1 | 100 | 0.108917 | 0.499697 | 0 | 100 | -30.6585 | -71.1195 | 0 | 1 |
| t+4 s | 0 | 0.1 | 100 | 0.0337844 | 0.444722 | 0 | 98.2413 | -6927.11 | -6948.25 | 0 | 1 |
| t+6 s | 0 | 0.1 | 100 | 0.0264469 | 0.489711 | 0 | 61.7506 | -17015.6 | -17064.5 | 0 | 1 |
| t+8 s | 0 | 0.1 | 100 | 0.0256108 | 0.498326 | 0 | 0 | -28602.6 | -28692.8 | 0 | 1 |
| t+10 s | 0 | 0.1 | 100 | 0.0254982 | 0.499724 | 0 | 0 | -42458.4 | -42563.7 | 0 | 1 |
| t+12 s | 0 | 0.1 | 100 | 0.0254993 | 0.499987 | 0 | 0 | -58644.4 | -58765.7 | 0 | 1 |
| t+14 s | 0 | 0.1 | 100 | 0.025499 | 0.499981 | 0 | 0 | -77090 | -77234 | 0 | 1 |
| t+16 s | 0 | 0.1 | 100 | 0.0254991 | 0.499984 | 0 | 0 | -97687.5 | -97836.1 | 0 | 1 |
| t+18 s | 0 | 0.1 | 100 | 0.0254998 | 0.499996 | 0 | 0 | -120499 | -120684 | 0 | 1 |
| t+20 s | 0 | 0.1 | 100 | 0.0254968 | 0.49996 | 0 | 0.712219 | -146568 | -146803 | 0 | 1 |
| t+22 s | 0 | 0.1 | 100 | 0.0254997 | 0.499995 | 0 | 0 | -176487 | -176623 | 0 | 1 |
| t+24 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 0 | -206305 | -206526 | 0 | 1 |
| t+26 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 0 | -234316 | -234459 | 0 | 1 |
| t+28 s | 0 | 0.1 | 100 | 0.0254997 | 0.499977 | 0 | 0 | -263421 | -263685 | 0 | 1 |
| t+30 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 0 | -294071 | -294292 | 0 | 1 |
| t+32 s | 0 | 0.1 | 100 | 0.0254996 | 0.499992 | 0 | 0 | -325881 | -326107 | 0 | 1 |
| t+34 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 0 | -358537 | -358768 | 0 | 1 |
| t+36 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 0 | -392156 | -392394 | 0 | 1 |
| t+38 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 0 | -426372 | -426610 | 0 | 1 |
| t+40 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 0 | -461082 | -461323 | 0 | 1 |
| t+42 s | 0 | 0.1 | 100 | 0.0254999 | 0.499998 | 0 | 0 | -496251 | -496495 | 0 | 1 |
| t+44 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 0 | -531710 | -531958 | 0 | 1 |

FAILED expects: 29
```
[  338.795] [t52828] EXPECT FAIL: head_z >= -100000 (is -120499) - record t+18 s: head_z
[  338.809] [t52828] EXPECT FAIL: pelvis_z >= -100000 (is -120684) - record t+18 s: pelvis_z
[  340.795] [t52828] EXPECT FAIL: head_z >= -100000 (is -146568) - record t+20 s: head_z
[  340.809] [t52828] EXPECT FAIL: pelvis_z >= -100000 (is -146803) - record t+20 s: pelvis_z
[  342.795] [t52828] EXPECT FAIL: head_z >= -100000 (is -176487) - record t+22 s: head_z
[  342.809] [t52828] EXPECT FAIL: pelvis_z >= -100000 (is -176623) - record t+22 s: pelvis_z
[  344.795] [t52828] EXPECT FAIL: head_z >= -100000 (is -206305) - record t+24 s: head_z
[  344.809] [t52828] EXPECT FAIL: pelvis_z >= -100000 (is -206526) - record t+24 s: pelvis_z
[  346.795] [t52828] EXPECT FAIL: head_z >= -100000 (is -234316) - record t+26 s: head_z
[  346.809] [t52828] EXPECT FAIL: pelvis_z >= -100000 (is -234459) - record t+26 s: pelvis_z
[  348.795] [t52828] EXPECT FAIL: head_z >= -100000 (is -263421) - record t+28 s: head_z
[  348.809] [t52828] EXPECT FAIL: pelvis_z >= -100000 (is -263685) - record t+28 s: pelvis_z
[  350.795] [t52828] EXPECT FAIL: head_z >= -100000 (is -294071) - record t+30 s: head_z
[  350.809] [t52828] EXPECT FAIL: pelvis_z >= -100000 (is -294292) - record t+30 s: pelvis_z
[  352.795] [t52828] EXPECT FAIL: head_z >= -100000 (is -325881) - record t+32 s: head_z
[  352.809] [t52828] EXPECT FAIL: pelvis_z >= -100000 (is -326107) - record t+32 s: pelvis_z
[  354.795] [t52828] EXPECT FAIL: head_z >= -100000 (is -358537) - record t+34 s: head_z
[  354.809] [t52828] EXPECT FAIL: pelvis_z >= -100000 (is -358768) - record t+34 s: pelvis_z
[  356.795] [t52828] EXPECT FAIL: head_z >= -100000 (is -392156) - record t+36 s: head_z
[  356.809] [t52828] EXPECT FAIL: pelvis_z >= -100000 (is -392394) - record t+36 s: pelvis_z
[  358.795] [t52828] EXPECT FAIL: head_z >= -100000 (is -426372) - record t+38 s: head_z
[  358.809] [t52828] EXPECT FAIL: pelvis_z >= -100000 (is -426610) - record t+38 s: pelvis_z
[  360.795] [t52828] EXPECT FAIL: head_z >= -100000 (is -461082) - record t+40 s: head_z
[  360.809] [t52828] EXPECT FAIL: pelvis_z >= -100000 (is -461323) - record t+40 s: pelvis_z
[  362.796] [t52828] EXPECT FAIL: head_z >= -100000 (is -496251) - record t+42 s: head_z
[  362.809] [t52828] EXPECT FAIL: pelvis_z >= -100000 (is -496495) - record t+42 s: pelvis_z
[  364.532] [t52828] EXPECT FAIL: var:Fallen = 1 (is 0) - still down at t+44 like flat
[  364.796] [t52828] EXPECT FAIL: head_z >= -100000 (is -531710) - record t+44 s: head_z
[  364.809] [t52828] EXPECT FAIL: pelvis_z >= -100000 (is -531958) - record t+44 s: pelvis_z
```

fps (results.csv min_fps above); last Perf lines:
```
[  365.462] [t52828] Perf find all (ms a frame, calls a frame): 0.054 ms, 0.31 calls in all: Willie_BP_C 0.015 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.012 (0.06), AI_BP_C 0.007 (0.05), UI_WIN_C 0.006 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.003 (0.01)
[  365.462] [t52828] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.31 ms a frame, tick 0.18 (1 calls), before tick 0.07 (308 calls), after tick 0.03 (308 calls), pose 0.02 (308 calls), fingers 0.01 (308 calls), feet 0.01 (308 calls), finger copy 0.01 (308 calls), body hit 0.00 (60 calls), weapon hit 0.00 (9 calls), weapon hit post 0.01 (9 calls); config reads 355 a frame; log 1 lines a frame, 0.007 ms
[  365.462] [t52828] Perf game thread: 4.99 ms CPU a frame (36% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[  320.220] [t52828] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  320.338] [t52828] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  320.338] [t52828] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 923 927 11
[  320.338] [t52828] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 923 927 95; his thigh_l at 926 936 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 926 936 93 (9 cm from the stump)
[  320.338] [t52828] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[  320.338] [t52828] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[  320.338] [t52828] Cut watch: Blood_BP_P4_C_2147476663 on his mesh:thigh_l at 920 940 70, 28 cm from the stump
[  320.338] [t52828] Cut watch: Blood_BP_P4_C_2147476656 on cut-off copy:thigh_l at 920 940 70, 28 cm from the stump
[  320.338] [t52828] Cut watch: RunningBlood_BP_C_2147476657 on his mesh:thigh_l at 920 940 70, 28 cm from the stump
[  320.338] [t52828] Cut watch: RunningBlood_BP_C_2147476651 on cut-off copy:thigh_l at 920 940 70, 28 cm from the stump
[  320.342] [t52828] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.99, Leg R Tonus 0.99)
[  320.342] [t52828] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[  320.342] [t52828] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[  320.364] [t52828] Injury: the game has him Fallen 0.0 s after his legs gave way
[  322.348] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[  324.362] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.81; DOWN (legs gave way: the game's body until it has him up)
[  326.366] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  328.381] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  330.382] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  332.382] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  334.382] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  336.383] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  338.383] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  340.396] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  342.397] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  344.397] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  346.410] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  348.410] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  350.410] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  352.424] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  354.425] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  356.438] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  358.438] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  360.452] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  362.452] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  364.466] [t52828] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
```

## r6_vr_thigh_cut_3-fresh

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 0.1 | 100 | 0.651981 | 0.935962 | 0 | 100 | -2.42089 | -30.2584 | 0 | 1 |
| t+2 s | 1 | 0.1 | 100 | 0.104823 | 0.472082 | 0 | 100 | 19.5957 | -29.5515 | 0 | 1 |
| t+4 s | 1 | 0.1 | 100 | 0.0259842 | 0.297951 | 0 | 100 | 19.4353 | -29.5738 | 0 | 1 |
| t+6 s | 1 | 0.1 | 100 | 0.0146425 | 0.258843 | 0 | 100 | 19.6019 | -29.6166 | 0 | 1 |
| t+8 s | 1 | 0.1 | 100 | 0.0130194 | 0.251506 | 0 | 100 | 20.308 | -29.5269 | 0 | 1 |
| t+10 s | 1 | 0.1 | 100 | 0.01275 | 0.250218 | 0 | 100 | 19.5327 | -29.6874 | 0 | 1 |
| t+12 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 20.1277 | -29.636 | 0 | 1 |
| t+14 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 19.7551 | -29.6771 | 0 | 1 |
| t+16 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 20.108 | -29.6624 | 0 | 1 |
| t+18 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 19.5494 | -29.6254 | 0 | 1 |
| t+20 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 19.5675 | -29.6856 | 0 | 1 |
| t+22 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 19.5715 | -29.6389 | 0 | 1 |
| t+24 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 19.9063 | -29.5702 | 0 | 1 |
| t+26 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 19.723 | -29.5361 | 0 | 1 |
| t+28 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 19.9155 | -29.6551 | 0 | 1 |
| t+30 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 20.5864 | -29.5396 | 0 | 1 |
| t+32 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 19.9636 | -29.6172 | 0 | 1 |
| t+34 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 19.9376 | -29.6155 | 0 | 1 |
| t+36 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 19.9253 | -29.6153 | 0 | 1 |
| t+38 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 19.9253 | -29.6153 | 0 | 1 |
| t+40 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 19.9253 | -29.6153 | 0 | 1 |
| t+42 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 19.9253 | -29.6153 | 0 | 1 |
| t+44 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 19.9253 | -29.6153 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   67.653] [t18896] Perf find all (ms a frame, calls a frame): 0.049 ms, 0.26 calls in all: UI_Dialog_Widget_Fencer_FreeMode_C 0.011 (0.06), AI_BP_C 0.010 (0.06), Willie_BP_C 0.010 (0.06), UserWidget 0.006 (0.03), UI_WIN_C 0.005 (0.03), UI_NextFIght_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.002 (0.01)
[   67.653] [t18896] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.21 ms a frame, tick 0.18 (1 calls), before tick 0.01 (72 calls), after tick 0.00 (72 calls), pose 0.00 (72 calls), fingers 0.00 (72 calls), feet 0.00 (72 calls), finger copy 0.00 (72 calls); config reads 93 a frame; log 0 lines a frame, 0.002 ms
[   67.653] [t18896] Perf game thread: 2.17 ms CPU a frame (16% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   23.134] [t18896] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   23.251] [t18896] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   23.251] [t18896] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 433 708 11
[   23.251] [t18896] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 433 708 95; his thigh_l at 425 705 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 425 705 93 (9 cm from the stump)
[   23.251] [t18896] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   23.251] [t18896] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   23.251] [t18896] Cut watch: Blood_BP_P4_C_2147481707 on his mesh:thigh_l at 425 698 70, 28 cm from the stump
[   23.251] [t18896] Cut watch: Blood_BP_P4_C_2147481700 on cut-off copy:thigh_l at 425 698 70, 28 cm from the stump
[   23.251] [t18896] Cut watch: RunningBlood_BP_C_2147481702 on his mesh:thigh_l at 425 698 70, 28 cm from the stump
[   23.251] [t18896] Cut watch: RunningBlood_BP_C_2147481701 on his mesh:thigh_l at 422 700 69, 29 cm from the stump
[   23.251] [t18896] Cut watch: RunningBlood_BP_C_2147481695 on cut-off copy:thigh_l at 425 698 70, 28 cm from the stump
[   23.255] [t18896] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.97, Leg R Tonus 0.97)
[   23.255] [t18896] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[   23.255] [t18896] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   23.319] [t18896] Injury: the game has him Fallen 0.1 s after his legs gave way
[   25.261] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[   27.261] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   29.275] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   31.289] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   33.303] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   35.317] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   37.317] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   39.331] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   41.331] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   43.345] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   45.345] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   47.359] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   49.362] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   50.695] [t18896] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   52.695] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   54.698] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   56.712] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   58.876] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   60.889] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   62.889] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   64.889] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   66.890] [t18896] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
```

## Extra list (list-r7-extra.txt: r3_vr_legs_broken, r3_vr_legs_low2, r3_vr_leg_low1), suite-fyu1tc-r7x-2026-12-12T045416Z

## results.csv
```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
r3_vr_legs_broken,shared,1,1,253,0,SLOW,53,945 490,,64.4
r3_vr_legs_low2,shared,2,1,264,0,SLOW,53,460 477,,50.3
r3_vr_leg_low1,shared,3,1,259,0,SLOW,53,460 477,,63.4
```

## r3_vr_legs_broken

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 0.190733 | 0.182158 | 0.569528 | 0.553817 | 0 | 100.005 | 35.7164 | -10.3506 | 0 | 1 |
| t+2 s | 0 | 41.5548 | 41.6946 | 0.388979 | 0.389576 | 0 | 100 | 31.3811 | -15.9729 | 0 | 1 |
| t+4 s | 0 | 64.5689 | 64.7477 | 0.455363 | 0.456461 | 0 | 100 | -8.51383 | -58.727 | 0 | 1 |
| t+6 s | 0 | 92.1414 | 92.3441 | 0.542808 | 0.54413 | 0 | 100 | -8.62182 | -58.8325 | 0 | 1 |
| t+8 s | 0 | 100 | 100 | 0.557508 | 0.556554 | 0 | 100 | -9.13742 | -59.2849 | 0 | 1 |
| t+10 s | 0 | 100 | 100 | 0.456175 | 0.454595 | 0 | 100 | -9.35392 | -59.4773 | 0 | 1 |
| t+12 s | 0 | 100 | 100 | 0.196898 | 0.191467 | 0 | 100 | -24.1544 | -60.8145 | 0 | 1 |
| t+14 s | 1 | 100 | 100 | 0.275741 | 0.276813 | 0 | 100 | -46.2032 | -69.9131 | 0 | 1 |
| t+16 s | 1 | 100 | 100 | 0.274583 | 0.274217 | 0 | 100 | -48.057 | -69.9236 | 0 | 1 |
| t+18 s | 1 | 100 | 100 | 0.25642 | 0.256286 | 0 | 100 | -48.8279 | -69.9239 | 0 | 1 |
| t+20 s | 1 | 100 | 100 | 0.251267 | 0.251253 | 0 | 100 | -51.6712 | -69.935 | 0 | 1 |
| t+22 s | 1 | 100 | 100 | 0.250209 | 0.250206 | 0 | 100 | -54.275 | -69.944 | 0 | 1 |
| t+24 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -57.2133 | -69.9515 | 0 | 1 |
| t+26 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -60.1198 | -69.9581 | 0 | 1 |
| t+28 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -60.8229 | -69.9595 | 0 | 1 |
| t+30 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -61.1185 | -69.9604 | 0 | 1 |
| t+32 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -64.7294 | -69.9572 | 0 | 1 |
| t+34 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -64.5682 | -69.9566 | 0 | 1 |
| t+36 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -64.2917 | -69.9556 | 0 | 1 |
| t+38 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -63.7995 | -69.9538 | 0 | 1 |
| t+40 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -63.0439 | -69.9513 | 0 | 1 |
| t+42 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -62.1645 | -69.9481 | 0 | 1 |
| t+44 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -61.1024 | -69.9447 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   67.894] [t38568] Perf find all (ms a frame, calls a frame): 0.062 ms, 0.31 calls in all: Willie_BP_C 0.018 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.013 (0.06), AI_BP_C 0.008 (0.05), UI_WIN_C 0.007 (0.03), UI_NextFIght_C 0.005 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.003 (0.01)
[   67.894] [t38568] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.35 ms a frame, tick 0.19 (1 calls), before tick 0.08 (416 calls), after tick 0.03 (416 calls), pose 0.02 (416 calls), fingers 0.01 (416 calls), feet 0.01 (416 calls), finger copy 0.01 (416 calls), body hit 0.00 (72 calls); config reads 459 a frame; log 0 lines a frame, 0.003 ms
[   67.894] [t38568] Perf game thread: 4.23 ms CPU a frame (30% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   24.354] [t38568] Script: hsvr.player_event Break Leg L called
[   24.354] [t38568] Script: hsvr.player_event Break Leg R called
[   24.358] [t38568] Injury: legs give way (both legs broken/dislocated ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.96, Leg R Tonus 0.96)
[   24.358] [t38568] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 1, broken 1, dislocated 0), right leg OUT (health 1, broken 1, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   24.358] [t38568] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   25.052] [t38568] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 25, broken 0, dislocated 0), right leg ok (health 25, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   27.066] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 44, broken 0, dislocated 0), right leg ok (health 44, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   29.080] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 67, broken 0, dislocated 0), right leg ok (health 67, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   31.080] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 95, broken 0, dislocated 0), right leg ok (health 95, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   33.093] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   35.093] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   37.094] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   37.177] [t38568] Injury: the game has him Fallen 12.8 s after his legs gave way
[   39.108] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   41.121] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   43.157] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   45.161] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   47.162] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   49.176] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   51.176] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   53.189] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   55.192] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   57.202] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   59.208] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   61.216] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   63.230] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   65.231] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   67.231] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   69.233] [t38568] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
```

## r3_vr_legs_low2

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 4.93448 | 4.0903 | 0.60544 | 0.670633 | 0 | 100 | 75.0512 | 16.3966 | 1 | 0 |
| t+2 s | 0 | 19.614 | 18.7822 | 0.246704 | 0.247234 | 0 | 100 | 75.0514 | 16.3966 | 1 | 0 |
| t+4 s | 0 | 33.8565 | 33.009 | 0.322177 | 0.315232 | 0 | 100 | 75.05 | 16.3966 | 1 | 0 |
| t+6 s | 0 | 46.4126 | 45.5659 | 0.447805 | 0.439319 | 0 | 100 | 75.0508 | 16.3966 | 1 | 0 |
| t+8 s | 0 | 60.7325 | 59.8899 | 0.575481 | 0.567061 | 0 | 100 | 75.0501 | 16.3966 | 1 | 0 |
| t+10 s | 0 | 76.3015 | 75.5869 | 0.71371 | 0.705428 | 0 | 100 | 75.0499 | 16.3966 | 1 | 0 |
| t+12 s | 0 | 90.3534 | 89.5177 | 0.849142 | 0.841279 | 0 | 100 | 75.0506 | 16.3966 | 1 | 0 |
| t+14 s | 0 | 100 | 100 | 0.934416 | 0.932219 | 0 | 100 | 75.0496 | 16.3966 | 1 | 0 |
| t+16 s | 0 | 100 | 100 | 0.943278 | 0.943065 | 0 | 100 | 75.0512 | 16.3966 | 1 | 0 |
| t+18 s | 0 | 100 | 100 | 0.939355 | 0.939326 | 0 | 100 | 75.0512 | 16.3966 | 1 | 0 |
| t+20 s | 0 | 100 | 100 | 0.936127 | 0.936097 | 0 | 100 | 75.0522 | 16.3966 | 1 | 0 |
| t+22 s | 0 | 100 | 100 | 0.983864 | 0.984033 | 0 | 100 | 75.0496 | 16.3966 | 1 | 0 |
| t+24 s | 0 | 100 | 100 | 0.98519 | 0.985118 | 0 | 100 | 75.0517 | 16.3966 | 1 | 0 |
| t+26 s | 0 | 100 | 100 | 0.975585 | 0.975509 | 0 | 100 | 75.0508 | 16.3966 | 1 | 0 |
| t+28 s | 0 | 100 | 100 | 0.96623 | 0.966167 | 0 | 100 | 75.052 | 16.3966 | 1 | 0 |
| t+30 s | 0 | 100 | 100 | 0.984347 | 0.984582 | 0 | 100 | 75.0509 | 16.3966 | 1 | 0 |
| t+32 s | 0 | 100 | 100 | 0.988995 | 0.988929 | 0 | 100 | 75.0497 | 16.3966 | 1 | 0 |
| t+34 s | 0 | 100 | 100 | 0.979119 | 0.979043 | 0 | 100 | 75.0496 | 16.3966 | 1 | 0 |
| t+36 s | 0 | 100 | 100 | 0.969218 | 0.969136 | 0 | 100 | 75.0511 | 16.3966 | 1 | 0 |
| t+38 s | 0 | 100 | 100 | 0.960711 | 0.960711 | 0 | 100 | 75.0514 | 16.3966 | 1 | 0 |
| t+40 s | 0 | 100 | 100 | 0.95368 | 0.953623 | 0 | 100 | 75.0496 | 16.3966 | 1 | 0 |
| t+42 s | 0 | 100 | 100 | 0.947837 | 0.947799 | 0 | 100 | 75.0511 | 16.3966 | 1 | 0 |
| t+44 s | 0 | 100 | 100 | 0.942995 | 0.942963 | 0 | 100 | 75.0506 | 16.3966 | 1 | 0 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   78.769] [t11356] Perf: game has 79433 objects, 831 actors, 2 Willies, 12 weapons, 2 AIs, 73 decals, 1622 primitives (198 simulating, 1 of them skeletal); counted in 5.4 ms (once a minute)
[   78.769] [t11356] Perf: 58.4 fps (frame 17.1 ms mean, 29 worst) over 2 s; mod 1.71 ms a frame, tick 0.37 (1 calls), before tick 0.22 (627 calls), after tick 0.73 (627 calls), pose 0.33 (627 calls), fingers 0.01 (627 calls), feet 0.01 (627 calls), finger copy 0.02 (627 calls), body hit 0.00 (49 calls); config reads 106 a frame; log 1 lines a frame, 0.017 ms
[   78.769] [t11356] Perf game thread: 6.81 ms CPU a frame (40% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   33.496] [t11356] Script: hsvr.pawn_set Leg_L Health = 1 (set)
[   33.503] [t11356] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 1, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   33.617] [t11356] Script: hsvr.pawn_set Leg_R Health = 1 (set)
[   33.626] [t11356] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 2, broken 0, dislocated 0), right leg OUT (health 1, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
[   35.626] [t11356] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 17, broken 0, dislocated 0), right leg OUT (health 16, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
[   36.750] [t11356] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 25, broken 0, dislocated 0), right leg OUT (health 24, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   36.885] [t11356] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 26, broken 0, dislocated 0), right leg ok (health 25, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
```

## r3_vr_leg_low1

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 5.35749 | 100 | 0.604271 | 0.970047 | 0 | 100 | 75.0686 | 16.3966 | 1 | 0 |
| t+2 s | 0 | 21.5322 | 100 | 0.264239 | 0.986534 | 0 | 100 | 75.0689 | 16.3966 | 1 | 0 |
| t+4 s | 0 | 37.3681 | 100 | 0.351816 | 0.988163 | 0 | 100 | 75.0672 | 16.3966 | 1 | 0 |
| t+6 s | 0 | 54.6282 | 100 | 0.502253 | 0.977296 | 0 | 100 | 75.0671 | 16.3966 | 1 | 0 |
| t+8 s | 0 | 72.3114 | 100 | 0.664387 | 0.966975 | 0 | 100 | 75.0671 | 16.3966 | 1 | 0 |
| t+10 s | 0 | 90.3388 | 100 | 0.829641 | 0.958546 | 0 | 100 | 75.0671 | 16.3966 | 1 | 0 |
| t+12 s | 0 | 100 | 100 | 0.933077 | 0.951884 | 0 | 100 | 75.067 | 16.3966 | 1 | 0 |
| t+14 s | 0 | 100 | 100 | 0.944088 | 0.946541 | 0 | 100 | 75.067 | 16.3966 | 1 | 0 |
| t+16 s | 0 | 100 | 100 | 0.940223 | 0.942146 | 0 | 100 | 75.067 | 16.3966 | 1 | 0 |
| t+18 s | 0 | 100 | 100 | 0.952716 | 0.95458 | 0 | 100 | 75.0676 | 16.3966 | 1 | 0 |
| t+20 s | 0 | 100 | 100 | 0.988004 | 0.988174 | 0 | 100 | 75.0671 | 16.3966 | 1 | 0 |
| t+22 s | 0 | 100 | 100 | 0.981843 | 0.981794 | 0 | 100 | 75.0677 | 16.3966 | 1 | 0 |
| t+24 s | 0 | 100 | 100 | 0.971956 | 0.971894 | 0 | 100 | 75.0683 | 16.3966 | 1 | 0 |
| t+26 s | 0 | 100 | 100 | 0.963147 | 0.963091 | 0 | 100 | 75.0683 | 16.3966 | 1 | 0 |
| t+28 s | 0 | 100 | 100 | 0.990284 | 0.990332 | 0 | 100 | 75.0683 | 16.3966 | 1 | 0 |
| t+30 s | 0 | 100 | 100 | 0.985589 | 0.985462 | 0 | 100 | 75.0666 | 16.3966 | 1 | 0 |
| t+32 s | 0 | 100 | 100 | 0.975501 | 0.975431 | 0 | 100 | 75.0687 | 16.3966 | 1 | 0 |
| t+34 s | 0 | 100 | 100 | 0.966099 | 0.966038 | 0 | 100 | 75.0687 | 16.3966 | 1 | 0 |
| t+36 s | 0 | 100 | 100 | 0.958174 | 0.958123 | 0 | 100 | 75.0687 | 16.3966 | 1 | 0 |
| t+38 s | 0 | 100 | 100 | 0.951599 | 0.951557 | 0 | 100 | 75.0687 | 16.3966 | 1 | 0 |
| t+40 s | 0 | 100 | 100 | 0.946155 | 0.94612 | 0 | 100 | 75.0687 | 16.3966 | 1 | 0 |
| t+42 s | 0 | 100 | 100 | 0.941651 | 0.941623 | 0 | 100 | 75.0687 | 16.3966 | 1 | 0 |
| t+44 s | 0 | 100 | 100 | 0.984715 | 0.984838 | 0 | 100 | 75.0687 | 16.3966 | 1 | 0 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   81.390] [t34068] Perf: game has 79241 objects, 826 actors, 2 Willies, 12 weapons, 2 AIs, 74 decals, 1620 primitives (193 simulating, 1 of them skeletal); counted in 2.8 ms (once a minute)
[   81.390] [t34068] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 1.11 ms a frame, tick 0.24 (1 calls), before tick 0.14 (602 calls), after tick 0.43 (602 calls), pose 0.25 (602 calls), fingers 0.01 (602 calls), feet 0.01 (602 calls), finger copy 0.02 (602 calls), body hit 0.00 (12 calls); config reads 106 a frame; log 1 lines a frame, 0.013 ms
[   81.390] [t34068] Perf game thread: 7.49 ms CPU a frame (54% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   36.178] [t34068] Script: hsvr.pawn_set Leg_L Health = 1 (set)
[   36.184] [t34068] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 1, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   38.186] [t34068] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 18, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.85; standing
[   39.129] [t34068] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 25, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
```
