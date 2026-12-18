# fyu1tc round 8: rebuild with o8841z + y9gdi5, test, install gate

Built commit **71a0a786** (branch claude/project-thread-fyu1tc), main.dll SHA1 **C64B8FCA** (C64B8FCA9FA6279DC3F5B177068651315861B992). Test copy C:\HalfSword\VR\tests\fyu1tc, tools\pctest\run-suite.ps1 -Copy, list tools\pctest\cases\leg-injury\list-r6.txt.
Raw results: HSVR-Private\fyu1tc\round-8\ (copy of suite-fyu1tc-r8-2026-12-12T050009Z).

## Install: NOT done (gate failed)

The round said to install only if every case passes, with fresh reruns counting. r6_vr_thigh_cut_3 failed in its shared launch (31 fails) **and** in its fresh re-run (1 fail), so I did not install. I made no backup, copied nothing and changed nothing in the game folder. The installed main.dll is still 3A9BD6305C0578D2C2FED11107AB45894265BCE3; ini 06A12C2D88425BE688380CC4CD80E3AF8DF8A456 (injury_held_pelvis_cm not added). The built dll is staged at HSVR-Private\main.dll.fyu1tc-71a0a786 (C64B8FCA).

## What it shows

- Passed: r6 calf_cut_1/2/3 and thigh_cut_1/2, each 256/256; r3_vr_legs_low2 264/264. In every cut the game set Fallen 0.0-0.1 s after the cut.
- **Both failures come from the capsule leaving his body, not from the stump rule itself.**
  - Shared r6_vr_thigh_cut_3 fell out of the world again, the same as round 7. At the cut: `Knock sample: capsule 52442 cm/s, stumble 0 cm, lean 78 deg, Fallen 0, moved 702 cm`. head_z went from 0.19 at t+0 to -2658 at t+2 and -1.1e6 at t+44. All 31 fails are head_z/pelvis_z records below -100000 plus the ending checks.
  - Fresh r6_vr_thigh_cut_3: he lay on the floor (pelvis z -58, head -7). At about 36 s the capsule (actor) dropped 1 m to z -127, under his body, so his lying pelvis looked like standing height above it: `Body: actor (2, 28, -127) pelvis (6, 23, -58) head (5, 34, -7) ... head above actor 120 cm`. Fallen then went to 0 and the held-pelvis check passed: `Injury: legs down over after 23.2 s: the game's body has held him upright (not Fallen) since; Get Up Rate 0.00, Stamina 100, Leg L Tonus 0.01, Leg R Tonus 0.24`. Only fail: `EXPECT FAIL: var:Fallen = 1 (is 0) - still down at t+44 like flat`. He stayed physics-down (posed 0, inj_down 1); no "he is up" line.
- Next fix: keep the capsule under his pelvis while the game's body holds him: no fling at the cut, and no drop through the floor.
## results.csv
```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
r6_vr_calf_cut_1,shared,1,1,256,0,pass,53,433 708,,71
r6_vr_calf_cut_2,shared,1,2,256,0,pass,58,923 927,,68.5
r6_vr_calf_cut_3,shared,1,3,256,0,pass,58,923 927,,71
r6_vr_thigh_cut_1,shared,1,4,256,0,pass,59,1010 708,,72
r6_vr_thigh_cut_2,shared,1,5,256,0,pass,59,923 927,,70.1
r6_vr_thigh_cut_3,shared,1,6,225,31,FAIL,72,722 442,,71.4
r6_vr_thigh_cut_3,fresh,2,1,255,1,FAIL,66,460 477,,69.5
```

