# Stamina, round 3 (Dec 14): drop the compensations (scale 1, gate 10, give-back), test only

Same combo dll as round 2: **01E136AB** (local test branch 0229fa10 = pghcej aa045622 + cg7trt e0afe04b). Test copy E, his ini as
base (the overrides are on the case lines only), 72 fps cap, 2 runs each. No install (and per the 10:16Z queue note, nothing
installs from this queue any more).

- **r3a**: arm cap off, pose_stamina_scale=1, pose_stamina_gate=10.
- **r3b**: as r3a plus pose_stamina_cap_power=0 (no give-back).
- **r3c**: arm cap on, scale 1, gate 10.

All 24 cases passed, nothing crashed. r3c's r1 med arming (min 60 fps) and r1 med mace (one 13 fps dip, mean 69) were SLOW.
Runs 04:06-04:25 local. Raw results: HSVR-Private\stamina-cost-dec14\r3a, r3b, r3c.

## Stamina left after the 4 s flurry (r1 / r2)

| case | flat | combo cap on (r2) | combo cap off (r2) | r3a cap off, scale 1, gate 10 | r3b + no give-back | r3c cap on, scale 1, gate 10 |
|---|---|---|---|---|---|---|
| min arming | ~98 | 64 / 54 | 68 / 56 | **100 / 100** | **100 / 100** | **100 / 100** |
| med arming | 83 | 42 / 47 | 13 / 2 | 100 / 100 | 100 / 100 | 100 / 100 |
| giga arming | 100 | 99 / 97 | 97 / 100 | **100 / 100** | **100 / 100** | **100 / 100** |
| med mace | 0-15 | 80 / 82 | 0 / 0 | 100 / 100 | 100 / 100 | 100 / 100 |

Dropping the compensations swings everything to free: no weapon loses any stamina in a 4 s flurry in any of the three setups.
Min and giga arming now match flat. Med arming (target 83) and above all the mace (target 0-15) are far too cheap.

Flurry burn_int (the mod's hand burn over the 4 s; r1 / r2):

| case | combo cap off (r2) | r3a | r3b | r3c |
|---|---|---|---|---|
| min arming | 90 / 101 | 5.7 / 14.6 | 8.3 / 5.0 | 7.6 / 7.5 |
| med arming | 138 / 147 | 14.6 / 13.0 | 6.4 / 10.4 | 8.9 / 14.0 |
| giga arming | 63 / 58 | 8.9 / 4.7 | 8.2 / 7.1 | 3.3 / 7.7 |
| med mace | 194 / 214 | 23.0 / 30.6 | 18.9 / 13.3 | 1.9 / 4.3 |

The burn is about a tenth of round 2's with the cap off (scale 3 → 1 is a third; the rest is the gate of 10). Even the mace's
23-31 doesn't move the bar: the game's own recovery covers it. With the cap on (r3c) the mace burns least of all (2-4).

## Hold and single cut (must stay near free)

| | hold burn_int | single-cut burn_int | bar after |
|---|---|---|---|
| r3a / r3b / r3c, arming med & giga, mace | 0.08 | 0.09 | 100 |
| r3a / r3b / r3c, min arming | 4.5 | 5.0 | 100 |
| combo round 2 (for reference) | 0.6-7.7 | 1.4-11.6 | 100 |

Both stay free, cheaper than round 2. (Min arming's small hold cost is its Muscle Rate -1 body.)

## Force vs torque in the burn

Share of the "Stamina:" lines' "joint F + T", summed over the whole case (r1 / r2):

| case | combo cap on (r2) | combo cap off (r2) | r3a | r3b | r3c |
|---|---|---|---|---|---|
| min arming | 11 / 11 % force | 15 / 17 | 12 / 13 | 13 / 15 | 16 / 10 |
| med arming | 12 / 12 | 14 / 12 | 14 / 17 | 14 / 13 | 19 / 12 |
| giga arming | 33 / 7 | 16 / 9 | 15 / 22 | 21 / 22 | 21 / 16 |
| med mace | 7 / 11 | 4 / 6 | 5 / 6 | 5 / 8 | 6 / 8 |

Torque is 80-95% of the burn on every weapon in every setup, and 92-96% on the mace. So the force-vs-torque balance is about the
same on all weapons. It isn't what separates the mace from the arming swords.

Arm cap (r3c): bounded on 11-12 of ~40 Stamina lines for the mace, 0-2 for the arming swords. Mace N m max 19, turn cap ~15.8.
With the cap off (r3a/b) nothing is bounded; mace N m max 22-24.

Example, r3a mace (cap off): `bar 100.0, burn 22.21 = joint 174 + 1101 (read; 375 N, 23.8 N m) x 0.01 ... twist 1.00 (gate 10) x
1.0 ... swing cap 1.74 (slowed to 0.76: x1.74); game's swing burn 29.54 a second, Stamina Burn 19.52` (bar stays 100).

## All flurry numbers

burn_int / burn_max / stamina / tip speed (cm/s); HoldSpike lines.

| case | r3a | r3b | r3c |
|---|---|---|---|
| r1 min arming | 5.7 / 27 / 100 / 2656; 1 | 8.3 / 21 / 100 / 2565; 1 | 7.6 / 25 / 100 / 2780; 2 |
| r2 min arming | 14.6 / 31 / 100 / 2571; 7 | 5.0 / 14 / 100 / 2552; 3 | 7.5 / 27 / 100 / 2520; 5 |
| r1 med arming | 14.6 / 42 / 100 / 2399; 5 | 6.4 / 24 / 100 / 2688; 7 | 8.9 / 31 / 100 / 2547; 2 |
| r2 med arming | 13.0 / 40 / 100 / 2631; 7 | 10.4 / 24 / 100 / 2577; 6 | 14.0 / 33 / 99.8 / 2739; 7 |
| r1 giga arming | 8.9 / 24 / 100 / 2667; 13 | 8.2 / 20 / 100 / 2629; 16 | 3.3 / 19 / 100 / 2549; 7 |
| r2 giga arming | 4.7 / 20 / 100 / 2518; 12 | 7.1 / 23 / 100 / 2650; 6 | 7.7 / 20 / 100 / 2572; 9 |
| r1 med mace | 23.0 / 24 / 100 / 3306; 22 | 18.9 / 14 / 100 / 3320; 13 | 1.9 / 12 / 100 / 2962; 24 |
| r2 med mace | 30.6 / 26 / 100 / 2694; 26 | 13.3 / 14 / 100 / 2934; 11 | 4.3 / 13 / 100 / 3920; 38 |

Still hold reads the weapon's weight in all three (15.3 N arming, 16.5 N mace).

## What this says

- With the compensations gone (scale 1, gate 10), the combo makes every flurry free, so it misses the flat game's med arming (83) and
  mace (0-15) targets.
- Give-back off (r3b) changes little. A 4 s flurry never goes deep enough for the give-back to matter.
- The cap (r3c) only cuts the mace further.
- Torque is 80-95% of the burn on all weapons, so a force/torque reweight alone won't separate mace from sword. The flat game's
  mace costs far more per swing than its sword. In these numbers the difference has to come from how much torque the mace's
  swing carries (mace mean N m 6-7 against 2-4 on swords, already about 2-3x), times a gain. Scale 1 with gate 10 just isn't
  enough gain. A middle point to try: cap off, gate 10 kept, scale ~2-3, and see whether the mace empties while min/giga arming stay
  near full.
