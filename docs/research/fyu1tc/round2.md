# fyu1tc round 2: leg injuries, flat vs VR (measurement, nothing installed)

Built commit **b8b2c0de** (branch claude/project-thread-fyu1tc), main.dll SHA1 **9C0CB049** (9C0CB049690D1247427AADE1942DC5DA93CF0851). Test copy C:\HalfSword\VR\tests\fyu1tc, tools\pctest\run-suite.ps1 -Copy, list tools\pctest\cases\leg-injury\list.txt.
Raw results: HSVR-Private\fyu1tc\round-2\ (copy of suite-fyu1tc-r2-2026-12-11T144733Z).

## What it shows (sampled t+0/2/4/8/14/20/30/44 s; full tables below)

- **Flat cuts drop him.** flat_calf_cut (part 10, right): leg_tonus_r 0.64 -> 0.06 at t+4, Fallen=1 from t+8, head_z 42.9 -> -67. flat_thigh_cut (part 12, left): tonus_l -> 0.04 at t+4, Fallen=1 from t+4, head_z 49.8 -> -61. Both stay down to t+44 (tonus settles 0.01275 cut leg / 0.25 other leg; cut leg health stays 0.1).
- **VR cuts do not.** vr_calf_cut / vr_thigh_cut: same tonus fall (cut leg ~0.04-0.05), but Fallen=0, posed=1 and head_z stays 73-75 all 44 s; inj_leg_l/inj_leg_r=1 is set, inj_down stays 0. The mod's posed body ignores the game's leg tonus.
- **Break Leg L heals within ~10 s in both modes.** leg_broken_l=1 and health 0.17-0.18 at t+0, but broken=0 by t+2 and health 40 -> 100 by t+8 (VR) / t+14 (flat). Flat leg_break never fell (head_z dips to 16.9 at t+20 only). So the event alone gives no lasting broken leg here.
- **Low legs (health ~5):** flat_legs_low sags (head -10 at t+2, pelvis -60) but never Fallen and stands back by t+20 as health regrows; flat_leg_low_one sags from t+4 to t+20. vr_legs_low: inj_down=1, posed=0 at t+0/t+2 (head -3), back to posed at t+4. vr_leg_low_one: never down.
- All 10 cases 368 pass 0 fail; flat_legs_low SLOW (min 63.7 fps), others 67-70 fps. Restores of main.dll/ini/GameProgress.sav/Settings.sav all True.

## Test-aid fixes made for this round (on the branch)

- f3273f62: player_dismember custom names now use '+' as the space marker (Thigh_L kept its underscore); steps files for thigh cut / leg break added.
- 85eb1451: flat mode never ticked player_dismember's Delayed call, so flat cuts stopped at Initiate (first try suite-fyu1tc-r2-2026-12-11T143655Z on f3273f62: flat_calf_cut health stayed 100; that try was also cut short by my own guard's false STOP from a just-starting test game with no path). Rebuilt at merged tip b8b2c0de and reran all 10.
## results.csv
```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
flat_calf_cut,shared,1,1,368,0,pass,56,482 958,,70.2
flat_thigh_cut,shared,2,1,368,0,pass,55,722 442,,69.2
flat_leg_break,shared,3,1,368,0,pass,55,1010 708,,70.1
flat_legs_low,shared,4,1,368,0,SLOW,55,433 708,,63.7
flat_leg_low_one,shared,5,1,368,0,pass,55,482 958,,68.7
vr_calf_cut,shared,6,1,368,0,pass,56,433 708,,68.4
vr_thigh_cut,shared,7,1,368,0,pass,55,482 958,,68.8
vr_leg_break,shared,8,1,368,0,pass,55,923 927,,67
vr_legs_low,shared,9,1,368,0,pass,56,1010 708,,69.7
vr_leg_low_one,shared,10,1,368,0,pass,55,1010 708,,68.6
```

## flat_calf_cut

| t | Fallen | Downed | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | leg_broken_l | All_Body_Tonus | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down | inj_leg_l | inj_leg_r |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 0 | 100 | 0.1 | 0.966439 | 0.644764 | 0 | 100 | 0 | 100 | 42.8856 | -7.20596 | 0 | 0 | 0 | 0 |
| t+2 s | 0 | 0 | 100 | 0.1 | 0.973622 | 0.129095 | 0 | 100 | 0 | 100 | -31.9582 | -61.2629 | 0 | 0 | 0 | 0 |
| t+4 s | 0 | 0 | 100 | 0.1 | 0.980405 | 0.060599 | 0 | 100 | 0 | 99.8259 | -36.2753 | -76.8598 | 0 | 0 | 0 | 0 |
| t+6 s | 1 | 0 | 100 | 0.1 | 0.602884 | 0.0320013 | 0 | 100 | 0 | 100 | -67.38 | -63.6464 | 0 | 0 | 0 | 0 |
| t+8 s | 1 | 0 | 100 | 0.1 | 0.331688 | 0.0170584 | 0 | 100 | 0 | 100 | -67.2174 | -63.4554 | 0 | 0 | 0 | 0 |
| t+10 s | 1 | 0 | 100 | 0.1 | 0.265534 | 0.0135579 | 0 | 100 | 0 | 100 | -67.2415 | -63.4398 | 0 | 0 | 0 | 0 |
| t+12 s | 1 | 0 | 100 | 0.1 | 0.252691 | 0.0128889 | 0 | 100 | 0 | 100 | -67.3004 | -63.434 | 0 | 0 | 0 | 0 |
| t+14 s | 1 | 0 | 100 | 0.1 | 0.250418 | 0.01275 | 0 | 100 | 0 | 100 | -67.3104 | -63.4309 | 0 | 0 | 0 | 0 |
| t+16 s | 1 | 0 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | 0 | 100 | -67.307 | -63.4295 | 0 | 0 | 0 | 0 |
| t+18 s | 1 | 0 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | 0 | 100 | -67.3024 | -63.4296 | 0 | 0 | 0 | 0 |
| t+20 s | 1 | 0 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | 0 | 100 | -67.2989 | -63.4305 | 0 | 0 | 0 | 0 |
| t+22 s | 1 | 0 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | 0 | 100 | -67.3359 | -63.4294 | 0 | 0 | 0 | 0 |
| t+24 s | 1 | 0 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | 0 | 100 | -67.3674 | -63.428 | 0 | 0 | 0 | 0 |
| t+26 s | 1 | 0 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | 0 | 100 | -67.3887 | -63.4246 | 0 | 0 | 0 | 0 |
| t+28 s | 1 | 0 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | 0 | 100 | -67.3893 | -63.4243 | 0 | 0 | 0 | 0 |
| t+30 s | 1 | 0 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | 0 | 100 | -67.3876 | -63.4244 | 0 | 0 | 0 | 0 |
| t+32 s | 1 | 0 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | 0 | 100 | -67.3858 | -63.4246 | 0 | 0 | 0 | 0 |
| t+34 s | 1 | 0 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | 0 | 100 | -67.3851 | -63.4246 | 0 | 0 | 0 | 0 |
| t+36 s | 1 | 0 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | 0 | 100 | -68.3511 | -63.3222 | 0 | 0 | 0 | 0 |
| t+38 s | 1 | 0 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | 0 | 100 | -68.3089 | -63.3526 | 0 | 0 | 0 | 0 |
| t+40 s | 1 | 0 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | 0 | 100 | -68.3907 | -63.3595 | 0 | 0 | 0 | 0 |
| t+42 s | 1 | 0 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | 0 | 100 | -68.3916 | -63.3604 | 0 | 0 | 0 | 0 |
| t+44 s | 1 | 0 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | 0 | 100 | -68.3849 | -63.3608 | 0 | 0 | 0 | 0 |

fps (results.csv min_fps above); last Perf lines:
```
[   72.697] [t44348] Perf find all (ms a frame, calls a frame): 0.076 ms, 0.35 calls in all: Willie_BP_C 0.022 (0.09), UI_Dialog_Widget_Fencer_FreeMode_C 0.012 (0.05), AI_BP_C 0.009 (0.06), UI_WIN_C 0.007 (0.03), PrimitiveComponent 0.005 (0.01), UI_NextFIght_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), Actor 0.004 (0.01), BP_HalfSwordGameMode_C 0.004 (0.01), DecalComponent 0.001 (0.01), ModularWeaponBP_C 0.001 (0.01)
[   72.697] [t44348] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.39 ms a frame, tick 0.20 (1 calls), before tick 0.11 (483 calls), after tick 0.04 (483 calls), pose 0.01 (483 calls), fingers 0.01 (483 calls), feet 0.01 (483 calls), finger copy 0.01 (483 calls), body hit 0.00 (96 calls); config reads 529 a frame; log 0 lines a frame, 0.002 ms
[   72.697] [t44348] Perf game thread: 5.64 ms CPU a frame (41% busy)
```
Lines verbatim (player_dismember / player_event / pawn_set / Injury / Cut watch):
```
[   25.218] [t44348] Script: hsvr.player_dismember: Dismember Function Initiate(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   25.336] [t44348] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
```

## flat_thigh_cut