## r6_vr_calf_cut_1

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 100 | 0.1 | 0.932475 | 0.637183 | 0 | 100 | -35.6532 | -50.3735 | 0 | 1 |
| t+2 s | 1 | 100 | 0.1 | 0.480106 | 0.104197 | 0 | 100 | -41.1617 | -52.3393 | 0 | 1 |
| t+4 s | 1 | 100 | 0.1 | 0.29926 | 0.0258866 | 0 | 100 | -41.1712 | -52.4367 | 0 | 1 |
| t+6 s | 1 | 100 | 0.1 | 0.259045 | 0.0146274 | 0 | 100 | -41.2945 | -52.5117 | 0 | 1 |
| t+8 s | 1 | 100 | 0.1 | 0.251535 | 0.0130134 | 0 | 100 | -41.3593 | -52.4817 | 0 | 1 |
| t+10 s | 1 | 100 | 0.1 | 0.250222 | 0.01275 | 0 | 100 | -41.3721 | -52.5149 | 0 | 1 |
| t+12 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -41.2826 | -52.4608 | 0 | 1 |
| t+14 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -41.3179 | -52.5194 | 0 | 1 |
| t+16 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -41.3232 | -52.4992 | 0 | 1 |
| t+18 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -41.312 | -52.5174 | 0 | 1 |
| t+20 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -41.3082 | -52.52 | 0 | 1 |
| t+22 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -41.3118 | -52.5358 | 0 | 1 |
| t+24 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -41.3096 | -52.5031 | 0 | 1 |
| t+26 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -41.3157 | -52.5303 | 0 | 1 |
| t+28 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -41.3272 | -52.5297 | 0 | 1 |
| t+30 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -41.3227 | -52.525 | 0 | 1 |
| t+32 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -41.2809 | -52.4825 | 0 | 1 |
| t+34 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -41.3155 | -52.543 | 0 | 1 |
| t+36 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -30.7646 | -52.3322 | 0 | 1 |
| t+38 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -32.0973 | -52.2744 | 0 | 1 |
| t+40 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -32.0978 | -52.3206 | 0 | 1 |
| t+42 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -32.0973 | -52.2743 | 0 | 1 |
| t+44 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -32.0972 | -52.3204 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   70.101] [t22720] Perf: game has 80158 objects, 838 actors, 2 Willies, 12 weapons, 2 AIs, 103 decals, 1628 primitives (195 simulating, 2 of them skeletal); counted in 2.9 ms (once a minute)
[   70.101] [t22720] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.34 ms a frame, tick 0.18 (1 calls), before tick 0.08 (446 calls), after tick 0.04 (446 calls), pose 0.02 (446 calls), fingers 0.01 (446 calls), feet 0.01 (446 calls), finger copy 0.01 (446 calls), body hit 0.00 (74 calls); config reads 489 a frame; log 0 lines a frame, 0.003 ms
[   70.101] [t22720] Perf game thread: 4.88 ms CPU a frame (35% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   24.625] [t22720] Script: hsvr.player_dismember: Dismember Function Initiate(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   24.742] [t22720] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   24.742] [t22720] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   24.742] [t22720] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 441 710 93; his calf_r at 442 706 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 442 706 55 (38 cm from the stump)
[   24.742] [t22720] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   24.742] [t22720] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   24.742] [t22720] Cut watch: Blood_BP_P4_C_2147481605 on his mesh:calf_r at 443 709 40, 54 cm from the stump
[   24.742] [t22720] Cut watch: Blood_BP_P4_C_2147481598 on cut-off copy:calf_r at 443 709 40, 54 cm from the stump
[   24.743] [t22720] Cut watch: RunningBlood_BP_C_2147481599 on his mesh:calf_r at 443 709 40, 54 cm from the stump
[   24.743] [t22720] Cut watch: RunningBlood_BP_C_2147481593 on cut-off copy:calf_r at 443 709 40, 54 cm from the stump
[   24.746] [t22720] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.96, Leg R Tonus 0.96)
[   24.746] [t22720] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[   24.747] [t22720] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   24.795] [t22720] Injury: the game has him Fallen 0.0 s after his legs gave way
[   26.753] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[   28.754] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.79; DOWN (legs gave way: the game's body until it has him up)
[   30.767] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   32.781] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   34.781] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   36.795] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   38.795] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   40.796] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   42.809] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   44.823] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   46.824] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   48.838] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   50.851] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   52.866] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   54.879] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   56.880] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   58.893] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   60.907] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   62.907] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   64.907] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   66.908] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   68.921] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r6_vr_calf_cut_2

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 100 | 0.1 | 0.943046 | 0.655441 | 0 | 100 | -14.1085 | -32.199 | 0 | 1 |
| t+2 s | 1 | 100 | 0.1 | 0.477276 | 0.105297 | 0 | 100 | -45.5785 | -55.7337 | 0 | 1 |
| t+4 s | 1 | 100 | 0.1 | 0.298385 | 0.0260084 | 0 | 100 | -62.4583 | -63.5398 | 0 | 1 |
| t+6 s | 1 | 100 | 0.1 | 0.258808 | 0.014628 | 0 | 100 | -61.3468 | -63.788 | 0 | 1 |
| t+8 s | 1 | 100 | 0.1 | 0.251495 | 0.0130167 | 0 | 100 | -61.0034 | -63.7574 | 0 | 1 |
| t+10 s | 1 | 100 | 0.1 | 0.250216 | 0.01275 | 0 | 100 | -61.0425 | -63.7437 | 0 | 1 |
| t+12 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -61.0482 | -63.7355 | 0 | 1 |
| t+14 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -61.0324 | -63.7304 | 0 | 1 |
| t+16 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.9919 | -63.729 | 0 | 1 |
| t+18 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.9381 | -63.7287 | 0 | 1 |
| t+20 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.8769 | -63.7283 | 0 | 1 |
| t+22 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.8147 | -63.7282 | 0 | 1 |
| t+24 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.7594 | -63.7281 | 0 | 1 |
| t+26 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.7079 | -63.7283 | 0 | 1 |
| t+28 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.6606 | -63.7275 | 0 | 1 |
| t+30 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -28.5052 | -66.5931 | 0 | 1 |
| t+32 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -29.4963 | -67.468 | 0 | 1 |
| t+34 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -29.49 | -67.6398 | 0 | 1 |
| t+36 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -29.5042 | -67.7562 | 0 | 1 |
| t+38 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -29.5131 | -67.7649 | 0 | 1 |
| t+40 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -29.5184 | -67.7699 | 0 | 1 |
| t+42 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -29.5162 | -67.7706 | 0 | 1 |
| t+44 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -29.5111 | -67.7721 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[  128.112] [t22720] Perf find all (ms a frame, calls a frame): 0.048 ms, 0.30 calls in all: Willie_BP_C 0.012 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.010 (0.05), AI_BP_C 0.007 (0.05), UI_WIN_C 0.006 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.002 (0.01)
[  128.112] [t22720] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.34 ms a frame, tick 0.18 (1 calls), before tick 0.08 (439 calls), after tick 0.03 (439 calls), pose 0.02 (439 calls), fingers 0.01 (439 calls), feet 0.01 (439 calls), finger copy 0.01 (439 calls), body hit 0.00 (66 calls); config reads 483 a frame; log 0 lines a frame, 0.003 ms
[  128.112] [t22720] Perf game thread: 4.45 ms CPU a frame (32% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   82.654] [t22720] Script: hsvr.player_dismember: Dismember Function Initiate(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   82.770] [t22720] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   82.770] [t22720] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 923 927 11
[   82.770] [t22720] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 931 932 93; his calf_r at 932 928 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 932 928 55 (38 cm from the stump)
[   82.770] [t22720] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.87, ball_r HIDDEN 0.87, neck_01 0.82, neck_02 0.82, head 1.00, 
[   82.770] [t22720] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   82.771] [t22720] Cut watch: Blood_BP_P4_C_2147480757 on his mesh:calf_r at 933 931 40, 54 cm from the stump
[   82.771] [t22720] Cut watch: Blood_BP_P4_C_2147480749 on cut-off copy:calf_r at 933 931 40, 54 cm from the stump
[   82.771] [t22720] Cut watch: RunningBlood_BP_C_2147480751 on his mesh:calf_r at 933 931 40, 54 cm from the stump
[   82.771] [t22720] Cut watch: RunningBlood_BP_C_2147480750 on his mesh:calf_r at 933 933 40, 54 cm from the stump
[   82.771] [t22720] Cut watch: RunningBlood_BP_C_2147480744 on cut-off copy:calf_r at 933 931 40, 54 cm from the stump
[   82.774] [t22720] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.99, Leg R Tonus 0.99)
[   82.774] [t22720] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[   82.774] [t22720] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   82.811] [t22720] Injury: the game has him Fallen 0.0 s after his legs gave way
[   84.782] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[   86.782] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   88.782] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   90.782] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   92.782] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   94.783] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   96.783] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   98.797] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  100.810] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  102.810] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  104.810] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  106.824] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  108.824] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  110.824] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  112.838] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  114.851] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  116.852] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  118.866] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  120.879] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  122.894] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  124.907] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  126.921] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r6_vr_calf_cut_3

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 100 | 0.1 | 0.95334 | 0.664267 | 0 | 100 | -48.793 | -52.2513 | 0 | 1 |
| t+2 s | 1 | 100 | 0.1 | 0.484716 | 0.106705 | 0 | 100 | -59.8054 | -55.8599 | 0 | 1 |
| t+4 s | 1 | 100 | 0.1 | 0.300122 | 0.0262335 | 0 | 100 | -58.2031 | -55.7868 | 0 | 1 |
| t+6 s | 1 | 100 | 0.1 | 0.259194 | 0.0146754 | 0 | 100 | -57.9882 | -55.4755 | 0 | 1 |
| t+8 s | 1 | 100 | 0.1 | 0.25156 | 0.0130237 | 0 | 100 | -57.9462 | -55.4673 | 0 | 1 |
| t+10 s | 1 | 100 | 0.1 | 0.250226 | 0.01275 | 0 | 100 | -57.9249 | -55.4662 | 0 | 1 |
| t+12 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -57.9322 | -55.462 | 0 | 1 |
| t+14 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -57.9212 | -55.4583 | 0 | 1 |
| t+16 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -57.9085 | -55.4692 | 0 | 1 |
| t+18 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -57.9387 | -55.4699 | 0 | 1 |
| t+20 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -57.9467 | -55.4557 | 0 | 1 |
| t+22 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -57.9695 | -55.4793 | 0 | 1 |
| t+24 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -57.9678 | -55.4688 | 0 | 1 |
| t+26 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -57.962 | -55.4647 | 0 | 1 |
| t+28 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -57.9562 | -55.4567 | 0 | 1 |
| t+30 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -57.9664 | -55.4603 | 0 | 1 |
| t+32 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -57.9636 | -55.4749 | 0 | 1 |
| t+34 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -57.9697 | -55.4572 | 0 | 1 |
| t+36 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -57.6851 | -55.7744 | 0 | 1 |
| t+38 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -58.6653 | -54.9799 | 0 | 1 |
| t+40 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -58.7079 | -54.8537 | 0 | 1 |
| t+42 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -58.68 | -55.1341 | 0 | 1 |
| t+44 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -58.5964 | -55.3583 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[  186.134] [t22720] Perf find all (ms a frame, calls a frame): 0.057 ms, 0.32 calls in all: Willie_BP_C 0.016 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.011 (0.06), AI_BP_C 0.010 (0.06), UI_WIN_C 0.005 (0.03), UI_DeathDoor_C 0.004 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.003 (0.01)
[  186.134] [t22720] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.36 ms a frame, tick 0.18 (1 calls), before tick 0.09 (501 calls), after tick 0.04 (501 calls), pose 0.02 (501 calls), fingers 0.01 (501 calls), feet 0.01 (501 calls), finger copy 0.01 (501 calls), body hit 0.00 (133 calls); config reads 545 a frame; log 0 lines a frame, 0.003 ms
[  186.134] [t22720] Perf game thread: 5.64 ms CPU a frame (41% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[  140.661] [t22720] Script: hsvr.player_dismember: Dismember Function Initiate(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  140.777] [t22720] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  140.777] [t22720] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 923 927 11
[  140.777] [t22720] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 929 921 93; his calf_r at 925 918 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 925 918 55 (38 cm from the stump)
[  140.777] [t22720] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[  140.778] [t22720] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[  140.778] [t22720] Cut watch: Blood_BP_P4_C_2147479657 on his mesh:calf_r at 928 919 40, 54 cm from the stump
[  140.778] [t22720] Cut watch: Blood_BP_P4_C_2147479651 on cut-off copy:calf_r at 928 919 40, 54 cm from the stump
[  140.778] [t22720] Cut watch: RunningBlood_BP_C_2147479652 on his mesh:calf_r at 928 919 40, 54 cm from the stump
[  140.778] [t22720] Cut watch: RunningBlood_BP_C_2147479646 on cut-off copy:calf_r at 928 919 40, 54 cm from the stump
[  140.781] [t22720] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.99, Leg R Tonus 0.99)
[  140.781] [t22720] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[  140.781] [t22720] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[  140.846] [t22720] Injury: the game has him Fallen 0.1 s after his legs gave way
[  142.790] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[  144.791] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.79; DOWN (legs gave way: the game's body until it has him up)
[  146.804] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[  148.818] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  150.832] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  152.846] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  154.860] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  156.860] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  158.874] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  160.874] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  162.888] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  164.901] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  166.915] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  168.915] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  170.929] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  172.943] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  174.943] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  176.943] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  178.944] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  180.957] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  182.971] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  184.971] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r6_vr_thigh_cut_1

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 0.1 | 100 | 0.648758 | 0.916157 | 0 | 100 | -41.6649 | -38.63 | 0 | 1 |
| t+2 s | 1 | 0.1 | 100 | 0.104681 | 0.475395 | 0 | 100 | -61.1554 | -59.9695 | 0 | 1 |
| t+4 s | 1 | 0.1 | 100 | 0.0259651 | 0.298388 | 0 | 100 | -28.9535 | -58.6953 | 0 | 1 |
| t+6 s | 1 | 0.1 | 100 | 0.0146398 | 0.258897 | 0 | 100 | -32.5801 | -64.1639 | 0 | 1 |
| t+8 s | 1 | 0.1 | 100 | 0.0130138 | 0.251412 | 0 | 100 | -32.5688 | -64.2699 | 0 | 1 |
| t+10 s | 1 | 0.1 | 100 | 0.01275 | 0.2502 | 0 | 100 | -32.5711 | -64.2898 | 0 | 1 |
| t+12 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -32.5772 | -64.2973 | 0 | 1 |
| t+14 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -32.5772 | -64.2989 | 0 | 1 |
| t+16 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -32.5718 | -64.2999 | 0 | 1 |
| t+18 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -32.5689 | -64.302 | 0 | 1 |
| t+20 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -32.574 | -64.3033 | 0 | 1 |
| t+22 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -32.5759 | -64.3039 | 0 | 1 |
| t+24 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -32.578 | -64.3036 | 0 | 1 |
| t+26 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -32.5773 | -64.3036 | 0 | 1 |
| t+28 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -32.5762 | -64.3059 | 0 | 1 |
| t+30 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -32.5776 | -64.3072 | 0 | 1 |
| t+32 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -40.0462 | -64.3909 | 0 | 1 |
| t+34 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -42.2706 | -64.4129 | 0 | 1 |
| t+36 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -42.2793 | -64.4133 | 0 | 1 |
| t+38 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -42.2774 | -64.4135 | 0 | 1 |
| t+40 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -42.2752 | -64.4138 | 0 | 1 |
| t+42 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -42.2743 | -64.4138 | 0 | 1 |
| t+44 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -42.273 | -64.4144 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[  244.155] [t22720] Perf find all (ms a frame, calls a frame): 0.053 ms, 0.31 calls in all: Willie_BP_C 0.014 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.011 (0.06), AI_BP_C 0.011 (0.05), UI_WIN_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_NextFIght_C 0.003 (0.03), BP_HalfSwordGameMode_C 0.002 (0.01)
[  244.155] [t22720] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.35 ms a frame, tick 0.18 (1 calls), before tick 0.09 (485 calls), after tick 0.04 (485 calls), pose 0.02 (485 calls), fingers 0.01 (485 calls), feet 0.01 (485 calls), finger copy 0.01 (485 calls), body hit 0.00 (114 calls); config reads 530 a frame; log 0 lines a frame, 0.003 ms
[  244.155] [t22720] Perf game thread: 4.23 ms CPU a frame (30% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[  199.669] [t22720] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  199.786] [t22720] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  199.787] [t22720] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 1010 708 11
[  199.787] [t22720] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 1010 708 95; his thigh_l at 1018 711 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 1018 711 93 (9 cm from the stump)
[  199.787] [t22720] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[  199.787] [t22720] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[  199.787] [t22720] Cut watch: Blood_BP_P4_C_2147478758 on his mesh:thigh_l at 1017 718 70, 28 cm from the stump
[  199.787] [t22720] Cut watch: Blood_BP_P4_C_2147478750 on his mesh:thigh_l at 1018 711 93, 9 cm from the stump
[  199.787] [t22720] Cut watch: RunningBlood_BP_C_2147478752 on his mesh:thigh_l at 1017 718 70, 28 cm from the stump
[  199.787] [t22720] Cut watch: RunningBlood_BP_C_2147478751 on his mesh:thigh_l at 1020 716 69, 29 cm from the stump
[  199.787] [t22720] Cut watch: RunningBlood_BP_C_2147478745 on his mesh:thigh_l at 1018 711 93, 9 cm from the stump
[  199.790] [t22720] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.96, Leg R Tonus 0.96)
[  199.790] [t22720] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[  199.790] [t22720] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[  199.854] [t22720] Injury: the game has him Fallen 0.1 s after his legs gave way
[  201.797] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[  203.812] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[  205.825] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[  207.825] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  209.825] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  211.826] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  213.839] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  215.853] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  217.853] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  219.868] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  221.881] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  223.881] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  225.895] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  227.909] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  229.922] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  231.923] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  233.937] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  235.950] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  237.951] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  239.965] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  241.979] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  243.992] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r6_vr_thigh_cut_2

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 0.1 | 100 | 0.672722 | 0.945574 | 0 | 100 | -41.3472 | -66.9639 | 0 | 1 |
| t+2 s | 1 | 0.1 | 100 | 0.107818 | 0.478117 | 0 | 100 | -58.159 | -67.6929 | 0 | 1 |
| t+4 s | 1 | 0.1 | 100 | 0.0263706 | 0.298497 | 0 | 100 | -59.2879 | -67.6886 | 0 | 1 |
| t+6 s | 1 | 0.1 | 100 | 0.0146923 | 0.258881 | 0 | 100 | -58.7909 | -67.7738 | 0 | 1 |
| t+8 s | 1 | 0.1 | 100 | 0.0130251 | 0.251503 | 0 | 100 | -59.013 | -67.7217 | 0 | 1 |
| t+10 s | 1 | 0.1 | 100 | 0.01275 | 0.250217 | 0 | 100 | -58.9182 | -67.7452 | 0 | 1 |
| t+12 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -58.8805 | -67.7112 | 0 | 1 |
| t+14 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -58.6014 | -67.7136 | 0 | 1 |
| t+16 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -58.7451 | -67.7145 | 0 | 1 |
| t+18 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -58.6442 | -67.7783 | 0 | 1 |
| t+20 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -58.6457 | -67.7566 | 0 | 1 |
| t+22 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -58.713 | -67.7237 | 0 | 1 |
| t+24 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -58.5909 | -67.7275 | 0 | 1 |
| t+26 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -58.5736 | -67.7442 | 0 | 1 |
| t+28 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -58.6768 | -67.7457 | 0 | 1 |
| t+30 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -58.6895 | -67.7062 | 0 | 1 |
| t+32 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -58.5544 | -67.7049 | 0 | 1 |
| t+34 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -57.4588 | -67.7796 | 0 | 1 |
| t+36 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.4524 | -67.7017 | 0 | 1 |
| t+38 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.4416 | -67.6608 | 0 | 1 |
| t+40 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.4144 | -67.6855 | 0 | 1 |
| t+42 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.4194 | -67.699 | 0 | 1 |
| t+44 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.3825 | -67.6717 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[  302.194] [t22720] Perf find all (ms a frame, calls a frame): 0.070 ms, 0.31 calls in all: Willie_BP_C 0.020 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.015 (0.06), UI_WIN_C 0.011 (0.03), AI_BP_C 0.007 (0.05), UI_NextFIght_C 0.005 (0.03), UI_Lose_C 0.005 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.003 (0.01)
[  302.194] [t22720] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.41 ms a frame, tick 0.22 (1 calls), before tick 0.10 (477 calls), after tick 0.04 (477 calls), pose 0.02 (477 calls), fingers 0.01 (477 calls), feet 0.01 (477 calls), finger copy 0.01 (477 calls), body hit 0.00 (104 calls); config reads 521 a frame; log 0 lines a frame, 0.003 ms
[  302.194] [t22720] Perf game thread: 5.21 ms CPU a frame (37% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[  258.679] [t22720] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  258.797] [t22720] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  258.797] [t22720] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 923 927 11
[  258.797] [t22720] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 923 927 95; his thigh_l at 916 922 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 916 922 93 (9 cm from the stump)
[  258.797] [t22720] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[  258.797] [t22720] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[  258.797] [t22720] Cut watch: Blood_BP_P4_C_2147477746 on his mesh:thigh_l at 919 915 70, 28 cm from the stump
[  258.797] [t22720] Cut watch: Blood_BP_P4_C_2147477738 on cut-off copy:thigh_l at 919 915 70, 28 cm from the stump
[  258.798] [t22720] Cut watch: RunningBlood_BP_C_2147477740 on his mesh:thigh_l at 919 915 70, 28 cm from the stump
[  258.798] [t22720] Cut watch: RunningBlood_BP_C_2147477739 on his mesh:thigh_l at 915 916 69, 29 cm from the stump
[  258.798] [t22720] Cut watch: RunningBlood_BP_C_2147477733 on cut-off copy:thigh_l at 919 915 70, 28 cm from the stump
[  258.802] [t22720] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.99, Leg R Tonus 0.99)
[  258.802] [t22720] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[  258.802] [t22720] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[  258.837] [t22720] Injury: the game has him Fallen 0.0 s after his legs gave way
[  260.808] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[  262.821] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[  264.822] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[  266.823] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  268.825] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  270.838] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  272.839] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  274.839] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  276.853] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  278.854] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  280.854] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  282.867] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  284.880] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  286.880] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  288.894] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  290.894] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  292.894] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  294.895] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  296.909] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  298.922] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  300.934] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  302.934] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r6_vr_thigh_cut_3

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 0.1 | 100 | 0.669805 | 0.944075 | 0 | 100 | 0.191877 | -41.8862 | 0 | 1 |
| t+2 s | 0 | 0.1 | 100 | 0.110453 | 0.542066 | 0 | 100 | -2657.89 | -2663.24 | 0 | 1 |
| t+4 s | 0 | 0.1 | 100 | 0.0369218 | 0.507264 | 0 | 100 | -8986.94 | -9031.44 | 0 | 1 |
| t+6 s | 0 | 0.1 | 100 | 0.0270391 | 0.501257 | 0 | 100 | -19092 | -19164.5 | 0 | 1 |
| t+8 s | 0 | 0.1 | 100 | 0.0257072 | 0.500203 | 0 | 100 | -32892 | -32997.4 | 0 | 1 |
| t+10 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 100 | -50334.2 | -50463.5 | 0 | 1 |
| t+12 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 100 | -71341.7 | -71501.8 | 0 | 1 |
| t+14 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 100 | -95851.9 | -96044.6 | 0 | 1 |
| t+16 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 100 | -123807 | -124024 | 0 | 1 |
| t+18 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 100 | -155133 | -155380 | 0 | 1 |
| t+20 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 100 | -189773 | -190049 | 0 | 1 |
| t+22 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 100 | -227668 | -227968 | 0 | 1 |
| t+24 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 100 | -268755 | -269081 | 0 | 1 |
| t+26 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 100 | -312056 | -312367 | 0 | 1 |
| t+28 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 100 | -364357 | -364860 | 0 | 1 |
| t+30 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 100 | -431996 | -432534 | 0 | 1 |
| t+32 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 100 | -508638 | -509441 | 0 | 1 |
| t+34 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 100 | -580355 | -580887 | 0 | 1 |
| t+36 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 100 | -659488 | -660068 | 0 | 1 |
| t+38 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 100 | -746296 | -746956 | 0 | 1 |
| t+40 s | 0 | 0.1 | 100 | 0.0255 | 0.499901 | 0 | 100 | -852394 | -852901 | 0 | 1 |
| t+42 s | 0 | 0.1 | 100 | 0.0254977 | 0.5 | 0 | 100 | -967188 | -968360 | 0 | 1 |
| t+44 s | 0 | 0.1 | 100 | 0.0255 | 0.5 | 0 | 100 | -1.11745e+06 | -1.1185e+06 | 0 | 1 |

