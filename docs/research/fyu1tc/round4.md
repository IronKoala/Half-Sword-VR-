# fyu1tc round 4: leg give-way fix, list-r3 (test only, no install)

Built commit **1dc20ac6** (branch claude/project-thread-fyu1tc), main.dll SHA1 **EC4DC3DA** (EC4DC3DAA6E1F8795B95CE9EB0B27FB856B1DAB7). Test copy C:\HalfSword\VR\tests\fyu1tc, tools\pctest\run-suite.ps1 -Copy, list tools\pctest\cases\leg-injury\list-r3.txt.
Raw results: HSVR-Private\fyu1tc\round-4\ (copy of suite-fyu1tc-r4-2026-12-12T040636Z).

## What it shows

- **Verdict for the install gate:** r3_vr_calf_cut, r3_vr_thigh_cut (fresh re-run), r3_vr_legs_low2, r3_vr_leg_low1 all pass (0 failed expects). The shared-run r3_vr_thigh_cut (2 fails) and r3_vr_calf_getup (1 fail) passed in their fresh launches.
- **The fix works most of the time:** VR calf cut: Fallen=1, posed=0, inj_down=1 from t+0 to t+44, head_z about -43 (flat: -70). Fresh thigh cut: down the whole 44 s (head about 12). Leg health alone never drops him (legs_low2 / leg_low1 stay posed, head 75).
- **Flaky: he can get back up on a cut-off leg.** In the two shared-run failures the mod ended "legs down" after 2.4 s and 0.5 s because the game's Fallen flag went 1 -> 0 while he was still falling, and posed him upright on the cut leg for the rest of the run (verbatim, r3_vr_calf_getup):
  `Injury: legs down over after 0.5 s: the game has him up (Fallen cleared); Get Up Rate 0.00, Stamina 100, Leg L Tonus 0.92, Leg R Tonus 0.61`
  `Injury: he is up from his legs giving way after 0.5 s: physics off, posed from the headset again (capsule moved 797 cm while down; pelvis was 63 cm from it)`
  Get Up Rate was 0 both times, so "Fallen cleared" alone is not "the game has him up". Suggested follow-up: also require Get Up Rate > 0 (or a minimum time down / cut leg = never up by itself).
- **Capsule runs off while he is down:** "capsule moved 1242 cm" / "797 cm while down"; in r3_vr_thigh_getup head_z falls steadily from -70 to -506 by t+44 (stick forward from t+12), i.e. the body leaves the floor level (likely pulled/fell below the room). Passed its expects, but worth a look.
- **Flat both legs broken:** Fallen only from t+16 (health already back to 100 by t+8); VR both legs broken: down until t+12, then posed and standing.
- fps: five VR cases SLOW (min 19.4-56.2 fps; another session's test games were running at the same time); flat cases 71-72 fps. Restores of main.dll/ini/GameProgress.sav/Settings.sav all True.
## results.csv
```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
r3_flat_calf_getup,shared,1,1,253,0,pass,54,433 708,,71.3
r3_flat_thigh_getup,shared,2,1,253,0,pass,53,482 958,,71.6
r3_flat_legs_broken,shared,3,1,253,0,pass,54,482 958,,72
r3_vr_calf_cut,shared,4,1,256,0,SLOW,55,482 958,,44.7
r3_vr_thigh_cut,shared,5,1,254,2,FAIL,57,722 1001,replay-2026-12-11_22-12-59.csv,68.1
r3_vr_calf_getup,shared,6,1,253,1,FAIL,53,433 708,replay-2026-12-11_22-13-37.csv,70.3
r3_vr_thigh_getup,shared,7,1,254,0,pass,54,433 708,,70.6
r3_vr_legs_broken,shared,8,1,253,0,pass,53,433 708,,71.6
r3_vr_legs_low2,shared,9,1,264,0,SLOW,53,722 442,,19.4
r3_vr_leg_low1,shared,10,1,259,0,SLOW,54,482 958,,56.2
r3_vr_thigh_cut,fresh,11,1,256,0,SLOW,53,482 958,,50.6
r3_vr_calf_getup,fresh,12,1,254,0,SLOW,54,1010 708,,21.4
```

## r3_flat_calf_getup

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 100 | 0.1 | 0.995534 | 0.679215 | 0 | 100 | 44.2669 | -5.98204 | 0 | 0 |
| t+2 s | 0 | 100 | 0.1 | 0.999215 | 0.134825 | 0 | 100 | 13.4014 | -34.2307 | 0 | 0 |
| t+4 s | 0 | 100 | 0.1 | 0.997982 | 0.062078 | 0 | 100 | -13.5045 | -39.1198 | 0 | 0 |
| t+6 s | 1 | 100 | 0.1 | 0.919598 | 0.048226 | 0 | 100 | -41.5472 | -63.9846 | 0 | 0 |
| t+8 s | 1 | 100 | 0.1 | 0.456993 | 0.0234003 | 0 | 100 | -70.5909 | -63.2855 | 0 | 0 |
| t+10 s | 1 | 100 | 0.1 | 0.293319 | 0.0149606 | 0 | 100 | -70.6227 | -63.3074 | 0 | 0 |
| t+12 s | 1 | 100 | 0.1 | 0.257874 | 0.0131503 | 0 | 100 | -70.6222 | -63.3069 | 0 | 0 |
| t+14 s | 1 | 100 | 0.1 | 0.25133 | 0.0163425 | 0.0578721 | 100 | -70.6789 | -63.3 | 0 | 0 |
| t+16 s | 1 | 100 | 0.1 | 0.250189 | 0.0179908 | 0.056951 | 100 | -70.7722 | -63.2853 | 0 | 0 |
| t+18 s | 1 | 100 | 0.1 | 0.25 | 0.0181482 | 0.0564574 | 100 | -70.9074 | -63.2743 | 0 | 0 |
| t+20 s | 1 | 100 | 0.1 | 0.25 | 0.0180476 | 0.055466 | 100 | -70.6566 | -63.2973 | 0 | 0 |
| t+22 s | 1 | 100 | 0.1 | 0.25 | 0.0181334 | 0.0564048 | 100 | -69.6828 | -63.3661 | 0 | 0 |
| t+24 s | 1 | 100 | 0.1 | 0.25 | 0.0181173 | 0.0561577 | 100 | -69.033 | -63.4974 | 0 | 0 |
| t+26 s | 1 | 100 | 0.1 | 0.25 | 0.0181478 | 0.0564626 | 100 | -68.5633 | -63.6729 | 0 | 0 |
| t+28 s | 1 | 100 | 0.1 | 0.25 | 0.017936 | 0.0543363 | 100 | -68.1415 | -63.8558 | 0 | 0 |
| t+30 s | 1 | 100 | 0.1 | 0.25 | 0.0181293 | 0.0565565 | 100 | -61.6691 | -64.1983 | 0 | 0 |
| t+32 s | 1 | 100 | 0.1 | 0.25 | 0.0196723 | 0.0716735 | 100 | -56.0003 | -64.9185 | 0 | 0 |
| t+34 s | 1 | 100 | 0.1 | 0.25 | 0.0197092 | 0.0720927 | 100 | -56.0284 | -64.9216 | 0 | 0 |
| t+36 s | 1 | 100 | 0.1 | 0.25 | 0.0196903 | 0.0721863 | 100 | -56.1127 | -64.9256 | 0 | 0 |
| t+38 s | 1 | 100 | 0.1 | 0.25 | 0.0196679 | 0.0716696 | 100 | -56.1909 | -64.9286 | 0 | 0 |
| t+40 s | 1 | 100 | 0.1 | 0.25 | 0.0197049 | 0.0719988 | 100 | -56.2129 | -64.9375 | 0 | 0 |
| t+42 s | 1 | 100 | 0.1 | 0.25 | 0.0136048 | 0.0107526 | 100 | -57.5607 | -64.9379 | 0 | 0 |
| t+44 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0.00106671 | 100 | -68.7126 | -63.8763 | 0 | 0 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   72.443] [t33724] Perf: game has 79797 objects, 829 actors, 2 Willies, 12 weapons, 2 AIs, 82 decals, 1632 primitives (199 simulating, 3 of them skeletal); counted in 2.9 ms (once a minute)
[   72.443] [t33724] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.34 ms a frame, tick 0.18 (1 calls), before tick 0.09 (456 calls), after tick 0.04 (456 calls), pose 0.01 (456 calls), fingers 0.01 (456 calls), feet 0.01 (456 calls), finger copy 0.01 (456 calls), body hit 0.00 (82 calls); config reads 502 a frame; log 0 lines a frame, 0.003 ms
[   72.443] [t33724] Perf game thread: 4.67 ms CPU a frame (34% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   25.420] [t33724] Script: hsvr.input_mode keyboard
[   27.032] [t33724] Script: hsvr.player_dismember: Dismember Function Initiate(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   27.149] [t33724] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   39.531] [t33724] Script: hsvr.input 'Move Forward' 1.00 for 28.00 s
```

## r3_flat_thigh_getup

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 0.1 | 100 | 0.649164 | 0.963402 | 0 | 100 | 41.8222 | -8.78045 | 0 | 0 |
| t+2 s | 1 | 0.1 | 100 | 0.126095 | 0.896428 | 0 | 100 | -30.6852 | -47.4908 | 0 | 0 |
| t+4 s | 1 | 0.1 | 100 | 0.0346891 | 0.46859 | 0 | 100 | -70.2186 | -47.0457 | 0 | 0 |
| t+6 s | 1 | 0.1 | 100 | 0.0166791 | 0.298532 | 0 | 100 | -69.458 | -57.8898 | 0 | 0 |
| t+8 s | 1 | 0.1 | 100 | 0.013408 | 0.25906 | 0 | 100 | -69.3071 | -58.161 | 0 | 0 |
| t+10 s | 1 | 0.1 | 100 | 0.0127589 | 0.251541 | 0 | 100 | -69.315 | -58.2248 | 0 | 0 |
| t+12 s | 1 | 0.1 | 100 | 0.01275 | 0.250224 | 0 | 100 | -69.3135 | -58.2654 | 0 | 0 |
| t+14 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -68.9643 | -58.4115 | 0 | 0 |
| t+16 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -68.9677 | -58.4044 | 0 | 0 |
| t+18 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -68.9706 | -58.3904 | 0 | 0 |
| t+20 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -68.969 | -58.3714 | 0 | 0 |
| t+22 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -68.9551 | -58.3608 | 0 | 0 |
| t+24 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -68.9323 | -58.3759 | 0 | 0 |
| t+26 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -68.917 | -58.4041 | 0 | 0 |
| t+28 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -68.9139 | -58.4167 | 0 | 0 |
| t+30 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -68.9187 | -58.4019 | 0 | 0 |
| t+32 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -68.9233 | -58.3919 | 0 | 0 |
| t+34 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -68.9256 | -58.3906 | 0 | 0 |
| t+36 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -66.7539 | -58.9393 | 0 | 0 |
| t+38 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -67.2176 | -58.8156 | 0 | 0 |
| t+40 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -67.2436 | -58.8076 | 0 | 0 |
| t+42 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -67.4834 | -58.8127 | 0 | 0 |
| t+44 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -67.4942 | -58.8104 | 0 | 0 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   69.762] [t48828] Perf find all (ms a frame, calls a frame): 0.068 ms, 0.31 calls in all: UI_Dialog_Widget_Fencer_FreeMode_C 0.016 (0.06), Willie_BP_C 0.016 (0.08), AI_BP_C 0.013 (0.05), UI_WIN_C 0.007 (0.03), BP_HalfSwordGameMode_C 0.004 (0.01), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03)
[   69.762] [t48828] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.36 ms a frame, tick 0.19 (1 calls), before tick 0.09 (454 calls), after tick 0.04 (454 calls), pose 0.01 (454 calls), fingers 0.01 (454 calls), feet 0.01 (454 calls), finger copy 0.01 (454 calls), body hit 0.00 (83 calls), weapon hit 0.00 (9 calls), weapon hit post 0.01 (9 calls); config reads 509 a frame; log 0 lines a frame, 0.003 ms
[   69.762] [t48828] Perf game thread: 4.56 ms CPU a frame (33% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   24.641] [t48828] Script: hsvr.input_mode keyboard
[   26.225] [t48828] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   26.341] [t48828] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   38.724] [t48828] Script: hsvr.input 'Move Forward' 1.00 for 28.00 s
```

