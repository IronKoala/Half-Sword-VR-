# Stamina, round 8 (Dec 18): the rigid-grip rule with the hitch fix, test only (no install)

Build: local test-pghcej-r7 + claude/project-thread-pghcej (58268230, with the "two frames' mean span" fix) + origin/candidate
(c2a28fba, with cg7trt's inertia fix). Merge 211cfa18, main.dll SHA1 D93E928D24F8534E17A2671D6C4D0FBE0015020C (not pushed, not
installed). list-r7 again (24 cases) on copy E, with his ini as the base and no overrides. All 24 passed, and min fps was 72
everywhere.

## 1. Flat weapon paths in VR: stamina left (round 7 section 1 again)

| cell | flat (r4a) | r8 a | r8 b | round 7 a / b | VR his (round 4) |
|---|---|---|---|---|---|
| med mace waggle | 0.1 | **49** | **50** | 16 (hitch) / 83 | 99 / 99 |
| med mace sweep | 73 | 35 | 38 | 53 / 49 | 96 / 89 |
| med arming waggle | 32 | 100 | 100 | 100 / 100 | 0 / 0 |
| med arming sweep | 97 | 100 | 100 | 100 / 100 | 79 / 75 |
| min arming waggle | 83 | 100 | 100 | 100 / 100 | 12 / 21 |
| min arming sweep | 99 | 100 | 100 | 100 / 100 | 71 / 61 |
| giga arming waggle | 0 (left arm) | 100 | 100 | 100 / 100 | 100 / 100 |
| giga arming sweep | 0 (left arm) | 100 | 100 | 100 / 100 | 100 / 99 |

