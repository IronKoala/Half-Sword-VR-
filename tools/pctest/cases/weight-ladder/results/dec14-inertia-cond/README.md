# Inertia conditioning on vs off (Dec 14)

## Setup
- dll: the installed 847DF933 (a7243a8d) on both sides.
- ini: his live 90F8E106 on both sides.
- Cases: 8 droop cells and 3 swing cells (med_axe1h_1h, med_mace2h_1h, min_axe2h_1h), 3 runs each.
- on (WL1): as shipped.
- off (WL2): `p.Chaos.Solver.InertiaConditioning.Enabled=0` under [SystemSettings] in WL2's own user Engine.ini, restored afterwards.
  - From chunk 2 on it was also passed as `-ini:Engine:[SystemSettings]:...` on the command line.
  - Chunk 1 already showed the full effect, so the ini line applies by itself.
- "True" torque = the mod's reading x 3. GetConstraintForce is the last physics substep's impulse / dt_sub; the mod divides it by the frame dt; at 72 fps there are 3 substeps of <= 5 ms.
  - Check: in still holds with conditioning on, true torque = the weight torque about the grip (12.0 vs 12.0, 8.1 vs 7.0, 6.9 vs 7.8, 8.4 vs 7.7 N m ...).

## Files
- summary.txt: droop vs weight/rot_k, true torque vs rot_max, and k_eff / rot_k per cell, both ways.
- droop-off-vs-on.txt: gen_droop table (base = on).
- table-swing.txt: lag / trail / follow (base = on).
- run-on.txt, run-off.txt: the driver logs.

## Result: inertia conditioning sets the wrist's real strength

The mod's drive is in acceleration mode. UE 5.4 sets Acceleration on every engine constraint drive, so the mod cannot change it. Its stiffness and cap are therefore multiplied by the solver's inertia, which the mod cannot read.

**On (as shipped):**
- The wrist acts 5-10x stiffer than written: k_eff/rot_k 5.3-10.2 in still holds.
- True torque passes rot_max: Hold p50 1.2-2.6x and p90 6-11x; HoldSpike p50 8.6-10.5x, max about 20x.
- Weapons barely droop: 1-11 deg on med, 8-41 deg on min, where weight/rot_k gives 18-120.

**Off:**
- The drive keeps under its cap: Hold p90 0.7-1.2x, and no HoldSpike ticks at all.
- But it is only 0.05-0.67x as stiff as written, and every weapon hangs 61-87 deg.
- Trail in swings is +444-473% (1H axe 89 deg, 2H mace one hand 121 deg).

**So:**
- The solver's cross-axis inertia is about 5-10x the mod's I (GetInertiaTensor rod model) with conditioning, and about 0.05-0.7x without it.
- Neither matches what the mod scales by. The ratio differs per weapon (maces about 0.05 off and 8-10 on; axes and polearms 0.2-0.7 off and 5-7 on).
