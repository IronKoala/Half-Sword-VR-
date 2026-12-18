# Dec 18: full weight ladder, his live ini (A) vs refit round 3 (B)

## Setup
- dll 4e1a98b7, branch 35fcbc70: per-kind turn allowed up to x4, joint fix + solver inertia.
- A = his live ini 90F8E106, B = results/dec14-refit ini-r3 (diff vs A: ../dec14-refit/ini-r3.diff).
- 121 cases per side, offscreen:
  - droop cells, 2 runs each;
  - 35 cells, 3 runs each.
- A ran on WL1 and B on WL2, at the same time, 12:06-13:21Z.
- B had 1 SLOW rerun (min_bastard_1h); nothing failed except the grabs below.

## Results
**Spec checks**

| side | pass | fail | note |
|---|---|---|---|
| A | 20 | 15 | |
| B | 20 | 16 | 2 cells are skipped on A because its min mace2h grab never takes |

- The one new fail on B: min_mace1h follows (1.22) better than med_mace1h (1.11). Round 3's min turn/pull overshoots in swing follow, though its droop matches flat.
- The other 15 fails are shared, within 0.1 cm / 2 deg (table-A.txt, table-B-vs-A.txt).

**Cells moved more than 15%** (B vs A, table-B-vs-A.txt)
- min:
  - axe1h: follow +18%;
  - axe2h_1h: trail -26%, follow +53%;
  - mace1h: trail -30%, follow +42%;
  - mace2h_1h: lag -26%, follow +18%.
- med_pollaxe_2h: follow -28%.
- giga_pollaxe_2h: follow +19%.

The pollaxe 2H cells also moved on A between runs (n 3, and the second-hand path); every other med/giga cell is within 15%.

**Droop vs the flat reference**
Flat is the "attack held still, off aim" angle (../dec14-flat-ref). It is rough: a different pose and measure.

| cell | A | B | flat |
|---|---|---|---|
| min mace1h | 62.0 | 33.2 | 32.1 |
| min mace2h_1h | 54.3 | 26.7 | 22.7 |
| min axe2h_1h | 64.8 | 46.2 | 34.2 |
| min pollaxe | 78.8 | 57.8 | 48.5 |
| med mace1h | 19.0 | 18.2 | 30.8 |
| med mace2h_1h | 19.7 | 19.6 | 20.1 |
| med axe2h_1h | 44.2 | 43.8 | 51.6 |
| med pollaxe | 57.9 | 57.1 | 51.4 |

**Min heavy 1H swing tip vs flat** (p90 x1.3 whoosh; flat from ../dec14-flat-ref)

| cell | A | B | flat | B / flat |
|---|---|---|---|---|
| axe1h | 10.7 | 13.1 | 18.9 | 0.69 |
| mace1h | 10.4 | 13.8 | 16.2 | 0.85 |

**Second-hand grabs, 3 runs each**

| cell | A | B |
|---|---|---|
| min_axe2h_2h | 0/3 | 0/3 |
| min_mace2h_2h | 0/3 | 3/3 |
| min_pollaxe_2h, other 2H | pass | pass |

**Saturation** (saturation-A/B.txt)
- Every min 1H heavy cell reads "wrist edge" on both sides: torque@cap 0%, force@cap 0%, swing cap 3-9%.
- On B the turn K rose x2-2.5 (e.g. mace1h 6.3 -> 15.4 N m/rad).
