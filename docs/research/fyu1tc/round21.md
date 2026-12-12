# fyu1tc round 21: why the VR forearm/foot copy drops - per-tick trace of the game's hold (no install)

Built commit **21289fb1**, main.dll SHA1 570FA6F864B03DF4896B8007B3B0A66247C02C73 (test only). The installed dll is still 617F3CC7; nothing was installed. All 8 cases passed their checks at 69.6-72 fps. Half Sword was not running. Raw results: HSVR-Private\fyu1tc\round-21\.

## Answers

**1. The VR hold does act at first, then stops at a fixed time. It does not break from force.**
- In all five VR cases (3 forearm, 2 foot) the force reading freezes at **t+0.230-0.232 s** after Delayed, and never changes after that.
- The frozen values differ: lin 797, 818, 966, 958, 1099/1100. A force limit would trip at one level, at different times. Here the time is the same and the level differs.
- **With `hsvr.cut_hold_unbreakable 1` it is the same.** The log confirms `Cut hold: NODE_AddPhysicsConstraintComponent-61 made unbreakable (test)`, yet the freeze still comes at t+0.232 (arm, lin 1099) and t+0.232 (foot, lin 958). The copy still drops: arm 155-177 cm, foot 57-58 cm.
- So it is **not** a linear/angular break. Something takes the hold out of the physics at about 0.23 s while `broken` stays 0.
- **Not found yet: what does this at 0.23 s.** No mod line in the log marks it. Around the freeze in r21_vr_arm_cut_unbreakable_1 there are only the usual Hold/Grip/Pose lines, and nothing about the copy or the constraint.
- Before the freeze the hold does hold:
  - The VR foot copy sits steady 10.7-11.1 cm from his foot body, up at z 23, with force lin ~307-333.
  - After the freeze it falls to z 5-7 within 0.03 s.
- In flat no freeze happens: the force keeps changing through 0.5 s (foot lin 6-32, arm lin 13-78), and both cases hang (arm 21-23 cm, foot 32-35 cm from the stump to the end).

**2. Unbreakable does not keep the copy at the stump.** See 1. The forearm ends 155-177 cm away, the same as without it (157-197 cm), and the foot 57-58 cm (same as 57-58 cm).

**3. His stump body in those ticks:**
- It is kinematic and its **reported speed is high while it hardly moves**.
- Forearm: 350-540 cm/s in the first 0.2 s, then 890 cm/s at the freeze tick, falling to 166 cm/s by 0.5 s. Its position moves about 1 cm a tick (z 127 to 115 in 0.23 s, about 50 cm/s).
- Foot: 44-67 cm/s, then 117 cm/s at the freeze tick, with its position **fixed** at (919 921 14) the whole time.
- In flat the same bodies read 15-62 cm/s (arm) and 0-4 cm/s (foot), and the two bodies keep a fixed gap every tick: arm **0.1 cm**, foot **6.0 cm**. In VR the gap opens in the first tick: arm 0.1 to 6-15 cm, foot 6.0 to 9.3-11 cm.
- So in VR the posed stump body carries a velocity that is not its motion: the kinematic target speed, not a real jerk of the arm.
- The hold pulls the copy along with that velocity: the copy's speed equals his to within 3 cm/s each tick in the arm case. The hold also never closes the gap the way it does in flat.
- The jump at t+0.23 (his speed 890 / 117, then the frozen force) coincides with the hold stopping.

## Side by side, every ~0.1 s to 0.5 s (force lin/ang; broken; his body speed; copy body speed; cm apart)

| case | t+0.00 | t+0.10 | t+0.20 | t+0.23 | t+0.30 | t+0.40 | t+0.50 |
|---|---|---|---|---|---|---|---|
| r21_flat_arm_cut | 0/0, b0; 4 / 0; 0.2 | 17/97, b0; 46 / 46; 0.1 | 19/86, b0; 50 / 49; 0.1 | 17/101, b0; 52 / 52; 0.1 | 16/81, b0; 60 / 60; 0.1 | 15/69, b0; 60 / 60; 0.1 | 16/76, b0; 15 / 15; 0.1 |
| r21_vr_arm_cut_1 | 0/0, b0; 539 / 0; 0.1 | 77/105, b0; 394 / 396; 14.9 | 25/209, b0; 347 / 350; 12.7 | 1100/1935, b0; 878 / 268; 8.0 | 1100/1935, b0; 592 / 230; 10.9 | 1100/1935, b0; 314 / 223; 31.2 | 1100/1935, b0; 164 / 282; 54.2 |
| r21_vr_arm_cut_2 | 0/0, b0; 564 / 0; 0.1 | 51/241, b0; 204 / 207; 11.2 | 40/172, b0; 167 / 169; 8.3 | 797/3790, b0; 583 / 287; 3.7 | 797/3790, b0; 423 / 223; 17.0 | 797/3790, b0; 397 / 269; 38.7 | 797/3790, b0; 301 / 354; 65.4 |
| r21_vr_arm_cut_unbreakable_1 | 0/0, b0; 538 / 0; 0.1 | 61/194, b0; 412 / 415; 14.8 | 56/538, b0; 369 / 370; 12.8 | 1099/1806, b0; 890 / 269; 7.8 | 1099/1806, b0; 574 / 222; 10.7 | 1099/1806, b0; 322 / 212; 29.6 | 1099/1806, b0; 166 / 270; 51.2 |
| r21_vr_arm_cut_unbreakable_2 | 0/0, b0; 539 / 0; 0.1 | 41/550, b0; 268 / 272; 14.4 | 69/657, b0; 210 / 210; 10.1 | 818/5490, b0; 532 / 296; 5.4 | 818/5490, b0; 409 / 284; 14.2 | 818/5490, b0; 192 / 288; 41.2 | 818/5490, b0; 157 / 349; 71.3 |
| r21_flat_foot_cut | 0/0, b0; 1 / 0; 6.0 | 7/49, b0; 1 / 0; 6.0 | 9/78, b0; 1 / 0; 6.0 | 6/57, b0; 1 / 1; 6.0 | 7/69, b0; 1 / 1; 6.0 | 7/74, b0; 1 / 1; 6.0 | 7/76, b0; 0 / 0; 6.0 |
| r21_vr_foot_cut | 0/0, b0; 67 / 0; 6.0 | 307/1698, b0; 54 / 37; 10.8 | 307/1684, b0; 57 / 36; 10.7 | 966/180, b0; 117 / 465; 6.2 | 966/180, b0; 64 / 56; 9.7 | 966/180, b0; 68 / 56; 13.7 | 966/180, b0; 73 / 6; 15.1 |
| r21_vrunb_foot_cut | 0/0, b0; 65 / 0; 6.0 | 285/1590, b0; 58 / 37; 10.7 | 289/1596, b0; 62 / 38; 10.6 | 958/251, b0; 152 / 460; 6.1 | 958/251, b0; 68 / 38; 9.6 | 958/251, b0; 73 / 21; 11.7 | 958/251, b0; 78 / 24; 12.7 |

