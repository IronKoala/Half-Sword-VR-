# Refit (Dec 14): make the min Willie's hold match flat; B (joint fix + solver inertia) is the base

## Setup
- Dlls:
  - r1: edd19d4e (3f03bf53);
  - r2 and r3: 4e1a98b7 (388479e6, per-kind turn allowed up to x4).
- His live ini 90F8E106 plus notes, applied with tools/ini/apply_kind_notes.py --at min=0.14,giga=0.77. That holds the medium and giga values; only the min end moves.
- Diffs against his ini are in ini-r1.diff, ini-r2.diff and ini-r3.diff. Each round's notes are in notes-rN.txt, and each round builds on the one before it.
- Quick check each round on WL1, 1 run each: min droop x4, min axe1h and mace1h swings, min 2H axe and maul grabs.

## Rounds
| round | change | droop mace1h / mace2h_1h / axe2h_1h / pollaxe (deg) | tip axe1h / mace1h (m/s) | 2H axe grab | maul grab |
|---|---|---|---|---|---|
| B (base) | none | 62.0 / 54.3 / 64.8 / 80.1 | 10.7 / 9.4 | fail 20 cm | fail |
| r1 | turn stiffness x2.5-3.5 | 46.7 / 41.8 / 53.2 / 67.4 | 9.9 / 11.4 | fail 16 cm | pass |
| r2 | + min turn x1.3-2.7 (above 1) | 32.5 / 26.5 / 45.3 / 56.9 | 11.3 / 11.1 | fail 17 cm | pass |
| r3 | + pull stiffness x2, more turn on axe2h / polearm | 33.2 / 26.7 / 46.3 / 58.0 | 12.5 / 12.6 | fail 10.5 cm | pass |

**Targets:**
- mace1h droop at most 36 (met). The other droops scale with it: mace2h_1h 31.5 (met), axe2h_1h 37.6 (46), pollaxe 46.5 (58).
- Tips: axe1h at least 15 (12.5), mace1h at least 13 (12.6).
- Both 2H grabs pass.

**Findings:**
- r1: stiffness alone stalled at the turn cap.
- r2: lifting the min turn above 1 reached the mace targets.
- The hand itself hung 11-24 cm below the controller, against 4-10 cm on the installed build. r3's pull x2 halved that hang (5.5-11.5 cm). Swings got faster, and the 2H axe now misses the second hand by 0.5 cm.
- axe2h and pollaxe droop barely moved between r2 and r3 (+30-40% turn): with these held one-handed, something other than the turn cap holds them.

The full 35x3 ladder and droop have not been run yet.