| t | Fallen | Downed | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | leg_broken_l | All_Body_Tonus | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down | inj_leg_l | inj_leg_r |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 0 | 0.1 | 100 | 0.646162 | 0.959131 | 0 | 100 | 0 | 100 | 49.7561 | -0.479795 | 0 | 0 | 0 | 0 |
| t+2 s | 0 | 0 | 0.1 | 100 | 0.129865 | 0.983482 | 0 | 100 | 0 | 100 | -28.503 | -62.5576 | 0 | 0 | 0 | 0 |
| t+4 s | 1 | 0 | 0.1 | 100 | 0.0416332 | 0.604683 | 0 | 100 | 0 | 100 | -59.4542 | -64.5349 | 0 | 0 | 0 | 0 |
| t+6 s | 1 | 0 | 0.1 | 100 | 0.0179651 | 0.323588 | 0 | 100 | 0 | 100 | -61.2869 | -63.5123 | 0 | 0 | 0 | 0 |
| t+8 s | 1 | 0 | 0.1 | 100 | 0.0136076 | 0.262949 | 0 | 100 | 0 | 100 | -61.4693 | -63.4575 | 0 | 0 | 0 | 0 |
| t+10 s | 1 | 0 | 0.1 | 100 | 0.0128869 | 0.252164 | 0 | 100 | 0 | 100 | -61.5132 | -63.4418 | 0 | 0 | 0 | 0 |
| t+12 s | 1 | 0 | 0.1 | 100 | 0.01275 | 0.250349 | 0 | 100 | 0 | 100 | -61.5445 | -63.4345 | 0 | 0 | 0 | 0 |
| t+14 s | 1 | 0 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 0 | 100 | -61.5661 | -63.4296 | 0 | 0 | 0 | 0 |
| t+16 s | 1 | 0 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 0 | 100 | -61.5864 | -63.4255 | 0 | 0 | 0 | 0 |
| t+18 s | 1 | 0 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 0 | 100 | -61.6032 | -63.4246 | 0 | 0 | 0 | 0 |
| t+20 s | 1 | 0 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 0 | 100 | -61.6163 | -63.4239 | 0 | 0 | 0 | 0 |
| t+22 s | 1 | 0 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 0 | 100 | -61.6208 | -63.4244 | 0 | 0 | 0 | 0 |
| t+24 s | 1 | 0 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 0 | 100 | -61.6294 | -63.4245 | 0 | 0 | 0 | 0 |
| t+26 s | 1 | 0 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 0 | 100 | -61.6346 | -63.424 | 0 | 0 | 0 | 0 |
| t+28 s | 1 | 0 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 0 | 100 | -61.6375 | -63.4227 | 0 | 0 | 0 | 0 |
| t+30 s | 1 | 0 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 0 | 100 | -61.6454 | -63.4215 | 0 | 0 | 0 | 0 |
| t+32 s | 1 | 0 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 0 | 100 | -61.6568 | -63.4207 | 0 | 0 | 0 | 0 |
| t+34 s | 1 | 0 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 0 | 100 | -61.4081 | -63.3745 | 0 | 0 | 0 | 0 |
| t+36 s | 1 | 0 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 0 | 100 | -61.4995 | -63.3606 | 0 | 0 | 0 | 0 |
| t+38 s | 1 | 0 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 0 | 100 | -61.4964 | -63.3606 | 0 | 0 | 0 | 0 |
| t+40 s | 1 | 0 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 0 | 100 | -61.4937 | -63.3606 | 0 | 0 | 0 | 0 |
| t+42 s | 1 | 0 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 0 | 100 | -61.5232 | -63.3574 | 0 | 0 | 0 | 0 |
| t+44 s | 1 | 0 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | 0 | 100 | -61.5217 | -63.3574 | 0 | 0 | 0 | 0 |

fps (results.csv min_fps above); last Perf lines:
```
[   71.065] [t48980] Perf: game has 79824 objects, 838 actors, 2 Willies, 12 weapons, 2 AIs, 76 decals, 1649 primitives (202 simulating, 3 of them skeletal); counted in 3.2 ms (once a minute)
[   71.065] [t48980] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.40 ms a frame, tick 0.21 (1 calls), before tick 0.10 (478 calls), after tick 0.05 (478 calls), pose 0.01 (478 calls), fingers 0.01 (478 calls), feet 0.01 (478 calls), finger copy 0.01 (478 calls), body hit 0.00 (106 calls); config reads 524 a frame; log 0 lines a frame, 0.003 ms
[   71.065] [t48980] Perf game thread: 6.40 ms CPU a frame (46% busy)
```
Lines verbatim (player_dismember / player_event / pawn_set / Injury / Cut watch):
```
[   25.535] [t48980] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   25.652] [t48980] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
```

## flat_leg_break

| t | Fallen | Downed | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | leg_broken_l | All_Body_Tonus | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down | inj_leg_l | inj_leg_r |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 0 | 0.182152 | 100 | 0.548734 | 0.959325 | 1 | 100 | 0 | 100 | 37.5847 | -9.34678 | 0 | 0 | 0 | 0 |
| t+2 s | 0 | 0 | 40.2394 | 100 | 0.410381 | 0.986706 | 0 | 100 | 0 | 100 | 39.3286 | -8.42153 | 0 | 0 | 0 | 0 |
| t+4 s | 0 | 0 | 56.6272 | 100 | 0.538474 | 0.991756 | 0 | 100 | 0 | 100 | 40.2637 | -9.70891 | 0 | 0 | 0 | 0 |
| t+6 s | 0 | 0 | 74.0292 | 100 | 0.680906 | 0.964178 | 0 | 100 | 0 | 100 | 40.5928 | -9.41999 | 0 | 0 | 0 | 0 |
| t+8 s | 0 | 0 | 93.4374 | 100 | 0.80925 | 0.910349 | 0 | 100 | 0 | 100 | 40.0494 | -9.96231 | 0 | 0 | 0 | 0 |
| t+10 s | 0 | 0 | 100 | 100 | 0.829438 | 0.842601 | 0 | 100 | 0 | 100 | 39.2845 | -10.7325 | 0 | 0 | 0 | 0 |
| t+12 s | 0 | 0 | 100 | 100 | 0.77427 | 0.775657 | 0 | 100 | 0 | 100 | 38.4135 | -11.6142 | 0 | 0 | 0 | 0 |
| t+14 s | 0 | 0 | 100 | 100 | 0.719877 | 0.719784 | 0 | 100 | 0 | 100 | 37.3902 | -12.6343 | 0 | 0 | 0 | 0 |
| t+16 s | 0 | 0 | 100 | 100 | 0.678176 | 0.677954 | 0 | 100 | 0 | 100 | 35.89 | -14.098 | 0 | 0 | 0 | 0 |
| t+18 s | 0 | 0 | 100 | 100 | 0.644929 | 0.644743 | 0 | 100 | 0 | 100 | 33.6254 | -16.2499 | 0 | 0 | 0 | 0 |
| t+20 s | 0 | 0 | 100 | 100 | 0.62712 | 0.627147 | 0 | 100 | 0 | 100 | 16.895 | -33.3195 | 0 | 0 | 0 | 0 |
| t+22 s | 0 | 0 | 100 | 100 | 0.660009 | 0.660486 | 0 | 100 | 0 | 100 | 7.28054 | -41.5471 | 0 | 0 | 0 | 0 |
| t+24 s | 0 | 0 | 100 | 100 | 0.722859 | 0.723291 | 0 | 100 | 0 | 100 | 35.1802 | -14.7265 | 0 | 0 | 0 | 0 |
| t+26 s | 0 | 0 | 100 | 100 | 0.772272 | 0.772491 | 0 | 100 | 0 | 100 | 38.0232 | -12.011 | 0 | 0 | 0 | 0 |
| t+28 s | 0 | 0 | 100 | 100 | 0.786179 | 0.786196 | 0 | 100 | 0 | 100 | 36.2648 | -13.817 | 0 | 0 | 0 | 0 |
| t+30 s | 0 | 0 | 100 | 100 | 0.78293 | 0.782895 | 0 | 100 | 0 | 100 | 36.1296 | -13.9546 | 0 | 0 | 0 | 0 |
| t+32 s | 0 | 0 | 100 | 100 | 0.782111 | 0.782102 | 0 | 100 | 0 | 100 | 36.0572 | -14.0267 | 0 | 0 | 0 | 0 |
| t+34 s | 0 | 0 | 100 | 100 | 0.784235 | 0.784236 | 0 | 100 | 0 | 100 | 36.0611 | -14.0229 | 0 | 0 | 0 | 0 |
| t+36 s | 0 | 0 | 100 | 100 | 0.787236 | 0.787238 | 0 | 100 | 0 | 100 | 36.0969 | -13.9879 | 0 | 0 | 0 | 0 |
| t+38 s | 0 | 0 | 100 | 100 | 0.790946 | 0.790957 | 0 | 100 | 0 | 100 | 36.0539 | -14.0322 | 0 | 0 | 0 | 0 |
| t+40 s | 0 | 0 | 100 | 100 | 0.795619 | 0.795627 | 0 | 100 | 0 | 100 | 36.1073 | -13.9793 | 0 | 0 | 0 | 0 |
| t+42 s | 0 | 0 | 100 | 100 | 0.799228 | 0.799222 | 0 | 100 | 0 | 100 | 36.1776 | -13.9099 | 0 | 0 | 0 | 0 |
| t+44 s | 0 | 0 | 100 | 100 | 0.803006 | 0.803008 | 0 | 100 | 0 | 100 | 36.2413 | -13.8455 | 0 | 0 | 0 | 0 |

