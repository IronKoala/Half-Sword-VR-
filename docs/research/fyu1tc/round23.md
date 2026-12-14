# fyu1tc round 23: where the posed body's fake speed comes from (no install)

Built commit **d57d37c2**, main.dll SHA1 B1369C3422CD3D89633D548AAAF3A2942895E534 (test only).
- The installed dll was **0B4119A8**, not the 617F3CC7 the round expected. Another thread must have installed since round 22.
- Nothing was installed by this round.
- All 4 cases passed at 71.5-71.8 fps. Half Sword was not running.
- Each case traced about 108 ticks (1.5 s) with `hsvr.body_trace`.

## Answer

**In VR the posed bodies report a velocity that is not their motion, and it points mostly straight down.**
- Standing still, his pelvis and right foot bodies do **not move at all**: the same position to 0.1 cm every tick, "moved 0 cm/s".
- Yet every tick they report about **97-100 cm/s (pelvis)** and **70-80 cm/s (foot)**, nearly all of it downward.
- The left forearm and right hand move for real at 10-25 cm/s tick to tick (31-127 cm/s averaged over 1.5 s), but report **550-690 cm/s**. That is again mostly downward, even while the forearm is rising.
- One exception: after a forearm cut (r23_vrcut_body_trace) the stump forearm reports 250-330 cm/s, mostly sideways, not downward.
- The value is steady tick to tick, not a spike.

**The body does not jump back and forth inside a frame, as far as one sample per tick can show.** Its position stays put or creeps smoothly. The reported velocity is simply a different number from the real move.
- I take it to be the velocity the physics engine holds for the posed (kinematic) body, not a measured motion. This is an inference: nothing in the trace shows where the engine gets it.
- The strong downward bias in every body suggests something like gravity, or a pull toward a lower target, that the pose undoes each tick.

**In flat** the same bodies simulate and report 2-4 cm/s, matching what they actually move (1-9 cm/s).

Average over each case (cm/s; "down" = the downward part of the reported velocity):

| case | pelvis | left forearm | right hand | right foot |
|---|---|---|---|---|
| r23_flat_body_trace | reported 2 (down 1) vs moved 1 | reported 4 (down 3) vs moved 2 | reported 4 (down 3) vs moved 1 | reported 3 (down 0) vs moved 3 |
| r23_vr_body_trace_1 | reported 97 (down 94) vs moved 1 | reported 648 (down 617) vs moved 57 | reported 612 (down 460) vs moved 79 | reported 75 (down 58) vs moved 7 |
| r23_vr_body_trace_2 | reported 99 (down 96) vs moved 1 | reported 692 (down 661) vs moved 57 | reported 617 (down 492) vs moved 74 | reported 76 (down 60) vs moved 7 |
| r23_vrcut_body_trace | reported 106 (down 102) vs moved 1 | reported 334 (down -35) vs moved 31 | reported 666 (down 471) vs moved 127 | reported 87 (down 66) vs moved 7 |

## Who moves his mesh or capsule each tick

In the traced 1.5 s the only calls on his body each tick are the same in flat and VR:
- The capsule is placed (`K2_SetWorldLocation on CollisionCylinder`).
- The foot and knee IK helper components are placed.

**Nothing calls a move on his mesh (CharacterMesh0) itself** in either mode. The trace does not show whether a call is a teleport.

VR has one extra call every tick: `SetLinearXLimit` on another constraint (NODE_AddPhysicsConstraintComponent-77, not the cut hold). It is probably the mod's grip joint; I did not confirm which.

So the posed bodies are moved by the pose itself, not by a traced engine move call. Nothing traced explains the downward velocity.

## First 30 ticks per case

Each cell: sim flag, reported velocity (x y z) = |v| / speed from the body's own move (cm/s). The first tick has no previous position (-1).

### r23_flat_body_trace

