# fyu1tc round 25: who gives the posed body its fake speed (no install)

Built commit **295c32ff**, main.dll SHA1 0D93E1BF6FEE08A05E7383528E437BC556BD0BEE (test only).
- Installed stays 0B4119A8, as expected.
- Cases: r25_flat_body_trace, r25_vr_body_trace and r25_vrcut_body_trace. All passed at 71.3-71.8 fps. Half Sword was not running.

## Answer

**In VR, something puts his capsule 10 cm lower every tick, and something else puts it back up before the next trace. In flat this never happens.**

- Every tick, in both modes, his capsule is placed by `K2_SetWorldLocation on CollisionCylinder`, always with **bTeleport=0** and bSweep=0.
- **Flat:** the location asked for is exactly where the capsule then is: 0.00 cm difference on all 109 ticks.
- **VR:** the location asked for is always **10.00 cm lower** than where the trace then finds the capsule. Standing it asks for z 68.75; the capsule then sits at 78.75. This holds on all 109 ticks, and all 108 in the cut case.
  - The capsule never stays down: the trace reads 78.75 every tick, with capsule velocity 0.
  - The call that lifts it back is not one of the traced engine calls. It is done some other way, for example directly in code, so I cannot name it from this log.
- The mesh follows the raised capsule (z 11.25 = capsule - 67.5), not the lowered one.

**The mesh does not pitch or roll in VR:** pitch 0.00 and roll 0.00 on every tick. Flat has a steady 0.1 pitch and 1.6 roll.
- Only yaw changes in r25_vr_body_trace: about 2 degrees a tick, 25 to 70 degrees over 22 ticks. That is the test's turning.
- In the cut case the yaw is fixed (157.17).