## r3_flat_legs_broken

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 0.190738 | 0.182162 | 0.568441 | 0.560546 | 0 | 100 | 35.2656 | -11.1533 | 0 | 0 |
| t+2 s | 0 | 41.5989 | 41.7395 | 0.38859 | 0.388874 | 0 | 100 | 12.8258 | -34.0828 | 0 | 0 |
| t+4 s | 0 | 64.3884 | 64.5618 | 0.461884 | 0.462537 | 0 | 100 | -12.502 | -62.5327 | 0 | 0 |
| t+6 s | 0 | 91.1064 | 91.3041 | 0.556846 | 0.557451 | 0 | 100 | -8.02788 | -58.1461 | 0 | 0 |
| t+8 s | 0 | 100 | 100 | 0.55983 | 0.559433 | 0 | 100 | -8.1232 | -58.101 | 0 | 0 |
| t+10 s | 0 | 100 | 100 | 0.49408 | 0.493598 | 0 | 100 | -7.86849 | -57.9713 | 0 | 0 |
| t+12 s | 0 | 100 | 100 | 0.368133 | 0.36302 | 0 | 100 | -8.64994 | -58.1258 | 0 | 0 |
| t+14 s | 1 | 100 | 100 | 0.120583 | 0.126674 | 0 | 100 | -46.9099 | -64.1624 | 0 | 0 |
| t+16 s | 1 | 100 | 100 | 0.396138 | 0.39525 | 0 | 100 | -58.477 | -63.956 | 0 | 0 |
| t+18 s | 1 | 100 | 100 | 0.290987 | 0.290559 | 0 | 100 | -58.1405 | -63.8998 | 0 | 0 |
| t+20 s | 1 | 100 | 100 | 0.258065 | 0.25797 | 0 | 100 | -58.1504 | -63.8953 | 0 | 0 |
| t+22 s | 1 | 100 | 100 | 0.251384 | 0.251367 | 0 | 100 | -58.1551 | -63.8934 | 0 | 0 |
| t+24 s | 1 | 100 | 100 | 0.250203 | 0.2502 | 0 | 100 | -58.1568 | -63.893 | 0 | 0 |
| t+26 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -58.1573 | -63.8929 | 0 | 0 |
| t+28 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -58.1573 | -63.8929 | 0 | 0 |
| t+30 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -58.1573 | -63.8929 | 0 | 0 |
| t+32 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -58.2738 | -63.8912 | 0 | 0 |
| t+34 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -58.3828 | -63.8872 | 0 | 0 |
| t+36 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -58.4418 | -63.8845 | 0 | 0 |
| t+38 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -58.4629 | -63.8835 | 0 | 0 |
| t+40 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -58.459 | -63.8836 | 0 | 0 |
| t+42 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -58.4448 | -63.884 | 0 | 0 |
| t+44 s | 1 | 100 | 100 | 0.25 | 0.25 | 0 | 100 | -58.418 | -63.8846 | 0 | 0 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   70.517] [t47760] Perf: game has 79284 objects, 826 actors, 2 Willies, 12 weapons, 2 AIs, 74 decals, 1618 primitives (195 simulating, 2 of them skeletal); counted in 3.0 ms (once a minute)
[   70.517] [t47760] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.34 ms a frame, tick 0.17 (1 calls), before tick 0.09 (454 calls), after tick 0.04 (454 calls), pose 0.01 (454 calls), fingers 0.01 (454 calls), feet 0.01 (454 calls), finger copy 0.01 (454 calls), body hit 0.00 (109 calls), weapon hit 0.00 (9 calls), weapon hit post 0.01 (9 calls); config reads 509 a frame; log 0 lines a frame, 0.003 ms
[   70.517] [t47760] Perf game thread: 4.77 ms CPU a frame (34% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   23.444] [t47760] Script: hsvr.input_mode keyboard
[   25.041] [t47760] Script: hsvr.player_event Break Leg L called
[   25.041] [t47760] Script: hsvr.player_event Break Leg R called
```

## r3_vr_calf_cut

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 100 | 0.1 | 0.930453 | 0.643282 | 0 | 100 | 9.9735 | -19.5987 | 0 | 1 |
| t+2 s | 1 | 100 | 0.1 | 0.474224 | 0.103604 | 0 | 100 | -35.0193 | -40.8473 | 0 | 1 |
| t+4 s | 1 | 100 | 0.1 | 0.297727 | 0.0257697 | 0 | 100 | -41.7598 | -39.1974 | 0 | 1 |
| t+6 s | 1 | 100 | 0.1 | 0.259063 | 0.0147094 | 0 | 100 | -42.2019 | -39.0686 | 0 | 1 |
| t+8 s | 1 | 100 | 0.1 | 0.251482 | 0.0130135 | 0 | 100 | -43.6355 | -38.8236 | 0 | 1 |
| t+10 s | 1 | 100 | 0.1 | 0.250214 | 0.01275 | 0 | 100 | -43.6229 | -38.8798 | 0 | 1 |
| t+12 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -43.6165 | -38.8814 | 0 | 1 |
| t+14 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -43.7239 | -38.8728 | 0 | 1 |
| t+16 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -43.7353 | -38.8727 | 0 | 1 |
| t+18 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -43.9424 | -38.8601 | 0 | 1 |
| t+20 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -44.1355 | -38.8616 | 0 | 1 |
| t+22 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -44.1427 | -38.8617 | 0 | 1 |
| t+24 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -44.1478 | -38.8616 | 0 | 1 |
| t+26 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -44.151 | -38.8617 | 0 | 1 |
| t+28 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -44.1548 | -38.8621 | 0 | 1 |
| t+30 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -44.1593 | -38.8621 | 0 | 1 |
| t+32 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -44.1632 | -38.8622 | 0 | 1 |
| t+34 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -44.1739 | -38.8543 | 0 | 1 |
| t+36 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -42.1821 | -38.5332 | 0 | 1 |
| t+38 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -42.296 | -38.4651 | 0 | 1 |
| t+40 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -42.289 | -38.4722 | 0 | 1 |
| t+42 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -42.2863 | -38.4753 | 0 | 1 |
| t+44 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -42.2818 | -38.4783 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   70.720] [t12200] Perf: game has 79633 objects, 841 actors, 2 Willies, 12 weapons, 2 AIs, 182 decals, 1633 primitives (198 simulating, 2 of them skeletal); counted in 3.5 ms (once a minute)
[   70.720] [t12200] Perf: 44.7 fps (frame 22.4 ms mean, 1091 worst) over 3 s; mod 0.36 ms a frame, tick 0.19 (1 calls), before tick 0.09 (424 calls), after tick 0.04 (424 calls), pose 0.02 (424 calls), fingers 0.01 (424 calls), feet 0.01 (424 calls), finger copy 0.01 (424 calls), body hit 0.00 (51 calls), weapon hit 0.00 (3 calls), weapon hit post 0.00 (3 calls); config reads 472 a frame; log 0 lines a frame, 0.004 ms
[   70.720] [t12200] Perf game thread: 5.04 ms CPU a frame (23% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   24.333] [t12200] Script: hsvr.player_dismember: Dismember Function Initiate(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   24.449] [t12200] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   24.449] [t12200] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 482 958 11
[   24.449] [t12200] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 490 954 93; his calf_r at 487 951 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 487 951 55 (38 cm from the stump)
[   24.450] [t12200] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   24.450] [t12200] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   24.450] [t12200] Cut watch: Blood_BP_P4_C_2147481730 on his mesh:calf_r at 490 952 40, 54 cm from the stump
[   24.450] [t12200] Cut watch: Blood_BP_P4_C_2147481723 on cut-off copy:calf_r at 490 952 40, 54 cm from the stump
[   24.450] [t12200] Cut watch: RunningBlood_BP_C_2147481724 on his mesh:calf_r at 490 952 40, 54 cm from the stump
[   24.450] [t12200] Cut watch: RunningBlood_BP_C_2147481718 on cut-off copy:calf_r at 490 952 40, 54 cm from the stump
[   24.454] [t12200] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.97, Leg R Tonus 0.97)
[   24.454] [t12200] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[   24.454] [t12200] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   24.476] [t12200] Injury: the game has him Fallen 0.0 s after his legs gave way
[   26.461] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[   28.462] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   30.463] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   32.473] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   34.486] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   36.487] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   38.491] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   40.506] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   42.506] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   44.519] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   46.532] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   48.547] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   50.559] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   52.561] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   54.574] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   56.574] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   58.588] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   60.589] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   62.601] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   64.601] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   66.602] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   68.602] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   70.715] [t12200] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r3_vr_thigh_cut

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 0.1 | 100 | 0.669799 | 0.932733 | 0 | 100 | 4.33537 | -31.4051 | 0 | 1 |
| t+2 s | 1 | 0.1 | 100 | 0.104662 | 0.423276 | 0 | 100 | 74.5226 | 16.3974 | 1 | 0 |
| t+4 s | 0 | 0.1 | 100 | 0.048353 | 0.73268 | 0 | 100 | 73.9098 | 16.4349 | 1 | 0 |
| t+6 s | 0 | 0.1 | 100 | 0.0475832 | 0.903461 | 0 | 100 | 73.9903 | 16.3965 | 1 | 0 |
| t+8 s | 0 | 0.1 | 100 | 0.0463103 | 0.915851 | 0 | 100 | 74.065 | 16.3965 | 1 | 0 |
| t+10 s | 0 | 0.1 | 100 | 0.0458396 | 0.901011 | 0 | 100 | 74.1362 | 16.3966 | 1 | 0 |
| t+12 s | 0 | 0.1 | 100 | 0.0469139 | 0.931849 | 0 | 100 | 74.209 | 16.3966 | 1 | 0 |
| t+14 s | 0 | 0.1 | 100 | 0.0440287 | 0.888548 | 0 | 100 | 74.2695 | 16.3966 | 1 | 0 |
| t+16 s | 0 | 0.1 | 100 | 0.0412182 | 0.834738 | 0 | 100 | 74.3297 | 16.3966 | 1 | 0 |
| t+18 s | 0 | 0.1 | 100 | 0.0384184 | 0.779571 | 0 | 100 | 74.3869 | 16.3966 | 1 | 0 |
| t+20 s | 0 | 0.1 | 100 | 0.0356626 | 0.725376 | 0 | 100 | 74.4387 | 16.3966 | 1 | 0 |
| t+22 s | 0 | 0.1 | 100 | 0.0330322 | 0.672505 | 0 | 100 | 74.4392 | 16.3966 | 1 | 0 |
| t+24 s | 0 | 0.1 | 100 | 0.0307809 | 0.624701 | 0 | 100 | 74.4386 | 16.3966 | 1 | 0 |
| t+26 s | 0 | 0.1 | 100 | 0.0291871 | 0.587237 | 0 | 100 | 74.4381 | 16.3966 | 1 | 0 |
| t+28 s | 0 | 0.1 | 100 | 0.00986906 | 0.612284 | 0 | 100.026 | 74.488 | 16.3989 | 1 | 0 |
| t+30 s | 0 | 0.1 | 100 | 0.0289958 | 0.626273 | 0 | 100 | 75.1934 | 16.5438 | 1 | 0 |
| t+32 s | 0 | 0.1 | 100 | 0.0332404 | 0.659405 | 0 | 100 | 75.0085 | 16.3591 | 1 | 0 |
| t+34 s | 0 | 0.1 | 100 | 0.0339716 | 0.667228 | 0 | 100 | 75.0467 | 16.396 | 1 | 0 |
| t+36 s | 0 | 0.1 | 100 | 0.0375247 | 0.736817 | 0 | 100 | 75.0488 | 16.3966 | 1 | 0 |
| t+38 s | 0 | 0.1 | 100 | 0.0403074 | 0.790472 | 0 | 100 | 75.0488 | 16.3966 | 1 | 0 |
| t+40 s | 0 | 0.1 | 100 | 0.0407185 | 0.796987 | 0 | 100 | 75.0488 | 16.3966 | 1 | 0 |
| t+42 s | 0 | 0.1 | 100 | 0.0408029 | 0.800093 | 0 | 100 | 75.0488 | 16.3966 | 1 | 0 |
| t+44 s | 0 | 0.1 | 100 | 0.0409395 | 0.802777 | 0 | 100 | 75.0488 | 16.3966 | 1 | 0 |

FAILED expects: 2
```
[   71.823] [t37444] EXPECT FAIL: var:Fallen = 1 (is 0) - still down at t+44 like flat
[   71.920] [t37444] EXPECT FAIL: posed = 0 (is 1) - not posed while down
```

fps (results.csv min_fps above); last Perf lines:
```
[   71.087] [t37444] Perf find all (ms a frame, calls a frame): 0.112 ms, 0.55 calls in all: Willie_BP_C 0.027 (0.15), StaticMeshComponent 0.026 (0.06), UI_Dialog_Widget_Fencer_FreeMode_C 0.013 (0.06), Blood_BP_P4_C 0.008 (0.06), AI_BP_C 0.008 (0.06), RunningBlood_BP_C 0.007 (0.06), UI_WIN_C 0.007 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.003 (0.01)
[   71.087] [t37444] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.87 ms a frame, tick 0.18 (1 calls), before tick 0.12 (615 calls), after tick 0.32 (615 calls), pose 0.21 (615 calls), fingers 0.01 (615 calls), feet 0.01 (615 calls), finger copy 0.02 (615 calls), body hit 0.00 (12 calls); config reads 106 a frame; log 1 lines a frame, 0.008 ms
[   71.087] [t37444] Perf game thread: 5.53 ms CPU a frame (40% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   27.510] [t37444] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   27.626] [t37444] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   27.627] [t37444] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 1001 11
[   27.627] [t37444] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 722 1001 95; his thigh_l at 713 1000 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 713 1000 93 (9 cm from the stump)
[   27.627] [t37444] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   27.627] [t37444] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   27.627] [t37444] Cut watch: Blood_BP_P4_C_2147481674 on his mesh:thigh_l at 713 992 70, 28 cm from the stump
[   27.627] [t37444] Cut watch: Blood_BP_P4_C_2147481667 on cut-off copy:thigh_l at 713 992 70, 28 cm from the stump
[   27.627] [t37444] Cut watch: RunningBlood_BP_C_2147481668 on his mesh:thigh_l at 713 992 70, 28 cm from the stump
[   27.627] [t37444] Cut watch: RunningBlood_BP_C_2147481662 on cut-off copy:thigh_l at 713 992 70, 28 cm from the stump
[   27.631] [t37444] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.99, Leg R Tonus 0.99)
[   27.631] [t37444] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[   27.631] [t37444] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   27.681] [t37444] Injury: the game has him Fallen 0.0 s after his legs gave way
[   29.644] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.79; DOWN (legs gave way: the game's body until it has him up)
[   30.033] [t37444] Injury: legs down over after 2.4 s: the game has him up (Fallen cleared); Get Up Rate 0.00, Stamina 100, Leg L Tonus 0.10, Leg R Tonus 0.42
[   30.033] [t37444] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.79; standing
[   30.033] [t37444] Injury: he is up from his legs giving way after 2.4 s: physics off, posed from the headset again (capsule moved 1242 cm while down; pelvis was 125 cm from it)
[   30.046] [t37444] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 1001 11
[   30.046] [t37444] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 5 21 -166; his thigh_l at -4 20 -168 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 713 1000 93 (1235 cm from the stump)
[   30.046] [t37444] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.87, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   30.046] [t37444] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   30.047] [t37444] Cut watch: Blood_BP_P4_C_2147481674 on his mesh:thigh_l at -5 1 -184, 29 cm from the stump
[   30.047] [t37444] Cut watch: Blood_BP_P4_C_2147481667 on his mesh:thigh_l at -4 20 -168, 9 cm from the stump
[   30.556] [t37444] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 1001 11
[   30.556] [t37444] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 5 21 97; his thigh_l at 4 13 95 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 713 1000 93 (1208 cm from the stump)
[   30.556] [t37444] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   30.556] [t37444] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   30.556] [t37444] Cut watch: Blood_BP_P4_C_2147481674 on his mesh:thigh_l at 13 7 73, 29 cm from the stump
[   30.556] [t37444] Cut watch: Blood_BP_P4_C_2147481667 on his mesh:thigh_l at 4 13 95, 9 cm from the stump
[   31.057] [t37444] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 1001 11
[   31.057] [t37444] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 5 21 97; his thigh_l at 4 13 95 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 713 1000 93 (1208 cm from the stump)
[   31.057] [t37444] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   31.057] [t37444] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   31.057] [t37444] Cut watch: Blood_BP_P4_C_2147481674 on his mesh:thigh_l at 24 6 83, 28 cm from the stump
[   31.057] [t37444] Cut watch: Blood_BP_P4_C_2147481667 on his mesh:thigh_l at 4 13 95, 9 cm from the stump
[   31.570] [t37444] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 1001 11
[   31.570] [t37444] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 5 21 97; his thigh_l at 4 13 95 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 713 1000 93 (1208 cm from the stump)
[   31.570] [t37444] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   31.571] [t37444] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   31.571] [t37444] Cut watch: Blood_BP_P4_C_2147481674 on his mesh:thigh_l at 24 7 83, 28 cm from the stump
[   31.571] [t37444] Cut watch: Blood_BP_P4_C_2147481667 on his mesh:thigh_l at 4 13 95, 9 cm from the stump
[   32.044] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.87; standing
[   32.071] [t37444] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 1001 11
[   32.071] [t37444] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 7 18 97; his thigh_l at 6 10 95 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 713 1000 93 (1209 cm from the stump)
[   32.071] [t37444] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   32.071] [t37444] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   32.071] [t37444] Cut watch: Blood_BP_P4_C_2147481674 on his mesh:thigh_l at 26 4 83, 28 cm from the stump
[   32.071] [t37444] Cut watch: Blood_BP_P4_C_2147481667 on his mesh:thigh_l at 6 10 95, 9 cm from the stump
[   32.584] [t37444] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 722 1001 11
[   32.584] [t37444] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 14 6 124; his thigh_l at 13 -3 122 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 713 1000 93 (1215 cm from the stump)
[   32.584] [t37444] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   32.585] [t37444] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   32.585] [t37444] Cut watch: Blood_BP_P4_C_2147481674 on his mesh:thigh_l at 35 -9 113, 28 cm from the stump
[   32.585] [t37444] Cut watch: Blood_BP_P4_C_2147481667 on his mesh:thigh_l at 13 -3 122, 9 cm from the stump
[   34.047] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.90; standing
[   36.053] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   38.065] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.90; standing
[   40.066] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   42.068] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.90; standing
[   44.068] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
[   46.077] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.88; standing
[   48.080] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.87; standing
[   50.085] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.87; standing
[   52.086] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.86; standing
[   54.088] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.85; standing
[   56.092] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.86; standing
[   58.094] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.86; standing
[   60.099] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.86; standing
[   62.105] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.86; standing
[   64.119] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.88; standing
[   66.132] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
[   68.132] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
[   70.132] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
[   72.133] [t37444] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
```

## r3_vr_thigh_cut-fresh

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 0.1 | 100 | 0.657957 | 0.938049 | 0 | 100 | 2.20829 | -46.2589 | 0 | 1 |
| t+2 s | 1 | 0.1 | 100 | 0.105303 | 0.466601 | 0 | 100 | 12.0079 | -38.8069 | 0 | 1 |
| t+4 s | 1 | 0.1 | 100 | 0.0256807 | 0.290114 | 0 | 100 | 12.5461 | -38.827 | 0 | 1 |
| t+6 s | 1 | 0.1 | 100 | 0.014262 | 0.251184 | 0 | 100 | 11.981 | -38.7362 | 0 | 1 |
| t+8 s | 1 | 0.1 | 100 | 0.0120914 | 0.243949 | 0 | 100 | 12.0677 | -38.7961 | 0 | 1 |
| t+10 s | 1 | 0.1 | 100 | 0.0120833 | 0.243099 | 0 | 100 | 12.0199 | -38.6847 | 0 | 1 |
| t+12 s | 1 | 0.1 | 100 | 0.0120831 | 0.243098 | 0 | 100 | 12.0045 | -38.8647 | 0 | 1 |
| t+14 s | 1 | 0.1 | 100 | 0.0120833 | 0.243099 | 0 | 100 | 12.0858 | -38.665 | 0 | 1 |
| t+16 s | 1 | 0.1 | 100 | 0.0120949 | 0.242085 | 0 | 100 | 12.0184 | -38.8661 | 0 | 1 |
| t+18 s | 1 | 0.1 | 100 | 0.012103 | 0.24237 | 0 | 100 | 12.1363 | -38.6532 | 0 | 1 |
| t+20 s | 1 | 0.1 | 100 | 0.0121028 | 0.242439 | 0 | 100 | 11.966 | -38.7573 | 0 | 1 |
| t+22 s | 1 | 0.1 | 100 | 0.012103 | 0.242448 | 0 | 100 | 12.0238 | -38.7822 | 0 | 1 |
| t+24 s | 1 | 0.1 | 100 | 0.012103 | 0.24245 | 0 | 100 | 12.1025 | -38.6596 | 0 | 1 |
| t+26 s | 1 | 0.1 | 100 | 0.0121553 | 0.242332 | 0 | 100 | 12.0561 | -38.5913 | 0 | 1 |
| t+28 s | 1 | 0.1 | 100 | 0.0121554 | 0.242317 | 0 | 100 | 11.9871 | -38.5994 | 0 | 1 |
| t+30 s | 1 | 0.1 | 100 | 0.0120815 | 0.242129 | 0 | 100 | 11.9404 | -38.5983 | 0 | 1 |
| t+32 s | 1 | 0.1 | 100 | 0.0121279 | 0.242018 | 0 | 100 | 12.3231 | -38.4845 | 0 | 1 |
| t+34 s | 1 | 0.1 | 100 | 0.0121554 | 0.241903 | 0 | 100 | 11.9855 | -38.8599 | 0 | 1 |
| t+36 s | 1 | 0.1 | 100 | 0.012118 | 0.242167 | 0 | 100 | 12.0471 | -38.4484 | 0 | 1 |
| t+38 s | 1 | 0.1 | 100 | 0.0121554 | 0.242242 | 0 | 100 | 12.0352 | -38.5512 | 0 | 1 |
| t+40 s | 1 | 0.1 | 100 | 0.0121161 | 0.24254 | 0 | 100 | 11.4926 | -38.899 | 0 | 1 |
| t+42 s | 1 | 0.1 | 100 | 0.0121554 | 0.242235 | 0 | 100 | 12.0845 | -38.653 | 0 | 1 |
| t+44 s | 1 | 0.1 | 100 | 0.0121554 | 0.242304 | 0 | 100 | 11.7657 | -38.8495 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   70.129] [t52584] Perf find all (ms a frame, calls a frame): 0.074 ms, 0.31 calls in all: Willie_BP_C 0.023 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.018 (0.06), AI_BP_C 0.010 (0.06), UI_WIN_C 0.008 (0.03), UI_NextFIght_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.004 (0.01)
[   70.129] [t52584] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.44 ms a frame, tick 0.23 (1 calls), before tick 0.11 (490 calls), after tick 0.04 (490 calls), pose 0.02 (490 calls), fingers 0.01 (490 calls), feet 0.01 (490 calls), finger copy 0.01 (490 calls), body hit 0.00 (118 calls); config reads 535 a frame; log 0 lines a frame, 0.006 ms
[   70.129] [t52584] Perf game thread: 6.29 ms CPU a frame (45% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   25.582] [t52584] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   25.699] [t52584] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   25.699] [t52584] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 482 958 11
[   25.699] [t52584] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 482 958 95; his thigh_l at 476 952 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 476 952 93 (9 cm from the stump)
[   25.699] [t52584] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   25.699] [t52584] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.700] [t52584] Cut watch: Blood_BP_P4_C_2147481760 on his mesh:thigh_l at 480 945 70, 28 cm from the stump
[   25.700] [t52584] Cut watch: Blood_BP_P4_C_2147481753 on cut-off copy:thigh_l at 480 945 70, 28 cm from the stump
[   25.700] [t52584] Cut watch: RunningBlood_BP_C_2147481754 on his mesh:thigh_l at 480 945 70, 28 cm from the stump
[   25.700] [t52584] Cut watch: RunningBlood_BP_C_2147481748 on cut-off copy:thigh_l at 480 945 70, 28 cm from the stump
[   25.703] [t52584] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
[   25.703] [t52584] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[   25.703] [t52584] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   25.767] [t52584] Injury: the game has him Fallen 0.1 s after his legs gave way
[   27.712] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.80; DOWN (legs gave way: the game's body until it has him up)
[   29.725] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 94, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   31.727] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   33.740] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   35.754] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   37.755] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   39.769] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   41.769] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   43.773] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   45.773] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   47.787] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   49.800] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   51.810] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   53.822] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   55.827] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   57.829] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   59.836] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   61.843] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   63.852] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   65.859] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   67.870] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   69.884] [t52584] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r3_vr_calf_getup

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 100 | 0.1 | 0.932817 | 0.640508 | 0 | 100 | -16.8554 | 16.3962 | 1 | 0 |
| t+2 s | 0 | 100 | 0.1 | 0.909416 | 0.124692 | 0 | 100 | 73.6577 | 16.3966 | 1 | 0 |
| t+4 s | 0 | 100 | 0.1 | 0.944229 | 0.0586727 | 0 | 100 | 73.5876 | 16.3966 | 1 | 0 |
| t+6 s | 0 | 100 | 0.1 | 0.980598 | 0.0514147 | 0 | 100 | 73.6601 | 16.3966 | 1 | 0 |
| t+8 s | 0 | 100 | 0.1 | 0.95998 | 0.0491339 | 0 | 100 | 73.7479 | 16.3966 | 1 | 0 |
| t+10 s | 0 | 100 | 0.1 | 0.921618 | 0.0470128 | 0 | 100 | 73.8336 | 16.3966 | 1 | 0 |
| t+12 s | 0 | 100 | 0.1 | 0.878058 | 0.0447684 | 0 | 100 | 73.913 | 16.3901 | 1 | 0 |
| t+14 s | 0 | 100 | 0.1 | 0.907262 | 0.0461532 | 0 | 100 | 73.9505 | 16.3966 | 1 | 0 |
| t+16 s | 0 | 100 | 0.1 | 0.870404 | 0.042961 | 0 | 100 | 74.0775 | 16.3966 | 1 | 0 |
| t+18 s | 0 | 100 | 0.1 | 0.812768 | 0.0400748 | 0 | 100 | 75.0839 | 17.1566 | 1 | 0 |
| t+20 s | 0 | 10.286 | 0.1 | 0.0486026 | 0.011508 | 0 | 100 | 71.9975 | 16.3959 | 1 | 0 |
| t+22 s | 0 | 32.747 | 0.1 | 0.179364 | 0.0304811 | 0 | 100 | 72.7585 | 16.3966 | 1 | 0 |
| t+24 s | 0 | 61.2652 | 0.1 | 0.229651 | 0.0223527 | 0 | 100 | 74.154 | 16.3966 | 1 | 0 |
| t+26 s | 0 | 98.0148 | 0.1 | 0.161682 | 0.0106967 | 0 | 100 | 74.9741 | 16.3966 | 1 | 0 |
| t+28 s | 0 | 100 | 0.1 | 0.0217967 | 0.00142202 | 0 | 100 | 75.0696 | 16.3966 | 1 | 0 |
| t+30 s | 0 | 100 | 0.1 | 0.00290058 | 0.000191899 | 0 | 100 | 75.0735 | 16.3971 | 1 | 0 |
| t+32 s | 0 | 100 | 0.1 | 0.000386944 | 0 | 0 | 100 | 75.0701 | 16.3945 | 1 | 0 |
| t+34 s | 0 | 100 | 0.1 | 0 | 0 | 0 | 100 | 75.0669 | 16.3938 | 1 | 0 |
| t+36 s | 0 | 100 | 0.1 | 0 | 0 | 0 | 100 | 75.0696 | 16.3956 | 1 | 0 |
| t+38 s | 0 | 100 | 0.1 | 0 | 0 | 0 | 100 | 75.0663 | 16.402 | 1 | 0 |
| t+40 s | 0 | 100 | 0.1 | 0 | 0 | 0 | 100 | 75.0659 | 16.3964 | 1 | 0 |
| t+42 s | 0 | 100 | 0.1 | 0 | 0 | 0 | 100 | 75.0807 | 16.3966 | 1 | 0 |
| t+44 s | 0 | 100 | 0.1 | 0 | 0 | 0 | 100 | 75.073 | 16.3965 | 1 | 0 |

FAILED expects: 1
```
[   27.007] [t33220] EXPECT FAIL: inj_down = 1 (is 0) - his legs gave way
```

fps (results.csv min_fps above); last Perf lines:
```
[   68.587] [t33220] Perf find all (ms a frame, calls a frame): 0.168 ms, 0.56 calls in all: Willie_BP_C 0.044 (0.15), StaticMeshComponent 0.041 (0.06), UI_Dialog_Widget_Fencer_FreeMode_C 0.019 (0.06), Blood_BP_P4_C 0.018 (0.06), AI_BP_C 0.011 (0.06), RunningBlood_BP_C 0.011 (0.06), UI_WIN_C 0.007 (0.03), UI_NextFIght_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.004 (0.01), UI_DeathDoor_C 0.004 (0.03), UI_Lose_C 0.004 (0.03)
[   68.587] [t33220] Perf: 71.5 fps (frame 14.0 ms mean, 21 worst) over 2 s; mod 2.17 ms a frame, tick 0.21 (1 calls), before tick 0.22 (1447 calls), after tick 0.46 (1447 calls), pose 1.14 (1447 calls), fingers 0.03 (1447 calls), feet 0.03 (1447 calls), finger copy 0.03 (1447 calls), body hit 0.02 (32 calls), weapon hit 0.04 (3 calls), weapon hit post 0.00 (3 calls); config reads 129 a frame; log 1 lines a frame, 0.012 ms
[   68.587] [t33220] Perf game thread: 8.19 ms CPU a frame (59% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   25.007] [t33220] Script: hsvr.player_dismember: Dismember Function Initiate(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   25.125] [t33220] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   25.125] [t33220] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   25.125] [t33220] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 441 710 93; his calf_r at 442 706 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 442 706 55 (38 cm from the stump)
[   25.125] [t33220] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.87, ball_r HIDDEN 0.87, neck_01 0.82, neck_02 0.82, head 1.00, 
[   25.126] [t33220] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.126] [t33220] Cut watch: Blood_BP_P4_C_2147481642 on his mesh:calf_r at 443 708 40, 54 cm from the stump
[   25.126] [t33220] Cut watch: Blood_BP_P4_C_2147481634 on cut-off copy:calf_r at 443 708 40, 54 cm from the stump
[   25.126] [t33220] Cut watch: RunningBlood_BP_C_2147481636 on his mesh:calf_r at 443 708 40, 54 cm from the stump
[   25.126] [t33220] Cut watch: RunningBlood_BP_C_2147481635 on his mesh:calf_r at 442 706 40, 54 cm from the stump
[   25.126] [t33220] Cut watch: RunningBlood_BP_C_2147481629 on cut-off copy:calf_r at 443 708 40, 54 cm from the stump
[   25.130] [t33220] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.96, Leg R Tonus 0.96)
[   25.130] [t33220] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[   25.130] [t33220] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   25.194] [t33220] Injury: the game has him Fallen 0.1 s after his legs gave way
[   25.601] [t33220] Injury: legs down over after 0.5 s: the game has him up (Fallen cleared); Get Up Rate 0.00, Stamina 100, Leg L Tonus 0.92, Leg R Tonus 0.61
[   25.601] [t33220] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.76; standing
[   25.601] [t33220] Injury: he is up from his legs giving way after 0.5 s: physics off, posed from the headset again (capsule moved 797 cm while down; pelvis was 63 cm from it)
[   25.635] [t33220] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   25.635] [t33220] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 60 10 100; his calf_r at 70 -12 71 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 442 706 55 (794 cm from the stump)
[   25.635] [t33220] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   25.635] [t33220] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.635] [t33220] Cut watch: Blood_BP_P4_C_2147481642 on his mesh:calf_r at 68 2 64, 37 cm from the stump
[   25.635] [t33220] Cut watch: Blood_BP_P4_C_2147481634 on his mesh:calf_r at 70 -12 71, 38 cm from the stump
[   26.141] [t33220] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   26.141] [t33220] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 60 10 95; his calf_r at 63 1 59 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 442 706 55 (794 cm from the stump)
[   26.141] [t33220] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   26.141] [t33220] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   26.142] [t33220] Cut watch: Blood_BP_P4_C_2147481642 on his mesh:calf_r at 64 6 43, 52 cm from the stump
[   26.142] [t33220] Cut watch: Blood_BP_P4_C_2147481634 on his mesh:calf_r at 63 1 59, 38 cm from the stump
[   26.644] [t33220] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   26.644] [t33220] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 60 10 95; his calf_r at 61 5 58 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 442 706 55 (794 cm from the stump)
[   26.644] [t33220] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   26.644] [t33220] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   26.644] [t33220] Cut watch: Blood_BP_P4_C_2147481642 on his mesh:calf_r at 62 8 42, 53 cm from the stump
[   26.644] [t33220] Cut watch: Blood_BP_P4_C_2147481634 on his mesh:calf_r at 61 5 58, 38 cm from the stump
[   27.151] [t33220] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   27.151] [t33220] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 60 10 95; his calf_r at 61 5 58 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 442 706 55 (794 cm from the stump)
[   27.151] [t33220] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   27.151] [t33220] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   27.151] [t33220] Cut watch: Blood_BP_P4_C_2147481642 on his mesh:calf_r at 62 8 42, 53 cm from the stump
[   27.151] [t33220] Cut watch: Blood_BP_P4_C_2147481634 on his mesh:calf_r at 61 5 58, 38 cm from the stump
[   27.603] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.88; standing
[   27.657] [t33220] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   27.657] [t33220] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 60 10 95; his calf_r at 61 5 58 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 442 706 55 (794 cm from the stump)
[   27.657] [t33220] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   27.657] [t33220] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   27.657] [t33220] Cut watch: Blood_BP_P4_C_2147481642 on his mesh:calf_r at 62 8 42, 53 cm from the stump
[   27.657] [t33220] Cut watch: Blood_BP_P4_C_2147481634 on his mesh:calf_r at 61 5 58, 38 cm from the stump
[   28.160] [t33220] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   28.160] [t33220] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 60 10 95; his calf_r at 61 5 58 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 442 706 55 (794 cm from the stump)
[   28.160] [t33220] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   28.161] [t33220] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   28.161] [t33220] Cut watch: Blood_BP_P4_C_2147481642 on his mesh:calf_r at 62 8 42, 53 cm from the stump
[   28.161] [t33220] Cut watch: Blood_BP_P4_C_2147481634 on his mesh:calf_r at 61 5 58, 38 cm from the stump
[   28.664] [t33220] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   28.664] [t33220] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 60 10 95; his calf_r at 61 5 58 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 442 706 55 (794 cm from the stump)
[   28.664] [t33220] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   28.664] [t33220] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   28.664] [t33220] Cut watch: Blood_BP_P4_C_2147481642 on his mesh:calf_r at 62 8 42, 53 cm from the stump
[   28.664] [t33220] Cut watch: Blood_BP_P4_C_2147481634 on his mesh:calf_r at 61 5 58, 38 cm from the stump
[   29.166] [t33220] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   29.166] [t33220] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 60 10 95; his calf_r at 61 5 58 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 442 706 55 (794 cm from the stump)
[   29.167] [t33220] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.87, ball_r HIDDEN 0.87, neck_01 0.82, neck_02 0.82, head 1.00, 
[   29.167] [t33220] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   29.167] [t33220] Cut watch: Blood_BP_P4_C_2147481642 on his mesh:calf_r at 62 8 42, 53 cm from the stump
[   29.167] [t33220] Cut watch: Blood_BP_P4_C_2147481634 on his mesh:calf_r at 61 5 58, 38 cm from the stump
[   29.605] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   29.671] [t33220] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 433 708 11
[   29.671] [t33220] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 60 10 95; his calf_r at 61 5 58 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 442 706 55 (794 cm from the stump)
[   29.671] [t33220] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.87, ball_r HIDDEN 0.87, neck_01 0.82, neck_02 0.82, head 1.00, 
[   29.672] [t33220] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   29.672] [t33220] Cut watch: Blood_BP_P4_C_2147481642 on his mesh:calf_r at 62 8 42, 53 cm from the stump
[   29.672] [t33220] Cut watch: Blood_BP_P4_C_2147481634 on his mesh:calf_r at 61 5 58, 38 cm from the stump
[   31.607] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   33.618] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   35.628] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.91; standing
[   37.515] [t33220] Script: hsvr.stick 0.00 1.00
[   37.516] [t33220] Walk: stick 1.00 toward -1 deg, speed 0 cm/s
[   37.630] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.90; standing
[   38.518] [t33220] Walk: stick 1.00 toward -82 deg, speed 61 cm/s
[   39.530] [t33220] Walk: stick 1.00 toward -82 deg, speed 10 cm/s
[   39.644] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.90; standing
[   40.536] [t33220] Walk: stick 1.00 toward -82 deg, speed 10 cm/s
[   41.543] [t33220] Walk: stick 1.00 toward -82 deg, speed 10 cm/s
[   41.657] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.90; standing
[   42.548] [t33220] Walk: stick 1.00 toward -82 deg, speed 10 cm/s
[   43.555] [t33220] Walk: stick 1.00 toward -82 deg, speed 15 cm/s
[   43.669] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.89; standing
[   44.316] [t33220] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 0, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
[   44.563] [t33220] Walk: stick 1.00 toward -82 deg, speed 10 cm/s
[   45.280] [t33220] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 8, broken 0, dislocated 0), right leg ok CUT OFF (health 25, broken 0, dislocated 0); back broken 0; walk speed x0.69; standing
[   45.295] [t33220] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 8, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
[   45.569] [t33220] Walk: stick 1.00 toward -82 deg, speed 47 cm/s
[   46.570] [t33220] Walk: stick 1.00 toward -82 deg, speed 49 cm/s
[   46.878] [t33220] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 25, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.74; standing
[   47.570] [t33220] Walk: stick 1.00 toward -82 deg, speed 38 cm/s
[   48.577] [t33220] Walk: stick 1.00 toward -82 deg, speed 39 cm/s
[   48.884] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 51, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.76; standing
[   49.586] [t33220] Walk: stick 1.00 toward -82 deg, speed 39 cm/s
[   50.596] [t33220] Walk: stick 1.00 toward -82 deg, speed 39 cm/s
[   50.892] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 86, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.76; standing
[   51.605] [t33220] Walk: stick 1.00 toward -82 deg, speed 37 cm/s
[   52.613] [t33220] Walk: stick 1.00 toward -82 deg, speed 8 cm/s
[   52.895] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.71; standing
[   53.624] [t33220] Walk: stick 1.00 toward -82 deg, speed 8 cm/s
[   54.628] [t33220] Walk: stick 1.00 toward -25 deg, speed 32 cm/s
[   54.895] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   55.639] [t33220] Walk: stick 1.00 toward -6 deg, speed 32 cm/s
[   56.643] [t33220] Walk: stick 1.00 toward -6 deg, speed 32 cm/s
[   56.897] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   57.655] [t33220] Walk: stick 1.00 toward -6 deg, speed 4 cm/s
[   58.658] [t33220] Walk: stick 1.00 toward -6 deg, speed 8 cm/s
[   58.910] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   59.659] [t33220] Walk: stick 1.00 toward -6 deg, speed 6 cm/s
[   60.663] [t33220] Walk: stick 1.00 toward -6 deg, speed 2 cm/s
[   60.921] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   61.673] [t33220] Walk: stick 1.00 toward -6 deg, speed 6 cm/s
[   62.676] [t33220] Walk: stick 1.00 toward -6 deg, speed 32 cm/s
[   62.932] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   63.685] [t33220] Walk: stick 1.00 toward -86 deg, speed 21 cm/s
[   64.689] [t33220] Walk: stick 1.00 toward -88 deg, speed 2 cm/s
[   64.943] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   65.511] [t33220] Script: hsvr.stick 0.00 0.00
[   66.954] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   68.955] [t33220] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
```

## r3_vr_calf_getup-fresh

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 100 | 0.1 | 0.955732 | 0.657334 | 0 | 100 | -55.7573 | -59.775 | 0 | 1 |
| t+2 s | 1 | 100 | 0.1 | 0.490858 | 0.10689 | 0 | 100 | -55.6665 | -59.75 | 0 | 1 |
| t+4 s | 1 | 100 | 0.1 | 0.301618 | 0.0258759 | 0 | 100 | -55.618 | -59.8222 | 0 | 1 |
| t+6 s | 1 | 100 | 0.1 | 0.259114 | 0.014598 | 0 | 100 | -55.5568 | -59.8865 | 0 | 1 |
| t+8 s | 1 | 100 | 0.1 | 0.251524 | 0.0130093 | 0 | 100 | -55.5302 | -59.91 | 0 | 1 |
| t+10 s | 1 | 100 | 0.1 | 0.25022 | 0.01275 | 0 | 100 | -55.5178 | -59.9549 | 0 | 1 |
| t+12 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.4946 | -59.9333 | 0 | 1 |
| t+14 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.4898 | -59.8832 | 0 | 1 |
| t+16 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.4784 | -59.8631 | 0 | 1 |
| t+18 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.4814 | -59.8784 | 0 | 1 |
| t+20 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.4733 | -59.8909 | 0 | 1 |
| t+22 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.6694 | -59.8498 | 0 | 1 |
| t+24 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.7887 | -59.9602 | 0 | 1 |
| t+26 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.8135 | -59.8575 | 0 | 1 |
| t+28 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.8074 | -59.9586 | 0 | 1 |
| t+30 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.8207 | -59.9022 | 0 | 1 |
| t+32 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.8129 | -59.9417 | 0 | 1 |
| t+34 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.8114 | -59.9366 | 0 | 1 |
| t+36 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.8255 | -59.9527 | 0 | 1 |
| t+38 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.8675 | -59.9747 | 0 | 1 |
| t+40 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.8809 | -59.9817 | 0 | 1 |
| t+42 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.8788 | -60.0074 | 0 | 1 |
| t+44 s | 1 | 100 | 0.1 | 0.25 | 0.01275 | 0 | 100 | -55.9024 | -60.0041 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   76.919] [t18684] Perf: game has 79466 objects, 836 actors, 2 Willies, 12 weapons, 2 AIs, 100 decals, 1628 primitives (191 simulating, 2 of them skeletal); counted in 7.8 ms (once a minute)
[   76.919] [t18684] Perf: 42.8 fps (frame 23.3 ms mean, 45 worst) over 2 s; mod 0.83 ms a frame, tick 0.45 (1 calls), before tick 0.23 (656 calls), after tick 0.07 (656 calls), pose 0.04 (656 calls), fingers 0.01 (656 calls), feet 0.01 (656 calls), finger copy 0.01 (656 calls), body hit 0.01 (286 calls); config reads 701 a frame; log 1 lines a frame, 0.019 ms
[   76.919] [t18684] Perf game thread: 9.27 ms CPU a frame (40% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   33.277] [t18684] Script: hsvr.player_dismember: Dismember Function Initiate(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   33.409] [t18684] Script: hsvr.player_dismember: Dismember Function Delayed(part 10, bone calf_r, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   33.409] [t18684] Cut watch: copy simulating 0 at its calf_r, velocity 0 cm/s, component at 1010 708 11
[   33.409] [t18684] Cut watch: Spawn Bone calf_r, stump joint thigh_r at 1018 706 93; his calf_r at 1017 702 55 (38 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its calf_r at 1017 702 55 (38 cm from the stump)
[   33.409] [t18684] Cut watch: his bones (hidden, world scale): upperarm_l 0.87, lowerarm_l 0.87, hand_l 0.87, thigh_r 0.77, calf_r 0.77, foot_r HIDDEN 0.88, ball_r HIDDEN 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   33.410] [t18684] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   33.410] [t18684] Cut watch: Blood_BP_P4_C_2147481694 on his mesh:calf_r at 1019 703 40, 54 cm from the stump
[   33.410] [t18684] Cut watch: Blood_BP_P4_C_2147481687 on cut-off copy:calf_r at 1019 703 40, 54 cm from the stump
[   33.410] [t18684] Cut watch: RunningBlood_BP_C_2147481688 on his mesh:calf_r at 1019 703 40, 54 cm from the stump
[   33.410] [t18684] Cut watch: RunningBlood_BP_C_2147481682 on cut-off copy:calf_r at 1019 703 40, 54 cm from the stump
[   33.415] [t18684] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
[   33.415] [t18684] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[   33.415] [t18684] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   33.521] [t18684] Injury: the game has him Fallen 0.1 s after his legs gave way
[   35.420] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.81; DOWN (legs gave way: the game's body until it has him up)
[   37.424] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.79; DOWN (legs gave way: the game's body until it has him up)
[   39.445] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   41.471] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   43.479] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   45.480] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   45.785] [t18684] Script: hsvr.stick 0.00 1.00
[   47.491] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   49.492] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   51.510] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   53.524] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   55.527] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   57.535] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   59.539] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   61.541] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   63.544] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   65.562] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   67.571] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   69.574] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   71.582] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   73.592] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   73.774] [t18684] Script: hsvr.stick 0.00 0.00
[   75.595] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   77.596] [t18684] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg OUT CUT OFF (health 0, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r3_vr_thigh_getup

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 1 | 0.1 | 100 | 0.660616 | 0.933903 | 0 | 100 | -70.1568 | -41.4008 | 0 | 1 |
| t+2 s | 1 | 0.1 | 100 | 0.106498 | 0.482243 | 0 | 100 | -68.2656 | -67.7941 | 0 | 1 |
| t+4 s | 1 | 0.1 | 100 | 0.0262344 | 0.299822 | 0 | 100 | -63.3131 | -94.1942 | 0 | 1 |
| t+6 s | 1 | 0.1 | 100 | 0.0146794 | 0.259161 | 0 | 100 | -80.722 | -120.094 | 0 | 1 |
| t+8 s | 1 | 0.1 | 100 | 0.0130248 | 0.251558 | 0 | 100 | -101.014 | -145.541 | 0 | 1 |
| t+10 s | 1 | 0.1 | 100 | 0.01275 | 0.250226 | 0 | 100 | -122.72 | -170.538 | 0 | 1 |
| t+12 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -146.713 | -195.238 | 0 | 1 |
| t+14 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -175.98 | -219.359 | 0 | 1 |
| t+16 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -204.583 | -243.043 | 0 | 1 |
| t+18 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -230.758 | -266.266 | 0 | 1 |
| t+20 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -255.009 | -289.2 | 0 | 1 |
| t+22 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -277.797 | -311.847 | 0 | 1 |
| t+24 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -300.966 | -334.565 | 0 | 1 |
| t+26 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -324.386 | -356.828 | 0 | 1 |
| t+28 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -347.624 | -378.62 | 0 | 1 |
| t+30 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -370.834 | -400.403 | 0 | 1 |
| t+32 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -392.901 | -421.67 | 0 | 1 |
| t+34 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -407.408 | -441.977 | 0 | 1 |
| t+36 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -426.433 | -461.68 | 0 | 1 |
| t+38 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -445.215 | -481.281 | 0 | 1 |
| t+40 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -467.381 | -500.217 | 0 | 1 |
| t+42 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -487.314 | -518.883 | 0 | 1 |
| t+44 s | 1 | 0.1 | 100 | 0.01275 | 0.25 | 0 | 100 | -506.371 | -537.224 | 0 | 1 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   68.950] [t45168] Perf find all (ms a frame, calls a frame): 0.081 ms, 0.31 calls in all: Willie_BP_C 0.023 (0.08), UI_Dialog_Widget_Fencer_FreeMode_C 0.021 (0.06), AI_BP_C 0.012 (0.06), UI_WIN_C 0.008 (0.03), BP_HalfSwordGameMode_C 0.004 (0.01), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03)
[   68.950] [t45168] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.40 ms a frame, tick 0.23 (1 calls), before tick 0.09 (413 calls), after tick 0.04 (413 calls), pose 0.02 (413 calls), fingers 0.01 (413 calls), feet 0.01 (413 calls), finger copy 0.01 (413 calls), body hit 0.00 (127 calls), weapon hit 0.00 (6 calls), weapon hit post 0.00 (6 calls); config reads 458 a frame; log 0 lines a frame, 0.004 ms
[   68.950] [t45168] Perf game thread: 6.40 ms CPU a frame (46% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   25.438] [t45168] Script: hsvr.player_dismember: Dismember Function Initiate(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   25.555] [t45168] Script: hsvr.player_dismember: Dismember Function Delayed(part 12, bone thigh_l, 2 markers) called; Health 100.0, Currently Dismembered Mesh CharacterMesh0
[   25.555] [t45168] Cut watch: copy simulating 0 at its thigh_l, velocity 0 cm/s, component at 433 708 11
[   25.555] [t45168] Cut watch: Spawn Bone thigh_l, stump joint pelvis at 433 708 95; his thigh_l at 430 700 93 (9 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its thigh_l at 430 700 93 (9 cm from the stump)
[   25.555] [t45168] Cut watch: his bones (hidden, world scale): upperarm_l 0.88, lowerarm_l 0.88, hand_l 0.88, thigh_r 0.77, calf_r 0.77, foot_r 0.88, ball_r 0.88, neck_01 0.82, neck_02 0.82, head 1.00, 
[   25.556] [t45168] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0
[   25.556] [t45168] Cut watch: Blood_BP_P4_C_2147481692 on his mesh:thigh_l at 437 696 70, 28 cm from the stump
[   25.556] [t45168] Cut watch: Blood_BP_P4_C_2147481685 on cut-off copy:thigh_l at 437 696 70, 28 cm from the stump
[   25.556] [t45168] Cut watch: RunningBlood_BP_C_2147481686 on his mesh:thigh_l at 437 696 70, 28 cm from the stump
[   25.556] [t45168] Cut watch: RunningBlood_BP_C_2147481680 on cut-off copy:thigh_l at 437 696 70, 28 cm from the stump
[   25.560] [t45168] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.97, Leg R Tonus 0.97)
[   25.560] [t45168] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; DOWN (legs gave way: the game's body until it has him up)
[   25.560] [t45168] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   25.637] [t45168] Injury: the game has him Fallen 0.1 s after his legs gave way
[   27.566] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.81; DOWN (legs gave way: the game's body until it has him up)
[   29.567] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.79; DOWN (legs gave way: the game's body until it has him up)
[   31.581] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.78; DOWN (legs gave way: the game's body until it has him up)
[   33.594] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   35.608] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   37.620] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   37.936] [t45168] Script: hsvr.stick 0.00 1.00
[   39.620] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   41.620] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   43.635] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   45.648] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   47.648] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   49.662] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   51.663] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   53.676] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   55.676] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   57.690] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   59.703] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   61.704] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   63.704] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   65.718] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   65.936] [t45168] Script: hsvr.stick 0.00 0.00
[   67.718] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
[   69.732] [t45168] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT CUT OFF (health 0, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.77; DOWN (legs gave way: the game's body until it has him up)
```