## Cut watch: copy Spawn Bone distance from his stump, about every 0.5 s

| case | distances (cm) |
|---|---|
| r21_flat_arm_cut | 21, 23, 23, 23, 23 |
| r21_vr_arm_cut_1 | 24, 95, 151, 155, 157 |
| r21_vr_arm_cut_2 | 24, 81, 194, 196, 197 |
| r21_vr_arm_cut_unbreakable_1 | 24, 91, 155, 156, 157 |
| r21_vr_arm_cut_unbreakable_2 | 24, 112, 169, 175, 177 |
| r21_flat_foot_cut | 32, 34, 34, 34, 34, 34, 32, 35, 33 |
| r21_vr_foot_cut | 37, 57, 57, 58, 58, 58, 57, 57, 57 |
| r21_vrunb_foot_cut | 37, 57, 58, 58, 58, 58, 58, 57, 57 |

## r21_flat_arm_cut: Cut hold lines t+0 to t+0.3 (verbatim)
```
[   24.375] [t47100] Cut hold t+0.000: force lin 0 ang 0, broken 0, lowerarm_l bodies his (1033 706 77) 4 cm/s copy (1033 706 77) 0 cm/s, 0.2 cm apart
[   24.384] [t47100] Cut hold t+0.010: force lin 78 ang 321, broken 0, lowerarm_l bodies his (1033 706 77) 23 cm/s copy (1033 706 77) 25 cm/s, 0.1 cm apart
[   24.398] [t47100] Cut hold t+0.024: force lin 25 ang 400, broken 0, lowerarm_l bodies his (1033 706 77) 30 cm/s copy (1033 706 77) 30 cm/s, 0.1 cm apart
[   24.412] [t47100] Cut hold t+0.038: force lin 21 ang 69, broken 0, lowerarm_l bodies his (1033 707 77) 35 cm/s copy (1033 707 77) 35 cm/s, 0.1 cm apart
[   24.426] [t47100] Cut hold t+0.052: force lin 17 ang 76, broken 0, lowerarm_l bodies his (1033 707 77) 38 cm/s copy (1033 707 77) 39 cm/s, 0.1 cm apart
[   24.440] [t47100] Cut hold t+0.066: force lin 17 ang 91, broken 0, lowerarm_l bodies his (1033 708 76) 41 cm/s copy (1033 708 76) 41 cm/s, 0.1 cm apart
[   24.453] [t47100] Cut hold t+0.079: force lin 18 ang 95, broken 0, lowerarm_l bodies his (1032 708 76) 43 cm/s copy (1032 708 76) 43 cm/s, 0.1 cm apart
[   24.468] [t47100] Cut hold t+0.094: force lin 17 ang 97, broken 0, lowerarm_l bodies his (1032 709 76) 46 cm/s copy (1032 709 76) 46 cm/s, 0.1 cm apart
[   24.481] [t47100] Cut hold t+0.107: force lin 17 ang 102, broken 0, lowerarm_l bodies his (1032 709 76) 49 cm/s copy (1032 709 76) 49 cm/s, 0.1 cm apart
[   24.495] [t47100] Cut hold t+0.121: force lin 18 ang 105, broken 0, lowerarm_l bodies his (1031 710 76) 52 cm/s copy (1031 710 76) 52 cm/s, 0.1 cm apart
[   24.509] [t47100] Cut hold t+0.134: force lin 17 ang 109, broken 0, lowerarm_l bodies his (1031 710 76) 54 cm/s copy (1031 710 76) 54 cm/s, 0.1 cm apart
[   24.523] [t47100] Cut hold t+0.149: force lin 18 ang 111, broken 0, lowerarm_l bodies his (1031 711 76) 56 cm/s copy (1030 711 76) 56 cm/s, 0.1 cm apart
[   24.537] [t47100] Cut hold t+0.162: force lin 17 ang 112, broken 0, lowerarm_l bodies his (1030 712 76) 58 cm/s copy (1030 712 76) 58 cm/s, 0.1 cm apart
[   24.551] [t47100] Cut hold t+0.177: force lin 17 ang 95, broken 0, lowerarm_l bodies his (1030 712 76) 58 cm/s copy (1029 712 76) 58 cm/s, 0.1 cm apart
[   24.564] [t47100] Cut hold t+0.190: force lin 20 ang 124, broken 0, lowerarm_l bodies his (1029 713 76) 53 cm/s copy (1029 713 76) 53 cm/s, 0.1 cm apart
[   24.578] [t47100] Cut hold t+0.204: force lin 19 ang 86, broken 0, lowerarm_l bodies his (1029 714 76) 50 cm/s copy (1029 714 76) 49 cm/s, 0.1 cm apart
[   24.592] [t47100] Cut hold t+0.218: force lin 18 ang 105, broken 0, lowerarm_l bodies his (1029 714 76) 50 cm/s copy (1028 714 76) 50 cm/s, 0.1 cm apart
[   24.606] [t47100] Cut hold t+0.232: force lin 17 ang 101, broken 0, lowerarm_l bodies his (1028 715 76) 52 cm/s copy (1028 715 76) 52 cm/s, 0.1 cm apart
[   24.620] [t47100] Cut hold t+0.246: force lin 17 ang 96, broken 0, lowerarm_l bodies his (1028 715 76) 54 cm/s copy (1028 715 76) 54 cm/s, 0.1 cm apart
[   24.634] [t47100] Cut hold t+0.260: force lin 17 ang 92, broken 0, lowerarm_l bodies his (1027 716 77) 55 cm/s copy (1027 716 77) 55 cm/s, 0.1 cm apart
[   24.648] [t47100] Cut hold t+0.273: force lin 16 ang 88, broken 0, lowerarm_l bodies his (1027 717 77) 57 cm/s copy (1027 717 77) 57 cm/s, 0.1 cm apart
[   24.663] [t47100] Cut hold t+0.289: force lin 16 ang 84, broken 0, lowerarm_l bodies his (1026 717 77) 59 cm/s copy (1026 717 77) 59 cm/s, 0.1 cm apart
```

