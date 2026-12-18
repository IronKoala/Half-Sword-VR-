# Stamina joint-load fix, round 2 (Dec 14): with cg7trt's drive fix, arm cap on and off. No install.

Built a local test branch (not pushed): claude/project-thread-pghcej aa045622 + claude/project-thread-cg7trt e0afe04b
(includes cdfeb627), merge **0229fa10**, no conflicts. main.dll SHA1 **01E136AB** (01E136AB9191F51413840E7CFFCCCAB206C137D9),
staged as HSVR-Private\main.dll.pghcej+cg7trt-0229fa10. cg7trt's two new switches (pose_free_joint_at_com,
pose_hold_solver_inertia) default to on and are not in his ini, so they were on.

Runs (test copy E, his ini as base, 72 fps cap, 2 runs each):
- **combo, cap on**: list-fix.txt with 01E136AB. 8/8 passed; r2 med arming (min 39 fps) and r2 giga arming (min 61 fps)
  were SLOW.
- **combo, cap off**: list-fix-nocap.txt (pose_stamina_arm_cap=0) with 01E136AB. 8/8 passed, all 72 fps.
- **fix alone, cap off**: list-fix-nocap.txt with C19DA2FB (round 1's build). 8/8 passed, all 72 fps.
- Nothing crashed. The test games waited about 70 minutes for a free slot (another thread's WL1/WL2 games) and ran 03:43-04:01.
  Raw results: HSVR-Private\stamina-cost-dec14\r2-*.

## Stamina left after the 4 s flurry (r1 / r2)

| case | flat | installed (round 1) | fix alone, cap on (round 1) | fix alone, cap off | combo, cap on | combo, cap off |
|---|---|---|---|---|---|---|
| min arming | ~98 | 18 / 23 | **96 / 98** | 0 / 0 | 64 / 54 | 68 / 56 |
| med arming | 83 | 0 / 0 | **76 / 76** | 0 / 0 | 42 / 47 | 13 / 2 |
| giga arming | 100 | 83 / 80 | **100 / 100** | 3 / 29 | **99 / 97** | **97 / 100** |
| med mace | 0-15 | 17 / 41 | 100 / 99 | **0 / 0** | 80 / 82 | **0 / 0** |

No setup matches all four:
- **Combo with the cap on** moves the mace the right way compared with the fix alone (100 → 80), but nowhere near flat (0-15). It
  also makes both lighter arming swords cost much more than the fix alone (min 96 → ~60, med 76 → ~45).
- **Combo with the cap off** gets the mace (0) and giga (~100) right. But med arming empties the bar (13 / 2 against 83), and min
  arming lands at ~60 (against ~98).
- **Fix alone with the cap off** empties the bar on everything. Its drive is the over-strong one, so with no cap the torque is huge
  (up to 177 N m logged on giga).

## Combo vs fix alone: what changes in the flurry

| | fix alone, cap on (round 1) | combo, cap on | combo, cap off | fix alone, cap off |
|---|---|---|---|---|
| flurry tip speed, cm/s (min / med / giga arming / mace) | 2280-2410 / 1990-2300 / 1490-1720 / 1980-2090 | 2480-2760 / 2560-5390* / 2570-8140* / 2700-2980 | 2330-2560 / 2510-2710 / 2460-2620 / 3020-3030 | 2360-2480 / 2020 / 1470-1610 / 2200-2380 |
| HoldSpike lines per case (min / med / giga / mace) | 86-106 / 102-107 / 114-123 / 226-237 | 0-1 / 8-11 / 11-19 / 30-50 | 3-7 / 6-11 / 10-16 / 14-21 | 62-86 / 98-107 / 109-112 / 230-235 |

\* one-off spikes in the end-of-flurry reading (one run each).

With cg7trt's fix the weapon swings faster (10-40% more tip speed), and HoldSpike lines almost disappear (from 100-240 a case
to 0-50). That fits their finding that the old drive was 5-10x stronger than written: its spikes are gone.

## The arm cap and the turn cap (combo)

Per case: how many of the ~40 "Stamina:" lines (about one a second over the whole case) say "bounded by his arm's caps", the
largest N m in those lines, and the drive's turn cap as the HoldSpike lines give it (median).

| case | combo cap on: bounded / max N m / turn cap | combo cap off: max N m / turn cap | fix alone cap on (round 1): bounded / max N m / turn cap |
|---|---|---|---|
| min arming | 0 , 0 / 20, 16 / 18.3 | 18, 9 / 18.3 | 3, 4 / 10.5 / 10.5 |
| med arming | 3, 3 / 15, 24 / 16-18 | 27, 18 / 18.3 | 4, 3 / 15 / 15 |
| giga arming | 0, 0 / 21, 24 / 18-21 | 83, 18 / 18-21 | 0, 0 / 21 / 21 |
| med mace | 10, 10 / 13, 15 / 15 | 24, 21 / 16-17 | 10, 11 / 6.2-6.5 / 5.8 |

The mace is the one the cap touches. On the fix alone its turn cap read 5.8 N m and the torque sat right at it (6.2-6.5). With
the combo the mace's turn cap reads about 15 N m, and the torque reaches 13-15 N m. So the cap is now much less tight, which is why the
mace's burn went up (100 → 80 left). It is still bounded on 10 of 40 lines, and with the cap off it reaches 21-24 N m and the bar
empties.

Mace Stamina lines, combo with the cap on (trimmed):
- `bar 88.2, burn 25.74 = joint 175 + 543 (read; 378 N, 11.7 N m) ... swing cap 1.20 (slowed to 0.74: x1.80, bounded by his arm's caps)`
- `bar 99.7, burn 21.52 = joint 232 + 311 (read; 500 N, 6.7 N m) ... swing cap 1.32 (slowed to 0.75: x1.76, bounded by his arm's caps)`
- `bar 95.2, burn 20.61 = joint 63 + 442 (read; 135 N, 9.5 N m) ... swing cap 1.36 (slowed to 0.72: x1.92, bounded by his arm's caps)`

Combo with the cap off:
- `bar 60.2, burn 102.15 = joint 94 + 1088 (read; 203 N, 23.5 N m) ... swing cap 2.88 (slowed to 0.59: x2.88)`
- `bar 13.5, burn 95.73 = joint 112 + 713 (read; 243 N, 15.4 N m) ... swing cap 3.87 (slowed to 0.51: x3.87)`
- `bar 0.0, burn 87.64 = joint 21 + 487 (read; 46 N, 10.5 N m) ... swing cap 5.75 (slowed to 0.42: x5.75)`

## All numbers

burn_int / burn_max / stamina / hold_n_r (N) / Aim_Swing_Speed / tip speed (cm/s), per phase. fps = lowest / mean.

Combo, cap on (01E136AB, list-fix.txt):

| case | fps | hold | single | flurry | HoldSpike |
|---|---|---|---|---|---|
| r1 min arming | 66 / 69 | 5.9 / 1.4 / 100 / 15.3 / 0 / 89 | 7.3 / 1.8 / 100 / 15.4 / 0 / 996 | 93 / 75 / 64 / 114 / 75 / 2762 | 1 |
| r2 min arming | 72 / 72 | 6.0 / 0.61 / 100 / 15.4 / 0 / 5 | 7.3 / 1.4 / 100 / 15.2 / 0 / 1061 | 101 / 78 / 54 / 128 / 75 / 2476 | 0 |
| r1 med arming | 68 / 71 | 1.4 / 0.14 / 100 / 15.4 / 0 / 6 | 3.1 / 1.0 / 100 / 11.2 / 0 / 1003 | 111 / 93 / 42 / 398 / 75 / 5395 | 11 |
| r2 med arming | 39 / 68 SLOW | 1.2 / 0.74 / 100 / 15.3 / 0 / 72 | 3.1 / 1.1 / 100 / 15.0 / 13 / 1002 | 109 / 97 / 47 / 581 / 75 / 2561 | 8 |
| r1 giga arming | 72 / 72 | 0.58 / 0.06 / 100 / 15.3 / 0 / 2 | 1.4 / 1.1 / 100 / 18.5 / 19 / 1009 | 55 / 65 / 99 / 189 / 75 / 2572 | 11 |
| r2 giga arming | 61 / 70 SLOW | 0.55 / 0.15 / 100 / 15.4 / 0 / 38 | 1.4 / 1.1 / 100 / 16.5 / 16 / 1017 | 59 / 59 / 97 / 119 / 75 / 8141 | 19 |
| r1 med mace | 72 / 72 | 7.7 / 0.79 / 100 / 16.5 / 0 / 6 | 10.3 / 2.3 / 100 / 17.7 / 0 / 1241 | 80 / 43 / 80 / 409 / 75 / 2701 | 30 |
| r2 med mace | 67 / 72 | 7.7 / 0.82 / 100 / 16.5 / 0 / 5 | 9.9 / 1.8 / 100 / 21.4 / 18 / 1266 | 78 / 37 / 82 / 177 / 75 / 2978 | 50 |

Combo, cap off (01E136AB, list-fix-nocap.txt):

| case | fps | hold | single | flurry | HoldSpike |
|---|---|---|---|---|---|
| r1 min arming | 68 / 70 | 6.0 / 0.61 / 100 / 15.4 / 0 / 5 | 7.3 / 1.2 / 100 / 13.4 / 0 / 993 | 90 / 85 / 68 / 72 / 75 / 2560 | 3 |
| r2 min arming | 72 / 72 | 6.0 / 0.61 / 100 / 15.3 / 0 / 7 | 7.3 / 1.2 / 100 / 19.8 / 19 / 991 | 101 / 109 / 56 / 44 / 75 / 2330 | 7 |
| r1 med arming | 72 / 72 | 1.4 / 0.14 / 100 / 15.4 / 0 / 2 | 3.1 / 1.0 / 100 / 15.4 / 0 / 1007 | 138 / 144 / 13 / 36 / 75 / 2507 | 6 |
| r2 med arming | 72 / 72 | 1.4 / 0.14 / 100 / 15.3 / 0 / 2 | 3.0 / 1.1 / 100 / 15.3 / 18 / 1017 | 147 / 123 / 2 / 138 / 75 / 2715 | 11 |
| r1 giga arming | 72 / 72 | 0.59 / 0.06 / 100 / 15.4 / 0 / 2 | 1.4 / 1.3 / 100 / 15.4 / 0 / 1033 | 63 / 62 / 97 / 147 / 75 / 2462 | 16 |
| r2 giga arming | 72 / 72 | 0.58 / 0.06 / 100 / 15.3 / 0 / 2 | 1.4 / 1.3 / 100 / 15.3 / 0 / 1026 | 58 / 78 / 100 / 4228 / 75 / 2625 | 10 |
| r1 med mace | 72 / 72 | 7.7 / 0.79 / 100 / 16.5 / 0 / 6 | 11.6 / 2.5 / 100 / 15.5 / 0 / 1239 | 194 / 119 / 0 / 39 / 75 / 3026 | 14 |
| r2 med mace | 72 / 72 | 7.7 / 0.79 / 100 / 16.5 / 0 / 6 | 10.4 / 1.9 / 100 / 16.6 / 0 / 1421 | 214 / 120 / 0 / 112 / 75 / 3016 | 21 |

Fix alone, cap off (C19DA2FB, list-fix-nocap.txt):

| case | fps | hold | single | flurry | HoldSpike |
|---|---|---|---|---|---|
| r1 min arming | 72 / 70 | 5.8 / 0.59 / 100 / 15.4 / 0 / 2 | 8.1 / 1.5 / 100 / 11.7 / 0 / 823 | 276 / 296 / 0 / 61 / 75 / 2364 | 62 |
| r2 min arming | 72 / 72 | 5.8 / 0.59 / 100 / 15.3 / 0 / 2 | 8.1 / 1.6 / 100 / 14.2 / 0 / 822 | 316 / 354 / 0 / 16 / 75 / 2479 | 86 |
| r1 med arming | 72 / 72 | 1.3 / 0.14 / 100 / 15.3 / 0 / 2 | 3.4 / 2.7 / 100 / 16.1 / 0 / 937 | 670 / 717 / 0 / 69 / 75 / 2016 | 107 |
| r2 med arming | 72 / 72 | 1.3 / 0.14 / 100 / 15.3 / 0 / 2 | 3.4 / 2.7 / 100 / 16.1 / 0 / 945 | 639 / 606 / 0 / 34 / 75 / 2020 | 98 |
| r1 giga arming | 72 / 72 | 0.58 / 0.06 / 100 / 15.3 / 0 / 2 | 1.3 / 2.0 / 100 / 15.4 / 0 / 974 | 140 / 159 / 3 / 220 / 75 / 1467 | 109 |
| r2 giga arming | 72 / 72 | 0.58 / 0.06 / 100 / 15.3 / 0 / 2 | 1.3 / 1.9 / 100 / 15.4 / 0 / 983 | 122 / 115 / 29 / 90 / 75 / 1611 | 112 |
| r1 med mace | 72 / 72 | 5.7 / 0.58 / 100 / 16.4 / 0 / 2 | 14.2 / 5.0 / 100 / 15.9 / 0 / 938 | 1102 / 753 / 0 / 19 / 75 / 2198 | 230 |
| r2 med mace | 72 / 72 | 5.7 / 0.58 / 100 / 16.4 / 0 / 2 | 14.2 / 5.0 / 100 / 15.9 / 0 / 901 | 1250 / 1237 / 0 / 250 / 75 / 2380 | 235 |

Still hold reads the weapon's weight in every setup (15.3 N arming, 16.5 N mace). Holding still and single cuts cost about the same
everywhere (the combo's hold is a bit dearer on the mace: 7.7 vs 5.7).

## What this says

- The arm cap is what decides the mace. With cg7trt's real-strength drive the mace's turn cap is ~15 N m. The cap trims a mace
  flurry only a little (80 left), and with no cap the mace empties as in the flat game.
- The lighter arming swords go the other way. With the real-strength drive and no cap they cost far more than flat (med 13 / 2
  against 83). The cap helps them, but on the combo they still land 35-40 points under flat.
- So on the combo the cap is too loose for the mace and too weak to save the arming swords. That points at the burn's weighting
  (force vs torque, or per weapon), not at the cap. A next round could be: combo, cap off, with the torque part's weight
  lowered by about 2x, and see whether the arming swords come up to flat while the mace stays near empty.
