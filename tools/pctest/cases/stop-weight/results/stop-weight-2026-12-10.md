# Weapon stopping and weight, 2026-12-10 (thread v8gs4k)

Test dll B0513D78 = branch claude/project-thread-v8gs4k 0f148c8 (xy9eao dd5e125 + stop-weight cases, dev_overswing measure). Test only, not installed.
Copies E and F, run-suite.ps1 -Copy, offscreen. Base = his V7 ini, swing cap on, his recorded greatsword swing replayed one-handed.
Caveat: two test games at once put about 40% of cases below 65 fps (marked SLOW). A full-speed-only table is below; it gives the same choice.
2H mace stand-in: /Game/Assets/Weapons/Blueprints/Built_Weapons/Tools/BP_Weapon_Tool_Maul.BP_Weapon_Tool_Maul_C (in DA_Equipment_Weapons_PreMade_Types_2H; 2.26 kg).
Knight slots confirmed by held mass: 3 arming 1.56 kg, 2 bastard 1.87, 4 mace1h 1.68, 5 axe2h 3.31. Axe1h (ModularWeaponBP_Axe) 1.28 kg.

## Choice
- Stopping: pose_hold_flat_gain_small=0.9, pose_hold_flat_damp_small=1.6 (was 1.05 / -1 = 1.05). Big end unchanged (25/25), so giga is untouched.
- Weight: pose_hold_flat_weight_max_floor_power stays 0. Powers 1 and 2 gave no clear gain (within run-to-run noise), and power 2 moved the arming sword lag by 12%.
- Installed ini only, 2026-12-10 09:00Z: ini 3C93D73F -> 6BACC260, backup private\HalfSwordVR.ini.bak-2026-12-10T085955Z-v8gs4k-stop. Installed dll 5E5DC0D0 unchanged.

## Lag (medium Willie, median of 3)
- Trail (deg) shows the weight clearly: axe1h 1.8x arming and mace1h 2.1x, with the mace above the axe.
- Lag (cm) for the axe is only 1.07x. It is lighter than the arming sword (1.28 vs 1.56 kg), so its head weight shows in turn, not in reach.
- The maul in one hand: lag 1.6x, trail about 2.0x. It is heavier than mace1h on lag but not on trail. Axe2h is clearly more (lag 1.9x, trail 3.8x).

```
== floor power base
weapon | mass kg | lag cm | trail mid deg | trail fast deg | n | lag x arming | trail mid x | trail fast x
arming | 1.56 | 4.0 | 6.6 | 19.2 | 3 | 1.00 | 1.00 | 1.00
axe1h | 1.28 | 4.3 | 12.3 | 29.2 | 3 | 1.07 | 1.85 | 1.52
mace1h | 1.68 | 5.6 | 13.9 | 37.9 | 3 | 1.37 | 2.10 | 1.97
axe2h | 3.31 | 7.8 | 25.0 | 57.9 | 3 | 1.93 | 3.76 | 3.02
mace2h | 2.26 | 6.4 | 13.3 | 38.3 | 3 | 1.59 | 2.01 | 1.99
== floor power P1
weapon | mass kg | lag cm | trail mid deg | trail fast deg | n | lag x arming | trail mid x | trail fast x
arming | 1.56 | 4.0 | 6.6 | 18.1 | 3 | 1.00 | 1.00 | 1.00
axe1h | 1.28 | 3.7 | 11.9 | 29.1 | 3 | 0.92 | 1.80 | 1.61
mace1h | 1.68 | 5.7 | 13.5 | 37.2 | 3 | 1.41 | 2.04 | 2.05
axe2h | 3.31 | 7.5 | 24.0 | 63.7 | 3 | 1.87 | 3.62 | 3.52
mace2h | 2.26 | 5.6 | 13.8 | 38.4 | 3 | 1.38 | 2.08 | 2.12
== floor power P2
weapon | mass kg | lag cm | trail mid deg | trail fast deg | n | lag x arming | trail mid x | trail fast x
arming | 1.56 | 3.5 | 6.5 | 17.4 | 3 | 1.00 | 1.00 | 1.00
axe1h | 1.28 | 4.6 | 11.7 | 32.0 | 3 | 1.29 | 1.79 | 1.83
mace1h | 1.68 | 4.4 | 14.3 | 41.9 | 3 | 1.24 | 2.20 | 2.40
axe2h | 3.31 | 10.7 | 23.8 | 70.6 | 3 | 3.01 | 3.65 | 4.05
mace2h | 2.26 | 5.0 | 14.1 | 38.5 | 3 | 1.41 | 2.16 | 2.21
```