## r21_vr_arm_cut_1: Cut hold lines t+0 to t+0.3 (verbatim)
```
[   24.234] [t05652] Cut hold t+0.000: force lin 0 ang 0, broken 0, lowerarm_l bodies his (932 959 126) 539 cm/s copy (932 959 126) 0 cm/s, 0.1 cm apart
[   24.244] [t05652] Cut hold t+0.010: force lin 159 ang 690, broken 0, lowerarm_l bodies his (932 959 126) 354 cm/s copy (930 955 121) 357 cm/s, 6.3 cm apart
[   24.256] [t05652] Cut hold t+0.023: force lin 166 ang 722, broken 0, lowerarm_l bodies his (932 959 126) 370 cm/s copy (929 953 119) 372 cm/s, 9.6 cm apart
[   24.271] [t05652] Cut hold t+0.038: force lin 69 ang 218, broken 0, lowerarm_l bodies his (932 959 126) 409 cm/s copy (928 952 116) 413 cm/s, 12.3 cm apart
[   24.284] [t05652] Cut hold t+0.050: force lin 257 ang 658, broken 0, lowerarm_l bodies his (932 959 125) 476 cm/s copy (928 951 115) 474 cm/s, 13.3 cm apart
[   24.299] [t05652] Cut hold t+0.066: force lin 268 ang 641, broken 0, lowerarm_l bodies his (932 959 125) 493 cm/s copy (928 950 114) 490 cm/s, 14.0 cm apart
[   24.312] [t05652] Cut hold t+0.078: force lin 264 ang 510, broken 0, lowerarm_l bodies his (932 959 124) 464 cm/s copy (928 950 114) 459 cm/s, 13.9 cm apart
[   24.326] [t05652] Cut hold t+0.092: force lin 65 ang 190, broken 0, lowerarm_l bodies his (932 959 124) 432 cm/s copy (928 950 112) 434 cm/s, 15.1 cm apart
[   24.339] [t05652] Cut hold t+0.106: force lin 77 ang 105, broken 0, lowerarm_l bodies his (932 958 123) 394 cm/s copy (928 949 112) 396 cm/s, 14.9 cm apart
[   24.354] [t05652] Cut hold t+0.120: force lin 57 ang 143, broken 0, lowerarm_l bodies his (932 958 122) 352 cm/s copy (928 949 112) 355 cm/s, 14.6 cm apart
[   24.367] [t05652] Cut hold t+0.133: force lin 59 ang 175, broken 0, lowerarm_l bodies his (932 958 122) 371 cm/s copy (928 949 111) 374 cm/s, 14.2 cm apart
[   24.381] [t05652] Cut hold t+0.147: force lin 50 ang 230, broken 0, lowerarm_l bodies his (932 958 121) 383 cm/s copy (928 949 110) 385 cm/s, 14.3 cm apart
[   24.395] [t05652] Cut hold t+0.162: force lin 53 ang 179, broken 0, lowerarm_l bodies his (932 957 120) 351 cm/s copy (928 949 110) 354 cm/s, 13.9 cm apart
[   24.408] [t05652] Cut hold t+0.175: force lin 48 ang 267, broken 0, lowerarm_l bodies his (931 957 119) 366 cm/s copy (928 949 109) 368 cm/s, 13.6 cm apart
[   24.422] [t05652] Cut hold t+0.189: force lin 44 ang 198, broken 0, lowerarm_l bodies his (931 957 118) 323 cm/s copy (929 949 109) 325 cm/s, 13.0 cm apart
[   24.436] [t05652] Cut hold t+0.203: force lin 25 ang 209, broken 0, lowerarm_l bodies his (931 958 117) 347 cm/s copy (929 949 108) 350 cm/s, 12.7 cm apart
[   24.450] [t05652] Cut hold t+0.217: force lin 33 ang 242, broken 0, lowerarm_l bodies his (931 958 116) 369 cm/s copy (929 949 107) 372 cm/s, 12.5 cm apart
[   24.464] [t05652] Cut hold t+0.231: force lin 1100 ang 1935, broken 0, lowerarm_l bodies his (931 958 115) 878 cm/s copy (930 952 109) 268 cm/s, 8.0 cm apart
[   24.478] [t05652] Cut hold t+0.245: force lin 1100 ang 1935, broken 0, lowerarm_l bodies his (930 958 113) 761 cm/s copy (930 956 110) 255 cm/s, 3.8 cm apart
[   24.492] [t05652] Cut hold t+0.258: force lin 1100 ang 1935, broken 0, lowerarm_l bodies his (929 958 112) 733 cm/s copy (930 959 111) 244 cm/s, 2.0 cm apart
[   24.507] [t05652] Cut hold t+0.274: force lin 1100 ang 1935, broken 0, lowerarm_l bodies his (929 958 110) 740 cm/s copy (930 962 111) 236 cm/s, 4.8 cm apart
[   24.520] [t05652] Cut hold t+0.286: force lin 1100 ang 1935, broken 0, lowerarm_l bodies his (928 958 108) 673 cm/s copy (930 966 110) 232 cm/s, 7.8 cm apart
[   24.533] [t05652] Cut hold t+0.300: force lin 1100 ang 1935, broken 0, lowerarm_l bodies his (928 958 107) 592 cm/s copy (930 969 109) 230 cm/s, 10.9 cm apart
```

