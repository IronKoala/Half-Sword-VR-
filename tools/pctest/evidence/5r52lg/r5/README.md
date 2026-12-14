# 5r52lg r5 summary (PC session, 2026-12-13)

- Built tip a3516e57: main.dll SHA1 207CC2D18EE0E1A4257A97F1C59F1534B08D1638. Test copy C:\HSTest\5r52lg, 3 runs of list-5r52lg-r5, -NoConfirm.
- Pass counts: run1 5/8, run2 5/8, run3 5/8 (the best so far). The weak cases latched both hands on his head in 6/6.
- **He stays put now.** In cases with fake-hand lines after the squeeze, his head bone moves 5-67 cm in all (the neck and head are free),
  not 0.5-4 m as in r4. No foe fell over or walked off.
- Left-hand misses remain only in the strong cases and two_hand_head: 6 left hands ran all 12 tries, 2 held after 1-3.
  Where the left grip did take something it was often not the Head: neck_01 (x2), upperarm_l (once).
- **Two new failures, with both hands holding his head and no snap:** run1 quick_weak and run3 quick_weak_b hit
  "WAIT TIMEOUT: neck_snaps = 1 (is 0) after 2.00 s". No "quick twist" or "your wrist turns" line was logged in either,
  so the quick-twist check didn't see the twist. His neck_01 twist went -28 -> -34 -> 26 deg over that time, with strain 0.00 and health 100.
- **Awake-foe snap again:** run3 quick_strong snapped at health 82, consciousness 29, which fails "neck_snaps = 0 ... awake, unhurt foe".
  His consciousness fell during the hold (the same pattern as r3 run2).
- Other snaps: quick_weak r2/r3, quick_weak_b r1/r2, two_hand_head r1/r3 (health 72-75, consciousness ~30), two_hand_head_70_b r2/r3 (consciousness 0).


## run1

### quick_weak (FAIL, pass 5 fail 1, spawn 722 1001, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   28.377] [t33508] Grab: left grip on Willie_BP_C_2147481959.CharacterMesh0 bone spine_05 (10.0 cm from the hand), a body: handed to the game's latch
[   28.378] [t33508] Grab: right grip on Willie_BP_C_2147481959.CharacterMesh0 bone Head (2.2 cm from the hand), a body: handed to the game's latch
[   28.380] [t33508] Grab: left hand: the game latched bone Head (the mod picked spine_05; neck only within the aimed-hand 10 cm)
[   28.380] [t33508] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   28.169] [t33508] Script: 20 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:10:02.846 UTC)
[   28.169] [t33508] Script: 20 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:10:02.847 UTC)
[   28.390] [t33508] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   28.390] [t33508] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   28.209] [t33508] Script: fake hand 0 to the foe's head: grab point 3.2 cm from where it should be, 0.5 cm from its collision, shift (61, 30, -5) cm, player at (722, 1001), foe bone at (751, 965, 155)
[   28.210] [t33508] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 0.8 cm from its collision, shift (9, 1, 21) cm, player at (722, 1001), foe bone at (769, 968, 156)
[   28.321] [t33508] Script: fake hand 0 to the foe's head: grab point 3.4 cm from where it should be, 0.8 cm from its collision, shift (65, 37, -4) cm, player at (722, 1001), foe bone at (751, 966, 155)
[   28.321] [t33508] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 1.7 cm from its collision, shift (9, -0, 21) cm, player at (722, 1001), foe bone at (769, 968, 156)
```
- EXPECT FAIL: none

### quick_strong (FAIL, pass 6 fail 2, spawn 433 708, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   52.392] [t33508] Grab: left grip on Willie_BP_C_2147480511.CharacterMesh0 bone neck_01 (4.8 cm from the hand), a body: handed to the game's latch
[   52.392] [t33508] Grab: right grip on Willie_BP_C_2147480511.CharacterMesh0 bone Head (0.7 cm from the hand), a body: handed to the game's latch
[   52.396] [t33508] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze (fake hand 0 lines, 84): first (469.0, 741.0, 159.0), last (462.0, 742.0, 159.0), farthest from first 53 cm
- "nothing to grab" lines:
```
[   52.753] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480479.Sphere still, (not scenery) Willie_BP_C_2147480511.Threat Detector still, (not scenery) Willie_BP_C_2147480511.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   53.128] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480479.Sphere still, (not scenery) Willie_BP_C_2147480511.Threat Detector still, (not scenery) Willie_BP_C_2147480511.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   53.489] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480479.Sphere still, (not scenery) Willie_BP_C_2147480511.Threat Detector still, (not scenery) Willie_BP_C_2147480511.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   53.850] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480479.Sphere still, (not scenery) Willie_BP_C_2147480511.Threat Detector still, (not scenery) Willie_BP_C_2147480511.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   54.226] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480479.Sphere still, (not scenery) Willie_BP_C_2147480511.Threat Detector still, (not scenery) Willie_BP_C_2147480511.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   54.600] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480479.Sphere still, (not scenery) Willie_BP_C_2147480511.Threat Detector still, (not scenery) Willie_BP_C_2147480511.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   54.961] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480479.Sphere still, (not scenery) Willie_BP_C_2147480511.Threat Detector still, (not scenery) Willie_BP_C_2147480511.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   55.337] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480479.Sphere still, (not scenery) Willie_BP_C_2147480511.CollisionCylinder still, (not scenery) Willie_BP_C_2147480511.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   55.697] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480479.Sphere still, (not scenery) Willie_BP_C_2147480511.CollisionCylinder still, (not scenery) Willie_BP_C_2147480511.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   56.072] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480479.Sphere still, (not scenery) Willie_BP_C_2147480511.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   56.447] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480479.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   56.809] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480479.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   52.183] [t33508] Script: 44 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:10:26.862 UTC)
[   52.183] [t33508] Script: 44 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:10:26.862 UTC)
[   52.405] [t33508] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[   52.641] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (1)
[   53.016] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   53.377] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   53.738] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   54.113] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   54.488] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   54.849] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   55.224] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   55.585] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   55.960] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   56.335] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   56.697] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   52.224] [t33508] Script: fake hand 0 to the foe's head: grab point 1.4 cm from where it should be, 0.0 cm from its collision, shift (-14, 63, 4) cm, player at (433, 708), foe bone at (469, 735, 155)
[   52.225] [t33508] Script: fake hand 1 to the foe's head: grab point 0.0 cm from where it should be, 0.1 cm from its collision, shift (-1, 10, 20) cm, player at (433, 708), foe bone at (468, 752, 156)
[   52.336] [t33508] Script: fake hand 0 to the foe's head: grab point 1.6 cm from where it should be, 1.4 cm from its collision, shift (-14, 61, 4) cm, player at (433, 708), foe bone at (469, 735, 156)
[   52.336] [t33508] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.0 cm from its collision, shift (-1, 10, 20) cm, player at (433, 708), foe bone at (468, 752, 156)
```
- EXPECT FAIL:
```
[   57.502] [t33508] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### two_hand_head_70 (pass, pass 5 fail 0, spawn 1010 708, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   77.613] [t33508] Grab: left grip on Willie_BP_C_2147479412.CharacterMesh0 bone Head (1.0 cm from the hand), a body: handed to the game's latch
[   77.614] [t33508] Grab: right grip on Willie_BP_C_2147479412.CharacterMesh0 bone Head (0.9 cm from the hand), a body: handed to the game's latch
[   77.616] [t33508] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   77.616] [t33508] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   77.404] [t33508] Script: 69 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:10:52.082 UTC)
[   77.404] [t33508] Script: 69 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:10:52.083 UTC)
[   77.626] [t33508] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   77.626] [t33508] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   77.446] [t33508] Script: fake hand 0 to the foe's head: grab point 2.8 cm from where it should be, 4.2 cm from its collision, shift (25, -66, 14) cm, player at (1010, 708), foe bone at (983, 671, 156)
[   77.446] [t33508] Script: fake hand 1 to the foe's head: grab point 2.9 cm from where it should be, 4.6 cm from its collision, shift (7, -15, 20) cm, player at (1010, 708), foe bone at (986, 654, 156)
[   77.557] [t33508] Script: fake hand 0 to the foe's head: grab point 2.7 cm from where it should be, 0.8 cm from its collision, shift (30, -66, 15) cm, player at (1010, 708), foe bone at (989, 666, 154)
[   77.557] [t33508] Script: fake hand 1 to the foe's head: grab point 2.5 cm from where it should be, 2.6 cm from its collision, shift (13, -21, 18) cm, player at (1010, 708), foe bone at (992, 648, 154)
```
- EXPECT FAIL: none

### two_hand_head (pass, pass 5 fail 0, spawn 923 927, fps 71.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  100.694] [t33508] Grab: left grip on Willie_BP_C_2147477960.CharacterMesh0 bone Head (2.8 cm from the hand), a body: handed to the game's latch
[  100.695] [t33508] Grab: right grip on Willie_BP_C_2147477960.CharacterMesh0 bone Head (5.2 cm from the hand), a body: handed to the game's latch
[  100.698] [t33508] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  100.698] [t33508] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  102.029] [t33508] Joints: Willie_BP_C_2147477960's neck snaps (quick twist: both wrists 50 deg in 0.60 s, his neck 49 deg from straight; health 72, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 30)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  100.471] [t33508] Script: 92 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:11:15.150 UTC)
[  100.471] [t33508] Script: 92 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:11:15.150 UTC)
[  100.707] [t33508] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  100.707] [t33508] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  100.527] [t33508] Script: fake hand 0 to the foe's head: grab point 7.1 cm from where it should be, 0.0 cm from its collision, shift (-4, -20, -33) cm, player at (923, 927), foe bone at (899, 954, 104)
[  100.527] [t33508] Script: fake hand 1 to the foe's head: grab point 1.3 cm from where it should be, 1.4 cm from its collision, shift (20, 23, -33) cm, player at (923, 927), foe bone at (892, 938, 104)
[  100.638] [t33508] Script: fake hand 0 to the foe's head: grab point 2.5 cm from where it should be, 0.0 cm from its collision, shift (3, -23, -27) cm, player at (923, 927), foe bone at (901, 954, 109)
[  100.638] [t33508] Script: fake hand 1 to the foe's head: grab point 2.4 cm from where it should be, 1.3 cm from its collision, shift (21, 23, -29) cm, player at (923, 927), foe bone at (894, 938, 109)
```
- EXPECT FAIL: none

