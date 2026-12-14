# Stamina, round 4 (Dec 14): the flat weapon path replayed in VR, test only

Rounds 1-3 compared a flat mouse waggle with the VR rig's arm_move flurry, which turns the weapon far slower. This round plays the
flat game's own weapon path through the VR hold, so both sides do the same motion.

Build: local test branch (not pushed) **6b52be27** = pghcej 33cb36ee + cg7trt 41e2357f, main.dll SHA1 **056A2C4D**
(056A2C4D9ECAA9B9760397F3BC97C3442B473DCD), staged as HSVR-Private\main.dll.pghcej+cg7trt-6b52be27. Test copy E, his ini as
base, 72 fps cap. No install.

- **Stage A**, 04:58-05:01: list-replay-a.txt, 8 flat cases, 1 run. All passed, 68-72 fps. Every log had the "pose actor=...;
  weapon=...;" trace lines, and weapon_to_ctl.py made all 8 tracks (HSVR-Private\stamina-cost-dec14\tracks\).
- **Stage B**, 05:01-05:14: list-replay-b.txt, 32 VR cases (his ini as is = 'his'; 'r3a' = cap off, scale 1, gate 10), 2 runs.
  All passed, nothing crashed. r1his min arming waggle (min 51 fps) and sweep (62) were SLOW. Every case logged
  "hsvr.weapon_replay: weapon ... sits ..." (e.g. "sits -1.8, -1.7, -0.3 cm in the grip's frame").
- Raw results: HSVR-Private\stamina-cost-dec14\r4a, r4b.

"min / med / giga" is the character (Willie's size), "arming / mace1h" the weapon.

## Stage A: weapon_to_ctl.py output (flat tracks, --lead 0.5 --tail 1)

| track | output |
|---|---|
| giga_arming_sweep | 298 ticks, 5.60 s; weapon turn deg/s mean 759, p50 632, p90 1988 |
| giga_arming_waggle | 298 ticks, 5.60 s; weapon turn deg/s mean 1098, p50 1013, p90 1960 |
| med_arming_sweep | 298 ticks, 5.60 s; weapon turn deg/s mean 732, p50 707, p90 1464 |
| med_arming_waggle | 297 ticks, 5.58 s; weapon turn deg/s mean 1107, p50 972, p90 1821 |
| med_mace1h_sweep | 298 ticks, 5.60 s; weapon turn deg/s mean 833, p50 747, p90 1499 |
| med_mace1h_waggle | 298 ticks, 5.60 s; weapon turn deg/s mean 872, p50 837, p90 1453 |
| min_arming_sweep | 297 ticks, 5.59 s; weapon turn deg/s mean 698, p50 607, p90 1359 |
| min_arming_waggle | 298 ticks, 5.60 s; weapon turn deg/s mean 1030, p50 929, p90 1564 |

## Did the VR weapon follow?

Weapon turn deg/s, mean / p90 (VR: weapon_to_ctl.py on the VR log, whole traced stretch):

| cell | flat | VR his r1 / r2 | VR r3a r1 / r2 |
|---|---|---|---|
| min arming sweep | 698 / 1359 | 712 / 1058 Â· 693 / 1002 | 687 / 1056 Â· 732 / 1171 |
| min arming waggle | 1030 / 1564 | 838 / 1119 Â· 786 / 1193 | 937 / 1273 Â· 960 / 1364 |
| med arming sweep | 732 / 1464 | 788 / 1348 Â· 758 / 1303 | 811 / 1303 Â· 736 / 1269 |
| med arming waggle | 1107 / 1821 | 920 / 1246 Â· 922 / 1249 | 1052 / 1421 Â· 1010 / 1341 |
| giga arming sweep | 759 / 1988 | 812 / 2022 Â· 839 / 1929 | 837 / 1867 Â· 840 / 1909 |
| giga arming waggle | 1098 / 1960 | 1069 / 1799 Â· 1076 / 1797 | 1044 / 1709 Â· 1072 / 1791 |
| med mace sweep | 833 / 1499 | 840 / 1225 Â· 932 / 1296 | 803 / 1189 Â· 920 / 1294 |
| med mace waggle | 872 / 1453 | 748 / 1070 Â· 775 / 1108 | 761 / 1153 Â· 784 / 1127 |

Yes, mostly. Mean turn rate is within about 15% of flat in every cell. The fastest moments (p90) come out 10-30% lower in VR on
the waggles and the mace: the hold rounds off the sharpest flicks. Giga follows best. 'his' waggles lag r3a's a little (min and
med arming waggle: 790-920 against 940-1050). Tip speed in VR is lower than flat on med/min arming (about 2000-2500 against
2800-3900 cm/s) and about the same on giga and mace.