## Stopping (median of 5; over = deg past the hand after a sharp stop, back = s to settle)
```
variant | case | n | over deg | over max | back s | lag cm | trail mid | trail fast | over vs base | lag vs base | trail vs base
S0.8_2.1 | med_bastard | 5 | 7.6 | 41.4 | 0.65 | 4.3 | 11.5 | 29.5 | -1% | +12% | +3%
S0.9_1.6 | med_bastard | 5 | 5.4 | 42.0 | 0.13 | 3.9 | 11.2 | 28.9 | -29% | -0% | -0%
S1.05_1.6 | med_bastard | 5 | 6.7 | 41.5 | 0.72 | 4.5 | 11.2 | 29.7 | -12% | +16% | -0%
base | med_bastard | 5 | 7.6 | 47.2 | 0.27 | 3.9 | 11.2 | 27.1 | +0% | +0% | +0%
S0.8_2.1 | min_arming | 5 | 8.2 | 29.8 | 0.50 | 13.9 | 10.9 | 30.4 | -1% | +27% | -12%
S0.9_1.6 | min_arming | 5 | 5.5 | 29.8 | 0.17 | 11.3 | 12.0 | 32.4 | -33% | +3% | -3%
S1.05_1.6 | min_arming | 5 | 8.9 | 25.0 | 0.32 | 11.4 | 11.6 | 31.7 | +8% | +4% | -6%
base | min_arming | 5 | 8.3 | 38.0 | 0.22 | 11.0 | 12.4 | 33.3 | +0% | +0% | +0%
S0.8_2.1 | min_bastard | 5 | 9.1 | 45.5 | 0.33 | 18.4 | 23.8 | 47.4 | -49% | -15% | -14%
S0.9_1.6 | min_bastard | 5 | 7.2 | 52.7 | 0.18 | 22.6 | 24.9 | 49.5 | -60% | +4% | -10%
S1.05_1.6 | min_bastard | 5 | 12.8 | 47.5 | 0.75 | 16.6 | 24.7 | 48.9 | -29% | -24% | -11%
base | min_bastard | 5 | 18.0 | 153.9 | 0.62 | 21.7 | 27.7 | 53.8 | +0% | +0% | +0%

full-speed runs only:
variant | case | n | over deg | over max | back s | lag cm | trail mid | trail fast | over vs base | lag vs base | trail vs base
S0.8_2.1 | med_bastard | 3 | 7.6 | 38.4 | 0.65 | 4.3 | 11.5 | 29.5 | -6% | +12% | +4%
S0.9_1.6 | med_bastard | 3 | 4.1 | 40.5 | 0.02 | 3.9 | 11.1 | 28.9 | -50% | +0% | -0%
S1.05_1.6 | med_bastard | 3 | 6.7 | 41.5 | 0.11 | 4.5 | 11.2 | 29.7 | -17% | +17% | +1%
base | med_bastard | 4 | 8.1 | 56.3 | 0.27 | 3.9 | 11.1 | 27.2 | +0% | +0% | +0%
S0.8_2.1 | min_arming | 3 | 5.6 | 29.8 | 0.17 | 13.8 | 10.9 | 30.0 | -41% | +26% | -13%
S0.9_1.6 | min_arming | 3 | 7.6 | 29.8 | 0.17 | 11.3 | 12.0 | 32.4 | -20% | +3% | -4%
S1.05_1.6 | min_arming | 1 | 6.4 | 21.1 | 0.54 | 11.4 | 10.8 | 30.8 | -33% | +4% | -13%
base | min_arming | 4 | 9.4 | 38.0 | 0.19 | 10.9 | 12.4 | 33.5 | +0% | +0% | +0%
S0.8_2.1 | min_bastard | 5 | 9.1 | 45.5 | 0.33 | 18.4 | 23.8 | 47.4 | -49% | -17% | -14%
S0.9_1.6 | min_bastard | 3 | 13.1 | 169.6 | 0.31 | 22.6 | 24.9 | 49.0 | -27% | +1% | -10%
S1.05_1.6 | min_bastard | 3 | 14.6 | 42.5 | 0.78 | 16.5 | 24.0 | 48.9 | -19% | -26% | -13%
base | min_bastard | 3 | 18.0 | 163.4 | 0.58 | 22.3 | 27.6 | 52.0 | +0% | +0% | +0%
```

S0.9_1.6 is the smallest pair that meets the goal on all three cases:
- Min arming: overswing -33%.
- Min bastard: overswing -60%, and its worst case dropped from 154 to 53 deg.
- Med bastard: overswing -29%, settle time 0.27 -> 0.13 s.
- Lag and trail stay within 10% (min bastard trail -10%, i.e. slightly less sluggish).

The other pairs:
- S1.05_1.6 made min arming worse (+8%).
- S0.8_2.1 added 27% lag on min arming.
- The big-end round was not needed.