FAILED expects: 31
```
[  334.319] [t22720] EXPECT FAIL: head_z >= -100000 (is -123807) - record t+16 s: head_z
[  334.333] [t22720] EXPECT FAIL: pelvis_z >= -100000 (is -124024) - record t+16 s: pelvis_z
[  336.319] [t22720] EXPECT FAIL: head_z >= -100000 (is -155133) - record t+18 s: head_z
[  336.333] [t22720] EXPECT FAIL: pelvis_z >= -100000 (is -155380) - record t+18 s: pelvis_z
[  338.320] [t22720] EXPECT FAIL: head_z >= -100000 (is -189773) - record t+20 s: head_z
[  338.333] [t22720] EXPECT FAIL: pelvis_z >= -100000 (is -190049) - record t+20 s: pelvis_z
[  340.319] [t22720] EXPECT FAIL: head_z >= -100000 (is -227668) - record t+22 s: head_z
[  340.333] [t22720] EXPECT FAIL: pelvis_z >= -100000 (is -227968) - record t+22 s: pelvis_z
[  342.320] [t22720] EXPECT FAIL: head_z >= -100000 (is -268755) - record t+24 s: head_z
[  342.334] [t22720] EXPECT FAIL: pelvis_z >= -100000 (is -269081) - record t+24 s: pelvis_z
[  344.320] [t22720] EXPECT FAIL: head_z >= -100000 (is -312056) - record t+26 s: head_z
[  344.333] [t22720] EXPECT FAIL: pelvis_z >= -100000 (is -312367) - record t+26 s: pelvis_z
[  346.320] [t22720] EXPECT FAIL: head_z >= -100000 (is -364357) - record t+28 s: head_z
[  346.333] [t22720] EXPECT FAIL: pelvis_z >= -100000 (is -364860) - record t+28 s: pelvis_z
[  348.320] [t22720] EXPECT FAIL: head_z >= -100000 (is -431996) - record t+30 s: head_z
[  348.333] [t22720] EXPECT FAIL: pelvis_z >= -100000 (is -432534) - record t+30 s: pelvis_z
[  350.320] [t22720] EXPECT FAIL: head_z >= -100000 (is -508638) - record t+32 s: head_z
[  350.333] [t22720] EXPECT FAIL: pelvis_z >= -100000 (is -509441) - record t+32 s: pelvis_z
[  352.320] [t22720] EXPECT FAIL: head_z >= -100000 (is -580355) - record t+34 s: head_z
[  352.333] [t22720] EXPECT FAIL: pelvis_z >= -100000 (is -580887) - record t+34 s: pelvis_z
[  354.320] [t22720] EXPECT FAIL: head_z >= -100000 (is -659488) - record t+36 s: head_z
[  354.333] [t22720] EXPECT FAIL: pelvis_z >= -100000 (is -660068) - record t+36 s: pelvis_z
[  356.320] [t22720] EXPECT FAIL: head_z >= -100000 (is -746296) - record t+38 s: head_z
[  356.333] [t22720] EXPECT FAIL: pelvis_z >= -100000 (is -746956) - record t+38 s: pelvis_z
[  358.320] [t22720] EXPECT FAIL: head_z >= -100000 (is -852394) - record t+40 s: head_z
[  358.333] [t22720] EXPECT FAIL: pelvis_z >= -100000 (is -852901) - record t+40 s: pelvis_z
[  360.320] [t22720] EXPECT FAIL: head_z >= -100000 (is -967188) - record t+42 s: head_z
[  360.333] [t22720] EXPECT FAIL: pelvis_z >= -100000 (is -968360) - record t+42 s: pelvis_z
[  362.042] [t22720] EXPECT FAIL: var:Fallen = 1 (is 0) - still down at t+44 like flat
[  362.320] [t22720] EXPECT FAIL: head_z >= -100000 (is -1.11745e+06) - record t+44 s: head_z
[  362.334] [t22720] EXPECT FAIL: pelvis_z >= -100000 (is -1.1185e+06) - record t+44 s: pelvis_z
```

