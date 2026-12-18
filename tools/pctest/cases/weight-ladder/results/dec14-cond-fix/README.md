# Conditioning fix (Dec 14): collision-only joints at the item's centre + the solver's own inertia

## Setup
- Build: cg7trt cdfeb627, dll 15a51c83, his live ini 90F8E106.
- Cases: the fix-live list, 16 droop cases (8 cells x2) plus 35 ladder cells x3, on test copies only.
  - **A** (WL1): `pose_hold_solver_inertia=0`, so the joint fix only (`pose_free_joint_at_com=1`).
  - **B** (WL2): both on, the defaults.
- **Base:** dec14-drive-fix "fix + live" (847DF933, the installed drive fix).
- **Quick check before the ladder** (med_axe1h_1h, dev_inertia_probe=1):
  - The 6 arm free joints now sit 0.5 cm from the axe's centre, and the helmet pairs 0-2 cm from it.
  - E drops to 42.8/12.1/2.3: only the grip point and the bounds are left.
  - The solver's inertia across, over the mod's, goes from 8.7 to 1.48, as predicted.
  - The "turns with the solver's inertia" line agrees with the probe: 792 along, 1175 across.

## Files
| file | what it holds |
|---|---|
| table-A-vs-base.txt, table-B-vs-base.txt, table-B-vs-A.txt | lag / trail / overswing / follow per cell (table.py) |
| droop-A-vs-base.txt, droop-B-vs-base.txt | still-hold droop (gen_droop.py table) |
| hold-ratio.txt | true turn torque / turn cap per Hold line (hold_ratio.py); true = the joint's reading x 3 substeps |
| turn-read-A.txt, turn-read-B.txt | turn_read.py on med_axe1h_1h, med_mace2h_1h and min_axe2h_1h |
| swing-speed-vs-flat.txt | VR "Whoosh: swing" peak tip speed (p90 x1.3) for base / A / B, beside the flat reference table (private) |
| run-A.txt, run-B.txt | the driver logs |

The flat reference is ROUGH:
- it predates the held-input rig fix, and real flat swings run 1.3-1.6x its values;
- sizes map min -> min, med -> med, giga -> max;
- the ladder's VR swings follow a recorded swing track, so they show how the weapon follows his hand, not his strongest swing.

## Result: the wrist now does what the ini says

**True torque against the cap** (hold-ratio.txt):

| cell | base p50 / p90 / max, spikes | A p50 / p90 / max, spikes | B p50 / p90 / max, spikes |
|---|---|---|---|
| med_axe1h_1h | 2.66 / 7.8 / 16.0, 662 HoldSpike | 1.15 / 1.74 / 3.7, 0 | 0.97 / 1.35 / 2.6, 0 |
| med_mace2h_1h | 4.55 / 12.2 / 19.5, 685 | 1.51 / 1.96 / 3.3, 0 | 1.17 / 1.43 / 1.7, 0 |
| min_axe2h_1h | 2.43 / 8.9 / 12.4, 500 | 1.34 / 3.00 / 3.7, 0 | 0.95 / 1.26 / 1.6, 0 |

- B keeps to the cap. p90 can reach 1.41x, because the physics clamps each cross axis on its own.
- A is still about 1.5x over, from the grip-point floor the engine keeps.

**Droop** (still hold, degrees):

| cell | base | A | B | weight/rot_k (honest, small-angle) |
|---|---|---|---|---|
| med_axe2h_1h | 6.9 | 15.5 | 44.3 | 30 |
| med_mace1h_1h | 1.5 | 12.2 | 19.1 | 18 |
| med_mace2h_1h | 1.8 | 12.7 | 19.7 | 18 |
| med_pollaxe_1h | 15.7 | 23.8 | 56.8 | 39 |
| min_axe2h_1h | 32.9 | 50.7 | 64.8 | 120 (capped) |
| min_mace1h_1h | 11.4 | 49.3 | 62.0 | 102 (capped) |
| min_mace2h_1h | 7.8 | 39.9 | 54.3 | 70 (capped) |
| min_pollaxe_1h | 42.4 | 71.8 | 80.1 | 115 (capped) |

- B's droop lands on what the ini's turn stiffness implies (maces 19 vs 18). The axe and pollaxe sag past it, which is the large-angle and cap effect.

**Swings vs base:**
- Trail rises a lot: B +50-450% on the one-hand cells, A +3-260%.
- Lag changes little: -18% to +41%.
- Follow changes by up to ±30%.
- Spec orderings: base 26 pass / 12 fail, A 24 / 11, B 20 / 15. Every ordering is a "should keep up less than" comparison on follow.

## Two-hand grabs (min Willie)
| cell | base | A | B | note |
|---|---|---|---|---|
| min_axe2h_2h | pass 3/3 | FAIL 3/3 | FAIL 3/3 | the axe hangs about 20 cm off the left hand (needs 10): it now sags out of reach |
| min_mace2h_2h | pass 3/3 | pass 3/3 | FAIL 3/3 | left squeeze 11.9 cm from the nearest grip |
| min_pollaxe_2h | FAIL 3/3 | FAIL 3/3 | **pass 3/3** | fails on every earlier side |

The second-hand reach (or the first hand's carry while the second hand closes in) has to allow for an honest sag, or these grabs fail.

## Swing speed vs flat (rough)
- One-hand cells were already below the flat reference on base: most VR cells sit at 0.6-0.9x of flat before flat's own x1.3-1.6.
- A and B lower the heavy 1H cells further: min axe1h 16.4 -> 12.1 / 10.7, min mace1h 13.1 -> 9.6 / 9.4, min mace2h_1h 14.4 -> 9.4 / 10.1.
- Swords and knives are about unchanged.
- 2H axes stay at or above the flat value. The 2H pollaxe went up: giga 12.0 -> 18.3 / 16.4.
- Read this as a direction only: the honest hold is slower than flat for heavy one-hand weapons on a min Willie.