## r21_vr_arm_cut_2: Cut hold lines t+0 to t+0.3 (verbatim)
```
[   24.478] [t13376] Cut hold t+0.000: force lin 0 ang 0, broken 0, lowerarm_l bodies his (452 442 132) 564 cm/s copy (452 442 132) 0 cm/s, 0.1 cm apart
[   24.488] [t13376] Cut hold t+0.010: force lin 212 ang 1215, broken 0, lowerarm_l bodies his (452 442 132) 390 cm/s copy (455 447 127) 395 cm/s, 8.0 cm apart
[   24.500] [t13376] Cut hold t+0.022: force lin 159 ang 622, broken 0, lowerarm_l bodies his (451 441 134) 397 cm/s copy (455 448 124) 402 cm/s, 13.5 cm apart
[   24.514] [t13376] Cut hold t+0.036: force lin 84 ang 1041, broken 0, lowerarm_l bodies his (451 441 135) 314 cm/s copy (454 447 125) 310 cm/s, 11.8 cm apart
[   24.528] [t13376] Cut hold t+0.050: force lin 39 ang 1117, broken 0, lowerarm_l bodies his (451 441 136) 192 cm/s copy (454 447 127) 192 cm/s, 11.2 cm apart
[   24.542] [t13376] Cut hold t+0.064: force lin 48 ang 299, broken 0, lowerarm_l bodies his (451 441 136) 168 cm/s copy (454 448 128) 171 cm/s, 10.9 cm apart
[   24.556] [t13376] Cut hold t+0.078: force lin 50 ang 210, broken 0, lowerarm_l bodies his (451 440 136) 185 cm/s copy (453 449 129) 190 cm/s, 11.0 cm apart
[   24.569] [t13376] Cut hold t+0.091: force lin 53 ang 220, broken 0, lowerarm_l bodies his (451 440 136) 197 cm/s copy (453 449 130) 200 cm/s, 11.2 cm apart
[   24.584] [t13376] Cut hold t+0.106: force lin 51 ang 241, broken 0, lowerarm_l bodies his (451 440 136) 204 cm/s copy (453 450 130) 207 cm/s, 11.2 cm apart
[   24.598] [t13376] Cut hold t+0.120: force lin 47 ang 252, broken 0, lowerarm_l bodies his (451 440 135) 209 cm/s copy (452 450 129) 212 cm/s, 11.1 cm apart
[   24.612] [t13376] Cut hold t+0.134: force lin 43 ang 285, broken 0, lowerarm_l bodies his (451 440 135) 173 cm/s copy (452 449 129) 176 cm/s, 10.6 cm apart
[   24.625] [t13376] Cut hold t+0.147: force lin 42 ang 277, broken 0, lowerarm_l bodies his (451 440 134) 186 cm/s copy (452 449 129) 189 cm/s, 10.0 cm apart
[   24.639] [t13376] Cut hold t+0.161: force lin 45 ang 264, broken 0, lowerarm_l bodies his (452 440 133) 193 cm/s copy (452 449 129) 196 cm/s, 9.5 cm apart
[   24.654] [t13376] Cut hold t+0.176: force lin 44 ang 299, broken 0, lowerarm_l bodies his (452 440 132) 201 cm/s copy (453 448 128) 203 cm/s, 9.2 cm apart
[   24.667] [t13376] Cut hold t+0.189: force lin 45 ang 284, broken 0, lowerarm_l bodies his (452 440 131) 201 cm/s copy (453 448 127) 204 cm/s, 8.9 cm apart
[   24.681] [t13376] Cut hold t+0.203: force lin 40 ang 172, broken 0, lowerarm_l bodies his (453 439 130) 167 cm/s copy (453 447 127) 169 cm/s, 8.3 cm apart
[   24.694] [t13376] Cut hold t+0.216: force lin 40 ang 153, broken 0, lowerarm_l bodies his (454 439 129) 179 cm/s copy (454 446 126) 182 cm/s, 7.8 cm apart
[   24.709] [t13376] Cut hold t+0.230: force lin 797 ang 3790, broken 0, lowerarm_l bodies his (454 439 128) 583 cm/s copy (455 443 127) 287 cm/s, 3.7 cm apart
[   24.722] [t13376] Cut hold t+0.244: force lin 797 ang 3790, broken 0, lowerarm_l bodies his (455 439 126) 505 cm/s copy (456 439 128) 276 cm/s, 1.7 cm apart
[   24.736] [t13376] Cut hold t+0.258: force lin 797 ang 3790, broken 0, lowerarm_l bodies his (455 439 124) 461 cm/s copy (457 435 128) 262 cm/s, 5.4 cm apart
[   24.751] [t13376] Cut hold t+0.273: force lin 797 ang 3790, broken 0, lowerarm_l bodies his (456 439 122) 432 cm/s copy (459 432 128) 246 cm/s, 9.4 cm apart
[   24.765] [t13376] Cut hold t+0.287: force lin 797 ang 3790, broken 0, lowerarm_l bodies his (456 439 120) 414 cm/s copy (460 429 128) 232 cm/s, 13.3 cm apart
[   24.778] [t13376] Cut hold t+0.300: force lin 797 ang 3790, broken 0, lowerarm_l bodies his (457 440 118) 423 cm/s copy (462 427 127) 223 cm/s, 17.0 cm apart
```

