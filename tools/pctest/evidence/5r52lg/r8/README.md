# 5r52lg r8 summary (PC session, 2026-12-13)

- Built tip 46701595: main.dll SHA1 CD6CA99582E1FC9CF54A4B7218A6A8AF75075AE1. Test copy C:\HSTest\5r52lg, 3 runs of list-5r52lg-r8, -NoConfirm. Half Sword (his) was closed.
- Pass counts (12 cases): run1 9/12, run2 12/12, run3 10/12 (r6: 8, 10, 7). No crash; all restores True.
- Left-hand rig misses are gone: every two-hand head case latched both hands except run1 two_hand_head_70_b.
- neck_deep grab_palm_in_r: run1 +2.60 (FAIL "< 1.5": palm 2.6 cm into his neck), run2 -0.31 (pass), run3 -0.13 (pass). r6 was -3.16 / -6.30 short.
- quick_weak/_b: 6/6 snapped, both hands on his head every time.

## INSTALL GATE: FAILS, not installed
- crash: none (ok); quick_weak/_b held-both all snapped (ok); neck_deep 2/3 (ok); neck10/chest10/neck_drag pass x3 (ok).
- **Awake-foe snap with "foe_cons > 30" passing: run1 quick_strong.** "EXPECT PASS: foe_cons > 30 (is 31.2582)" at 49.809, then 0.13 s later
  "neck snaps (quick twist: both wrists 50 deg in 0.40 s ...; health 84, ... consciousness 28)" and "EXPECT FAIL: neck_snaps = 0 (is 1)".
  His consciousness was already sliding (31 -> 28) as the twist landed. The other quick_strong/_b snaps (run3) had foe_cons 12 and 0.01 (the rig check failed, so not gate failures).


## run1

### quick_weak (pass, pass 5 fail 0, spawn 1010 708, fps 71.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   29.088] [t12260] Grab: left grip on Willie_BP_C_2147481918.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   29.089] [t12260] Grab: right grip on Willie_BP_C_2147481918.CharacterMesh0 bone Head (11.4 cm from the hand), a body: handed to the game's latch
[   29.092] [t12260] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   29.092] [t12260] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   29.617] [t12260] Joints: Willie_BP_C_2147481918's neck snaps (quick twist: both wrists 50 deg in 0.51 s, his neck -13 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 39)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   28.864] [t12260] Script: 20 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:17:34.073 UTC)
[   28.864] [t12260] Script: 20 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:17:34.073 UTC)
[   29.100] [t12260] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   29.100] [t12260] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   28.919] [t12260] Script: fake hand 0 to the foe's head: grab point 6.7 cm from where it should be, 9.1 cm from its collision, shift (40, -55, 18) cm, player at (1010, 708), foe bone at (1004, 681, 153)
[   28.920] [t12260] Script: fake hand 1 to the foe's head: grab point 3.5 cm from where it should be, 5.2 cm from its collision, shift (47, -11, 23) cm, player at (1010, 708), foe bone at (1005, 663, 153)
[   29.031] [t12260] Script: fake hand 0 to the foe's head: grab point 10.1 cm from where it should be, 12.7 cm from its collision, shift (45, -53, 11) cm, player at (1010, 708), foe bone at (1011, 681, 149)
[   29.031] [t12260] Script: fake hand 1 to the foe's head: grab point 2.7 cm from where it should be, 6.1 cm from its collision, shift (55, -10, 19) cm, player at (1010, 708), foe bone at (1012, 663, 148)
```
- EXPECT FAIL: none

### quick_strong (FAIL, pass 7 fail 1, spawn 923 927, fps 70.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   49.462] [t12260] Grab: left grip on Willie_BP_C_2147480574.CharacterMesh0 bone hand_l (29.0 cm from the hand), a body: handed to the game's latch
[   49.463] [t12260] Grab: right grip on Willie_BP_C_2147480574.CharacterMesh0 bone Head (3.1 cm from the hand), a body: handed to the game's latch
[   49.466] [t12260] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   49.520] [t12260] Grab: left hand: the game latched bone Head (the mod picked hand_l; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze (fake hand 0 lines, 4): first (886.0, 939.0, 130.0), last (879.0, 941.0, 139.0), farthest from first 12 cm
- foe head after the squeeze (fake hand 1 lines, 3): first (879.0, 922.0, 130.0), last (874.0, 931.0, 125.0), farthest from first 11 cm
- "the game holds bone" lines:
```
[   49.531] [t12260] Body grab: left hand: the game holds bone Head, the mod's pick was hand_l; the hold now counts Head
```
- "nothing to grab" lines:
```
[   49.101] [t12260] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480559.Sphere still, (not scenery) AI_BP_C_2147480542.Sphere still, (not scenery) Willie_BP_C_2147480574.Threat Detector still, (not scenery) Willie_BP_C_2147480574.CollisionCylinder still, (not scenery) )
[   49.102] [t12260] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480559.Sphere still, (not scenery) AI_BP_C_2147480542.Sphere still, (not scenery) Willie_BP_C_2147480574.Threat Detector still, (not scenery) Willie_BP_C_2147480574.CollisionCylinder still, (not scenery) Willie_BP_C_2147480574.CharacterMesh0:clavicle_r still, (not scenery) Willie_BP_C_2147480574.Lock On Detector Beacon still, (not scenery) Willie_BP_C_2147480574.CharacterMesh0:clavicle_r still, (not scenery) )
```
- "Joints: ... neck snaps" lines:
```
[   49.935] [t12260] Joints: Willie_BP_C_2147480574's neck snaps (quick twist: both wrists 50 deg in 0.40 s, his neck 31 deg from straight; health 84, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 28)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   48.878] [t12260] Script: 40 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:17:54.087 UTC)
[   48.878] [t12260] Script: 40 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:17:54.087 UTC)
[   49.350] [t12260] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   49.350] [t12260] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   49.475] [t12260] Script: fake hand 1 holds something: stops following the foe's head (after 1 regrip(s))
[   49.531] [t12260] Script: fake hand 0 holds something: stops following the foe's head (after 1 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   48.933] [t12260] Script: fake hand 0 to the foe's head: grab point 3.1 cm from where it should be, 0.0 cm from its collision, shift (-21, -48, 22) cm, player at (923, 927), foe bone at (878, 933, 155)
[   48.934] [t12260] Script: fake hand 1 to the foe's head: grab point 2.9 cm from where it should be, 4.1 cm from its collision, shift (-4, 1, 19) cm, player at (923, 927), foe bone at (871, 917, 155)
[   49.045] [t12260] Script: fake hand 0 to the foe's head: grab point 5.7 cm from where it should be, 1.2 cm from its collision, shift (-25, -62, 17) cm, player at (923, 927), foe bone at (878, 939, 153)
[   49.045] [t12260] Script: fake hand 1 to the foe's head: grab point 2.8 cm from where it should be, 10.7 cm from its collision, shift (-4, 8, 17) cm, player at (923, 927), foe bone at (871, 923, 153)
```
- EXPECT FAIL:
```
[   51.721] [t12260] EXPECT FAIL: neck_snaps = 0 (is 1) - a quick 50 deg twist does not snap an awake, unhurt foe
```

### two_hand_head_70 (pass, pass 5 fail 0, spawn 722 442, fps 71.6)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   72.126] [t12260] Grab: right grip on Willie_BP_C_2147478876.CharacterMesh0 bone Head (0.2 cm from the hand), a body: handed to the game's latch
[   73.223] [t12260] Grab: left grip on Willie_BP_C_2147478876.CharacterMesh0 bone Head (1.2 cm from the hand), a body: handed to the game's latch
[   72.129] [t12260] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   73.227] [t12260] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 1, largest 7.9 cm
- foe head after the squeeze (fake hand 0 lines, 10): first (752.0, 481.0, 147.0), last (753.0, 466.0, 151.0), farthest from first 17 cm
- "the game holds bone" lines: none
- "nothing to grab" lines:
```
[   72.126] [t12260] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147478861.Sphere still, (not scenery) Willie_BP_C_2147478876.CollisionCylinder still, (not scenery) Willie_BP_C_2147478876.CharacterMesh0:upperarm_l still, (not scenery) Willie_BP_C_2147478876.Lock On Detector Beacon still, (not scenery) Willie_BP_C_2147478876.Threat Detector still, (not scenery) AI_BP_C_2147478844.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   72.487] [t12260] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147478861.Sphere still, (not scenery) Willie_BP_C_2147478876.CharacterMesh0:hand_l still, (not scenery) Willie_BP_C_2147478876.CharacterMesh0:hand_l still, (not scenery) Willie_BP_C_2147478876.Threat Detector still, (not scenery) Willie_BP_C_2147478876.CollisionCylinder still, (not scenery) AI_BP_C_2147478844.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   72.848] [t12260] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147478861.Sphere still, (not scenery) Willie_BP_C_2147478876.CollisionCylinder still, (not scenery) AI_BP_C_2147478844.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines:
```
[   73.850] [t12260] Joints: Willie_BP_C_2147478876's neck snaps (quick twist: both wrists 40 deg in 0.60 s, his neck -6 deg from straight; health 77, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 0)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   71.917] [t12260] Script: 64 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:18:17.126 UTC)
[   71.917] [t12260] Script: 64 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:18:17.126 UTC)
[   72.139] [t12260] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[   72.375] [t12260] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   72.736] [t12260] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   73.111] [t12260] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   73.236] [t12260] Script: fake hand 0 holds something: stops following the foe's head (after 3 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   71.958] [t12260] Script: fake hand 0 to the foe's head: grab point 8.1 cm from where it should be, 8.8 cm from its collision, shift (-20, 59, 26) cm, player at (722, 442), foe bone at (752, 474, 156)
[   71.959] [t12260] Script: fake hand 1 to the foe's head: grab point 1.2 cm from where it should be, 6.3 cm from its collision, shift (-2, 9, 20) cm, player at (722, 442), foe bone at (747, 491, 156)
[   72.070] [t12260] Script: fake hand 0 to the foe's head: grab point 4.1 cm from where it should be, 8.6 cm from its collision, shift (-33, 52, 19) cm, player at (722, 442), foe bone at (753, 473, 156)
[   72.070] [t12260] Script: fake hand 1 to the foe's head: grab point 3.0 cm from where it should be, 6.3 cm from its collision, shift (-14, 4, 23) cm, player at (722, 442), foe bone at (747, 490, 156)
```
- EXPECT FAIL: none