fps (results.csv min_fps above); last Perf lines:
```
[   72.717] [t37248] Perf find all (ms a frame, calls a frame): 0.075 ms, 0.34 calls in all: Willie_BP_C 0.022 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.014 (0.05), AI_BP_C 0.009 (0.06), UI_WIN_C 0.007 (0.03), Actor 0.004 (0.01), UI_NextFIght_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), PrimitiveComponent 0.004 (0.01), BP_HalfSwordGameMode_C 0.003 (0.01), ModularWeaponBP_C 0.001 (0.01), DecalComponent 0.001 (0.01)
[   72.717] [t37248] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.34 ms a frame, tick 0.18 (1 calls), before tick 0.09 (438 calls), after tick 0.03 (438 calls), pose 0.01 (438 calls), fingers 0.01 (438 calls), feet 0.01 (438 calls), finger copy 0.01 (438 calls), body hit 0.00 (54 calls); config reads 492 a frame; log 0 lines a frame, 0.002 ms
[   72.717] [t37248] Perf game thread: 5.75 ms CPU a frame (41% busy)
```
Lines verbatim (player_dismember / player_event / pawn_set / Injury / Cut watch):
```
[   25.222] [t37248] Script: hsvr.player_event Break Leg L called
```

## flat_legs_low

| t | Fallen | Downed | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | leg_broken_l | All_Body_Tonus | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down | inj_leg_l | inj_leg_r |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 0 | 5.633 | 4.7582 | 0.600806 | 0.636783 | 0 | 100 | 0 | 100 | 38.9617 | -10.9584 | 0 | 0 | 0 | 0 |
| t+2 s | 0 | 0 | 23.3531 | 22.4783 | 0.270686 | 0.270326 | 0 | 100 | 0 | 100 | -10.4881 | -60.4962 | 0 | 0 | 0 | 0 |
| t+4 s | 0 | 0 | 39.7128 | 38.838 | 0.376451 | 0.370798 | 0 | 100 | 0 | 100 | -2.17305 | -52.1764 | 0 | 0 | 0 | 0 |
| t+6 s | 0 | 0 | 55.2227 | 54.3479 | 0.527249 | 0.519719 | 0 | 100 | 0 | 100 | -6.90478 | -56.8852 | 0 | 0 | 0 | 0 |
| t+8 s | 0 | 0 | 71.4858 | 70.611 | 0.686284 | 0.678678 | 0 | 100 | 0 | 100 | -6.39247 | -56.405 | 0 | 0 | 0 | 0 |
| t+10 s | 0 | 0 | 87.722 | 86.8472 | 0.848206 | 0.840582 | 0 | 100 | 0 | 100 | -5.27375 | -55.2968 | 0 | 0 | 0 | 0 |
| t+12 s | 0 | 0 | 100 | 100 | 0.970967 | 0.968436 | 0 | 100 | 0 | 100 | -4.82161 | -54.6936 | 0 | 0 | 0 | 0 |
| t+14 s | 0 | 0 | 100 | 100 | 0.99591 | 0.995637 | 0 | 100 | 0 | 100 | 16.78 | -32.4296 | 0 | 0 | 0 | 0 |
| t+16 s | 0 | 0 | 100 | 100 | 0.999272 | 0.999229 | 0 | 100 | 0 | 100 | 39.5448 | -10.2672 | 0 | 0 | 0 | 0 |
| t+18 s | 0 | 0 | 100 | 100 | 0.999864 | 0.999864 | 0 | 100 | 0 | 100 | 39.864 | -9.94581 | 0 | 0 | 0 | 0 |
| t+20 s | 0 | 0 | 100 | 100 | 0.99986 | 0.999859 | 0 | 100 | 0 | 100 | 39.8034 | -10.0013 | 0 | 0 | 0 | 0 |
| t+22 s | 0 | 0 | 100 | 100 | 0.999858 | 0.999858 | 0 | 100 | 0 | 100 | 39.7972 | -10.0095 | 0 | 0 | 0 | 0 |
| t+24 s | 0 | 0 | 100 | 100 | 0.999856 | 0.999857 | 0 | 100 | 0 | 100 | 39.7935 | -10.0157 | 0 | 0 | 0 | 0 |
| t+26 s | 0 | 0 | 100 | 100 | 0.999856 | 0.999856 | 0 | 100 | 0 | 100 | 39.8017 | -10.0123 | 0 | 0 | 0 | 0 |
| t+28 s | 0 | 0 | 100 | 100 | 0.999857 | 0.999857 | 0 | 100 | 0 | 100 | 39.882 | -9.93683 | 0 | 0 | 0 | 0 |
| t+30 s | 0 | 0 | 100 | 100 | 0.999857 | 0.999857 | 0 | 100 | 0 | 100 | 39.939 | -9.88544 | 0 | 0 | 0 | 0 |
| t+32 s | 0 | 0 | 100 | 100 | 0.999858 | 0.999858 | 0 | 100 | 0 | 100 | 39.9753 | -9.85373 | 0 | 0 | 0 | 0 |
| t+34 s | 0 | 0 | 100 | 100 | 0.999858 | 0.999858 | 0 | 100 | 0 | 100 | 39.999 | -9.83353 | 0 | 0 | 0 | 0 |
| t+36 s | 0 | 0 | 100 | 100 | 0.999858 | 0.999858 | 0 | 100 | 0 | 100 | 40.0156 | -9.81974 | 0 | 0 | 0 | 0 |
| t+38 s | 0 | 0 | 100 | 100 | 0.999859 | 0.999859 | 0 | 100 | 0 | 100 | 40.0223 | -9.81499 | 0 | 0 | 0 | 0 |
| t+40 s | 0 | 0 | 100 | 100 | 0.999599 | 0.999587 | 0 | 100 | 0 | 100 | 40.0213 | -9.81765 | 0 | 0 | 0 | 0 |
| t+42 s | 0 | 0 | 100 | 100 | 0.998729 | 0.998695 | 0 | 100 | 0 | 100 | 40.0128 | -9.82757 | 0 | 0 | 0 | 0 |
| t+44 s | 0 | 0 | 100 | 100 | 0.996511 | 0.99647 | 0 | 100 | 0 | 100 | 39.9639 | -9.87733 | 0 | 0 | 0 | 0 |

fps (results.csv min_fps above); last Perf lines:
```
[   72.132] [t09148] Perf find all (ms a frame, calls a frame): 0.087 ms, 0.36 calls in all: Willie_BP_C 0.023 (0.09), UI_Dialog_Widget_Fencer_FreeMode_C 0.018 (0.06), AI_BP_C 0.010 (0.06), UI_WIN_C 0.009 (0.03), UI_NextFIght_C 0.005 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.004 (0.01), Actor 0.004 (0.01), PrimitiveComponent 0.003 (0.01), ModularWeaponBP_C 0.001 (0.01), DecalComponent 0.001 (0.01)
[   72.132] [t09148] Perf: 71.7 fps (frame 14.0 ms mean, 17 worst) over 2 s; mod 0.48 ms a frame, tick 0.28 (1 calls), before tick 0.12 (441 calls), after tick 0.05 (441 calls), pose 0.01 (441 calls), fingers 0.01 (441 calls), feet 0.01 (441 calls), finger copy 0.01 (441 calls), body hit 0.00 (62 calls); config reads 495 a frame; log 0 lines a frame, 0.002 ms
[   72.132] [t09148] Perf game thread: 6.62 ms CPU a frame (47% busy)
```
Lines verbatim (player_dismember / player_event / pawn_set / Injury / Cut watch):
```
[   24.653] [t09148] Script: hsvr.pawn_set Leg_L Health = 1 (set)
[   24.750] [t09148] Script: hsvr.pawn_set Leg_R Health = 1 (set)
```

## flat_leg_low_one

