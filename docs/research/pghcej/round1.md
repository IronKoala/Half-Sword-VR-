# Stamina joint-load fix, round 1 (Dec 14): A/B, no install

Built the branch tip **168c0c36**, main.dll SHA1 **C19DA2FB** (C19DA2FB565C3B18267C93BC319A3351BDD1575B), staged as
HSVR-Private\main.dll.pghcej-168c0c36. The installed dll at test time was **A92B5C31** (c6c8qm 6bfa8542, installed by that
thread this morning), not 522994A9, so the "old" side of the A/B is A92B5C31. Its change is stuck swords, not stamina.

Runs (test copy E, his ini as the base ini, 72 fps cap, 2 runs of each case):
- list-fix.txt with the installed dll: all 8 cases passed, 3 marked SLOW (another thread's two test games started on top of
  this run, 02:07 to 02:13; min fps 47 to 64).
- list-fix.txt with the new build: all 8 passed, none slow (72 fps).
- list-trace.txt, VR cases only, new build: all 8 passed, 72 fps.
- Nothing crashed. Raw results: HSVR-Private\stamina-cost-dec14\.

## Still hold: the joint now reads the weapon's weight

| case | installed hold_n_r (N) | new hold_n_r (N) | weapon weight |
|---|---|---|---|
| min arming | 5.3 / 5.3 | 15.3 / 15.3 | 15.3 N |
| med arming | 4.9 / 4.7 | 15.3 / 15.3 | 15.3 N |
| giga arming | 5.2 / 5.5 | 15.3 / 15.3 | 15.3 N |
| med mace | 5.4 / 5.5 | 16.5 / 16.4 | 16.5 N |

Old reads 1/3 of the weight, new reads exactly the weight (1.00x). The fix does what it says.

## Stamina left after the 4 s flurry (bar starts at 100)

| case | flat reference | installed (r1 / r2) | new (r1 / r2) | closer to flat? |
|---|---|---|---|---|
| min arming | ~98 | 18 / 23 | 96 / 98 | yes, much |
| med arming | 83 | 0 / 0 | 76 / 76 | yes, much |
| giga arming | 100 | 83 / 80 | 100 / 100 | yes |
| med mace | 0-15 | 17 / 41 | 100 / 99 | **no: far worse** |

The arming swords now land right on the flat game. The mace goes the wrong way: in the flat game a mace flurry empties
the bar, the old build left 17-41, the new build leaves it full.

## All numbers

burn_int / burn_max / stamina / hold_n_r / Aim_Swing_Speed / tip speed (cm/s), per phase. fps = lowest / mean.

Installed A92B5C31:

| case | fps | hold | single | flurry | HoldSpike lines |
|---|---|---|---|---|---|
| r1 min arming | 69 / 70 | 5.8 / 0.59 / 100 / 5.3 / 0 / 2 | 8.1 / 1.5 / 100 / 12.3 / 0 / 820 | 131 / 96 / 18 / 868 / 75 / 2441 | 0 |
| r2 min arming | 55 / 70 SLOW | 5.6 / 1.3 / 100 / 5.3 / 0 / 80 | 8.1 / 1.6 / 100 / 5.6 / 19 / 869 | 125 / 104 / 23 / 52 / 75 / 2324 | 12 |
| r1 med arming | 70 / 72 | 1.3 / 0.14 / 100 / 4.9 / 0 / 2 | 3.5 / 3.7 / 100 / 4.9 / 0 / 2148 | 166 / 89 / 0 / 28 / 75 / 2037 | 46 |
| r2 med arming | 47 / 69 SLOW | 1.3 / 0.61 / 100 / 4.7 / 0 / 60 | 3.3 / 2.7 / 100 / 4.7 / 18 / 917 | 164 / 107 / 0 / 42 / 75 / 2050 | 43 |
| r1 giga arming | 64 / 71 SLOW | 0.57 / 0.09 / 100 / 5.2 / 0 / 20 | 1.3 / 1.9 / 100 / 5.2 / 0 / 959 | 78 / 50 / 83 / 32 / 75 / 1469 | 76 |
| r2 giga arming | 72 / 72 | 0.58 / 0.06 / 100 / 5.5 / 0 / 2 | 1.3 / 2.1 / 100 / 6.2 / 0 / 1035 | 78 / 54 / 80 / 29 / 75 / 1581 | 91 |
| r1 med mace | 69 / 72 | 5.7 / 1.5 / 100 / 5.4 / 0 / 62 | 11.3 / 2.4 / 100 / 10.8 / 0 / 926 | 132 / 123 / 17 / 41 / 75 / 2143 | 55 |
| r2 med mace | 69 / 71 | 5.7 / 0.63 / 100 / 5.5 / 0 / 6 | 10.6 / 2.3 / 100 / 5.2 / 0 / 946 | 114 / 74 / 41 / 159 / 75 / 1955 | 93 |

