# fyu1tc round 6: no get-up on the stump (fix + install)

Built commit **33150462** (branch claude/project-thread-fyu1tc), main.dll SHA1 **983627DA** (983627DA8E2C268AF2FDF9D665F9090FE1E6167A). Test copy C:\HalfSword\VR\tests\fyu1tc, tools\pctest\run-suite.ps1 -Copy, list tools\pctest\cases\leg-injury\list-r6.txt.
Raw results: HSVR-Private\fyu1tc\round-6\ (copy of suite-fyu1tc-r6-2026-12-12T043222Z).

## Install: NOT done

Installed main.dll was SHA1 92D71356AE1C523F09606D9457FA4D02B3AB3603, not F26D6D9E (round 5's install), so per the round I stopped: no backup, no copy, nothing changed in the game folder. Built dll staged at HSVR-Private\main.dll.fyu1tc-33150462 (983627DA).

## What it shows

- Gate cases: all six r6 cases pass (r6_vr_thigh_cut_2 on its fresh re-run, 256/256); r3_vr_legs_low2 264/264; r3_vr_legs_broken 253/253. calf_cut_2/_3 SLOW (62.9-64.5 fps min).
- **The Fallen flicker is gone:** in all 7 cut runs that went Fallen, Fallen came 0.0-0.7 s after the cut and he stayed down to t+44; no "Fallen cleared" stand-up.
- **One hole left: never-Fallen timeout stands him on the stump.** Shared r6_vr_thigh_cut_2 (2 fails): the game never set Fallen although he was down (head_z -27 -> -59, pelvis -70 to -80, inj_down 1), so after injury_fall_wait_s the mod posed him upright on the cut-off leg (head back to 74 at t+12). Verbatim:
  `Injury: legs down over after 12.0 s: the game's body held him (never Fallen); Get Up Rate 0.00, Stamina 70, Leg L Tonus 0.04, Leg R Tonus 0.87`
  `Injury: he is up from his legs giving way after 12.0 s: physics off, posed from the headset again (capsule moved 654 cm while down; pelvis was 72 cm from it)`
  Suggested follow-up: for a cut-off leg, the never-Fallen timeout should not stand him up (only the game's own get-up), or require his head/pelvis to be near standing height.
- r3_vr_legs_broken: game set Fallen 11.1 s after both legs broke.
## results.csv
```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
r6_vr_calf_cut_1,shared,1,1,256,0,pass,53,722 442,,68.2
r6_vr_calf_cut_2,shared,1,2,256,0,SLOW,59,482 958,,64.5
r6_vr_calf_cut_3,shared,1,3,256,0,SLOW,59,945 490,,62.9
r6_vr_thigh_cut_1,shared,1,4,256,0,pass,59,722 442,,68.3
r6_vr_thigh_cut_2,shared,1,5,254,2,FAIL,63,460 477,replay-2026-12-11_22-39-19.csv,67.8
r6_vr_thigh_cut_3,shared,1,6,256,0,pass,60,923 927,,69.3
r6_vr_thigh_cut_2,fresh,2,1,256,0,pass,53,722 442,,71.9
```

## r6_vr_calf_cut_1

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 100 | 0.1 | 0.978206 | 0.659779 | 0 | 100 | -31.5868 | -61.3651 | 0 | 1 |
| t+2 s | 1 | 100 | 0.1 | 0.606075 | 0.112049 | 0 | 100 | -23.3393 | -51.0944 | 0 | 1 |
| t+4 s | 1 | 100 | 0.1 | 0.333279 | 0.0277951 | 0 | 100 | -27.1453 | -49.696 | 0 | 1 |
| t+6 s | 1 | 100 | 0.1 | 0.265885 | 0.0149974 | 0 | 100 | -28.1907 | -50.4086 | 0 | 1 |
| t+8 s | 1 | 100 | 0.1 | 0.252755 | 0.0130817 | 0 | 100 | -29.4742 | -50.9051 | 0 | 1 |
| t+10 s | 1 | 100 | 0.1 | 0.250429 | 0.01275 | 0 | 100 | -29.5375 | -50.958 | 0 | 1 |
| t+12 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -28.2536 | -51.7742 | 0 | 1 |
| t+14 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -27.9381 | -51.8641 | 0 | 1 |
| t+16 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -27.453 | -51.771 | 0 | 1 |
| t+18 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -27.0223 | -51.8247 | 0 | 1 |
| t+20 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -26.77 | -51.8405 | 0 | 1 |
| t+22 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -26.7881 | -51.8516 | 0 | 1 |
| t+24 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -26.8081 | -51.8232 | 0 | 1 |
| t+26 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -26.8382 | -51.7974 | 0 | 1 |
| t+28 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -26.8513 | -51.773 | 0 | 1 |
| t+30 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -27.4429 | -50.5927 | 0 | 1 |
| t+32 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -18.0004 | -50.7793 | 0 | 1 |
| t+34 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -18.8894 | -50.9583 | 0 | 1 |
| t+36 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -18.1205 | -50.9924 | 0 | 1 |
| t+38 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -17.0759 | -51.0866 | 0 | 1 |
| t+40 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -16.8201 | -51.1128 | 0 | 1 |
| t+42 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -16.5703 | -51.1103 | 0 | 1 |
| t+44 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -16.6901 | -51.1305 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   69.316] [t23112] Perf find all (ms a frame, calls a frame): 0.096 ms, 0.32 calls in all: AI_BP_C 0.023 (0.06), Willie_BP_C 0.023 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.020 (0.06), UI_WIN_C 0.009 (0.03), UI_NextFIght_C 0.006 (0.03), BP_HalfSwordGameMode_C 0.005 (0.01), UI_Lose_C 0.005 (0.03), UI_DeathDoor_C 0.005 (0.03)
[   69.316] [t23112] Perf: 71.8 fps (frame 13.9 ms mean, 16 worst) over 2 s; mod 0.55 ms a frame, tick 0.32 (1 calls), before tick 0.13 (446 calls), after tick 0.04 (446 calls), pose 0.03 (446 calls), fingers 0.01 (446 calls), feet 0.01 (446 calls), finger copy 0.01 (446 calls), body hit 0.00 (80 calls); config reads 491 a frame; log 0 lines a frame, 0.003 ms
[   69.316] [t23112] Perf game thread: 6.29 ms CPU a frame (45% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   25.807] [t23112] Script: hsvr.player_dismember: Dismember Function Initiate(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   25.925] [t23112] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   25.925] [t23112] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 722 442 11
[   25.925] [t23112] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 713 441 93; his calf_r at 713 446 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 713 446 55 (38 cm from the stump)
[   25.925] [t23112] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   25.925] [t23112] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.926] [t23112] Cut watch: Blood_BP_P4_C_2147481681 on his mesh:calf_r at 712 443 40, 54 cm from the stump
[   25.926] [t23112] Cut watch: Blood_BP_P4_C_2147481675 on cut-off copy:calf_r at 712 443 40, 54 cm from the stump
[   25.926] [t23112] Cut watch: RunningBlood_BP_C_2147481676 on his mesh:calf_r at 712 443 40, 54 cm from the stump
[   25.926] [t23112] Cut watch: RunningBlood_BP_C_2147481670 on cut-off copy:calf_r at 712 443 40, 54 cm from the stump
[   25.929] [t23112] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
[   25.929] [t23112] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[   25.929] [t23112] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   26.634] [t23112] Injury: the game has him Fallen 0.7 s after his legs gave way
[   27.937] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[   29.937] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[   31.938] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   33.940] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   35.940] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   37.945] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   39.950] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   41.955] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   43.963] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   45.971] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   47.984] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   49.998] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   52.011] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   54.011] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   56.012] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   58.026] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   60.039] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   62.046] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   64.056] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   66.067] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   68.069] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   70.070] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r6_vr_calf_cut_2

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 100 | 0.1 | 0.954805 | 0.657169 | 0 | 100 | -30.229 | -40.1658 | 0 | 1 |
| t+2 s | 1 | 100 | 0.1 | 0.492774 | 0.105558 | 0 | 100 | -67.9035 | -64.8758 | 0 | 1 |
| t+4 s | 1 | 100 | 0.1 | 0.302679 | 0.0262283 | 0 | 100 | -61.5295 | -64.2015 | 0 | 1 |
| t+6 s | 1 | 100 | 0.1 | 0.259735 | 0.0146632 | 0 | 100 | -60.561 | -64.2647 | 0 | 1 |
| t+8 s | 1 | 100 | 0.1 | 0.251651 | 0.0130258 | 0 | 100 | -60.5567 | -64.2657 | 0 | 1 |
| t+10 s | 1 | 100 | 0.1 | 0.250241 | 0.01275 | 0 | 100 | -60.5586 | -64.263 | 0 | 1 |
| t+12 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.5609 | -64.2729 | 0 | 1 |
| t+14 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.6063 | -64.2949 | 0 | 1 |
| t+16 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.6533 | -64.328 | 0 | 1 |
| t+18 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.7136 | -64.406 | 0 | 1 |
| t+20 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.7637 | -64.4457 | 0 | 1 |
| t+22 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.8381 | -64.5741 | 0 | 1 |
| t+24 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.8585 | -64.5719 | 0 | 1 |
| t+26 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.8703 | -64.5952 | 0 | 1 |
| t+28 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.8655 | -64.5971 | 0 | 1 |
| t+30 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.8516 | -64.5997 | 0 | 1 |
| t+32 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.8516 | -64.6471 | 0 | 1 |
| t+34 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -60.8457 | -64.6585 | 0 | 1 |
| t+36 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.0877 | -68.7623 | 0 | 1 |
| t+38 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.1324 | -68.7623 | 0 | 1 |
| t+40 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.0811 | -68.7628 | 0 | 1 |
| t+42 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.0633 | -68.7631 | 0 | 1 |
| t+44 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.0252 | -68.7649 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[  129.478] [t23112] Perf find all (ms a frame, calls a frame): 0.150 ms, 0.32 calls in all: UI_Dialog_Widget_Fencer_FreeMode_C 0.040 (0.06), Willie_BP_C 0.037 (0.08), AI_BP_C 0.023 (0.06), UI_WIN_C 0.017 (0.03), UI_DeathDoor_C 0.009 (0.03), BP_HalfSwordGameMode_C 0.009 (0.01), UI_NextFIght_C 0.008 (0.03), UI_Lose_C 0.008 (0.03)
[  129.478] [t23112] Perf: 70.7 fps (frame 14.1 ms mean, 21 worst) over 2 s; mod 0.78 ms a frame, tick 0.47 (1 calls), before tick 0.19 (484 calls), after tick 0.06 (484 calls), pose 0.04 (484 calls), fingers 0.01 (484 calls), feet 0.01 (484 calls), finger copy 0.01 (484 calls), body hit 0.00 (113 calls); config reads 530 a frame; log 0 lines a frame, 0.005 ms
[  129.478] [t23112] Perf game thread: 6.60 ms CPU a frame (47% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   84.833] [t23112] Script: hsvr.player_dismember: Dismember Function Initiate(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   84.953] [t23112] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   84.953] [t23112] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 482 958 11
[   84.953] [t23112] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 477 965 93; his calf_r at 481 967 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 481 967 55 (38 cm from the stump)
[   84.953] [t23112] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   84.953] [t23112] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   84.954] [t23112] Cut watch: Blood_BP_P4_C_2147480723 on his mesh:calf_r at 478 968 40, 54 cm from the stump
[   84.954] [t23112] Cut watch: Blood_BP_P4_C_2147480716 on cut-off copy:calf_r at 478 968 40, 54 cm from the stump
[   84.954] [t23112] Cut watch: RunningBlood_BP_C_2147480717 on his mesh:calf_r at 478 968 40, 54 cm from the stump
[   84.954] [t23112] Cut watch: RunningBlood_BP_C_2147480711 on cut-off copy:calf_r at 478 968 40, 54 cm from the stump
[   84.959] [t23112] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
[   84.959] [t23112] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[   84.959] [t23112] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   85.094] [t23112] Injury: the game has him Fallen 0.1 s after his legs gave way
[   86.962] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.81; DOWN (legs gave way: the game's body until it has him up)
[   88.972] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.79; DOWN (legs gave way: the game's body until it has him up)
[   90.979] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   92.982] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   94.985] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   96.999] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   99.006] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  101.009] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  103.021] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  105.023] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  107.037] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  109.038] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  111.042] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  113.055] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  115.058] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  117.066] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  119.069] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  121.084] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  123.088] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  125.094] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  127.108] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  129.109] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r6_vr_calf_cut_3

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 100 | 0.1 | 0.96418 | 0.657831 | 0 | 100 | -36.4883 | -51.5767 | 0 | 1 |
| t+2 s | 1 | 100 | 0.1 | 0.586474 | 0.110625 | 0 | 100 | -34.9308 | -53.8966 | 0 | 1 |
| t+4 s | 1 | 100 | 0.1 | 0.327462 | 0.0273816 | 0 | 100 | -36.7314 | -55.0207 | 0 | 1 |
| t+6 s | 1 | 100 | 0.1 | 0.26481 | 0.0149391 | 0 | 100 | -36.2892 | -54.7458 | 0 | 1 |
| t+8 s | 1 | 100 | 0.1 | 0.25256 | 0.0130713 | 0 | 100 | -38.9388 | -55.3543 | 0 | 1 |
| t+10 s | 1 | 100 | 0.1 | 0.250391 | 0.01275 | 0 | 100 | -37.1678 | -55.3476 | 0 | 1 |
| t+12 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -37.3349 | -55.0559 | 0 | 1 |
| t+14 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -37.8911 | -55.4245 | 0 | 1 |
| t+16 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -36.8287 | -54.9264 | 0 | 1 |
| t+18 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -36.7231 | -54.64 | 0 | 1 |
| t+20 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -36.6291 | -54.4287 | 0 | 1 |
| t+22 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -36.7566 | -55.3579 | 0 | 1 |
| t+24 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -35.9184 | -55.1019 | 0 | 1 |
| t+26 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -35.7055 | -55.0097 | 0 | 1 |
| t+28 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -35.4987 | -54.9671 | 0 | 1 |
| t+30 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -32.8315 | -53.925 | 0 | 1 |
| t+32 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -33.1222 | -52.7591 | 0 | 1 |
| t+34 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -42.9221 | -55.4556 | 0 | 1 |
| t+36 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -42.7835 | -56.7981 | 0 | 1 |
| t+38 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -42.6793 | -57.1338 | 0 | 1 |
| t+40 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -42.738 | -56.8043 | 0 | 1 |
| t+42 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -42.7402 | -56.7017 | 0 | 1 |
| t+44 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -42.6998 | -56.7693 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[  188.670] [t23112] Perf find all (ms a frame, calls a frame): 0.123 ms, 0.32 calls in all: Willie_BP_C 0.044 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.024 (0.06), AI_BP_C 0.018 (0.06), UI_WIN_C 0.010 (0.03), BP_HalfSwordGameMode_C 0.007 (0.01), UI_DeathDoor_C 0.006 (0.03), UI_Lose_C 0.006 (0.03), UI_NextFIght_C 0.006 (0.03)
[  188.670] [t23112] Perf: 71.9 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.59 ms a frame, tick 0.34 (1 calls), before tick 0.15 (435 calls), after tick 0.05 (435 calls), pose 0.03 (435 calls), fingers 0.01 (435 calls), feet 0.01 (435 calls), finger copy 0.01 (435 calls), body hit 0.00 (64 calls); config reads 481 a frame; log 0 lines a frame, 0.005 ms
[  188.670] [t23112] Perf game thread: 6.73 ms CPU a frame (48% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[  144.015] [t23112] Script: hsvr.player_dismember: Dismember Function Initiate(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  144.127] [t23112] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  144.127] [t23112] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 945 490 11
[  144.127] [t23112] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 937 494 93; his calf_r at 939 498 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 939 498 55 (38 cm from the stump)
[  144.127] [t23112] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[  144.128] [t23112] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[  144.128] [t23112] Cut watch: Blood_BP_P4_C_2147479808 on his mesh:calf_r at 937 496 40, 54 cm from the stump
[  144.128] [t23112] Cut watch: Blood_BP_P4_C_2147479801 on cut-off copy:calf_r at 937 496 40, 54 cm from the stump
[  144.128] [t23112] Cut watch: RunningBlood_BP_C_2147479802 on his mesh:calf_r at 937 496 40, 54 cm from the stump
[  144.128] [t23112] Cut watch: RunningBlood_BP_C_2147479796 on cut-off copy:calf_r at 937 496 40, 54 cm from the stump
[  144.134] [t23112] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
[  144.134] [t23112] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[  144.134] [t23112] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[  144.191] [t23112] Injury: the game has him Fallen 0.1 s after his legs gave way
[  146.151] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.83; DOWN (legs gave way: the game's body until it has him up)
[  148.158] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.79; DOWN (legs gave way: the game's body until it has him up)
[  150.168] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[  152.182] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  154.196] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  156.203] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  158.211] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  160.212] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  162.225] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  164.226] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  166.234] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  168.244] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  170.245] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  172.259] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  174.261] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  176.274] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  178.285] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  180.295] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  182.298] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  184.311] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  186.311] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  188.316] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r6_vr_thigh_cut_1

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 0.1 | 100 | 0.658769 | 0.989125 | 0 | 100 | -37.7566 | -35.7459 | 0 | 1 |
| t+2 s | 1 | 0.1 | 100 | 0.108068 | 0.524901 | 0 | 100 | -66.993 | -62.1122 | 0 | 1 |
| t+4 s | 1 | 0.1 | 100 | 0.0267708 | 0.311355 | 0 | 100 | -66.8865 | -64.8381 | 0 | 1 |
| t+6 s | 1 | 0.1 | 100 | 0.0147903 | 0.261468 | 0 | 100 | -66.846 | -64.8399 | 0 | 1 |
| t+8 s | 1 | 0.1 | 100 | 0.0130463 | 0.251977 | 0 | 100 | -66.7618 | -64.832 | 0 | 1 |
| t+10 s | 1 | 0.1 | 100 | 0.01275 | 0.250294 | 0 | 100 | -66.7483 | -64.8357 | 0 | 1 |
| t+12 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.7392 | -64.8164 | 0 | 1 |
| t+14 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.7275 | -64.8128 | 0 | 1 |
| t+16 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.663 | -64.8033 | 0 | 1 |
| t+18 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.6117 | -64.776 | 0 | 1 |
| t+20 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.6078 | -64.7684 | 0 | 1 |
| t+22 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.6017 | -64.7651 | 0 | 1 |
| t+24 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.5859 | -64.758 | 0 | 1 |
| t+26 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.5396 | -64.7507 | 0 | 1 |
| t+28 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.5066 | -64.7445 | 0 | 1 |
| t+30 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.4938 | -64.7447 | 0 | 1 |
| t+32 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.4916 | -64.7435 | 0 | 1 |
| t+34 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.4773 | -64.7452 | 0 | 1 |
| t+36 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -61.9529 | -65.6478 | 0 | 1 |
| t+38 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -61.9532 | -65.6484 | 0 | 1 |
| t+40 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -61.9544 | -65.6484 | 0 | 1 |
| t+42 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -61.9547 | -65.6484 | 0 | 1 |
| t+44 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -61.9553 | -65.6484 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[  247.830] [t23112] Perf find all (ms a frame, calls a frame): 0.079 ms, 0.31 calls in all: Willie_BP_C 0.026 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.015 (0.05), AI_BP_C 0.010 (0.06), UI_WIN_C 0.009 (0.03), UI_NextFIght_C 0.005 (0.03), UI_Lose_C 0.005 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.004 (0.01)
[  247.830] [t23112] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.48 ms a frame, tick 0.25 (1 calls), before tick 0.13 (461 calls), after tick 0.04 (461 calls), pose 0.03 (461 calls), fingers 0.01 (461 calls), feet 0.01 (461 calls), finger copy 0.01 (461 calls), body hit 0.00 (90 calls); config reads 507 a frame; log 0 lines a frame, 0.004 ms
[  247.830] [t23112] Perf game thread: 6.51 ms CPU a frame (47% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[  203.178] [t23112] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  203.291] [t23112] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  203.291] [t23112] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 442 11
[  203.291] [t23112] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 722 442 95; his thigh_l at 731 443 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 731 443 93 (9 cm from the stump)
[  203.291] [t23112] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[  203.292] [t23112] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[  203.292] [t23112] Cut watch: Blood_BP_P4_C_2147478888 on his mesh:thigh_l at 731 451 70, 28 cm from the stump
[  203.292] [t23112] Cut watch: Blood_BP_P4_C_2147478880 on cut-off copy:thigh_l at 731 451 70, 28 cm from the stump
[  203.292] [t23112] Cut watch: RunningBlood_BP_C_2147478882 on his mesh:thigh_l at 731 451 70, 28 cm from the stump
[  203.292] [t23112] Cut watch: RunningBlood_BP_C_2147478881 on his mesh:thigh_l at 734 448 69, 29 cm from the stump
[  203.292] [t23112] Cut watch: RunningBlood_BP_C_2147478875 on cut-off copy:thigh_l at 731 451 70, 28 cm from the stump
[  203.298] [t23112] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.99, Leg R Tonus 0.99)
[  203.298] [t23112] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[  203.298] [t23112] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[  203.654] [t23112] Injury: the game has him Fallen 0.4 s after his legs gave way
[  205.308] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.82; DOWN (legs gave way: the game's body until it has him up)
[  207.319] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.79; DOWN (legs gave way: the game's body until it has him up)
[  209.333] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[  211.339] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  213.343] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  215.348] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  217.349] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  219.351] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  221.364] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  223.369] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  225.376] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  227.386] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  229.400] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  231.410] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  233.424] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  235.430] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  237.434] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  239.446] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  241.447] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  243.460] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  245.460] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  247.473] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r6_vr_thigh_cut_2

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 0.1 | 100 | 0.662998 | 0.978037 | 0 | 100 | -27.2526 | -70.1475 | 0 | 1 |
| t+2 s | 0 | 0.1 | 100 | 0.131433 | 0.973418 | 0 | 99.8853 | -41.6554 | -79.9773 | 0 | 1 |
| t+4 s | 0 | 0.1 | 100 | 0.0603822 | 0.970458 | 0 | 92.9532 | -58.9051 | -77.5719 | 0 | 1 |
| t+6 s | 0 | 0.1 | 100 | 0.0518656 | 0.988404 | 0 | 80.6824 | -35.5735 | -82.4607 | 0 | 1 |
| t+8 s | 0 | 0.1 | 100 | 0.0501856 | 0.981824 | 0 | 71.1876 | -57.2194 | -77.9174 | 0 | 1 |
| t+10 s | 0 | 0.1 | 100 | 0.0418707 | 0.822351 | 0 | 63.4006 | -53.2499 | -72.4906 | 0 | 1 |
| t+12 s | 0 | 0.1 | 100 | 0.0459154 | 0.902852 | 0 | 77.2168 | 74.0524 | 16.389 | 1 | 0 |
| t+14 s | 0 | 0.1 | 100 | 0.0466476 | 0.939867 | 0 | 100 | 74.1418 | 16.3966 | 1 | 0 |
| t+16 s | 0 | 0.1 | 100 | 0.0426374 | 0.870685 | 0 | 100 | 74.2158 | 16.3966 | 1 | 0 |
| t+18 s | 0 | 0.1 | 100 | 0.0396401 | 0.805868 | 0 | 100 | 74.2815 | 16.3966 | 1 | 0 |
| t+20 s | 0 | 0.1 | 100 | 0.0411446 | 0.812755 | 0 | 100 | 74.3456 | 16.3966 | 1 | 0 |
| t+22 s | 0 | 0.1 | 100 | 0.0381541 | 0.774011 | 0 | 100 | 74.3633 | 16.3966 | 1 | 0 |
| t+24 s | 0 | 0.1 | 100 | 0.0352845 | 0.71892 | 0 | 100 | 74.3627 | 16.3966 | 1 | 0 |
| t+26 s | 0 | 0.1 | 100 | 0.0322605 | 0.661615 | 0 | 100 | 74.3621 | 16.3966 | 1 | 0 |
| t+28 s | 0 | 0.1 | 100 | 0.0329559 | 0.66052 | 0 | 100 | 74.4081 | 16.3966 | 1 | 0 |
| t+30 s | 0 | 0.1 | 100 | 0.0293295 | 0.606497 | 0 | 100 | 75.1868 | 16.3966 | 1 | 0 |
| t+32 s | 0 | 0.1 | 100 | 0.0258803 | 0.540202 | 0 | 100 | 75.1867 | 16.3966 | 1 | 0 |
| t+34 s | 0 | 0.1 | 100 | 0.0224329 | 0.472776 | 0 | 100 | 75.1865 | 16.3966 | 1 | 0 |
| t+36 s | 0 | 0.1 | 100 | 0.00904983 | 0.189604 | 0 | 100 | 75.1785 | 16.3966 | 1 | 0 |
| t+38 s | 0 | 0.1 | 100 | 0.00121845 | 0.025528 | 0 | 100 | 75.1766 | 16.3966 | 1 | 0 |
| t+40 s | 0 | 0.1 | 100 | 0.000162601 | 0.00340669 | 0 | 100 | 75.1767 | 16.3966 | 1 | 0 |
| t+42 s | 0 | 0.1 | 100 | 0 | 0.000453552 | 0 | 100 | 75.1765 | 16.3966 | 1 | 0 |
| t+44 s | 0 | 0.1 | 100 | 0 | 0 | 0 | 100 | 75.1764 | 16.3966 | 1 | 0 |