| dt s | pelvis | lowerarm_l | hand_r | foot_r |
|---|---|---|---|---|
| 0.0000 | s1 (-0 1 -1) = 2 / -1 | s1 (-0 2 -3) = 4 / -1 | s1 (-2 2 -3) = 4 / -1 | s1 (1 3 -1) = 3 / -1 |
| 0.0050 | s1 (-0 1 -1) = 2 / 4 | s1 (-0 2 -3) = 4 / 4 | s1 (-2 2 -3) = 4 / 4 | s1 (1 2 -0) = 3 / 9 |
| 0.0136 | s1 (-0 1 -1) = 2 / 2 | s1 (-0 2 -2) = 3 / 2 | s1 (-2 2 -2) = 3 / 2 | s1 (1 4 -0) = 4 / 5 |
| 0.0140 | s1 (-0 2 -1) = 2 / 2 | s1 (-1 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 2 -1) = 3 / 3 |
| 0.0137 | s1 (-0 1 -1) = 2 / 1 | s1 (-1 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 3 -1) = 3 / 3 |
| 0.0140 | s1 (-0 1 -1) = 2 / 1 | s1 (-1 2 -3) = 3 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 3 -1) = 3 / 2 |
| 0.0141 | s1 (-0 2 -1) = 2 / 1 | s1 (-1 2 -3) = 3 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 2 -1) = 3 / 2 |
| 0.0139 | s1 (-0 2 -1) = 2 / 2 | s1 (-1 2 -3) = 3 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 2 -0) = 2 / 3 |
| 0.0136 | s1 (-0 2 -1) = 2 / 2 | s1 (-1 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 3 -0) = 3 / 3 |
| 0.0139 | s1 (-0 2 -1) = 2 / 2 | s1 (-1 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 3 -1) = 4 / 3 |
| 0.0142 | s1 (-0 2 -1) = 2 / 2 | s1 (-1 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 4 -0) = 4 / 4 |
| 0.0140 | s1 (-0 2 -1) = 2 / 2 | s1 (-1 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 4 -0) = 4 / 4 |
| 0.0138 | s1 (-0 2 -1) = 2 / 2 | s1 (-1 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 4 -1) = 4 / 4 |
| 0.0142 | s1 (-0 2 -1) = 2 / 2 | s1 (-1 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 4 -0) = 4 / 3 |
| 0.0140 | s1 (-0 2 -1) = 2 / 2 | s1 (-1 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 4 -1) = 4 / 3 |
| 0.0140 | s1 (-0 2 -1) = 2 / 2 | s1 (-1 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 2 -0) = 3 / 3 |
| 0.0133 | s1 (-0 2 -1) = 2 / 2 | s1 (-1 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 4 -0) = 4 / 4 |
| 0.0137 | s1 (-0 2 -1) = 2 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (0 3 -1) = 4 / 3 |
| 0.0139 | s1 (-0 2 -1) = 2 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 3 -0) = 3 / 3 |
| 0.0139 | s1 (-0 2 -1) = 2 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 3 -1) = 3 / 3 |
| 0.0138 | s1 (-0 2 -1) = 2 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 4 -0) = 4 / 4 |
| 0.0142 | s1 (-0 2 -1) = 2 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 3 -0) = 3 / 3 |
| 0.0135 | s1 (-0 2 -1) = 2 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 3 -1) = 4 / 3 |
| 0.0145 | s1 (-0 2 -1) = 2 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 2 -0) = 3 / 3 |
| 0.0133 | s1 (-0 2 -1) = 2 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 4 -0) = 4 / 3 |
| 0.0140 | s1 (-0 2 -1) = 2 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 4 -1) = 4 / 3 |
| 0.0141 | s1 (-0 2 -1) = 2 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 3 -1) = 3 / 3 |
| 0.0137 | s1 (-0 2 -1) = 2 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 4 -0) = 4 / 3 |
| 0.0144 | s1 (-0 2 -1) = 2 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 3 -0) = 3 / 3 |
| 0.0143 | s1 (-0 2 -1) = 2 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (-2 2 -3) = 4 / 2 | s1 (1 3 -1) = 4 / 3 |

### r23_vr_body_trace_1

