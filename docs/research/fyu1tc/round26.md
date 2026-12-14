# fyu1tc round 26: the game's capsule placement read, not applied (test, not installed)

Built commit **cc1b4351**, main.dll SHA1 FD3FB4360A6824CD2238E2FC1E94F1BAC5FB71EC.
- Installed stays 0B4119A8, as expected. This round installs nothing.
- All 8 cases passed their own checks at 70.9-71.7 fps. Half Sword was not running.

## Answer

**The rewrite worked, but it did not fix the fake speed or the drop.** So the 10 cm capsule drop from round 25 is not the main cause.

**Did the rewrite take?** Yes, every tick.
- With `hsvr.capsule_take 1`, the capsule call in his tick now asks for the place the capsule already is. In the take cases, all 109 of the traced calls read `NewLocation=(... 78.75) bTeleport=0` instead of round 25's 68.75.
- The capsule stays at 78.75, with velocity 0.
- The "Capsule take" lines (logged once a second) read, verbatim:
  `Capsule take: the game asked (923.13 927.39 68.75), placed where it is (923.13 927.39 78.75)`
  `Capsule take: after the game's call it sits at (923.13 927.39 78.75), 10.00 cm from what the game asked`
- So nothing moves the capsule down and back any more: the call now moves it 0.00 cm.

**Reported speed:** it dropped only about 15-20%. The reported speed and the real move are still far apart.
- Standing, take vs control (reported / real, cm/s):
  - pelvis 77 / 1 vs 98 / 1
  - forearm 563 / 49 vs 637 / 57
  - right hand 493 / 83 vs 605 / 85
  - foot 64 / 5 vs 77 / 7
- Flat reads 2-4.
- The capsule move was at most a small part of it. Something else gives his posed bodies the big downward speed.

**Cut-off parts: no better.**
- Forearm, with take: 24 cm at the cut, then 118-123 at 0.5 s and 152-169 after. Control: 24, 73, then 136-139.
- Foot, with take: 37, then 61-63. Control: 37, 48-50.
- Flat keeps them at 21-23 cm (forearm) and 32-35 cm (foot).
- The hold force jumps and freezes right after the game makes the hold breakable (t+0.229-0.231) in every forearm and foot case, take or not:
  - forearm 116-120 before, then 792-825 frozen (control 52, then 874)
  - foot 281, then 954 (control 319, then 931)

**Thigh with take:**
- Min pelvis_abs_z 14.4. No Fallen change was logged.
- The thigh copy stays near the stump (8-41 cm), as before.

## Body trace: reported vs real move (cm/s, averaged over 1.5 s)

| case | pelvis | left forearm | right hand | right foot |
|---|---|---|---|---|
| r26_vr_body_trace_ctl | 98 / 1 | 637 / 57 | 605 / 85 | 77 / 7 |
| r26_vr_body_trace_take | 77 / 1 | 563 / 49 | 493 / 83 | 64 / 5 |
| r26_vrcut_body_trace_take | 88 / 1 | 262 / 30 | 657 / 120 | 73 / 7 |

### r26_vr_body_trace_take, first 20 ticks

| dt s | capsule z | pelvis sim, reported / moved | forearm | hand | foot |
|---|---|---|---|---|---|
| 0.0000 | 78.75 | s0, 80 / -1 | 626 / -1 | 564 / -1 | 67 / -1 |
| 0.0058 | 78.75 | s0, 79 / 15 | 625 / 605 | 574 / 378 | 66 / 100 |
| 0.0134 | 78.75 | s0, 184 / 1 | 534 / 52 | 483 / 251 | 166 / 9 |
| 0.0141 | 78.75 | s0, 104 / 3 | 572 / 113 | 481 / 158 | 87 / 19 |
| 0.0139 | 78.75 | s0, 83 / 3 | 601 / 121 | 558 / 159 | 66 / 20 |
| 0.0140 | 78.75 | s0, 82 / 3 | 612 / 119 | 578 / 161 | 65 / 20 |
| 0.0143 | 78.75 | s0, 87 / 3 | 619 / 117 | 572 / 159 | 68 / 19 |
| 0.0134 | 78.75 | s0, 89 / 3 | 622 / 128 | 576 / 170 | 70 / 21 |
| 0.0137 | 78.75 | s0, 91 / 3 | 625 / 116 | 582 / 166 | 71 / 19 |
| 0.0142 | 78.75 | s0, 92 / 3 | 626 / 116 | 582 / 161 | 72 / 19 |
| 0.0139 | 78.75 | s0, 93 / 3 | 626 / 123 | 582 / 163 | 73 / 20 |
| 0.0138 | 78.75 | s0, 94 / 3 | 627 / 120 | 568 / 164 | 74 / 20 |
| 0.0146 | 78.75 | s0, 94 / 3 | 627 / 113 | 569 / 154 | 74 / 19 |
| 0.0140 | 78.75 | s0, 94 / 3 | 626 / 126 | 569 / 160 | 74 / 21 |
| 0.0140 | 78.75 | s0, 95 / 3 | 625 / 120 | 570 / 157 | 74 / 20 |
| 0.0130 | 78.75 | s0, 95 / 3 | 624 / 125 | 568 / 168 | 74 / 20 |
| 0.0142 | 78.75 | s0, 95 / 3 | 622 / 114 | 571 / 151 | 74 / 19 |
| 0.0137 | 78.75 | s0, 95 / 3 | 621 / 125 | 576 / 155 | 73 / 20 |
| 0.0140 | 78.75 | s0, 94 / 3 | 619 / 119 | 585 / 149 | 73 / 19 |
| 0.0137 | 78.75 | s0, 94 / 3 | 618 / 122 | 591 / 151 | 72 / 20 |