### quick_weak_b (pass, pass 5 fail 0, spawn 482 958, fps 71.5)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  122.677] [t33508] Grab: left grip on Willie_BP_C_2147476535.CharacterMesh0 bone Head (0.2 cm from the hand), a body: handed to the game's latch
[  122.678] [t33508] Grab: right grip on Willie_BP_C_2147476535.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  122.681] [t33508] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  122.681] [t33508] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  123.208] [t33508] Joints: Willie_BP_C_2147476535's neck snaps (quick twist: both wrists 50 deg in 0.51 s, his neck 12 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 82)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  122.455] [t33508] Script: 114 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:11:37.133 UTC)
[  122.455] [t33508] Script: 114 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:11:37.133 UTC)
[  122.691] [t33508] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  122.691] [t33508] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  122.510] [t33508] Script: fake hand 0 to the foe's head: grab point 3.7 cm from where it should be, 2.9 cm from its collision, shift (42, -24, 21) cm, player at (482, 958), foe bone at (480, 913, 156)
[  122.510] [t33508] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 1.1 cm from its collision, shift (2, -1, 22) cm, player at (482, 958), foe bone at (496, 906, 156)
[  122.621] [t33508] Script: fake hand 0 to the foe's head: grab point 1.7 cm from where it should be, 0.4 cm from its collision, shift (44, -22, 20) cm, player at (482, 958), foe bone at (481, 912, 156)
[  122.621] [t33508] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 0.9 cm from its collision, shift (2, -2, 22) cm, player at (482, 958), foe bone at (497, 905, 156)
```
- EXPECT FAIL: none

### quick_strong_b (pass, pass 7 fail 0, spawn 433 708, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  143.700] [t33508] Grab: left grip on Willie_BP_C_2147475122.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  143.700] [t33508] Grab: right grip on Willie_BP_C_2147475122.CharacterMesh0 bone Head (0.7 cm from the hand), a body: handed to the game's latch
[  143.703] [t33508] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  143.703] [t33508] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  143.476] [t33508] Script: 135 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:11:58.155 UTC)
[  143.476] [t33508] Script: 135 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:11:58.155 UTC)
[  143.712] [t33508] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  143.712] [t33508] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  143.531] [t33508] Script: fake hand 0 to the foe's head: grab point 7.6 cm from where it should be, 7.2 cm from its collision, shift (3, 61, 21) cm, player at (433, 708), foe bone at (473, 728, 156)
[  143.532] [t33508] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 2.9 cm from its collision, shift (0, 10, 20) cm, player at (433, 708), foe bone at (475, 746, 156)
[  143.643] [t33508] Script: fake hand 0 to the foe's head: grab point 3.2 cm from where it should be, 2.1 cm from its collision, shift (1, 58, 20) cm, player at (433, 708), foe bone at (472, 727, 154)
[  143.643] [t33508] Script: fake hand 1 to the foe's head: grab point 2.5 cm from where it should be, 1.5 cm from its collision, shift (1, 10, 20) cm, player at (433, 708), foe bone at (474, 744, 154)
```
- EXPECT FAIL: none