fps (results.csv min_fps above); last Perf lines:
```
[  362.236] [t22720] Perf find all (ms a frame, calls a frame): 0.057 ms, 0.32 calls in all: Willie_BP_C 0.015 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.013 (0.06), AI_BP_C 0.009 (0.06), UI_WIN_C 0.005 (0.03), UI_DeathDoor_C 0.004 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.003 (0.01)
[  362.236] [t22720] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.33 ms a frame, tick 0.18 (1 calls), before tick 0.08 (360 calls), after tick 0.03 (360 calls), pose 0.02 (360 calls), fingers 0.01 (360 calls), feet 0.01 (360 calls), finger copy 0.01 (360 calls), body hit 0.00 (114 calls), weapon hit 0.00 (3 calls), weapon hit post 0.00 (3 calls); config reads 411 a frame; log 1 lines a frame, 0.007 ms
[  362.236] [t22720] Perf game thread: 5.64 ms CPU a frame (41% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[  317.735] [t22720] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  317.852] [t22720] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  317.852] [t22720] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 442 11
[  317.852] [t22720] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 722 442 95; his thigh_l at 731 441 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 731 441 93 (9 cm from the stump)
[  317.852] [t22720] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[  317.852] [t22720] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[  317.852] [t22720] Cut watch: Blood_BP_P4_C_2147476876 on his mesh:thigh_l at 733 449 70, 28 cm from the stump
[  317.852] [t22720] Cut watch: Blood_BP_P4_C_2147476870 on his mesh:thigh_l at 731 441 93, 9 cm from the stump
[  317.853] [t22720] Cut watch: RunningBlood_BP_C_2147476871 on his mesh:thigh_l at 733 449 70, 28 cm from the stump
[  317.853] [t22720] Cut watch: RunningBlood_BP_C_2147476865 on his mesh:thigh_l at 731 441 93, 9 cm from the stump
[  317.856] [t22720] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
[  317.856] [t22720] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[  317.856] [t22720] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[  317.906] [t22720] Injury: the game has him Fallen 0.1 s after his legs gave way
[  319.865] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.81; DOWN (legs gave way: the game's body until it has him up)
[  321.878] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  323.878] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  325.892] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  327.892] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  329.906] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  331.906] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  333.906] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  335.907] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  337.920] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  339.921] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  341.934] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  343.935] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  345.950] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  347.963] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  349.963] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  351.977] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  353.977] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  355.990] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  357.991] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  360.005] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  362.018] [t22720] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
```

