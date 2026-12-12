# fyu1tc round 37: does the forearm hold stop breaking if the copy can't touch his body? (research, no install)

Built tip **92bc36eb**, main.dll SHA1 7A9BD85B1B639561190A5C68C35D70B66704E349 (test only).

Installed state:
- The installed dll changed since round 36: it is now **72EDF4F2**, the d8ibvz thread's 2c8528b, installed 16:30Z.
- That build contains this thread's fix (39065391), so the posed lock is still installed.

Test conditions:
- Waited until no other test game was running (16:47Z).
- All 8 runs passed their checks at 68.0-71.4 fps. Half Sword was not running.

The switch worked: every run logs

```
[   26.399] [t40664] Cut watch: the cut-off copy ignores his body's object type 16 (test)
```

(that line is from run 1). The copy's hand came within 1.7 cm of the centre of his left thigh body in run 5, so it passed into where his thigh is: nothing stopped it.

## Short answer

**No: 5 of 8 still broke with the copy unable to touch his body**, against 10 of 12 in rounds 35-36. Flat held in 4 of 4 in rounds 35-36. Contact with his body is not the main cause.

- The breaks look the same as before: one tick at a normal 34-109 (lin), the next at 596-908, then frozen.
- 3 of 8 held. Two of those survived spikes of 252 and 211 at t+0.62.
- **Break times cluster.** This round: t+0.248, 0.554, 0.570, 0.593, 1.339. Rounds 35-36: 0.232, 0.314, 0.541, 0.596, 0.630, 0.635, 0.787, 1.316, 1.333, 1.376.
  - So 7 of 15 breaks fell in t+0.54-0.64, and 3 in t+1.32-1.38.
  - The two surviving spikes in this round were also at t+0.62.
  - This points to something that happens at the same point after every cut, not chance contact.
  - Nothing in the log marks those moments. Around t+0.45-0.60 the only calls on his mesh are the mod's own every-frame "not simulating" call.
  - The test's hand track is still moving his stump at 175-295 cm/s at its fastest. Flat's stump moves at up to about 110 cm/s and its body gives way; VR's is posed.

## Per run

| run | held / broke | break at | force at the break (lin / ang) | spikes before it (lin) | his stump fastest (cm/s) | copy forearm fastest (cm/s) | copy hand to his left thigh, closest | copy distance from the stump at 0 / 0.5 / 1 / 1.5 / 2 s |
|---|---|---|---|---|---|---|---|---|
| 1 | broke | t+0.570 | 701 / 14619 | none over 100 (38) | 188 | 143 | 6.5 cm | 24, 27, 177, 212, 212 |
| 2 | held | - | peak 19 / 230 | - | 211 | 161 | 10.4 cm | 24, 27, 26, 27, 27 |
| 3 | held | - | peak 252 / 8201 | 156 at t+0.023, 252 at t+0.62 (survived) | 214 | 188 | 8.1 cm | 24, 27, 27, 27, 27 |
| 4 | broke | t+0.554 | 887 / 8287 | 109 at t+0.027 | 255 | 240 | 13.6 cm | 24, 28, 126, 152, 152 |
| 5 | broke | t+1.339 | 596 / 13085 | none over 100 (34) | 175 | 125 | 1.7 cm (passes into the thigh) | 24, 28, 26, 63, 210 |
| 6 | broke | t+0.593 | 807 / 6799 | none over 100 (51) | 218 | 147 | 7.1 cm | 24, 28, 115, 135, 135 |
| 7 | broke | t+0.248 | 908 / 10935 | 229 at t+0.027 | 295 | 259 | 39.4 cm (copy high) | 24, 100, 139, 138, 138 |
| 8 | held | - | peak 211 / 6594 | 211 at t+0.62 (survived) | 203 | 165 | 7.7 cm | 24, 27, 26, 27, 26 |

The test runs for 2.5 s after the cut, so there is no 4 s reading.

## Each break: hold lines from 0.1 s before to 0.03 s after (verbatim)

### r37_vr_arm_noself_7