### two_hand_head_70_b (FAIL, pass 4 fail 3, spawn 722 442, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  163.700] [t33508] Grab: right grip on Willie_BP_C_2147474065.CharacterMesh0 bone Head (5.2 cm from the hand), a body: handed to the game's latch
[  163.702] [t33508] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze (fake hand 0 lines, 138): first (687.0, 424.0, 153.0), last (680.0, 405.0, 147.0), farthest from first 38 cm
- "nothing to grab" lines:
```
[  163.699] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474050.Sphere still, (not scenery) Willie_BP_C_2147474065.CollisionCylinder still, (not scenery) Willie_BP_C_2147474065.Threat Detector still, (not scenery) AI_BP_C_2147474033.Sphere still, (not scenery) )
[  164.060] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474050.Sphere still, (not scenery) AI_BP_C_2147474033.Sphere still, (not scenery) )
[  164.436] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474033.Sphere still, (not scenery) AI_BP_C_2147474050.Sphere still, (not scenery) )
[  164.810] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474050.Sphere still, (not scenery) AI_BP_C_2147474033.Sphere still, (not scenery) )
[  165.185] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474050.Sphere still, (not scenery) AI_BP_C_2147474033.Sphere still, (not scenery) )
[  165.547] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474050.Sphere still, (not scenery) AI_BP_C_2147474033.Sphere still, (not scenery) )
[  165.922] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474050.Sphere still, (not scenery) AI_BP_C_2147474033.Sphere still, (not scenery) )
[  166.283] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474050.Sphere still, (not scenery) AI_BP_C_2147474033.Sphere still, (not scenery) )
[  166.658] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474050.Sphere still, (not scenery) AI_BP_C_2147474033.Sphere still, (not scenery) )
[  167.033] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474050.Sphere still, (not scenery) AI_BP_C_2147474033.Sphere still, (not scenery) )
[  167.408] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474050.Sphere still, (not scenery) AI_BP_C_2147474033.Sphere still, (not scenery) )
[  167.769] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474050.Sphere still, (not scenery) AI_BP_C_2147474033.Sphere still, (not scenery) )
[  168.144] [t33508] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474050.Sphere still, (not scenery) AI_BP_C_2147474033.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  163.477] [t33508] Script: 155 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:12:18.155 UTC)
[  163.477] [t33508] Script: 155 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:12:18.155 UTC)
[  163.713] [t33508] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[  163.948] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  164.323] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  164.698] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  165.073] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  165.435] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  165.810] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  166.171] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  166.546] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  166.921] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  167.296] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  167.657] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  168.032] [t33508] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  163.532] [t33508] Script: fake hand 0 to the foe's head: grab point 6.0 cm from where it should be, 1.0 cm from its collision, shift (6, -77, 19) cm, player at (722, 442), foe bone at (679, 422, 153)
[  163.532] [t33508] Script: fake hand 1 to the foe's head: grab point 4.6 cm from where it should be, 2.2 cm from its collision, shift (6, -15, 28) cm, player at (722, 442), foe bone at (672, 407, 153)
[  163.643] [t33508] Script: fake hand 0 to the foe's head: grab point 6.7 cm from where it should be, 3.0 cm from its collision, shift (5, -86, 7) cm, player at (722, 442), foe bone at (684, 426, 152)
[  163.643] [t33508] Script: fake hand 1 to the foe's head: grab point 2.7 cm from where it should be, 3.3 cm from its collision, shift (8, -30, 28) cm, player at (722, 442), foe bone at (672, 413, 152)
```
- EXPECT FAIL:
```
[  168.796] [t33508] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### one_hand_wrench (pass, pass 4 fail 0, spawn 460 477, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  193.189] [t33508] Grab: right grip on Willie_BP_C_2147472624.CharacterMesh0 bone Head (2.5 cm from the hand), a body: handed to the game's latch
[  193.191] [t33508] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

## run2

### quick_weak (pass, pass 5 fail 0, spawn 460 477, fps 71.5)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   27.773] [t11468] Grab: left grip on Willie_BP_C_2147481951.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   27.774] [t11468] Grab: right grip on Willie_BP_C_2147481951.CharacterMesh0 bone Head (0.4 cm from the hand), a body: handed to the game's latch
[   27.777] [t11468] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   27.777] [t11468] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   28.318] [t11468] Joints: Willie_BP_C_2147481951's neck snaps (quick twist: both wrists 50 deg in 0.53 s, his neck 16 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 71)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   27.564] [t11468] Script: 20 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:13:28.659 UTC)
[   27.565] [t11468] Script: 20 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:13:28.659 UTC)
[   27.786] [t11468] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   27.786] [t11468] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   27.607] [t11468] Script: fake hand 0 to the foe's head: grab point 0.6 cm from where it should be, 1.4 cm from its collision, shift (-55, 25, 22) cm, player at (460, 477), foe bone at (459, 523, 156)
[   27.607] [t11468] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.2 cm from its collision, shift (-8, 6, 20) cm, player at (460, 477), foe bone at (444, 532, 156)
[   27.717] [t11468] Script: fake hand 0 to the foe's head: grab point 1.1 cm from where it should be, 1.2 cm from its collision, shift (-56, 25, 24) cm, player at (460, 477), foe bone at (459, 523, 156)
[   27.717] [t11468] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.3 cm from its collision, shift (-9, 6, 20) cm, player at (460, 477), foe bone at (444, 532, 156)
```
- EXPECT FAIL: none