## r6_vr_thigh_cut_3-fresh

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 0.1 | 100 | 0.658592 | 0.927238 | 0 | 100 | 4.93383 | -34.7581 | 0 | 1 |
| t+2 s | 1 | 0.1 | 100 | 0.111111 | 0.44935 | 0 | 100 | 17.1346 | -33.8681 | 0 | 1 |
| t+4 s | 1 | 0.1 | 100 | 0.0247971 | 0.27323 | 0 | 100 | 18.9565 | -33.6146 | 0 | 1 |
| t+6 s | 1 | 0.1 | 100 | 0.0136887 | 0.240031 | 0 | 100 | 18.2167 | -33.694 | 0 | 1 |
| t+8 s | 1 | 0.1 | 100 | 0.0106466 | 0.233174 | 0 | 100 | 18.396 | -33.6227 | 0 | 1 |
| t+10 s | 1 | 0.1 | 100 | 0.0112331 | 0.235055 | 0 | 100 | 17.3394 | -33.6602 | 0 | 1 |
| t+12 s | 0 | 0.1 | 100 | 0.0115663 | 0.237532 | 0 | 100 | 120.209 | 69.0397 | 0 | 1 |
| t+14 s | 0 | 0.1 | 100 | 0.0115663 | 0.237532 | 0 | 100 | 120.209 | 69.0397 | 0 | 1 |
| t+16 s | 0 | 0.1 | 100 | 0.0115663 | 0.237532 | 0 | 100 | 120.209 | 69.0397 | 0 | 1 |
| t+18 s | 0 | 0.1 | 100 | 0.0115663 | 0.237532 | 0 | 100 | 120.209 | 69.0397 | 0 | 1 |
| t+20 s | 0 | 0.1 | 100 | 0.0115663 | 0.237532 | 0 | 100 | 120.209 | 69.0397 | 0 | 1 |
| t+22 s | 0 | 0.1 | 100 | 0.0115663 | 0.237532 | 0 | 100 | 120.209 | 69.0397 | 0 | 1 |
| t+24 s | 0 | 0.1 | 100 | 0.0115663 | 0.237532 | 0 | 100 | 120.209 | 69.0397 | 0 | 1 |
| t+26 s | 0 | 0.1 | 100 | 0.0115663 | 0.237532 | 0 | 100 | 120.209 | 69.0397 | 0 | 1 |
| t+28 s | 0 | 0.1 | 100 | 0.0115663 | 0.237532 | 0 | 100 | 120.209 | 69.0397 | 0 | 1 |
| t+30 s | 0 | 0.1 | 100 | 0.0115663 | 0.237532 | 0 | 100 | 120.209 | 69.0397 | 0 | 1 |
| t+32 s | 0 | 0.1 | 100 | 0.0115663 | 0.237532 | 0 | 100 | 120.209 | 69.0397 | 0 | 1 |
| t+34 s | 0 | 0.1 | 100 | 0.0115663 | 0.237532 | 0 | 100 | 120.209 | 69.0397 | 0 | 1 |
| t+36 s | 0 | 0.1 | 100 | 0.0115663 | 0.237532 | 0 | 100 | 120.209 | 69.0397 | 0 | 1 |
| t+38 s | 0 | 0.1 | 100 | 0.0115663 | 0.237532 | 0 | 100 | 120.209 | 69.0397 | 0 | 1 |
| t+40 s | 0 | 0.1 | 100 | 0.0115663 | 0.237532 | 0 | 100 | 120.209 | 69.0397 | 0 | 1 |
| t+42 s | 0 | 0.1 | 100 | 0.0115663 | 0.237532 | 0 | 100 | 120.209 | 69.0397 | 0 | 1 |
| t+44 s | 0 | 0.1 | 100 | 0.0115663 | 0.237532 | 0 | 100 | 120.209 | 69.0397 | 0 | 1 |