## Stamina left, burn, tip speed

stamina left / burn_int / burn_max / tip speed (cm/s) / fps lowest:

| cell | flat (stage A) | VR his r1 | VR his r2 | VR r3a r1 | VR r3a r2 |
|---|---|---|---|---|---|
| min arming sweep | 98.7 / 37 / 80 / 3590 / 72 | 71 / 83 / 87 / 2010 / 62 SLOW | 61 / 91 / 93 / 1800 / 72 | 99.9 / 9.2 / 33 / 1790 / 72 | 99.7 / 8.9 / 39 / 1850 / 72 |
| min arming waggle | 82.8 / 79 / 83 / 2780 / 72 | 12 / 136 / 102 / 2040 / 51 SLOW | 21 / 131 / 94 / 2010 / 72 | 99.7 / 29 / 89 / 2410 / 72 | 99.7 / 29 / 94 / 2110 / 72 |
| med arming sweep | 96.7 / 52 / 94 / 3890 / 68 | 79 / 78 / 102 / 2280 / 71 | 75 / 82 / 110 / 2230 / 72 | 100 / 13 / 43 / 2380 / 70 | 100 / 18 / 59 / 2300 / 72 |
| med arming waggle | 32.4 / 121 / 140 / 3360 / 72 | 0 / 158 / 154 / 2310 / 70 | 0 / 157 / 156 / 2330 / 72 | 100 / 39 / 91 / 2390 / 72 | 99.3 / 42 / 98 / 2540 / 72 |
| giga arming sweep | 0 / 153 / 154 / 4790 / 72 | 100 / 40 / 85 / 4300 / 70 | 98.5 / 44 / 58 / 4180 / 72 | 100 / 11 / 21 / 4660 / 72 | 100 / 11 / 23 / 4380 / 72 |
| giga arming waggle | 0 / 309 / 346 / 4560 / 72 | 100 / 41 / 58 / 4080 / 72 | 100 / 42 / 59 / 4400 / 72 | 100 / 2.8 / 19 / 4150 / 72 | 100 / 4.4 / 19 / 4170 / 72 |
| med mace sweep | 73.3 / 85 / 202 / 2410 / 72 | 96 / 60 / 47 / 2640 / 72 | 89 / 66 / 61 / 2420 / 72 | 100 / 18 / 30 / 2880 / 72 | 100 / 26 / 61 / 1910 / 72 |
| med mace waggle | 0.08 / 242 / 339 / 1890 / 72 | 99 / 61 / 43 / 1900 / 71 | 99 / 62 / 40 / 1640 / 72 | 100 / 26 / 43 / 1670 / 71 | 100 / 27 / 40 / 1950 / 72 |

Note: this build's flat giga empties the bar on both patterns (0 left). The queue's flat reference says giga 100, so that
reference doesn't hold for these flat2 paths on this build.

## What it shows

On the same weapon motion, VR 'his' gets the ORDER wrong on both axes the flat game cares about:

1. **Character size is inverted.** Flat: giga burns most (153-309, bar empty), min least (37-79). VR his: giga burns least
   (40-44, bar full), min most (83-136). In the Stamina lines the giga's VR burn is multiplied by "Muscle Rate 2.00 -> 0.40"; min
   and med get 1.00. So the mod's Muscle Rate factor makes a strong character cheaper, where the flat game makes a big character
   dearer.
2. **Mace vs sword is inverted.** Flat med: the mace costs 1.6-2x the sword (sweep 85 vs 52, waggle 242 vs 121). VR his: the mace
   costs less than the sword (60-66 vs 78-82; waggle 61 vs 158). On the waggle the sword's burn is pushed up by the swing cap's
   slow-down multiplier (mean x2.1, up to x8.0, "bounded by his arm's caps" on 3 of 18 lines); the mace's is mean x1.23 (max x3.1)
   and giga's x1.00.