### quick_strong (FAIL, pass 5 fail 3, spawn 460 477, fps 71.1)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[   47.795] [t11468] Grab: right grip on Willie_BP_C_2147480477.CharacterMesh0 bone Head (1.4 cm from the hand), a body: handed to the game's latch
[   47.798] [t11468] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 1, largest 3.3 cm
- foe head after the squeeze (fake hand 0 lines, 84): first (506.0, 490.0, 157.0), last (509.0, 484.0, 148.0), farthest from first 49 cm
- "nothing to grab" lines:
```
[   47.795] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147480477.CharacterMesh0:upperarm_l still, (not scenery) Willie_BP_C_2147480477.CollisionCylinder still, (not scenery) Willie_BP_C_2147480477.CharacterMesh0:upperarm_l still, (not scenery) Willie_BP_C_2147480477.CharacterMesh0:upperarm_l still, (not scenery) Willie_BP_C_2147480477.Threat Detector still, (not scenery) AI_BP_C_2147480445.Sphere still, (not scenery) AI_BP_C_2147480462.Sphere still, (not scenery) )
[   48.156] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480445.Sphere still, (not scenery) Willie_BP_C_2147480477.CharacterMesh0:upperarm_l still, (not scenery) Willie_BP_C_2147480477.CharacterMesh0:upperarm_l still, (not scenery) Willie_BP_C_2147480477.CollisionCylinder still, (not scenery) Willie_BP_C_2147480477.Threat Detector still, (not scenery) AI_BP_C_2147480462.Sphere still, (not scenery) )
[   48.531] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480445.Sphere still, (not scenery) Willie_BP_C_2147480477.Threat Detector still, (not scenery) Willie_BP_C_2147480477.CollisionCylinder still, (not scenery) AI_BP_C_2147480462.Sphere still, (not scenery) )
[   48.906] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480445.Sphere still, (not scenery) Willie_BP_C_2147480477.Threat Detector still, (not scenery) AI_BP_C_2147480462.Sphere still, (not scenery) )
[   49.267] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480445.Sphere still, (not scenery) AI_BP_C_2147480462.Sphere still, (not scenery) )
[   49.628] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480445.Sphere still, (not scenery) AI_BP_C_2147480462.Sphere still, (not scenery) )
[   49.989] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480445.Sphere still, (not scenery) AI_BP_C_2147480462.Sphere still, (not scenery) )
[   50.364] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480445.Sphere still, (not scenery) Willie_BP_C_2147480477.Threat Detector still, (not scenery) Willie_BP_C_2147480477.CollisionCylinder still, (not scenery) AI_BP_C_2147480462.Sphere still, (not scenery) )
[   50.740] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480445.Sphere still, (not scenery) )
[   51.100] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480445.Sphere still, (not scenery) )
[   51.461] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480445.Sphere still, (not scenery) )
[   51.836] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480445.Sphere still, (not scenery) )
[   52.197] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480445.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   47.572] [t11468] Script: 40 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:13:48.667 UTC)
[   47.572] [t11468] Script: 40 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:13:48.667 UTC)
[   47.808] [t11468] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[   48.044] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   48.419] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   48.794] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   49.155] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   49.516] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   49.877] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   50.252] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   50.627] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   50.988] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   51.349] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   51.725] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   52.085] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   47.627] [t11468] Script: fake hand 0 to the foe's head: grab point 6.6 cm from where it should be, 0.0 cm from its collision, shift (-1, 70, 2) cm, player at (460, 477), foe bone at (504, 484, 153)
[   47.627] [t11468] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.0 cm from its collision, shift (7, 6, 18) cm, player at (460, 477), foe bone at (512, 500, 153)
[   47.738] [t11468] Script: fake hand 0 to the foe's head: grab point 8.6 cm from where it should be, 6.5 cm from its collision, shift (-12, 63, -3) cm, player at (460, 477), foe bone at (505, 483, 153)
[   47.739] [t11468] Script: fake hand 1 to the foe's head: grab point 0.6 cm from where it should be, 0.0 cm from its collision, shift (6, 6, 18) cm, player at (460, 477), foe bone at (512, 499, 153)
```
- EXPECT FAIL:
```
[   52.905] [t11468] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
[   53.058] [t11468] EXPECT FAIL: foe_yields = 0 (is 1) - (rig) he is awake and not yielding before the twist
```