### two_hand_head (pass, pass 5 fail 0, spawn 460 477, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   95.292] [t12260] Grab: left grip on Willie_BP_C_2147477571.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   95.293] [t12260] Grab: right grip on Willie_BP_C_2147477571.CharacterMesh0 bone Head (0.5 cm from the hand), a body: handed to the game's latch
[   95.296] [t12260] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   95.296] [t12260] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   96.626] [t12260] Joints: Willie_BP_C_2147477571's neck snaps (quick twist: both wrists 50 deg in 0.60 s, his neck 26 deg from straight; health 74, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 29)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   95.068] [t12260] Script: 87 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:18:40.277 UTC)
[   95.069] [t12260] Script: 87 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:18:40.277 UTC)
[   95.304] [t12260] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   95.304] [t12260] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   95.124] [t12260] Script: fake hand 0 to the foe's head: grab point 8.8 cm from where it should be, 17.3 cm from its collision, shift (24, 52, 22) cm, player at (460, 477), foe bone at (503, 484, 156)
[   95.124] [t12260] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 13.2 cm from its collision, shift (3, 9, 20) cm, player at (460, 477), foe bone at (509, 501, 156)
[   95.235] [t12260] Script: fake hand 0 to the foe's head: grab point 3.4 cm from where it should be, 3.0 cm from its collision, shift (18, 52, 19) cm, player at (460, 477), foe bone at (499, 485, 153)
[   95.235] [t12260] Script: fake hand 1 to the foe's head: grab point 2.6 cm from where it should be, 2.1 cm from its collision, shift (3, 9, 20) cm, player at (460, 477), foe bone at (508, 501, 154)
```
- EXPECT FAIL: none

### quick_weak_b (pass, pass 5 fail 0, spawn 722 442, fps 71.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  117.295] [t12260] Grab: left grip on Willie_BP_C_2147476371.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  117.295] [t12260] Grab: right grip on Willie_BP_C_2147476371.CharacterMesh0 bone Head (2.4 cm from the hand), a body: handed to the game's latch
[  117.298] [t12260] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  117.298] [t12260] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  117.810] [t12260] Joints: Willie_BP_C_2147476371's neck snaps (quick twist: both wrists 50 deg in 0.50 s, his neck 35 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 92)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  117.072] [t12260] Script: 109 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:19:02.281 UTC)
[  117.072] [t12260] Script: 109 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:19:02.281 UTC)
[  117.308] [t12260] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  117.308] [t12260] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  117.113] [t12260] Script: fake hand 0 to the foe's head: grab point 2.6 cm from where it should be, 0.7 cm from its collision, shift (-63, -1, 17) cm, player at (722, 442), foe bone at (701, 481, 156)
[  117.113] [t12260] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 2.1 cm from its collision, shift (-11, 0, 20) cm, player at (722, 442), foe bone at (684, 483, 156)
[  117.224] [t12260] Script: fake hand 0 to the foe's head: grab point 0.8 cm from where it should be, 0.3 cm from its collision, shift (-62, -4, 21) cm, player at (722, 442), foe bone at (701, 482, 156)
[  117.225] [t12260] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 2.1 cm from its collision, shift (-11, 1, 20) cm, player at (722, 442), foe bone at (684, 484, 156)
```
- EXPECT FAIL: none

