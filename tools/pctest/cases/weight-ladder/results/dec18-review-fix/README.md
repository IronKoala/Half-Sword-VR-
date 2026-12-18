# Dec 18 review-fix check: 57c0fe58 (dll 6eb2a3f2), solver inertia read checked against GetInertiaTensor

## Setup
- Both dlls run on ini-r3 (dec14-refit). New = WL1, old dll 4e1a98b7 = WL2, one game at a time.
- New: droop x2, min_mace1h_1h, med_axe1h_1h, min_axe2h_2h (online), med_pollaxe_2h (online), and the 10 armour cases. The armour cases were run 2-3 times; see "Runner note" below.
- Old: the armour cases only (coordinator, 15:50Z). The new dll's droop and swing cells are compared against dec18-ladder-r3 B (same old dll + ini-r3).

## Results
- **Droop** (droop-new-vs-dec18B.txt): every cell within 0-2% of dec18 B, except med pollaxe -5% (57.1 -> 54.5; the pollaxe's inertia differs run to run, see below).
- **Swing cells** (table-new-vs-dec18B.txt): min mace1h and med axe1h within 1-3%. med_pollaxe_2h: trail -14%, follow -16% (n 1, and online aim vs old aim in B).
- **Armour** (armour-new-vs-old.txt): no case fails only on the new dll.
  - own_off_on, strip_down, shirt_off_on and armet_one_hold fail on both dlls. In the first three the piece is still in the hand 3 s after "put back on", though it ends up worn; armet_one_hold has worn 5, needs >= 11.
  - disarm_standing and disarm_yield are flaky on both: new pass/pass and FAIL/pass, old FAIL and pass.
- **"solver inertia read rejected"**: 0 lines in every log.
- **"turns with the solver's inertia"** (inertia-per-case.txt), principal kg cm^2:
  - the room's start sword: 2595/197/2595;
  - mace1h: 1018/1533/1533;
  - axe1h: 792/1175/1175;
  - axe2h: 1570/4330/4330;
  - maul: 1395/1395/981;
  - pollaxe: 13107 with 17107, 27941 or 30237, varying by spawn;
  - disarmed foe sword: 893/50/893;
  - helmet: 3/3/3.

## Runner note
- run-quiet-ladder.ps1 only counts case names containing "__", so the plain armour names were rerun until stopped. list-reviewfix2.txt uses armor__ names.
- The first new run was stopped at 14:44Z on the coordinator's word (copy F's gate) and is kept in stopped-1444/.