### two_hand_head_70 (pass, pass 5 fail 0, spawn 923 927, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   72.795] [t11468] Grab: left grip on Willie_BP_C_2147479329.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   72.795] [t11468] Grab: right grip on Willie_BP_C_2147479329.CharacterMesh0 bone Head (0.9 cm from the hand), a body: handed to the game's latch
[   72.799] [t11468] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   72.799] [t11468] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   72.571] [t11468] Script: 65 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:14:13.666 UTC)
[   72.571] [t11468] Script: 65 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:14:13.666 UTC)
[   72.807] [t11468] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   72.807] [t11468] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   72.626] [t11468] Script: fake hand 0 to the foe's head: grab point 0.7 cm from where it should be, 0.0 cm from its collision, shift (-11, -38, 18) cm, player at (923, 927), foe bone at (890, 934, 153)
[   72.627] [t11468] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 0.0 cm from its collision, shift (13, 2, 18) cm, player at (923, 927), foe bone at (883, 917, 153)
[   72.738] [t11468] Script: fake hand 0 to the foe's head: grab point 0.5 cm from where it should be, 0.0 cm from its collision, shift (-11, -39, 17) cm, player at (923, 927), foe bone at (890, 934, 153)
[   72.738] [t11468] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 0.0 cm from its collision, shift (13, 1, 18) cm, player at (923, 927), foe bone at (883, 917, 153)
```
- EXPECT FAIL: none

### two_hand_head (FAIL, pass 4 fail 3, spawn 923 927, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   95.799] [t11468] Grab: right grip on Willie_BP_C_2147478167.CharacterMesh0 bone Head (0.7 cm from the hand), a body: handed to the game's latch
[   96.160] [t11468] Grab: left grip on Willie_BP_C_2147478167.CharacterMesh0 bone upperarm_l (11.9 cm from the hand), a body: handed to the game's latch
[   95.802] [t11468] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze (fake hand 0 lines, 138): first (873.0, 935.0, 147.0), last (874.0, 904.0, 153.0), farthest from first 58 cm
- "nothing to grab" lines:
```
[   95.799] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478152.Sphere still, (not scenery) Willie_BP_C_2147478167.Threat Detector still, (not scenery) Willie_BP_C_2147478167.CollisionCylinder still, (not scenery) Willie_BP_C_2147478167.CharacterMesh0:upperarm_l still, (not scenery) Willie_BP_C_2147478167.CharacterMesh0:upperarm_l still, (not scenery) Willie_BP_C_2147478167.CharacterMesh0:upperarm_l still, (not scenery) Willie_BP_C_2147478167.CharacterMesh0:upperarm_l still, (not scenery) Willie_BP_C_2147478167.Lock On Detector Beacon still, (not scenery) Willie_BP_C_2147478167.CharacterMesh0:upperarm_l still, (not scenery) AI_BP_C_2147478135.Sphere still, (not scenery) )
[   96.882] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478135.Sphere still, (not scenery) AI_BP_C_2147478152.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   97.257] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478135.Sphere still, (not scenery) AI_BP_C_2147478152.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   97.632] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478135.Sphere still, (not scenery) AI_BP_C_2147478152.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   97.994] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478135.Sphere still, (not scenery) AI_BP_C_2147478152.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   98.368] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478152.Sphere still, (not scenery) AI_BP_C_2147478135.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   98.729] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478152.Sphere still, (not scenery) AI_BP_C_2147478135.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   99.090] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478152.Sphere still, (not scenery) AI_BP_C_2147478135.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   99.465] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478152.Sphere still, (not scenery) AI_BP_C_2147478135.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   99.826] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478152.Sphere still, (not scenery) AI_BP_C_2147478135.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[  100.187] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478152.Sphere still, (not scenery) AI_BP_C_2147478135.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   95.576] [t11468] Script: 88 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:14:36.671 UTC)
[   95.576] [t11468] Script: 88 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:14:36.671 UTC)
[   95.812] [t11468] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[   96.048] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   96.409] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   96.770] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (3)
[   97.145] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   97.520] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   97.881] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   98.256] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   98.617] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   98.978] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   99.353] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   99.714] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  100.076] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   95.631] [t11468] Script: fake hand 0 to the foe's head: grab point 13.9 cm from where it should be, 10.1 cm from its collision, shift (4, -40, -0) cm, player at (923, 927), foe bone at (878, 939, 153)
[   95.631] [t11468] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 3.9 cm from its collision, shift (-6, 10, 17) cm, player at (923, 927), foe bone at (871, 923, 152)
[   95.742] [t11468] Script: fake hand 0 to the foe's head: grab point 35.5 cm from where it should be, 23.3 cm from its collision, shift (-14, -58, 8) cm, player at (923, 927), foe bone at (877, 937, 152)
[   95.743] [t11468] Script: fake hand 1 to the foe's head: grab point 3.0 cm from where it should be, 0.9 cm from its collision, shift (-6, 11, 16) cm, player at (923, 927), foe bone at (869, 921, 150)
```
- EXPECT FAIL:
```
[  100.881] [t11468] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_weak_b (pass, pass 5 fail 0, spawn 460 477, fps 71.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  126.777] [t11468] Grab: left grip on Willie_BP_C_2147476810.CharacterMesh0 bone Head (0.7 cm from the hand), a body: handed to the game's latch
[  126.778] [t11468] Grab: right grip on Willie_BP_C_2147476810.CharacterMesh0 bone Head (0.8 cm from the hand), a body: handed to the game's latch
[  126.780] [t11468] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  126.780] [t11468] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  127.306] [t11468] Joints: Willie_BP_C_2147476810's neck snaps (quick twist: both wrists 51 deg in 0.51 s, his neck -12 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 94)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  126.554] [t11468] Script: 119 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:15:07.649 UTC)
[  126.555] [t11468] Script: 119 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:15:07.649 UTC)
[  126.790] [t11468] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  126.790] [t11468] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  126.610] [t11468] Script: fake hand 0 to the foe's head: grab point 1.0 cm from where it should be, 0.9 cm from its collision, shift (-2, 1, 20) cm, player at (460, 477), foe bone at (503, 493, 156)
[  126.610] [t11468] Script: fake hand 1 to the foe's head: grab point 0.6 cm from where it should be, 0.7 cm from its collision, shift (36, -24, 20) cm, player at (460, 477), foe bone at (488, 502, 156)
[  126.721] [t11468] Script: fake hand 0 to the foe's head: grab point 0.1 cm from where it should be, 0.3 cm from its collision, shift (-5, -1, 20) cm, player at (460, 477), foe bone at (502, 491, 156)
[  126.721] [t11468] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.5 cm from its collision, shift (35, -26, 20) cm, player at (460, 477), foe bone at (487, 500, 156)
```
- EXPECT FAIL: none

### quick_strong_b (FAIL, pass 6 fail 2, spawn 482 958, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  147.803] [t11468] Grab: right grip on Willie_BP_C_2147475465.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  147.806] [t11468] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze (fake hand 0 lines, 84): first (483.0, 915.0, 147.0), last (491.0, 907.0, 142.0), farthest from first 21 cm
- "nothing to grab" lines:
```
[  147.803] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475471.Sphere still, (not scenery) )
[  148.164] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475471.Sphere still, (not scenery) )
[  148.539] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475471.Sphere still, (not scenery) )
[  148.914] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475471.Sphere still, (not scenery) )
[  149.289] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475471.Sphere still, (not scenery) )
[  149.650] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475471.Sphere still, (not scenery) )
[  150.025] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475471.Sphere still, (not scenery) )
[  150.386] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475471.Sphere still, (not scenery) )
[  150.761] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475471.Sphere still, (not scenery) )
[  151.136] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475471.Sphere still, (not scenery) )
[  151.497] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475471.Sphere still, (not scenery) )
[  151.858] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475471.Sphere still, (not scenery) )
[  152.220] [t11468] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475471.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  147.594] [t11468] Script: 140 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:15:28.689 UTC)
[  147.594] [t11468] Script: 140 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:15:28.689 UTC)
[  147.816] [t11468] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[  148.052] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  148.427] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  148.802] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  149.177] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  149.538] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  149.914] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  150.274] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  150.649] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  151.024] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  151.385] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  151.746] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  152.107] [t11468] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  147.635] [t11468] Script: fake hand 0 to the foe's head: grab point 17.0 cm from where it should be, 18.0 cm from its collision, shift (77, 3, 59) cm, player at (482, 958), foe bone at (484, 919, 158)
[  147.635] [t11468] Script: fake hand 1 to the foe's head: grab point 2.0 cm from where it should be, 5.5 cm from its collision, shift (4, 3, 19) cm, player at (482, 958), foe bone at (499, 912, 155)
[  147.746] [t11468] Script: fake hand 0 to the foe's head: grab point 43.2 cm from where it should be, 45.9 cm from its collision, shift (78, 0, 54) cm, player at (482, 958), foe bone at (482, 916, 156)
[  147.747] [t11468] Script: fake hand 1 to the foe's head: grab point 1.0 cm from where it should be, 10.1 cm from its collision, shift (2, -1, 19) cm, player at (482, 958), foe bone at (498, 909, 155)
```
- EXPECT FAIL:
```
[  152.913] [t11468] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### two_hand_head_70_b (pass, pass 5 fail 0, spawn 722 1001, fps 71.4)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  172.804] [t11468] Grab: left grip on Willie_BP_C_2147474152.CharacterMesh0 bone Head (16.5 cm from the hand), a body: handed to the game's latch
[  172.804] [t11468] Grab: right grip on Willie_BP_C_2147474152.CharacterMesh0 bone Head (0.2 cm from the hand), a body: handed to the game's latch
[  172.807] [t11468] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  172.807] [t11468] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  173.541] [t11468] Joints: Willie_BP_C_2147474152's neck snaps (quick twist: both wrists 40 deg in 0.60 s, his neck 33 deg from straight; health 52, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 0)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  172.595] [t11468] Script: 165 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:15:53.690 UTC)
[  172.595] [t11468] Script: 165 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:15:53.690 UTC)
[  172.817] [t11468] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  172.817] [t11468] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  172.636] [t11468] Script: fake hand 0 to the foe's head: grab point 1.9 cm from where it should be, 0.0 cm from its collision, shift (32, -58, 32) cm, player at (722, 1001), foe bone at (688, 968, 156)
[  172.637] [t11468] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 0.0 cm from its collision, shift (-3, -8, 22) cm, player at (722, 1001), foe bone at (693, 951, 156)
[  172.748] [t11468] Script: fake hand 0 to the foe's head: grab point 2.6 cm from where it should be, 0.0 cm from its collision, shift (37, -58, 27) cm, player at (722, 1001), foe bone at (689, 967, 156)
[  172.748] [t11468] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 0.0 cm from its collision, shift (-2, -9, 21) cm, player at (722, 1001), foe bone at (694, 950, 156)
```
- EXPECT FAIL: none

### one_hand_wrench (pass, pass 4 fail 0, spawn 433 708, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  194.304] [t11468] Grab: right grip on Willie_BP_C_2147472246.CharacterMesh0 bone neck_02 (0.6 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

## run3

### quick_weak (pass, pass 5 fail 0, spawn 722 1001, fps 71.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   27.890] [t35100] Grab: left grip on Willie_BP_C_2147481930.CharacterMesh0 bone Head (1.5 cm from the hand), a body: handed to the game's latch
[   27.891] [t35100] Grab: right grip on Willie_BP_C_2147481930.CharacterMesh0 bone Head (2.0 cm from the hand), a body: handed to the game's latch
[   27.893] [t35100] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   27.893] [t35100] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   28.432] [t35100] Joints: Willie_BP_C_2147481930's neck snaps (quick twist: both wrists 50 deg in 0.53 s, his neck -3 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 91)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   27.681] [t35100] Script: 20 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:16:55.300 UTC)
[   27.681] [t35100] Script: 20 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:16:55.300 UTC)
[   27.903] [t35100] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   27.903] [t35100] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   27.722] [t35100] Script: fake hand 0 to the foe's head: grab point 0.6 cm from where it should be, 2.7 cm from its collision, shift (43, 19, 18) cm, player at (722, 1001), foe bone at (739, 978, 153)
[   27.723] [t35100] Script: fake hand 1 to the foe's head: grab point 0.7 cm from where it should be, 0.9 cm from its collision, shift (-2, 12, 18) cm, player at (722, 1001), foe bone at (756, 980, 153)
[   27.834] [t35100] Script: fake hand 0 to the foe's head: grab point 4.4 cm from where it should be, 4.6 cm from its collision, shift (40, 21, 16) cm, player at (722, 1001), foe bone at (733, 982, 150)
[   27.834] [t35100] Script: fake hand 1 to the foe's head: grab point 4.4 cm from where it should be, 3.1 cm from its collision, shift (-6, 14, 16) cm, player at (722, 1001), foe bone at (750, 984, 150)
```
- EXPECT FAIL: none