## r21_vr_arm_cut_unbreakable_1: Cut hold lines t+0 to t+0.3 (verbatim)
```
[   24.257] [t38916] Cut hold: NODE_AddPhysicsConstraintComponent-61 made unbreakable (test)
[   24.257] [t38916] Cut hold t+0.000: force lin 0 ang 0, broken 0, lowerarm_l bodies his (931 960 127) 538 cm/s copy (931 960 127) 0 cm/s, 0.1 cm apart
[   24.268] [t38916] Cut hold t+0.011: force lin 163 ang 743, broken 0, lowerarm_l bodies his (931 960 126) 357 cm/s copy (929 956 122) 360 cm/s, 6.3 cm apart
[   24.280] [t38916] Cut hold t+0.023: force lin 166 ang 728, broken 0, lowerarm_l bodies his (931 960 126) 373 cm/s copy (928 954 119) 374 cm/s, 9.7 cm apart
[   24.295] [t38916] Cut hold t+0.038: force lin 68 ang 222, broken 0, lowerarm_l bodies his (931 960 126) 411 cm/s copy (927 952 117) 414 cm/s, 12.4 cm apart
[   24.308] [t38916] Cut hold t+0.051: force lin 63 ang 368, broken 0, lowerarm_l bodies his (931 960 126) 425 cm/s copy (927 951 115) 425 cm/s, 14.0 cm apart
[   24.323] [t38916] Cut hold t+0.066: force lin 64 ang 354, broken 0, lowerarm_l bodies his (931 959 125) 402 cm/s copy (927 951 114) 402 cm/s, 14.8 cm apart
[   24.336] [t38916] Cut hold t+0.079: force lin 259 ang 542, broken 0, lowerarm_l bodies his (931 959 125) 468 cm/s copy (927 950 114) 465 cm/s, 14.6 cm apart
[   24.350] [t38916] Cut hold t+0.093: force lin 237 ang 480, broken 0, lowerarm_l bodies his (931 959 124) 443 cm/s copy (927 950 113) 440 cm/s, 14.3 cm apart
[   24.364] [t38916] Cut hold t+0.107: force lin 61 ang 194, broken 0, lowerarm_l bodies his (931 959 124) 412 cm/s copy (927 950 112) 415 cm/s, 14.8 cm apart
[   24.378] [t38916] Cut hold t+0.121: force lin 76 ang 103, broken 0, lowerarm_l bodies his (930 959 123) 377 cm/s copy (927 950 112) 380 cm/s, 14.5 cm apart
[   24.391] [t38916] Cut hold t+0.134: force lin 64 ang 150, broken 0, lowerarm_l bodies his (930 958 122) 392 cm/s copy (927 950 111) 395 cm/s, 14.3 cm apart
[   24.406] [t38916] Cut hold t+0.149: force lin 53 ang 130, broken 0, lowerarm_l bodies his (930 958 121) 366 cm/s copy (927 949 111) 369 cm/s, 13.9 cm apart
[   24.419] [t38916] Cut hold t+0.162: force lin 57 ang 200, broken 0, lowerarm_l bodies his (930 958 120) 382 cm/s copy (928 949 110) 385 cm/s, 13.6 cm apart
[   24.433] [t38916] Cut hold t+0.176: force lin 52 ang 189, broken 0, lowerarm_l bodies his (930 958 119) 338 cm/s copy (928 949 110) 340 cm/s, 13.2 cm apart
[   24.447] [t38916] Cut hold t+0.190: force lin 45 ang 226, broken 0, lowerarm_l bodies his (930 958 119) 358 cm/s copy (928 949 109) 360 cm/s, 13.0 cm apart
[   24.461] [t38916] Cut hold t+0.204: force lin 56 ang 538, broken 0, lowerarm_l bodies his (930 958 117) 369 cm/s copy (928 949 108) 370 cm/s, 12.8 cm apart
[   24.475] [t38916] Cut hold t+0.218: force lin 27 ang 208, broken 0, lowerarm_l bodies his (930 958 116) 357 cm/s copy (929 950 107) 359 cm/s, 12.4 cm apart
[   24.489] [t38916] Cut hold t+0.232: force lin 1099 ang 1806, broken 0, lowerarm_l bodies his (930 958 115) 890 cm/s copy (929 953 110) 269 cm/s, 7.8 cm apart
[   24.502] [t38916] Cut hold t+0.245: force lin 1099 ang 1806, broken 0, lowerarm_l bodies his (929 958 114) 771 cm/s copy (929 956 111) 254 cm/s, 3.5 cm apart
[   24.516] [t38916] Cut hold t+0.259: force lin 1099 ang 1806, broken 0, lowerarm_l bodies his (929 958 112) 740 cm/s copy (929 959 112) 240 cm/s, 1.6 cm apart
[   24.531] [t38916] Cut hold t+0.274: force lin 1099 ang 1806, broken 0, lowerarm_l bodies his (928 958 111) 650 cm/s copy (929 962 112) 231 cm/s, 4.7 cm apart
[   24.544] [t38916] Cut hold t+0.287: force lin 1099 ang 1806, broken 0, lowerarm_l bodies his (927 958 109) 645 cm/s copy (929 966 111) 225 cm/s, 7.8 cm apart
```

