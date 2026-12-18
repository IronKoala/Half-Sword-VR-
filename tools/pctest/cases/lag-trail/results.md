# Lag / trail split: test results (2026-12-11)

Builds: split 61029e6 (main.dll SHA1 3A0D14F6) for the A/B; merged tip ff19288 (= lag/trail + b96ejq per-kind speed cap,
SHA1 EAD319CB, CRC 835606B4) for the smoke and matched runs and the install. Baseline dll: 0235478C (5fd8fcc), and for the
matched 2H pair the then-installed 341DF955 (b96ejq 09e864a). Test copy C:\HalfSword\VR\tests\pjl86y, min Willie, replayed Dec 7
greatsword flurries (steps-min_arming_1h.txt, steps-min_bastard_2h*.txt). Kind lines: arming sword = sword 1H, bastard sword = sword 2H.

SLOW = the game ran under 65 fps (other test copies were running at the same time); shown in brackets and not used for pass/fail.

## One hand (arming sword, sword1h), lag/trail 1.25 = old stiff 1.25

| case | factors (log) | one_gap_r_mid cm (lag) | one_turn_r_mid deg (trail) | one_turn_r_fast deg |
|---|---|---|---|---|
| B_1h (old dll, stiff 1.25) | stiffness x1.21 | 10.05 / 9.77 | 11.81 / 12.16 | 31.89 / 33.59 |
| N_1h_same (lag 1.25, trail 1.25) | lag x1.21, trail x1.21 | 9.81 / 9.88 | 12.35 / 11.92 | 33.23 / 33.54 |
| N_1h_lag (lag 0.4, trail 1.25) | lag x0.45, trail x1.21 | **24.21 / 23.88** (+145%) | 12.11 / 12.45 | 33.61 / 32.56 |
| N_1h_trail (lag 1.25, trail 0.4) | lag x1.21, trail x0.45 | 9.72 / 9.70 | **17.41 / 16.38** (+40%) | **42.50 / 43.84** (+30%) |

PASS: same = baseline; lag moves only the gap, trail moves only the angle.

## Two hands (bastard sword, sword2h), lag_two/trail_two 0.7 = old stiff_two 0.7

| case | factors (two hands) | two_hold_lag_mean cm | two_turn_mean deg | fps |
|---|---|---|---|---|
| B_2h (old dll) | stiffness x0.73 | 14.88 / 15.88 / 15.34 / 15.41 | 16.64 / 17.39 / 16.94 / 16.55 | 69-72 |
| N_2h_same | lag x0.73, trail x0.73 | 15.57 / 16.47 | 18.12 / 20.75 | 69-70 |
| N_2h_lag (lag_two 0.3) | lag x0.35 | [16.72 / 17.15 / 17.48 / 17.96] | [17.45 / 16.82 / 18.59 / 21.92] | all SLOW |
| N_2h_lagx (lag_two 0.12) | lag x0.12 | **21.50 / 21.41** (+33%) | 15.87 / 16.28 | 72 |
| N_2h_trail (trail_two 0.3) | trail x0.35 | 15.68 [16.03 / 15.41 / 16.06] | **24.31** [25.25 / 26.13 / 26.18 / 29.71] | one clean |

Matched-key 2H pair (one-hand and two-hand keys both set; the first 2H list set only the _two_ keys, so the new dll held the
one-hand phase at 1.00 where the old used the copy's stiff 1.21). Two alternating rounds, same machine load:

| case | two_hold_lag_mean cm | two_turn_mean deg |
|---|---|---|
| B_2hm (341DF955) | 16.01 15.14 17.59 15.00 17.64 15.99 (mean 16.2) | 23.10 17.52 24.03 17.05 22.57 19.39 (mean 20.6) |
| N_2hm_same (EAD319CB) | 15.30 14.69 15.88 15.45 15.14 15.90 (mean 15.4) | 16.28 15.72 22.95 18.44 17.39 19.23 (mean 18.3) |

Same = baseline within the run-to-run spread (the 2H angle varies 16-24 deg between identical runs).

### Why lag_two moves the 2H gap only a little

Not a force cap: in every 2H case 0 of ~90 "Two hands trail" lines had the pull at its cap (pull forces 13-27 N); the turn
torque was at its cap in 6-39 of them. lag_two does what it says on the pull: the main hand's pull stiffness goes
~330 N/m (0.73) -> ~150 N/m (0.35) -> ~63 N/m (0.12). But most of the 2H gap is geometric: the replayed controllers are
13-22 cm apart while the bastard sword's grip has 9 cm for the hands, so each grip sits ~13-15 cm off its controller even
when standing still, whatever the stiffness. Only the part on top of that is lag, so lag_two needs big steps to show
(0.73 -> 0.12 = +33%).

## Install (2026-12-11 14:48Z)

main.dll EAD319CB74E5AEADB9699A776700900EC429212F (CRC 835606B4), built from ff19288 (97ce8e8 adds only test files).
HalfSwordVR.ini migrated with tools/ini/migrate_lag_trail.py: 42 stiff keys dropped, 147 kind keys written (84 lag/trail),
CRC 23979E00 -> 5D0D6284; every other line unchanged (only the new comment block added). Fallback: 341DF955 + old ini + save in
HSVR-Private\backup-2026-12-11T144745Z-install-3m2zu7-ff19288.