### quick_strong (FAIL, pass 6 fail 1, spawn 722 1001, fps 70.5)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   47.911] [t35100] Grab: right grip on Willie_BP_C_2147480569.CharacterMesh0 bone Head (0.1 cm from the hand), a body: handed to the game's latch
[   48.271] [t35100] Grab: left grip on Willie_BP_C_2147480569.CharacterMesh0 bone Head (2.2 cm from the hand), a body: handed to the game's latch
[   47.913] [t35100] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   48.275] [t35100] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze (fake hand 0 lines, 3): first (702.0, 960.0, 162.0), last (699.0, 962.0, 162.0), farthest from first 5 cm
- "nothing to grab" lines:
```
[   47.910] [t35100] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480554.Sphere still, (not scenery) Willie_BP_C_2147480569.Lock On Detector Beacon still, (not scenery) Willie_BP_C_2147480569.CollisionCylinder still, (not scenery) Willie_BP_C_2147480569.Threat Detector still, (not scenery) AI_BP_C_2147480537.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines:
```
[   48.689] [t35100] Joints: Willie_BP_C_2147480569's neck snaps (quick twist: both wrists 50 deg in 0.40 s, his neck 57 deg from straight; health 82, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 29)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   47.687] [t35100] Script: 40 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:17:15.307 UTC)
[   47.688] [t35100] Script: 40 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:17:15.307 UTC)
[   47.923] [t35100] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[   48.159] [t35100] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   48.284] [t35100] Script: fake hand 0 holds something: stops following the foe's head (after 1 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   47.729] [t35100] Script: fake hand 0 to the foe's head: grab point 4.7 cm from where it should be, 0.9 cm from its collision, shift (47, -63, 29) cm, player at (722, 1001), foe bone at (694, 962, 156)
[   47.729] [t35100] Script: fake hand 1 to the foe's head: grab point 0.6 cm from where it should be, 1.4 cm from its collision, shift (9, -13, 21) cm, player at (722, 1001), foe bone at (699, 945, 156)
[   47.840] [t35100] Script: fake hand 0 to the foe's head: grab point 4.0 cm from where it should be, 0.0 cm from its collision, shift (46, -66, 16) cm, player at (722, 1001), foe bone at (694, 962, 156)
[   47.840] [t35100] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 0.0 cm from its collision, shift (9, -14, 21) cm, player at (722, 1001), foe bone at (699, 945, 156)
```
- EXPECT FAIL:
```
[   50.492] [t35100] EXPECT FAIL: neck_snaps = 0 (is 1) - a quick 50 deg twist does not snap an awake, unhurt foe
```

### two_hand_head_70 (pass, pass 5 fail 0, spawn 460 477, fps 70.2)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   70.927] [t35100] Grab: left grip on Willie_BP_C_2147479328.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   70.928] [t35100] Grab: right grip on Willie_BP_C_2147479328.CharacterMesh0 bone Head (0.1 cm from the hand), a body: handed to the game's latch
[   70.931] [t35100] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   70.931] [t35100] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   70.704] [t35100] Script: 63 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:17:38.324 UTC)
[   70.705] [t35100] Script: 63 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:17:38.324 UTC)
[   70.940] [t35100] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   70.940] [t35100] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   70.760] [t35100] Script: fake hand 0 to the foe's head: grab point 5.4 cm from where it should be, 4.8 cm from its collision, shift (15, 63, 21) cm, player at (460, 477), foe bone at (503, 485, 156)
[   70.760] [t35100] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 2.7 cm from its collision, shift (3, 10, 20) cm, player at (460, 477), foe bone at (510, 501, 156)
[   70.871] [t35100] Script: fake hand 0 to the foe's head: grab point 2.8 cm from where it should be, 2.1 cm from its collision, shift (14, 60, 22) cm, player at (460, 477), foe bone at (502, 484, 155)
[   70.871] [t35100] Script: fake hand 1 to the foe's head: grab point 2.1 cm from where it should be, 1.3 cm from its collision, shift (3, 9, 20) cm, player at (460, 477), foe bone at (509, 501, 155)
```
- EXPECT FAIL: none