### quick_strong_b (pass, pass 8 fail 0, spawn 722 442, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  138.273] [t12260] Grab: left grip on Willie_BP_C_2147475188.CharacterMesh0 bone Head (6.0 cm from the hand), a body: handed to the game's latch
[  138.273] [t12260] Grab: right grip on Willie_BP_C_2147475188.CharacterMesh0 bone Head (1.3 cm from the hand), a body: handed to the game's latch
[  138.276] [t12260] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  138.276] [t12260] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  138.049] [t12260] Script: 130 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:19:23.258 UTC)
[  138.049] [t12260] Script: 130 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:19:23.258 UTC)
[  138.285] [t12260] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  138.285] [t12260] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  138.105] [t12260] Script: fake hand 0 to the foe's head: grab point 6.6 cm from where it should be, 2.3 cm from its collision, shift (-5, -66, 27) cm, player at (722, 442), foe bone at (680, 427, 156)
[  138.105] [t12260] Script: fake hand 1 to the foe's head: grab point 0.7 cm from where it should be, 2.7 cm from its collision, shift (-3, -12, 20) cm, player at (722, 442), foe bone at (674, 410, 156)
[  138.216] [t12260] Script: fake hand 0 to the foe's head: grab point 4.9 cm from where it should be, 5.4 cm from its collision, shift (1, -74, 21) cm, player at (722, 442), foe bone at (681, 427, 156)
[  138.216] [t12260] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 2.0 cm from its collision, shift (-1, -13, 20) cm, player at (722, 442), foe bone at (675, 410, 156)
```
- EXPECT FAIL: none

### two_hand_head_70_b (FAIL, pass 3 fail 5, spawn 945 490, fps 71.8)
- grabbed both: no (none)
- hand latches (Grab ... bone): none
- player_hold put-backs: 1, largest 4.4 cm
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  158.070] [t12260] Script: 150 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:19:43.279 UTC)
[  158.070] [t12260] Script: 150 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:19:43.279 UTC)
```
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL:
```
[  168.390] [t12260] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
[  168.390] [t12260] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### one_hand_wrench (pass, pass 4 fail 0, spawn 722 442, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  204.790] [t12260] Grab: right grip on Willie_BP_C_2147472634.CharacterMesh0 bone neck_02 (0.0 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### neck_deep (FAIL, pass 6 fail 1, spawn 482 958, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  225.702] [t12260] Grab: right grip on Willie_BP_C_2147471341.CharacterMesh0 bone neck_01 (3.6 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines:
```
[  225.715] [t12260] Body grab: right hand: the game holds bone neck_02, the mod's pick was neck_01; the hold now counts neck_02
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL:
```
[  227.104] [t12260] EXPECT FAIL: grab_palm_in_r < 1.5 (is 2.59922) - drawn palm not in his neck (cm past the spot)
```

### neck10 (pass, pass 8 fail 0, spawn 1010 708, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  246.704] [t12260] Grab: right grip on Willie_BP_C_2147470038.CharacterMesh0 bone neck_01 (3.7 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines:
```
[  246.718] [t12260] Body grab: right hand: the game holds bone neck_02, the mod's pick was neck_01; the hold now counts neck_02
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### chest10 (pass, pass 8 fail 0, spawn 722 1001, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  263.760] [t12260] Grab: right grip on Willie_BP_C_2147468990.CharacterMesh0 bone hand_l (7.5 cm from the hand), a body: handed to the game's latch
[  263.763] [t12260] Grab: right hand: the game latched bone hand_l (the mod picked hand_l; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### neck_drag (pass, pass 4 fail 0, spawn 722 1001, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  279.866] [t12260] Grab: right grip on Willie_BP_C_2147467910.CharacterMesh0 bone Head (4.1 cm from the hand), a body: handed to the game's latch
[  279.868] [t12260] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

## run2

### quick_weak (pass, pass 5 fail 0, spawn 722 442, fps 71.8)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   28.414] [t34176] Grab: left grip on Willie_BP_C_2147481982.CharacterMesh0 bone Head (7.1 cm from the hand), a body: handed to the game's latch
[   28.415] [t34176] Grab: right grip on Willie_BP_C_2147481982.CharacterMesh0 bone Head (0.9 cm from the hand), a body: handed to the game's latch
[   28.418] [t34176] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   28.418] [t34176] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 1, largest 7.2 cm
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   28.943] [t34176] Joints: Willie_BP_C_2147481982's neck snaps (quick twist: both wrists 50 deg in 0.51 s, his neck 4 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 66)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   28.205] [t34176] Script: 20 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:22:26.313 UTC)
[   28.205] [t34176] Script: 20 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:22:26.313 UTC)
[   28.427] [t34176] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   28.427] [t34176] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   28.247] [t34176] Script: fake hand 0 to the foe's head: grab point 0.9 cm from where it should be, 0.4 cm from its collision, shift (-72, -40, 21) cm, player at (722, 442), foe bone at (689, 478, 156)
[   28.247] [t34176] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.9 cm from its collision, shift (-11, -1, 23) cm, player at (722, 442), foe bone at (672, 475, 156)
[   28.358] [t34176] Script: fake hand 0 to the foe's head: grab point 2.1 cm from where it should be, 0.0 cm from its collision, shift (-71, -39, 17) cm, player at (722, 442), foe bone at (690, 478, 156)
[   28.358] [t34176] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 1.0 cm from its collision, shift (-11, -0, 23) cm, player at (722, 442), foe bone at (672, 475, 156)
```
- EXPECT FAIL: none

