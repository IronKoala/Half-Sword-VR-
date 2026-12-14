# fyu1tc round 36: does the cut-off forearm touch his posed body when the hold breaks? (research, no install)

Built tip **111b89b7**, main.dll SHA1 59D5F6F4DDD419D1FA80897A4C5B2BC1C33DCD36 (test only). Installed stays 104E216E.

How the runs went:
- A first try at 15:59Z is void: 3 other test games were running on the PC, and the game ran at 1.8-14 fps.
- The re-run started at 16:27Z with at most one other test game running. All 8 runs passed their checks at 68.4-71.0 fps; flat 2 was at 64.6.
- Half Sword was not running.

## Short answer

- **No "Cut contact" line in any run: 0 in all 6 VR runs and both flat runs.** That includes the 4 breaks.
- **This does not prove there was no touch.** The new line only fires when his mesh's own hit event reports the cut-off copy as the other thing hit. No run showed any hit event on his mesh at all, so it is not known whether posed (kinematic) bodies send those events.
  - A check is needed: log every hit event on his mesh during the cut, whatever it hit.
  - Or watch the copy's own hit event instead: the copy simulates, so its events are more likely to fire.
- **Being close to his thigh is not enough to break it.** VR runs 1 and 4 held the full 2 s with the copy's hand 5.9-8.1 cm from the centre of his left thigh body. The broken runs had 5.2-10.4 cm in the last sample before. Flat's hand also comes within 10.7-11.6 cm.
- **4 of 6 VR runs broke; 2 held.** The breaks came at t+0.541, 0.596, 1.333 and 1.376.
  - As in round 35, each break is a single tick: the hold reads 15-60 (lin) one tick and 697-865 (lin) the next, then freezes.
  - One run (VR 6) also survived a spike of 818 at t+0.226 before breaking at t+1.376.
- **Flat held both times**, with a peak of 78 on the first tick only.

So the thigh-contact idea from round 35 is neither confirmed nor ruled out. The contact log as built did not see anything.

## Per run

| run | held / broke | break at | force at the break (lin / ang) | biggest spike before it | his stump fastest (cm/s) | copy forearm fastest (cm/s) | copy hand to his left thigh: closest / last sample before | copy distance from the stump at 0 / 0.5 / 1 / 1.5 / 2 s | Cut contact lines |
|---|---|---|---|---|---|---|---|---|---|
| VR 1 | held | - | peak 253 / 4596 at t+0.041 | - | 231 | 301 | 8.1 / 10.1 cm | 24, 27, 26, 27, 27 | 0 |
| VR 2 | broke | t+1.333 | 847 / 9233 | 89 | 186 | 118 | 7.6 / 10.4 cm | 24, 28, 27, 49, 124 | 0 |
| VR 3 | broke | t+0.541 | 697 / 14742 | 40 | 149 | 116 | 5.2 / 5.2 cm | 24, 27, 199, 220, 226 | 0 |
| VR 4 | held | - | peak 24 / 239 | - | 160 | 126 | 5.9 / 8.1 cm | 24, 27, 26, 26, 26 | 0 |
| VR 5 | broke | t+0.596 | 865 / 6894 | 43 | 204 | 142 | 7.0 / 7.0 cm | 24, 28, 113, 135, 135 | 0 |
| VR 6 | broke | t+1.376 | 773 / 14549 | 818 at t+0.226 (survived) | 217 | 334 | 9.7 / 9.7 cm | 24, 21, 27, 57, 254 | 0 |
| flat 1 | held | - | peak 78 / 319 at t+0.017 | - | 101 | 37 | 11.6 / 11.6 cm | 21, 23, 23, 23, 23 | 0 |
| flat 2 | held | - | peak 78 / 317 at t+0.016 | - | 109 | 36 | 10.7 / 11.4 cm | 21, 23, 23, 23, 23 | 0 |

## Each break: the hold lines in the 0.1 s before it and just after (verbatim; there were no Cut contact lines to interleave)

### r36_vr_arm_cut_3