### two_hand_head (pass, pass 5 fail 0, spawn 945 490, fps 71.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   93.973] [t35100] Grab: left grip on Willie_BP_C_2147477656.CharacterMesh0 bone Head (3.0 cm from the hand), a body: handed to the game's latch
[   93.973] [t35100] Grab: right grip on Willie_BP_C_2147477656.CharacterMesh0 bone Head (4.2 cm from the hand), a body: handed to the game's latch
[   93.976] [t35100] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   93.976] [t35100] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 1, largest 6.5 cm
- foe head after the squeeze: no fake-hand lines
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   95.321] [t35100] Joints: Willie_BP_C_2147477656's neck snaps (quick twist: both wrists 50 deg in 0.60 s, his neck 59 deg from straight; health 75, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 28)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   93.750] [t35100] Script: 86 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:18:01.369 UTC)
[   93.750] [t35100] Script: 86 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:18:01.369 UTC)
[   93.986] [t35100] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   93.986] [t35100] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   93.805] [t35100] Script: fake hand 0 to the foe's head: grab point 0.9 cm from where it should be, 8.8 cm from its collision, shift (-45, -37, 16) cm, player at (945, 490), foe bone at (897, 508, 155)
[   93.805] [t35100] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 11.4 cm from its collision, shift (-7, -16, 20) cm, player at (945, 490), foe bone at (884, 496, 155)
[   93.916] [t35100] Script: fake hand 0 to the foe's head: grab point 0.5 cm from where it should be, 12.7 cm from its collision, shift (-45, -38, 18) cm, player at (945, 490), foe bone at (897, 508, 155)
[   93.916] [t35100] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 15.2 cm from its collision, shift (-8, -15, 20) cm, player at (945, 490), foe bone at (884, 496, 155)
```
- EXPECT FAIL: none

### quick_weak_b (FAIL, pass 5 fail 1, spawn 722 1001, fps 71.7)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  116.006] [t35100] Grab: left grip on Willie_BP_C_2147476332.CharacterMesh0 bone clavicle_r (7.2 cm from the hand), a body: handed to the game's latch
[  116.007] [t35100] Grab: right grip on Willie_BP_C_2147476332.CharacterMesh0 bone Head (2.8 cm from the hand), a body: handed to the game's latch
[  116.009] [t35100] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  116.049] [t35100] Grab: left hand: the game latched bone Head (the mod picked clavicle_r; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  115.783] [t35100] Script: 108 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:18:23.403 UTC)
[  115.783] [t35100] Script: 108 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:18:23.403 UTC)
[  116.019] [t35100] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[  116.061] [t35100] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  115.839] [t35100] Script: fake hand 0 to the foe's head: grab point 3.6 cm from where it should be, 1.7 cm from its collision, shift (72, 17, -3) cm, player at (722, 1001), foe bone at (762, 986, 122)
[  115.839] [t35100] Script: fake hand 1 to the foe's head: grab point 1.4 cm from where it should be, 4.1 cm from its collision, shift (31, 24, -12) cm, player at (722, 1001), foe bone at (780, 983, 122)
[  115.950] [t35100] Script: fake hand 0 to the foe's head: grab point 6.5 cm from where it should be, 4.7 cm from its collision, shift (72, 14, -7) cm, player at (722, 1001), foe bone at (761, 988, 113)
[  115.950] [t35100] Script: fake hand 1 to the foe's head: grab point 6.0 cm from where it should be, 4.2 cm from its collision, shift (31, 24, -16) cm, player at (722, 1001), foe bone at (779, 986, 113)
```
- EXPECT FAIL: none