### r26_vr_body_trace_ctl, first 20 ticks

| dt s | capsule z | pelvis sim, reported / moved | forearm | hand | foot |
|---|---|---|---|---|---|
| 0.0000 | 78.75 | s0, 92 / -1 | 642 / -1 | 570 / -1 | 70 / -1 |
| 0.0064 | 78.75 | s0, 92 / 0 | 643 / 99 | 571 / 40 | 70 / 0 |
| 0.0128 | 78.75 | s0, 194 / 0 | 544 / 10 | 478 / 37 | 177 / 0 |
| 0.0139 | 78.75 | s0, 110 / 0 | 571 / 18 | 528 / 20 | 90 / 0 |
| 0.0141 | 78.75 | s0, 97 / 0 | 601 / 19 | 555 / 20 | 73 / 0 |
| 0.0139 | 78.75 | s0, 98 / 0 | 619 / 19 | 565 / 20 | 73 / 0 |
| 0.0137 | 78.75 | s0, 99 / 0 | 631 / 20 | 577 / 21 | 75 / 0 |
| 0.0138 | 78.75 | s0, 101 / 0 | 641 / 18 | 586 / 21 | 77 / 0 |
| 0.0142 | 78.75 | s0, 103 / 0 | 648 / 18 | 592 / 21 | 79 / 0 |
| 0.0138 | 78.75 | s0, 105 / 0 | 654 / 19 | 597 / 22 | 80 / 0 |
| 0.0142 | 78.75 | s0, 106 / 0 | 659 / 18 | 602 / 22 | 81 / 0 |
| 0.0137 | 78.75 | s0, 107 / 0 | 662 / 19 | 606 / 23 | 82 / 0 |
| 0.0136 | 78.75 | s0, 108 / 0 | 665 / 17 | 611 / 23 | 83 / 0 |
| 0.0145 | 78.75 | s0, 108 / 0 | 667 / 16 | 615 / 22 | 83 / 0 |
| 0.0133 | 78.75 | s0, 108 / 0 | 669 / 19 | 619 / 25 | 83 / 0 |
| 0.0138 | 78.75 | s0, 109 / 0 | 670 / 16 | 623 / 24 | 83 / 0 |
| 0.0147 | 78.75 | s0, 109 / 0 | 671 / 16 | 626 / 23 | 83 / 0 |
| 0.0131 | 78.75 | s0, 108 / 0 | 672 / 19 | 631 / 26 | 83 / 0 |
| 0.0148 | 78.75 | s0, 108 / 0 | 672 / 15 | 634 / 24 | 83 / 0 |
| 0.0132 | 78.75 | s0, 108 / 0 | 672 / 19 | 637 / 26 | 83 / 0 |

## Cut cases

| case | copy distance from stump every ~0.5 s (cm) | hold force just before breakable | force freezes at | broken | min pelvis_abs_z |
|---|---|---|---|---|---|
| r26_vr_arm_cut_ctl | 24, 73, 136, 138, 139 | lin 52 ang 346 | t+0.231, lin 874 ang 2197 | 00000 | - |
| r26_vr_arm_cut_take | 24, 118, 155, 152, 153 | lin 116 ang 524 | t+0.231, lin 825 ang 707 | 00000 | - |
| r26_vr_foot_cut_ctl | 37, 48, 50, 49, 49, 49, 49, 49, 49 | lin 319 ang 1742 | t+0.229, lin 931 ang 198 | 000000000 | - |
| r26_vr_foot_cut_take | 37, 61, 62, 62, 63, 63, 63, 63, 63 | lin 281 ang 1539 | t+0.230, lin 954 ang 274 | 000000000 | - |
| r26_vr_thigh_take | 9, 8, 26, 41, 33, 20, 24, 26, 26, 27 | lin 141 ang 2201 | never | 0000000000 | 14.4 |
| r26_vrcut_body_trace_take | 24, 123, 164, 162, 167, 169, 168 | lin 120 ang 745 | t+0.230, lin 792 ang 5944 | 0000000 | - |

## results
```
r26_vr_body_trace_take                   shared  pass      pass 1 fail 0   11 s spawn 923 927 fps 71.7
r26_vr_body_trace_ctl                    shared  pass      pass 1 fail 0   11 s spawn 482 958 fps 71.7
r26_vrcut_body_trace_take                shared  pass      pass 1 fail 0   11 s spawn 945 490 fps 71.5
r26_vr_foot_cut_take                     shared  pass      pass 1 fail 0   12 s spawn 722 442 fps 71.5
r26_vr_foot_cut_ctl                      shared  pass      pass 1 fail 0   12 s spawn 923 927 fps 71.4
r26_vr_thigh_take                        shared  pass      pass 488 fail 0   24 s spawn 460 477 fps 71.5
r26_vr_arm_cut_take                      shared  pass      pass 2 fail 0   10 s spawn 722 1001 fps 71.5
r26_vr_arm_cut_ctl                       shared  pass      pass 2 fail 0   10 s spawn 482 958 fps 70.9
```