## r21_vr_arm_cut_unbreakable_2: Cut hold lines t+0 to t+0.3 (verbatim)
```
[   24.218] [t53712] Cut hold: NODE_AddPhysicsConstraintComponent-61 made unbreakable (test)
[   24.218] [t53712] Cut hold t+0.000: force lin 0 ang 0, broken 0, lowerarm_l bodies his (976 481 126) 539 cm/s copy (976 481 126) 0 cm/s, 0.1 cm apart
[   24.227] [t53712] Cut hold t+0.009: force lin 155 ang 671, broken 0, lowerarm_l bodies his (976 482 125) 358 cm/s copy (972 483 121) 359 cm/s, 5.4 cm apart
[   24.241] [t53712] Cut hold t+0.023: force lin 214 ang 705, broken 0, lowerarm_l bodies his (976 482 125) 382 cm/s copy (968 486 118) 382 cm/s, 10.4 cm apart
[   24.255] [t53712] Cut hold t+0.038: force lin 95 ang 662, broken 0, lowerarm_l bodies his (975 483 124) 435 cm/s copy (965 488 116) 438 cm/s, 14.1 cm apart
[   24.268] [t53712] Cut hold t+0.050: force lin 97 ang 1028, broken 0, lowerarm_l bodies his (975 483 124) 364 cm/s copy (965 489 115) 377 cm/s, 14.6 cm apart
[   24.283] [t53712] Cut hold t+0.066: force lin 52 ang 328, broken 0, lowerarm_l bodies his (975 483 123) 322 cm/s copy (964 490 115) 327 cm/s, 15.0 cm apart
[   24.295] [t53712] Cut hold t+0.078: force lin 61 ang 592, broken 0, lowerarm_l bodies his (975 483 123) 304 cm/s copy (964 491 115) 310 cm/s, 15.1 cm apart
[   24.310] [t53712] Cut hold t+0.093: force lin 44 ang 558, broken 0, lowerarm_l bodies his (974 483 122) 280 cm/s copy (964 491 114) 285 cm/s, 14.9 cm apart
[   24.323] [t53712] Cut hold t+0.106: force lin 41 ang 550, broken 0, lowerarm_l bodies his (974 483 121) 268 cm/s copy (964 491 114) 272 cm/s, 14.4 cm apart
[   24.337] [t53712] Cut hold t+0.120: force lin 102 ang 991, broken 0, lowerarm_l bodies his (974 483 121) 226 cm/s copy (965 491 114) 229 cm/s, 13.8 cm apart
[   24.351] [t53712] Cut hold t+0.134: force lin 37 ang 603, broken 0, lowerarm_l bodies his (973 484 120) 223 cm/s copy (965 491 114) 228 cm/s, 13.1 cm apart
[   24.365] [t53712] Cut hold t+0.148: force lin 46 ang 638, broken 0, lowerarm_l bodies his (973 484 119) 211 cm/s copy (965 491 113) 215 cm/s, 12.5 cm apart
[   24.379] [t53712] Cut hold t+0.161: force lin 44 ang 633, broken 0, lowerarm_l bodies his (973 484 118) 204 cm/s copy (966 491 113) 208 cm/s, 11.8 cm apart
[   24.392] [t53712] Cut hold t+0.175: force lin 52 ang 574, broken 0, lowerarm_l bodies his (973 484 117) 199 cm/s copy (966 491 113) 203 cm/s, 11.2 cm apart
[   24.407] [t53712] Cut hold t+0.189: force lin 77 ang 710, broken 0, lowerarm_l bodies his (973 484 116) 201 cm/s copy (966 491 112) 202 cm/s, 10.5 cm apart
[   24.420] [t53712] Cut hold t+0.203: force lin 69 ang 657, broken 0, lowerarm_l bodies his (973 484 115) 210 cm/s copy (966 491 111) 210 cm/s, 10.1 cm apart
[   24.435] [t53712] Cut hold t+0.218: force lin 67 ang 530, broken 0, lowerarm_l bodies his (973 484 114) 214 cm/s copy (966 491 111) 216 cm/s, 9.8 cm apart
[   24.448] [t53712] Cut hold t+0.231: force lin 818 ang 5490, broken 0, lowerarm_l bodies his (973 484 113) 532 cm/s copy (970 489 111) 296 cm/s, 5.4 cm apart
[   24.462] [t53712] Cut hold t+0.245: force lin 818 ang 5490, broken 0, lowerarm_l bodies his (973 485 112) 455 cm/s copy (973 487 111) 284 cm/s, 1.9 cm apart
[   24.476] [t53712] Cut hold t+0.259: force lin 818 ang 5490, broken 0, lowerarm_l bodies his (973 485 111) 392 cm/s copy (977 485 111) 282 cm/s, 3.4 cm apart
[   24.491] [t53712] Cut hold t+0.273: force lin 818 ang 5490, broken 0, lowerarm_l bodies his (974 486 109) 400 cm/s copy (980 483 110) 283 cm/s, 6.9 cm apart
[   24.504] [t53712] Cut hold t+0.287: force lin 818 ang 5490, broken 0, lowerarm_l bodies his (974 486 107) 414 cm/s copy (984 482 108) 284 cm/s, 10.5 cm apart
```

## r21_flat_foot_cut: Cut hold lines t+0 to t+0.3 (verbatim)
```
[   24.835] [t31972] Cut hold t+0.000: force lin 0 ang 0, broken 0, foot_r bodies his (434 713 4) 1 cm/s copy (435 707 3) 0 cm/s, 6.0 cm apart
[   24.844] [t31972] Cut hold t+0.010: force lin 32 ang 226, broken 0, foot_r bodies his (434 713 4) 4 cm/s copy (435 707 3) 6 cm/s, 6.0 cm apart
[   24.858] [t31972] Cut hold t+0.023: force lin 11 ang 37, broken 0, foot_r bodies his (434 713 4) 2 cm/s copy (435 707 3) 2 cm/s, 6.0 cm apart
[   24.872] [t31972] Cut hold t+0.037: force lin 7 ang 51, broken 0, foot_r bodies his (434 713 4) 1 cm/s copy (435 707 3) 2 cm/s, 6.0 cm apart
[   24.886] [t31972] Cut hold t+0.051: force lin 7 ang 45, broken 0, foot_r bodies his (434 713 4) 1 cm/s copy (435 707 3) 0 cm/s, 6.0 cm apart
[   24.900] [t31972] Cut hold t+0.065: force lin 7 ang 49, broken 0, foot_r bodies his (434 713 4) 1 cm/s copy (435 707 3) 0 cm/s, 6.0 cm apart
[   24.914] [t31972] Cut hold t+0.079: force lin 7 ang 49, broken 0, foot_r bodies his (434 713 4) 1 cm/s copy (435 707 3) 0 cm/s, 6.0 cm apart
[   24.927] [t31972] Cut hold t+0.093: force lin 7 ang 49, broken 0, foot_r bodies his (434 713 4) 0 cm/s copy (435 707 3) 0 cm/s, 6.0 cm apart
[   24.942] [t31972] Cut hold t+0.107: force lin 7 ang 49, broken 0, foot_r bodies his (434 713 4) 1 cm/s copy (435 707 3) 0 cm/s, 6.0 cm apart
[   24.955] [t31972] Cut hold t+0.121: force lin 7 ang 50, broken 0, foot_r bodies his (434 713 4) 0 cm/s copy (435 707 3) 0 cm/s, 6.0 cm apart
[   24.969] [t31972] Cut hold t+0.134: force lin 7 ang 52, broken 0, foot_r bodies his (434 713 4) 0 cm/s copy (435 707 3) 0 cm/s, 6.0 cm apart
[   24.983] [t31972] Cut hold t+0.148: force lin 7 ang 55, broken 0, foot_r bodies his (434 713 4) 0 cm/s copy (435 707 3) 0 cm/s, 6.0 cm apart
[   24.997] [t31972] Cut hold t+0.163: force lin 7 ang 58, broken 0, foot_r bodies his (434 713 4) 0 cm/s copy (435 707 3) 0 cm/s, 6.0 cm apart
[   25.011] [t31972] Cut hold t+0.176: force lin 7 ang 62, broken 0, foot_r bodies his (434 713 4) 0 cm/s copy (435 707 3) 0 cm/s, 6.0 cm apart
[   25.038] [t31972] Cut hold t+0.204: force lin 9 ang 78, broken 0, foot_r bodies his (434 713 4) 1 cm/s copy (435 707 3) 0 cm/s, 6.0 cm apart
[   25.052] [t31972] Cut hold t+0.217: force lin 7 ang 60, broken 0, foot_r bodies his (434 713 4) 0 cm/s copy (435 707 3) 0 cm/s, 6.0 cm apart
[   25.066] [t31972] Cut hold t+0.231: force lin 6 ang 57, broken 0, foot_r bodies his (434 713 4) 1 cm/s copy (435 707 3) 1 cm/s, 6.0 cm apart
[   25.079] [t31972] Cut hold t+0.245: force lin 8 ang 73, broken 0, foot_r bodies his (434 713 4) 1 cm/s copy (435 707 3) 1 cm/s, 6.0 cm apart
[   25.093] [t31972] Cut hold t+0.259: force lin 7 ang 69, broken 0, foot_r bodies his (434 713 4) 1 cm/s copy (435 707 3) 1 cm/s, 6.0 cm apart
[   25.107] [t31972] Cut hold t+0.273: force lin 7 ang 65, broken 0, foot_r bodies his (434 713 3) 1 cm/s copy (435 707 3) 1 cm/s, 6.0 cm apart
[   25.121] [t31972] Cut hold t+0.286: force lin 7 ang 63, broken 0, foot_r bodies his (434 713 3) 1 cm/s copy (435 707 3) 1 cm/s, 6.0 cm apart
```