### quick_strong_b (FAIL, pass 6 fail 2, spawn 1010 708, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  140.005] [t35100] Grab: left grip on Willie_BP_C_2147474893.CharacterMesh0 bone neck_01 (2.9 cm from the hand), a body: handed to the game's latch
[  140.006] [t35100] Grab: right grip on Willie_BP_C_2147474893.CharacterMesh0 bone Head (1.1 cm from the hand), a body: handed to the game's latch
[  140.009] [t35100] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze (fake hand 0 lines, 84): first (991.0, 670.0, 165.0), last (997.0, 662.0, 154.0), farthest from first 33 cm
- "nothing to grab" lines:
```
[  140.366] [t35100] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147474893.CollisionCylinder still, (not scenery) AI_BP_C_2147474861.Sphere still, (not scenery) AI_BP_C_2147474878.Sphere still, (not scenery) )
[  140.741] [t35100] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147474893.CollisionCylinder still, (not scenery) AI_BP_C_2147474861.Sphere still, (not scenery) AI_BP_C_2147474878.Sphere still, (not scenery) )
[  141.116] [t35100] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147474893.CollisionCylinder still, (not scenery) AI_BP_C_2147474861.Sphere still, (not scenery) AI_BP_C_2147474878.Sphere still, (not scenery) )
[  141.477] [t35100] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147474893.CollisionCylinder still, (not scenery) AI_BP_C_2147474861.Sphere still, (not scenery) AI_BP_C_2147474878.Sphere still, (not scenery) )
[  141.853] [t35100] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147474893.CollisionCylinder still, (not scenery) AI_BP_C_2147474861.Sphere still, (not scenery) AI_BP_C_2147474878.Sphere still, (not scenery) )
[  142.227] [t35100] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147474893.CollisionCylinder still, (not scenery) AI_BP_C_2147474861.Sphere still, (not scenery) AI_BP_C_2147474878.Sphere still, (not scenery) )
[  142.588] [t35100] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147474893.CollisionCylinder still, (not scenery) AI_BP_C_2147474861.Sphere still, (not scenery) AI_BP_C_2147474878.Sphere still, (not scenery) )
[  142.963] [t35100] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147474893.CollisionCylinder still, (not scenery) AI_BP_C_2147474861.Sphere still, (not scenery) AI_BP_C_2147474878.Sphere still, (not scenery) )
[  143.338] [t35100] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147474893.CollisionCylinder still, (not scenery) AI_BP_C_2147474861.Sphere still, (not scenery) AI_BP_C_2147474878.Sphere still, (not scenery) )
[  143.699] [t35100] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147474893.CollisionCylinder still, (not scenery) AI_BP_C_2147474861.Sphere still, (not scenery) AI_BP_C_2147474878.Sphere still, (not scenery) )
[  144.060] [t35100] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147474893.CollisionCylinder still, (not scenery) AI_BP_C_2147474861.Sphere still, (not scenery) AI_BP_C_2147474878.Sphere still, (not scenery) )
[  144.436] [t35100] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147474893.CollisionCylinder still, (not scenery) AI_BP_C_2147474861.Sphere still, (not scenery) AI_BP_C_2147474878.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  139.782] [t35100] Script: 132 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:18:47.401 UTC)
[  139.782] [t35100] Script: 132 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:18:47.401 UTC)
[  140.018] [t35100] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[  140.254] [t35100] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (1)
[  140.630] [t35100] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  141.004] [t35100] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  141.365] [t35100] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  141.740] [t35100] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  142.115] [t35100] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  142.476] [t35100] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  142.851] [t35100] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  143.226] [t35100] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  143.587] [t35100] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  143.948] [t35100] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  144.323] [t35100] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  139.837] [t35100] Script: fake hand 0 to the foe's head: grab point 2.5 cm from where it should be, 0.6 cm from its collision, shift (24, -76, 10) cm, player at (1010, 708), foe bone at (1003, 666, 156)
[  139.838] [t35100] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 1.1 cm from its collision, shift (34, -32, 21) cm, player at (1010, 708), foe bone at (1000, 649, 156)
[  139.948] [t35100] Script: fake hand 0 to the foe's head: grab point 2.8 cm from where it should be, 0.0 cm from its collision, shift (22, -78, 6) cm, player at (1010, 708), foe bone at (1003, 666, 156)
[  139.949] [t35100] Script: fake hand 1 to the foe's head: grab point 1.0 cm from where it should be, 2.0 cm from its collision, shift (33, -33, 21) cm, player at (1010, 708), foe bone at (1000, 649, 155)
```
- EXPECT FAIL:
```
[  145.115] [t35100] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### two_hand_head_70_b (pass, pass 5 fail 0, spawn 722 1001, fps 70.7)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  165.041] [t35100] Grab: right grip on Willie_BP_C_2147473703.CharacterMesh0 bone Head (1.6 cm from the hand), a body: handed to the game's latch
[  166.139] [t35100] Grab: left grip on Willie_BP_C_2147473703.CharacterMesh0 bone Head (5.4 cm from the hand), a body: handed to the game's latch
[  165.044] [t35100] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  166.143] [t35100] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze (fake hand 0 lines, 10): first (768.0, 999.0, 156.0), last (729.0, 1045.0, 127.0), farthest from first 67 cm
- "nothing to grab" lines:
```
[  165.041] [t35100] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473688.Sphere still, (not scenery) AI_BP_C_2147473671.Sphere still, (not scenery) Willie_BP_C_2147473703.Threat Detector still, (not scenery) Willie_BP_C_2147473703.CollisionCylinder still, (not scenery) Willie_BP_C_2147473703.CharacterMesh0:neck_02 sim, )
[  165.402] [t35100] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473688.Sphere still, (not scenery) AI_BP_C_2147473671.Sphere still, (not scenery) Willie_BP_C_2147473703.Threat Detector still, (not scenery) Willie_BP_C_2147473703.CollisionCylinder still, (not scenery) Willie_BP_C_2147473703.CharacterMesh0:neck_02 sim, Willie_BP_C_2147473703.Lock On Detector Beacon still, (not scenery) )
[  165.778] [t35100] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473688.Sphere still, (not scenery) AI_BP_C_2147473671.Sphere still, (not scenery) Willie_BP_C_2147473703.Threat Detector still, (not scenery) Willie_BP_C_2147473703.CharacterMesh0:hand_r still, (not scenery) )
```
- "Joints: ... neck snaps" lines:
```
[  166.750] [t35100] Joints: Willie_BP_C_2147473703's neck snaps (quick twist: both wrists 40 deg in 0.60 s, his neck -85 deg from straight; health 53, Fallen 0 Downed 0 Give Up 0 Asleep 1 DED 0, consciousness 0)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  164.818] [t35100] Script: 157 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:19:12.437 UTC)
[  164.818] [t35100] Script: 157 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:19:12.437 UTC)
[  165.054] [t35100] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[  165.290] [t35100] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  165.665] [t35100] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  166.026] [t35100] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  166.151] [t35100] Script: fake hand 0 holds something: stops following the foe's head (after 3 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  164.859] [t35100] Script: fake hand 0 to the foe's head: grab point 1.4 cm from where it should be, 0.1 cm from its collision, shift (74, 32, 15) cm, player at (722, 1001), foe bone at (762, 1006, 157)
[  164.859] [t35100] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 0.0 cm from its collision, shift (31, 45, 22) cm, player at (722, 1001), foe bone at (780, 1004, 157)
[  164.970] [t35100] Script: fake hand 0 to the foe's head: grab point 1.3 cm from where it should be, 0.0 cm from its collision, shift (74, 35, 16) cm, player at (722, 1001), foe bone at (761, 1007, 157)
[  164.971] [t35100] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 0.0 cm from its collision, shift (30, 46, 22) cm, player at (722, 1001), foe bone at (779, 1005, 157)
```
- EXPECT FAIL: none

### one_hand_wrench (pass, pass 4 fail 0, spawn 722 442, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  187.518] [t35100] Grab: right grip on Willie_BP_C_2147471579.CharacterMesh0 bone Head (2.2 cm from the hand), a body: handed to the game's latch
[  187.521] [t35100] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none