| dt s | pelvis | lowerarm_l | hand_r | foot_r |
|---|---|---|---|---|
| 0.0000 | s0 (-24 -10 -89) = 93 / -1 | s0 (-85 143 -615) = 638 / -1 | s0 (-54 -184 -553) = 585 / -1 | s0 (-20 -42 -53) = 71 / -1 |
| 0.0051 | s0 (-24 -10 -89) = 93 / 0 | s0 (-85 142 -617) = 639 / 121 | s0 (-55 -184 -553) = 585 / 45 | s0 (-20 -42 -53) = 71 / 0 |
| 0.0138 | s0 (-18 -8 -157) = 158 / 0 | s0 (-73 100 -575) = 588 / 9 | s0 (-64 -127 -506) = 526 / 24 | s0 (-13 -41 -129) = 136 / 0 |
| 0.0138 | s0 (-22 -9 -105) = 107 / 0 | s0 (-76 127 -584) = 603 / 22 | s0 (-63 -167 -526) = 555 / 18 | s0 (-16 -38 -74) = 85 / 0 |
| 0.0139 | s0 (-24 -9 -96) = 100 / 0 | s0 (-84 136 -603) = 624 / 23 | s0 (-57 -179 -540) = 572 / 17 | s0 (-20 -39 -61) = 75 / 0 |
| 0.0142 | s0 (-24 -10 -96) = 100 / 0 | s0 (-83 138 -612) = 633 / 20 | s0 (-58 -181 -544) = 576 / 17 | s0 (-20 -40 -60) = 75 / 0 |
| 0.0137 | s0 (-24 -10 -97) = 101 / 0 | s0 (-83 139 -620) = 640 / 22 | s0 (-59 -183 -550) = 582 / 18 | s0 (-20 -41 -61) = 76 / 0 |
| 0.0141 | s0 (-24 -10 -98) = 102 / 0 | s0 (-83 138 -626) = 647 / 20 | s0 (-61 -182 -554) = 586 / 17 | s0 (-20 -42 -62) = 77 / 0 |
| 0.0136 | s0 (-24 -10 -99) = 103 / 0 | s0 (-83 138 -631) = 651 / 22 | s0 (-63 -180 -556) = 588 / 18 | s0 (-20 -42 -63) = 78 / 0 |
| 0.0139 | s0 (-24 -10 -100) = 104 / 0 | s0 (-84 138 -635) = 655 / 20 | s0 (-65 -179 -558) = 589 / 18 | s0 (-20 -42 -64) = 79 / 0 |
| 0.0138 | s0 (-24 -10 -101) = 104 / 0 | s0 (-84 138 -638) = 658 / 21 | s0 (-66 -177 -558) = 589 / 18 | s0 (-20 -42 -64) = 80 / 0 |
| 0.0143 | s0 (-24 -10 -101) = 105 / 0 | s0 (-84 137 -641) = 660 / 19 | s0 (-68 -175 -558) = 589 / 18 | s0 (-20 -42 -65) = 80 / 0 |
| 0.0137 | s0 (-24 -10 -102) = 105 / 0 | s0 (-84 137 -642) = 662 / 21 | s0 (-72 -174 -558) = 589 / 19 | s0 (-20 -42 -65) = 80 / 0 |
| 0.0137 | s0 (-23 -10 -102) = 105 / 0 | s0 (-84 137 -644) = 664 / 20 | s0 (-77 -172 -559) = 590 / 19 | s0 (-20 -42 -65) = 80 / 0 |
| 0.0139 | s0 (-23 -10 -102) = 105 / 0 | s0 (-83 137 -645) = 665 / 19 | s0 (-82 -171 -560) = 591 / 19 | s0 (-20 -42 -65) = 80 / 0 |
| 0.0145 | s0 (-23 -10 -102) = 105 / 0 | s0 (-83 137 -647) = 666 / 18 | s0 (-88 -170 -562) = 593 / 19 | s0 (-20 -42 -65) = 80 / 0 |
| 0.0134 | s0 (-23 -9 -102) = 105 / 0 | s0 (-83 136 -647) = 667 / 21 | s0 (-93 -171 -564) = 597 / 20 | s0 (-19 -42 -65) = 80 / 0 |
| 0.0144 | s0 (-23 -9 -101) = 104 / 0 | s0 (-83 136 -648) = 668 / 18 | s0 (-99 -171 -566) = 599 / 19 | s0 (-19 -42 -65) = 80 / 0 |
| 0.0132 | s0 (-23 -9 -101) = 104 / 0 | s0 (-83 136 -648) = 668 / 21 | s0 (-105 -170 -567) = 602 / 21 | s0 (-19 -42 -65) = 79 / 0 |
| 0.0143 | s0 (-23 -9 -101) = 104 / 0 | s0 (-83 136 -649) = 668 / 17 | s0 (-111 -170 -569) = 604 / 20 | s0 (-19 -42 -64) = 79 / 0 |
| 0.0137 | s0 (-23 -9 -100) = 103 / 0 | s0 (-83 137 -649) = 669 / 19 | s0 (-117 -170 -571) = 607 / 21 | s0 (-19 -42 -64) = 79 / 0 |
| 0.0140 | s0 (-23 -9 -100) = 103 / 0 | s0 (-84 136 -650) = 669 / 18 | s0 (-122 -170 -573) = 610 / 21 | s0 (-19 -42 -64) = 78 / 0 |
| 0.0139 | s0 (-23 -9 -99) = 102 / 0 | s0 (-84 136 -650) = 669 / 19 | s0 (-126 -170 -576) = 613 / 21 | s0 (-18 -42 -63) = 78 / 0 |
| 0.0136 | s0 (-23 -9 -99) = 102 / 0 | s0 (-84 136 -650) = 669 / 17 | s0 (-130 -170 -579) = 617 / 22 | s0 (-18 -42 -63) = 78 / 0 |
| 0.0138 | s0 (-23 -9 -99) = 101 / 0 | s0 (-85 136 -650) = 669 / 17 | s0 (-133 -169 -582) = 621 / 22 | s0 (-18 -42 -62) = 77 / 0 |
| 0.0143 | s0 (-23 -9 -98) = 101 / 0 | s0 (-86 136 -649) = 669 / 17 | s0 (-134 -173 -588) = 627 / 22 | s0 (-18 -42 -62) = 77 / 0 |
| 0.0146 | s0 (-23 -9 -98) = 101 / 0 | s0 (-86 136 -649) = 669 / 17 | s0 (-136 -174 -591) = 631 / 22 | s0 (-18 -42 -61) = 76 / 0 |
| 0.0132 | s0 (-23 -9 -97) = 100 / 0 | s0 (-87 136 -649) = 669 / 18 | s0 (-139 -174 -595) = 635 / 24 | s0 (-18 -42 -61) = 76 / 0 |
| 0.0136 | s0 (-23 -9 -97) = 100 / 0 | s0 (-87 136 -649) = 668 / 16 | s0 (-141 -174 -598) = 639 / 23 | s0 (-19 -42 -60) = 75 / 0 |
| 0.0144 | s0 (-23 -9 -97) = 100 / 0 | s0 (-88 136 -648) = 668 / 16 | s0 (-136 -173 -597) = 636 / 51 | s0 (-19 -41 -60) = 76 / 0 |