## r21_vr_foot_cut: Cut hold lines t+0 to t+0.3 (verbatim)
```
[   22.727] [t34240] Cut hold t+0.000: force lin 0 ang 0, broken 0, foot_r bodies his (919 921 14) 67 cm/s copy (913 923 14) 0 cm/s, 6.0 cm apart
[   22.735] [t34240] Cut hold t+0.009: force lin 722 ang 3744, broken 0, foot_r bodies his (919 921 14) 64 cm/s copy (914 924 22) 57 cm/s, 9.3 cm apart
[   22.749] [t34240] Cut hold t+0.022: force lin 333 ang 1552, broken 0, foot_r bodies his (919 921 14) 58 cm/s copy (914 924 23) 50 cm/s, 10.0 cm apart
[   22.762] [t34240] Cut hold t+0.036: force lin 328 ang 1559, broken 0, foot_r bodies his (919 921 14) 45 cm/s copy (914 924 23) 43 cm/s, 10.7 cm apart
[   22.776] [t34240] Cut hold t+0.050: force lin 321 ang 1621, broken 0, foot_r bodies his (919 921 14) 44 cm/s copy (914 924 24) 32 cm/s, 11.1 cm apart
[   22.791] [t34240] Cut hold t+0.064: force lin 310 ang 1655, broken 0, foot_r bodies his (919 921 14) 48 cm/s copy (914 924 24) 32 cm/s, 11.1 cm apart
[   22.804] [t34240] Cut hold t+0.078: force lin 309 ang 1707, broken 0, foot_r bodies his (919 921 14) 52 cm/s copy (914 924 24) 34 cm/s, 11.0 cm apart
[   22.818] [t34240] Cut hold t+0.092: force lin 307 ang 1702, broken 0, foot_r bodies his (919 921 14) 54 cm/s copy (914 924 23) 36 cm/s, 10.9 cm apart
[   22.832] [t34240] Cut hold t+0.106: force lin 307 ang 1698, broken 0, foot_r bodies his (919 921 14) 54 cm/s copy (914 924 23) 37 cm/s, 10.8 cm apart
[   22.846] [t34240] Cut hold t+0.119: force lin 309 ang 1693, broken 0, foot_r bodies his (919 921 14) 55 cm/s copy (914 924 23) 36 cm/s, 10.8 cm apart
[   22.860] [t34240] Cut hold t+0.133: force lin 307 ang 1696, broken 0, foot_r bodies his (919 921 14) 55 cm/s copy (914 924 23) 37 cm/s, 10.8 cm apart
[   22.874] [t34240] Cut hold t+0.148: force lin 310 ang 1687, broken 0, foot_r bodies his (919 921 14) 55 cm/s copy (914 924 23) 36 cm/s, 10.8 cm apart
[   22.888] [t34240] Cut hold t+0.162: force lin 311 ang 1690, broken 0, foot_r bodies his (919 921 14) 55 cm/s copy (914 924 23) 37 cm/s, 10.8 cm apart
[   22.902] [t34240] Cut hold t+0.175: force lin 309 ang 1688, broken 0, foot_r bodies his (919 921 14) 56 cm/s copy (914 924 23) 37 cm/s, 10.8 cm apart
[   22.916] [t34240] Cut hold t+0.189: force lin 308 ang 1684, broken 0, foot_r bodies his (919 921 14) 57 cm/s copy (914 924 23) 36 cm/s, 10.7 cm apart
[   22.930] [t34240] Cut hold t+0.204: force lin 307 ang 1684, broken 0, foot_r bodies his (919 921 14) 57 cm/s copy (914 924 23) 36 cm/s, 10.7 cm apart
[   22.943] [t34240] Cut hold t+0.217: force lin 307 ang 1685, broken 0, foot_r bodies his (919 921 14) 57 cm/s copy (914 924 23) 36 cm/s, 10.7 cm apart
[   22.957] [t34240] Cut hold t+0.231: force lin 966 ang 180, broken 0, foot_r bodies his (919 921 14) 117 cm/s copy (914 924 17) 465 cm/s, 6.2 cm apart
[   22.971] [t34240] Cut hold t+0.245: force lin 966 ang 180, broken 0, foot_r bodies his (919 921 14) 77 cm/s copy (914 923 10) 472 cm/s, 6.5 cm apart
[   22.985] [t34240] Cut hold t+0.259: force lin 966 ang 180, broken 0, foot_r bodies his (919 921 14) 67 cm/s copy (915 924 6) 78 cm/s, 10.1 cm apart
[   22.999] [t34240] Cut hold t+0.272: force lin 966 ang 180, broken 0, foot_r bodies his (919 921 14) 64 cm/s copy (915 924 6) 69 cm/s, 9.7 cm apart
[   23.013] [t34240] Cut hold t+0.286: force lin 966 ang 180, broken 0, foot_r bodies his (919 921 14) 64 cm/s copy (915 925 7) 61 cm/s, 9.6 cm apart
[   23.026] [t34240] Cut hold t+0.300: force lin 966 ang 180, broken 0, foot_r bodies his (919 921 14) 64 cm/s copy (915 926 7) 56 cm/s, 9.7 cm apart
```