FAILED expects: 1
```
[   68.952] [t53644] EXPECT FAIL: var:Fallen = 1 (is 0) - still down at t+44 like flat
```

fps (results.csv min_fps above); last Perf lines:
```
[   70.150] [t53644] Perf: game has 79985 objects, 846 actors, 2 Willies, 12 weapons, 2 AIs, 144 decals, 1641 primitives (197 simulating, 2 of them skeletal); counted in 3.1 ms (once a minute)
[   70.150] [t53644] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.22 ms a frame, tick 0.19 (1 calls), before tick 0.01 (70 calls), after tick 0.00 (70 calls), pose 0.00 (70 calls), fingers 0.00 (70 calls), feet 0.00 (70 calls), finger copy 0.00 (70 calls); config reads 93 a frame; log 0 lines a frame, 0.003 ms
[   70.150] [t53644] Perf game thread: 3.04 ms CPU a frame (22% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   24.645] [t53644] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   24.764] [t53644] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   24.764] [t53644] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 460 477 11
[   24.764] [t53644] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 460 477 95; his thigh_l at 456 469 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 456 469 93 (9 cm from the stump)
[   24.764] [t53644] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   24.765] [t53644] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   24.765] [t53644] Cut watch: Blood_BP_P4_C_2147481688 on his mesh:thigh_l at 463 465 70, 28 cm from the stump
[   24.765] [t53644] Cut watch: Blood_BP_P4_C_2147481681 on cut-off copy:thigh_l at 463 465 70, 28 cm from the stump
[   24.765] [t53644] Cut watch: RunningBlood_BP_C_2147481682 on his mesh:thigh_l at 463 465 70, 28 cm from the stump
[   24.765] [t53644] Cut watch: RunningBlood_BP_C_2147481676 on cut-off copy:thigh_l at 463 465 70, 28 cm from the stump
[   24.769] [t53644] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.97, Leg R Tonus 0.97)
[   24.769] [t53644] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[   24.769] [t53644] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   24.831] [t53644] Injury: the game has him Fallen 0.1 s after his legs gave way
[   26.775] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[   28.457] [t53644] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   30.470] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   32.483] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   34.497] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   36.632] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   38.632] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   40.632] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   42.632] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   44.632] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   46.632] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   47.993] [t53644] Injury: legs down over after 23.2 s: the game's body has held him upright (not Fallen) since; Get Up Rate 0.00, Stamina 100, Leg L Tonus 0.01, Leg R Tonus 0.24
[   48.632] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   50.646] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   52.646] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   54.646] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   56.646] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   58.646] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   60.646] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   62.646] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   64.646] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   66.646] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
[   68.646] [t53644] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.00; KNOCKED OUT (limp)
```