FAILED expects: 2
```
[  306.628] [t23112] EXPECT FAIL: var:Fallen = 1 (is 0) - still down at t+44 like flat
[  306.725] [t23112] EXPECT FAIL: posed = 0 (is 1) - not posed while down
```

fps (results.csv min_fps above); last Perf lines:
```
[  306.683] [t23112] Perf find all (ms a frame, calls a frame): 0.161 ms, 0.56 calls in all: Willie_BP_C 0.041 (0.15), StaticMeshComponent 0.027 (0.06), AI_BP_C 0.019 (0.06), UI_Dialog_Widget_Fencer_FreeMode_C 0.016 (0.06), Blood_BP_P4_C 0.015 (0.06), UI_WIN_C 0.010 (0.03), RunningBlood_BP_C 0.010 (0.06), BP_HalfSwordGameMode_C 0.006 (0.01), UI_NextFIght_C 0.006 (0.03), UI_Lose_C 0.005 (0.03), UI_DeathDoor_C 0.005 (0.03)
[  306.683] [t23112] Perf: 71.9 fps (frame 13.9 ms mean, 15 worst) over 2 s; mod 1.25 ms a frame, tick 0.25 (1 calls), before tick 0.16 (626 calls), after tick 0.44 (626 calls), pose 0.33 (626 calls), fingers 0.01 (626 calls), feet 0.01 (626 calls), finger copy 0.02 (626 calls), body hit 0.02 (17 calls); config reads 113 a frame; log 1 lines a frame, 0.013 ms
[  306.683] [t23112] Perf game thread: 7.05 ms CPU a frame (51% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[  262.328] [t23112] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  262.447] [t23112] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  262.447] [t23112] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 460 477 11
[  262.447] [t23112] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 460 477 95; his thigh_l at 467 482 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 467 482 93 (9 cm from the stump)
[  262.447] [t23112] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.87, ball_r 0.87, neck_01 0.82, neck_02 0.82, head 1.00, 
[  262.448] [t23112] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[  262.448] [t23112] Cut watch: Blood_BP_P4_C_2147477758 on his mesh:thigh_l at 464 489 70, 28 cm from the stump
[  262.448] [t23112] Cut watch: Blood_BP_P4_C_2147477751 on cut-off copy:thigh_l at 464 489 70, 28 cm from the stump
[  262.448] [t23112] Cut watch: RunningBlood_BP_C_2147477752 on his mesh:thigh_l at 464 489 70, 28 cm from the stump
[  262.448] [t23112] Cut watch: RunningBlood_BP_C_2147477746 on cut-off copy:thigh_l at 464 489 70, 28 cm from the stump
[  262.453] [t23112] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.97, Leg R Tonus 0.97)
[  262.453] [t23112] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[  262.453] [t23112] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[  264.461] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.88; DOWN (legs gave way: the game's body until it has him up)
[  266.461] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.91; DOWN (legs gave way: the game's body until it has him up)
[  268.467] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.92; DOWN (legs gave way: the game's body until it has him up)
[  270.485] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.91; DOWN (legs gave way: the game's body until it has him up)
[  272.494] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.88; DOWN (legs gave way: the game's body until it has him up)
[  274.464] [t23112] Injury: legs down over after 12.0 s: the game's body held him (never Fallen); Get Up Rate 0.00, Stamina 70, Leg L Tonus 0.04, Leg R Tonus 0.87
[  274.464] [t23112] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.90; standing
[  274.464] [t23112] Injury: he is up from his legs giving way after 12.0 s: physics off, posed from the headset again (capsule moved 654 cm while down; pelvis was 72 cm from it)
[  276.474] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[  278.485] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.90; standing
[  280.500] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
[  282.512] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
[  284.513] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.88; standing
[  286.526] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.88; standing
[  288.527] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.87; standing
[  290.540] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.86; standing
[  292.541] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.86; standing
[  294.541] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.84; standing
[  296.545] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.83; standing
[  298.557] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; standing
[  300.567] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.71; standing
[  302.576] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[  304.588] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[  306.592] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
```

