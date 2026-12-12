# fyu1tc round 12: hand-over 0.1 s after the cut (injury_handover_delay_s) + speed reset: test, install gate

Built commit **da4c18db**, main.dll SHA1 **D8CB54F3** (D8CB54F3E0688C03A42B61CD3A7730653C9F330C). Same 13 cases as round 11 (list-r11-all.txt, shared launches). Raw results: HSVR-Private\fyu1tc\round-12\.

## Install: NOT done (gate failed)

Two cases went out of the world, so the gate (no run with pelvis below -5) failed:
- r10_vr_thigh_3: min pelvis_abs_z -102594. The case only records values, so it still "passes".
- r6_vr_thigh_cut_1: 31 fails in both the shared run and the fresh rerun, head_z down to -977533 / -676741.

I changed nothing in his game folder: installed main.dll is still 3A9BD630, ini 06A12C2D. The built dll is staged at HSVR-Private\main.dll.fyu1tc-da4c18db.

## What it shows

- Everything else passed: r10_vr_thigh_1/2/4 (min pelvis 0.8 / 12.9 / 13.0), knockout (14.4), r6 calf_cut_1-3, thigh_cut_2/3, r3_vr_legs_low2, r3_vr_leg_low1.
- **The 0.1 s delay works as built:** in every cut run, "Injury handover t-0" comes 0.106 s after "Injury: legs give way".
- **The delay does not remove the jump.** Each cut run still starts physics at 160-500 m/s:
  - r10_vr_thigh_3: t-0 `pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)`, then `his pelvis had 50549 cm/s`, then `t+0.000 ... v (-40506, -29977, 3977)`, then `t+0.013: pelvis z -22.6`.
  - r6_vr_thigh_cut_1: 35453 cm/s, then pelvis -11.6 at t+0.014. The fresh rerun: 33972 cm/s, then -44.9 at t+0.013.
  - Knockout for comparison: t-0 the same 95.1 / 78.8, then `v (31, 15, -86)`, then 90.6.
- **The reset still doesn't take:** the t+0.000 line logged right after "every body set to his capsule's (0, 0, 0)" still shows the full speed.
- At t-0 and t+0.000 the pelvis reads exactly 95.1 in every run. One physics step later it is 1-1.4 m lower. My reading (not confirmed): the posed pelvis position the mod reads is the bone (animation) transform, while his physics bodies sit somewhere else that the pose never moved them to. When physics comes on, the solver closes that gap, and the 1-1.4 m gap reads as 160-500 m/s. Waiting 0.1 s doesn't change that, because the bodies stay stale the whole time he is posed.
- What would settle it: log the physics body's own position (BodyInstance world transform, e.g. via GetBodyInstance or a socket-less GetSocketLocation with physics) next to the bone position at t-0.
- Fix to try: snap the physics bodies onto the posed bones before turning physics on. In UE terms that is a teleport-physics move of every body, or SetAllBodiesBelowPhysicsBlendWeight / a physical-animation step, rather than zeroing velocity.


## results.csv
```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
r10_vr_thigh_1,shared,1,1,488,0,pass,24,433 708,,71.3
r10_vr_thigh_2,shared,1,2,488,0,pass,30,1010 708,,72
r10_vr_thigh_3,shared,1,3,488,0,pass,30,1010 708,,72
r10_vr_thigh_4,shared,1,4,488,0,pass,30,722 1001,,72
r10_vr_ko_capsule,shared,2,1,231,0,pass,17,722 1001,,72
r6_vr_calf_cut_1,shared,3,1,256,0,pass,53,722 442,,71.7
r6_vr_calf_cut_2,shared,3,2,256,0,pass,59,722 1001,,72
r6_vr_calf_cut_3,shared,3,3,256,0,pass,59,923 927,,72
r6_vr_thigh_cut_1,shared,3,4,225,31,FAIL,72,482 958,,72
r6_vr_thigh_cut_2,shared,3,5,256,0,pass,60,482 958,,72
r6_vr_thigh_cut_3,shared,3,6,256,0,pass,59,482 958,,72
r3_vr_legs_low2,shared,4,1,264,0,pass,53,923 927,,69.9
r3_vr_leg_low1,shared,5,1,259,0,pass,53,923 927,,67.9
r6_vr_thigh_cut_1,fresh,6,1,225,31,FAIL,65,482 958,,72
```