| t | Fallen | Downed | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | leg_broken_l | All_Body_Tonus | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down | inj_leg_l | inj_leg_r |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 0 | 5.48132 | 100 | 0.607061 | 0.985172 | 0 | 100 | 0 | 100 | 41.3313 | -8.69163 | 0 | 0 | 0 | 0 |
| t+2 s | 0 | 0 | 22.0106 | 100 | 0.267627 | 0.996807 | 0 | 100 | 0 | 100 | 37.3235 | -12.6503 | 0 | 0 | 0 | 0 |
| t+4 s | 0 | 0 | 38.2845 | 100 | 0.363958 | 0.999427 | 0 | 100 | 0 | 100 | -4.61231 | -54.7665 | 0 | 0 | 0 | 0 |
| t+6 s | 0 | 0 | 54.6329 | 100 | 0.518385 | 0.999864 | 0 | 100 | 0 | 100 | -3.85752 | -54.0512 | 0 | 0 | 0 | 0 |
| t+8 s | 0 | 0 | 70.9545 | 100 | 0.680388 | 0.999867 | 0 | 100 | 0 | 100 | -3.76689 | -53.962 | 0 | 0 | 0 | 0 |
| t+10 s | 0 | 0 | 87.164 | 100 | 0.842651 | 0.996587 | 0 | 100 | 0 | 100 | -3.7868 | -53.9832 | 0 | 0 | 0 | 0 |
| t+12 s | 0 | 0 | 100 | 100 | 0.963611 | 0.990329 | 0 | 100 | 0 | 100 | -3.80753 | -53.9907 | 0 | 0 | 0 | 0 |
| t+14 s | 0 | 0 | 100 | 100 | 0.991033 | 0.999552 | 0 | 100 | 0 | 100 | -3.7896 | -53.9721 | 0 | 0 | 0 | 0 |
| t+16 s | 0 | 0 | 100 | 100 | 0.998691 | 0.999873 | 0 | 100 | 0 | 100 | -3.78022 | -53.9619 | 0 | 0 | 0 | 0 |
| t+18 s | 0 | 0 | 100 | 100 | 0.999715 | 0.999872 | 0 | 100 | 0 | 100 | -3.7673 | -53.9484 | 0 | 0 | 0 | 0 |
| t+20 s | 0 | 0 | 100 | 100 | 0.999872 | 0.999872 | 0 | 100 | 0 | 100 | -3.75206 | -53.9323 | 0 | 0 | 0 | 0 |
| t+22 s | 0 | 0 | 100 | 100 | 0.999873 | 0.999873 | 0 | 100 | 0 | 100 | -3.73953 | -53.9185 | 0 | 0 | 0 | 0 |
| t+24 s | 0 | 0 | 100 | 100 | 0.999872 | 0.999872 | 0 | 100 | 0 | 100 | -3.71924 | -53.8965 | 0 | 0 | 0 | 0 |
| t+26 s | 0 | 0 | 100 | 100 | 0.99987 | 0.99987 | 0 | 100 | 0 | 100 | -3.77292 | -53.9421 | 0 | 0 | 0 | 0 |
| t+28 s | 0 | 0 | 100 | 100 | 0.999494 | 0.999504 | 0 | 100 | 0 | 100 | 42.0014 | -8.10114 | 0 | 0 | 0 | 0 |
| t+30 s | 0 | 0 | 100 | 100 | 0.999854 | 0.999854 | 0 | 100 | 0 | 100 | 43.5708 | -6.52751 | 0 | 0 | 0 | 0 |
| t+32 s | 0 | 0 | 100 | 100 | 0.999849 | 0.999849 | 0 | 100 | 0 | 100 | 43.7547 | -6.3411 | 0 | 0 | 0 | 0 |
| t+34 s | 0 | 0 | 100 | 100 | 0.999847 | 0.999847 | 0 | 100 | 0 | 100 | 43.776 | -6.32117 | 0 | 0 | 0 | 0 |
| t+36 s | 0 | 0 | 100 | 100 | 0.999846 | 0.999846 | 0 | 100 | 0 | 100 | 43.7778 | -6.31905 | 0 | 0 | 0 | 0 |
| t+38 s | 0 | 0 | 100 | 100 | 0.999845 | 0.999845 | 0 | 100 | 0 | 100 | 43.7703 | -6.32632 | 0 | 0 | 0 | 0 |
| t+40 s | 0 | 0 | 100 | 100 | 0.999813 | 0.99981 | 0 | 100 | 0 | 100 | 43.7701 | -6.32512 | 0 | 0 | 0 | 0 |
| t+42 s | 0 | 0 | 100 | 100 | 0.999845 | 0.999846 | 0 | 100 | 0 | 100 | 43.774 | -6.32008 | 0 | 0 | 0 | 0 |
| t+44 s | 0 | 0 | 100 | 100 | 0.999846 | 0.999846 | 0 | 100 | 0 | 100 | 43.7628 | -6.3284 | 0 | 0 | 0 | 0 |

fps (results.csv min_fps above); last Perf lines:
```
[   74.025] [t43228] Perf: game has 79320 objects, 833 actors, 2 Willies, 12 weapons, 2 AIs, 73 decals, 1636 primitives (199 simulating, 2 of them skeletal); counted in 3.0 ms (once a minute)
[   74.025] [t43228] Perf: 71.1 fps (frame 14.1 ms mean, 25 worst) over 2 s; mod 0.63 ms a frame, tick 0.41 (1 calls), before tick 0.13 (465 calls), after tick 0.05 (465 calls), pose 0.01 (465 calls), fingers 0.01 (465 calls), feet 0.01 (465 calls), finger copy 0.01 (465 calls), body hit 0.00 (61 calls); config reads 519 a frame; log 0 lines a frame, 0.005 ms
[   74.025] [t43228] Perf game thread: 7.32 ms CPU a frame (52% busy)
```
Lines verbatim (player_dismember / player_event / pawn_set / Injury / Cut watch):
```
[   28.427] [t43228] Script: hsvr.pawn_set Leg_L Health = 1 (set)
```

## vr_calf_cut

| t | Fallen | Downed | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | leg_broken_l | All_Body_Tonus | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down | inj_leg_l | inj_leg_r |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 0 | 100 | 0.1 | 0.988977 | 0.669652 | 0 | 100 | 0 | 100 | 75.0521 | 16.396 | 1 | 0 | 0 | 1 |
| t+2 s | 0 | 0 | 100 | 0.1 | 0.977159 | 0.132414 | 0 | 100 | 0 | 100 | 73.3572 | 16.3966 | 1 | 0 | 0 | 1 |
| t+4 s | 0 | 0 | 100 | 0.1 | 0.96171 | 0.0600548 | 0 | 100 | 0 | 100 | 73.2336 | 16.3966 | 1 | 0 | 0 | 1 |
| t+6 s | 0 | 0 | 100 | 0.1 | 0.946197 | 0.0497173 | 0 | 100 | 0 | 100 | 73.3052 | 16.3966 | 1 | 0 | 0 | 1 |
| t+8 s | 0 | 0 | 100 | 0.1 | 0.930215 | 0.0476306 | 0 | 100 | 0 | 100 | 73.401 | 16.3966 | 1 | 0 | 0 | 1 |
| t+10 s | 0 | 0 | 100 | 0.1 | 0.913114 | 0.0465886 | 0 | 100 | 0 | 100 | 73.4978 | 16.3966 | 1 | 0 | 0 | 1 |
| t+12 s | 0 | 0 | 100 | 0.1 | 0.894389 | 0.0456104 | 0 | 100 | 0 | 100 | 73.5934 | 16.3966 | 1 | 0 | 0 | 1 |
| t+14 s | 0 | 0 | 100 | 0.1 | 0.873848 | 0.0445591 | 0 | 100 | 0 | 100 | 73.6853 | 16.3966 | 1 | 0 | 0 | 1 |
| t+16 s | 0 | 0 | 100 | 0.1 | 0.925598 | 0.0472111 | 0 | 100 | 0 | 100 | 73.7764 | 16.3966 | 1 | 0 | 0 | 1 |
| t+18 s | 0 | 0 | 100 | 0.1 | 0.910089 | 0.0456094 | 0 | 100 | 0 | 100 | 73.8627 | 16.3966 | 1 | 0 | 0 | 1 |
| t+20 s | 0 | 0 | 100 | 0.1 | 0.87484 | 0.0436772 | 0 | 100 | 0 | 100 | 73.9457 | 16.3966 | 1 | 0 | 0 | 1 |
| t+22 s | 0 | 0 | 100 | 0.1 | 0.837977 | 0.0418057 | 0 | 100 | 0 | 100 | 73.961 | 16.3966 | 1 | 0 | 0 | 1 |
| t+24 s | 0 | 0 | 100 | 0.1 | 0.841275 | 0.0425417 | 0 | 100 | 0 | 100 | 73.9612 | 16.3966 | 1 | 0 | 0 | 1 |
| t+26 s | 0 | 0 | 100 | 0.1 | 0.843574 | 0.0422542 | 0 | 100 | 0 | 100 | 73.9614 | 16.3966 | 1 | 0 | 0 | 1 |
| t+28 s | 0 | 0 | 100 | 0.1 | 0.806991 | 0.0401681 | 0 | 100 | 0 | 100 | 74.0332 | 16.3966 | 1 | 0 | 0 | 1 |
| t+30 s | 0 | 0 | 100 | 0.1 | 0.76967 | 0.0383617 | 0 | 100 | 0 | 100 | 74.1095 | 16.3966 | 1 | 0 | 0 | 1 |
| t+32 s | 0 | 0 | 100 | 0.1 | 0.737819 | 0.0369095 | 0 | 100 | 0 | 100 | 74.1823 | 16.3966 | 1 | 0 | 0 | 1 |
| t+34 s | 0 | 0 | 100 | 0.1 | 0.714056 | 0.0359377 | 0 | 100 | 0 | 100 | 74.253 | 16.3966 | 1 | 0 | 0 | 1 |
| t+36 s | 0 | 0 | 100 | 0.1 | 0.700574 | 0.035521 | 0 | 100 | 0 | 100 | 74.3208 | 16.3966 | 1 | 0 | 0 | 1 |
| t+38 s | 0 | 0 | 100 | 0.1 | 0.69675 | 0.0355355 | 0 | 100 | 0 | 100 | 74.3265 | 16.3966 | 1 | 0 | 0 | 1 |
| t+40 s | 0 | 0 | 100 | 0.1 | 0.752259 | 0.0383964 | 0 | 100 | 0 | 100 | 75.0537 | 16.3966 | 1 | 0 | 0 | 1 |
| t+42 s | 0 | 0 | 100 | 0.1 | 0.786751 | 0.0401269 | 0 | 100 | 0 | 100 | 75.0521 | 16.3966 | 1 | 0 | 0 | 1 |
| t+44 s | 0 | 0 | 100 | 0.1 | 0.788581 | 0.0402176 | 0 | 100 | 0 | 100 | 75.0522 | 16.3966 | 1 | 0 | 0 | 1 |