### quick_strong (pass, pass 8 fail 0, spawn 722 442, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   49.406] [t34176] Grab: left grip on Willie_BP_C_2147480674.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   49.406] [t34176] Grab: right grip on Willie_BP_C_2147480674.CharacterMesh0 bone Head (2.0 cm from the hand), a body: handed to the game's latch
[   49.409] [t34176] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   49.409] [t34176] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   49.182] [t34176] Script: 41 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:22:47.290 UTC)
[   49.182] [t34176] Script: 41 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:22:47.290 UTC)
[   49.418] [t34176] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   49.418] [t34176] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   49.237] [t34176] Script: fake hand 0 to the foe's head: grab point 1.1 cm from where it should be, 1.8 cm from its collision, shift (-24, 52, 22) cm, player at (722, 442), foe bone at (748, 473, 156)
[   49.238] [t34176] Script: fake hand 1 to the foe's head: grab point 0.6 cm from where it should be, 0.7 cm from its collision, shift (-6, 6, 20) cm, player at (722, 442), foe bone at (743, 490, 156)
[   49.348] [t34176] Script: fake hand 0 to the foe's head: grab point 0.7 cm from where it should be, 1.0 cm from its collision, shift (-24, 52, 23) cm, player at (722, 442), foe bone at (750, 473, 156)
[   49.349] [t34176] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 0.5 cm from its collision, shift (-5, 6, 20) cm, player at (722, 442), foe bone at (744, 490, 156)
```
- EXPECT FAIL: none

### two_hand_head_70 (pass, pass 5 fail 0, spawn 722 442, fps 71.6)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   69.492] [t34176] Grab: left grip on Willie_BP_C_2147479306.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   69.493] [t34176] Grab: right grip on Willie_BP_C_2147479306.CharacterMesh0 bone Head (1.1 cm from the hand), a body: handed to the game's latch
[   69.497] [t34176] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   69.497] [t34176] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   69.283] [t34176] Script: 61 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:23:07.391 UTC)
[   69.283] [t34176] Script: 61 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:23:07.391 UTC)
[   69.505] [t34176] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   69.505] [t34176] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   69.324] [t34176] Script: fake hand 0 to the foe's head: grab point 0.7 cm from where it should be, 0.0 cm from its collision, shift (-50, 7, 20) cm, player at (722, 442), foe bone at (709, 483, 156)
[   69.324] [t34176] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 0.0 cm from its collision, shift (-14, -13, 24) cm, player at (722, 442), foe bone at (692, 487, 156)
[   69.435] [t34176] Script: fake hand 0 to the foe's head: grab point 0.7 cm from where it should be, 0.1 cm from its collision, shift (-50, 9, 18) cm, player at (722, 442), foe bone at (712, 481, 156)
[   69.436] [t34176] Script: fake hand 1 to the foe's head: grab point 0.6 cm from where it should be, 0.0 cm from its collision, shift (-12, -14, 23) cm, player at (722, 442), foe bone at (694, 485, 156)
```
- EXPECT FAIL: none

### two_hand_head (pass, pass 5 fail 0, spawn 923 927, fps 71.6)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   92.495] [t34176] Grab: left grip on Willie_BP_C_2147477827.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   92.496] [t34176] Grab: right grip on Willie_BP_C_2147477827.CharacterMesh0 bone Head (1.8 cm from the hand), a body: handed to the game's latch
[   92.499] [t34176] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   92.499] [t34176] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   93.843] [t34176] Joints: Willie_BP_C_2147477827's neck snaps (quick twist: both wrists 50 deg in 0.60 s, his neck 44 deg from straight; health 75, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 28)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   92.286] [t34176] Script: 84 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:23:30.393 UTC)
[   92.286] [t34176] Script: 84 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:23:30.394 UTC)
[   92.508] [t34176] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   92.508] [t34176] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   92.328] [t34176] Script: fake hand 0 to the foe's head: grab point 1.6 cm from where it should be, 1.1 cm from its collision, shift (48, -38, 20) cm, player at (923, 927), foe bone at (913, 883, 156)
[   92.328] [t34176] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 2.4 cm from its collision, shift (6, -7, 20) cm, player at (923, 927), foe bone at (925, 870, 156)
[   92.439] [t34176] Script: fake hand 0 to the foe's head: grab point 1.9 cm from where it should be, 0.2 cm from its collision, shift (49, -37, 21) cm, player at (923, 927), foe bone at (913, 883, 156)
[   92.439] [t34176] Script: fake hand 1 to the foe's head: grab point 0.0 cm from where it should be, 2.0 cm from its collision, shift (6, -8, 20) cm, player at (923, 927), foe bone at (925, 870, 156)
```
- EXPECT FAIL: none

### quick_weak_b (pass, pass 5 fail 0, spawn 722 1001, fps 71.7)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  114.504] [t34176] Grab: left grip on Willie_BP_C_2147476403.CharacterMesh0 bone upperarm_r (6.2 cm from the hand), a body: handed to the game's latch
[  114.505] [t34176] Grab: right grip on Willie_BP_C_2147476403.CharacterMesh0 bone neck_02 (7.6 cm from the hand), a body: handed to the game's latch
[  114.865] [t34176] Grab: left grip on Willie_BP_C_2147476403.CharacterMesh0 bone Head (11.3 cm from the hand), a body: handed to the game's latch
[  114.866] [t34176] Grab: right grip on Willie_BP_C_2147476403.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  114.870] [t34176] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  114.870] [t34176] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 1, largest 5.3 cm
- foe head after the squeeze (fake hand 0 lines, 3): first (766.0, 995.0, 151.0), last (781.0, 983.0, 158.0), farthest from first 20 cm
- foe head after the squeeze (fake hand 1 lines, 3): first (784.0, 993.0, 152.0), last (799.0, 981.0, 158.0), farthest from first 20 cm
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  115.298] [t34176] Joints: Willie_BP_C_2147476403's neck snaps (quick twist: both wrists 50 deg in 0.42 s, his neck -4 deg from straight; health 19, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 33)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  114.281] [t34176] Script: 106 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:23:52.389 UTC)
[  114.281] [t34176] Script: 106 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:23:52.389 UTC)
[  114.753] [t34176] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  114.753] [t34176] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (1)
[  114.878] [t34176] Script: fake hand 0 holds something: stops following the foe's head (after 1 regrip(s))
[  114.878] [t34176] Script: fake hand 1 holds something: stops following the foe's head (after 1 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  114.337] [t34176] Script: fake hand 0 to the foe's head: grab point 2.1 cm from where it should be, 0.5 cm from its collision, shift (65, 51, -12) cm, player at (722, 1001), foe bone at (766, 1014, 154)
[  114.337] [t34176] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 4.2 cm from its collision, shift (35, 48, 18) cm, player at (722, 1001), foe bone at (783, 1012, 156)
[  114.448] [t34176] Script: fake hand 0 to the foe's head: grab point 7.1 cm from where it should be, 1.2 cm from its collision, shift (69, 49, -12) cm, player at (722, 1001), foe bone at (766, 1011, 154)
[  114.448] [t34176] Script: fake hand 1 to the foe's head: grab point 3.4 cm from where it should be, 2.6 cm from its collision, shift (35, 46, 19) cm, player at (722, 1001), foe bone at (783, 1009, 155)
```
- EXPECT FAIL: none