### r23_vr_body_trace_2

| dt s | pelvis | lowerarm_l | hand_r | foot_r |
|---|---|---|---|---|
| 0.0000 | s0 (25 10 -88) = 92 / -1 | s0 (83 -182 -646) = 676 / -1 | s0 (53 213 -559) = 601 / -1 | s0 (21 43 -52) = 70 / -1 |
| 0.0061 | s0 (25 10 -88) = 92 / 0 | s0 (82 -181 -649) = 679 / 129 | s0 (54 212 -559) = 601 / 36 | s0 (21 42 -52) = 70 / 0 |
| 0.0132 | s0 (16 7 -194) = 194 / 0 | s0 (66 -114 -576) = 591 / 12 | s0 (68 115 -484) = 502 / 28 | s0 (9 40 -171) = 176 / 0 |
| 0.0142 | s0 (23 8 -110) = 112 / 0 | s0 (66 -144 -587) = 608 / 21 | s0 (66 181 -517) = 552 / 16 | s0 (14 36 -83) = 91 / 0 |
| 0.0143 | s0 (25 9 -96) = 99 / 0 | s0 (74 -160 -615) = 639 / 24 | s0 (57 201 -534) = 574 / 16 | s0 (20 38 -62) = 75 / 0 |
| 0.0135 | s0 (25 9 -96) = 99 / 0 | s0 (74 -165 -632) = 657 / 25 | s0 (56 207 -541) = 582 / 17 | s0 (22 39 -59) = 74 / 0 |
| 0.0136 | s0 (25 10 -97) = 101 / 0 | s0 (74 -167 -645) = 670 / 23 | s0 (57 208 -549) = 590 / 17 | s0 (22 40 -60) = 76 / 0 |
| 0.0141 | s0 (25 10 -99) = 102 / 0 | s0 (74 -168 -655) = 681 / 22 | s0 (59 208 -556) = 597 / 17 | s0 (21 41 -62) = 77 / 0 |
| 0.0140 | s0 (25 10 -100) = 104 / 0 | s0 (74 -167 -664) = 689 / 23 | s0 (61 207 -561) = 602 / 17 | s0 (21 42 -64) = 79 / 0 |
| 0.0139 | s0 (25 10 -102) = 105 / 0 | s0 (74 -167 -670) = 694 / 23 | s0 (63 207 -566) = 605 / 17 | s0 (21 42 -65) = 80 / 0 |
| 0.0136 | s0 (25 10 -103) = 106 / 0 | s0 (73 -166 -675) = 699 / 24 | s0 (65 206 -569) = 608 / 18 | s0 (21 42 -66) = 81 / 0 |
| 0.0142 | s0 (25 10 -104) = 107 / 0 | s0 (73 -165 -679) = 702 / 21 | s0 (67 206 -571) = 611 / 17 | s0 (21 42 -67) = 82 / 0 |
| 0.0143 | s0 (25 10 -104) = 108 / 0 | s0 (72 -164 -682) = 705 / 22 | s0 (69 205 -573) = 613 / 17 | s0 (21 42 -68) = 82 / 0 |
| 0.0139 | s0 (25 10 -105) = 108 / 0 | s0 (72 -162 -684) = 707 / 23 | s0 (71 205 -575) = 615 / 18 | s0 (21 42 -68) = 83 / 0 |
| 0.0134 | s0 (25 10 -105) = 108 / 0 | s0 (71 -161 -686) = 708 / 22 | s0 (73 204 -577) = 616 / 19 | s0 (21 42 -68) = 83 / 0 |
| 0.0140 | s0 (25 10 -105) = 108 / 0 | s0 (71 -160 -688) = 709 / 21 | s0 (75 203 -577) = 617 / 18 | s0 (21 42 -69) = 83 / 0 |
| 0.0138 | s0 (25 10 -105) = 109 / 0 | s0 (70 -158 -689) = 710 / 22 | s0 (77 201 -578) = 616 / 18 | s0 (21 42 -69) = 83 / 0 |
| 0.0141 | s0 (25 10 -105) = 108 / 0 | s0 (70 -157 -690) = 711 / 21 | s0 (79 199 -577) = 615 / 18 | s0 (21 42 -69) = 83 / 0 |
| 0.0137 | s0 (25 10 -105) = 108 / 0 | s0 (70 -156 -691) = 712 / 22 | s0 (81 197 -576) = 614 / 19 | s0 (21 42 -69) = 83 / 0 |
| 0.0138 | s0 (25 10 -105) = 108 / 0 | s0 (70 -155 -692) = 712 / 20 | s0 (82 194 -575) = 612 / 19 | s0 (21 42 -68) = 83 / 0 |
| 0.0140 | s0 (25 10 -105) = 108 / 0 | s0 (69 -154 -692) = 712 / 21 | s0 (84 191 -574) = 610 / 19 | s0 (21 42 -68) = 83 / 0 |
| 0.0138 | s0 (24 10 -104) = 107 / 0 | s0 (69 -153 -692) = 712 / 19 | s0 (86 189 -573) = 609 / 19 | s0 (21 42 -68) = 83 / 0 |
| 0.0141 | s0 (24 10 -104) = 107 / 0 | s0 (69 -152 -693) = 712 / 19 | s0 (90 187 -572) = 608 / 19 | s0 (21 42 -67) = 82 / 0 |
| 0.0136 | s0 (24 10 -103) = 106 / 0 | s0 (69 -152 -693) = 713 / 20 | s0 (95 186 -572) = 609 / 20 | s0 (20 42 -67) = 82 / 0 |
| 0.0139 | s0 (24 10 -103) = 106 / 0 | s0 (68 -152 -694) = 713 / 19 | s0 (99 187 -574) = 611 / 20 | s0 (20 42 -66) = 81 / 0 |
| 0.0138 | s0 (24 10 -102) = 105 / 0 | s0 (67 -152 -694) = 714 / 19 | s0 (105 186 -575) = 613 / 20 | s0 (20 42 -66) = 81 / 0 |
| 0.0139 | s0 (24 10 -101) = 105 / 0 | s0 (67 -151 -695) = 714 / 20 | s0 (111 185 -576) = 615 / 20 | s0 (20 42 -65) = 80 / 0 |
| 0.0148 | s0 (24 9 -101) = 104 / 0 | s0 (67 -151 -695) = 714 / 16 | s0 (117 184 -577) = 617 / 19 | s0 (20 42 -64) = 80 / 0 |
| 0.0131 | s0 (24 9 -100) = 104 / 0 | s0 (66 -151 -695) = 714 / 21 | s0 (123 183 -578) = 619 / 22 | s0 (20 42 -64) = 79 / 0 |
| 0.0142 | s0 (23 9 -100) = 103 / 0 | s0 (66 -151 -696) = 715 / 17 | s0 (129 183 -580) = 622 / 21 | s0 (20 42 -63) = 79 / 0 |