fps (results.csv min_fps above); last Perf lines:
```
[   72.517] [t49384] Perf: game has 79664 objects, 836 actors, 2 Willies, 12 weapons, 2 AIs, 96 decals, 1645 primitives (197 simulating, 1 of them skeletal); counted in 3.0 ms (once a minute)
[   72.517] [t49384] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 1.05 ms a frame, tick 0.22 (1 calls), before tick 0.16 (605 calls), after tick 0.36 (605 calls), pose 0.26 (605 calls), fingers 0.01 (605 calls), feet 0.01 (605 calls), finger copy 0.02 (605 calls), body hit 0.00 (18 calls); config reads 106 a frame; log 1 lines a frame, 0.011 ms
[   72.517] [t49384] Perf game thread: 7.70 ms CPU a frame (55% busy)
```
Lines verbatim (player_dismember / player_event / pawn_set / Injury / Cut watch):
```
[   26.970] [t49384] Script: hsvr.player_dismember: Dismember Function Initiate(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   27.089] [t49384] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   27.089] [t49384] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   27.089] [t49384] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 432 717 93; his calf_r at 436 716 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 436 716 55 (38 cm from the stump)
[   27.089] [t49384] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   27.089] [t49384] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   27.089] [t49384] Cut watch: Blood_BP_P4_C_2147481706 on his mesh:calf_r at 434 718 40, 54 cm from the stump
[   27.089] [t49384] Cut watch: Blood_BP_P4_C_2147481699 on cut-off copy:calf_r at 434 718 40, 54 cm from the stump
[   27.089] [t49384] Cut watch: RunningBlood_BP_C_2147481701 on his mesh:calf_r at 434 718 40, 54 cm from the stump
[   27.089] [t49384] Cut watch: RunningBlood_BP_C_2147481700 on his mesh:calf_r at 432 719 40, 54 cm from the stump
[   27.089] [t49384] Cut watch: RunningBlood_BP_C_2147481694 on cut-off copy:calf_r at 434 718 40, 54 cm from the stump
[   27.093] [t49384] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   27.594] [t49384] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   27.594] [t49384] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 432 717 93; his calf_r at 437 716 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 436 716 55 (38 cm from the stump)
[   27.594] [t49384] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   27.594] [t49384] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   27.595] [t49384] Cut watch: Blood_BP_P4_C_2147481706 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   27.595] [t49384] Cut watch: Blood_BP_P4_C_2147481699 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   28.094] [t49384] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   28.094] [t49384] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 432 717 93; his calf_r at 437 716 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 436 716 55 (38 cm from the stump)
[   28.094] [t49384] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   28.095] [t49384] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   28.095] [t49384] Cut watch: Blood_BP_P4_C_2147481706 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   28.095] [t49384] Cut watch: Blood_BP_P4_C_2147481699 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   28.606] [t49384] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   28.606] [t49384] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 432 717 93; his calf_r at 437 716 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 436 716 55 (38 cm from the stump)
[   28.606] [t49384] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.87, ball_r HIDDEN 0.87, neck_01 0.82, neck_02 0.82, head 1.00, 
[   28.607] [t49384] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   28.607] [t49384] Cut watch: Blood_BP_P4_C_2147481706 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   28.607] [t49384] Cut watch: Blood_BP_P4_C_2147481699 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   29.096] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.88; standing
[   29.107] [t49384] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   29.107] [t49384] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 432 717 93; his calf_r at 437 716 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 436 716 55 (38 cm from the stump)
[   29.107] [t49384] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   29.108] [t49384] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   29.108] [t49384] Cut watch: Blood_BP_P4_C_2147481706 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   29.108] [t49384] Cut watch: Blood_BP_P4_C_2147481699 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   29.608] [t49384] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   29.608] [t49384] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 432 717 93; his calf_r at 437 716 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 436 716 55 (38 cm from the stump)
[   29.609] [t49384] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.87, ball_r HIDDEN 0.87, neck_01 0.82, neck_02 0.82, head 1.00, 
[   29.609] [t49384] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   29.609] [t49384] Cut watch: Blood_BP_P4_C_2147481706 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   29.609] [t49384] Cut watch: Blood_BP_P4_C_2147481699 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   30.122] [t49384] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   30.122] [t49384] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 432 717 93; his calf_r at 437 716 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 436 716 55 (38 cm from the stump)
[   30.122] [t49384] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   30.122] [t49384] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   30.122] [t49384] Cut watch: Blood_BP_P4_C_2147481706 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   30.122] [t49384] Cut watch: Blood_BP_P4_C_2147481699 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   30.636] [t49384] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   30.636] [t49384] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 432 717 93; his calf_r at 437 716 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 436 716 55 (38 cm from the stump)
[   30.636] [t49384] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.87, ball_r HIDDEN 0.87, neck_01 0.82, neck_02 0.82, head 1.00, 
[   30.636] [t49384] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   30.636] [t49384] Cut watch: Blood_BP_P4_C_2147481706 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   30.636] [t49384] Cut watch: Blood_BP_P4_C_2147481699 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   31.098] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   31.137] [t49384] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   31.137] [t49384] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 432 717 93; his calf_r at 437 716 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 436 716 55 (38 cm from the stump)
[   31.137] [t49384] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   31.137] [t49384] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   31.137] [t49384] Cut watch: Blood_BP_P4_C_2147481706 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   31.137] [t49384] Cut watch: Blood_BP_P4_C_2147481699 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   31.650] [t49384] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   31.650] [t49384] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 432 717 93; his calf_r at 437 716 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 436 716 55 (38 cm from the stump)
[   31.650] [t49384] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   31.650] [t49384] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   31.650] [t49384] Cut watch: Blood_BP_P4_C_2147481706 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   31.650] [t49384] Cut watch: Blood_BP_P4_C_2147481699 on his mesh:calf_r at 437 716 55, 38 cm from the stump
[   33.098] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   35.099] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   37.099] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   39.101] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.90; standing
[   41.102] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.90; standing
[   43.103] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   45.103] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   47.104] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.90; standing
[   49.105] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
[   51.106] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
[   53.114] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.90; standing
[   55.115] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
[   57.116] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.88; standing
[   59.129] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.88; standing
[   61.143] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.87; standing
[   63.151] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.87; standing
[   65.152] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.87; standing
[   67.166] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.88; standing
[   69.172] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.88; standing
[   71.186] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
[   73.198] [t49384] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
```

## vr_thigh_cut

| t | Fallen | Downed | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | leg_broken_l | All_Body_Tonus | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down | inj_leg_l | inj_leg_r |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 0 | 0.1 | 100 | 0.661599 | 0.989928 | 0 | 100 | 0 | 100 | 75.0694 | 16.3961 | 1 | 0 | 1 | 0 |
| t+2 s | 0 | 0 | 0.1 | 100 | 0.131688 | 0.986598 | 0 | 100 | 0 | 100 | 73.7223 | 16.3966 | 1 | 0 | 1 | 0 |
| t+4 s | 0 | 0 | 0.1 | 100 | 0.0605671 | 0.974653 | 0 | 100 | 0 | 100 | 73.6209 | 16.3966 | 1 | 0 | 1 | 0 |
| t+6 s | 0 | 0 | 0.1 | 100 | 0.0505372 | 0.962438 | 0 | 100 | 0 | 100 | 73.6806 | 16.3966 | 1 | 0 | 1 | 0 |
| t+8 s | 0 | 0 | 0.1 | 100 | 0.0486671 | 0.950382 | 0 | 100 | 0 | 100 | 73.7603 | 16.3966 | 1 | 0 | 1 | 0 |
| t+10 s | 0 | 0 | 0.1 | 100 | 0.0478723 | 0.938079 | 0 | 100 | 0 | 100 | 73.8415 | 16.3966 | 1 | 0 | 1 | 0 |
| t+12 s | 0 | 0 | 0.1 | 100 | 0.0471892 | 0.925119 | 0 | 100 | 0 | 100 | 73.9202 | 16.3966 | 1 | 0 | 1 | 0 |
| t+14 s | 0 | 0 | 0.1 | 100 | 0.0464811 | 0.911285 | 0 | 100 | 0 | 100 | 73.9966 | 16.3966 | 1 | 0 | 1 | 0 |
| t+16 s | 0 | 0 | 0.1 | 100 | 0.0479628 | 0.941006 | 0 | 100 | 0 | 100 | 74.0714 | 16.3966 | 1 | 0 | 1 | 0 |
| t+18 s | 0 | 0 | 0.1 | 100 | 0.0484267 | 0.957267 | 0 | 100 | 0 | 100 | 74.1426 | 16.3966 | 1 | 0 | 1 | 0 |
| t+20 s | 0 | 0 | 0.1 | 100 | 0.0469226 | 0.933388 | 0 | 100 | 0 | 100 | 74.2039 | 16.3966 | 1 | 0 | 1 | 0 |
| t+22 s | 0 | 0 | 0.1 | 100 | 0.0454904 | 0.90548 | 0 | 100 | 0 | 100 | 74.2043 | 16.3966 | 1 | 0 | 1 | 0 |
| t+24 s | 0 | 0 | 0.1 | 100 | 0.0441087 | 0.87795 | 0 | 100 | 0 | 100 | 74.205 | 16.3966 | 1 | 0 | 1 | 0 |
| t+26 s | 0 | 0 | 0.1 | 100 | 0.0468923 | 0.921394 | 0 | 100 | 0 | 100 | 74.2097 | 16.3966 | 1 | 0 | 1 | 0 |
| t+28 s | 0 | 0 | 0.1 | 100 | 0.0451129 | 0.900131 | 0 | 100 | 0 | 100 | 74.271 | 16.3966 | 1 | 0 | 1 | 0 |
| t+30 s | 0 | 0 | 0.1 | 100 | 0.0433413 | 0.866299 | 0 | 100 | 0 | 100 | 74.3312 | 16.3966 | 1 | 0 | 1 | 0 |
| t+32 s | 0 | 0 | 0.1 | 100 | 0.0417257 | 0.833519 | 0 | 100 | 0 | 100 | 74.3896 | 16.3966 | 1 | 0 | 1 | 0 |
| t+34 s | 0 | 0 | 0.1 | 100 | 0.0402717 | 0.803435 | 0 | 100 | 0 | 100 | 74.4461 | 16.3966 | 1 | 0 | 1 | 0 |
| t+36 s | 0 | 0 | 0.1 | 100 | 0.0390189 | 0.776955 | 0 | 100 | 0 | 100 | 74.4977 | 16.3966 | 1 | 0 | 1 | 0 |
| t+38 s | 0 | 0 | 0.1 | 100 | 0.0380219 | 0.754939 | 0 | 100 | 0 | 100 | 74.4998 | 16.3966 | 1 | 0 | 1 | 0 |
| t+40 s | 0 | 0 | 0.1 | 100 | 0.0379832 | 0.750217 | 0 | 100 | 0 | 100 | 75.0698 | 16.3966 | 1 | 0 | 1 | 0 |
| t+42 s | 0 | 0 | 0.1 | 100 | 0.0408841 | 0.802367 | 0 | 100 | 0 | 100 | 75.0698 | 16.3966 | 1 | 0 | 1 | 0 |
| t+44 s | 0 | 0 | 0.1 | 100 | 0.0404734 | 0.797682 | 0 | 100 | 0 | 100 | 75.0699 | 16.3966 | 1 | 0 | 1 | 0 |