### quick_strong_b (pass, pass 8 fail 0, spawn 923 927, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  134.504] [t34176] Grab: right grip on Willie_BP_C_2147475055.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  134.864] [t34176] Grab: left grip on Willie_BP_C_2147475055.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  134.506] [t34176] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  134.867] [t34176] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze (fake hand 0 lines, 3): first (956.0, 894.0, 159.0), last (970.0, 903.0, 143.0), farthest from first 23 cm
- "the game holds bone" lines: none
- "nothing to grab" lines:
```
[  134.504] [t34176] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147475040.Sphere still, (not scenery) AI_BP_C_2147475023.Sphere still, (not scenery) Willie_BP_C_2147475055.Threat Detector still, (not scenery) Willie_BP_C_2147475055.CharacterMesh0:clavicle_r still, (not scenery) Willie_BP_C_2147475055.CollisionCylinder still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  134.281] [t34176] Script: 126 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:24:12.388 UTC)
[  134.281] [t34176] Script: 126 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:24:12.389 UTC)
[  134.517] [t34176] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[  134.753] [t34176] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  134.878] [t34176] Script: fake hand 0 holds something: stops following the foe's head (after 1 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  134.336] [t34176] Script: fake hand 0 to the foe's head: grab point 7.1 cm from where it should be, 3.0 cm from its collision, shift (47, 52, -17) cm, player at (923, 928), foe bone at (958, 907, 151)
[  134.337] [t34176] Script: fake hand 1 to the foe's head: grab point 0.6 cm from where it should be, 0.0 cm from its collision, shift (0, 1, 22) cm, player at (923, 928), foe bone at (974, 913, 156)
[  134.447] [t34176] Script: fake hand 0 to the foe's head: grab point 5.0 cm from where it should be, 2.2 cm from its collision, shift (54, 63, -7) cm, player at (923, 928), foe bone at (954, 903, 150)
[  134.447] [t34176] Script: fake hand 1 to the foe's head: grab point 4.6 cm from where it should be, 0.6 cm from its collision, shift (-0, 1, 22) cm, player at (923, 928), foe bone at (970, 910, 154)
```
- EXPECT FAIL: none