```
[   27.242] [t17452] Cut hold t+0.442: force lin 12 ang 43, broken 0, lowerarm_l bodies his (705 994 96) 0 cm/s copy (704 993 97) 96 cm/s, 1.3 cm apart
[   27.255] [t17452] Cut hold t+0.456: force lin 12 ang 46, broken 0, lowerarm_l bodies his (705 995 96) 0 cm/s copy (705 994 96) 100 cm/s, 1.2 cm apart
[   27.268] [t17452] Cut hold t+0.469: force lin 12 ang 40, broken 0, lowerarm_l bodies his (705 996 96) 0 cm/s copy (705 995 96) 94 cm/s, 1.1 cm apart
[   27.282] [t17452] Cut hold t+0.483: force lin 12 ang 34, broken 0, lowerarm_l bodies his (706 997 96) 0 cm/s copy (705 996 96) 83 cm/s, 0.9 cm apart
[   27.297] [t17452] Cut hold t+0.498: force lin 12 ang 33, broken 0, lowerarm_l bodies his (706 998 96) 0 cm/s copy (706 997 96) 69 cm/s, 0.8 cm apart
[   27.310] [t17452] Cut hold t+0.511: force lin 15 ang 109, broken 0, lowerarm_l bodies his (707 999 96) 0 cm/s copy (706 998 96) 57 cm/s, 1.0 cm apart
[   27.326] [t17452] Cut hold t+0.527: force lin 19 ang 210, broken 0, lowerarm_l bodies his (708 999 96) 0 cm/s copy (707 999 96) 60 cm/s, 1.3 cm apart
[   27.340] [t17452] Cut hold t+0.541: force lin 697 ang 14742, broken 0, lowerarm_l bodies his (709 1000 96) 0 cm/s copy (712 1001 97) 390 cm/s, 3.4 cm apart
[   27.353] [t17452] Cut hold t+0.553: force lin 697 ang 14742, broken 0, lowerarm_l bodies his (709 1001 96) 0 cm/s copy (716 1004 97) 378 cm/s, 8.2 cm apart
[   27.366] [t17452] Cut hold t+0.567: force lin 697 ang 14742, broken 0, lowerarm_l bodies his (709 1002 96) 0 cm/s copy (721 1006 98) 366 cm/s, 12.7 cm apart
```

### r36_vr_arm_cut_5

```
[   26.551] [t18100] Cut hold t+0.498: force lin 12 ang 72, broken 0, lowerarm_l bodies his (703 992 97) 0 cm/s copy (702 990 97) 131 cm/s, 1.7 cm apart
[   26.566] [t18100] Cut hold t+0.513: force lin 12 ang 71, broken 0, lowerarm_l bodies his (703 993 96) 0 cm/s copy (703 992 97) 125 cm/s, 1.5 cm apart
[   26.580] [t18100] Cut hold t+0.527: force lin 12 ang 67, broken 0, lowerarm_l bodies his (704 995 96) 0 cm/s copy (703 993 96) 114 cm/s, 1.7 cm apart
[   26.594] [t18100] Cut hold t+0.540: force lin 13 ang 69, broken 0, lowerarm_l bodies his (705 996 96) 0 cm/s copy (704 995 96) 129 cm/s, 1.4 cm apart
[   26.607] [t18100] Cut hold t+0.553: force lin 12 ang 62, broken 0, lowerarm_l bodies his (705 998 96) 0 cm/s copy (705 997 96) 109 cm/s, 1.3 cm apart
[   26.621] [t18100] Cut hold t+0.568: force lin 13 ang 55, broken 0, lowerarm_l bodies his (706 999 96) 0 cm/s copy (705 998 96) 97 cm/s, 0.9 cm apart
[   26.636] [t18100] Cut hold t+0.583: force lin 18 ang 167, broken 0, lowerarm_l bodies his (707 999 96) 0 cm/s copy (706 999 96) 62 cm/s, 1.3 cm apart
[   26.650] [t18100] Cut hold t+0.596: force lin 865 ang 6894, broken 0, lowerarm_l bodies his (707 1001 96) 0 cm/s copy (707 999 95) 64 cm/s, 2.4 cm apart
[   26.663] [t18100] Cut hold t+0.610: force lin 865 ang 6894, broken 0, lowerarm_l bodies his (708 1002 96) 0 cm/s copy (707 1000 94) 81 cm/s, 2.8 cm apart
[   26.677] [t18100] Cut hold t+0.624: force lin 865 ang 6894, broken 0, lowerarm_l bodies his (708 1003 96) 0 cm/s copy (706 1000 93) 96 cm/s, 3.9 cm apart
```

### r36_vr_arm_cut_2