## Extra list (list-r8-extra.txt: r3_vr_legs_low2), suite-fyu1tc-r8x-2026-12-12T050800Z

## results.csv
```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
r3_vr_legs_low2,shared,1,1,264,0,pass,53,923 927,,72
```

## r3_vr_legs_low2

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 5.60176 | 4.73308 | 0.602825 | 0.654267 | 0 | 100 | 75.0607 | 16.3966 | 1 | 0 |
| t+2 s | 0 | 22.1542 | 21.2774 | 0.266845 | 0.266131 | 0 | 100 | 75.0608 | 16.3966 | 1 | 0 |
| t+4 s | 0 | 39.2166 | 38.3437 | 0.362229 | 0.354682 | 0 | 100 | 75.0607 | 16.3966 | 1 | 0 |
| t+6 s | 0 | 56.7823 | 55.9124 | 0.516448 | 0.508111 | 0 | 100 | 75.0607 | 16.3966 | 1 | 0 |
| t+8 s | 0 | 74.7391 | 73.8716 | 0.680044 | 0.671698 | 0 | 100 | 75.0607 | 16.3966 | 1 | 0 |
| t+10 s | 0 | 92.9975 | 92.1319 | 0.846565 | 0.838294 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+12 s | 0 | 100 | 100 | 0.930562 | 0.929127 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+14 s | 0 | 100 | 100 | 0.938621 | 0.938362 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+16 s | 0 | 100 | 100 | 0.935578 | 0.935559 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+18 s | 0 | 100 | 100 | 0.982504 | 0.982661 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+20 s | 0 | 100 | 100 | 0.981199 | 0.981119 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+22 s | 0 | 100 | 100 | 0.970665 | 0.970599 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+24 s | 0 | 100 | 100 | 0.961949 | 0.961895 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+26 s | 0 | 100 | 100 | 0.973422 | 0.973789 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+28 s | 0 | 100 | 100 | 0.987869 | 0.98778 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+30 s | 0 | 100 | 100 | 0.976128 | 0.976054 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+32 s | 0 | 100 | 100 | 0.966415 | 0.966354 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+34 s | 0 | 100 | 100 | 0.958377 | 0.958327 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+36 s | 0 | 100 | 100 | 0.95173 | 0.951688 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+38 s | 0 | 100 | 100 | 0.946231 | 0.946196 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+40 s | 0 | 100 | 100 | 0.941684 | 0.941656 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+42 s | 0 | 100 | 100 | 0.973589 | 0.973935 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+44 s | 0 | 100 | 100 | 0.984867 | 0.984781 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   70.140] [t41856] Perf: game has 79528 objects, 828 actors, 2 Willies, 12 weapons, 2 AIs, 74 decals, 1621 primitives (195 simulating, 1 of them skeletal); counted in 2.9 ms (once a minute)
[   70.140] [t41856] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.88 ms a frame, tick 0.17 (1 calls), before tick 0.12 (609 calls), after tick 0.36 (609 calls), pose 0.20 (609 calls), fingers 0.01 (609 calls), feet 0.01 (609 calls), finger copy 0.02 (609 calls), body hit 0.00 (12 calls); config reads 106 a frame; log 1 lines a frame, 0.009 ms
[   70.140] [t41856] Perf game thread: 5.32 ms CPU a frame (38% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   24.678] [t41856] Script: hsvr.pawn_set Leg_L Health = 1 (set)
[   24.682] [t41856] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 1, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   24.789] [t41856] Script: hsvr.pawn_set Leg_R Health = 1 (set)
[   24.793] [t41856] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 2, broken 0, dislocated 0), right leg OUT (health 1, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
[   26.794] [t41856] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 19, broken 0, dislocated 0), right leg OUT (health 18, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
[   27.530] [t41856] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 25, broken 0, dislocated 0), right leg OUT (health 24, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   27.640] [t41856] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 26, broken 0, dislocated 0), right leg ok (health 25, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
```
