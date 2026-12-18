# fyu1tc round 5: rebuild with pavise merge, quick check, INSTALLED

Built commit **937734dd** (branch claude/project-thread-fyu1tc), main.dll SHA1 **F26D6D9E** (F26D6D9E10B03E1214AF81E42F9BAAC6B15785E6). Test copy C:\HalfSword\VR\tests\fyu1tc, tools\pctest\run-suite.ps1 -Copy, list tools\pctest\cases\leg-injury\list-r5-quick.txt.
Raw results: HSVR-Private\fyu1tc\round-5\ (copy of suite-fyu1tc-r5-2026-12-12T042431Z).

## Install (done 2026-12-12)

- Gate: round 4's four VR cases passed (r3_vr_thigh_cut on its fresh re-run); this round's quick check r3_vr_calf_cut 256 pass 0 fail, r3_vr_legs_low2 264 pass 0 fail (both SLOW, 12.8 / 27.5 fps min, other sessions' test games running at the same time). Half Sword was not running.
- Installed main.dll before: 4A9D8FB74E15B8E7A5ED7D09DE6EC5EBD01B1DDE (as expected). New main.dll: **F26D6D9E**10B03E1214AF81E42F9BAAC6B15785E6, CRC32 631A351E (built at 937734dd).
- Backup: HSVR-Private\backup-2026-12-12T042820Z-install-fyu1tc-937734dd (main.dll 4A9D8FB7, HalfSwordVR.ini 56F56286, GameProgress.sav 40C95474).
- HalfSwordVR.ini 56F56286 -> 06A12C2D. Diff (only these): removed `; 1 = both legs bad: no walking and you fall over until a leg recovers.`, `injury_two_legs_fall=1`, `; 1 = a broken back counts as both legs (the game drops both legs' strength).`, `injury_back_broken_falls=1`; added `injury_leg_collapse=1`, `injury_fall_wait_s=12` after injury_one_leg_speed=0.7.
- Known issue carried in (round 4): sometimes he gets back up on a cut-off leg after 0.5-2.4 s because Fallen blips 1 -> 0 while he is still falling (Get Up Rate 0). Capsule can wander 8-12 m while he is down.
## results.csv
```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
r3_vr_calf_cut,shared,1,1,256,0,SLOW,53,722 1001,,12.8
r3_vr_legs_low2,shared,2,1,264,0,SLOW,53,482 958,,27.5
```

## r3_vr_calf_cut

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 100 | 0.1 | 0.954403 | 0.660206 | 0 | 100 | -41.1941 | -68.2447 | 0 | 1 |
| t+2 s | 1 | 100 | 0.1 | 0.484406 | 0.106006 | 0 | 100 | -24.6126 | -61.9944 | 0 | 1 |
| t+4 s | 1 | 100 | 0.1 | 0.300133 | 0.0261659 | 0 | 100 | -26.3099 | -63.3323 | 0 | 1 |
| t+6 s | 1 | 100 | 0.1 | 0.259139 | 0.0146527 | 0 | 100 | -26.7871 | -64.3556 | 0 | 1 |
| t+8 s | 1 | 100 | 0.1 | 0.251557 | 0.0130215 | 0 | 100 | -27.2807 | -64.646 | 0 | 1 |
| t+10 s | 1 | 100 | 0.1 | 0.250226 | 0.01275 | 0 | 100 | -27.2572 | -64.7068 | 0 | 1 |
| t+12 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -27.2371 | -64.6847 | 0 | 1 |
| t+14 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -27.1852 | -64.5926 | 0 | 1 |
| t+16 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -27.2495 | -64.5612 | 0 | 1 |
| t+18 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -27.4658 | -64.5785 | 0 | 1 |
| t+20 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -27.4333 | -64.5692 | 0 | 1 |
| t+22 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -27.8146 | -64.6405 | 0 | 1 |
| t+24 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -27.7974 | -64.664 | 0 | 1 |
| t+26 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -27.9033 | -64.6371 | 0 | 1 |
| t+28 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -27.9651 | -64.6916 | 0 | 1 |
| t+30 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -28.0085 | -64.723 | 0 | 1 |
| t+32 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -28.0157 | -64.6803 | 0 | 1 |
| t+34 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -35.5371 | -63.4216 | 0 | 1 |
| t+36 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -35.3882 | -63.8287 | 0 | 1 |
| t+38 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -35.351 | -63.4802 | 0 | 1 |
| t+40 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -35.5458 | -63.7164 | 0 | 1 |
| t+42 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -35.832 | -63.804 | 0 | 1 |
| t+44 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -36.0584 | -63.8775 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   72.987] [t35788] Perf: game has 79413 objects, 841 actors, 2 Willies, 12 weapons, 2 AIs, 82 decals, 1635 primitives (198 simulating, 2 of them skeletal); counted in 5.5 ms (once a minute)
[   72.987] [t35788] Perf: 36.0 fps (frame 27.8 ms mean, 126 worst) over 2 s; mod 1.04 ms a frame, tick 0.69 (1 calls), before tick 0.21 (596 calls), after tick 0.06 (596 calls), pose 0.04 (596 calls), fingers 0.01 (596 calls), feet 0.01 (596 calls), finger copy 0.01 (596 calls), body hit 0.00 (212 calls); config reads 641 a frame; log 1 lines a frame, 0.017 ms
[   72.987] [t35788] Perf game thread: 8.46 ms CPU a frame (30% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   27.646] [t35788] Script: hsvr.player_dismember: Dismember Function Initiate(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   27.772] [t35788] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   27.773] [t35788] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 722 1001 11
[   27.773] [t35788] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 731 1002 93; his calf_r at 730 997 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 730 997 55 (38 cm from the stump)
[   27.773] [t35788] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.87, ball_r HIDDEN 0.87, neck_01 0.82, neck_02 0.82, head 1.00, 
[   27.774] [t35788] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   27.774] [t35788] Cut watch: Blood_BP_P4_C_2147481717 on his mesh:calf_r at 732 1000 40, 54 cm from the stump
[   27.774] [t35788] Cut watch: Blood_BP_P4_C_2147481710 on his mesh:calf_r at 730 997 55, 38 cm from the stump
[   27.774] [t35788] Cut watch: RunningBlood_BP_C_2147481711 on his mesh:calf_r at 732 1000 40, 54 cm from the stump
[   27.774] [t35788] Cut watch: RunningBlood_BP_C_2147481705 on his mesh:calf_r at 730 997 55, 38 cm from the stump
[   27.780] [t35788] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.99, Leg R Tonus 0.99)
[   27.780] [t35788] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[   27.780] [t35788] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   27.848] [t35788] Injury: the game has him Fallen 0.1 s after his legs gave way
[   29.783] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[   31.794] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.79; DOWN (legs gave way: the game's body until it has him up)
[   33.802] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   35.808] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   37.819] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   39.923] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   41.933] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   43.979] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   46.045] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   48.048] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   50.062] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   52.075] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   54.106] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   56.124] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   58.144] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   60.181] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   62.193] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   64.209] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   66.220] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   68.220] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   70.222] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   72.233] [t35788] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r3_vr_legs_low2

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 3.30234 | 2.6517 | 0.588594 | 0.643073 | 0 | 100 | 75.0805 | 16.3966 | 1 | 0 |
| t+2 s | 0 | 13.5082 | 12.9904 | 0.204286 | 0.20777 | 0 | 100 | 75.079 | 16.3966 | 1 | 0 |
| t+4 s | 0 | 23.1907 | 22.7026 | 0.239684 | 0.23463 | 0 | 100 | 75.0822 | 16.3966 | 1 | 0 |
| t+6 s | 0 | 33.6297 | 32.979 | 0.32496 | 0.320109 | 0 | 100 | 75.077 | 16.3966 | 1 | 0 |
| t+8 s | 0 | 45.1512 | 44.6219 | 0.437387 | 0.43106 | 0 | 100 | 75.0786 | 16.3966 | 1 | 0 |
| t+10 s | 0 | 57.8255 | 57.1748 | 0.558372 | 0.553497 | 0 | 100 | 75.0781 | 16.3966 | 1 | 0 |
| t+12 s | 0 | 71.3389 | 70.8111 | 0.685428 | 0.679067 | 0 | 100 | 75.0773 | 16.3966 | 1 | 0 |
| t+14 s | 0 | 83.8543 | 83.3498 | 0.801753 | 0.795463 | 0 | 100 | 75.0782 | 16.3966 | 1 | 0 |
| t+16 s | 0 | 96.4659 | 95.9473 | 0.908185 | 0.902978 | 0 | 100 | 75.0803 | 16.3966 | 1 | 0 |
| t+18 s | 0 | 100 | 100 | 0.9446 | 0.943997 | 0 | 100 | 75.0803 | 16.3966 | 1 | 0 |
| t+20 s | 0 | 100 | 100 | 0.945038 | 0.944915 | 0 | 100 | 75.0783 | 16.3966 | 1 | 0 |
| t+22 s | 0 | 100 | 100 | 0.941422 | 0.941373 | 0 | 100 | 75.0773 | 16.3966 | 1 | 0 |
| t+24 s | 0 | 100 | 100 | 0.940745 | 0.942206 | 0 | 100 | 75.0786 | 16.3966 | 1 | 0 |
| t+26 s | 0 | 100 | 100 | 0.987656 | 0.987692 | 0 | 100 | 75.0787 | 16.3966 | 1 | 0 |
| t+28 s | 0 | 100 | 100 | 0.982793 | 0.982726 | 0 | 100 | 75.0772 | 16.3966 | 1 | 0 |
| t+30 s | 0 | 100 | 100 | 0.972884 | 0.972817 | 0 | 100 | 75.0794 | 16.3966 | 1 | 0 |
| t+32 s | 0 | 100 | 100 | 0.963884 | 0.963826 | 0 | 100 | 75.0793 | 16.3966 | 1 | 0 |
| t+34 s | 0 | 100 | 100 | 0.986573 | 0.986721 | 0 | 100 | 75.0905 | 16.3966 | 1 | 0 |
| t+36 s | 0 | 100 | 100 | 0.987921 | 0.987808 | 0 | 100 | 75.0929 | 16.3966 | 1 | 0 |
| t+38 s | 0 | 100 | 100 | 0.977977 | 0.977776 | 0 | 100 | 75.0968 | 16.3966 | 1 | 0 |
| t+40 s | 0 | 100 | 100 | 0.968097 | 0.968015 | 0 | 100 | 75.0913 | 16.3966 | 1 | 0 |
| t+42 s | 0 | 100 | 100 | 0.959816 | 0.959759 | 0 | 100 | 75.0898 | 16.3966 | 1 | 0 |
| t+44 s | 0 | 100 | 100 | 0.952935 | 0.952877 | 0 | 100 | 75.0908 | 16.3966 | 1 | 0 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[  112.367] [t43308] Perf find all (ms a frame, calls a frame): 0.235 ms, 0.64 calls in all: Willie_BP_C 0.061 (0.18), StaticMeshComponent 0.036 (0.06), RunningBlood_BP_C 0.032 (0.06), UI_Dialog_Widget_Fencer_FreeMode_C 0.026 (0.06), UI_WIN_C 0.019 (0.03), Blood_BP_P4_C 0.017 (0.06), AI_BP_C 0.013 (0.06), UI_NextFIght_C 0.010 (0.03), UI_Lose_C 0.008 (0.03), BP_HalfSwordGameMode_C 0.007 (0.02), UI_DeathDoor_C 0.007 (0.03)
[  112.367] [t43308] Perf: 58.0 fps (frame 17.3 ms mean, 28 worst) over 2 s; mod 1.83 ms a frame, tick 0.41 (1 calls), before tick 0.27 (610 calls), after tick 0.76 (610 calls), pose 0.34 (610 calls), fingers 0.01 (610 calls), feet 0.01 (610 calls), finger copy 0.02 (610 calls), body hit 0.00 (16 calls); config reads 106 a frame; log 1 lines a frame, 0.013 ms
[  112.367] [t43308] Perf game thread: 8.62 ms CPU a frame (50% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   67.521] [t43308] Script: hsvr.pawn_set Leg_L Health = 1 (set)
[   67.530] [t43308] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 1, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   67.642] [t43308] Script: hsvr.pawn_set Leg_R Health = 1 (set)
[   67.650] [t43308] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 2, broken 0, dislocated 0), right leg OUT (health 1, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
[   69.665] [t43308] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 11, broken 0, dislocated 0), right leg OUT (health 11, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
[   71.682] [t43308] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 22, broken 0, dislocated 0), right leg OUT (health 21, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
[   72.394] [t43308] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 25, broken 0, dislocated 0), right leg OUT (health 24, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   72.492] [t43308] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 26, broken 0, dislocated 0), right leg ok (health 25, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
```