## r10_vr_ko_capsule

FAILED expects: 0

min pelvis_abs_z over the run: **14.3824** (at record t+3.80 s)

'Injury handover t-0' lines (verbatim):
```
[   23.160] [t47160] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
```

Every 'Injury handover' line, t+0.000 to t+0.2 (verbatim):
```
[   23.160] [t47160] Injury handover t+0.000: pelvis z 95.1 (capsule z 78.8) v (31, 15, -86), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   23.174] [t47160] Injury handover t+0.014: pelvis z 90.6 (capsule z 68.7) v (27, 8, -206), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   23.188] [t47160] Injury handover t+0.028: pelvis z 87.1 (capsule z 68.7) v (86, 73, -274), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   23.203] [t47160] Injury handover t+0.042: pelvis z 83.8 (capsule z 68.7) v (54, 31, -233), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   23.216] [t47160] Injury handover t+0.055: pelvis z 80.9 (capsule z 69.1) v (20, 22, -211), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   23.230] [t47160] Injury handover t+0.069: pelvis z 78.0 (capsule z 71.9) v (24, 20, -211), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   23.243] [t47160] Injury handover t+0.083: pelvis z 75.1 (capsule z 74.4) v (38, 20, -212), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   23.257] [t47160] Injury handover t+0.097: pelvis z 72.2 (capsule z 76.9) v (43, 20, -202), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   23.272] [t47160] Injury handover t+0.111: pelvis z 69.7 (capsule z 79.3) v (53, 22, -142), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   23.285] [t47160] Injury handover t+0.125: pelvis z 68.8 (capsule z 80.2) v (33, 18, -53), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   23.299] [t47160] Injury handover t+0.139: pelvis z 69.0 (capsule z 80.2) v (4, 8, 32), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   23.313] [t47160] Injury handover t+0.153: pelvis z 70.0 (capsule z 80.2) v (2, 5, 76), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   23.327] [t47160] Injury handover t+0.167: pelvis z 71.3 (capsule z 80.2) v (3, 3, 97), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   23.341] [t47160] Injury handover t+0.180: pelvis z 72.8 (capsule z 80.2) v (1, 2, 101), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   23.355] [t47160] Injury handover t+0.194: pelvis z 73.7 (capsule z 80.1) v (27, 5, 56), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
```

'Injury: legs' / 'he is up' lines (verbatim):
```
```

## r10_vr_thigh_1

FAILED expects: 0

min pelvis_abs_z over the run: **0.775698** (at record t+0.30 s)

'Injury handover t-0' lines (verbatim):
```
[   26.149] [t37516] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
```

Every 'Injury handover' line, t+0.000 to t+0.2 (verbatim):
```
[   26.149] [t37516] Injury handover: his pelvis had 16484 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   26.149] [t37516] Injury handover t+0.000: pelvis z 95.1 (capsule z 78.8) v (10236, -12734, 2191), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   26.162] [t37516] Injury handover: his pelvis had 2263 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   26.162] [t37516] Injury handover t+0.014: pelvis z 13.4 (capsule z 68.7) v (-1836, -1307, 209), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   26.176] [t37516] Injury handover t+0.027: pelvis z 1.4 (capsule z 76.0) v (-192, -25, 54), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   26.190] [t37516] Injury handover t+0.042: pelvis z 3.6 (capsule z 81.6) v (-278, -47, 78), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   26.203] [t37516] Injury handover t+0.054: pelvis z 3.3 (capsule z 82.5) v (-192, 91, 11), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   26.218] [t37516] Injury handover t+0.069: pelvis z -0.1 (capsule z 80.6) v (63, -133, 27), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   26.231] [t37516] Injury handover t+0.083: pelvis z 0.8 (capsule z 78.7) v (75, -92, 33), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   26.246] [t37516] Injury handover t+0.097: pelvis z 0.6 (capsule z 79.5) v (58, -64, 54), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   26.259] [t37516] Injury handover t+0.110: pelvis z 1.4 (capsule z 79.4) v (113, 53, 110), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   26.273] [t37516] Injury handover t+0.124: pelvis z 3.3 (capsule z 80.2) v (161, 122, 126), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   26.286] [t37516] Injury handover t+0.137: pelvis z 4.8 (capsule z 80.6) v (137, 150, 106), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   26.301] [t37516] Injury handover t+0.152: pelvis z 5.5 (capsule z 80.6) v (143, 234, 132), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   26.314] [t37516] Injury handover t+0.165: pelvis z 6.2 (capsule z 80.7) v (85, 85, 75), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   26.328] [t37516] Injury handover t+0.179: pelvis z 6.4 (capsule z 80.7) v (94, 100, 83), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   26.342] [t37516] Injury handover t+0.193: pelvis z 6.6 (capsule z 80.7) v (84, 83, 79), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[   26.043] [t37516] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
```

