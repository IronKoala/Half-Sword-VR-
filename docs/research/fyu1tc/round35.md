# fyu1tc round 35: why the cut-off forearm still drops in some runs (research, no install)

Built tip **1a01afcd**, main.dll SHA1 7745DCFAC709EB9D67DD5B45684CAAEA9BF735A2 (test only; only the hold-line window changed).
- Installed stays 104E216E (round 34's fix).
- All 8 runs passed their checks at 68.3-71.6 fps. Half Sword was not running.

## Short answer

- **VR broke in all 6 runs this time; flat held in both.**
  - VR breaks came at t+0.23, 0.31, 0.63, 0.64, 0.79 and 1.32 s after the cut.
  - Round 34 held 2 of 3, so this is more often than it looked.
- **Every break is a single-tick jump, not a build-up.** The hold reads a normal 11-17 (lin) on one tick, then 696-921 (lin) and 5845-16349 (ang) on the next, and then stays frozen at that value: the joint broke.
- **In 4 of 6 VR runs there were smaller one-tick spikes earlier** that the joint survived: 444, 126, 295, 209, 138. Three of them came about 0.02 s after the cut. Flat's largest spike is 78, also on the first tick.
- **Two different situations at the break:**
  1. **His arm moving down quickly (runs 1 and 3).**
     - The stump forearm moved 3-4 cm a frame (about 250-330 cm/s) in the 0.1 s before the break.
     - The cut-off copy was high, far from his body (55-64 cm from his thigh), and swinging at 150-280 cm/s.
     - So these breaks come right after the cut (t+0.23, t+0.31), while the test arm is still settling down from its start pose.
  2. **His arm still, the copy's hand next to his left thigh (runs 2, 4, 5 and 6).**
     - The stump moved under 1.5 cm a frame and his stump body stayed in place.
     - The hold was steady at 12-15 just before.
     - The copy hung beside his hip. Its hand was 7-17 cm from the centre of his left thigh body in the last sample before the break (runs 4 and 6: 9.8 and 7.2 cm).
     - Then one tick with a huge force. The likely cause is the copy's hand or forearm touching his thigh, which is posed (kinematic, so in physics terms infinitely heavy and immovable).
- **Flat's copy hand also comes within 7-11 cm of his thigh and holds.** But in flat his whole body simulates (it gives way when touched), while in VR it is posed and does not.
- This is inferred: there is no contact log for the copy, so a touch is not proven.

**Best guess:**
- The hold breaks when the hanging copy is pushed hard by something that won't give: his posed thigh (runs 2, 4, 5, 6) or his posed stump moving fast (runs 1, 3).
- The fix that would tell: stop the cut-off copy colliding with his own mesh (flat's copy collides, but flat's body gives way), or log the copy's contacts.

## Per run

| run | held / broke | break at | force at the break (lin / ang) | biggest spike before it (lin) | his stump fastest before (cm/s) | copy forearm fastest before (cm/s) | copy hand to his left thigh, last sample before | copy distance from the stump at 0 / 0.5 / 1 / 1.5 / 2 s |
|---|---|---|---|---|---|---|---|---|
| VR 1 | broke | t+0.232 | 696 / 16349 | 444 at t+0.025 | 286 | 330 | 64 cm | 24, 143, 146, 145, 145 |
| VR 2 | broke | t+0.787 | 709 / 14202 | 126 at t+0.633 | 237 | 171 | 17 cm | 24, 27, 116, 160, 159 |
| VR 3 | broke | t+0.314 | 921 / 9460 | 295 at t+0.022 | 326 | 265 | 55 cm | 24, 76, 131, 138, 138 |
| VR 4 | broke | t+0.635 | 706 / 5845 | 209 at t+0.023 | 295 | 229 | 10 cm | 24, 27, 103, 135, 135 |
| VR 5 | broke | t+1.316 | 905 / 8532 | 138 at t+0.026 | 243 | 228 | 12 cm | 24, 28, 28, 49, 127 |
| VR 6 | broke | t+0.630 | 712 / 6435 | none over 100 (78) | 231 | 251 | 7 cm | 24, 27, 120, 160, 160 |
| flat 1 | held 2 s | - | peak 78 / 323 at t+0.017 | - | 109 | 39 | 11 cm (closest 11) | 21, 23, 23, 23, 23 |
| flat 2 | held 2 s | - | peak 78 / 319 at t+0.016 | - | 109 | 40 | 11 cm (closest 7) | 21, 23, 23, 23, 23 |

Notes:
- The "fastest before" columns are over the whole time up to the break.
- In runs 2, 4, 5 and 6 the stump's fast moments were early, while the arm settled. In the last 0.15 s before the break it moved under 1.5 cm a frame (lines below).
- Flat's copy swings much less: forearm up to 40 cm/s, against 171-330 in VR.
- Flat's stump simulates and gives a little (up to 109 cm/s, the arm swaying after the cut). VR's stump is posed.

## The hold, tick by tick, from 0.15 s before each break to 0.05 s after (verbatim)

Each line gives the hold force, his stump forearm body and the copy's, their speeds and how far apart they are.

### r35_vr_arm_cut_1

```
[   25.187] [t21084] Cut hold t+0.080: force lin 12 ang 81, broken 0, lowerarm_l bodies his (983 490 148) 0 cm/s copy (983 489 148) 51 cm/s, 0.6 cm apart
[   25.200] [t21084] Cut hold t+0.094: force lin 11 ang 120, broken 0, lowerarm_l bodies his (983 490 148) 0 cm/s copy (983 490 148) 34 cm/s, 0.5 cm apart
[   25.214] [t21084] Cut hold t+0.107: force lin 10 ang 57, broken 0, lowerarm_l bodies his (983 491 148) 0 cm/s copy (983 490 148) 29 cm/s, 0.5 cm apart
[   25.228] [t21084] Cut hold t+0.122: force lin 10 ang 57, broken 0, lowerarm_l bodies his (983 491 147) 0 cm/s copy (983 491 148) 33 cm/s, 0.6 cm apart
[   25.242] [t21084] Cut hold t+0.135: force lin 9 ang 63, broken 0, lowerarm_l bodies his (983 491 146) 0 cm/s copy (983 491 147) 44 cm/s, 0.8 cm apart
[   25.256] [t21084] Cut hold t+0.149: force lin 9 ang 76, broken 0, lowerarm_l bodies his (983 492 146) 0 cm/s copy (983 491 146) 59 cm/s, 0.9 cm apart
[   25.270] [t21084] Cut hold t+0.163: force lin 9 ang 97, broken 0, lowerarm_l bodies his (983 492 145) 0 cm/s copy (983 492 146) 66 cm/s, 1.1 cm apart
[   25.284] [t21084] Cut hold t+0.177: force lin 10 ang 119, broken 0, lowerarm_l bodies his (984 493 143) 0 cm/s copy (983 492 145) 79 cm/s, 1.3 cm apart
[   25.297] [t21084] Cut hold t+0.191: force lin 11 ang 140, broken 0, lowerarm_l bodies his (985 491 140) 0 cm/s copy (984 493 143) 93 cm/s, 3.8 cm apart
[   25.311] [t21084] Cut hold t+0.205: force lin 29 ang 333, broken 0, lowerarm_l bodies his (985 490 137) 0 cm/s copy (985 491 140) 276 cm/s, 3.3 cm apart
[   25.325] [t21084] Cut hold t+0.219: force lin 20 ang 255, broken 0, lowerarm_l bodies his (985 490 133) 0 cm/s copy (985 490 137) 237 cm/s, 3.5 cm apart
[   25.339] [t21084] Cut hold t+0.232: force lin 696 ang 16349, broken 0, lowerarm_l bodies his (984 489 130) 0 cm/s copy (986 489 132) 556 cm/s, 2.7 cm apart
[   25.353] [t21084] Cut hold t+0.247: force lin 696 ang 16349, broken 0, lowerarm_l bodies his (983 489 126) 0 cm/s copy (987 488 124) 562 cm/s, 4.7 cm apart
[   25.367] [t21084] Cut hold t+0.260: force lin 696 ang 16349, broken 0, lowerarm_l bodies his (982 490 124) 0 cm/s copy (988 487 116) 561 cm/s, 9.9 cm apart
[   25.382] [t21084] Cut hold t+0.275: force lin 696 ang 16349, broken 0, lowerarm_l bodies his (981 490 121) 0 cm/s copy (989 485 109) 556 cm/s, 15.8 cm apart
```

The copy's arm bodies just before (from its Injury copy lines, other bones left out):

```
Injury copy bodies cut t+0.163: ... upperarm_l sim 1 bone (981 480 153) body (980 482 153) 65 cm/s; lowerarm_l sim 1 bone (981 480 153) body (983 492 146) 66 cm/s; hand_l sim 1 bone (987 498 138) body (990 506 137) 130 cm/s
Injury copy bodies cut t+0.219: ... upperarm_l sim 1 bone (985 477 144) body (984 479 144) 386 cm/s; lowerarm_l sim 1 bone (985 477 144) body (985 490 137) 237 cm/s; hand_l sim 1 bone (987 497 132) body (990 505 128) 173 cm/s
```

### r35_vr_arm_cut_2

```
[   26.360] [t18212] Cut hold t+0.633: force lin 126 ang 6014, broken 0, lowerarm_l bodies his (707 1000 95) 0 cm/s copy (706 1000 96) 116 cm/s, 1.3 cm apart
[   26.375] [t18212] Cut hold t+0.648: force lin 19 ang 293, broken 0, lowerarm_l bodies his (708 1001 95) 0 cm/s copy (707 1000 95) 82 cm/s, 1.1 cm apart
[   26.388] [t18212] Cut hold t+0.661: force lin 14 ang 66, broken 0, lowerarm_l bodies his (709 1002 95) 0 cm/s copy (708 1001 95) 81 cm/s, 0.9 cm apart
[   26.401] [t18212] Cut hold t+0.675: force lin 14 ang 76, broken 0, lowerarm_l bodies his (709 1002 96) 0 cm/s copy (709 1002 96) 65 cm/s, 0.8 cm apart
[   26.415] [t18212] Cut hold t+0.688: force lin 13 ang 111, broken 0, lowerarm_l bodies his (709 1003 96) 0 cm/s copy (709 1002 96) 58 cm/s, 0.6 cm apart
[   26.429] [t18212] Cut hold t+0.703: force lin 13 ang 102, broken 0, lowerarm_l bodies his (708 1004 96) 0 cm/s copy (709 1003 96) 42 cm/s, 1.4 cm apart
[   26.445] [t18212] Cut hold t+0.718: force lin 12 ang 47, broken 0, lowerarm_l bodies his (709 1005 96) 0 cm/s copy (708 1004 96) 96 cm/s, 0.7 cm apart
[   26.457] [t18212] Cut hold t+0.730: force lin 13 ang 146, broken 0, lowerarm_l bodies his (709 1005 96) 0 cm/s copy (709 1005 96) 48 cm/s, 0.4 cm apart
[   26.471] [t18212] Cut hold t+0.744: force lin 12 ang 132, broken 0, lowerarm_l bodies his (709 1006 96) 0 cm/s copy (709 1005 96) 33 cm/s, 0.6 cm apart
[   26.487] [t18212] Cut hold t+0.760: force lin 12 ang 140, broken 0, lowerarm_l bodies his (709 1006 96) 0 cm/s copy (709 1006 96) 44 cm/s, 0.5 cm apart
[   26.499] [t18212] Cut hold t+0.772: force lin 12 ang 146, broken 0, lowerarm_l bodies his (709 1007 96) 0 cm/s copy (709 1006 96) 38 cm/s, 0.4 cm apart
[   26.514] [t18212] Cut hold t+0.787: force lin 709 ang 14202, broken 0, lowerarm_l bodies his (710 1007 96) 0 cm/s copy (708 1003 93) 301 cm/s, 5.3 cm apart
[   26.526] [t18212] Cut hold t+0.800: force lin 709 ang 14202, broken 0, lowerarm_l bodies his (710 1008 96) 0 cm/s copy (707 1000 91) 304 cm/s, 10.1 cm apart
[   26.541] [t18212] Cut hold t+0.814: force lin 709 ang 14202, broken 0, lowerarm_l bodies his (711 1009 96) 0 cm/s copy (706 997 88) 305 cm/s, 15.2 cm apart
[   26.554] [t18212] Cut hold t+0.827: force lin 709 ang 14202, broken 0, lowerarm_l bodies his (711 1010 96) 0 cm/s copy (704 994 85) 308 cm/s, 20.4 cm apart
```

The copy's arm bodies just before (from its Injury copy lines, other bones left out):

```
Injury copy bodies cut t+0.675: ... upperarm_l sim 1 bone (710 997 107) body (707 998 107) 69 cm/s; lowerarm_l sim 1 bone (710 997 107) body (709 1002 96) 65 cm/s; hand_l sim 1 bone (715 1003 84) body (714 1005 78) 103 cm/s
Injury copy bodies cut t+0.730: ... upperarm_l sim 1 bone (710 998 107) body (707 1000 107) 48 cm/s; lowerarm_l sim 1 bone (710 998 107) body (709 1005 96) 48 cm/s; hand_l sim 1 bone (714 1006 85) body (714 1010 79) 108 cm/s
Injury copy bodies cut t+0.787: ... upperarm_l sim 1 bone (709 995 103) body (707 996 104) 357 cm/s; lowerarm_l sim 1 bone (709 995 103) body (708 1003 93) 301 cm/s; hand_l sim 1 bone (711 1006 82) body (712 1013 79) 165 cm/s
```

### r35_vr_arm_cut_3

```
[   25.384] [t42244] Cut hold t+0.161: force lin 11 ang 64, broken 0, lowerarm_l bodies his (750 414 144) 0 cm/s copy (749 413 144) 55 cm/s, 1.1 cm apart
[   25.399] [t42244] Cut hold t+0.176: force lin 12 ang 80, broken 0, lowerarm_l bodies his (750 414 143) 0 cm/s copy (750 413 144) 75 cm/s, 1.1 cm apart
[   25.412] [t42244] Cut hold t+0.189: force lin 12 ang 98, broken 0, lowerarm_l bodies his (751 414 141) 0 cm/s copy (750 414 143) 79 cm/s, 1.4 cm apart
[   25.425] [t42244] Cut hold t+0.202: force lin 13 ang 108, broken 0, lowerarm_l bodies his (751 414 140) 0 cm/s copy (751 414 141) 96 cm/s, 1.4 cm apart
[   25.440] [t42244] Cut hold t+0.216: force lin 13 ang 115, broken 0, lowerarm_l bodies his (752 415 139) 0 cm/s copy (751 414 140) 100 cm/s, 1.7 cm apart
[   25.454] [t42244] Cut hold t+0.231: force lin 14 ang 113, broken 0, lowerarm_l bodies his (753 415 137) 0 cm/s copy (752 414 139) 118 cm/s, 1.9 cm apart
[   25.467] [t42244] Cut hold t+0.244: force lin 14 ang 112, broken 0, lowerarm_l bodies his (754 415 135) 0 cm/s copy (753 415 137) 139 cm/s, 2.1 cm apart
[   25.482] [t42244] Cut hold t+0.259: force lin 14 ang 99, broken 0, lowerarm_l bodies his (754 415 133) 0 cm/s copy (754 415 135) 151 cm/s, 2.1 cm apart
[   25.495] [t42244] Cut hold t+0.272: force lin 14 ang 78, broken 0, lowerarm_l bodies his (753 414 129) 0 cm/s copy (754 415 133) 153 cm/s, 3.7 cm apart
[   25.509] [t42244] Cut hold t+0.286: force lin 25 ang 139, broken 0, lowerarm_l bodies his (752 414 126) 0 cm/s copy (753 414 129) 265 cm/s, 3.7 cm apart
[   25.523] [t42244] Cut hold t+0.300: force lin 23 ang 186, broken 0, lowerarm_l bodies his (751 415 123) 0 cm/s copy (752 414 126) 265 cm/s, 3.3 cm apart
[   25.537] [t42244] Cut hold t+0.314: force lin 921 ang 9460, broken 0, lowerarm_l bodies his (750 416 119) 0 cm/s copy (750 414 122) 275 cm/s, 3.2 cm apart
[   25.551] [t42244] Cut hold t+0.327: force lin 921 ang 9460, broken 0, lowerarm_l bodies his (749 417 116) 0 cm/s copy (749 414 118) 284 cm/s, 4.0 cm apart
[   25.565] [t42244] Cut hold t+0.342: force lin 921 ang 9460, broken 0, lowerarm_l bodies his (749 418 113) 0 cm/s copy (748 413 114) 296 cm/s, 5.7 cm apart
[   25.578] [t42244] Cut hold t+0.355: force lin 921 ang 9460, broken 0, lowerarm_l bodies his (750 419 110) 0 cm/s copy (747 413 110) 308 cm/s, 7.5 cm apart
```

The copy's arm bodies just before (from its Injury copy lines, other bones left out):

```
Injury copy bodies cut t+0.216: ... upperarm_l sim 1 bone (743 409 147) body (744 410 149) 104 cm/s; lowerarm_l sim 1 bone (743 409 147) body (751 414 140) 100 cm/s; hand_l sim 1 bone (756 416 128) body (764 420 128) 169 cm/s
Injury copy bodies cut t+0.272: ... upperarm_l sim 1 bone (747 412 143) body (749 413 144) 152 cm/s; lowerarm_l sim 1 bone (747 412 143) body (754 415 133) 153 cm/s; hand_l sim 1 bone (755 416 121) body (762 420 117) 204 cm/s
```

### r35_vr_arm_cut_4

```
[   25.962] [t28316] Cut hold t+0.481: force lin 11 ang 126, broken 0, lowerarm_l bodies his (435 678 101) 0 cm/s copy (435 677 102) 109 cm/s, 1.7 cm apart
[   25.976] [t28316] Cut hold t+0.495: force lin 11 ang 137, broken 0, lowerarm_l bodies his (435 680 100) 0 cm/s copy (435 678 101) 121 cm/s, 1.8 cm apart
[   25.989] [t28316] Cut hold t+0.508: force lin 11 ang 132, broken 0, lowerarm_l bodies his (435 681 99) 0 cm/s copy (435 680 100) 130 cm/s, 1.4 cm apart
[   26.003] [t28316] Cut hold t+0.522: force lin 12 ang 131, broken 0, lowerarm_l bodies his (434 682 98) 0 cm/s copy (434 681 99) 99 cm/s, 1.7 cm apart
[   26.018] [t28316] Cut hold t+0.537: force lin 12 ang 133, broken 0, lowerarm_l bodies his (434 684 98) 0 cm/s copy (434 682 98) 124 cm/s, 1.6 cm apart
[   26.032] [t28316] Cut hold t+0.551: force lin 13 ang 120, broken 0, lowerarm_l bodies his (434 685 97) 0 cm/s copy (434 684 98) 113 cm/s, 1.5 cm apart
[   26.045] [t28316] Cut hold t+0.564: force lin 13 ang 113, broken 0, lowerarm_l bodies his (434 687 96) 0 cm/s copy (434 685 97) 109 cm/s, 1.7 cm apart
[   26.060] [t28316] Cut hold t+0.578: force lin 13 ang 95, broken 0, lowerarm_l bodies his (434 688 96) 0 cm/s copy (434 687 96) 126 cm/s, 1.4 cm apart
[   26.073] [t28316] Cut hold t+0.592: force lin 13 ang 81, broken 0, lowerarm_l bodies his (434 689 96) 0 cm/s copy (434 688 96) 101 cm/s, 1.3 cm apart
[   26.087] [t28316] Cut hold t+0.606: force lin 14 ang 83, broken 0, lowerarm_l bodies his (434 691 96) 0 cm/s copy (434 689 96) 93 cm/s, 1.3 cm apart
[   26.101] [t28316] Cut hold t+0.620: force lin 14 ang 103, broken 0, lowerarm_l bodies his (434 692 96) 0 cm/s copy (434 691 96) 91 cm/s, 1.4 cm apart
[   26.116] [t28316] Cut hold t+0.635: force lin 706 ang 5845, broken 0, lowerarm_l bodies his (433 693 95) 0 cm/s copy (434 692 95) 60 cm/s, 1.0 cm apart
[   26.128] [t28316] Cut hold t+0.647: force lin 706 ang 5845, broken 0, lowerarm_l bodies his (433 694 95) 0 cm/s copy (433 693 95) 78 cm/s, 1.6 cm apart
[   26.143] [t28316] Cut hold t+0.662: force lin 706 ang 5845, broken 0, lowerarm_l bodies his (433 694 95) 0 cm/s copy (432 693 94) 93 cm/s, 1.6 cm apart
[   26.156] [t28316] Cut hold t+0.675: force lin 706 ang 5845, broken 0, lowerarm_l bodies his (433 694 95) 0 cm/s copy (432 694 93) 107 cm/s, 2.4 cm apart
```

The copy's arm bodies just before (from its Injury copy lines, other bones left out):

```
Injury copy bodies cut t+0.551: ... upperarm_l sim 1 bone (432 683 106) body (433 683 109) 95 cm/s; lowerarm_l sim 1 bone (432 683 106) body (434 684 98) 113 cm/s; hand_l sim 1 bone (433 685 83) body (434 683 79) 171 cm/s
Injury copy bodies cut t+0.606: ... upperarm_l sim 1 bone (432 688 104) body (434 688 107) 68 cm/s; lowerarm_l sim 1 bone (432 688 104) body (434 689 96) 93 cm/s; hand_l sim 1 bone (431 692 81) body (434 692 77) 168 cm/s
```

### r35_vr_arm_cut_5

```
[   25.938] [t41524] Cut hold t+1.163: force lin 12 ang 23, broken 0, lowerarm_l bodies his (472 465 93) 0 cm/s copy (471 465 94) 38 cm/s, 0.6 cm apart
[   25.952] [t41524] Cut hold t+1.177: force lin 11 ang 24, broken 0, lowerarm_l bodies his (472 466 93) 0 cm/s copy (472 465 94) 39 cm/s, 0.5 cm apart
[   25.966] [t41524] Cut hold t+1.191: force lin 12 ang 25, broken 0, lowerarm_l bodies his (473 466 93) 0 cm/s copy (472 466 93) 34 cm/s, 0.6 cm apart
[   25.980] [t41524] Cut hold t+1.205: force lin 12 ang 31, broken 0, lowerarm_l bodies his (473 465 94) 0 cm/s copy (473 466 93) 37 cm/s, 0.8 cm apart
[   25.993] [t41524] Cut hold t+1.218: force lin 15 ang 100, broken 0, lowerarm_l bodies his (474 465 94) 0 cm/s copy (473 465 94) 55 cm/s, 0.7 cm apart
[   26.007] [t41524] Cut hold t+1.232: force lin 15 ang 107, broken 0, lowerarm_l bodies his (474 464 94) 0 cm/s copy (474 465 94) 48 cm/s, 0.4 cm apart
[   26.022] [t41524] Cut hold t+1.247: force lin 14 ang 104, broken 0, lowerarm_l bodies his (474 464 94) 0 cm/s copy (474 464 94) 30 cm/s, 0.4 cm apart
[   26.035] [t41524] Cut hold t+1.260: force lin 15 ang 128, broken 0, lowerarm_l bodies his (474 464 94) 0 cm/s copy (474 464 94) 31 cm/s, 0.3 cm apart
[   26.049] [t41524] Cut hold t+1.274: force lin 15 ang 135, broken 0, lowerarm_l bodies his (473 464 94) 0 cm/s copy (474 464 94) 26 cm/s, 0.2 cm apart
[   26.063] [t41524] Cut hold t+1.288: force lin 17 ang 127, broken 0, lowerarm_l bodies his (473 464 94) 0 cm/s copy (473 464 94) 23 cm/s, 0.3 cm apart
[   26.077] [t41524] Cut hold t+1.302: force lin 14 ang 116, broken 0, lowerarm_l bodies his (473 464 94) 0 cm/s copy (473 464 94) 23 cm/s, 0.6 cm apart
[   26.091] [t41524] Cut hold t+1.316: force lin 905 ang 8532, broken 0, lowerarm_l bodies his (473 464 94) 0 cm/s copy (472 464 94) 26 cm/s, 1.1 cm apart
[   26.104] [t41524] Cut hold t+1.329: force lin 905 ang 8532, broken 0, lowerarm_l bodies his (473 465 94) 0 cm/s copy (472 464 93) 41 cm/s, 1.2 cm apart
[   26.119] [t41524] Cut hold t+1.344: force lin 905 ang 8532, broken 0, lowerarm_l bodies his (473 465 94) 0 cm/s copy (473 464 93) 53 cm/s, 1.6 cm apart
[   26.132] [t41524] Cut hold t+1.357: force lin 905 ang 8532, broken 0, lowerarm_l bodies his (473 465 93) 0 cm/s copy (473 464 92) 65 cm/s, 2.2 cm apart
```

The copy's arm bodies just before (from its Injury copy lines, other bones left out):

```
Injury copy bodies cut t+1.218: ... upperarm_l sim 1 bone (474 466 102) body (475 467 104) 100 cm/s; lowerarm_l sim 1 bone (474 466 102) body (473 465 94) 55 cm/s; hand_l sim 1 bone (467 463 79) body (469 463 76) 52 cm/s
Injury copy bodies cut t+1.274: ... upperarm_l sim 1 bone (473 461 102) body (474 462 105) 93 cm/s; lowerarm_l sim 1 bone (473 461 102) body (474 464 94) 26 cm/s; hand_l sim 1 bone (469 465 79) body (471 465 75) 57 cm/s
```

### r35_vr_arm_cut_6

```
[   26.267] [t34692] Cut hold t+0.477: force lin 14 ang 57, broken 0, lowerarm_l bodies his (700 985 100) 0 cm/s copy (699 984 101) 116 cm/s, 1.7 cm apart
[   26.281] [t34692] Cut hold t+0.491: force lin 14 ang 55, broken 0, lowerarm_l bodies his (700 987 99) 0 cm/s copy (700 986 100) 130 cm/s, 1.6 cm apart
[   26.295] [t34692] Cut hold t+0.505: force lin 13 ang 62, broken 0, lowerarm_l bodies his (701 989 98) 0 cm/s copy (700 987 99) 122 cm/s, 1.9 cm apart
[   26.310] [t34692] Cut hold t+0.519: force lin 13 ang 67, broken 0, lowerarm_l bodies his (702 990 97) 0 cm/s copy (701 989 98) 144 cm/s, 1.7 cm apart
[   26.325] [t34692] Cut hold t+0.534: force lin 13 ang 69, broken 0, lowerarm_l bodies his (702 992 97) 0 cm/s copy (702 990 97) 125 cm/s, 2.0 cm apart
[   26.338] [t34692] Cut hold t+0.547: force lin 13 ang 91, broken 0, lowerarm_l bodies his (703 994 96) 0 cm/s copy (702 992 97) 149 cm/s, 1.7 cm apart
[   26.352] [t34692] Cut hold t+0.562: force lin 12 ang 69, broken 0, lowerarm_l bodies his (703 995 96) 0 cm/s copy (703 994 96) 126 cm/s, 1.6 cm apart
[   26.365] [t34692] Cut hold t+0.574: force lin 13 ang 70, broken 0, lowerarm_l bodies his (704 997 96) 0 cm/s copy (703 995 96) 122 cm/s, 1.5 cm apart
[   26.379] [t34692] Cut hold t+0.588: force lin 12 ang 62, broken 0, lowerarm_l bodies his (704 998 96) 0 cm/s copy (704 997 96) 110 cm/s, 1.5 cm apart
[   26.392] [t34692] Cut hold t+0.602: force lin 13 ang 63, broken 0, lowerarm_l bodies his (705 999 96) 0 cm/s copy (705 998 96) 117 cm/s, 1.2 cm apart
[   26.407] [t34692] Cut hold t+0.616: force lin 12 ang 41, broken 0, lowerarm_l bodies his (706 1001 96) 0 cm/s copy (705 999 96) 90 cm/s, 1.9 cm apart
[   26.420] [t34692] Cut hold t+0.630: force lin 712 ang 6435, broken 0, lowerarm_l bodies his (706 1003 96) 0 cm/s copy (706 1001 95) 177 cm/s, 1.9 cm apart
[   26.434] [t34692] Cut hold t+0.644: force lin 712 ang 6435, broken 0, lowerarm_l bodies his (707 1005 96) 0 cm/s copy (706 1004 95) 182 cm/s, 2.2 cm apart
[   26.448] [t34692] Cut hold t+0.658: force lin 712 ang 6435, broken 0, lowerarm_l bodies his (707 1006 96) 0 cm/s copy (705 1006 94) 188 cm/s, 2.6 cm apart
[   26.463] [t34692] Cut hold t+0.672: force lin 712 ang 6435, broken 0, lowerarm_l bodies his (708 1006 96) 0 cm/s copy (705 1009 93) 194 cm/s, 4.3 cm apart
```

The copy's arm bodies just before (from its Injury copy lines, other bones left out):

```
Injury copy bodies cut t+0.562: ... upperarm_l sim 1 bone (701 997 104) body (701 995 107) 98 cm/s; lowerarm_l sim 1 bone (701 997 104) body (703 994 96) 126 cm/s; hand_l sim 1 bone (706 994 81) body (705 991 78) 173 cm/s
Injury copy bodies cut t+0.616: ... upperarm_l sim 1 bone (703 1001 104) body (703 1000 106) 64 cm/s; lowerarm_l sim 1 bone (703 1001 104) body (705 999 96) 90 cm/s; hand_l sim 1 bone (709 1002 81) body (709 1000 77) 148 cm/s
```

The flat runs never went over 19 (lin) after the first tick; their copy moved at most 40 cm/s.

## What else happened just before each break

- Other log lines within 0.03 s before a break are only the usual periodic ones (strength, capsule, AI sight, finger pose, stance, shoulder reach, the right weapon's hold note).
- There was no grab, no hit, no cut and no change to his pose state.
- His stump forearm body read speed 0 on every tick (posed), as in round 34.

## A test that would tell

- Turn off collision between the cut-off copy and his own mesh while he is posed (VR only), keeping the copy's collision with the world. If the breaks in runs like 2, 4, 5 and 6 go away, the thigh contact was it.
- Or log the copy's contacts (hit events) with what they touched, and the impulse, for the first 2 s.
- For runs like 1 and 3 (fast stump): limit how fast his posed stump may move while a hold is attached, or move it with a speed instead of a jump.

## results (verbatim)

```
r35_vr_arm_cut_1                         shared  pass      pass 2 fail 0   10 s spawn 945 490 fps 71.4
r35_vr_arm_cut_2                         shared  pass      pass 2 fail 0   10 s spawn 722 1001 fps 71.6
r35_vr_arm_cut_3                         shared  pass      pass 2 fail 0   10 s spawn 722 442 fps 71.5
r35_vr_arm_cut_4                         shared  pass      pass 2 fail 0   11 s spawn 433 708 fps 71.6
r35_vr_arm_cut_5                         shared  pass      pass 2 fail 0   10 s spawn 460 477 fps 71.3
r35_vr_arm_cut_6                         shared  pass      pass 2 fail 0   10 s spawn 722 1001 fps 70.2
r35_flat_arm_cut_1                       shared  pass      pass 1 fail 0   10 s spawn 722 442 fps 70.3
r35_flat_arm_cut_2                       shared  pass      pass 1 fail 0   10 s spawn 923 927 fps 68.3
```