### two_hand_head_70_b (pass, pass 5 fail 0, spawn 1010 708, fps 71.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  154.502] [t34176] Grab: left grip on Willie_BP_C_2147473702.CharacterMesh0 bone Head (1.0 cm from the hand), a body: handed to the game's latch
[  154.502] [t34176] Grab: right grip on Willie_BP_C_2147473702.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  154.505] [t34176] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  154.505] [t34176] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  154.278] [t34176] Script: 146 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:24:32.386 UTC)
[  154.278] [t34176] Script: 146 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:24:32.386 UTC)
[  154.514] [t34176] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  154.514] [t34176] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  154.333] [t34176] Script: fake hand 0 to the foe's head: grab point 1.0 cm from where it should be, 0.8 cm from its collision, shift (13, -52, 20) cm, player at (1010, 708), foe bone at (980, 681, 156)
[  154.334] [t34176] Script: fake hand 1 to the foe's head: grab point 1.0 cm from where it should be, 0.3 cm from its collision, shift (6, -6, 20) cm, player at (1010, 708), foe bone at (982, 664, 156)
[  154.445] [t34176] Script: fake hand 0 to the foe's head: grab point 1.6 cm from where it should be, 0.9 cm from its collision, shift (11, -55, 20) cm, player at (1010, 708), foe bone at (978, 678, 155)
[  154.445] [t34176] Script: fake hand 1 to the foe's head: grab point 1.6 cm from where it should be, 0.0 cm from its collision, shift (4, -9, 20) cm, player at (1010, 708), foe bone at (981, 661, 155)
```
- EXPECT FAIL: none

### one_hand_wrench (pass, pass 4 fail 0, spawn 460 477, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  175.998] [t34176] Grab: right grip on Willie_BP_C_2147472200.CharacterMesh0 bone neck_02 (0.7 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### neck_deep (pass, pass 7 fail 0, spawn 945 490, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  196.886] [t34176] Grab: right grip on Willie_BP_C_2147471155.CharacterMesh0 bone neck_02 (5.3 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### neck10 (pass, pass 8 fail 0, spawn 923 927, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  213.920] [t34176] Grab: right grip on Willie_BP_C_2147470094.CharacterMesh0 bone upperarm_l (11.9 cm from the hand), a body: handed to the game's latch
[  213.923] [t34176] Grab: right hand: the game latched bone spine_05 (the mod picked upperarm_l; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines:
```
[  213.933] [t34176] Body grab: right hand: the game holds bone spine_05, the mod's pick was upperarm_l; the hold now counts spine_05
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### chest10 (pass, pass 8 fail 0, spawn 460 477, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  230.967] [t34176] Grab: right grip on Willie_BP_C_2147469123.CharacterMesh0 bone upperarm_l (8.1 cm from the hand), a body: handed to the game's latch
[  230.969] [t34176] Grab: right hand: the game latched bone upperarm_l (the mod picked upperarm_l; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### neck_drag (pass, pass 4 fail 0, spawn 460 477, fps 70)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  247.051] [t34176] Grab: right grip on Willie_BP_C_2147468051.CharacterMesh0 bone neck_02 (0.0 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

## run3

### quick_weak (pass, pass 5 fail 0, spawn 482 958, fps 71.5)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   28.333] [t33492] Grab: left grip on Willie_BP_C_2147481918.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   28.334] [t33492] Grab: right grip on Willie_BP_C_2147481918.CharacterMesh0 bone Head (2.4 cm from the hand), a body: handed to the game's latch
[   28.337] [t33492] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   28.337] [t33492] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   28.864] [t33492] Joints: Willie_BP_C_2147481918's neck snaps (quick twist: both wrists 50 deg in 0.52 s, his neck 8 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 74)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   28.110] [t33492] Script: 20 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:26:46.076 UTC)
[   28.110] [t33492] Script: 20 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:26:46.076 UTC)
[   28.346] [t33492] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   28.346] [t33492] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   28.166] [t33492] Script: fake hand 0 to the foe's head: grab point 13.0 cm from where it should be, 10.1 cm from its collision, shift (20, 69, 22) cm, player at (482, 958), foe bone at (517, 969, 154)
[   28.166] [t33492] Script: fake hand 1 to the foe's head: grab point 3.8 cm from where it should be, 5.2 cm from its collision, shift (-2, 17, 19) cm, player at (482, 958), foe bone at (526, 984, 154)
[   28.277] [t33492] Script: fake hand 0 to the foe's head: grab point 4.7 cm from where it should be, 1.2 cm from its collision, shift (8, 72, 15) cm, player at (482, 958), foe bone at (510, 972, 150)
[   28.277] [t33492] Script: fake hand 1 to the foe's head: grab point 2.6 cm from where it should be, 4.1 cm from its collision, shift (-9, 23, 15) cm, player at (482, 958), foe bone at (520, 987, 149)
```
- EXPECT FAIL: none

### quick_strong (FAIL, pass 6 fail 2, spawn 1010 708, fps 71.8)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   49.340] [t33492] Grab: left grip on Willie_BP_C_2147480555.CharacterMesh0 bone neck_02 (11.2 cm from the hand), a body: handed to the game's latch
[   49.341] [t33492] Grab: right grip on Willie_BP_C_2147480555.CharacterMesh0 bone Head (1.6 cm from the hand), a body: handed to the game's latch
[   49.714] [t33492] Grab: left grip on Willie_BP_C_2147480555.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   49.344] [t33492] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   49.717] [t33492] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze (fake hand 0 lines, 3): first (985.0, 740.0, 158.0), last (983.0, 745.0, 164.0), farthest from first 8 cm
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   50.132] [t33492] Joints: Willie_BP_C_2147480555's neck snaps (quick twist: both wrists 50 deg in 0.40 s, his neck 5 deg from straight; health 91, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 13)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   49.130] [t33492] Script: 41 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:27:07.096 UTC)
[   49.130] [t33492] Script: 41 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:27:07.096 UTC)
[   49.352] [t33492] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[   49.602] [t33492] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (1)
[   49.727] [t33492] Script: fake hand 0 holds something: stops following the foe's head (after 1 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   49.172] [t33492] Script: fake hand 0 to the foe's head: grab point 0.7 cm from where it should be, 0.0 cm from its collision, shift (-41, -26, 17) cm, player at (1010, 708), foe bone at (981, 742, 157)
[   49.172] [t33492] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 0.0 cm from its collision, shift (-2, -3, 24) cm, player at (1010, 708), foe bone at (965, 737, 157)
[   49.283] [t33492] Script: fake hand 0 to the foe's head: grab point 1.0 cm from where it should be, 1.5 cm from its collision, shift (-37, -25, 14) cm, player at (1010, 708), foe bone at (982, 742, 157)
[   49.283] [t33492] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 0.0 cm from its collision, shift (-2, -3, 23) cm, player at (1010, 708), foe bone at (965, 736, 157)
```
- EXPECT FAIL:
```
[   50.005] [t33492] EXPECT FAIL: foe_cons > 30 (is 12.4229) - (rig) he is still awake right before the twist
[   51.926] [t33492] EXPECT FAIL: neck_snaps = 0 (is 1) - a quick 50 deg twist does not snap an awake, unhurt foe
```