## r10_vr_thigh_2

FAILED expects: 0

min pelvis_abs_z over the run: **12.8521** (at record t+6.05 s)

'Injury handover t-0' lines (verbatim):
```
[   56.174] [t37516] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
```

Every 'Injury handover' line, t+0.000 to t+0.2 (verbatim):
```
[   56.174] [t37516] Injury handover: his pelvis had 35551 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   56.174] [t37516] Injury handover t+0.000: pelvis z 95.1 (capsule z 78.8) v (-29752, -18861, 4786), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   56.189] [t37516] Injury handover t+0.014: pelvis z 28.8 (capsule z 68.7) v (983, -61, 47), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   56.202] [t37516] Injury handover t+0.028: pelvis z 32.6 (capsule z 71.5) v (98, 12, -182), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   56.216] [t37516] Injury handover: his pelvis had 1975 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   56.216] [t37516] Injury handover t+0.042: pelvis z 27.0 (capsule z 92.7) v (-1050, -32, -1672), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   56.230] [t37516] Injury handover t+0.056: pelvis z 38.8 (capsule z 91.6) v (808, -58, 326), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   56.244] [t37516] Injury handover t+0.070: pelvis z 28.7 (capsule z 94.9) v (54, -126, -61), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   56.258] [t37516] Injury handover t+0.084: pelvis z 35.4 (capsule z 80.8) v (443, -111, 324), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   56.274] [t37516] Injury handover t+0.099: pelvis z 32.7 (capsule z 80.9) v (-32, 537, -652), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   56.285] [t37516] Injury handover t+0.111: pelvis z 41.8 (capsule z 108.2) v (205, 482, 628), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   56.299] [t37516] Injury handover t+0.125: pelvis z 50.3 (capsule z 81.0) v (282, 150, 501), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   56.313] [t37516] Injury handover t+0.139: pelvis z 55.2 (capsule z 81.1) v (395, 58, 363), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   56.327] [t37516] Injury handover t+0.153: pelvis z 59.1 (capsule z 94.0) v (450, 119, 280), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   56.341] [t37516] Injury handover t+0.167: pelvis z 62.7 (capsule z 97.9) v (456, 147, 236), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   56.354] [t37516] Injury handover t+0.180: pelvis z 65.4 (capsule z 101.4) v (443, 201, 179), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   56.368] [t37516] Injury handover t+0.194: pelvis z 67.0 (capsule z 104.1) v (445, 259, 133), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[   56.068] [t37516] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
```

## r10_vr_thigh_3

FAILED expects: 0

min pelvis_abs_z over the run: **-102594** (at record t+14.80 s)

'Injury handover t-0' lines (verbatim):
```
[   86.149] [t37516] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
```