New C19DA2FB:

| case | fps | hold | single | flurry | HoldSpike lines |
|---|---|---|---|---|---|
| r1 min arming | 72 / 70 | 5.8 / 0.59 / 100 / 15.3 / 0 / 2 | 8.2 / 1.7 / 100 / 15.3 / 0 / 861 | 65 / 40 / 96 / 74 / 75 / 2284 | 86 |
| r2 min arming | 72 / 72 | 5.8 / 0.59 / 100 / 15.3 / 0 / 2 | 8.2 / 1.7 / 100 / 15.3 / 0 / 859 | 65 / 45 / 98 / 286 / 75 / 2410 | 106 |
| r1 med arming | 72 / 72 | 1.3 / 0.14 / 100 / 15.3 / 0 / 2 | 3.3 / 2.2 / 100 / 15.3 / 0 / 932 | 84 / 34 / 76 / 359 / 75 / 2299 | 107 |
| r2 med arming | 72 / 72 | 1.3 / 0.14 / 100 / 15.3 / 0 / 2 | 3.3 / 2.2 / 100 / 15.3 / 0 / 930 | 84 / 32 / 76 / 143 / 75 / 1987 | 102 |
| r1 giga arming | 72 / 72 | 0.58 / 0.06 / 100 / 15.3 / 0 / 2 | 1.2 / 1.1 / 100 / 15.3 / 0 / 975 | 48 / 31 / 100 / 99 / 75 / 1491 | 114 |
| r2 giga arming | 72 / 72 | 0.58 / 0.06 / 100 / 15.3 / 0 / 2 | 1.2 / 1.1 / 100 / 15.3 / 0 / 1045 | 45 / 30 / 100 / 1052 / 75 / 1721 | 123 |
| r1 med mace | 72 / 72 | 5.7 / 0.58 / 100 / 16.5 / 0 / 2 | 7.0 / 1.0 / 100 / 16.5 / 0 / 895 | 55 / 45 / 100 / 1492 / 75 / 1979 | 226 |
| r2 med mace | 72 / 72 | 5.7 / 0.58 / 100 / 16.4 / 0 / 2 | 7.0 / 1.0 / 100 / 16.5 / 0 / 897 | 57 / 55 / 99 / 372 / 75 / 2089 | 237 |

Single cuts stay nearly free on both (as in the flat game). Hold burn is the same on both. The flurry hold_n_r is a single
moment's reading at the end of the flurry, so it jumps around; the still-hold figure is the one that matters.

HoldSpike lines (the log's "joint read past the drive's caps" notes) roughly double on the new build (arming 86-123 vs
0-91; mace 226-237 vs 55-93). That is expected: the same spikes now read 3x larger, so more of them pass the line's threshold.
Nothing else changed with them.

## Why the mace goes the wrong way (from the "Stamina:" lines)

Each line splits the hand's burn into a force part and a torque part ("joint F + T", in the game's raw units, before the
N / N m conversion). The fix only changes that conversion (raw / substep instead of raw / frame), so the same swing should give
the same raw parts and 3x the N / N m. That is what the force part does. The torque part does not: on the mace its raw part
falls from about 900-1470 to about 250-290 (N m from 6.5-10 down to 5.5-6), on the arming swords from about 560-2080 to
540-700. The mace's burn is mostly torque, so it falls the most.

My reading (not proven): with N / N m now 3x larger, the arm cap ("bounded by his arm's caps") holds the swing back harder, so
the weapon is driven with less torque and the raw torque the burn sees drops. The flurry tip speed hardly changes
(mace ~2000-2100 cm/s on both), so the mace isn't visibly swinging slower; it is the torque the hold joint carries that fell.

Three biggest-burn lines per case and dll (trimmed after the swing cap):

med mace, installed:
- `bar 18.7, burn 60.96 = joint 124 + 1469 (read; 86 N, 10.1 N m) ... swing cap 1.28 (slowed to 0.47: x4.53, bounded by his arm's caps)`
- `bar 93.9, burn 31.65 = joint 31 + 996 (read; 22 N, 6.9 N m) ... swing cap 1.03 (slowed to 0.73: x1.89, bounded by his arm's caps)`
- `bar 78.8, burn 28.46 = joint 21 + 908 (read; 15 N, 6.5 N m) ... swing cap 1.02 (slowed to 0.72: x1.93, bounded by his arm's caps)`