```
[   25.562] [t51932] Cut hold t+0.152: force lin 13 ang 68, broken 0, lowerarm_l bodies his (761 431 144) 0 cm/s copy (761 430 145) 54 cm/s, 0.9 cm apart
[   25.575] [t51932] Cut hold t+0.165: force lin 12 ang 80, broken 0, lowerarm_l bodies his (762 432 143) 0 cm/s copy (761 431 144) 65 cm/s, 1.3 cm apart
[   25.589] [t51932] Cut hold t+0.179: force lin 12 ang 100, broken 0, lowerarm_l bodies his (762 432 142) 0 cm/s copy (762 432 143) 92 cm/s, 1.1 cm apart
[   25.604] [t51932] Cut hold t+0.194: force lin 11 ang 113, broken 0, lowerarm_l bodies his (762 432 141) 0 cm/s copy (762 432 142) 81 cm/s, 1.4 cm apart
[   25.617] [t51932] Cut hold t+0.207: force lin 12 ang 112, broken 0, lowerarm_l bodies his (762 431 138) 0 cm/s copy (762 432 141) 104 cm/s, 3.6 cm apart
[   25.631] [t51932] Cut hold t+0.221: force lin 29 ang 243, broken 0, lowerarm_l bodies his (762 430 134) 0 cm/s copy (762 431 137) 259 cm/s, 3.2 cm apart
[   25.644] [t51932] Cut hold t+0.234: force lin 21 ang 199, broken 0, lowerarm_l bodies his (761 430 131) 0 cm/s copy (762 430 134) 231 cm/s, 3.4 cm apart
[   25.659] [t51932] Cut hold t+0.248: force lin 908 ang 10935, broken 0, lowerarm_l bodies his (760 430 127) 0 cm/s copy (761 428 130) 278 cm/s, 3.2 cm apart
[   25.673] [t51932] Cut hold t+0.263: force lin 908 ang 10935, broken 0, lowerarm_l bodies his (759 430 124) 0 cm/s copy (762 427 126) 276 cm/s, 4.4 cm apart
[   25.687] [t51932] Cut hold t+0.277: force lin 908 ang 10935, broken 0, lowerarm_l bodies his (758 431 122) 0 cm/s copy (762 426 123) 278 cm/s, 6.3 cm apart
```

### r37_vr_arm_noself_4

```
[   25.534] [t41240] Cut hold t+0.456: force lin 11 ang 110, broken 0, lowerarm_l bodies his (466 446 103) 0 cm/s copy (466 445 104) 122 cm/s, 1.4 cm apart
[   25.548] [t41240] Cut hold t+0.470: force lin 11 ang 124, broken 0, lowerarm_l bodies his (466 447 102) 0 cm/s copy (466 446 103) 99 cm/s, 1.6 cm apart
[   25.563] [t41240] Cut hold t+0.484: force lin 11 ang 148, broken 0, lowerarm_l bodies his (466 448 101) 0 cm/s copy (466 447 102) 114 cm/s, 1.8 cm apart
[   25.578] [t41240] Cut hold t+0.499: force lin 10 ang 147, broken 0, lowerarm_l bodies his (465 450 100) 0 cm/s copy (466 448 101) 129 cm/s, 1.9 cm apart
[   25.590] [t41240] Cut hold t+0.512: force lin 10 ang 143, broken 0, lowerarm_l bodies his (465 452 99) 0 cm/s copy (465 450 100) 140 cm/s, 2.0 cm apart
[   25.604] [t41240] Cut hold t+0.526: force lin 11 ang 138, broken 0, lowerarm_l bodies his (464 453 98) 0 cm/s copy (465 452 99) 145 cm/s, 2.1 cm apart
[   25.619] [t41240] Cut hold t+0.540: force lin 12 ang 123, broken 0, lowerarm_l bodies his (464 455 97) 0 cm/s copy (464 454 98) 156 cm/s, 2.1 cm apart
[   25.633] [t41240] Cut hold t+0.554: force lin 887 ang 8287, broken 0, lowerarm_l bodies his (464 457 97) 0 cm/s copy (463 456 97) 146 cm/s, 1.2 cm apart
[   25.646] [t41240] Cut hold t+0.568: force lin 887 ang 8287, broken 0, lowerarm_l bodies his (465 458 97) 0 cm/s copy (462 458 96) 139 cm/s, 2.4 cm apart
[   25.660] [t41240] Cut hold t+0.582: force lin 887 ang 8287, broken 0, lowerarm_l bodies his (465 459 97) 0 cm/s copy (462 459 95) 143 cm/s, 3.5 cm apart
```