## r6_vr_thigh_cut_2-fresh

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 0.1 | 100 | 0.654469 | 0.895206 | 0 | 100 | -32.1071 | -62.1033 | 0 | 1 |
| t+2 s | 1 | 0.1 | 100 | 0.105429 | 0.472533 | 0 | 100 | -35.8287 | -54.3399 | 0 | 1 |
| t+4 s | 1 | 0.1 | 100 | 0.0260782 | 0.298264 | 0 | 100 | -34.3857 | -53.4078 | 0 | 1 |
| t+6 s | 1 | 0.1 | 100 | 0.014653 | 0.258903 | 0 | 100 | -37.6878 | -52.6138 | 0 | 1 |
| t+8 s | 1 | 0.1 | 100 | 0.013021 | 0.251518 | 0 | 100 | -38.2148 | -52.7313 | 0 | 1 |
| t+10 s | 1 | 0.1 | 100 | 0.01275 | 0.25022 | 0 | 100 | -38.2376 | -52.7566 | 0 | 1 |
| t+12 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -38.2858 | -52.7574 | 0 | 1 |
| t+14 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -38.3505 | -52.7568 | 0 | 1 |
| t+16 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -38.3022 | -52.752 | 0 | 1 |
| t+18 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -38.1885 | -52.7406 | 0 | 1 |
| t+20 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -38.0994 | -52.755 | 0 | 1 |
| t+22 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -38.1434 | -52.7527 | 0 | 1 |
| t+24 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -38.2207 | -52.7656 | 0 | 1 |
| t+26 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -38.2475 | -52.7614 | 0 | 1 |
| t+28 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -38.2503 | -52.7703 | 0 | 1 |
| t+30 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -30.8143 | -51.1631 | 0 | 1 |
| t+32 s | 0 | 0.1 | 100 | 0.0218468 | 0.431427 | 0 | 100 | -22.1511 | -60.2655 | 0 | 1 |
| t+34 s | 1 | 0.1 | 100 | 0.0216352 | 0.42315 | 0 | 100 | -65.5512 | -47.5952 | 0 | 1 |
| t+36 s | 1 | 0.1 | 100 | 0.0149897 | 0.293486 | 0 | 100 | -65.1146 | -47.909 | 0 | 1 |
| t+38 s | 1 | 0.1 | 100 | 0.0131893 | 0.258518 | 0 | 100 | -65.2042 | -47.9464 | 0 | 1 |
| t+40 s | 1 | 0.1 | 100 | 0.0127593 | 0.251498 | 0 | 100 | -65.3401 | -47.8599 | 0 | 1 |
| t+42 s | 1 | 0.1 | 100 | 0.01275 | 0.250221 | 0 | 100 | -65.3064 | -47.8143 | 0 | 1 |
| t+44 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -65.2718 | -48.158 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   68.635] [t45188] Perf find all (ms a frame, calls a frame): 0.051 ms, 0.28 calls in all: Willie_BP_C 0.017 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.011 (0.06), AI_BP_C 0.009 (0.05), UI_WIN_C 0.004 (0.02), UI_NextFIght_C 0.003 (0.02), UI_Lose_C 0.003 (0.02), UI_DeathDoor_C 0.003 (0.02), BP_HalfSwordGameMode_C 0.002 (0.01)
[   68.635] [t45188] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.32 ms a frame, tick 0.17 (1 calls), before tick 0.08 (439 calls), after tick 0.03 (439 calls), pose 0.02 (439 calls), fingers 0.01 (439 calls), feet 0.01 (439 calls), finger copy 0.01 (439 calls), body hit 0.00 (71 calls); config reads 484 a frame; log 0 lines a frame, 0.003 ms
[   68.635] [t45188] Perf game thread: 5.75 ms CPU a frame (41% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   24.161] [t45188] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   24.278] [t45188] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   24.278] [t45188] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 442 11
[   24.278] [t45188] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 722 442 95; his thigh_l at 725 434 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 725 434 93 (9 cm from the stump)
[   24.278] [t45188] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   24.279] [t45188] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   24.279] [t45188] Cut watch: Blood_BP_P4_C_2147481670 on his mesh:thigh_l at 732 434 70, 28 cm from the stump
[   24.279] [t45188] Cut watch: Blood_BP_P4_C_2147481663 on cut-off copy:thigh_l at 732 434 70, 28 cm from the stump
[   24.279] [t45188] Cut watch: RunningBlood_BP_C_2147481664 on his mesh:thigh_l at 732 434 70, 28 cm from the stump
[   24.279] [t45188] Cut watch: RunningBlood_BP_C_2147481658 on cut-off copy:thigh_l at 732 434 70, 28 cm from the stump
[   24.282] [t45188] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.96, Leg R Tonus 0.96)
[   24.282] [t45188] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[   24.282] [t45188] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   24.345] [t45188] Injury: the game has him Fallen 0.1 s after his legs gave way
[   26.289] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[   28.302] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   30.305] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   32.319] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   34.332] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   36.332] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   38.333] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   40.346] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   42.360] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   44.360] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   46.361] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   48.361] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   50.374] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   52.388] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   54.402] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   56.416] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[   58.416] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.82; DOWN (legs gave way: the game's body until it has him up)
[   60.416] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.79; DOWN (legs gave way: the game's body until it has him up)
[   62.430] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   64.444] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   66.458] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   68.471] [t45188] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r6_vr_thigh_cut_3

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 0.1 | 100 | 0.657109 | 0.931764 | 0 | 100 | -78.0166 | -34.6986 | 0 | 1 |
| t+2 s | 1 | 0.1 | 100 | 0.104529 | 0.45293 | 0 | 100 | -58.1777 | -65.4771 | 0 | 1 |
| t+4 s | 1 | 0.1 | 100 | 0.0257758 | 0.29212 | 0 | 100 | -53.8381 | -62.8448 | 0 | 1 |
| t+6 s | 1 | 0.1 | 100 | 0.0146123 | 0.25802 | 0 | 100 | -55.3251 | -63.6242 | 0 | 1 |
| t+8 s | 1 | 0.1 | 100 | 0.013015 | 0.251389 | 0 | 100 | -55.3724 | -63.6181 | 0 | 1 |
| t+10 s | 1 | 0.1 | 100 | 0.01275 | 0.250201 | 0 | 100 | -55.3796 | -63.6088 | 0 | 1 |
| t+12 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -55.4457 | -63.6077 | 0 | 1 |
| t+14 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -55.4445 | -63.6096 | 0 | 1 |
| t+16 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -55.3658 | -63.6131 | 0 | 1 |
| t+18 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -55.2763 | -63.6172 | 0 | 1 |
| t+20 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -55.2058 | -63.6209 | 0 | 1 |
| t+22 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -55.1591 | -63.6234 | 0 | 1 |
| t+24 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -55.1768 | -63.6231 | 0 | 1 |
| t+26 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -55.1515 | -63.625 | 0 | 1 |
| t+28 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -55.1437 | -63.6253 | 0 | 1 |
| t+30 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -42.1214 | -53.8243 | 0 | 1 |
| t+32 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -64.2378 | -62.028 | 0 | 1 |
| t+34 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -33.5302 | -67.138 | 0 | 1 |
| t+36 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -59.5925 | -63.4669 | 0 | 1 |
| t+38 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -58.7243 | -63.4008 | 0 | 1 |
| t+40 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -58.7106 | -63.3983 | 0 | 1 |
| t+42 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -58.7654 | -63.3996 | 0 | 1 |
| t+44 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -58.8197 | -63.401 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[  368.915] [t23112] Perf find all (ms a frame, calls a frame): 0.063 ms, 0.31 calls in all: Willie_BP_C 0.019 (0.08), AI_BP_C 0.012 (0.05), UI_Dialog_Widget_Fencer_FreeMode_C 0.010 (0.05), UI_WIN_C 0.008 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.003 (0.03), BP_HalfSwordGameMode_C 0.003 (0.01)
[  368.915] [t23112] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.38 ms a frame, tick 0.21 (1 calls), before tick 0.09 (424 calls), after tick 0.03 (424 calls), pose 0.02 (424 calls), fingers 0.01 (424 calls), feet 0.01 (424 calls), finger copy 0.01 (424 calls), body hit 0.00 (54 calls); config reads 470 a frame; log 0 lines a frame, 0.003 ms
[  368.915] [t23112] Perf game thread: 6.08 ms CPU a frame (44% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[  325.400] [t23112] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  325.517] [t23112] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[  325.518] [t23112] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 923 927 11
[  325.518] [t23112] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 923 927 95; his thigh_l at 926 936 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 926 936 93 (9 cm from the stump)
[  325.518] [t23112] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[  325.518] [t23112] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[  325.519] [t23112] Cut watch: Blood_BP_P4_C_2147476760 on his mesh:thigh_l at 920 940 70, 28 cm from the stump
[  325.519] [t23112] Cut watch: Blood_BP_P4_C_2147476753 on his mesh:thigh_l at 926 936 93, 9 cm from the stump
[  325.519] [t23112] Cut watch: RunningBlood_BP_C_2147476754 on his mesh:thigh_l at 920 940 70, 28 cm from the stump
[  325.519] [t23112] Cut watch: RunningBlood_BP_C_2147476748 on his mesh:thigh_l at 926 936 93, 9 cm from the stump
[  325.523] [t23112] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.97, Leg R Tonus 0.97)
[  325.523] [t23112] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[  325.523] [t23112] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[  325.559] [t23112] Injury: the game has him Fallen 0.0 s after his legs gave way
[  327.531] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[  329.531] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[  331.544] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[  333.558] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  335.559] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  337.559] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  339.572] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  341.573] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  343.580] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  345.580] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  347.593] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  349.602] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  351.614] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  353.627] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  355.628] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  357.642] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  359.642] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  361.655] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  363.656] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  365.668] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  367.669] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[  369.670] [t23112] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## Extra list (list-r6-extra.txt: r3_vr_legs_broken, r3_vr_legs_low2), suite-fyu1tc-r6x-2026-12-12T044138Z