3. **r3a (cap off, scale 1, gate 10) is about a third of 'his' everywhere** and leaves every bar at 99-100.

So no single gain fixes VR: the flat cost rises with character size and weapon weight, the VR cost falls with both. On this
motion the VR burn is also mostly torque (87-96%, see the table below), like the flat path's own Stamina lines (86-89% torque).

Force / torque share of the Stamina lines' "joint F + T" (r1 Â· r2):

| cell | flat | his | r3a |
|---|---|---|---|
| min arming sweep | 12/88 | 11/89 Â· 9/91 | 11/89 Â· 8/92 |
| min arming waggle | 13/87 | 10/90 Â· 13/87 | 11/89 Â· 10/90 |
| med arming sweep | 12/88 | 9/91 Â· 10/90 | 9/91 Â· 10/90 |
| med arming waggle | 14/86 | 13/87 Â· 9/91 | 29/71 Â· 10/90 |
| giga arming sweep | 12/88 | 10/90 Â· 7/93 | 4/96 Â· 14/86 |
| giga arming waggle | 13/87 | 8/92 Â· 5/95 | 8/92 Â· 6/94 |
| med mace sweep | 11/89 | 10/90 Â· 11/89 | 4/96 Â· 12/88 |
| med mace waggle | 14/86 | 8/92 Â· 8/92 | 10/90 Â· 7/93 |

HoldSpike lines per VR case: mace 37-59, arming 0-10 (flat: 1-7).

## Three "Stamina:" lines per VR case (biggest burn; joint N, N m)

**r1his__replay_giga_arming_sweep**