### r37_vr_arm_noself_1

```
[   26.872] [t40664] Cut hold t+0.474: force lin 12 ang 58, broken 0, lowerarm_l bodies his (704 993 97) 0 cm/s copy (703 991 97) 109 cm/s, 1.5 cm apart
[   26.885] [t40664] Cut hold t+0.486: force lin 12 ang 56, broken 0, lowerarm_l bodies his (704 994 96) 0 cm/s copy (704 993 97) 115 cm/s, 1.5 cm apart
[   26.900] [t40664] Cut hold t+0.501: force lin 12 ang 53, broken 0, lowerarm_l bodies his (705 995 96) 0 cm/s copy (704 994 96) 112 cm/s, 1.2 cm apart
[   26.913] [t40664] Cut hold t+0.514: force lin 12 ang 49, broken 0, lowerarm_l bodies his (705 997 96) 0 cm/s copy (705 995 96) 91 cm/s, 1.5 cm apart
[   26.926] [t40664] Cut hold t+0.527: force lin 13 ang 38, broken 0, lowerarm_l bodies his (706 998 96) 0 cm/s copy (705 997 96) 110 cm/s, 0.9 cm apart
[   26.940] [t40664] Cut hold t+0.541: force lin 13 ang 47, broken 0, lowerarm_l bodies his (706 998 96) 0 cm/s copy (706 998 96) 69 cm/s, 1.0 cm apart
[   26.954] [t40664] Cut hold t+0.556: force lin 22 ang 216, broken 0, lowerarm_l bodies his (707 999 96) 0 cm/s copy (706 998 96) 61 cm/s, 1.3 cm apart
[   26.969] [t40664] Cut hold t+0.570: force lin 701 ang 14619, broken 0, lowerarm_l bodies his (708 1000 96) 0 cm/s copy (711 1000 97) 372 cm/s, 3.2 cm apart
[   26.982] [t40664] Cut hold t+0.583: force lin 701 ang 14619, broken 0, lowerarm_l bodies his (709 1001 96) 0 cm/s copy (716 1001 97) 361 cm/s, 7.3 cm apart
[   26.997] [t40664] Cut hold t+0.598: force lin 701 ang 14619, broken 0, lowerarm_l bodies his (710 1002 96) 0 cm/s copy (721 1002 97) 349 cm/s, 11.5 cm apart
```

### r37_vr_arm_noself_6

```
[   26.516] [t49000] Cut hold t+0.496: force lin 12 ang 69, broken 0, lowerarm_l bodies his (703 991 97) 0 cm/s copy (702 990 97) 125 cm/s, 2.0 cm apart
[   26.530] [t49000] Cut hold t+0.510: force lin 13 ang 80, broken 0, lowerarm_l bodies his (703 993 96) 0 cm/s copy (703 991 97) 147 cm/s, 1.5 cm apart
[   26.545] [t49000] Cut hold t+0.524: force lin 12 ang 65, broken 0, lowerarm_l bodies his (704 994 96) 0 cm/s copy (703 993 96) 112 cm/s, 1.7 cm apart
[   26.558] [t49000] Cut hold t+0.537: force lin 13 ang 70, broken 0, lowerarm_l bodies his (704 996 96) 0 cm/s copy (704 995 96) 128 cm/s, 1.5 cm apart
[   26.572] [t49000] Cut hold t+0.552: force lin 12 ang 62, broken 0, lowerarm_l bodies his (705 997 96) 0 cm/s copy (704 996 96) 111 cm/s, 1.3 cm apart
[   26.585] [t49000] Cut hold t+0.565: force lin 13 ang 54, broken 0, lowerarm_l bodies his (705 998 96) 0 cm/s copy (705 997 96) 100 cm/s, 1.2 cm apart
[   26.600] [t49000] Cut hold t+0.579: force lin 15 ang 95, broken 0, lowerarm_l bodies his (706 999 96) 0 cm/s copy (705 998 96) 89 cm/s, 1.1 cm apart
[   26.613] [t49000] Cut hold t+0.593: force lin 807 ang 6799, broken 0, lowerarm_l bodies his (707 1000 95) 0 cm/s copy (706 999 95) 70 cm/s, 1.6 cm apart
[   26.628] [t49000] Cut hold t+0.607: force lin 807 ang 6799, broken 0, lowerarm_l bodies his (708 1001 95) 0 cm/s copy (706 999 94) 86 cm/s, 2.8 cm apart
[   26.641] [t49000] Cut hold t+0.620: force lin 807 ang 6799, broken 0, lowerarm_l bodies his (709 1002 95) 0 cm/s copy (706 1000 93) 102 cm/s, 4.4 cm apart
```