### r23_vrcut_body_trace

| dt s | pelvis | lowerarm_l | hand_r | foot_r |
|---|---|---|---|---|
| 0.0000 | s0 (-20 4 -98) = 100 / -1 | s0 (-89 -276 28) = 291 / -1 | s0 (-183 -148 -565) = 612 / -1 | s0 (-38 -27 -61) = 77 / -1 |
| 0.0143 | s0 (-19 3 -95) = 97 / 0 | s0 (-98 -275 -5) = 292 / 12 | s0 (-185 -146 -565) = 612 / 32 | s0 (-38 -28 -59) = 76 / 0 |
| 0.0135 | s0 (-20 3 -97) = 99 / 0 | s0 (-86 -262 6) = 276 / 13 | s0 (-186 -142 -564) = 611 / 36 | s0 (-38 -28 -60) = 76 / 0 |
| 0.0141 | s0 (-19 2 -95) = 97 / 0 | s0 (-90 -260 -13) = 275 / 11 | s0 (-190 -138 -565) = 611 / 37 | s0 (-38 -29 -59) = 76 / 0 |
| 0.0136 | s0 (-20 2 -96) = 99 / 0 | s0 (-78 -248 -1) = 260 / 11 | s0 (-194 -132 -565) = 612 / 40 | s0 (-38 -29 -60) = 77 / 0 |
| 0.0144 | s0 (-20 1 -97) = 99 / 0 | s0 (-73 -242 5) = 253 / 10 | s0 (-200 -126 -566) = 613 / 40 | s0 (-38 -30 -61) = 78 / 0 |
| 0.0132 | s0 (-20 1 -97) = 99 / 0 | s0 (-68 -236 4) = 246 / 12 | s0 (-207 -118 -567) = 615 / 45 | s0 (-38 -31 -61) = 78 / 0 |
| 0.0140 | s0 (-21 0 -97) = 99 / 0 | s0 (-64 -230 -1) = 238 / 10 | s0 (-214 -109 -569) = 618 / 44 | s0 (-38 -31 -60) = 78 / 0 |
| 0.0139 | s0 (-20 2 -98) = 100 / 0 | s0 (-73 -266 3) = 276 / 15 | s0 (-221 -98 -571) = 620 / 46 | s0 (-38 -32 -61) = 79 / 0 |
| 0.0142 | s0 (-21 -2 -97) = 100 / 0 | s0 (-72 -265 -3) = 275 / 15 | s0 (-231 -88 -576) = 627 / 20 | s0 (-38 -33 -61) = 79 / 0 |
| 0.0139 | s0 (-21 -3 -97) = 100 / 0 | s0 (-71 -266 -6) = 276 / 24 | s0 (-240 -78 -579) = 632 / 48 | s0 (-38 -33 -61) = 79 / 0 |
| 0.0140 | s0 (-21 -5 -101) = 104 / 0 | s0 (-70 -270 -2) = 279 / 17 | s0 (-258 -61 -556) = 616 / 47 | s0 (-38 -34 -65) = 82 / 0 |
| 0.0143 | s0 (-21 -5 -99) = 101 / 0 | s0 (-72 -274 -8) = 283 / 16 | s0 (-260 -59 -567) = 626 / 44 | s0 (-37 -35 -62) = 81 / 0 |
| 0.0131 | s0 (-21 -5 -101) = 104 / 0 | s0 (-73 -278 -2) = 287 / 21 | s0 (-272 -48 -552) = 618 / 45 | s0 (-37 -36 -65) = 83 / 0 |
| 0.0143 | s0 (-21 -5 -102) = 104 / 0 | s0 (-74 -282 -0) = 292 / 17 | s0 (-281 -36 -547) = 616 / 39 | s0 (-37 -36 -65) = 83 / 0 |
| 0.0136 | s0 (-21 -5 -102) = 104 / 0 | s0 (-74 -287 3) = 296 / 21 | s0 (-291 -23 -543) = 616 / 38 | s0 (-37 -36 -66) = 84 / 0 |
| 0.0139 | s0 (-22 -4 -97) = 100 / 0 | s0 (-77 -291 -4) = 301 / 21 | s0 (-274 -16 -579) = 641 / 313 | s0 (-37 -36 -61) = 80 / 0 |
| 0.0148 | s0 (-22 -4 -103) = 106 / 0 | s0 (-73 -294 5) = 303 / 20 | s0 (-279 -18 -618) = 678 / 259 | s0 (-38 -36 -67) = 85 / 0 |
| 0.0133 | s0 (-24 -3 -94) = 97 / 0 | s0 (-76 -300 -0) = 309 / 24 | s0 (-234 -22 -629) = 671 / 306 | s0 (-38 -36 -59) = 78 / 0 |
| 0.0136 | s0 (-23 -4 -103) = 106 / 0 | s0 (-71 -304 14) = 312 / 23 | s0 (-303 19 -553) = 631 / 290 | s0 (-39 -35 -67) = 85 / 0 |
| 0.0137 | s0 (-22 -4 -100) = 102 / 0 | s0 (-68 -307 20) = 315 / 22 | s0 (-287 11 -597) = 663 / 288 | s0 (-39 -35 -64) = 83 / 0 |
| 0.0139 | s0 (-22 -4 -104) = 107 / 0 | s0 (-64 -311 20) = 318 / 24 | s0 (-334 42 -539) = 636 / 288 | s0 (-39 -35 -68) = 86 / 0 |
| 0.0140 | s0 (-22 -4 -100) = 103 / 0 | s0 (-62 -314 22) = 321 / 23 | s0 (-305 29 -595) = 669 / 277 | s0 (-39 -36 -64) = 83 / 0 |
| 0.0139 | s0 (-23 -4 -104) = 107 / 0 | s0 (-56 -317 24) = 323 / 24 | s0 (-348 54 -537) = 642 / 285 | s0 (-39 -35 -68) = 86 / 0 |
| 0.0139 | s0 (-24 -3 -100) = 102 / 0 | s0 (-52 -320 25) = 325 / 25 | s0 (-309 34 -597) = 673 / 274 | s0 (-39 -36 -64) = 83 / 0 |
| 0.0142 | s0 (-24 -3 -104) = 107 / 0 | s0 (-45 -322 28) = 326 / 26 | s0 (-352 59 -537) = 645 / 275 | s0 (-40 -35 -68) = 86 / 0 |
| 0.0135 | s0 (-25 -2 -100) = 103 / 0 | s0 (-38 -324 29) = 328 / 25 | s0 (-313 38 -595) = 673 / 279 | s0 (-40 -35 -64) = 83 / 0 |
| 0.0139 | s0 (-26 -2 -105) = 108 / 0 | s0 (-29 -326 32) = 328 / 26 | s0 (-357 64 -533) = 645 / 274 | s0 (-42 -34 -68) = 87 / 0 |
| 0.0139 | s0 (-26 -1 -100) = 103 / 0 | s0 (-21 -327 33) = 329 / 27 | s0 (-316 43 -592) = 672 / 269 | s0 (-41 -34 -64) = 84 / 0 |
| 0.0143 | s0 (-27 -1 -105) = 108 / 0 | s0 (-9 -327 36) = 329 / 28 | s0 (-360 67 -530) = 644 / 258 | s0 (-43 -33 -68) = 87 / 0 |