fps (results.csv min_fps above); last Perf lines:
```
[   73.513] [t47916] Perf find all (ms a frame, calls a frame): 0.142 ms, 0.60 calls in all: Willie_BP_C 0.030 (0.16), StaticMeshComponent 0.021 (0.06), Blood_BP_P4_C 0.019 (0.06), UI_Dialog_Widget_Fencer_FreeMode_C 0.015 (0.06), RunningBlood_BP_C 0.012 (0.06), AI_BP_C 0.010 (0.06), UI_WIN_C 0.008 (0.03), PrimitiveComponent 0.006 (0.01), Actor 0.004 (0.01), BP_HalfSwordGameMode_C 0.004 (0.01), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), ModularWeaponBP_C 0.001 (0.01), DecalComponent 0.001 (0.01)
[   73.513] [t47916] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.99 ms a frame, tick 0.20 (1 calls), before tick 0.15 (591 calls), after tick 0.36 (591 calls), pose 0.23 (591 calls), fingers 0.01 (591 calls), feet 0.01 (591 calls), finger copy 0.02 (591 calls), body hit 0.01 (17 calls); config reads 108 a frame; log 1 lines a frame, 0.008 ms
[   73.513] [t47916] Perf game thread: 6.40 ms CPU a frame (46% busy)
```
Lines verbatim (player_dismember / player_event / pawn_set / Injury / Cut watch):
```
[   26.047] [t47916] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   26.165] [t47916] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   26.165] [t47916] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 482 958 11
[   26.165] [t47916] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 482 958 95; his thigh_l at 477 950 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 477 950 93 (9 cm from the stump)
[   26.165] [t47916] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   26.166] [t47916] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   26.166] [t47916] Cut watch: Blood_BP_P4_C_2147481606 on his mesh:thigh_l at 483 945 70, 28 cm from the stump
[   26.166] [t47916] Cut watch: Blood_BP_P4_C_2147481599 on cut-off copy:thigh_l at 483 945 70, 28 cm from the stump
[   26.166] [t47916] Cut watch: RunningBlood_BP_C_2147481600 on his mesh:thigh_l at 483 945 70, 28 cm from the stump
[   26.166] [t47916] Cut watch: RunningBlood_BP_C_2147481594 on cut-off copy:thigh_l at 483 945 70, 28 cm from the stump
[   26.170] [t47916] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   26.669] [t47916] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 482 958 11
[   26.669] [t47916] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 482 958 95; his thigh_l at 477 950 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 477 950 93 (9 cm from the stump)
[   26.669] [t47916] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   26.669] [t47916] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   26.670] [t47916] Cut watch: Blood_BP_P4_C_2147481606 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   26.670] [t47916] Cut watch: Blood_BP_P4_C_2147481599 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   26.670] [t47916] Cut watch: RunningBlood_BP_C_2147481600 on his mesh:thigh_l at 483 945 70, 28 cm from the stump
[   27.169] [t47916] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 482 958 11
[   27.169] [t47916] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 482 958 95; his thigh_l at 477 950 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 477 950 93 (9 cm from the stump)
[   27.169] [t47916] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   27.170] [t47916] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   27.170] [t47916] Cut watch: Blood_BP_P4_C_2147481606 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   27.170] [t47916] Cut watch: Blood_BP_P4_C_2147481599 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   27.682] [t47916] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 482 958 11
[   27.682] [t47916] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 482 958 95; his thigh_l at 477 950 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 477 950 93 (9 cm from the stump)
[   27.682] [t47916] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   27.683] [t47916] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   27.683] [t47916] Cut watch: Blood_BP_P4_C_2147481606 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   27.683] [t47916] Cut watch: Blood_BP_P4_C_2147481599 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   28.171] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.88; standing
[   28.183] [t47916] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 482 958 11
[   28.183] [t47916] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 482 958 95; his thigh_l at 477 950 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 477 950 93 (9 cm from the stump)
[   28.183] [t47916] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   28.183] [t47916] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   28.183] [t47916] Cut watch: Blood_BP_P4_C_2147481606 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   28.183] [t47916] Cut watch: Blood_BP_P4_C_2147481599 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   28.696] [t47916] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 482 958 11
[   28.696] [t47916] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 482 958 95; his thigh_l at 477 950 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 477 950 93 (9 cm from the stump)
[   28.696] [t47916] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   28.697] [t47916] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   28.697] [t47916] Cut watch: Blood_BP_P4_C_2147481606 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   28.697] [t47916] Cut watch: Blood_BP_P4_C_2147481599 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   29.196] [t47916] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 482 958 11
[   29.196] [t47916] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 482 958 95; his thigh_l at 477 950 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 477 950 93 (9 cm from the stump)
[   29.196] [t47916] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   29.197] [t47916] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   29.197] [t47916] Cut watch: Blood_BP_P4_C_2147481606 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   29.197] [t47916] Cut watch: Blood_BP_P4_C_2147481599 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   29.698] [t47916] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 482 958 11
[   29.698] [t47916] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 482 958 95; his thigh_l at 477 950 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 477 950 93 (9 cm from the stump)
[   29.698] [t47916] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   29.698] [t47916] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   29.698] [t47916] Cut watch: Blood_BP_P4_C_2147481606 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   29.698] [t47916] Cut watch: Blood_BP_P4_C_2147481599 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   30.171] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   30.211] [t47916] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 482 958 11
[   30.211] [t47916] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 482 958 95; his thigh_l at 477 950 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 477 950 93 (9 cm from the stump)
[   30.211] [t47916] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   30.211] [t47916] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   30.211] [t47916] Cut watch: Blood_BP_P4_C_2147481606 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   30.211] [t47916] Cut watch: Blood_BP_P4_C_2147481599 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   30.725] [t47916] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 482 958 11
[   30.725] [t47916] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 482 958 95; his thigh_l at 477 950 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 477 950 93 (9 cm from the stump)
[   30.725] [t47916] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.87, ball_r 0.87, neck_01 0.82, neck_02 0.82, head 1.00, 
[   30.725] [t47916] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   30.725] [t47916] Cut watch: Blood_BP_P4_C_2147481606 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   30.725] [t47916] Cut watch: Blood_BP_P4_C_2147481599 on his mesh:thigh_l at 477 950 93, 9 cm from the stump
[   32.185] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   34.186] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   36.200] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   38.214] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   40.227] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   42.240] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   44.254] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   46.266] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   48.279] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.90; standing
[   50.286] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.90; standing
[   52.297] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   54.310] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.90; standing
[   56.314] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.90; standing
[   58.316] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
[   60.323] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
[   62.335] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.88; standing
[   64.338] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.88; standing
[   66.352] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.88; standing
[   68.365] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
[   70.378] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
[   72.393] [t47916] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
```

## vr_leg_break