### r37_vr_arm_noself_5

```
[   27.720] [t20552] Cut hold t+1.240: force lin 16 ang 157, broken 0, lowerarm_l bodies his (472 462 94) 0 cm/s copy (472 462 94) 12 cm/s, 0.2 cm apart
[   27.784] [t20552] Cut hold t+1.304: force lin 12 ang 102, broken 0, lowerarm_l bodies his (472 463 94) 0 cm/s copy (472 462 94) 11 cm/s, 1.3 cm apart
[   27.799] [t20552] Cut hold t+1.320: force lin 13 ang 50, broken 0, lowerarm_l bodies his (472 465 94) 0 cm/s copy (472 463 94) 20 cm/s, 1.3 cm apart
[   27.818] [t20552] Cut hold t+1.339: force lin 596 ang 13085, broken 0, lowerarm_l bodies his (472 465 94) 0 cm/s copy (472 468 94) 306 cm/s, 3.4 cm apart
[   27.830] [t20552] Cut hold t+1.351: force lin 596 ang 13085, broken 0, lowerarm_l bodies his (472 466 94) 0 cm/s copy (471 474 95) 300 cm/s, 8.4 cm apart
[   27.844] [t20552] Cut hold t+1.365: force lin 596 ang 13085, broken 0, lowerarm_l bodies his (472 466 93) 0 cm/s copy (471 478 94) 293 cm/s, 12.2 cm apart
```

What the lines show:
- In run 7, the early break, his stump moves down about 3-4 cm a tick and the copy speeds up to 259 cm/s before the jump.
- In runs 1, 4, 5 and 6 his stump moves 1-2 cm a tick and the copy 10-160 cm/s (run 5 barely moving at 11-20). The force is steady until the one tick where it jumps.
- His stump body reads speed 0 on every tick, since it is posed.

## What this leaves

- Not contact with his body (ruled out here, as far as one switch can).
- Not a build-up: every break is one tick.
- A timing cluster near t+0.55-0.64 and t+1.32-1.38 after the cut. Something at those times hits the joint once. Possible sources:
  - the game's cut routine doing a later step (it already does one at about t+0.22, seen in round 30);
  - the test's hand track;
  - how the posed stump is moved: a jump in place each frame rather than a speed, while the copy is joined to it.

Next tests that would split these:
- Run the same cut with the hand track held still (no arm movement after the cut). If the breaks stop, it is the stump's motion.
- Log, every tick from t+0.4 to t+0.7, the game's calls on the copy and on the hold joint. Any second step by the game's cut routine would show.
- Flat with the stump made posed (kinematic) as in VR, to see whether flat's hold then breaks at the same times.

## results (verbatim)

```
r37_vr_arm_noself_1                      shared  pass      pass 2 fail 0   10 s spawn 722 1001 fps 70.5
r37_vr_arm_noself_2                      shared  pass      pass 2 fail 0   10 s spawn 722 1001 fps 69.9
r37_vr_arm_noself_3                      shared  pass      pass 2 fail 0   10 s spawn 482 958 fps 71.4
r37_vr_arm_noself_4                      shared  pass      pass 2 fail 0   10 s spawn 460 477 fps 70.6
r37_vr_arm_noself_5                      shared  pass      pass 2 fail 0   10 s spawn 460 477 fps 68
r37_vr_arm_noself_6                      shared  pass      pass 2 fail 0   10 s spawn 722 1001 fps 70
r37_vr_arm_noself_7                      shared  pass      pass 2 fail 0   10 s spawn 722 442 fps 71.2
r37_vr_arm_noself_8                      shared  pass      pass 2 fail 0   10 s spawn 945 490 fps 71.1
```