## Cut call lines on his capsule/mesh, about 10 ticks, r23_flat_body_trace (verbatim)
```
[   24.801] [t31460] Cut call: watching 46 engine functions for 0.6 s after each cut of his
[   24.802] [t31460] Cut call t+-0.899: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.807] [t31460] Cut call t+-0.894: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.821] [t31460] Cut call t+-0.880: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.835] [t31460] Cut call t+-0.866: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.849] [t31460] Cut call t+-0.853: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.863] [t31460] Cut call t+-0.839: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.877] [t31460] Cut call t+-0.825: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.891] [t31460] Cut call t+-0.811: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.904] [t31460] Cut call t+-0.797: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.918] [t31460] Cut call t+-0.783: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.932] [t31460] Cut call t+-0.769: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.946] [t31460] Cut call t+-0.755: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.960] [t31460] Cut call t+-0.741: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
```

## Cut call lines on his capsule/mesh, about 10 ticks, r23_vr_body_trace_1 (verbatim)
```
[   24.656] [t51984] Cut call: watching 46 engine functions for 0.6 s after each cut of his
[   24.657] [t51984] Cut call t+-0.898: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.658] [t51984] Cut call t+-0.898: SetLinearXLimit on NODE_AddPhysicsConstraintComponent-77 from ProcessEvent (C++ or the mod) @-1
[   24.662] [t51984] Cut call t+-0.893: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.663] [t51984] Cut call t+-0.893: SetLinearXLimit on NODE_AddPhysicsConstraintComponent-77 from ProcessEvent (C++ or the mod) @-1
[   24.676] [t51984] Cut call t+-0.879: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.677] [t51984] Cut call t+-0.879: SetLinearXLimit on NODE_AddPhysicsConstraintComponent-77 from ProcessEvent (C++ or the mod) @-1
[   24.690] [t51984] Cut call t+-0.866: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.690] [t51984] Cut call t+-0.865: SetLinearXLimit on NODE_AddPhysicsConstraintComponent-77 from ProcessEvent (C++ or the mod) @-1
[   24.704] [t51984] Cut call t+-0.852: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.704] [t51984] Cut call t+-0.851: SetLinearXLimit on NODE_AddPhysicsConstraintComponent-77 from ProcessEvent (C++ or the mod) @-1
[   24.718] [t51984] Cut call t+-0.838: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
[   24.718] [t51984] Cut call t+-0.837: SetLinearXLimit on NODE_AddPhysicsConstraintComponent-77 from ProcessEvent (C++ or the mod) @-1
[   24.732] [t51984] Cut call t+-0.824: K2_SetWorldLocation on CollisionCylinder from ProcessEvent (C++ or the mod) @-1
```

