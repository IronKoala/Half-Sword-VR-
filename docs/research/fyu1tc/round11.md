# fyu1tc round 11: hand-over speed fix (injury_handover_max_speed 1500): test, install gate

Built commit **463220d4**, main.dll SHA1 **51BFCDD4** (51BFCDD497EED421CC3F18AAE3B1C79D2246AAD6). List: list-r10 + list-r6 + r3_vr_legs_low2, r3_vr_leg_low1 (temp list list-r11-all.txt, shared launches). Raw results: HSVR-Private\fyu1tc\round-11\ (copy of suite-fyu1tc-r11-2026-12-12T053740Z).

## Install: NOT done (gate failed)

The gate was: every r6 and r10 case passes, and no run has pelvis_abs_z below -5. All r10 and r6 cases passed their expects (r6_vr_thigh_cut_1 only on its fresh rerun), but two runs went out of the world:
- r10_vr_thigh_1, min pelvis_abs_z -11108 (this case only records values, so it still "passes").
- the shared r6_vr_thigh_cut_1, 31 fails: head_z/pelvis_z down to about -819600.

So I did not install and changed nothing in the game folder. Installed main.dll is still 3A9BD630, ini 06A12C2D. The built dll is staged at HSVR-Private\main.dll.fyu1tc-463220d4 (51BFCDD4).

## What it shows

- Passes: r10_vr_thigh_1-4 488/488, knockout 231/231; r6 calf_cut_1/2/3, thigh_cut_2/3 256/256 and thigh_cut_1 on its fresh rerun; r3_vr_legs_low2 264/264, r3_vr_leg_low1 259/259. fps 70-72.
- Min pelvis_abs_z per r10 run: thigh_1 -11108 (out of the world), thigh_2 8.9, thigh_3 3.2, thigh_4 25.6, knockout 27.8. So 3 of 4 r10 cuts stayed on the floor this time; round 10b had 2 of 4.
- **The fix fires but does not stop the first-tick jump.**
  - In r10_vr_thigh_1 the fix logs `Injury handover: his pelvis had 15231 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)`.
  - The t+0.000 line logged right after it still reads `v (-12501, -8684, -547)`.
  - One tick later the pelvis is already at `z -1.2` (from 95.1), and the fix fires again with 3404 cm/s.
  - The shared r6_vr_thigh_cut_1 is the same: 33974 cm/s, then 6832 cm/s, then pelvis 95.1 -> 31.7 in one tick. After 0.15 s it drifts under the floor, -0.4 at t+0.159 and -4.7 at t+0.174, and then falls out of the world.
- So zeroing the velocity after `set_simulate(mesh, true)` comes too late, or doesn't take: the first physics step still moves the bodies 60-100 cm. That looks like the solver moving the bodies from their stale kinematic place to the posed place (a jump read as speed), not a velocity left over that can be cleared.
  - Next thing to try: before physics turns on, teleport every body to the current posed bone transform with teleport-physics, so there is nothing to jump. Or turn physics on a tick after the last pose, with the bodies snapped.
  - Another option: hold the bodies' positions for the first tick.
- Knockout: no fix lines and no jump, the same as round 10b.


## results.csv
```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
r10_vr_thigh_1,shared,1,1,488,0,pass,25,722 442,,71.2
r10_vr_thigh_2,shared,1,2,488,0,pass,30,433 708,,72
r10_vr_thigh_3,shared,1,3,488,0,pass,29,945 490,,72
r10_vr_thigh_4,shared,1,4,488,0,pass,30,482 958,,70
r10_vr_ko_capsule,shared,2,1,231,0,pass,17,482 958,,72
r6_vr_calf_cut_1,shared,3,1,256,0,pass,53,460 477,,72
r6_vr_calf_cut_2,shared,3,2,256,0,pass,59,1010 708,,71.9
r6_vr_calf_cut_3,shared,3,3,256,0,pass,59,722 442,,71.6
r6_vr_thigh_cut_1,shared,3,4,225,31,FAIL,71,945 490,,72
r6_vr_thigh_cut_2,shared,3,5,256,0,pass,59,1010 708,,71.8
r6_vr_thigh_cut_3,shared,3,6,256,0,pass,59,722 442,,71.3
r3_vr_legs_low2,shared,4,1,264,0,pass,54,460 477,,72
r3_vr_leg_low1,shared,5,1,259,0,pass,53,945 490,,71.1
r6_vr_thigh_cut_1,fresh,6,1,256,0,pass,53,722 1001,,71.1
```