| t | Fallen | Downed | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | leg_broken_l | All_Body_Tonus | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down | inj_leg_l | inj_leg_r |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 0 | 0.173995 | 100 | 0.562226 | 0.989763 | 1 | 100 | 0 | 100 | 72.3981 | 16.3966 | 1 | 0 | 1 | 0 |
| t+2 s | 0 | 0 | 40.707 | 100 | 0.403197 | 0.97061 | 0 | 100 | 0 | 100 | 73.3788 | 16.3966 | 1 | 0 | 0 | 0 |
| t+4 s | 0 | 0 | 60.3312 | 100 | 0.508863 | 0.906542 | 0 | 100 | 0 | 100 | 75.0679 | 16.3966 | 1 | 0 | 0 | 0 |
| t+6 s | 0 | 0 | 80.5786 | 100 | 0.649917 | 0.858413 | 0 | 100 | 0 | 100 | 75.0703 | 16.3966 | 1 | 0 | 0 | 0 |
| t+8 s | 0 | 0 | 100 | 100 | 0.778875 | 0.822482 | 0 | 100 | 0 | 100 | 75.0705 | 16.3966 | 1 | 0 | 0 | 0 |
| t+10 s | 0 | 0 | 100 | 100 | 0.78904 | 0.794685 | 0 | 100 | 0 | 100 | 75.0705 | 16.3966 | 1 | 0 | 0 | 0 |
| t+12 s | 0 | 0 | 100 | 100 | 0.772126 | 0.772637 | 0 | 100 | 0 | 100 | 75.0691 | 16.3966 | 1 | 0 | 0 | 0 |
| t+14 s | 0 | 0 | 100 | 100 | 0.755514 | 0.755513 | 0 | 100 | 0 | 100 | 75.07 | 16.3966 | 1 | 0 | 0 | 0 |
| t+16 s | 0 | 0 | 100 | 100 | 0.78277 | 0.783318 | 0 | 100 | 0 | 100 | 75.0701 | 16.3966 | 1 | 0 | 0 | 0 |
| t+18 s | 0 | 0 | 100 | 100 | 0.803614 | 0.803562 | 0 | 100 | 0 | 100 | 75.0701 | 16.3966 | 1 | 0 | 0 | 0 |
| t+20 s | 0 | 0 | 100 | 100 | 0.790604 | 0.7905 | 0 | 100 | 0 | 100 | 75.0701 | 16.3966 | 1 | 0 | 0 | 0 |
| t+22 s | 0 | 0 | 100 | 100 | 0.776526 | 0.776437 | 0 | 100 | 0 | 100 | 75.0702 | 16.3966 | 1 | 0 | 0 | 0 |
| t+24 s | 0 | 0 | 100 | 100 | 0.765071 | 0.765001 | 0 | 100 | 0 | 100 | 75.0689 | 16.3966 | 1 | 0 | 0 | 0 |
| t+26 s | 0 | 0 | 100 | 100 | 0.824189 | 0.824323 | 0 | 100 | 0 | 100 | 75.0689 | 16.3966 | 1 | 0 | 0 | 0 |
| t+28 s | 0 | 0 | 100 | 100 | 0.822422 | 0.822255 | 0 | 100 | 0 | 100 | 75.0689 | 16.3966 | 1 | 0 | 0 | 0 |
| t+30 s | 0 | 0 | 100 | 100 | 0.809069 | 0.808978 | 0 | 100 | 0 | 100 | 75.069 | 16.3966 | 1 | 0 | 0 | 0 |
| t+32 s | 0 | 0 | 100 | 100 | 0.797139 | 0.79699 | 0 | 100 | 0 | 100 | 75.069 | 16.3966 | 1 | 0 | 0 | 0 |
| t+34 s | 0 | 0 | 100 | 100 | 0.787606 | 0.787491 | 0 | 100 | 0 | 100 | 75.0691 | 16.3966 | 1 | 0 | 0 | 0 |
| t+36 s | 0 | 0 | 100 | 100 | 0.780411 | 0.780327 | 0 | 100 | 0 | 100 | 75.0691 | 16.3966 | 1 | 0 | 0 | 0 |
| t+38 s | 0 | 0 | 100 | 100 | 0.775205 | 0.775146 | 0 | 100 | 0 | 100 | 75.0692 | 16.3966 | 1 | 0 | 0 | 0 |
| t+40 s | 0 | 0 | 100 | 100 | 0.782918 | 0.783936 | 0 | 100 | 0 | 100 | 75.0692 | 16.3966 | 1 | 0 | 0 | 0 |
| t+42 s | 0 | 0 | 100 | 100 | 0.847298 | 0.847466 | 0 | 100 | 0 | 100 | 75.0692 | 16.3966 | 1 | 0 | 0 | 0 |
| t+44 s | 0 | 0 | 100 | 100 | 0.839956 | 0.83979 | 0 | 100 | 0 | 100 | 75.0692 | 16.3966 | 1 | 0 | 0 | 0 |

fps (results.csv min_fps above); last Perf lines:
```
[   73.492] [t29792] Perf find all (ms a frame, calls a frame): 0.164 ms, 0.59 calls in all: Willie_BP_C 0.040 (0.15), StaticMeshComponent 0.029 (0.06), Blood_BP_P4_C 0.016 (0.06), UI_Dialog_Widget_Fencer_FreeMode_C 0.016 (0.06), AI_BP_C 0.011 (0.06), RunningBlood_BP_C 0.010 (0.06), UI_WIN_C 0.009 (0.03), UI_NextFIght_C 0.006 (0.03), UI_Lose_C 0.006 (0.03), UI_DeathDoor_C 0.005 (0.03), Actor 0.005 (0.01), BP_HalfSwordGameMode_C 0.004 (0.01), PrimitiveComponent 0.004 (0.01), DecalComponent 0.001 (0.01), ModularWeaponBP_C 0.001 (0.01)
[   73.492] [t29792] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 1.10 ms a frame, tick 0.23 (1 calls), before tick 0.15 (611 calls), after tick 0.46 (611 calls), pose 0.22 (611 calls), fingers 0.01 (611 calls), feet 0.01 (611 calls), finger copy 0.02 (611 calls), body hit 0.00 (12 calls); config reads 106 a frame; log 1 lines a frame, 0.010 ms
[   73.492] [t29792] Perf game thread: 7.16 ms CPU a frame (52% busy)
```
Lines verbatim (player_dismember / player_event / pawn_set / Injury / Cut watch):
```
[   26.041] [t29792] Script: hsvr.player_event Break Leg L called
[   26.045] [t29792] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 1, broken 1, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   26.740] [t29792] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 25, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
```

## vr_legs_low

| t | Fallen | Downed | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | leg_broken_l | All_Body_Tonus | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down | inj_leg_l | inj_leg_r |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 0 | 5.38255 | 4.46349 | 0.606365 | 0.659159 | 0 | 100 | 0 | 100 | 41.0618 | -8.84492 | 0 | 1 | 1 | 1 |
| t+2 s | 0 | 0 | 22.3762 | 21.4571 | 0.265324 | 0.265532 | 0 | 100 | 0 | 100 | -3.24353 | -53.6895 | 0 | 1 | 1 | 1 |
| t+4 s | 0 | 0 | 38.6657 | 37.7466 | 0.367185 | 0.360255 | 0 | 100 | 0 | 100 | 75.055 | 16.3966 | 1 | 0 | 0 | 0 |
| t+6 s | 0 | 0 | 55.5933 | 54.6742 | 0.516693 | 0.508897 | 0 | 100 | 0 | 100 | 75.055 | 16.3966 | 1 | 0 | 0 | 0 |
| t+8 s | 0 | 0 | 73.214 | 72.2949 | 0.673827 | 0.666075 | 0 | 100 | 0 | 100 | 75.055 | 16.3966 | 1 | 0 | 0 | 0 |
| t+10 s | 0 | 0 | 91.3619 | 90.4429 | 0.833786 | 0.827294 | 0 | 100 | 0 | 100 | 75.055 | 16.3966 | 1 | 0 | 0 | 0 |
| t+12 s | 0 | 0 | 100 | 100 | 0.964795 | 0.963499 | 0 | 100 | 0 | 100 | 75.0549 | 16.3966 | 1 | 0 | 0 | 0 |
| t+14 s | 0 | 0 | 100 | 100 | 0.982971 | 0.982653 | 0 | 100 | 0 | 100 | 75.0549 | 16.3966 | 1 | 0 | 0 | 0 |
| t+16 s | 0 | 0 | 100 | 100 | 0.97289 | 0.972769 | 0 | 100 | 0 | 100 | 75.0549 | 16.3966 | 1 | 0 | 0 | 0 |
| t+18 s | 0 | 0 | 100 | 100 | 0.961278 | 0.961119 | 0 | 100 | 0 | 100 | 75.0549 | 16.3966 | 1 | 0 | 0 | 0 |
| t+20 s | 0 | 0 | 100 | 100 | 0.951143 | 0.950961 | 0 | 100 | 0 | 100 | 75.0552 | 16.3966 | 1 | 0 | 0 | 0 |
| t+22 s | 0 | 0 | 100 | 100 | 0.94248 | 0.942426 | 0 | 100 | 0 | 100 | 75.054 | 16.3966 | 1 | 0 | 0 | 0 |
| t+24 s | 0 | 0 | 100 | 100 | 0.935321 | 0.935275 | 0 | 100 | 0 | 100 | 75.0542 | 16.3966 | 1 | 0 | 0 | 0 |
| t+26 s | 0 | 0 | 100 | 100 | 0.92934 | 0.929302 | 0 | 100 | 0 | 100 | 75.0544 | 16.3966 | 1 | 0 | 0 | 0 |
| t+28 s | 0 | 0 | 100 | 100 | 0.958407 | 0.958982 | 0 | 100 | 0 | 100 | 75.0549 | 16.3966 | 1 | 0 | 0 | 0 |
| t+30 s | 0 | 0 | 100 | 100 | 0.984549 | 0.984526 | 0 | 100 | 0 | 100 | 75.054 | 16.3966 | 1 | 0 | 0 | 0 |
| t+32 s | 0 | 0 | 100 | 100 | 0.974971 | 0.974885 | 0 | 100 | 0 | 100 | 75.054 | 16.3966 | 1 | 0 | 0 | 0 |
| t+34 s | 0 | 0 | 100 | 100 | 0.96288 | 0.9628 | 0 | 100 | 0 | 100 | 75.0541 | 16.3966 | 1 | 0 | 0 | 0 |
| t+36 s | 0 | 0 | 100 | 100 | 0.952255 | 0.952188 | 0 | 100 | 0 | 100 | 75.0543 | 16.3966 | 1 | 0 | 0 | 0 |
| t+38 s | 0 | 0 | 100 | 100 | 0.987542 | 0.987598 | 0 | 100 | 0 | 100 | 75.0543 | 16.3966 | 1 | 0 | 0 | 0 |
| t+40 s | 0 | 0 | 100 | 100 | 0.981995 | 0.981912 | 0 | 100 | 0 | 100 | 75.0543 | 16.3966 | 1 | 0 | 0 | 0 |
| t+42 s | 0 | 0 | 100 | 100 | 0.969268 | 0.969181 | 0 | 100 | 0 | 100 | 75.0543 | 16.3966 | 1 | 0 | 0 | 0 |
| t+44 s | 0 | 0 | 100 | 100 | 0.957601 | 0.957527 | 0 | 100 | 0 | 100 | 75.0544 | 16.3966 | 1 | 0 | 0 | 0 |

