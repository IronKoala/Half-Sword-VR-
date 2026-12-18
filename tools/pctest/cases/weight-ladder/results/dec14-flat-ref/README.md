# Flat reference (Dec 14): the flat game on the ladder's own Willies and weapons

## Setup
- **Dll** b0e6faf8: cg7trt 41e2357f plus two test-only changes, both in flatref-build.diff:
  - the held-input hook from pghcej 8a6e8e2c, so a held attack is no longer re-pressed every tick;
  - an "ArmTrace aim" trace line.
  Neither is on the branch, so the install tip is unchanged.
- His live ini 90F8E106, test copies WL1 and WL2, flat (keyboard/mouse).
- Cases: tools/pctest/cases/flat-ref (gen.py). min / med / giga Willie (MR = Weight = Height -1 / 0.5 / 2) x knife, arming, 1H axe, 1H mace, bastard, 2H axe, maul, pollaxe; 3 counted runs each (SLOW reruns dropped).
- The flat game picks the hands itself: every bastard, 2H axe, maul and pollaxe is held two-handed (R Two Handed Grip).
- Each case:
  - guard: 5 s idle (no input), then 5 s with attack held and the mouse still;
  - swings: 12 side cuts then 12 overheads at the mouse clamp (round 6's rig).

## Measures (flat-vs-vr.txt)
- **flat tip m/s.** "Whoosh: swing" peaks of the right-hand weapon during the cuts, p90 x1.3: the same method as VR's swing-speed-vs-flat.txt.
  - VR base / A / B come from dec14-drive-fix fix-live and dec14-cond-fix A / B, as 1H / 2H cells.
  - Flat cuts come faster than the whoosh re-arms (0.3 s apart, 0.25 s gap), so n is 5-70 peaks per cell.
- **flat raw top tip.** arm_trace_tip_speed, the weapon's fastest end per tick against his capsule, median of runs.
  - min_axe2h reads about 72 m/s in all 3 runs: an end-length artefact; ignore it.
- **guard.** "weapon deg off its animated aim" is the weapon's long axis against where it would point were the right hand on its animated target, same grip. "below" is how far the end the animation holds higher sits under that; negative means above. Medians over every trace tick.
- **Off-hand distance (dropped).** I tried "grip cm from weapon_lSocket", the Grip L Hand Off Hand scene to the socket. It read 26-54 cm, and L Hand In Offhand Attached never read true even with R Two Handed Grip on, so this measure is not the game's attach test. It is kept in the table, but don't use it.

## Results
**Swing speed (whoosh p90 x1.3)**

| cell | flat | VR base | VR A | VR B |
|---|---|---|---|---|
| min knife | 18.9 | 13.7 | 13.0 | 12.7 |
| min arming | 23.9 | 18.1 | 17.9 | 18.1 |
| min axe1h | 18.9 | 16.4 | 12.1 | 10.7 |
| min mace1h | 16.2 | 13.1 | 9.6 | 9.4 |
| med arming | 29.2 | 19.4 | 19.4 | 19.2 |
| med axe1h | 27.7 | 18.7 | 15.7 | 15.1 |
| med mace1h | 20.8 | 17.0 | 15.2 | 15.6 |
| giga arming | 32.5 | 18.9 | 17.6 | 19.2 |
| giga mace1h | 25.1 | 17.4 | 15.2 | 16.1 |

- VR swings follow a recorded hand track, so they cap at its speed, about 19 m/s for a sword at every size. The flat speed grows with size: min 24, med 29, giga 33.
- The 2H cells (flat vs VR 2H base / A / B):

| cell | flat | VR 2H base | VR 2H A | VR 2H B |
|---|---|---|---|---|
| min axe2h | 10.5 | 10.3 | 8.5 | 8.1 |
| med axe2h | 17.3 | 14.8 | 14.2 | 11.8 |
| med maul | 20.0 | 13.1 | 13.3 | 11.6 |
| giga axe2h | 22.2 | 17.9 | 18.2 | 14.6 |

**Guard sag (attack held still: weapon off the animation's aim / below it, deg)**
- It is the same at every size: the flat hold keeps a weapon to the animation however weak Willie is.
  - knife 3.7 / 3; arming 7 / 5; 1H axe 20 / 17; 1H mace 31 / 25;
  - bastard (2H) 11.5 / 8; maul (2H) 21 / 16;
  - 2H axe: min 34 / 29, med 52 / 40, giga 46 / 37; pollaxe 50 / 41.
- Idle: the weapon sits within 1.5-10 deg for 1H, raised end slightly above. 2H weapons are 20-30 deg off (pollaxe 56) with little drop.
- Against VR still-hold droop (dec14-cond-fix, one hand, deg below the controller), B matches flat at med and sags 2-3x more at min:

| cell | VR B | flat |
|---|---|---|
| med mace1h | 19 | 24 |
| med maul (1H in VR) | 20 | 16 (2H) |
| med axe2h (1H in VR) | 44 | 40 (2H) |
| min mace1h | 62 | 26 |
| min maul (1H in VR) | 54 | 17 (2H) |