## r10_vr_ko_capsule

FAILED expects: 0

min pelvis_abs_z over the run: **27.783** (at record t+7.80 s)

Every 'Injury handover' line, t+0.000 to t+0.2 (verbatim):
```
[   24.115] [t42736] Injury handover t+0.000: pelvis z 95.1 (capsule z 78.8) v (7, 25, -97), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.129] [t42736] Injury handover t+0.014: pelvis z 90.4 (capsule z 68.8) v (15, 9, -205), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.143] [t42736] Injury handover t+0.028: pelvis z 86.9 (capsule z 68.7) v (15, 82, -278), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.157] [t42736] Injury handover t+0.042: pelvis z 83.4 (capsule z 68.8) v (4, 38, -258), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.170] [t42736] Injury handover t+0.055: pelvis z 80.1 (capsule z 69.3) v (-0, 16, -243), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.184] [t42736] Injury handover t+0.069: pelvis z 76.8 (capsule z 72.3) v (1, 13, -238), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.198] [t42736] Injury handover t+0.083: pelvis z 73.6 (capsule z 75.1) v (6, 18, -231), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.212] [t42736] Injury handover t+0.097: pelvis z 70.5 (capsule z 77.9) v (7, 20, -218), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.226] [t42736] Injury handover t+0.111: pelvis z 68.6 (capsule z 80.7) v (7, 28, -95), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.240] [t42736] Injury handover t+0.125: pelvis z 68.2 (capsule z 80.6) v (-8, 1, -11), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.254] [t42736] Injury handover t+0.139: pelvis z 68.9 (capsule z 80.6) v (-16, -20, 67), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.268] [t42736] Injury handover t+0.152: pelvis z 70.3 (capsule z 80.6) v (-13, -23, 106), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.282] [t42736] Injury handover t+0.167: pelvis z 72.2 (capsule z 80.6) v (-13, -33, 134), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.296] [t42736] Injury handover t+0.181: pelvis z 73.3 (capsule z 80.5) v (9, 3, 67), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.309] [t42736] Injury handover t+0.194: pelvis z 73.9 (capsule z 80.5) v (28, 37, 35), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
```

'Injury: legs' / 'he is up' lines (verbatim):
```
```

## r10_vr_thigh_1

FAILED expects: 0

min pelvis_abs_z over the run: **-11108.3** (at record t+14.80 s)

Every 'Injury handover' line, t+0.000 to t+0.2 (verbatim):
```
[   24.913] [t28088] Injury handover: his pelvis had 15231 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   24.913] [t28088] Injury handover t+0.000: pelvis z 95.1 (capsule z 78.8) v (-12501, -8684, -547), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.924] [t28088] Injury handover: his pelvis had 3404 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   24.924] [t28088] Injury handover t+0.011: pelvis z -1.2 (capsule z 68.8) v (-2910, -1128, 1358), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.935] [t28088] Injury handover t+0.022: pelvis z -19.4 (capsule z 79.6) v (-1095, -702, -390), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.950] [t28088] Injury handover t+0.036: pelvis z -16.2 (capsule z 87.6) v (-1002, -134, -14), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.963] [t28088] Injury handover t+0.050: pelvis z -14.4 (capsule z 77.6) v (-258, -230, -66), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.977] [t28088] Injury handover t+0.064: pelvis z -10.5 (capsule z 81.4) v (-208, -180, -24), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   24.990] [t28088] Injury handover t+0.077: pelvis z -7.1 (capsule z 28.3) v (-220, -198, -35), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   25.005] [t28088] Injury handover t+0.092: pelvis z -8.7 (capsule z 71.7) v (-211, -209, -0), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   25.018] [t28088] Injury handover t+0.104: pelvis z -8.1 (capsule z 70.1) v (-157, -48, -1), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   25.032] [t28088] Injury handover t+0.119: pelvis z -7.7 (capsule z 70.6) v (-178, -17, -13), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   25.046] [t28088] Injury handover t+0.132: pelvis z -9.1 (capsule z 71.0) v (-229, -57, -17), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   25.060] [t28088] Injury handover t+0.147: pelvis z -7.9 (capsule z 69.7) v (-133, -20, -17), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   25.073] [t28088] Injury handover t+0.160: pelvis z -9.5 (capsule z 70.8) v (-112, -36, -9), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   25.088] [t28088] Injury handover t+0.174: pelvis z -10.3 (capsule z 69.2) v (-129, -63, -16), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   25.102] [t28088] Injury handover t+0.189: pelvis z -4.2 (capsule z 28.4) v (75, 8, 31), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[   24.913] [t28088] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.96, Leg R Tonus 0.96)
```