## r3_vr_legs_broken

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 0.190765 | 0.182189 | 0.569305 | 0.5536 | 0 | 100.005 | 36.3321 | -9.57873 | 0 | 1 |
| t+2 s | 0 | 39.5189 | 39.6305 | 0.407992 | 0.40853 | 0 | 100 | -15.821 | -60.8851 | 0 | 1 |
| t+4 s | 0 | 55.5787 | 55.6901 | 0.532401 | 0.533438 | 0 | 100 | -7.34511 | -57.4978 | 0 | 1 |
| t+6 s | 0 | 71.6282 | 71.7396 | 0.687874 | 0.688976 | 0 | 100 | 8.70729 | -40.744 | 0 | 1 |
| t+8 s | 0 | 87.6708 | 87.7822 | 0.84752 | 0.84863 | 0 | 100 | 39.4122 | -10.3151 | 0 | 1 |
| t+10 s | 0 | 100 | 100 | 0.954382 | 0.954339 | 0 | 100 | 38.9519 | -10.7615 | 0 | 1 |
| t+12 s | 0 | 100 | 100 | 0.954223 | 0.954443 | 0 | 100 | 75.0595 | 16.3985 | 1 | 0 |
| t+14 s | 0 | 100 | 100 | 0.849885 | 0.847523 | 0 | 100 | 75.0574 | 16.3966 | 1 | 0 |
| t+16 s | 0 | 100 | 100 | 0.672742 | 0.671531 | 0 | 100 | 75.058 | 16.3966 | 1 | 0 |
| t+18 s | 0 | 100 | 100 | 0.554284 | 0.553437 | 0 | 100 | 75.0559 | 16.3966 | 1 | 0 |
| t+20 s | 0 | 100 | 100 | 0.421941 | 0.421024 | 0 | 100 | 75.0559 | 16.3966 | 1 | 0 |
| t+22 s | 0 | 100 | 100 | 0.120506 | 0.118832 | 0 | 100 | 75.0658 | 16.3966 | 1 | 0 |
| t+24 s | 0 | 100 | 100 | 0.0160812 | 0.0158579 | 0 | 100 | 75.0671 | 16.3966 | 1 | 0 |
| t+26 s | 0 | 100 | 100 | 0.00214273 | 0.00211297 | 0 | 100 | 75.0656 | 16.3966 | 1 | 0 |
| t+28 s | 0 | 100 | 100 | 0.000285946 | 0.000281975 | 0 | 100 | 75.0662 | 16.3966 | 1 | 0 |
| t+30 s | 0 | 100 | 100 | 0 | 0 | 0 | 100 | 75.0665 | 16.3966 | 1 | 0 |
| t+32 s | 0 | 100 | 100 | 0 | 0 | 0 | 100 | 75.0667 | 16.3966 | 1 | 0 |
| t+34 s | 0 | 100 | 100 | 0 | 0 | 0 | 100 | 75.0687 | 16.3966 | 1 | 0 |
| t+36 s | 0 | 100 | 100 | 0 | 0 | 0 | 100 | 75.0688 | 16.3966 | 1 | 0 |
| t+38 s | 0 | 100 | 100 | 0 | 0 | 0 | 100 | 75.0667 | 16.3966 | 1 | 0 |
| t+40 s | 0 | 100 | 100 | 0 | 0 | 0 | 100 | 75.0689 | 16.3966 | 1 | 0 |
| t+42 s | 0 | 100 | 100 | 0 | 0 | 0 | 100 | 75.0667 | 16.3966 | 1 | 0 |
| t+44 s | 0 | 100 | 100 | 0 | 0 | 0 | 100 | 75.0681 | 16.3966 | 1 | 0 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   69.164] [t36984] Perf find all (ms a frame, calls a frame): 0.157 ms, 0.55 calls in all: Willie_BP_C 0.045 (0.15), StaticMeshComponent 0.030 (0.05), Blood_BP_P4_C 0.017 (0.06), UI_Dialog_Widget_Fencer_FreeMode_C 0.016 (0.06), AI_BP_C 0.011 (0.06), UI_WIN_C 0.010 (0.03), RunningBlood_BP_C 0.010 (0.06), UI_NextFIght_C 0.006 (0.03), UI_Lose_C 0.005 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_HalfSwordGameMode_C 0.003 (0.01)
[   69.164] [t36984] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 1.10 ms a frame, tick 0.23 (1 calls), before tick 0.15 (602 calls), after tick 0.43 (602 calls), pose 0.24 (602 calls), fingers 0.01 (602 calls), feet 0.01 (602 calls), finger copy 0.02 (602 calls), body hit 0.01 (34 calls); config reads 108 a frame; log 1 lines a frame, 0.011 ms
[   69.164] [t36984] Perf game thread: 5.64 ms CPU a frame (41% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   25.618] [t36984] Script: hsvr.player_event Break Leg L called
[   25.618] [t36984] Script: hsvr.player_event Break Leg R called
[   25.623] [t36984] Injury: legs give way (both legs broken/dislocated ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.96, Leg R Tonus 0.96)
[   25.623] [t36984] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 1, broken 1, dislocated 0), right leg OUT (health 1, broken 1, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   25.623] [t36984] Injury: his legs gave way, the game's body falls: physics on, the mod stops posing you; the view stays on his head
[   26.317] [t36984] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 25, broken 0, dislocated 0), right leg ok (health 25, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   28.328] [t36984] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 41, broken 0, dislocated 0), right leg ok (health 41, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   30.340] [t36984] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 57, broken 0, dislocated 0), right leg ok (health 57, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   32.340] [t36984] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 73, broken 0, dislocated 0), right leg ok (health 73, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   34.341] [t36984] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 89, broken 0, dislocated 0), right leg ok (health 89, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   36.341] [t36984] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; DOWN (legs gave way: the game's body until it has him up)
[   37.635] [t36984] Injury: legs down over after 12.0 s: the game's body held him (never Fallen); Get Up Rate 0.00, Stamina 100, Leg L Tonus 0.93, Leg R Tonus 0.93
[   37.635] [t36984] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 100, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
[   37.635] [t36984] Injury: he is up from his legs giving way after 12.0 s: physics off, posed from the headset again (capsule moved 14 cm while down; pelvis was 14 cm from it)
```

## r3_vr_legs_low2

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 1.57652 | 1 | 0.923376 | 0.986297 | 0 | 100 | 75.1282 | 16.3966 | 1 | 0 |
| t+2 s | 0 | 1.57652 | 1 | 0.923376 | 0.986297 | 0 | 100 | 75.1282 | 16.3966 | 1 | 0 |
| t+4 s | 0 | 15.8758 | 15.42 | 0.238032 | 0.239777 | 0 | 100 | 75.1464 | 16.3966 | 1 | 0 |
| t+6 s | 0 | 30.9678 | 30.3912 | 0.284252 | 0.280117 | 0 | 100 | 75.0606 | 16.3966 | 1 | 0 |
| t+8 s | 0 | 41.4746 | 41.013 | 0.393653 | 0.389367 | 0 | 100 | 75.0553 | 16.3966 | 1 | 0 |
| t+10 s | 0 | 56.5059 | 55.9294 | 0.524755 | 0.519124 | 0 | 100 | 75.1253 | 16.3966 | 1 | 0 |
| t+12 s | 0 | 68.9127 | 68.4597 | 0.641436 | 0.636852 | 0 | 100 | 75.1704 | 16.3966 | 1 | 0 |
| t+14 s | 0 | 78.3679 | 78.6206 | 0.752515 | 0.747817 | 0 | 100 | 75.1954 | 16.3966 | 1 | 0 |
| t+16 s | 0 | 97.416 | 96.9681 | 0.886228 | 0.88282 | 0 | 100 | 75.1952 | 16.3966 | 1 | 0 |
| t+18 s | 0 | 100 | 100 | 0.929508 | 0.928793 | 0 | 100 | 75.1539 | 16.3966 | 1 | 0 |
| t+20 s | 0 | 100 | 100 | 0.930634 | 0.930558 | 0 | 100 | 75.1236 | 16.3966 | 1 | 0 |
| t+22 s | 0 | 100 | 100 | 0.953604 | 0.95488 | 0 | 100 | 75.1236 | 16.3966 | 1 | 0 |
| t+24 s | 0 | 100 | 100 | 0.985079 | 0.985088 | 0 | 100 | 75.0563 | 16.3966 | 1 | 0 |
| t+26 s | 0 | 100 | 100 | 0.977257 | 0.977174 | 0 | 100 | 75.0565 | 16.3966 | 1 | 0 |
| t+28 s | 0 | 100 | 100 | 0.965362 | 0.965205 | 0 | 100 | 75.0451 | 16.3966 | 1 | 0 |
| t+30 s | 0 | 100 | 100 | 0.954524 | 0.954383 | 0 | 100 | 75.0452 | 16.3966 | 1 | 0 |
| t+32 s | 0 | 100 | 100 | 0.944996 | 0.94515 | 0 | 100 | 75.0453 | 16.3966 | 1 | 0 |
| t+34 s | 0 | 100 | 100 | 0.986943 | 0.986969 | 0 | 100 | 75.0453 | 16.3966 | 1 | 0 |
| t+36 s | 0 | 100 | 100 | 0.986006 | 0.986006 | 0 | 100 | 75.1907 | 16.3966 | 1 | 0 |
| t+38 s | 0 | 100 | 100 | 0.976254 | 0.976167 | 0 | 100 | 75.1452 | 16.3966 | 1 | 0 |
| t+40 s | 0 | 100 | 100 | 0.96735 | 0.96735 | 0 | 100 | 75.0546 | 16.3966 | 1 | 0 |
| t+42 s | 0 | 100 | 100 | 0.954603 | 0.954531 | 0 | 100 | 75.046 | 16.3966 | 1 | 0 |
| t+44 s | 0 | 100 | 100 | 0.944874 | 0.944811 | 0 | 100 | 75.0459 | 16.3966 | 1 | 0 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   76.511] [t52256] Perf find all (ms a frame, calls a frame): 0.146 ms, 0.60 calls in all: Willie_BP_C 0.036 (0.16), StaticMeshComponent 0.024 (0.06), UI_Dialog_Widget_Fencer_FreeMode_C 0.016 (0.06), Blood_BP_P4_C 0.010 (0.06), AI_BP_C 0.010 (0.06), RunningBlood_BP_C 0.009 (0.06), UI_WIN_C 0.009 (0.03), Actor 0.006 (0.01), UI_Lose_C 0.005 (0.03), UI_NextFIght_C 0.005 (0.03), UI_DeathDoor_C 0.005 (0.03), PrimitiveComponent 0.005 (0.01), BP_HalfSwordGameMode_C 0.003 (0.01), ModularWeaponBP_C 0.001 (0.01), DecalComponent 0.001 (0.01)
[   76.511] [t52256] Perf: 71.1 fps (frame 14.1 ms mean, 39 worst) over 2 s; mod 1.06 ms a frame, tick 0.20 (1 calls), before tick 0.15 (615 calls), after tick 0.45 (615 calls), pose 0.21 (615 calls), fingers 0.01 (615 calls), feet 0.01 (615 calls), finger copy 0.02 (615 calls), body hit 0.00 (24 calls); config reads 106 a frame; log 1 lines a frame, 0.008 ms
[   76.511] [t52256] Perf game thread: 6.34 ms CPU a frame (45% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   31.267] [t52256] Script: hsvr.pawn_set Leg_L Health = 1 (set)
[   31.272] [t52256] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 1, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   34.156] [t52256] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 2, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.71; standing
[   34.162] [t52256] Script: hsvr.pawn_set Leg_R Health = 1 (set)
[   34.176] [t52256] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 2, broken 0, dislocated 0), right leg OUT (health 2, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
[   36.187] [t52256] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 19, broken 0, dislocated 0), right leg OUT (health 19, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
[   36.825] [t52256] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 25, broken 0, dislocated 0), right leg OUT (health 24, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   36.894] [t52256] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 26, broken 0, dislocated 0), right leg ok (health 25, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
```

## r3_vr_leg_low1

| t | Fallen | leg_health_l | leg_health_r | leg_tonus_l | leg_tonus_r | Get_Up_Rate | Stamina | head_z | pelvis_z | posed | inj_down |
|---|---|---|---|---|---|---|---|---|---|---|---|
| t+0 s | 0 | 5.39817 | 100 | 0.61344 | 0.985502 | 0 | 100 | 75.1072 | 16.3966 | 1 | 0 |
| t+2 s | 0 | 22.7881 | 100 | 0.267116 | 0.974575 | 0 | 100 | 75.1072 | 16.3966 | 1 | 0 |
| t+4 s | 0 | 39.4781 | 100 | 0.363241 | 0.964277 | 0 | 100 | 75.108 | 16.3966 | 1 | 0 |
| t+6 s | 0 | 56.1021 | 100 | 0.527966 | 0.99096 | 0 | 100 | 75.1078 | 16.3966 | 1 | 0 |
| t+8 s | 0 | 73.0671 | 100 | 0.687122 | 0.983647 | 0 | 100 | 75.1071 | 16.3966 | 1 | 0 |
| t+10 s | 0 | 90.3827 | 100 | 0.845853 | 0.973374 | 0 | 100 | 75.106 | 16.3966 | 1 | 0 |
| t+12 s | 0 | 100 | 100 | 0.945798 | 0.96428 | 0 | 100 | 75.1064 | 16.3966 | 1 | 0 |
| t+14 s | 0 | 100 | 100 | 0.953517 | 0.956826 | 0 | 100 | 75.105 | 16.3966 | 1 | 0 |
| t+16 s | 0 | 100 | 100 | 0.949942 | 0.950624 | 0 | 100 | 75.1073 | 16.3966 | 1 | 0 |
| t+18 s | 0 | 100 | 100 | 0.945433 | 0.945497 | 0 | 100 | 75.1073 | 16.3966 | 1 | 0 |
| t+20 s | 0 | 100 | 100 | 0.941253 | 0.941239 | 0 | 100 | 75.1072 | 16.3966 | 1 | 0 |
| t+22 s | 0 | 100 | 100 | 0.982144 | 0.982293 | 0 | 100 | 75.108 | 16.3966 | 1 | 0 |
| t+24 s | 0 | 100 | 100 | 0.98374 | 0.983692 | 0 | 100 | 75.1057 | 16.3966 | 1 | 0 |
| t+26 s | 0 | 100 | 100 | 0.974684 | 0.974617 | 0 | 100 | 75.1068 | 16.3966 | 1 | 0 |
| t+28 s | 0 | 100 | 100 | 0.965564 | 0.965496 | 0 | 100 | 75.1072 | 16.3966 | 1 | 0 |
| t+30 s | 0 | 100 | 100 | 0.979182 | 0.979789 | 0 | 100 | 75.106 | 16.3966 | 1 | 0 |
| t+32 s | 0 | 100 | 100 | 0.986774 | 0.986686 | 0 | 100 | 75.1071 | 16.3966 | 1 | 0 |
| t+34 s | 0 | 100 | 100 | 0.975224 | 0.975151 | 0 | 100 | 75.1085 | 16.3966 | 1 | 0 |
| t+36 s | 0 | 100 | 100 | 0.965646 | 0.965586 | 0 | 100 | 75.1084 | 16.3966 | 1 | 0 |
| t+38 s | 0 | 100 | 100 | 0.957726 | 0.957676 | 0 | 100 | 75.1083 | 16.3966 | 1 | 0 |
| t+40 s | 0 | 100 | 100 | 0.95173 | 0.95173 | 0 | 100 | 75.1628 | 16.3966 | 1 | 0 |
| t+42 s | 0 | 100 | 100 | 0.948125 | 0.948093 | 0 | 100 | 75.1183 | 16.3966 | 1 | 0 |
| t+44 s | 0 | 100 | 100 | 0.943599 | 0.943539 | 0 | 100 | 75.1178 | 16.3966 | 1 | 0 |

FAILED expects: 0

fps (results.csv min_fps above); last Perf lines:
```
[   78.111] [t15472] Perf find all (ms a frame, calls a frame): 0.172 ms, 0.60 calls in all: Willie_BP_C 0.044 (0.16), StaticMeshComponent 0.031 (0.06), UI_Dialog_Widget_Fencer_FreeMode_C 0.023 (0.06), Blood_BP_P4_C 0.017 (0.06), AI_BP_C 0.014 (0.06), RunningBlood_BP_C 0.010 (0.06), UI_WIN_C 0.007 (0.03), Actor 0.004 (0.01), UI_Lose_C 0.004 (0.03), UI_NextFIght_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), PrimitiveComponent 0.004 (0.01), BP_HalfSwordGameMode_C 0.002 (0.01), DecalComponent 0.001 (0.01), ModularWeaponBP_C 0.001 (0.01)
[   78.111] [t15472] Perf: 71.9 fps (frame 13.9 ms mean, 15 worst) over 2 s; mod 1.18 ms a frame, tick 0.25 (1 calls), before tick 0.16 (623 calls), after tick 0.48 (623 calls), pose 0.25 (623 calls), fingers 0.01 (623 calls), feet 0.01 (623 calls), finger copy 0.02 (623 calls), body hit 0.00 (25 calls); config reads 106 a frame; log 1 lines a frame, 0.013 ms
[   78.111] [t15472] Perf game thread: 7.27 ms CPU a frame (52% busy)
```
Lines verbatim (Injury / Walk: / Script: player_dismember, player_event, pawn_set, stick, input / Cut watch):
```
[   33.117] [t15472] Script: hsvr.pawn_set Leg_L Health = 1 (set)
[   33.126] [t15472] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 1, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.70; standing
[   35.127] [t15472] Injury: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg OUT (health 18, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x0.85; standing
[   35.890] [t15472] Injury changed: left arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00), right arm ok (weaker by its health: flat's tonus) (health 100, broken 0, dislocated 0, disloc state 0.00); left leg ok (health 25, broken 0, dislocated 0), right leg ok (health 100, broken 0, dislocated 0); back broken 0; walk speed x1.00; standing
```