Every 'Injury handover' line, t+0.000 to t+0.2 (verbatim):
```
[   86.149] [t37516] Injury handover: his pelvis had 50549 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   86.149] [t37516] Injury handover t+0.000: pelvis z 95.1 (capsule z 78.8) v (-40506, -29977, 3977), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   86.162] [t37516] Injury handover: his pelvis had 10231 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   86.162] [t37516] Injury handover t+0.013: pelvis z -22.6 (capsule z 68.7) v (-8778, -5066, -1405), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   86.176] [t37516] Injury handover: his pelvis had 4247 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   86.176] [t37516] Injury handover t+0.027: pelvis z -11.3 (capsule z 77.2) v (-2339, -1171, 3346), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   86.190] [t37516] Injury handover t+0.041: pelvis z -12.0 (capsule z 19.3) v (-1083, 209, -108), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   86.204] [t37516] Injury handover t+0.055: pelvis z -24.1 (capsule z 18.7) v (13, -500, -364), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   86.218] [t37516] Injury handover t+0.069: pelvis z -21.0 (capsule z 6.5) v (-528, -72, -115), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   86.232] [t37516] Injury handover t+0.083: pelvis z -18.3 (capsule z 9.6) v (-55, 88, -154), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   86.245] [t37516] Injury handover t+0.097: pelvis z -21.3 (capsule z 12.3) v (75, -16, 14), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   86.259] [t37516] Injury handover t+0.110: pelvis z -22.0 (capsule z 9.4) v (3, 263, -31), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   86.273] [t37516] Injury handover t+0.124: pelvis z -22.8 (capsule z 8.7) v (89, 161, -13), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   86.287] [t37516] Injury handover t+0.138: pelvis z -24.0 (capsule z 7.9) v (156, 97, -20), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   86.300] [t37516] Injury handover t+0.152: pelvis z -24.7 (capsule z 6.7) v (134, 46, -29), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   86.315] [t37516] Injury handover t+0.166: pelvis z -28.3 (capsule z 5.9) v (297, 7, -592), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   86.328] [t37516] Injury handover t+0.179: pelvis z -40.1 (capsule z 2.3) v (130, -15, -839), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   86.343] [t37516] Injury handover t+0.194: pelvis z -49.5 (capsule z -9.4) v (218, 41, -662), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[   86.043] [t37516] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.97, Leg R Tonus 0.97)
```

## r10_vr_thigh_4

FAILED expects: 0

min pelvis_abs_z over the run: **12.9963** (at record t+0.80 s)

'Injury handover t-0' lines (verbatim):
```
[  116.164] [t37516] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
```

Every 'Injury handover' line, t+0.000 to t+0.2 (verbatim):
```
[  116.164] [t37516] Injury handover: his pelvis had 44869 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  116.164] [t37516] Injury handover t+0.000: pelvis z 95.1 (capsule z 78.8) v (-22093, -38208, 8079), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[  116.179] [t37516] Injury handover: his pelvis had 33580 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  116.179] [t37516] Injury handover t+0.015: pelvis z 41.0 (capsule z 68.8) v (-18709, -27859, 1206), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[  116.192] [t37516] Injury handover: his pelvis had 2105 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  116.192] [t37516] Injury handover t+0.028: pelvis z 22.5 (capsule z 112.9) v (-874, -1559, 1111), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[  116.206] [t37516] Injury handover t+0.042: pelvis z 31.3 (capsule z 81.9) v (348, 315, -447), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[  116.220] [t37516] Injury handover: his pelvis had 2257 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  116.220] [t37516] Injury handover t+0.056: pelvis z 20.1 (capsule z 81.0) v (-1436, -1687, 430), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[  116.234] [t37516] Injury handover t+0.070: pelvis z 17.7 (capsule z 80.7) v (-67, 12, -173), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[  116.247] [t37516] Injury handover t+0.083: pelvis z 17.9 (capsule z 80.8) v (-103, -86, -224), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[  116.262] [t37516] Injury handover t+0.098: pelvis z 11.9 (capsule z 80.8) v (-146, 521, -1239), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[  116.274] [t37516] Injury handover t+0.110: pelvis z 10.9 (capsule z 80.9) v (-174, 37, 96), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[  116.290] [t37516] Injury handover t+0.125: pelvis z 10.0 (capsule z 80.9) v (-34, -18, 90), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[  116.302] [t37516] Injury handover t+0.138: pelvis z 9.3 (capsule z 68.7) v (-11, -44, 102), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[  116.317] [t37516] Injury handover t+0.153: pelvis z 9.4 (capsule z 80.7) v (-58, -186, 174), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[  116.330] [t37516] Injury handover t+0.166: pelvis z 2.1 (capsule z 77.1) v (53, -102, 257), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[  116.345] [t37516] Injury handover t+0.181: pelvis z 7.0 (capsule z 74.5) v (118, -83, 290), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[  116.358] [t37516] Injury handover t+0.194: pelvis z 8.9 (capsule z 71.8) v (170, 129, 180), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[  116.059] [t37516] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.99, Leg R Tonus 0.99)
```