## r10_vr_thigh_2

FAILED expects: 0

min pelvis_abs_z over the run: **8.92823** (at record t+0.30 s)

Every 'Injury handover' line, t+0.000 to t+0.2 (verbatim):
```
[   54.982] [t28088] Injury handover: his pelvis had 30494 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   54.982] [t28088] Injury handover t+0.000: pelvis z 95.1 (capsule z 78.8) v (-17275, -25107, 1050), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   54.992] [t28088] Injury handover: his pelvis had 4841 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   54.992] [t28088] Injury handover t+0.011: pelvis z 15.6 (capsule z 68.7) v (-3275, -3564, -104), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   55.004] [t28088] Injury handover: his pelvis had 3443 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   55.004] [t28088] Injury handover t+0.023: pelvis z 30.0 (capsule z 73.9) v (-1584, -2987, 654), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   55.019] [t28088] Injury handover t+0.037: pelvis z 26.8 (capsule z 83.2) v (-93, 458, -629), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   55.032] [t28088] Injury handover t+0.050: pelvis z 28.1 (capsule z 80.8) v (304, -82, 213), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   55.046] [t28088] Injury handover t+0.065: pelvis z 37.8 (capsule z 80.9) v (-3, 29, 211), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   55.059] [t28088] Injury handover t+0.078: pelvis z 33.6 (capsule z 80.9) v (384, 169, 218), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   55.074] [t28088] Injury handover t+0.093: pelvis z 39.2 (capsule z 80.8) v (-781, -963, 306), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   55.087] [t28088] Injury handover t+0.105: pelvis z 37.5 (capsule z 80.7) v (-173, 119, 111), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   55.102] [t28088] Injury handover: his pelvis had 2729 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   55.102] [t28088] Injury handover t+0.121: pelvis z 19.4 (capsule z 80.8) v (-1278, -880, -2246), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   55.115] [t28088] Injury handover t+0.133: pelvis z 11.2 (capsule z 80.6) v (-352, 96, 103), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   55.130] [t28088] Injury handover t+0.148: pelvis z 9.7 (capsule z 80.6) v (-188, 36, 1), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   55.142] [t28088] Injury handover t+0.161: pelvis z 9.2 (capsule z 80.6) v (-69, 25, 38), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   55.157] [t28088] Injury handover t+0.175: pelvis z 8.9 (capsule z 80.6) v (-48, -19, 58), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   55.170] [t28088] Injury handover t+0.189: pelvis z 8.8 (capsule z 80.6) v (-64, 4, 73), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[   54.981] [t28088] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
```

## r10_vr_thigh_3

FAILED expects: 0

min pelvis_abs_z over the run: **3.22524** (at record t+0.30 s)