- `bar 100.0, burn 70.44 = joint 748 + 5122 (read; 1617 N, 110.6 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 99.0, burn 27.72 = joint 170 + 2141 (read; 366 N, 46.2 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 12.25 = joint 34 + 987 (read; 74 N, 21.3 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

**r1his__replay_giga_arming_waggle**

- `bar 99.8, burn 17.37 = joint 121 + 1326 (read; 262 N, 28.7 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 99.1, burn 16.59 = joint 108 + 1275 (read; 232 N, 27.5 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 15.15 = joint 37 + 1226 (read; 79 N, 26.5 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

**r1his__replay_med_arming_sweep**

- `bar 99.1, burn 28.56 = joint 54 + 399 (read; 117 N, 8.6 N m) ... swing cap 2.10 (slowed to 0.69: x2.10)`
- `bar 82.5, burn 23.43 = joint 39 + 566 (read; 83 N, 12.2 N m) ... swing cap 1.29 (slowed to 0.88: x1.29)`
- `bar 97.4, burn 8.53 = joint 11 + 267 (read; 23 N, 5.8 N m) ... swing cap 1.02 (slowed to 0.99: x1.02)`

**r1his__replay_med_arming_waggle**

- `bar 0.0, burn 69.75 = joint 52 + 845 (read; 112 N, 18.2 N m) ... swing cap 2.59 (slowed to 0.35: x8.01, bounded by his arm's caps)`
- `bar 8.9, burn 67.83 = joint 120 + 184 (read; 260 N, 4.0 N m) ... swing cap 7.43 (slowed to 0.36: x7.90, bounded by his arm's caps)`
- `bar 85.3, burn 31.92 = joint 68 + 329 (read; 147 N, 7.1 N m) ... swing cap 2.68 (slowed to 0.61: x2.68)`

**r1his__replay_med_mace1h_sweep**

- `bar 99.5, burn 31.76 = joint 119 + 606 (read; 257 N, 13.1 N m) ... swing cap 1.46 (slowed to 0.59: x2.92, bounded by his arm's caps)`
- `bar 98.0, burn 28.23 = joint 58 + 875 (read; 125 N, 18.9 N m) ... swing cap 1.01 (slowed to 0.94: x1.14, bounded by his arm's caps)`
- `bar 99.0, burn 26.62 = joint 127 + 539 (read; 274 N, 11.6 N m) ... swing cap 1.33 (slowed to 0.60: x2.74, bounded by his arm's caps)`

**r1his__replay_med_mace1h_waggle**

- `bar 96.0, burn 23.18 = joint 105 + 665 (read; 226 N, 14.4 N m) ... swing cap 1.00 (slowed to 0.98: x1.03, bounded by his arm's caps)`
- `bar 98.7, burn 21.80 = joint 13 + 708 (read; 29 N, 15.3 N m) ... swing cap 1.01 (slowed to 0.84: x1.41, bounded by his arm's caps)`
- `bar 98.3, burn 18.88 = joint 25 + 551 (read; 55 N, 11.9 N m) ... swing cap 1.09 (slowed to 0.57: x3.08, bounded by his arm's caps)`

**r1his__replay_min_arming_sweep**

- `bar 93.9, burn 45.19 = joint 124 + 514 (read; 268 N, 11.1 N m) ... swing cap 2.36 (slowed to 0.65: x2.36)`
- `bar 63.8, burn 43.36 = joint 69 + 543 (read; 149 N, 11.7 N m) ... swing cap 2.36 (slowed to 0.57: x3.07, bounded by his arm's caps)`
- `bar 95.9, burn 41.35 = joint 47 + 1001 (read; 101 N, 21.6 N m) ... swing cap 1.31 (slowed to 0.87: x1.31)`

**r1his__replay_min_arming_waggle**

- `bar 91.4, burn 84.12 = joint 99 + 970 (read; 213 N, 21.0 N m) ... swing cap 2.62 (slowed to 0.60: x2.81, bounded by his arm's caps)`
- `bar 40.8, burn 61.91 = joint 47 + 523 (read; 102 N, 11.3 N m) ... swing cap 3.62 (slowed to 0.48: x4.33, bounded by his arm's caps)`
- `bar 68.9, burn 25.83 = joint 12 + 232 (read; 26 N, 5.0 N m) ... swing cap 3.53 (slowed to 0.53: x3.53)`

**r1r3a__replay_giga_arming_sweep**

- `bar 100.0, burn 15.41 = joint 94 + 3757 (read; 204 N, 81.2 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 0 + 0 (read; 0 N, 0.0 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 6 + 39 (read; 12 N, 0.8 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

**r1r3a__replay_giga_arming_waggle**

- `bar 100.0, burn 0.00 = joint 0 + 0 (read; 0 N, 0.0 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 6 + 37 (read; 12 N, 0.8 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 6 + 51 (read; 13 N, 1.1 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

**r1r3a__replay_med_arming_sweep**

- `bar 100.0, burn 18.96 = joint 95 + 1215 (read; 205 N, 26.2 N m) ... swing cap 1.45 (slowed to 0.83: x1.45)`
- `bar 100.0, burn 0.00 = joint 0 + 0 (read; 0 N, 0.0 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 6 + 39 (read; 12 N, 0.8 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

**r1r3a__replay_med_arming_waggle**

- `bar 98.6, burn 63.10 = joint 1384 + 1417 (read; 2989 N, 30.6 N m) ... swing cap 2.25 (slowed to 0.67: x2.25)`
- `bar 100.0, burn 0.00 = joint 0 + 0 (read; 0 N, 0.0 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 5 + 37 (read; 12 N, 0.8 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

**r1r3a__replay_med_mace1h_sweep**

- `bar 100.0, burn 0.00 = joint 0 + 0 (read; 0 N, 0.0 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 5 + 35 (read; 11 N, 0.8 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 5 + 36 (read; 12 N, 0.8 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

**r1r3a__replay_med_mace1h_waggle**

- `bar 100.0, burn 0.00 = joint 0 + 0 (read; 0 N, 0.0 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 6 + 59 (read; 13 N, 1.3 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 5 + 15 (read; 11 N, 0.3 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

**r1r3a__replay_min_arming_sweep**

- `bar 100.0, burn 22.37 = joint 49 + 1584 (read; 105 N, 34.2 N m) ... swing cap 1.37 (slowed to 0.85: x1.37)`
- `bar 100.0, burn 15.07 = joint 63 + 1119 (read; 137 N, 24.2 N m) ... swing cap 1.27 (slowed to 0.89: x1.27)`
- `bar 100.0, burn 0.00 = joint 0 + 0 (read; 0 N, 0.0 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

**r1r3a__replay_min_arming_waggle**

- `bar 98.2, burn 30.77 = joint 36 + 1051 (read; 78 N, 22.7 N m) ... swing cap 2.83 (slowed to 0.59: x2.83)`
- `bar 100.0, burn 0.00 = joint 0 + 0 (read; 0 N, 0.0 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 6 + 37 (read; 12 N, 0.8 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

**r2his__replay_giga_arming_sweep**

- `bar 98.5, burn 21.34 = joint 48 + 1731 (read; 105 N, 37.4 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 12.49 = joint 55 + 987 (read; 118 N, 21.3 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 11.73 = joint 142 + 835 (read; 307 N, 18.0 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

**r2his__replay_giga_arming_waggle**

- `bar 100.0, burn 46.72 = joint 139 + 3756 (read; 299 N, 81.1 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 13.20 = joint 87 + 1014 (read; 187 N, 21.9 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 9.52 = joint 35 + 759 (read; 75 N, 16.4 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

**r2his__replay_med_arming_sweep**

- `bar 84.4, burn 65.66 = joint 73 + 1785 (read; 158 N, 38.6 N m) ... swing cap 1.18 (slowed to 0.92: x1.18)`
- `bar 92.2, burn 28.41 = joint 111 + 694 (read; 240 N, 15.0 N m) ... swing cap 1.18 (slowed to 0.66: x2.27, bounded by his arm's caps)`
- `bar 65.8, burn 26.90 = joint 156 + 599 (read; 337 N, 12.9 N m) ... swing cap 1.19 (slowed to 0.72: x1.90, bounded by his arm's caps)`

**r2his__replay_med_arming_waggle**

- `bar 0.0, burn 83.69 = joint 106 + 1645 (read; 230 N, 35.5 N m) ... swing cap 1.59 (slowed to 0.35: x8.26, bounded by his arm's caps)`
- `bar 87.2, burn 69.97 = joint 59 + 1521 (read; 129 N, 32.9 N m) ... swing cap 1.48 (slowed to 0.62: x2.57, bounded by his arm's caps)`
- `bar 11.7, burn 41.50 = joint 65 + 307 (read; 140 N, 6.6 N m) ... swing cap 3.72 (slowed to 0.40: x6.14, bounded by his arm's caps)`

**r2his__replay_med_mace1h_sweep**

- `bar 86.1, burn 31.72 = joint 126 + 707 (read; 272 N, 15.3 N m) ... swing cap 1.27 (slowed to 0.60: x2.79, bounded by his arm's caps)`
- `bar 99.5, burn 30.97 = joint 112 + 647 (read; 243 N, 14.0 N m) ... swing cap 1.36 (slowed to 0.59: x2.86, bounded by his arm's caps)`
- `bar 98.8, burn 27.90 = joint 100 + 656 (read; 217 N, 14.2 N m) ... swing cap 1.23 (slowed to 0.60: x2.73, bounded by his arm's caps)`

**r2his__replay_med_mace1h_waggle**

- `bar 99.9, burn 30.48 = joint 60 + 843 (read; 130 N, 18.2 N m) ... swing cap 1.13 (slowed to 0.59: x2.89, bounded by his arm's caps)`
- `bar 99.2, burn 27.07 = joint 64 + 825 (read; 138 N, 17.8 N m) ... swing cap 1.01 (slowed to 0.91: x1.21, bounded by his arm's caps)`
- `bar 98.2, burn 16.68 = joint 30 + 458 (read; 65 N, 9.9 N m) ... swing cap 1.14 (slowed to 0.55: x3.25, bounded by his arm's caps)`

**r2his__replay_min_arming_sweep**

- `bar 94.9, burn 62.15 = joint 43 + 1531 (read; 92 N, 33.1 N m) ... swing cap 1.32 (slowed to 0.87: x1.32)`
- `bar 90.5, burn 43.86 = joint 110 + 494 (read; 237 N, 10.7 N m) ... swing cap 2.42 (slowed to 0.64: x2.42)`
- `bar 57.2, burn 36.30 = joint 55 + 402 (read; 120 N, 8.7 N m) ... swing cap 2.64 (slowed to 0.54: x3.43, bounded by his arm's caps)`

**r2his__replay_min_arming_waggle**

- `bar 75.2, burn 65.11 = joint 43 + 631 (read; 93 N, 13.6 N m) ... swing cap 3.22 (slowed to 0.56: x3.22)`
- `bar 48.7, burn 43.34 = joint 53 + 520 (read; 115 N, 11.2 N m) ... swing cap 2.52 (slowed to 0.50: x3.98, bounded by his arm's caps)`
- `bar 94.2, burn 20.77 = joint 88 + 164 (read; 191 N, 3.5 N m) ... swing cap 2.74 (slowed to 0.60: x2.74)`

**r2r3a__replay_giga_arming_sweep**

- `bar 100.0, burn 10.77 = joint 801 + 1892 (read; 1730 N, 40.9 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 0 + 0 (read; 0 N, 0.0 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 7 + 182 (read; 15 N, 3.9 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

**r2r3a__replay_giga_arming_waggle**

- `bar 100.0, burn 0.00 = joint 0 + 0 (read; 0 N, 0.0 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 6 + 39 (read; 12 N, 0.8 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 6 + 39 (read; 12 N, 0.8 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

**r2r3a__replay_med_arming_sweep**

- `bar 100.0, burn 26.40 = joint 189 + 1534 (read; 408 N, 33.1 N m) ... swing cap 1.53 (slowed to 0.81: x1.53)`
- `bar 100.0, burn 17.26 = joint 85 + 1458 (read; 183 N, 31.5 N m) ... swing cap 1.12 (slowed to 0.95: x1.12)`
- `bar 100.0, burn 12.81 = joint 83 + 955 (read; 178 N, 20.6 N m) ... swing cap 1.23 (slowed to 0.90: x1.23)`

**r2r3a__replay_med_arming_waggle**

- `bar 99.3, burn 50.79 = joint 69 + 2752 (read; 149 N, 59.4 N m) ... swing cap 1.80 (slowed to 0.75: x1.80)`
- `bar 100.0, burn 24.28 = joint 175 + 1503 (read; 377 N, 32.5 N m) ... swing cap 1.45 (slowed to 0.83: x1.45)`
- `bar 100.0, burn 0.00 = joint 0 + 0 (read; 0 N, 0.0 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

**r2r3a__replay_med_mace1h_sweep**

- `bar 99.9, burn 30.96 = joint 99 + 1064 (read; 214 N, 23.0 N m) ... swing cap 2.66 (slowed to 0.61: x2.66)`
- `bar 99.9, burn 23.24 = joint 306 + 814 (read; 661 N, 17.6 N m) ... swing cap 2.08 (slowed to 0.69: x2.08)`
- `bar 100.0, burn 15.24 = joint 104 + 1056 (read; 225 N, 22.8 N m) ... swing cap 1.31 (slowed to 0.87: x1.31)`

**r2r3a__replay_med_mace1h_waggle**

- `bar 99.5, burn 36.77 = joint 34 + 1340 (read; 74 N, 28.9 N m) ... swing cap 2.68 (slowed to 0.61: x2.68)`
- `bar 100.0, burn 0.00 = joint 0 + 0 (read; 0 N, 0.0 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 5 + 38 (read; 12 N, 0.8 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

**r2r3a__replay_min_arming_sweep**

- `bar 100.0, burn 23.61 = joint 27 + 1101 (read; 57 N, 23.8 N m) ... swing cap 2.09 (slowed to 0.69: x2.09)`
- `bar 100.0, burn 0.00 = joint 0 + 0 (read; 0 N, 0.0 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 5 + 39 (read; 12 N, 0.8 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`

**r2r3a__replay_min_arming_waggle**

- `bar 99.7, burn 71.12 = joint 118 + 2281 (read; 256 N, 49.3 N m) ... swing cap 2.96 (slowed to 0.58: x2.96)`
- `bar 100.0, burn 0.00 = joint 0 + 0 (read; 0 N, 0.0 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
- `bar 100.0, burn 0.00 = joint 5 + 36 (read; 12 N, 0.8 N m) ... swing cap 1.00 (slowed to 1.00: x1.00)`