med mace, new:
- `bar 99.9, burn 14.21 = joint 140 + 253 (read; 303 N, 5.5 N m) ... swing cap 1.21 (slowed to 0.80: x1.58, bounded by his arm's caps)`
- `bar 99.9, burn 14.12 = joint 129 + 282 (read; 280 N, 6.1 N m) ... swing cap 1.15 (slowed to 0.83: x1.46, bounded by his arm's caps)`
- `bar 99.9, burn 13.16 = joint 90 + 286 (read; 194 N, 6.2 N m) ... swing cap 1.17 (slowed to 0.77: x1.69, bounded by his arm's caps)`

med arming, installed:
- `bar 83.4, burn 69.87 = joint 171 + 2079 (read; 115 N, 14.0 N m) ... swing cap 1.04 (slowed to 0.83: x1.47, bounded by his arm's caps)`
- `bar 0.0, burn 64.83 = joint 216 + 1050 (read; 157 N, 7.6 N m) ... swing cap 1.71 (slowed to 0.44: x5.14, bounded by his arm's caps)`
- `bar 50.5, burn 49.07 = joint 41 + 560 (read; 29 N, 3.9 N m) ... swing cap 2.72 (slowed to 0.61: x2.72)`

med arming, new:
- `bar 98.9, burn 33.25 = joint 230 + 702 (read; 497 N, 15.2 N m) ... swing cap 1.19 (slowed to 0.75: x1.76, bounded by his arm's caps)`
- `bar 93.7, burn 27.52 = joint 168 + 684 (read; 362 N, 14.8 N m) ... swing cap 1.08 (slowed to 0.85: x1.39, bounded by his arm's caps)`
- `bar 86.0, burn 21.61 = joint 34 + 541 (read; 74 N, 11.7 N m) ... swing cap 1.25 (slowed to 0.73: x1.86, bounded by his arm's caps)`

min arming, installed:
- `bar 73.6, burn 50.57 = joint 150 + 758 (read; 105 N, 5.3 N m) ... swing cap 1.86 (slowed to 0.62: x2.60, bounded by his arm's caps)`
- `bar 53.1, burn 44.28 = joint 131 + 962 (read; 92 N, 6.8 N m) ... swing cap 1.35 (slowed to 0.63: x2.54, bounded by his arm's caps)`
- `bar 22.2, burn 30.82 = joint 17 + 958 (read; 11 N, 6.4 N m) ... swing cap 1.05 (slowed to 0.49: x4.10, bounded by his arm's caps)`

giga arming, installed:
- `bar 98.2, burn 33.75 = joint 46 + 2767 (read; 34 N, 20.4 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 96.0, burn 21.91 = joint 72 + 1754 (read; 53 N, 12.8 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 85.6, burn 13.97 = joint 78 + 1086 (read; 56 N, 7.8 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

(The new build's min and giga arming lines look like med arming's: N 3x, raw torque part smaller. All lines are in
HSVR-Private\stamina-cost-dec14\parsed-*.txt.)

## Trace run (new build, VR only, 4 s flurry)

| case | flurry burn_int r1 / r2 | stamina left r1 / r2 | mean / max hand burn rate a tick (r1) |
|---|---|---|---|
| min arming | 68 / 65 | 95 / 97 | 19.0 / 46 |
| med arming | 83 / 85 | 78 / 79 | 25.9 / 168 |
| giga arming | 49 / 49 | 100 / 100 | 14.0 / 37 |
| med mace | 49 / 57 | 100 / 100 | 14.5 / 35 |

Same picture as the A/B: arming swords close to flat, mace near free.

## Install check (INSTALL GO criteria)

- (a) New build crashed no case: **pass**.
- (b) Still-hold hold_n_r 0.7-1.5x the weapon's weight: **pass** (1.00x on all four).
- (c) Stamina after the flurry no further from flat than the installed build (or within 10): **fails on med mace**
  (installed 17 / 41 against flat 0-15; new 100 / 99). The three arming cases pass easily.

So I did **not** install. His game folder is unchanged: installed main.dll is still A92B5C31.

Suggested next step: find why the raw torque part of the burn drops on the new build (check whether the arm cap now bites
on the mace flurry and lowers the hold's torque), and keep the mace's torque burn where it was while the force reading is
fixed; then rerun this list.