## results.csv
```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
r3_vr_legs_broken,shared,1,1,253,0,pass,53,433 708,,71.9
r3_vr_legs_low2,shared,2,1,264,0,pass,53,460 477,,68.1
```

## r3_vr_legs_broken

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 0.182151 | 0.173961 | 0.55807 | 0.550319 | 0 | 100.005 | 35.2109 | -10.9034 | 0 | 1 |
| t+2 s | 0 | 42.0022 | 42.1449 | 0.386526 | 0.386829 | 0 | 100 | -3.92306 | -49.3458 | 0 | 1 |
| t+4 s | 0 | 65.2432 | 65.4242 | 0.455729 | 0.456233 | 0 | 100 | -9.80321 | -59.8331 | 0 | 1 |
| t+6 s | 0 | 94.2807 | 94.5027 | 0.506191 | 0.506382 | 0 | 100 | -9.95863 | -60.001 | 0 | 1 |
| t+8 s | 0 | 100 | 100 | 0.449354 | 0.44881 | 0 | 100 | -11.4973 | -61.449 | 0 | 1 |
| t+10 s | 0 | 100 | 100 | 0.194162 | 0.191465 | 0 | 100 | -16.4495 | -63.3346 | 0 | 1 |
| t+12 s | 1 | 100 | 100 | 0.313464 | 0.314174 | 0 | 100 | -51.646 | -69.3676 | 0 | 1 |
| t+14 s | 1 | 100 | 100 | 0.292591 | 0.292236 | 0 | 100 | -50.4293 | -69.9307 | 0 | 1 |
| t+16 s | 1 | 100 | 100 | 0.260118 | 0.260007 | 0 | 100 | -50.3355 | -69.931 | 0 | 1 |
| t+18 s | 1 | 100 | 100 | 0.251927 | 0.251905 | 0 | 100 | -50.3316 | -69.9313 | 0 | 1 |
| t+20 s | 1 | 100 | 100 | 0.250325 | 0.25032 | 0 | 100 | -50.3336 | -69.9314 | 0 | 1 |
| t+22 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -51.1261 | -69.9324 | 0 | 1 |
| t+24 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -52.148 | -69.9345 | 0 | 1 |
| t+26 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -52.9551 | -69.9364 | 0 | 1 |
| t+28 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -53.2917 | -69.938 | 0 | 1 |
| t+30 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -53.7116 | -69.9387 | 0 | 1 |
| t+32 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -53.793 | -69.939 | 0 | 1 |
| t+34 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -53.7863 | -69.939 | 0 | 1 |
| t+36 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -53.7422 | -69.9389 | 0 | 1 |
| t+38 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -53.6507 | -69.9387 | 0 | 1 |
| t+40 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -53.4923 | -69.9384 | 0 | 1 |
| t+42 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -53.2594 | -69.9381 | 0 | 1 |
| t+44 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -53.0095 | -69.9376 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   67.716] [t24572] Perf find all (ms a frame, calls a frame): 0.080 ms, 0.32 calls in all: Willie_BP_C 0.025 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.017 (0.06), AI_BP_C 0.010 (0.06), UI_WIN_C 0.008 (0.03), UI_NextFIght_C 0.005 (0.03), UI_Lose_C 0.005 (0.03), UI_DeathDoor_C 0.005 (0.03), BP_HalfSwordGameMode_C 0.005 (0.01)
[   67.716] [t24572] Perf: 71.9 fps (frame 13.9 ms mean, 15 worst) over 2 s; mod 0.41 ms a frame, tick 0.23 (1 calls), before tick 0.10 (424 calls), after tick 0.04 (424 calls), pose 0.02 (424 calls), fingers 0.01 (424 calls), feet 0.01 (424 calls), finger copy 0.01 (424 calls), body hit 0.00 (86 calls); config reads 469 a frame; log 0 lines a frame, 0.003 ms
[   67.716] [t24572] Perf game thread: 5.97 ms CPU a frame (43% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   24.186] [t24572] Script: hsvr.player_event Break Leg L called
[   24.186] [t24572] Script: hsvr.player_event Break Leg R called
[   24.190] [t24572] Injury: legs give way (both legs broken/dislocated ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.95, Leg R Tonus 0.95)
[   24.190] [t24572] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 1, broken 1, dislocated 0), right leg OUT (health 1, broken 1, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   24.190] [t24572] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   24.884] [t24572] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 25, broken 0, dislocated 0), right leg ok (health 25, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   26.898] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 44, broken 0, dislocated 0), right leg ok (health 44, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   28.912] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 68, broken 0, dislocated 0), right leg ok (health 68, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   30.912] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 98, broken 0, dislocated 0), right leg ok (health 98, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   32.925] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   34.926] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   35.329] [t24572] Injury: the game has him Fallen 11.1 s after his legs gave way
[   36.939] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   38.954] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   40.954] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   42.954] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   44.954] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   46.954] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   48.968] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   50.981] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   52.982] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   54.995] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   56.996] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   58.996] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   61.009] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   63.023] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   65.025] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   67.027] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   69.040] [t24572] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
```

## r3_vr_legs_low2

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 5.2127 | 4.41556 | 0.606863 | 0.660812 | 0 | 100 | 75.0636 | 16.3966 | 1 | 0 |
| t+2 s | 0 | 21.4202 | 20.7457 | 0.261238 | 0.261523 | 0 | 100 | 75.065 | 16.3966 | 1 | 0 |
| t+4 s | 0 | 38.0317 | 37.2425 | 0.353067 | 0.346332 | 0 | 100 | 75.0644 | 16.3966 | 1 | 0 |
| t+6 s | 0 | 55.7905 | 55.0041 | 0.504124 | 0.496633 | 0 | 100 | 75.0643 | 16.3966 | 1 | 0 |
| t+8 s | 0 | 73.9086 | 73.1245 | 0.668585 | 0.661074 | 0 | 100 | 75.0644 | 16.3966 | 1 | 0 |
| t+10 s | 0 | 92.3019 | 91.5193 | 0.836341 | 0.828891 | 0 | 100 | 75.0645 | 16.3966 | 1 | 0 |
| t+12 s | 0 | 100 | 100 | 0.926539 | 0.925156 | 0 | 100 | 75.0645 | 16.3966 | 1 | 0 |
| t+14 s | 0 | 100 | 100 | 0.936021 | 0.935818 | 0 | 100 | 75.0645 | 16.3966 | 1 | 0 |
| t+16 s | 0 | 100 | 100 | 0.94096 | 0.941574 | 0 | 100 | 75.0645 | 16.3966 | 1 | 0 |
| t+18 s | 0 | 100 | 100 | 0.986602 | 0.986644 | 0 | 100 | 75.0645 | 16.3966 | 1 | 0 |
| t+20 s | 0 | 100 | 100 | 0.977765 | 0.977689 | 0 | 100 | 75.0645 | 16.3966 | 1 | 0 |
| t+22 s | 0 | 100 | 100 | 0.967825 | 0.967763 | 0 | 100 | 75.0645 | 16.3966 | 1 | 0 |
| t+24 s | 0 | 100 | 100 | 0.959596 | 0.959545 | 0 | 100 | 75.0645 | 16.3966 | 1 | 0 |
| t+26 s | 0 | 100 | 100 | 0.98806 | 0.988162 | 0 | 100 | 75.0645 | 16.3966 | 1 | 0 |
| t+28 s | 0 | 100 | 100 | 0.982472 | 0.982389 | 0 | 100 | 75.0645 | 16.3966 | 1 | 0 |
| t+30 s | 0 | 100 | 100 | 0.971665 | 0.971597 | 0 | 100 | 75.0645 | 16.3966 | 1 | 0 |
| t+32 s | 0 | 100 | 100 | 0.962723 | 0.962667 | 0 | 100 | 75.0645 | 16.3966 | 1 | 0 |
| t+34 s | 0 | 100 | 100 | 0.957662 | 0.957629 | 0 | 100 | 75.0635 | 16.3966 | 1 | 0 |
| t+36 s | 0 | 100 | 100 | 0.952073 | 0.952033 | 0 | 100 | 75.064 | 16.3966 | 1 | 0 |
| t+38 s | 0 | 100 | 100 | 0.946655 | 0.94662 | 0 | 100 | 75.0641 | 16.3966 | 1 | 0 |
| t+40 s | 0 | 100 | 100 | 0.942067 | 0.942038 | 0 | 100 | 75.0642 | 16.3966 | 1 | 0 |
| t+42 s | 0 | 100 | 100 | 0.984964 | 0.985087 | 0 | 100 | 75.0642 | 16.3966 | 1 | 0 |
| t+44 s | 0 | 100 | 100 | 0.981032 | 0.980951 | 0 | 100 | 75.0642 | 16.3966 | 1 | 0 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   68.987] [t53820] Perf find all (ms a frame, calls a frame): 0.118 ms, 0.56 calls in all: Willie_BP_C 0.035 (0.15), StaticMeshComponent 0.025 (0.06), UI_Dialog_Widget_Fencer_FreeMode_C 0.012 (0.06), AI_BP_C 0.009 (0.06), Blood_BP_P4_C 0.008 (0.06), RunningBlood_BP_C 0.008 (0.06), UI_WIN_C 0.006 (0.03), UI_Lose_C 0.005 (0.03), UI_DeathDoor_C 0.004 (0.03), UI_NextFIght_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.003 (0.01)
[   68.987] [t53820] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.89 ms a frame, tick 0.18 (1 calls), before tick 0.12 (604 calls), after tick 0.34 (604 calls), pose 0.21 (604 calls), fingers 0.01 (604 calls), feet 0.01 (604 calls), finger copy 0.02 (604 calls), body hit 0.00 (12 calls); config reads 106 a frame; log 1 lines a frame, 0.008 ms
[   68.987] [t53820] Perf game thread: 5.21 ms CPU a frame (37% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   25.455] [t53820] Script: hsvr.pawn_set Leg_L Health = 1 (set)
[   25.459] [t53820] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 1, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   25.566] [t53820] Script: hsvr.pawn_set Leg_R Health = 1 (set)
[   25.570] [t53820] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 2, broken 0, dislocated 0), right leg OUT (health 1, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
[   27.577] [t53820] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 18, broken 0, dislocated 0), right leg OUT (health 17, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
[   28.384] [t53820] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 25, broken 0, dislocated 0), right leg OUT (health 24, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   28.480] [t53820] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 26, broken 0, dislocated 0), right leg ok (health 25, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
```
