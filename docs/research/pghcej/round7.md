# Stamina, round 7 (Dec 18): the rigid-grip rule (pose_stamina_rigid), test only (no install)

Matthew's choice (Dec 18): charge a held weapon what flat's rigid grip would carry for the controller's motion.
Test build: local branch test-pghcej-r7 = origin/candidate (37fe9c1c) + claude/project-thread-pghcej (1203daed), merge
de1e0650, main.dll SHA1 84E4691DB696EB419BB702A8B492BAA7D05B0F4A (not pushed, not installed). His ini as the base for every case,
with no overrides (the rigid rule ignores his x3 and gate 0). One test game at a time, on copy E. All 24 list-r7 cases and both
noise cases passed. One case was flagged SLOW (min fps 63). Every Stamina: line reads "(flat arm, rigid grip load)" and every
replay trace carries "rigidR lin=... ang=...". Each replay weapon sat within about 2 cm of the grip (e.g. -1.0, -1.7, 1.0 cm).

## 1. Flat weapon paths played in VR: stamina left after the 4 s pattern

| cell | flat (r4a) | VR rigid r7a | VR rigid r7b | VR his (round 4, r1his / r2his) |
|---|---|---|---|---|
| med mace waggle | **0.1** | 16 (one hitch spike, see 3) | 83 | 99 / 99 |
| med mace sweep | 73 | 53 | 49 | 96 / 89 |
| med arming waggle | 32 | 100 | 100 | 0 / 0 |
| med arming sweep | 97 | 100 | 100 | 79 / 75 |
| min arming waggle | 83 | 100 | 100 | 12 / 21 |
| min arming sweep | 99 | 100 | 100 | 71 / 61 |
| giga arming waggle | 0 (its left arm, round 6) | 100 | 100 | 100 / 100 |
| giga arming sweep | 0 (its left arm, round 6) | 100 | 100 | 100 / 99 |

burn_int (the case's summed burn): flat mace 242 / 85, arming med 121 / 52, min 79 / 37. r7a / r7b mace 124, 78 / 97, 100;
med arming 29, 34 / 9, 11; min arming 38, 48 / 12, 14; giga 3.7, 4.8 / 1.7, 1.7.

The order now follows the weapon: mace costs the most and arming much less, where his x3 setting made arming the dearest.
Arming moves from 0-21 left (his) to 100 left, against flat's 32-99. Mace sweep costs a bit more than flat (49-53 against 73).
Mace waggle lands between flat and his setting.

## 2. The rigid load against flat's own hand joint, per tick (0.5-4.5 s; raw game units, the same units both sides' burn reads)

| cell | flat jointR ang mean / p90 / peak | rigid r7a | rigid r7b | flat hand burn mean / p90 / peak | r7a | r7b |
|---|---|---|---|---|---|---|
| med mace waggle | 2684 / 5575 / 11066 | 4375 / 5686 / **253003** | 2834 / 5574 / 12055 | 27 / 57 / 112 | 44 / 58 / **2586** | 29 / 57 / 123 |
| med mace sweep | 2749 / 4803 / 16109 | 3501 / 7436 / 32004 | 3632 / 7728 / 30351 | 28 / 50 / 164 | 36 / 76 / 327 | 37 / 80 / 310 |
| med arming waggle | 1678 / 2926 / 4809 | 1185 / 2188 / 4529 | 1327 / 2417 / 5512 | 16 / 30 / 50 | 10 / 23 / 47 | 11 / 26 / 57 |
| med arming sweep | 1214 / 2542 / 8747 | 644 / 1233 / 3159 | 706 / 1498 / 3774 | 10 / 27 / 89 | 4 / 14 / 34 | 5 / 17 / 40 |
| min arming waggle | 1735 / 3019 / 5700 | 1416 / 2559 / 5807 | 1671 / 2977 / 18370 | 17 / 35 / 58 | 13 / 27 / 61 | 16 / 31 / 200 |
| min arming sweep | 1190 / 2589 / 9134 | 691 / 1443 / 2742 | 735 / 1527 / 4669 | 10 / 27 / 93 | 4 / 16 / 28 | 5 / 17 / 51 |
| giga arming waggle | 1596 / 3639 / 9956 | 1093 / 2323 / 5429 | 1252 / 2489 / 5888 | 4 / 16 / 41 | 1 / 10 / 23 | 2 / 11 / 25 |
| giga arming sweep | 1183 / 2595 / 8525 | 665 / 1557 / 4405 | 730 / 1588 / 6623 | 2 / 11 / 38 | 1 / 0 / 18 | 1 / 0 / 27 |

- **Waggles: the rigid load tracks flat's closely** (mean 0.7-1.0x, p90 0.75-1.0x on arming, ~1.0x on the mace). The hand burn
  matches too (arming 10-16 against 16-17, mace 29-44 against 27).
- **Sweeps: about half of flat** on arming (mean 0.55-0.6x, p90 0.5-0.6x, peaks 0.3-0.5x), so arming sweeps come out cheaper than
  flat's. Mace sweep runs above flat (1.3x mean, 1.5x p90, 2x peak).
- The weapon's own motion in VR is gentler than flat's on these paths (VR turn rate 0.7-0.97x, angular acceleration 0.3-0.8x,
  round 5 too). The rigid load is computed from the VR controller target's motion, so part of the arming gap is motion, not rule.
- Full compare_replay output (lin, ang, capped, rig_lin, rig_ang, turn, alpha, hand burn, Swing R, Stamina Burn, aim, ang_nm,
  ia_nm, per log) is kept privately in HSVR-Private\stamina-cost-dec14\r7\r7cmp.md.

Side note: the VR hold joint itself (holdR) reads higher on this candidate-based build than on round 5's build (e.g. mace waggle
ang_nm 65-76 against 18). The rigid rule doesn't read it, but whoever owns the hold should know.