Every 'Injury handover' line, t+0.000 to t+0.2 (verbatim):
```
[   84.985] [t28088] Injury handover: his pelvis had 21234 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   84.985] [t28088] Injury handover t+0.000: pelvis z 95.1 (capsule z 78.8) v (-14535, -15470, 552), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   84.995] [t28088] Injury handover: his pelvis had 4611 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   84.995] [t28088] Injury handover t+0.010: pelvis z 7.5 (capsule z 68.7) v (-3174, -2522, 2198), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   85.007] [t28088] Injury handover t+0.022: pelvis z 11.0 (capsule z 81.0) v (-1021, 393, 71), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[   85.021] [t28088] Injury handover: his pelvis had 3254 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   85.021] [t28088] Injury handover t+0.036: pelvis z 1.8 (capsule z 81.5) v (-2990, -755, 1039), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   85.034] [t28088] Injury handover: his pelvis had 2214 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   85.034] [t28088] Injury handover t+0.049: pelvis z 17.4 (capsule z 80.5) v (-2130, -596, 100), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   85.048] [t28088] Injury handover: his pelvis had 1520 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   85.048] [t28088] Injury handover t+0.063: pelvis z 6.4 (capsule z 81.0) v (-1412, -553, 98), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   85.062] [t28088] Injury handover t+0.077: pelvis z 9.4 (capsule z 80.9) v (-824, -209, -114), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   85.076] [t28088] Injury handover t+0.091: pelvis z 10.7 (capsule z 80.7) v (-200, 26, -37), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   85.091] [t28088] Injury handover t+0.106: pelvis z 9.0 (capsule z 80.7) v (-133, 44, -41), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   85.103] [t28088] Injury handover t+0.119: pelvis z 8.7 (capsule z 80.6) v (-210, 66, -30), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   85.117] [t28088] Injury handover t+0.132: pelvis z 3.4 (capsule z 80.6) v (-250, -49, -96), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   85.131] [t28088] Injury handover t+0.146: pelvis z 4.3 (capsule z 80.6) v (-196, -78, -65), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   85.145] [t28088] Injury handover t+0.160: pelvis z 4.7 (capsule z 80.6) v (34, 195, 149), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   85.159] [t28088] Injury handover t+0.174: pelvis z 3.2 (capsule z 80.6) v (-114, -202, -57), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[   85.173] [t28088] Injury handover t+0.188: pelvis z 2.0 (capsule z 80.6) v (31, -122, -33), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[   84.985] [t28088] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.97, Leg R Tonus 0.97)
```

## r10_vr_thigh_4

FAILED expects: 0

min pelvis_abs_z over the run: **25.5504** (at record t+2.05 s)

Every 'Injury handover' line, t+0.000 to t+0.2 (verbatim):
```
[  114.984] [t28088] Injury handover: his pelvis had 35204 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  114.984] [t28088] Injury handover t+0.000: pelvis z 95.1 (capsule z 78.8) v (-17093, -30756, 1087), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[  114.993] [t28088] Injury handover: his pelvis had 2090 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  114.993] [t28088] Injury handover t+0.010: pelvis z 28.7 (capsule z 68.7) v (1654, -984, -816), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[  115.007] [t28088] Injury handover t+0.023: pelvis z 33.5 (capsule z 74.8) v (-464, -212, -647), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[  115.021] [t28088] Injury handover: his pelvis had 4176 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  115.021] [t28088] Injury handover t+0.037: pelvis z 28.7 (capsule z 75.2) v (-1007, -3847, -1276), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[  115.034] [t28088] Injury handover t+0.051: pelvis z 37.9 (capsule z 92.9) v (243, 102, 28), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[  115.048] [t28088] Injury handover t+0.065: pelvis z 36.0 (capsule z 91.3) v (711, -307, 219), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 0
[  115.062] [t28088] Injury handover t+0.078: pelvis z 37.5 (capsule z 80.8) v (-168, -963, 581), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[  115.076] [t28088] Injury handover t+0.092: pelvis z 30.5 (capsule z 80.8) v (332, 21, 77), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[  115.090] [t28088] Injury handover t+0.106: pelvis z 19.5 (capsule z 80.8) v (-212, 418, -1040), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[  115.104] [t28088] Injury handover t+0.120: pelvis z 24.9 (capsule z 80.8) v (-14, 204, -131), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[  115.117] [t28088] Injury handover t+0.133: pelvis z 17.8 (capsule z 80.8) v (-973, -166, -1118), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[  115.132] [t28088] Injury handover t+0.148: pelvis z 22.5 (capsule z 80.8) v (6, 50, -150), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[  115.145] [t28088] Injury handover t+0.161: pelvis z 34.3 (capsule z 80.7) v (-158, 281, 41), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[  115.159] [t28088] Injury handover t+0.176: pelvis z 39.0 (capsule z 80.9) v (-378, -67, 321), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
[  115.173] [t28088] Injury handover t+0.189: pelvis z 33.1 (capsule z 80.8) v (194, 64, -146), simulating pelvis 1 thigh_r 1 calf_r 1 foot_r 1, mesh collision 3 type 16, response WorldStatic 2 WorldDynamic 2 Pawn 0, Fallen 1
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[  114.984] [t28088] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.99, Leg R Tonus 0.99)
```