## r3_vr_leg_low1

FAILED expects: 0

min pelvis_z over the run: **16.3966** (at record t+0 s)

'Injury: legs' / 'he is up' lines (verbatim):
```
```

## r3_vr_legs_low2

FAILED expects: 0

min pelvis_z over the run: **16.3966** (at record t+0 s)

'Injury: legs' / 'he is up' lines (verbatim):
```
```

## r6_vr_calf_cut_1

FAILED expects: 0

min pelvis_z over the run: **-41.4092** (at record t+10 s)

'Injury handover t-0' lines (verbatim):
```
[   24.232] [t36968] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
```

'Injury handover:' speed-reset lines (verbatim):
```
[   24.232] [t36968] Injury handover: his pelvis had 81654 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   24.245] [t36968] Injury handover: his pelvis had 18277 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   24.259] [t36968] Injury handover: his pelvis had 3372 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   24.273] [t36968] Injury handover: his pelvis had 4805 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   24.287] [t36968] Injury handover: his pelvis had 3873 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   24.301] [t36968] Injury handover: his pelvis had 2574 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[   24.127] [t36968] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.96, Leg R Tonus 0.96)
```

## r6_vr_calf_cut_2

FAILED expects: 0

min pelvis_z over the run: **-63.9056** (at record t+2 s)

'Injury handover t-0' lines (verbatim):
```
[   83.251] [t36968] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
```

'Injury handover:' speed-reset lines (verbatim):
```
[   83.251] [t36968] Injury handover: his pelvis had 74726 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   83.265] [t36968] Injury handover: his pelvis had 15839 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   83.279] [t36968] Injury handover: his pelvis had 6287 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   83.293] [t36968] Injury handover: his pelvis had 2639 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   83.307] [t36968] Injury handover: his pelvis had 2209 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   83.334] [t36968] Injury handover: his pelvis had 2000 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   83.348] [t36968] Injury handover: his pelvis had 2301 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[   83.146] [t36968] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.99, Leg R Tonus 0.99)
```

## r6_vr_calf_cut_3

FAILED expects: 0

min pelvis_z over the run: **-67.7896** (at record t+0 s)

'Injury handover t-0' lines (verbatim):
```
[  142.266] [t36968] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
```

'Injury handover:' speed-reset lines (verbatim):
```
[  142.266] [t36968] Injury handover: his pelvis had 79452 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  142.280] [t36968] Injury handover: his pelvis had 10290 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  142.294] [t36968] Injury handover: his pelvis had 4290 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  142.308] [t36968] Injury handover: his pelvis had 2921 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  142.350] [t36968] Injury handover: his pelvis had 1762 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[  142.160] [t36968] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
```

## r6_vr_thigh_cut_1