**Does it fit the fake speed?** The capsule move is a non-teleport move of 10 cm down each tick, about 700 cm/s at 72 fps, and then a jump back up. A posed body placed by a non-teleport move is given that move as its speed. So this is a strong candidate:
- It explains why the fake speed points down.
- It explains why the speed is re-made every tick (round 24's one-time zeroing did nothing).
- The forearm's ~640 cm/s, mostly downward, is close to 700.
- The pelvis's ~100 and the foot's ~75 are much smaller. So either only part of the move reaches those bodies, or something else adds to it.
- Not proven: the next step would be to stop the 10 cm drop, or make that move a teleport, and see whether the reported speeds fall to flat's 2-4.

**Moving for real?** No. The pelvis and foot positions do not change (moved 0-3 cm/s). The forearm moves 10-130 cm/s for real but reports 470-650.

## First 22 ticks per case

"set z" is the height the capsule was placed at that tick; "cap z" is where the trace then finds it. Speeds are reported / real move in cm/s.

### r25_flat_body_trace

| dt s | capsule (x y z) | set z (teleport) | mesh z | mesh rot (pitch yaw roll) | pelvis sim, reported / moved | forearm reported / moved | hand reported / moved | foot reported / moved |
|---|---|---|---|---|---|---|---|---|
| 0.0000 | 1011.61 704.07 80.44 | 80.44 (tp 0) | -10.18 | 0.08 17.31 1.55 | s1, 2 / -1 | 4 / -1 | 4 / -1 | 4 / -1 |
| 0.0050 | 1011.61 704.07 80.43 | 80.43 (tp 0) | -10.18 | 0.09 17.31 1.55 | s1, 2 / 5 | 4 / 5 | 4 / 5 | 3 / 9 |
| 0.0132 | 1011.61 704.07 80.43 | 80.43 (tp 0) | -10.19 | 0.09 17.31 1.55 | s1, 2 / 3 | 2 / 3 | 3 / 2 | 3 / 4 |
| 0.0140 | 1011.61 704.07 80.43 | 80.43 (tp 0) | -10.19 | 0.09 17.31 1.55 | s1, 2 / 2 | 4 / 2 | 5 / 2 | 2 / 3 |
| 0.0147 | 1011.61 704.07 80.43 | 80.43 (tp 0) | -10.19 | 0.10 17.31 1.55 | s1, 2 / 1 | 4 / 2 | 5 / 2 | 2 / 2 |
| 0.0129 | 1011.61 704.07 80.42 | 80.42 (tp 0) | -10.19 | 0.10 17.31 1.56 | s1, 2 / 2 | 4 / 2 | 4 / 2 | 3 / 3 |
| 0.0140 | 1011.61 704.07 80.42 | 80.42 (tp 0) | -10.19 | 0.10 17.32 1.56 | s1, 2 / 2 | 4 / 2 | 4 / 2 | 3 / 3 |
| 0.0138 | 1011.61 704.07 80.42 | 80.42 (tp 0) | -10.20 | 0.10 17.32 1.56 | s1, 2 / 2 | 4 / 2 | 4 / 2 | 4 / 3 |
| 0.0139 | 1011.61 704.07 80.42 | 80.42 (tp 0) | -10.21 | 0.11 17.32 1.56 | s1, 2 / 2 | 4 / 2 | 5 / 2 | 3 / 3 |
| 0.0138 | 1011.61 704.07 80.42 | 80.42 (tp 0) | -10.21 | 0.11 17.32 1.56 | s1, 2 / 2 | 4 / 2 | 5 / 2 | 4 / 3 |
| 0.0141 | 1011.61 704.07 80.42 | 80.42 (tp 0) | -10.22 | 0.11 17.32 1.56 | s1, 2 / 2 | 4 / 2 | 5 / 2 | 4 / 3 |
| 0.0142 | 1011.61 704.07 80.41 | 80.41 (tp 0) | -10.22 | 0.11 17.32 1.56 | s1, 2 / 2 | 4 / 2 | 5 / 2 | 4 / 4 |
| 0.0138 | 1011.61 704.07 80.41 | 80.41 (tp 0) | -10.23 | 0.12 17.32 1.56 | s1, 2 / 2 | 4 / 2 | 5 / 2 | 4 / 4 |
| 0.0135 | 1011.61 704.07 80.41 | 80.41 (tp 0) | -10.23 | 0.12 17.32 1.57 | s1, 2 / 2 | 4 / 2 | 5 / 2 | 5 / 4 |
| 0.0139 | 1011.61 704.07 80.41 | 80.41 (tp 0) | -10.24 | 0.12 17.32 1.57 | s1, 2 / 2 | 4 / 2 | 5 / 2 | 4 / 4 |
| 0.0141 | 1011.61 704.07 80.41 | 80.41 (tp 0) | -10.24 | 0.13 17.33 1.57 | s1, 2 / 2 | 4 / 2 | 5 / 2 | 5 / 4 |
| 0.0136 | 1011.61 704.07 80.41 | 80.41 (tp 0) | -10.25 | 0.13 17.33 1.57 | s1, 2 / 2 | 4 / 2 | 5 / 2 | 4 / 4 |
| 0.0139 | 1011.61 704.07 80.40 | 80.40 (tp 0) | -10.26 | 0.13 17.33 1.57 | s1, 2 / 2 | 4 / 2 | 5 / 2 | 5 / 4 |
| 0.0142 | 1011.61 704.07 80.40 | 80.40 (tp 0) | -10.26 | 0.13 17.33 1.57 | s1, 2 / 2 | 4 / 2 | 5 / 2 | 4 / 4 |
| 0.0136 | 1011.61 704.07 80.40 | 80.40 (tp 0) | -10.27 | 0.14 17.33 1.57 | s1, 2 / 2 | 4 / 3 | 5 / 2 | 5 / 4 |
| 0.0140 | 1011.61 704.07 80.40 | 80.40 (tp 0) | -10.27 | 0.14 17.33 1.57 | s1, 2 / 2 | 4 / 3 | 4 / 2 | 3 / 3 |
| 0.0141 | 1011.61 704.07 80.40 | 80.40 (tp 0) | -10.27 | 0.14 17.33 1.57 | s1, 2 / 2 | 4 / 3 | 4 / 2 | 4 / 4 |

### r25_vr_body_trace

| dt s | capsule (x y z) | set z (teleport) | mesh z | mesh rot (pitch yaw roll) | pelvis sim, reported / moved | forearm reported / moved | hand reported / moved | foot reported / moved |
|---|---|---|---|---|---|---|---|---|
| 0.0000 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 25.44 0.00 | s0, 97 / -1 | 642 / -1 | 620 / -1 | 79 / -1 |
| 0.0058 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 29.35 0.00 | s0, 96 / 13 | 642 / 533 | 629 / 164 | 79 / 88 |
| 0.0138 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 30.23 0.00 | s0, 163 / 1 | 591 / 50 | 574 / 98 | 143 / 9 |
| 0.0144 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 32.30 0.00 | s0, 116 / 3 | 612 / 114 | 573 / 81 | 98 / 19 |
| 0.0134 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 34.46 0.00 | s0, 102 / 3 | 631 / 128 | 591 / 93 | 84 / 21 |
| 0.0140 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 36.48 0.00 | s0, 101 / 3 | 638 / 115 | 613 / 98 | 82 / 19 |
| 0.0140 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 38.57 0.00 | s0, 105 / 3 | 642 / 119 | 599 / 104 | 86 / 20 |
| 0.0137 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 40.66 0.00 | s0, 107 / 3 | 644 / 122 | 594 / 113 | 87 / 20 |
| 0.0140 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 42.72 0.00 | s0, 105 / 3 | 646 / 117 | 607 / 116 | 85 / 19 |
| 0.0138 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 44.81 0.00 | s0, 108 / 3 | 647 / 122 | 596 / 124 | 88 / 20 |
| 0.0143 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 46.89 0.00 | s0, 109 / 3 | 648 / 116 | 592 / 124 | 88 / 19 |
| 0.0140 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 49.00 0.00 | s0, 106 / 3 | 648 / 121 | 605 / 132 | 85 / 20 |
| 0.0138 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 51.14 0.00 | s0, 109 / 3 | 648 / 124 | 596 / 138 | 87 / 20 |
| 0.0139 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 53.21 0.00 | s0, 109 / 3 | 649 / 119 | 593 / 141 | 88 / 20 |
| 0.0137 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 55.21 0.00 | s0, 108 / 3 | 648 / 118 | 592 / 147 | 87 / 19 |
| 0.0137 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 57.32 0.00 | s0, 108 / 3 | 647 / 124 | 593 / 150 | 86 / 20 |
| 0.0139 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 59.38 0.00 | s0, 107 / 3 | 646 / 119 | 596 / 150 | 86 / 19 |
| 0.0138 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 61.47 0.00 | s0, 107 / 3 | 645 / 121 | 597 / 153 | 85 / 20 |
| 0.0140 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 63.55 0.00 | s0, 105 / 3 | 643 / 120 | 605 / 153 | 84 / 20 |
| 0.0139 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 65.64 0.00 | s0, 105 / 3 | 641 / 121 | 607 / 154 | 83 / 20 |
| 0.0138 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 67.73 0.00 | s0, 104 / 3 | 639 / 122 | 607 / 157 | 83 / 20 |
| 0.0142 | 1009.89 708.00 78.75 | 68.75 (tp 0) | 11.25 | 0.00 69.80 0.00 | s0, 104 / 3 | 638 / 117 | 603 / 154 | 82 / 19 |

### r25_vrcut_body_trace

| dt s | capsule (x y z) | set z (teleport) | mesh z | mesh rot (pitch yaw roll) | pelvis sim, reported / moved | forearm reported / moved | hand reported / moved | foot reported / moved |
|---|---|---|---|---|---|---|---|---|
| 0.0000 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 84 / -1 | 474 / -1 | 573 / -1 | 57 / -1 |
| 0.0136 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 84 / 0 | 473 / 11 | 574 / 34 | 57 / 0 |
| 0.0139 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 83 / 0 | 470 / 14 | 577 / 22 | 57 / 0 |
| 0.0138 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 83 / 0 | 474 / 9 | 580 / 23 | 57 / 0 |
| 0.0139 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 83 / 0 | 497 / 11 | 588 / 23 | 57 / 0 |
| 0.0148 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 82 / 0 | 504 / 13 | 596 / 23 | 56 / 0 |
| 0.0131 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 82 / 0 | 501 / 13 | 605 / 27 | 56 / 0 |
| 0.0136 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 82 / 0 | 500 / 15 | 615 / 28 | 56 / 0 |
| 0.0139 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 82 / 0 | 499 / 14 | 624 / 30 | 56 / 0 |
| 0.0143 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 82 / 0 | 501 / 15 | 623 / 158 | 56 / 0 |
| 0.0138 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 87 / 0 | 500 / 22 | 605 / 142 | 60 / 0 |
| 0.0137 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 77 / 0 | 557 / 30 | 609 / 192 | 53 / 0 |
| 0.0138 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 92 / 0 | 501 / 34 | 617 / 165 | 62 / 0 |
| 0.0142 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 88 / 0 | 534 / 37 | 600 / 210 | 57 / 0 |
| 0.0138 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 98 / 0 | 396 / 40 | 623 / 184 | 73 / 0 |
| 0.0142 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 99 / 0 | 408 / 33 | 624 / 30 | 76 / 0 |
| 0.0133 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 82 / 0 | 514 / 31 | 620 / 283 | 63 / 0 |
| 0.0152 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 98 / 0 | 425 / 21 | 637 / 230 | 74 / 0 |
| 0.0124 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 97 / 0 | 375 / 26 | 642 / 35 | 75 / 0 |
| 0.0142 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 98 / 0 | 341 / 17 | 647 / 19 | 76 / 0 |
| 0.0136 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 100 / 0 | 430 / 29 | 672 / 16 | 77 / 0 |
| 0.0139 | 481.56 958.03 78.75 | 68.75 (tp 0) | 11.25 | 0.00 157.17 0.00 | s0, 101 / 0 | 395 / 19 | 667 / 16 | 78 / 0 |

## Capsule placement lines, first ~10 ticks (verbatim)

r25_flat_body_trace
```
[   24.912] [t53380] Cut call t+-0.899: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1011.61 704.07 80.44) bSweep=0 bTeleport=0 
[   24.917] [t53380] Cut call t+-0.894: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1011.61 704.07 80.43) bSweep=0 bTeleport=0 
[   24.930] [t53380] Cut call t+-0.881: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1011.61 704.07 80.43) bSweep=0 bTeleport=0 
[   24.944] [t53380] Cut call t+-0.867: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1011.61 704.07 80.43) bSweep=0 bTeleport=0 
[   24.959] [t53380] Cut call t+-0.852: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1011.61 704.07 80.43) bSweep=0 bTeleport=0 
[   24.972] [t53380] Cut call t+-0.839: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1011.61 704.07 80.42) bSweep=0 bTeleport=0 
[   24.986] [t53380] Cut call t+-0.825: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1011.61 704.07 80.42) bSweep=0 bTeleport=0 
[   25.000] [t53380] Cut call t+-0.811: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1011.61 704.07 80.42) bSweep=0 bTeleport=0 
[   25.014] [t53380] Cut call t+-0.797: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1011.61 704.07 80.42) bSweep=0 bTeleport=0 
[   25.027] [t53380] Cut call t+-0.783: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1011.61 704.07 80.42) bSweep=0 bTeleport=0 
```

r25_vr_body_trace
```
[   25.314] [t11408] Cut call t+-0.899: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1009.89 708.00 68.75) bSweep=0 bTeleport=0 
[   25.319] [t11408] Cut call t+-0.893: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1009.89 708.00 68.75) bSweep=0 bTeleport=0 
[   25.333] [t11408] Cut call t+-0.879: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1009.89 708.00 68.75) bSweep=0 bTeleport=0 
[   25.348] [t11408] Cut call t+-0.865: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1009.89 708.00 68.75) bSweep=0 bTeleport=0 
[   25.361] [t11408] Cut call t+-0.851: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1009.89 708.00 68.75) bSweep=0 bTeleport=0 
[   25.375] [t11408] Cut call t+-0.838: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1009.89 708.00 68.75) bSweep=0 bTeleport=0 
[   25.389] [t11408] Cut call t+-0.824: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1009.89 708.00 68.75) bSweep=0 bTeleport=0 
[   25.403] [t11408] Cut call t+-0.810: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1009.89 708.00 68.75) bSweep=0 bTeleport=0 
[   25.417] [t11408] Cut call t+-0.796: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1009.89 708.00 68.75) bSweep=0 bTeleport=0 
[   25.431] [t11408] Cut call t+-0.782: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(1009.89 708.00 68.75) bSweep=0 bTeleport=0 
```

r25_vrcut_body_trace
```
[   23.986] [t31384] Cut call t+0.002: HideBoneByName on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 
[   23.986] [t31384] Cut call t+0.002: SetAllBodiesBelowPhysicsDisabled on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 bDisabled=1 bIncludeSelf=1 
[   23.986] [t31384] Cut call t+0.002: SetAllBodiesBelowSimulatePhysics on CharacterMesh0 from ProcessEvent (C++ or the mod) @-1 bNewSimulate=0 bIncludeSelf=1 
[   23.997] [t31384] Cut call t+0.013: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(481.56 958.03 68.75) bSweep=0 bTeleport=0 
[   24.010] [t31384] Cut call t+0.026: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(481.56 958.03 68.75) bSweep=0 bTeleport=0 
[   24.025] [t31384] Cut call t+0.041: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(481.56 958.03 68.75) bSweep=0 bTeleport=0 
[   24.037] [t31384] Cut call t+0.054: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(481.56 958.03 68.75) bSweep=0 bTeleport=0 
[   24.052] [t31384] Cut call t+0.069: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(481.56 958.03 68.75) bSweep=0 bTeleport=0 
[   24.066] [t31384] Cut call t+0.082: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(481.56 958.03 68.75) bSweep=0 bTeleport=0 
[   24.080] [t31384] Cut call t+0.096: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1 NewLocation=(481.56 958.03 68.75) bSweep=0 bTeleport=0 
```

## results
```
r25_vr_body_trace                        shared  pass      pass 1 fail 0   11 s spawn 1010 708 fps 71.8
r25_flat_body_trace                      shared  pass      pass 1 fail 0   11 s spawn 1010 708 fps 71.8
r25_vrcut_body_trace                     shared  pass      pass 1 fail 0   11 s spawn 482 958 fps 71.3
```