## 3. One problem: a long frame makes a huge one-tick charge

r7a mace waggle at 28.0 s: a 30 ms frame (the game's graphics-settings dump), then a normal 13 ms frame. The rigid load jumped to
253,003 then 105,649 for two ticks (normal p90 ~5,600). The hand burn read 2586 and 1080, and **the bar fell 92.8 -> 49 in two
ticks**. That one event is the whole gap between r7a (16 left) and r7b (83 left) on the same path. No other spike above 12,000
follows a long frame: the remaining peaks (12-32k) are mace sweep reversals and one min arming tick (18,370). A frame-time hitch
in play (a load, a GC pause, the headset dropping a frame) would cost the same.

Suggested fix for the coordinator: compute acceleration from velocities over the same span (or average over the last 2-3 frames),
and clamp the per-tick load to a sane ceiling (e.g. a few times the p90 of a hard swing, ~30,000 raw), or skip the first tick
after a frame longer than ~1.5x the average.

## 4. The scripted VR cases: hold, single swing, flurry (2 runs; stamina left / burn_int / burn_max)

| case | hold | single | flurry | installed today (round 1, his ini): flurry left |
|---|---|---|---|---|
| min arming | 100 / 4.5, 4.2 / 0.5 | 100 / 5.4, 5.3 / 3.5 | **100** / 43, 42 / 24, 77 | 18, 23 |
| med arming | 100 / 0.08 / 0.01 | 100 / 0.5, 0.4 / 3.1, 3.2 | **100** / 40, 43 / 22, 45 | 0, 0 |
| med mace | 100 / 0.08 / 0.01 | 100 / 4.0, 4.3 / 13, 14 | **0** / 204, 208 / 111, 105 | 17, 41 |
| giga arming | 100 / 0.08 / 0.01 | 100 / 0.2 / 1.2 | **100** / 0.7, 0.5 / 10, 9 | 83, 81 |

- **Hold and single stay free**: 100 left. Hold burn is ~0.1 (min arming 4.5: its weaker arm), single 0.2-5.4.
- **Flurry: arming doesn't drain the bar** (100 left, burn_int ~40). Its regen covers it. **The mace empties the bar** (burn_int
  ~205). **Giga's flurry is free** (burn 0.5-0.7): giga's Muscle Rate factor (x0.4) plus the gate of 10 drop almost every tick.
- Compared to today's install: arming flurries go from empty to free, mace from 17-41 left to 0, giga from ~82 to 100.

## 5. His real controller motion: does noise make holding cost?

Track: his Dec 13 19:04 playtest capture, arming sword in the right hand, the 8 s before the mark. He holds near-still for ~6 s
(small wobbles: weapon turn 13-90 deg/s), then makes one swing at ~7 s (to ~570 deg/s). It was played through the VR rig on a
medium character with the same arming sword, once with pose_stamina_rigid = 1 and once with = 0 (his x3 / gate 0 setting).

| stretch | ticks | rigid = 1: rigid load / hand burn / Stamina Burn | rigid = 0: hand burn / Stamina Burn |
|---|---|---|---|
| still (weapon turn < 60 deg/s) | 334 | 82 / **0.00** (0% of ticks charged) / 0.01 | 5.1 (100% of ticks) / 0.42 |
| small moves (60-300 deg/s) | ~217 | 113 / **0.06** / 0.02 | 16.2 / 1.43 |
| the swing (>= 300 deg/s) | ~24 | 1907 / 17.2 (17% of ticks) / 4.5 | 24.0 / 4.1 |

**With the rigid rule, his real hand noise costs nothing.** The rigid load while holding (~80-110 raw) stays far under the gate
of 10 after scaling. The swing still costs about what the old setting charged for it (Stamina Burn 4.5 against 4.1). With the
old setting, every still tick costs (hand burn ~5) and small moves ~16. A hold-joint spike at 6.5 s (raw 6,700) costs 62 there,
and the rigid rule ignores it. Over the 8 s: burn_int 1.6 (rigid) against 7.6 (old). Neither run moved the bar off 100.

## Summary

- The rigid rule charges by weapon. Mace costs most (empties in a flurry), arming costs little (flurry free, at ~40 burn), giga
  ~nothing. Holding and single swings are free, including with his real hand noise.
- Per tick it tracks flat's hand-joint load on waggles. On arming sweeps it is about half of flat's.
- **Fix before install:** one long frame can cost ~44 stamina in two ticks (section 3).
- Open for Matthew: arming flurries are now free and mace flurries empty the bar. Flat lands in between: arming 32-83 left on the
  waggle path, mace 0. Giga's flurries are free.