## r3_vr_leg_low1

FAILED expects: 0

'Injury: legs' / 'he is up' lines (verbatim):
```
```

## r3_vr_legs_low2

FAILED expects: 0

'Injury: legs' / 'he is up' lines (verbatim):
```
```

## r6_vr_calf_cut_1

FAILED expects: 0

'Injury handover:' speed-fix lines (verbatim):
```
[   24.182] [t47900] Injury handover: his pelvis had 20348 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   24.192] [t47900] Injury handover: his pelvis had 14739 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   24.203] [t47900] Injury handover: his pelvis had 18133 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   24.216] [t47900] Injury handover: his pelvis had 4733 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   24.230] [t47900] Injury handover: his pelvis had 4457 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   24.244] [t47900] Injury handover: his pelvis had 5245 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   24.258] [t47900] Injury handover: his pelvis had 3823 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   24.271] [t47900] Injury handover: his pelvis had 1725 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[   24.182] [t47900] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.97, Leg R Tonus 0.97)
```

## r6_vr_calf_cut_2

FAILED expects: 0

'Injury handover:' speed-fix lines (verbatim):
```
[   83.172] [t47900] Injury handover: his pelvis had 52939 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   83.181] [t47900] Injury handover: his pelvis had 20498 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   83.194] [t47900] Injury handover: his pelvis had 21647 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   83.208] [t47900] Injury handover: his pelvis had 9651 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   83.222] [t47900] Injury handover: his pelvis had 2697 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   83.235] [t47900] Injury handover: his pelvis had 1539 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[   83.172] [t47900] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.99, Leg R Tonus 0.99)
```

## r6_vr_calf_cut_3

FAILED expects: 0

'Injury handover:' speed-fix lines (verbatim):
```
[  142.175] [t47900] Injury handover: his pelvis had 38642 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  142.186] [t47900] Injury handover: his pelvis had 5945 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  142.198] [t47900] Injury handover: his pelvis had 3943 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  142.212] [t47900] Injury handover: his pelvis had 11874 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  142.226] [t47900] Injury handover: his pelvis had 4094 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  142.240] [t47900] Injury handover: his pelvis had 3098 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  142.267] [t47900] Injury handover: his pelvis had 1757 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  142.309] [t47900] Injury handover: his pelvis had 1546 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  142.323] [t47900] Injury handover: his pelvis had 1553 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  142.337] [t47900] Injury handover: his pelvis had 1707 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[  142.175] [t47900] Injury: legs give way (right leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
```

## r6_vr_thigh_cut_1