### two_hand_head_70 (pass, pass 5 fail 0, spawn 722 1001, fps 71.8)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   70.348] [t33492] Grab: left grip on Willie_BP_C_2147479300.CharacterMesh0 bone Head (0.3 cm from the hand), a body: handed to the game's latch
[   70.349] [t33492] Grab: right grip on Willie_BP_C_2147479300.CharacterMesh0 bone Head (0.7 cm from the hand), a body: handed to the game's latch
[   70.352] [t33492] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   70.352] [t33492] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 2, largest 9.8 cm
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   70.125] [t33492] Script: 62 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:27:28.092 UTC)
[   70.126] [t33492] Script: 62 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:27:28.092 UTC)
[   70.361] [t33492] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   70.361] [t33492] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   70.181] [t33492] Script: fake hand 0 to the foe's head: grab point 5.2 cm from where it should be, 4.5 cm from its collision, shift (31, -46, 20) cm, player at (722, 1001), foe bone at (700, 974, 156)
[   70.181] [t33492] Script: fake hand 1 to the foe's head: grab point 1.2 cm from where it should be, 4.1 cm from its collision, shift (10, -3, 20) cm, player at (722, 1001), foe bone at (705, 958, 156)
[   70.292] [t33492] Script: fake hand 0 to the foe's head: grab point 1.7 cm from where it should be, 1.5 cm from its collision, shift (33, -41, 23) cm, player at (722, 1001), foe bone at (698, 973, 158)
[   70.292] [t33492] Script: fake hand 1 to the foe's head: grab point 2.1 cm from where it should be, 0.0 cm from its collision, shift (6, -4, 20) cm, player at (722, 1001), foe bone at (704, 957, 156)
```
- EXPECT FAIL: none

### two_hand_head (pass, pass 5 fail 0, spawn 1010 708, fps 71.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   93.348] [t33492] Grab: left grip on Willie_BP_C_2147477685.CharacterMesh0 bone Head (13.2 cm from the hand), a body: handed to the game's latch
[   93.349] [t33492] Grab: right grip on Willie_BP_C_2147477685.CharacterMesh0 bone Head (4.1 cm from the hand), a body: handed to the game's latch
[   93.351] [t33492] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   93.351] [t33492] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   94.654] [t33492] Joints: Willie_BP_C_2147477685's neck snaps (quick twist: both wrists 60 deg in 0.60 s, his neck -20 deg from straight; health 72, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 30)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   93.125] [t33492] Script: 85 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:27:51.091 UTC)
[   93.125] [t33492] Script: 85 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:27:51.091 UTC)
[   93.361] [t33492] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   93.361] [t33492] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   93.180] [t33492] Script: fake hand 0 to the foe's head: grab point 14.8 cm from where it should be, 6.2 cm from its collision, shift (29, -23, 6) cm, player at (1010, 708), foe bone at (990, 712, 147)
[   93.180] [t33492] Script: fake hand 1 to the foe's head: grab point 3.1 cm from where it should be, 6.5 cm from its collision, shift (18, 11, 13) cm, player at (1010, 708), foe bone at (988, 694, 147)
[   93.291] [t33492] Script: fake hand 0 to the foe's head: grab point 13.6 cm from where it should be, 10.4 cm from its collision, shift (49, -11, -7) cm, player at (1010, 708), foe bone at (989, 715, 142)
[   93.291] [t33492] Script: fake hand 1 to the foe's head: grab point 6.1 cm from where it should be, 2.0 cm from its collision, shift (24, 15, 7) cm, player at (1010, 708), foe bone at (987, 698, 142)
```
- EXPECT FAIL: none