## Cut call lines on his capsule/mesh, about 10 ticks, r23_vrcut_body_trace (verbatim)
```
[   23.705] [t28752] Cut call: watching 46 engine functions for 0.6 s after each cut of his
[   23.705] [t28752] Cut call t+0.000: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-39 from ProcessEvent (C++ or the mod) @-1
[   23.706] [t28752] Cut call t+0.000: SetPhysicsAsset on NODE_AddSkeletalMeshComponent-39 from ProcessEvent (C++ or the mod) @-1
[   23.706] [t28752] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31 from ProcessEvent (C++ or the mod) @-1
[   23.706] [t28752] Cut call t+0.001: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31 from ProcessEvent (C++ or the mod) @-1
[   23.706] [t28752] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31_0 from ProcessEvent (C++ or the mod) @-1
[   23.706] [t28752] Cut call t+0.001: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31_0 from ProcessEvent (C++ or the mod) @-1
[   23.706] [t28752] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31_1 from ProcessEvent (C++ or the mod) @-1
[   23.706] [t28752] Cut call t+0.001: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31_1 from ProcessEvent (C++ or the mod) @-1
[   23.706] [t28752] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31_2 from ProcessEvent (C++ or the mod) @-1
[   23.706] [t28752] Cut call t+0.001: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31_2 from ProcessEvent (C++ or the mod) @-1
[   23.706] [t28752] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31_3 from ProcessEvent (C++ or the mod) @-1
[   23.706] [t28752] Cut call t+0.001: K2_AttachToComponent on NODE_AddSkeletalMeshComponent-31_3 from ProcessEvent (C++ or the mod) @-1
[   23.706] [t28752] Cut call t+0.001: SetSkeletalMeshAsset on NODE_AddSkeletalMeshComponent-31_4 from ProcessEvent (C++ or the mod) @-1
```

## results
```
r23_flat_body_trace                      shared  pass      pass 1 fail 0   11 s spawn 722 1001 fps 71.7
r23_vr_body_trace_1                      shared  pass      pass 1 fail 0   11 s spawn 722 442 fps 71.8
r23_vr_body_trace_2                      shared  pass      pass 1 fail 0   11 s spawn 722 1001 fps 71.7
r23_vrcut_body_trace                     shared  pass      pass 1 fail 0   11 s spawn 460 477 fps 71.5
```