```
[   29.039] [t13844] Cut hold t+1.236: force lin 13 ang 96, broken 0, lowerarm_l bodies his (473 464 93) 0 cm/s copy (473 464 93) 31 cm/s, 0.3 cm apart
[   29.053] [t13844] Cut hold t+1.250: force lin 14 ang 107, broken 0, lowerarm_l bodies his (473 464 93) 0 cm/s copy (473 464 94) 29 cm/s, 0.2 cm apart
[   29.070] [t13844] Cut hold t+1.267: force lin 13 ang 101, broken 0, lowerarm_l bodies his (473 464 93) 0 cm/s copy (473 464 93) 18 cm/s, 0.0 cm apart
[   29.080] [t13844] Cut hold t+1.277: force lin 12 ang 87, broken 0, lowerarm_l bodies his (472 463 93) 0 cm/s copy (473 464 93) 6 cm/s, 0.5 cm apart
[   29.094] [t13844] Cut hold t+1.291: force lin 15 ang 131, broken 0, lowerarm_l bodies his (472 463 93) 0 cm/s copy (472 463 93) 41 cm/s, 0.2 cm apart
[   29.108] [t13844] Cut hold t+1.305: force lin 12 ang 90, broken 0, lowerarm_l bodies his (472 463 93) 0 cm/s copy (472 463 93) 21 cm/s, 0.3 cm apart
[   29.123] [t13844] Cut hold t+1.320: force lin 13 ang 96, broken 0, lowerarm_l bodies his (472 464 93) 0 cm/s copy (471 463 93) 28 cm/s, 0.5 cm apart
[   29.136] [t13844] Cut hold t+1.333: force lin 847 ang 9233, broken 0, lowerarm_l bodies his (471 464 93) 0 cm/s copy (470 464 93) 65 cm/s, 1.4 cm apart
[   29.152] [t13844] Cut hold t+1.348: force lin 847 ang 9233, broken 0, lowerarm_l bodies his (471 464 93) 0 cm/s copy (470 463 92) 70 cm/s, 2.1 cm apart
[   29.165] [t13844] Cut hold t+1.362: force lin 847 ang 9233, broken 0, lowerarm_l bodies his (471 465 93) 0 cm/s copy (470 463 91) 78 cm/s, 2.9 cm apart
```

### r36_vr_arm_cut_6

```
[   27.239] [t33436] Cut hold t+1.277: force lin 20 ang 178, broken 0, lowerarm_l bodies his (472 463 94) 0 cm/s copy (472 463 94) 48 cm/s, 0.2 cm apart
[   27.252] [t33436] Cut hold t+1.291: force lin 12 ang 84, broken 0, lowerarm_l bodies his (472 463 94) 0 cm/s copy (472 463 94) 13 cm/s, 0.1 cm apart
[   27.269] [t33436] Cut hold t+1.308: force lin 14 ang 128, broken 0, lowerarm_l bodies his (472 463 94) 0 cm/s copy (472 463 94) 8 cm/s, 0.2 cm apart
[   27.280] [t33436] Cut hold t+1.319: force lin 13 ang 106, broken 0, lowerarm_l bodies his (472 463 94) 0 cm/s copy (472 463 94) 11 cm/s, 0.4 cm apart
[   27.295] [t33436] Cut hold t+1.333: force lin 14 ang 116, broken 0, lowerarm_l bodies his (472 464 94) 0 cm/s copy (472 463 94) 24 cm/s, 0.4 cm apart
[   27.308] [t33436] Cut hold t+1.346: force lin 12 ang 82, broken 0, lowerarm_l bodies his (472 464 94) 0 cm/s copy (472 463 94) 21 cm/s, 0.4 cm apart
[   27.322] [t33436] Cut hold t+1.361: force lin 15 ang 108, broken 0, lowerarm_l bodies his (472 464 94) 0 cm/s copy (472 464 94) 29 cm/s, 0.7 cm apart
[   27.337] [t33436] Cut hold t+1.376: force lin 773 ang 14549, broken 0, lowerarm_l bodies his (472 465 94) 0 cm/s copy (472 469 95) 385 cm/s, 4.5 cm apart
[   27.355] [t33436] Cut hold t+1.393: force lin 773 ang 14549, broken 0, lowerarm_l bodies his (472 465 93) 0 cm/s copy (473 474 95) 377 cm/s, 8.9 cm apart
[   27.366] [t33436] Cut hold t+1.404: force lin 773 ang 14549, broken 0, lowerarm_l bodies his (472 466 93) 0 cm/s copy (474 479 96) 368 cm/s, 13.5 cm apart
```

## Next step that would tell

- Count every hit event on his mesh during the cut (whatever it hit), to show whether his posed bodies send hit events at all.
- Log the cut-off copy's own hit events (it simulates, so they should fire) with the bone it touched and the impulse.
- Or try the cure directly: switch off collision between the copy and his mesh while he is posed, and see if the breaks stop.

## results (verbatim)

```
r36_vr_arm_cut_1                         shared  pass      pass 2 fail 0   10 s spawn 482 958 fps 69.9
r36_vr_arm_cut_2                         shared  pass      pass 2 fail 0   10 s spawn 460 477 fps 69.5
r36_vr_arm_cut_3                         shared  pass      pass 2 fail 0    9 s spawn 722 1001 fps 70
r36_vr_arm_cut_4                         shared  pass      pass 2 fail 0   11 s spawn 945 490 fps 71
r36_vr_arm_cut_5                         shared  pass      pass 2 fail 0   10 s spawn 722 1001 fps 70.4
r36_vr_arm_cut_6                         shared  pass      pass 2 fail 0   10 s spawn 460 477 fps 68.4
r36_flat_arm_cut_1                       shared  pass      pass 1 fail 0   10 s spawn 460 477 fps 69.6
r36_flat_arm_cut_2                       shared  SLOW      pass 1 fail 0   10 s spawn 945 490 fps 64.6
```