### quick_weak_b (pass, pass 5 fail 0, spawn 923 927, fps 71.8)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  115.343] [t33492] Grab: right grip on Willie_BP_C_2147476285.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  115.704] [t33492] Grab: left grip on Willie_BP_C_2147476285.CharacterMesh0 bone Head (1.6 cm from the hand), a body: handed to the game's latch
[  115.345] [t33492] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  115.706] [t33492] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 1, largest 5.6 cm
- foe head after the squeeze (fake hand 0 lines, 3): first (908.0, 878.0, 152.0), last (906.0, 878.0, 157.0), farthest from first 5 cm
- "the game holds bone" lines: none
- "nothing to grab" lines:
```
[  115.342] [t33492] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147476290.Sphere still, (not scenery) AI_BP_C_2147476270.Sphere still, (not scenery) Willie_BP_C_2147476285.Threat Detector still, (not scenery) Willie_BP_C_2147476285.CollisionCylinder still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines:
```
[  116.121] [t33492] Joints: Willie_BP_C_2147476285's neck snaps (quick twist: both wrists 50 deg in 0.40 s, his neck 24 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 90)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  115.120] [t33492] Script: 107 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:28:13.086 UTC)
[  115.120] [t33492] Script: 107 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:28:13.086 UTC)
[  115.356] [t33492] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[  115.592] [t33492] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  115.717] [t33492] Script: fake hand 0 holds something: stops following the foe's head (after 1 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  115.175] [t33492] Script: fake hand 0 to the foe's head: grab point 3.9 cm from where it should be, 0.9 cm from its collision, shift (59, -45, -2) cm, player at (923, 927), foe bone at (911, 884, 156)
[  115.175] [t33492] Script: fake hand 1 to the foe's head: grab point 0.7 cm from where it should be, 1.5 cm from its collision, shift (15, -2, 24) cm, player at (923, 927), foe bone at (923, 870, 156)
[  115.286] [t33492] Script: fake hand 0 to the foe's head: grab point 9.6 cm from where it should be, 3.4 cm from its collision, shift (70, -51, 16) cm, player at (923, 927), foe bone at (911, 884, 156)
[  115.286] [t33492] Script: fake hand 1 to the foe's head: grab point 1.0 cm from where it should be, 2.2 cm from its collision, shift (17, -3, 23) cm, player at (923, 927), foe bone at (923, 870, 156)
```
- EXPECT FAIL: none

### quick_strong_b (FAIL, pass 6 fail 2, spawn 1010 708, fps 71.8)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  136.341] [t33492] Grab: right grip on Willie_BP_C_2147475120.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  137.813] [t33492] Grab: left grip on Willie_BP_C_2147475120.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  136.343] [t33492] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  137.816] [t33492] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze (fake hand 0 lines, 13): first (1050.0, 660.0, 131.0), last (1050.0, 672.0, 133.0), farthest from first 14 cm
- "the game holds bone" lines: none
- "nothing to grab" lines:
```
[  136.340] [t33492] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475105.Sphere still, (not scenery) Willie_BP_C_2147475120.Threat Detector still, (not scenery) Willie_BP_C_2147475120.CollisionCylinder still, (not scenery) AI_BP_C_2147475088.Sphere still, (not scenery) )
[  136.702] [t33492] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475088.Sphere still, (not scenery) AI_BP_C_2147475105.Sphere still, (not scenery) Willie_BP_C_2147475120.CollisionCylinder still, (not scenery) Willie_BP_C_2147475120.Threat Detector still, (not scenery) )
[  137.076] [t33492] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475088.Sphere still, (not scenery) AI_BP_C_2147475105.Sphere still, (not scenery) Willie_BP_C_2147475120.Threat Detector still, (not scenery) )
[  137.437] [t33492] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475088.Sphere still, (not scenery) AI_BP_C_2147475105.Sphere still, (not scenery) Willie_BP_C_2147475120.Threat Detector still, (not scenery) )
```
- "Joints: ... neck snaps" lines:
```
[  138.245] [t33492] Joints: Willie_BP_C_2147475120's neck snaps (quick twist: both wrists 50 deg in 0.42 s, his neck 19 deg from straight; health 43, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 0)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  136.131] [t33492] Script: 128 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:28:34.097 UTC)
[  136.131] [t33492] Script: 128 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:28:34.097 UTC)
[  136.354] [t33492] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[  136.589] [t33492] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  136.964] [t33492] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  137.325] [t33492] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  137.700] [t33492] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  137.826] [t33492] Script: fake hand 0 holds something: stops following the foe's head (after 4 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  136.173] [t33492] Script: fake hand 0 to the foe's head: grab point 9.1 cm from where it should be, 8.3 cm from its collision, shift (107, 4, -23) cm, player at (1010, 708), foe bone at (1060, 663, 132)
[  136.173] [t33492] Script: fake hand 1 to the foe's head: grab point 1.2 cm from where it should be, 0.0 cm from its collision, shift (54, 8, 0) cm, player at (1010, 708), foe bone at (1077, 658, 131)
[  136.284] [t33492] Script: fake hand 0 to the foe's head: grab point 19.0 cm from where it should be, 4.9 cm from its collision, shift (96, -9, -0) cm, player at (1010, 708), foe bone at (1053, 663, 134)
[  136.284] [t33492] Script: fake hand 1 to the foe's head: grab point 1.9 cm from where it should be, 1.3 cm from its collision, shift (49, 7, 2) cm, player at (1010, 708), foe bone at (1070, 658, 132)
```
- EXPECT FAIL:
```
[  138.117] [t33492] EXPECT FAIL: foe_cons > 30 (is 0.0114147) - (rig) he is still awake right before the twist
[  140.029] [t33492] EXPECT FAIL: neck_snaps = 0 (is 1) - a quick 50 deg twist does not snap an awake, unhurt foe
```

### two_hand_head_70_b (pass, pass 5 fail 0, spawn 1010 708, fps 71.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  158.425] [t33492] Grab: left grip on Willie_BP_C_2147473556.CharacterMesh0 bone neck_01 (0.0 cm from the hand), a body: handed to the game's latch
[  158.426] [t33492] Grab: right grip on Willie_BP_C_2147473556.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  158.786] [t33492] Grab: left grip on Willie_BP_C_2147473556.CharacterMesh0 bone Head (0.6 cm from the hand), a body: handed to the game's latch
[  158.428] [t33492] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  158.789] [t33492] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze (fake hand 0 lines, 3): first (1020.0, 674.0, 144.0), last (1019.0, 668.0, 156.0), farthest from first 13 cm
- "the game holds bone" lines:
```
[  158.438] [t33492] Body grab: left hand: the game holds bone neck_02, the mod's pick was neck_01; the hold now counts neck_02
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  159.413] [t33492] Joints: Willie_BP_C_2147473556's neck snaps (quick twist: both wrists 40 deg in 0.60 s, his neck 35 deg from straight; health 49, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 6)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  158.202] [t33492] Script: 150 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (09:28:56.168 UTC)
[  158.202] [t33492] Script: 150 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (09:28:56.169 UTC)
[  158.438] [t33492] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[  158.674] [t33492] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (1)
[  158.800] [t33492] Script: fake hand 0 holds something: stops following the foe's head (after 1 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  158.258] [t33492] Script: fake hand 0 to the foe's head: grab point 2.0 cm from where it should be, 0.0 cm from its collision, shift (65, -2, 16) cm, player at (1010, 708), foe bone at (1026, 663, 156)
[  158.258] [t33492] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 0.0 cm from its collision, shift (22, 8, 24) cm, player at (1010, 708), foe bone at (1043, 658, 156)
[  158.369] [t33492] Script: fake hand 0 to the foe's head: grab point 11.0 cm from where it should be, 2.6 cm from its collision, shift (70, -12, 6) cm, player at (1010, 708), foe bone at (1022, 666, 155)
[  158.369] [t33492] Script: fake hand 1 to the foe's head: grab point 4.9 cm from where it should be, 0.0 cm from its collision, shift (22, 7, 24) cm, player at (1010, 708), foe bone at (1039, 661, 155)
```
- EXPECT FAIL: none

### one_hand_wrench (pass, pass 4 fail 0, spawn 722 1001, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  179.942] [t33492] Grab: right grip on Willie_BP_C_2147472332.CharacterMesh0 bone Head (3.9 cm from the hand), a body: handed to the game's latch
[  179.945] [t33492] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### neck_deep (pass, pass 7 fail 0, spawn 460 477, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  200.850] [t33492] Grab: right grip on Willie_BP_C_2147471245.CharacterMesh0 bone neck_01 (4.0 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines:
```
[  200.863] [t33492] Body grab: right hand: the game holds bone neck_02, the mod's pick was neck_01; the hold now counts neck_02
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### neck10 (pass, pass 8 fail 0, spawn 923 927, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  217.885] [t33492] Grab: right grip on Willie_BP_C_2147470166.CharacterMesh0 bone neck_01 (5.5 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines:
```
[  217.898] [t33492] Body grab: right hand: the game holds bone neck_02, the mod's pick was neck_01; the hold now counts neck_02
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### chest10 (pass, pass 8 fail 0, spawn 945 490, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  233.896] [t33492] Grab: right grip on Willie_BP_C_2147469014.CharacterMesh0 bone hand_l (7.7 cm from the hand), a body: handed to the game's latch
[  233.899] [t33492] Grab: right hand: the game latched bone lowerarm_l (the mod picked hand_l; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines:
```
[  233.909] [t33492] Body grab: right hand: the game holds bone lowerarm_l, the mod's pick was hand_l; the hold now counts lowerarm_l
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### neck_drag (pass, pass 4 fail 0, spawn 433 708, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  249.964] [t33492] Grab: right grip on Willie_BP_C_2147467939.CharacterMesh0 bone neck_02 (0.3 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none