FAILED expects: 31
```
[  217.633] [t47900] EXPECT FAIL: head_z >= -100000 (is -118364) - record t+16 s: head_z
[  217.647] [t47900] EXPECT FAIL: pelvis_z >= -100000 (is -118593) - record t+16 s: pelvis_z
[  219.633] [t47900] EXPECT FAIL: head_z >= -100000 (is -151375) - record t+18 s: head_z
[  219.647] [t47900] EXPECT FAIL: pelvis_z >= -100000 (is -151597) - record t+18 s: pelvis_z
[  221.633] [t47900] EXPECT FAIL: head_z >= -100000 (is -184394) - record t+20 s: head_z
[  221.647] [t47900] EXPECT FAIL: pelvis_z >= -100000 (is -184662) - record t+20 s: pelvis_z
[  223.634] [t47900] EXPECT FAIL: head_z >= -100000 (is -220617) - record t+22 s: head_z
[  223.647] [t47900] EXPECT FAIL: pelvis_z >= -100000 (is -220898) - record t+22 s: pelvis_z
[  225.633] [t47900] EXPECT FAIL: head_z >= -100000 (is -260074) - record t+24 s: head_z
[  225.647] [t47900] EXPECT FAIL: pelvis_z >= -100000 (is -260343) - record t+24 s: pelvis_z
[  227.633] [t47900] EXPECT FAIL: head_z >= -100000 (is -302674) - record t+26 s: head_z
[  227.647] [t47900] EXPECT FAIL: pelvis_z >= -100000 (is -302950) - record t+26 s: pelvis_z
[  229.633] [t47900] EXPECT FAIL: head_z >= -100000 (is -348370) - record t+28 s: head_z
[  229.647] [t47900] EXPECT FAIL: pelvis_z >= -100000 (is -348673) - record t+28 s: pelvis_z
[  231.634] [t47900] EXPECT FAIL: head_z >= -100000 (is -397104) - record t+30 s: head_z
[  231.647] [t47900] EXPECT FAIL: pelvis_z >= -100000 (is -397446) - record t+30 s: pelvis_z
[  233.633] [t47900] EXPECT FAIL: head_z >= -100000 (is -448833) - record t+32 s: head_z
[  233.647] [t47900] EXPECT FAIL: pelvis_z >= -100000 (is -449219) - record t+32 s: pelvis_z
[  235.633] [t47900] EXPECT FAIL: head_z >= -100000 (is -503502) - record t+34 s: head_z
[  235.647] [t47900] EXPECT FAIL: pelvis_z >= -100000 (is -503934) - record t+34 s: pelvis_z
[  237.633] [t47900] EXPECT FAIL: head_z >= -100000 (is -561069) - record t+36 s: head_z
[  237.647] [t47900] EXPECT FAIL: pelvis_z >= -100000 (is -561527) - record t+36 s: pelvis_z
[  239.634] [t47900] EXPECT FAIL: head_z >= -100000 (is -621476) - record t+38 s: head_z
[  239.647] [t47900] EXPECT FAIL: pelvis_z >= -100000 (is -621942) - record t+38 s: pelvis_z
[  241.633] [t47900] EXPECT FAIL: head_z >= -100000 (is -684672) - record t+40 s: head_z
[  241.647] [t47900] EXPECT FAIL: pelvis_z >= -100000 (is -685127) - record t+40 s: pelvis_z
[  243.634] [t47900] EXPECT FAIL: head_z >= -100000 (is -750593) - record t+42 s: head_z
[  243.647] [t47900] EXPECT FAIL: pelvis_z >= -100000 (is -751038) - record t+42 s: pelvis_z
[  245.370] [t47900] EXPECT FAIL: var:Fallen = 1 (is 0) - still down at t+44 like flat
[  245.634] [t47900] EXPECT FAIL: head_z >= -100000 (is -819176) - record t+44 s: head_z
[  245.647] [t47900] EXPECT FAIL: pelvis_z >= -100000 (is -819629) - record t+44 s: pelvis_z
```

'Injury handover:' speed-fix lines (verbatim):
```
[  201.172] [t47900] Injury handover: his pelvis had 33974 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  201.183] [t47900] Injury handover: his pelvis had 6832 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[  201.172] [t47900] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.96, Leg R Tonus 0.96)
```

## r6_vr_thigh_cut_1-fresh

FAILED expects: 0

'Injury handover:' speed-fix lines (verbatim):
```
[   23.191] [t02248] Injury handover: his pelvis had 36348 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[   23.283] [t02248] Injury handover: his pelvis had 1729 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[   23.191] [t02248] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.97, Leg R Tonus 0.97)
```

## r6_vr_thigh_cut_2

FAILED expects: 0

'Injury handover:' speed-fix lines (verbatim):
```
[  272.156] [t47900] Injury handover: his pelvis had 36458 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  272.166] [t47900] Injury handover: his pelvis had 6208 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  272.193] [t47900] Injury handover: his pelvis had 2787 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[  272.156] [t47900] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
```

## r6_vr_thigh_cut_3

FAILED expects: 0

'Injury handover:' speed-fix lines (verbatim):
```
[  331.174] [t47900] Injury handover: his pelvis had 14577 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
[  331.184] [t47900] Injury handover: his pelvis had 2080 cm/s from the posed (kinematic) body: every body set to his capsule's (0, 0, 0)
```

'Injury: legs' / 'he is up' lines (verbatim):
```
[  331.174] [t47900] Injury: legs give way (left leg cut off ): the game's body takes over until it has him up again (Fallen 0, Leg L Tonus 0.98, Leg R Tonus 0.98)
```