burn_int, a / b: mace 104, 103 (waggle) and 112, 110 (sweep); med arming 37, 34 / 11, 12; min arming 50, 46 / 16, 15; giga 4.4, 4.6 /
1.6, 1.7. **The two runs now agree** (round 7's a/b gap on the mace waggle was the hitch).

Per tick (0.5-4.5 s, raw units; mean / p90 / peak):

| cell | flat jointR ang | rigid a | rigid b | flat hand burn | a | b |
|---|---|---|---|---|---|---|
| med mace waggle | 2684 / 5575 / 11066 | 3649 / 7276 / 15905 | 3599 / 7466 / 16671 | 27 / 57 / 112 | 37 / 75 / 162 | 37 / 76 / 170 |
| med mace sweep | 2749 / 4803 / 16109 | 4110 / 8764 / 27793 | 4047 / 8230 / 27079 | 28 / 50 / 164 | 42 / 90 / 284 | 41 / 85 / 277 |
| med arming waggle | 1678 / 2926 / 4809 | 1365 / 2519 / 6416 | 1310 / 2272 / 5341 | 16 / 30 / 50 | 12 / 26 / 65 | 11 / 24 / 56 |
| med arming sweep | 1214 / 2542 / 8747 | 726 / 1447 / 3234 | 732 / 1506 / 3492 | 10 / 27 / 89 | 5 / 16 / 34 | 5 / 17 / 37 |
| min arming waggle | 1735 / 3019 / 5700 | 1756 / 3753 / 9410 | 1662 / 3796 / 8122 | 17 / 35 / 58 | 17 / 39 / 98 | 16 / 39 / 85 |
| min arming sweep | 1190 / 2589 / 9134 | 759 / 1622 / 3305 | 751 / 1500 / 3496 | 10 / 27 / 93 | 5 / 18 / 36 | 5 / 17 / 37 |
| giga arming waggle | 1596 / 3639 / 9956 | 1209 / 2473 / 5533 | 1212 / 2479 / 5046 | 4 / 16 / 41 | 2 / 11 / 24 | 2 / 10 / 22 |
| giga arming sweep | 1183 / 2595 / 8525 | 719 / 1579 / 7146 | 728 / 1630 / 6699 | 2 / 11 / 38 | 1 / 0 / 30 | 1 / 0 / 28 |

With cg7trt's inertia fix in, the mace now reads 1.35x flat on the waggle and 1.5x on the sweep. Arming waggles read 0.8-1.0x
(min arming now matches flat), and arming sweeps ~0.6x.

**The hold joint's own torque on the mace waggle is back: ang_nm 16.2 / 16.3 N m** (p90 22.5), against round 7's 65-76 and the
expected ~18. Sweep 15.3-15.7. (Arming 12-21, giga 24-31.)

## 2. Scripted VR cases (round 7 section 4 again; stamina left / burn_int / burn_max, runs 1 and 2)

| case | hold | single | flurry |
|---|---|---|---|
| min arming | 100 / 4.5, 4.5 / 0.46 | 100 / 5.3, 5.4 / 3.6, 3.5 | **100** / 41, 42 / 22, 21 |
| med arming | 100 / 0.08 / 0.01 | 100 / 0.38, 0.44 / 3.1, 2.9 | **100** / 40, 40 / 20, 19 |
| med mace | 100 / 0.08 / 0.01 | 100 / 3.8, 3.8 / 13, 15 | **0** / 203, 204 / 93, 98 |
| giga arming | 100 / 0.08 / 0.01 | 100 / 0.19, 0.19 / 1.2 | **100** / 0.30, 0.30 / 0.08 |

The same as round 7. Hold and single are free, arming flurry 100 left (burn ~40), mace flurry empties, giga flurry free (burn_max
now 0.08, against 9-10 in round 7).

## 3. Spikes: the 5 biggest rigid loads per case, with that tick's and the previous tick's frame time

The trace prints frame time to 0.01 s. "Uneven" below means one of the two frames is more than 1.5x the other.

| case | top 5 rigidR ang (frame s / previous frame s) | > 20,000 after an uneven pair |
|---|---|---|
| a mace waggle | 15905 (.01/.01), 13899, 12296, 12165, 11758 (all .01/.01) | 0 of 0 |
| a mace sweep | 27793 (.01/.01), 26460 (.01/.01), 20580 (.01/.01), 18448, 17743 | 0 of 3 |
| a med arming waggle | 6416 (.01/.02), 5686, 5131, 4603, 4381 (.01/.01) | 0 of 0 |
| a med arming sweep | 3234, 3014, 2788, 2753, 2548 (all .01/.01) | 0 of 0 |
| a min arming waggle | 9410, 8622, 7942, 6448, 5737 (all .01/.01) | 0 of 0 |
| a min arming sweep | 3305, 3295, 3238, 3055, 2854 (all .01/.01) | 0 of 0 |
| a giga waggle | 5533, 4866, 4782, 4650, 4460 (all .01/.01) | 0 of 0 |
| a giga sweep | 7146, 5292, 4895, 4158, 3914 (all .01/.01) | 0 of 0 |
| b mace waggle | 16671, 14058, 12726, 11864, 11852 (all .01/.01) | 0 of 0 |
| b mace sweep | 27079 (.01/.01), 25419 (.01/.01), 21789 (.01/.01), 18404, 18339 | 0 of 3 |
| b med arming waggle | 5341, 5013, 4880, 4672, 4468 (all .01/.01) | 0 of 0 |
| b med arming sweep | 3492, 2981, 2970, 2697, 2661 (all .01/.01) | 0 of 0 |
| b min arming waggle | 8122, 7517, 6993, 6640 (.01/.02), 5613 | 0 of 0 |
| b min arming sweep | 3496, 3351, 3100, 3048, 2809 (all .01/.01) | 0 of 0 |
| b giga waggle | 6109, 5046, 5012, 4819, 4575 (all .01/.01) | 0 of 0 |
| b giga sweep | 6699 (.01/.02), 5208, 4827 (.02/.01), 4135, 4018 | 0 of 0 |

The scripted fix cases don't run the trace, so they have no rigidR lines.

- **No spike over 20,000 follows an uneven frame pair.** The only ones over 20,000 are mace-sweep reversals at a steady frame time
  (20,580-27,793, peak about 3x p90, as in round 7's r7b without the hitch). Ticks after a 20 ms frame read normal loads (5,341-
  6,699).
- Caveat: round 7's 30 ms hitch (the graphics-settings dump) didn't land inside a traced stretch this time. So the fix was only
  exercised by 20 ms frames here, not a 30 ms one. Round 7's worst was 253,003 after a 30 ms frame, against 15,905-16,671 now on the
  same path.

## 4. Flat: how much of the cost is the empty left hand? (r4a flat logs, no new games)

Means over the traced stretch. In every cell Stamina Burn comes out at 0.66-0.68 of (Swing R + Swing L), so the left share of the
swing burn is L / (R + L).

| cell | Stamina Burn | Swing R | Swing L | left share | jointL lin / ang (raw) | jointR lin / ang (raw) |
|---|---|---|---|---|---|---|
| med arming waggle | 29.8 | 26.6 | 18.3 | **41%** | 95 / 2230 | 108 / 1600 |
| med arming sweep | 12.8 | 11.1 | 8.2 | **42%** | 79 / 2120 | 68 / 1160 |
| min arming waggle | 19.6 | 23.0 | 6.4 | **22%** | 58 / 948 | 135 / 1630 |
| min arming sweep | 9.0 | 10.5 | 2.9 | **22%** | 44 / 943 | 60 / 1130 |
| med mace waggle | 59.8 | 77.5 | 12.9 | 14% | 74 / 1690 | 80 / 2610 |
| med mace sweep | 20.8 | 23.3 | 8.0 | 26% | 80 / 2130 | 125 / 2630 |
| giga arming waggle | 77.1 | 14.5 | 102 | 88% | 1060 / 26300 | 136 / 1580 |
| giga arming sweep | 37.5 | 3.4 | 53.1 | 94% | 1020 / 26400 | 91 / 1150 |

- **Medium Willie's empty left hand is ~40% of flat's arming cost, minimum Willie's ~22%. Mace is 14-26%, giga ~90%.** On the
  medium body the empty left joint carries more torque than the sword hand (2,100-2,200 raw against 1,160-1,600), and its burn is
  cut by 100x for being empty, as round 6 found. The left hand's burn rate is higher on medium (21) than minimum (7). Both
  bodies get the same muscle factor (Muscle Rate 0 and -1 both map to 1.0), so the gap is the joint load itself (medium 2,230
  against minimum 948).
- In VR the mod drives the left arm, so the empty left hand isn't charged. It reads "NOT READ" in the Stamina: lines. So VR arming
  should be expected to come out cheaper than flat by about that share. Flat med arming waggle without its left hand would burn
  ~0.66 × 26.6 ≈ 17.6, against 29.8 with it. VR's rigid rule gives 15 Swing R here.

## Summary

- The hitch fix works on what this run produced. The two runs now agree (mace waggle 49 / 50 left). No large load follows an
  uneven frame pair. The 30 ms case wasn't reproduced inside a trace.
- The hold's own torque is back to ~16 N m on the mace (cg7trt's inertia fix).
- With that fix, the rigid rule reads the mace at 1.35-1.5x flat. Mace replays leave 35-50 left (flat 0-73). The mace flurry
  still empties.
- Arming stays free in flurries. Part of why: flat charges the empty left hand for 22-42% of arming's cost, which VR doesn't.