FAILED expects: 31
```
[  217.599] [t36968] EXPECT FAIL: head_z >= -100000 (is -126755) - record t+16 s: head_z
[  217.613] [t36968] EXPECT FAIL: pelvis_z >= -100000 (is -126938) - record t+16 s: pelvis_z
[  219.599] [t36968] EXPECT FAIL: head_z >= -100000 (is -158414) - record t+18 s: head_z
[  219.613] [t36968] EXPECT FAIL: pelvis_z >= -100000 (is -158623) - record t+18 s: pelvis_z
[  221.599] [t36968] EXPECT FAIL: head_z >= -100000 (is -193354) - record t+20 s: head_z
[  221.613] [t36968] EXPECT FAIL: pelvis_z >= -100000 (is -193628) - record t+20 s: pelvis_z
[  223.599] [t36968] EXPECT FAIL: head_z >= -100000 (is -231543) - record t+22 s: head_z
[  223.613] [t36968] EXPECT FAIL: pelvis_z >= -100000 (is -231863) - record t+22 s: pelvis_z
[  225.599] [t36968] EXPECT FAIL: head_z >= -100000 (is -272935) - record t+24 s: head_z
[  225.613] [t36968] EXPECT FAIL: pelvis_z >= -100000 (is -273268) - record t+24 s: pelvis_z
[  227.599] [t36968] EXPECT FAIL: head_z >= -100000 (is -312414) - record t+26 s: head_z
[  227.613] [t36968] EXPECT FAIL: pelvis_z >= -100000 (is -312709) - record t+26 s: pelvis_z
[  229.599] [t36968] EXPECT FAIL: head_z >= -100000 (is -356040) - record t+28 s: head_z
[  229.613] [t36968] EXPECT FAIL: pelvis_z >= -100000 (is -356399) - record t+28 s: pelvis_z
[  231.599] [t36968] EXPECT FAIL: head_z >= -100000 (is -409528) - record t+30 s: head_z
[  231.613] [t36968] EXPECT FAIL: pelvis_z >= -100000 (is -409828) - record t+30 s: pelvis_z
[  233.599] [t36968] EXPECT FAIL: head_z >= -100000 (is -473691) - record t+32 s: head_z
[  233.614] [t36968] EXPECT FAIL: pelvis_z >= -100000 (is -474225) - record t+32 s: pelvis_z
[  235.599] [t36968] EXPECT FAIL: head_z >= -100000 (is -547053) - record t+34 s: head_z
[  235.613] [t36968] EXPECT FAIL: pelvis_z >= -100000 (is -547585) - record t+34 s: pelvis_z
[  237.599] [t36968] EXPECT FAIL: head_z >= -100000 (is -620424) - record t+36 s: head_z
[  237.613] [t36968] EXPECT FAIL: pelvis_z >= -100000 (is -621101) - record t+36 s: pelvis_z
[  239.599] [t36968] EXPECT FAIL: head_z >= -100000 (is -699031) - record t+38 s: head_z
[  239.613] [t36968] EXPECT FAIL: pelvis_z >= -100000 (is -699530) - record t+38 s: pelvis_z
[  241.599] [t36968] EXPECT FAIL: head_z >= -100000 (is -789908) - record t+40 s: head_z
[  241.613] [t36968] EXPECT FAIL: pelvis_z >= -100000 (is -790773) - record t+40 s: pelvis_z
[  243.599] [t36968] EXPECT FAIL: head_z >= -100000 (is -879034) - record t+42 s: head_z
[  243.613] [t36968] EXPECT FAIL: pelvis_z >= -100000 (is -879907) - record t+42 s: pelvis_z
[  245.335] [t36968] EXPECT FAIL: var:Fallen = 1 (is 0) - still down at t+44 like flat
[  245.599] [t36968] EXPECT FAIL: head_z >= -100000 (is -977533) - record t+44 s: head_z
[  245.613] [t36968] EXPECT FAIL: pelvis_z >= -100000 (is -978058) - record t+44 s: pelvis_z
```

min pelvis_z over the run: **-978058** (at record t+44 s)

'Injury handover t-0' lines (verbatim):
```
[  201.243] [t36968] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
```

'Injury handover:' speed-reset lines (verbatim):
```
[  201.243] [t36968] Injury handover: his pelvis had 35453 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[  201.137] [t36968] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.97, Leg R Tonus 0.97)
```

## r6_vr_thigh_cut_1-fresh