fps (results.csv min_fps above); last Perf lines:
```
[   71.929] [t50976] Perf: game has 79378 objects, 835 actors, 2 Willies, 12 weapons, 2 AIs, 73 decals, 1641 primitives (201 simulating, 1 of them skeletal); counted in 3.0 ms (once a minute)
[   71.929] [t50976] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 1.07 ms a frame, tick 0.26 (1 calls), before tick 0.14 (624 calls), after tick 0.41 (624 calls), pose 0.21 (624 calls), fingers 0.01 (624 calls), feet 0.01 (624 calls), finger copy 0.02 (624 calls), body hit 0.00 (42 calls); config reads 106 a frame; log 1 lines a frame, 0.010 ms
[   71.929] [t50976] Perf game thread: 5.32 ms CPU a frame (38% busy)
```
Lines verbatim (player_dismember / player_event / pawn_set / Injury / Cut watch):
```
[   26.378] [t50976] Script: hsvr.pawn_set Leg_L Health = 1 (set)
[   26.383] [t50976] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 1, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   26.490] [t50976] Script: hsvr.pawn_set Leg_R Health = 1 (set)
[   26.495] [t50976] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 2, broken 0, dislocated 0), right leg OUT (health 1, broken 0, dislocated 0); back broken 0; walk speed x0.00; DOWN (both legs: fallen)
[   26.495] [t50976] Injury: both legs out, he falls over: physics on, the mod stops posing you; the view stays on his head
[   28.497] [t50976] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 19, broken 0, dislocated 0), right leg OUT (health 18, broken 0, dislocated 0); back broken 0; walk speed x0.00; DOWN (both legs: fallen)
[   29.220] [t50976] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 25, broken 0, dislocated 0), right leg OUT (health 24, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   29.220] [t50976] Injury: a leg recovered after 2.7 s: physics off, posed from the headset again (capsule moved 11 cm while down; pelvis was 58 cm from it)
[   29.333] [t50976] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 26, broken 0, dislocated 0), right leg ok (health 25, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
```

## vr_leg_low_one

| t | Fallen | Downed | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | leg_broken_l | All_Body_Tonus | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down | inj_leg_l | inj_leg_r |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 0 | 5.33137 | 100 | 0.599047 | 0.983745 | 0 | 100 | 0 | 100 | 75.0757 | 16.3966 | 1 | 0 | 1 | 0 |
| t+2 s | 0 | 0 | 22.1811 | 100 | 0.263577 | 0.984898 | 0 | 100 | 0 | 100 | 75.0757 | 16.3966 | 1 | 0 | 1 | 0 |
| t+4 s | 0 | 0 | 39.6929 | 100 | 0.361069 | 0.970913 | 0 | 100 | 0 | 100 | 75.0757 | 16.3966 | 1 | 0 | 0 | 0 |
| t+6 s | 0 | 0 | 57.0378 | 100 | 0.514666 | 0.957651 | 0 | 100 | 0 | 100 | 75.0749 | 16.3966 | 1 | 0 | 0 | 0 |
| t+8 s | 0 | 0 | 75.532 | 100 | 0.677604 | 0.946793 | 0 | 100 | 0 | 100 | 75.0754 | 16.3966 | 1 | 0 | 0 | 0 |
| t+10 s | 0 | 0 | 94.3735 | 100 | 0.846255 | 0.938265 | 0 | 100 | 0 | 100 | 75.0754 | 16.3966 | 1 | 0 | 0 | 0 |
| t+12 s | 0 | 0 | 100 | 100 | 0.919529 | 0.931712 | 0 | 100 | 0 | 100 | 75.0738 | 16.3966 | 1 | 0 | 0 | 0 |
| t+14 s | 0 | 0 | 100 | 100 | 0.924121 | 0.926438 | 0 | 100 | 0 | 100 | 75.0745 | 16.3966 | 1 | 0 | 0 | 0 |
| t+16 s | 0 | 0 | 100 | 100 | 0.934782 | 0.936765 | 0 | 100 | 0 | 100 | 75.0745 | 16.3966 | 1 | 0 | 0 | 0 |
| t+18 s | 0 | 0 | 100 | 100 | 0.983451 | 0.983673 | 0 | 100 | 0 | 100 | 75.0744 | 16.3966 | 1 | 0 | 0 | 0 |
| t+20 s | 0 | 0 | 100 | 100 | 0.977144 | 0.9771 | 0 | 100 | 0 | 100 | 75.0747 | 16.3966 | 1 | 0 | 0 | 0 |
| t+22 s | 0 | 0 | 100 | 100 | 0.965172 | 0.965096 | 0 | 100 | 0 | 100 | 75.0749 | 16.3966 | 1 | 0 | 0 | 0 |
| t+24 s | 0 | 0 | 100 | 100 | 0.954314 | 0.954246 | 0 | 100 | 0 | 100 | 75.0749 | 16.3966 | 1 | 0 | 0 | 0 |
| t+26 s | 0 | 0 | 100 | 100 | 0.987486 | 0.987557 | 0 | 100 | 0 | 100 | 75.0749 | 16.3966 | 1 | 0 | 0 | 0 |
| t+28 s | 0 | 0 | 100 | 100 | 0.982895 | 0.982731 | 0 | 100 | 0 | 100 | 75.0751 | 16.3966 | 1 | 0 | 0 | 0 |
| t+30 s | 0 | 0 | 100 | 100 | 0.97022 | 0.970046 | 0 | 100 | 0 | 100 | 75.0753 | 16.3966 | 1 | 0 | 0 | 0 |
| t+32 s | 0 | 0 | 100 | 100 | 0.958482 | 0.958332 | 0 | 100 | 0 | 100 | 75.0754 | 16.3966 | 1 | 0 | 0 | 0 |
| t+34 s | 0 | 0 | 100 | 100 | 0.948527 | 0.948464 | 0 | 100 | 0 | 100 | 75.0761 | 16.3966 | 1 | 0 | 0 | 0 |
| t+36 s | 0 | 0 | 100 | 100 | 0.940216 | 0.940163 | 0 | 100 | 0 | 100 | 75.0766 | 16.3966 | 1 | 0 | 0 | 0 |
| t+38 s | 0 | 0 | 100 | 100 | 0.933287 | 0.933243 | 0 | 100 | 0 | 100 | 75.0768 | 16.3966 | 1 | 0 | 0 | 0 |
| t+40 s | 0 | 0 | 100 | 100 | 0.927516 | 0.927479 | 0 | 100 | 0 | 100 | 75.0737 | 16.3966 | 1 | 0 | 0 | 0 |
| t+42 s | 0 | 0 | 100 | 100 | 0.981043 | 0.981178 | 0 | 100 | 0 | 100 | 75.0738 | 16.3966 | 1 | 0 | 0 | 0 |
| t+44 s | 0 | 0 | 100 | 100 | 0.980455 | 0.980382 | 0 | 100 | 0 | 100 | 75.0738 | 16.3966 | 1 | 0 | 0 | 0 |

fps (results.csv min_fps above); last Perf lines:
```
[   73.074] [t44240] Perf find all (ms a frame, calls a frame): 0.143 ms, 0.58 calls in all: Willie_BP_C 0.037 (0.15), StaticMeshComponent 0.019 (0.05), AI_BP_C 0.014 (0.06), Actor 0.014 (0.01), Blood_BP_P4_C 0.013 (0.06), UI_Dialog_Widget_Fencer_FreeMode_C 0.011 (0.05), RunningBlood_BP_C 0.008 (0.06), UI_WIN_C 0.007 (0.03), PrimitiveComponent 0.006 (0.01), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.003 (0.03), UI_DeathDoor_C 0.003 (0.03), BP_HalfSwordGameMode_C 0.002 (0.01), DecalComponent 0.001 (0.01), ModularWeaponBP_C 0.001 (0.01)
[   73.074] [t44240] Perf: 72.0 fps (frame 13.9 ms mean, 15 worst) over 2 s; mod 0.88 ms a frame, tick 0.19 (1 calls), before tick 0.12 (602 calls), after tick 0.35 (602 calls), pose 0.18 (602 calls), fingers 0.01 (602 calls), feet 0.01 (602 calls), finger copy 0.02 (602 calls), body hit 0.00 (9 calls); config reads 106 a frame; log 1 lines a frame, 0.008 ms
[   73.074] [t44240] Perf game thread: 4.88 ms CPU a frame (35% busy)
```
Lines verbatim (player_dismember / player_event / pawn_set / Injury / Cut watch):
```
[   25.623] [t44240] Script: hsvr.pawn_set Leg_L Health = 1 (set)
[   25.627] [t44240] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 1, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   27.627] [t44240] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 18, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.85; standing
[   28.474] [t44240] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 25, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
```