## r21_vrunb_foot_cut: Cut hold lines t+0 to t+0.3 (verbatim)
```
[   22.645] [t15580] Cut hold: NODE_AddPhysicsConstraintComponent-61 made unbreakable (test)
[   22.645] [t15580] Cut hold t+0.000: force lin 0 ang 0, broken 0, foot_r bodies his (723 994 14) 65 cm/s copy (717 992 14) 0 cm/s, 6.0 cm apart
[   22.653] [t15580] Cut hold t+0.009: force lin 797 ang 3999, broken 0, foot_r bodies his (723 994 14) 94 cm/s copy (717 992 21) 139 cm/s, 8.9 cm apart
[   22.667] [t15580] Cut hold t+0.023: force lin 352 ang 1467, broken 0, foot_r bodies his (723 994 14) 56 cm/s copy (717 993 23) 57 cm/s, 9.9 cm apart
[   22.681] [t15580] Cut hold t+0.037: force lin 312 ang 1394, broken 0, foot_r bodies his (723 994 14) 47 cm/s copy (717 993 23) 46 cm/s, 10.6 cm apart
[   22.696] [t15580] Cut hold t+0.051: force lin 300 ang 1493, broken 0, foot_r bodies his (723 994 14) 48 cm/s copy (717 992 24) 33 cm/s, 11.0 cm apart
[   22.709] [t15580] Cut hold t+0.064: force lin 290 ang 1558, broken 0, foot_r bodies his (723 994 14) 52 cm/s copy (717 992 24) 31 cm/s, 11.1 cm apart
[   22.723] [t15580] Cut hold t+0.078: force lin 284 ang 1592, broken 0, foot_r bodies his (723 994 14) 55 cm/s copy (717 992 23) 35 cm/s, 11.0 cm apart
[   22.737] [t15580] Cut hold t+0.092: force lin 284 ang 1596, broken 0, foot_r bodies his (723 994 14) 57 cm/s copy (717 992 23) 37 cm/s, 10.8 cm apart
[   22.750] [t15580] Cut hold t+0.106: force lin 285 ang 1590, broken 0, foot_r bodies his (723 994 14) 58 cm/s copy (717 992 23) 37 cm/s, 10.7 cm apart
[   22.764] [t15580] Cut hold t+0.120: force lin 286 ang 1583, broken 0, foot_r bodies his (723 994 14) 58 cm/s copy (717 992 23) 37 cm/s, 10.7 cm apart
[   22.778] [t15580] Cut hold t+0.134: force lin 286 ang 1575, broken 0, foot_r bodies his (723 994 14) 59 cm/s copy (717 992 23) 37 cm/s, 10.7 cm apart
[   22.792] [t15580] Cut hold t+0.147: force lin 285 ang 1567, broken 0, foot_r bodies his (723 994 14) 59 cm/s copy (717 992 23) 37 cm/s, 10.7 cm apart
[   22.807] [t15580] Cut hold t+0.162: force lin 283 ang 1562, broken 0, foot_r bodies his (723 994 14) 60 cm/s copy (717 992 23) 38 cm/s, 10.7 cm apart
[   22.820] [t15580] Cut hold t+0.175: force lin 285 ang 1567, broken 0, foot_r bodies his (723 994 14) 61 cm/s copy (717 992 23) 38 cm/s, 10.7 cm apart
[   22.834] [t15580] Cut hold t+0.189: force lin 284 ang 1564, broken 0, foot_r bodies his (723 994 14) 61 cm/s copy (717 992 23) 38 cm/s, 10.7 cm apart
[   22.848] [t15580] Cut hold t+0.203: force lin 289 ang 1596, broken 0, foot_r bodies his (723 994 14) 62 cm/s copy (717 992 23) 38 cm/s, 10.6 cm apart
[   22.862] [t15580] Cut hold t+0.217: force lin 290 ang 1611, broken 0, foot_r bodies his (723 994 14) 63 cm/s copy (717 992 23) 38 cm/s, 10.6 cm apart
[   22.876] [t15580] Cut hold t+0.232: force lin 958 ang 251, broken 0, foot_r bodies his (723 994 14) 152 cm/s copy (717 992 17) 460 cm/s, 6.1 cm apart
[   22.889] [t15580] Cut hold t+0.245: force lin 958 ang 251, broken 0, foot_r bodies his (723 994 14) 89 cm/s copy (718 992 11) 470 cm/s, 6.3 cm apart
[   22.903] [t15580] Cut hold t+0.259: force lin 958 ang 251, broken 0, foot_r bodies his (723 994 14) 74 cm/s copy (718 992 6) 59 cm/s, 10.0 cm apart
[   22.918] [t15580] Cut hold t+0.273: force lin 958 ang 251, broken 0, foot_r bodies his (723 994 14) 69 cm/s copy (718 993 6) 53 cm/s, 9.7 cm apart
[   22.931] [t15580] Cut hold t+0.286: force lin 958 ang 251, broken 0, foot_r bodies his (723 994 14) 68 cm/s copy (717 993 7) 44 cm/s, 9.6 cm apart
[   22.945] [t15580] Cut hold t+0.300: force lin 958 ang 251, broken 0, foot_r bodies his (723 994 14) 68 cm/s copy (717 993 7) 38 cm/s, 9.6 cm apart
```

## results
```
r21_flat_arm_cut                         shared  pass      pass 1 fail 0   10 s spawn 1010 708 fps 72
r21_vr_arm_cut_1                         shared  pass      pass 2 fail 0   10 s spawn 923 927 fps 72
r21_vr_arm_cut_2                         shared  pass      pass 2 fail 0   10 s spawn 460 477 fps 72
r21_vr_arm_cut_unbreakable_1             shared  pass      pass 2 fail 0   10 s spawn 923 927 fps 69.6
r21_vr_arm_cut_unbreakable_2             shared  pass      pass 2 fail 0   10 s spawn 945 490 fps 71.4
r21_flat_foot_cut                        shared  pass      pass 1 fail 0   12 s spawn 433 708 fps 71.5
r21_vr_foot_cut                          shared  pass      pass 1 fail 0   11 s spawn 923 927 fps 72
r21_vrunb_foot_cut                       shared  pass      pass 1 fail 0   11 s spawn 722 1001 fps 72
```