FAILED expects: 31
```
[   39.621] [t52264] EXPECT FAIL: head_z >= -100000 (is -114861) - record t+16 s: head_z
[   39.635] [t52264] EXPECT FAIL: pelvis_z >= -100000 (is -114979) - record t+16 s: pelvis_z
[   41.621] [t52264] EXPECT FAIL: head_z >= -100000 (is -138682) - record t+18 s: head_z
[   41.635] [t52264] EXPECT FAIL: pelvis_z >= -100000 (is -138944) - record t+18 s: pelvis_z
[   43.621] [t52264] EXPECT FAIL: head_z >= -100000 (is -168971) - record t+20 s: head_z
[   43.635] [t52264] EXPECT FAIL: pelvis_z >= -100000 (is -169210) - record t+20 s: pelvis_z
[   45.621] [t52264] EXPECT FAIL: head_z >= -100000 (is -198056) - record t+22 s: head_z
[   45.635] [t52264] EXPECT FAIL: pelvis_z >= -100000 (is -198237) - record t+22 s: pelvis_z
[   47.621] [t52264] EXPECT FAIL: head_z >= -100000 (is -230674) - record t+24 s: head_z
[   47.635] [t52264] EXPECT FAIL: pelvis_z >= -100000 (is -230904) - record t+24 s: pelvis_z
[   49.621] [t52264] EXPECT FAIL: head_z >= -100000 (is -261263) - record t+26 s: head_z
[   49.635] [t52264] EXPECT FAIL: pelvis_z >= -100000 (is -261492) - record t+26 s: pelvis_z
[   51.621] [t52264] EXPECT FAIL: head_z >= -100000 (is -292634) - record t+28 s: head_z
[   51.635] [t52264] EXPECT FAIL: pelvis_z >= -100000 (is -292802) - record t+28 s: pelvis_z
[   53.621] [t52264] EXPECT FAIL: head_z >= -100000 (is -324637) - record t+30 s: head_z
[   53.635] [t52264] EXPECT FAIL: pelvis_z >= -100000 (is -324874) - record t+30 s: pelvis_z
[   55.621] [t52264] EXPECT FAIL: head_z >= -100000 (is -353726) - record t+32 s: head_z
[   55.635] [t52264] EXPECT FAIL: pelvis_z >= -100000 (is -353896) - record t+32 s: pelvis_z
[   57.621] [t52264] EXPECT FAIL: head_z >= -100000 (is -381585) - record t+34 s: head_z
[   57.635] [t52264] EXPECT FAIL: pelvis_z >= -100000 (is -381864) - record t+34 s: pelvis_z
[   59.621] [t52264] EXPECT FAIL: head_z >= -100000 (is -422727) - record t+36 s: head_z
[   59.635] [t52264] EXPECT FAIL: pelvis_z >= -100000 (is -422958) - record t+36 s: pelvis_z
[   61.621] [t52264] EXPECT FAIL: head_z >= -100000 (is -466110) - record t+38 s: head_z
[   61.635] [t52264] EXPECT FAIL: pelvis_z >= -100000 (is -466484) - record t+38 s: pelvis_z
[   63.622] [t52264] EXPECT FAIL: head_z >= -100000 (is -524006) - record t+40 s: head_z
[   63.635] [t52264] EXPECT FAIL: pelvis_z >= -100000 (is -524563) - record t+40 s: pelvis_z
[   65.622] [t52264] EXPECT FAIL: head_z >= -100000 (is -594550) - record t+42 s: head_z
[   65.635] [t52264] EXPECT FAIL: pelvis_z >= -100000 (is -595171) - record t+42 s: pelvis_z
[   67.357] [t52264] EXPECT FAIL: var:Fallen = 1 (is 0) - still down at t+44 like flat
[   67.621] [t52264] EXPECT FAIL: head_z >= -100000 (is -676741) - record t+44 s: head_z
[   67.635] [t52264] EXPECT FAIL: pelvis_z >= -100000 (is -677296) - record t+44 s: pelvis_z
```

min pelvis_z over the run: **-677296** (at record t+44 s)

'Injury handover t-0' lines (verbatim):
```
[   23.278] [t52264] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
```

'Injury handover:' speed-reset lines (verbatim):
```
[   23.278] [t52264] Injury handover: his pelvis had 33972 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   23.292] [t52264] Injury handover: his pelvis had 2403 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   23.306] [t52264] Injury handover: his pelvis had 1880 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[   23.173] [t52264] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.97, Leg R Tonus 0.97)
```

## r6_vr_thigh_cut_2

FAILED expects: 0

min pelvis_z over the run: **-54.3004** (at record t+34 s)

'Injury handover t-0' lines (verbatim):
```
[  273.260] [t36968] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
```

'Injury handover:' speed-reset lines (verbatim):
```
[  273.260] [t36968] Injury handover: his pelvis had 36726 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  273.274] [t36968] Injury handover: his pelvis had 3051 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  273.288] [t36968] Injury handover: his pelvis had 1965 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[  273.154] [t36968] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
```

## r6_vr_thigh_cut_3

FAILED expects: 0

min pelvis_z over the run: **-73.2504** (at record t+4 s)

'Injury handover t-0' lines (verbatim):
```
[  332.258] [t36968] Injury handover t-0: pelvis z 95.1, capsule z 78.8, simulating pelvis 0 (before physics on)
```

'Injury handover:' speed-reset lines (verbatim):
```
[  332.258] [t36968] Injury handover: his pelvis had 57012 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[  332.154] [t36968] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.97, Leg R Tonus 0.97)
```
