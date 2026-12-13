# 5r52lg r2 summary (PC session, 2026-12-13)

- Built tip 06033c2b: main.dll SHA1 B37FEB154F4B6229946319FBBC952076CA674278. Test copy C:\HSTest\5r52lg, 3 runs of list-5r52lg-r2, -NoConfirm.
- Pass counts: run1 6/8, run2 4/8, run3 2/8. one_hand_wrench passed 3/3, quick_strong passed 2/3, quick_strong_b passed 2/3.
- Both hands latched (the 7 two-hand cases): run1 5/7, run2 3/7, run3 2/7, so 10/21 overall. In r1 the same cases latched both hands in 11/16. Squeezing 0.05 s after the unfreeze did not help the grab.
- Every failure is still a missed grab ("nothing to grab within 18 cm"). There were no wrong snaps and no snap on an awake, unhurt foe. Snaps: quick_weak_b r1, two_hand_head_70_b r1, quick_weak r3.
- Fake-hand distance to the head's collision in the 0.2 s before the squeeze falls into two patterns:
  (a) the foe has moved away from the hand (8-46 cm, e.g. run2 two_hand_head_70 35 cm, two_hand_head_70_b 46 cm, quick_weak 9-12 cm),
      so the follow hasn't caught up when the squeeze lands;
  (b) misses with the hand only about 3 cm from the collision (run2 two_hand_head 2.4-3.5 cm, left missed; run2 quick_weak_b 2.8-3.3 cm, left missed),
      so the 18 cm overlap search can miss the head even when it is close.


## run1

### quick_weak (FAIL, pass 3 fail 5, spawn 482 958, fps 72)
- grabbed both: no (none)
- hand latches (Grab ... bone): none
- "nothing to grab" lines:
```
[   27.765] [t34496] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) Willie_BP_C_2147481938.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_4.Sphere still, (not scenery) AI_BP_C_2147481905.Sphere still, (not scenery) AI_BP_C_2147481915.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   27.765] [t34496] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) Willie_BP_C_2147481938.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_4.Sphere still, (not scenery) AI_BP_C_2147481905.Sphere still, (not scenery) AI_BP_C_2147481915.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   27.597] [t34496] Script: fake hand 0 to the foe's head: grab point 6.2 cm from where it should be, 3.2 cm from its collision, shift (-21, 54, -13) cm, player at (482, 958), foe bone at (490, 959, 139)
[   27.597] [t34496] Script: fake hand 1 to the foe's head: grab point 1.8 cm from where it should be, 0.0 cm from its collision, shift (-30, 8, 5) cm, player at (482, 958), foe bone at (500, 974, 140)
[   27.708] [t34496] Script: fake hand 0 to the foe's head: grab point 12.9 cm from where it should be, 12.1 cm from its collision, shift (-24, 47, -17) cm, player at (485, 964), foe bone at (486, 956, 133)
[   27.708] [t34496] Script: fake hand 1 to the foe's head: grab point 7.3 cm from where it should be, 9.4 cm from its collision, shift (-34, -2, -3) cm, player at (485, 964), foe bone at (495, 971, 134)
```
- EXPECT FAIL:
```
[   31.861] [t34496] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
[   31.861] [t34496] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_strong (pass, pass 7 fail 0, spawn 482 958, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   53.774] [t34496] Grab: left grip on Willie_BP_C_2147480842.CharacterMesh0 bone Head (4.7 cm from the hand), a body: handed to the game's latch
[   53.775] [t34496] Grab: right grip on Willie_BP_C_2147480842.CharacterMesh0 bone Head (1.7 cm from the hand), a body: handed to the game's latch
[   53.778] [t34496] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   53.778] [t34496] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   53.606] [t34496] Script: fake hand 0 to the foe's head: grab point 0.1 cm from where it should be, 1.3 cm from its collision, shift (18, 74, 16) cm, player at (482, 958), foe bone at (528, 959, 156)
[   53.607] [t34496] Script: fake hand 1 to the foe's head: grab point 0.0 cm from where it should be, 2.2 cm from its collision, shift (-2, 12, 24) cm, player at (482, 958), foe bone at (537, 974, 156)
[   53.718] [t34496] Script: fake hand 0 to the foe's head: grab point 9.6 cm from where it should be, 2.8 cm from its collision, shift (18, 74, 16) cm, player at (482, 958), foe bone at (529, 957, 165)
[   53.718] [t34496] Script: fake hand 1 to the foe's head: grab point 9.7 cm from where it should be, 3.8 cm from its collision, shift (-2, 12, 24) cm, player at (482, 958), foe bone at (538, 972, 165)
```
- EXPECT FAIL: none

### two_hand_head_70 (pass, pass 5 fail 0, spawn 722 442, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   73.766] [t34496] Grab: left grip on Willie_BP_C_2147479517.CharacterMesh0 bone Head (5.0 cm from the hand), a body: handed to the game's latch
[   73.767] [t34496] Grab: right grip on Willie_BP_C_2147479517.CharacterMesh0 bone Head (4.4 cm from the hand), a body: handed to the game's latch
[   73.769] [t34496] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   73.769] [t34496] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   73.598] [t34496] Script: fake hand 0 to the foe's head: grab point 2.3 cm from where it should be, 4.5 cm from its collision, shift (-39, 23, 3) cm, player at (722, 442), foe bone at (738, 460, 147)
[   73.599] [t34496] Script: fake hand 1 to the foe's head: grab point 1.7 cm from where it should be, 1.8 cm from its collision, shift (-15, -6, 12) cm, player at (722, 442), foe bone at (733, 477, 147)
[   73.709] [t34496] Script: fake hand 0 to the foe's head: grab point 5.0 cm from where it should be, 3.3 cm from its collision, shift (-31, 36, 5) cm, player at (722, 442), foe bone at (737, 459, 140)
[   73.710] [t34496] Script: fake hand 1 to the foe's head: grab point 2.5 cm from where it should be, 2.2 cm from its collision, shift (-17, -8, 6) cm, player at (722, 442), foe bone at (731, 476, 140)
```
- EXPECT FAIL: none

### two_hand_head (FAIL, pass 3 fail 5, spawn 482 958, fps 72)
- grabbed both: no (none)
- hand latches (Grab ... bone): none
- "nothing to grab" lines:
```
[   96.774] [t34496] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478377.Sphere still, (not scenery) AI_BP_C_2147478360.Sphere still, (not scenery) )
[   96.774] [t34496] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478377.Sphere still, (not scenery) Willie_BP_C_2147478392.CollisionCylinder still, (not scenery) Willie_BP_C_2147478392.Lock On Detector Beacon still, (not scenery) Willie_BP_C_2147478392.Threat Detector still, (not scenery) AI_BP_C_2147478360.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   96.606] [t34496] Script: fake hand 0 to the foe's head: grab point 7.3 cm from where it should be, 5.6 cm from its collision, shift (61, 37, -14) cm, player at (472, 878), foe bone at (454, 895, 138)
[   96.607] [t34496] Script: fake hand 1 to the foe's head: grab point 3.0 cm from where it should be, 9.7 cm from its collision, shift (-14, 70, 4) cm, player at (472, 878), foe bone at (470, 887, 138)
[   96.717] [t34496] Script: fake hand 0 to the foe's head: grab point 14.0 cm from where it should be, 19.0 cm from its collision, shift (66, 40, -20) cm, player at (472, 879), foe bone at (454, 902, 125)
[   96.718] [t34496] Script: fake hand 1 to the foe's head: grab point 11.2 cm from where it should be, 13.9 cm from its collision, shift (-14, 64, 0) cm, player at (472, 879), foe bone at (464, 889, 125)
```
- EXPECT FAIL:
```
[  100.870] [t34496] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
[  100.870] [t34496] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_weak_b (pass, pass 5 fail 0, spawn 722 1001, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  126.772] [t34496] Grab: left grip on Willie_BP_C_2147477251.CharacterMesh0 bone Head (0.2 cm from the hand), a body: handed to the game's latch
[  126.772] [t34496] Grab: right grip on Willie_BP_C_2147477251.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  126.775] [t34496] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  126.775] [t34496] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  127.300] [t34496] Joints: Willie_BP_C_2147477251's neck snaps (quick twist: both wrists 50 deg in 0.51 s, his neck 17 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 92)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  126.604] [t34496] Script: fake hand 0 to the foe's head: grab point 0.9 cm from where it should be, 0.0 cm from its collision, shift (3, 4, 15) cm, player at (722, 1001), foe bone at (698, 962, 156)
[  126.605] [t34496] Script: fake hand 1 to the foe's head: grab point 0.0 cm from where it should be, 0.6 cm from its collision, shift (-43, -4, 20) cm, player at (722, 1001), foe bone at (716, 964, 156)
[  126.715] [t34496] Script: fake hand 0 to the foe's head: grab point 0.3 cm from where it should be, 0.3 cm from its collision, shift (4, 3, 15) cm, player at (722, 1001), foe bone at (698, 962, 156)
[  126.716] [t34496] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.8 cm from its collision, shift (-43, -4, 20) cm, player at (722, 1001), foe bone at (716, 964, 156)
```
- EXPECT FAIL: none

### quick_strong_b (pass, pass 7 fail 0, spawn 460 477, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  147.787] [t34496] Grab: left grip on Willie_BP_C_2147475905.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  147.787] [t34496] Grab: right grip on Willie_BP_C_2147475905.CharacterMesh0 bone Head (5.1 cm from the hand), a body: handed to the game's latch
[  147.791] [t34496] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  147.791] [t34496] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  147.619] [t34496] Script: fake hand 0 to the foe's head: grab point 4.4 cm from where it should be, 1.0 cm from its collision, shift (14, 40, 5) cm, player at (463, 488), foe bone at (506, 485, 156)
[  147.620] [t34496] Script: fake hand 1 to the foe's head: grab point 1.3 cm from where it should be, 0.0 cm from its collision, shift (-3, -4, 25) cm, player at (463, 488), foe bone at (512, 501, 156)
[  147.731] [t34496] Script: fake hand 0 to the foe's head: grab point 1.0 cm from where it should be, 0.0 cm from its collision, shift (11, 36, 10) cm, player at (464, 493), foe bone at (506, 485, 156)
[  147.731] [t34496] Script: fake hand 1 to the foe's head: grab point 1.2 cm from where it should be, 0.0 cm from its collision, shift (-7, -3, 24) cm, player at (464, 493), foe bone at (513, 502, 156)
```
- EXPECT FAIL: none

### two_hand_head_70_b (pass, pass 5 fail 0, spawn 722 442, fps 71)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  167.788] [t34496] Grab: left grip on Willie_BP_C_2147474807.CharacterMesh0 bone Head (8.1 cm from the hand), a body: handed to the game's latch
[  167.789] [t34496] Grab: right grip on Willie_BP_C_2147474807.CharacterMesh0 bone Head (2.0 cm from the hand), a body: handed to the game's latch
[  167.791] [t34496] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  167.791] [t34496] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  168.955] [t34496] Joints: Willie_BP_C_2147474807's neck snaps (quick twist: both wrists 50 deg in 0.60 s, his neck 43 deg from straight; health 61, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 29)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  167.620] [t34496] Script: fake hand 0 to the foe's head: grab point 4.2 cm from where it should be, 3.0 cm from its collision, shift (-71, -16, 28) cm, player at (722, 442), foe bone at (699, 480, 156)
[  167.620] [t34496] Script: fake hand 1 to the foe's head: grab point 0.0 cm from where it should be, 2.1 cm from its collision, shift (-11, -1, 20) cm, player at (722, 442), foe bone at (682, 481, 156)
[  167.731] [t34496] Script: fake hand 0 to the foe's head: grab point 3.4 cm from where it should be, 2.8 cm from its collision, shift (-74, -19, 22) cm, player at (722, 442), foe bone at (699, 479, 157)
[  167.731] [t34496] Script: fake hand 1 to the foe's head: grab point 0.6 cm from where it should be, 2.7 cm from its collision, shift (-11, -1, 20) cm, player at (722, 442), foe bone at (681, 481, 156)
```
- EXPECT FAIL: none

### one_hand_wrench (pass, pass 4 fail 0, spawn 722 1001, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  189.608] [t34496] Grab: right grip on Willie_BP_C_2147473578.CharacterMesh0 bone neck_02 (0.0 cm from the hand), a body: handed to the game's latch
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

## run2

### quick_weak (FAIL, pass 3 fail 5, spawn 923 927, fps 72)
- grabbed both: no (none)
- hand latches (Grab ... bone): none
- "nothing to grab" lines:
```
[   27.653] [t31608] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147481879.Sphere still, (not scenery) AI_BP_C_2147481869.Sphere still, (not scenery) Willie_BP_C_2147481902.CollisionCylinder still, (not scenery) )
[   27.653] [t31608] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147481879.Sphere still, (not scenery) AI_BP_C_2147481869.Sphere still, (not scenery) Willie_BP_C_2147481902.CollisionCylinder still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   27.485] [t31608] Script: fake hand 0 to the foe's head: grab point 3.9 cm from where it should be, 8.8 cm from its collision, shift (54, -27, 27) cm, player at (923, 927), foe bone at (927, 884, 156)
[   27.485] [t31608] Script: fake hand 1 to the foe's head: grab point 0.0 cm from where it should be, 8.0 cm from its collision, shift (11, -4, 20) cm, player at (923, 927), foe bone at (942, 874, 156)
[   27.597] [t31608] Script: fake hand 0 to the foe's head: grab point 3.4 cm from where it should be, 10.8 cm from its collision, shift (53, -25, 23) cm, player at (923, 927), foe bone at (927, 883, 156)
[   27.597] [t31608] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 8.4 cm from its collision, shift (11, -4, 20) cm, player at (923, 927), foe bone at (942, 874, 156)
```
- EXPECT FAIL:
```
[   31.749] [t31608] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
[   31.749] [t31608] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_strong (pass, pass 7 fail 0, spawn 1010 708, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   54.653] [t31608] Grab: left grip on Willie_BP_C_2147480843.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   54.653] [t31608] Grab: right grip on Willie_BP_C_2147480843.CharacterMesh0 bone Head (0.5 cm from the hand), a body: handed to the game's latch
[   54.656] [t31608] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   54.656] [t31608] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   54.485] [t31608] Script: fake hand 0 to the foe's head: grab point 2.3 cm from where it should be, 1.0 cm from its collision, shift (16, -104, 9) cm, player at (1017, 754), foe bone at (977, 678, 156)
[   54.485] [t31608] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 0.0 cm from its collision, shift (6, -59, 17) cm, player at (1017, 754), foe bone at (978, 660, 156)
[   54.596] [t31608] Script: fake hand 0 to the foe's head: grab point 2.0 cm from where it should be, 0.2 cm from its collision, shift (19, -106, 12) cm, player at (1017, 756), foe bone at (977, 678, 156)
[   54.597] [t31608] Script: fake hand 1 to the foe's head: grab point 0.8 cm from where it should be, 0.0 cm from its collision, shift (6, -61, 17) cm, player at (1017, 756), foe bone at (978, 660, 156)
```
- EXPECT FAIL: none

### two_hand_head_70 (FAIL, pass 3 fail 5, spawn 433 708, fps 72)
- grabbed both: no (none)
- hand latches (Grab ... bone): none
- "nothing to grab" lines:
```
[   73.657] [t31608] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479737.Sphere still, (not scenery) AI_BP_C_2147479720.Sphere still, (not scenery) Willie_BP_C_2147479752.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   73.658] [t31608] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479737.Sphere still, (not scenery) AI_BP_C_2147479720.Sphere still, (not scenery) Willie_BP_C_2147479752.Threat Detector still, (not scenery) Willie_BP_C_2147479752.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   73.490] [t31608] Script: fake hand 0 to the foe's head: grab point 7.2 cm from where it should be, 6.5 cm from its collision, shift (-36, 62, 7) cm, player at (492, 650), foe bone at (467, 676, 156)
[   73.490] [t31608] Script: fake hand 1 to the foe's head: grab point 8.8 cm from where it should be, 19.0 cm from its collision, shift (-55, 75, 16) cm, player at (492, 650), foe bone at (484, 678, 155)
[   73.601] [t31608] Script: fake hand 0 to the foe's head: grab point 48.3 cm from where it should be, 35.1 cm from its collision, shift (-28, 60, 9) cm, player at (495, 646), foe bone at (469, 671, 155)
[   73.601] [t31608] Script: fake hand 1 to the foe's head: grab point 23.1 cm from where it should be, 13.3 cm from its collision, shift (-54, 58, 20) cm, player at (495, 646), foe bone at (486, 672, 156)
```
- EXPECT FAIL:
```
[   77.754] [t31608] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
[   77.754] [t31608] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### two_hand_head (FAIL, pass 4 fail 3, spawn 945 490, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  103.644] [t31608] Grab: right grip on Willie_BP_C_2147478613.CharacterMesh0 bone Head (4.8 cm from the hand), a body: handed to the game's latch
[  103.646] [t31608] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines:
```
[  103.643] [t31608] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478598.Sphere still, (not scenery) AI_BP_C_2147478619.Sphere still, (not scenery) Willie_BP_C_2147478613.CollisionCylinder still, (not scenery) Willie_BP_C_2147478613.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  103.475] [t31608] Script: fake hand 0 to the foe's head: grab point 2.5 cm from where it should be, 3.4 cm from its collision, shift (15, -86, -4) cm, player at (944, 531), foe bone at (942, 494, 118)
[  103.475] [t31608] Script: fake hand 1 to the foe's head: grab point 1.5 cm from where it should be, 3.5 cm from its collision, shift (35, -43, -16) cm, player at (944, 531), foe bone at (933, 479, 118)
[  103.586] [t31608] Script: fake hand 0 to the foe's head: grab point 9.3 cm from where it should be, 2.4 cm from its collision, shift (15, -92, 1) cm, player at (943, 529), foe bone at (930, 494, 125)
[  103.587] [t31608] Script: fake hand 1 to the foe's head: grab point 4.9 cm from where it should be, 2.7 cm from its collision, shift (30, -41, -12) cm, player at (943, 529), foe bone at (921, 479, 125)
```
- EXPECT FAIL:
```
[  105.753] [t31608] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_weak_b (FAIL, pass 4 fail 3, spawn 923 927, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  131.697] [t31608] Grab: right grip on Willie_BP_C_2147477708.CharacterMesh0 bone Head (4.8 cm from the hand), a body: handed to the game's latch
[  131.699] [t31608] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines:
```
[  131.696] [t31608] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477693.Sphere still, (not scenery) Willie_BP_C_2147477708.Threat Detector still, (not scenery) AI_BP_C_2147477676.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  131.515] [t31608] Script: fake hand 0 to the foe's head: grab point 3.2 cm from where it should be, 3.3 cm from its collision, shift (77, -8, 22) cm, player at (923, 927), foe bone at (938, 896, 151)
[  131.515] [t31608] Script: fake hand 1 to the foe's head: grab point 1.0 cm from where it should be, 3.0 cm from its collision, shift (21, 8, 14) cm, player at (923, 927), foe bone at (952, 887, 150)
[  131.626] [t31608] Script: fake hand 0 to the foe's head: grab point 2.7 cm from where it should be, 2.8 cm from its collision, shift (81, -2, 28) cm, player at (923, 927), foe bone at (939, 897, 153)
[  131.626] [t31608] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 2.9 cm from its collision, shift (22, 10, 16) cm, player at (923, 927), foe bone at (953, 888, 152)
```
- EXPECT FAIL:
```
[  133.794] [t31608] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_strong_b (pass, pass 7 fail 0, spawn 433 708, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  156.722] [t31608] Grab: left grip on Willie_BP_C_2147476564.CharacterMesh0 bone Head (3.5 cm from the hand), a body: handed to the game's latch
[  156.722] [t31608] Grab: right grip on Willie_BP_C_2147476564.CharacterMesh0 bone Head (3.9 cm from the hand), a body: handed to the game's latch
[  156.726] [t31608] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  156.726] [t31608] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  156.554] [t31608] Script: fake hand 0 to the foe's head: grab point 2.9 cm from where it should be, 2.3 cm from its collision, shift (-34, 57, 14) cm, player at (433, 708), foe bone at (447, 737, 152)
[  156.554] [t31608] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 2.5 cm from its collision, shift (-20, 10, 17) cm, player at (433, 708), foe bone at (445, 755, 153)
[  156.665] [t31608] Script: fake hand 0 to the foe's head: grab point 1.8 cm from where it should be, 4.2 cm from its collision, shift (-40, 59, 20) cm, player at (433, 708), foe bone at (446, 738, 153)
[  156.665] [t31608] Script: fake hand 1 to the foe's head: grab point 0.6 cm from where it should be, 2.7 cm from its collision, shift (-20, 10, 17) cm, player at (433, 708), foe bone at (444, 756, 153)
```
- EXPECT FAIL: none

### two_hand_head_70_b (pass, pass 5 fail 0, spawn 482 958, fps 71.6)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  176.731] [t31608] Grab: left grip on Willie_BP_C_2147475458.CharacterMesh0 bone Head (15.4 cm from the hand), a body: handed to the game's latch
[  176.732] [t31608] Grab: right grip on Willie_BP_C_2147475458.CharacterMesh0 bone Head (15.6 cm from the hand), a body: handed to the game's latch
[  176.736] [t31608] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  176.736] [t31608] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  176.564] [t31608] Script: fake hand 0 to the foe's head: grab point 52.7 cm from where it should be, 45.7 cm from its collision, shift (-21, 61, 2) cm, player at (503, 887), foe bone at (492, 906, 157)
[  176.564] [t31608] Script: fake hand 1 to the foe's head: grab point 2.6 cm from where it should be, 8.0 cm from its collision, shift (-47, 19, 22) cm, player at (503, 887), foe bone at (506, 910, 156)
[  176.675] [t31608] Script: fake hand 0 to the foe's head: grab point 35.1 cm from where it should be, 26.8 cm from its collision, shift (-21, 61, 2) cm, player at (503, 887), foe bone at (495, 897, 156)
[  176.675] [t31608] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 0.7 cm from its collision, shift (-41, 15, 21) cm, player at (503, 887), foe bone at (506, 911, 156)
```
- EXPECT FAIL: none

### one_hand_wrench (pass, pass 4 fail 0, spawn 482 958, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  198.233] [t31608] Grab: right grip on Willie_BP_C_2147473984.CharacterMesh0 bone neck_02 (0.5 cm from the hand), a body: handed to the game's latch
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

## run3

### quick_weak (pass, pass 5 fail 0, spawn 460 477, fps 70.5)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   27.749] [t22816] Grab: left grip on Willie_BP_C_2147481964.CharacterMesh0 bone Head (8.9 cm from the hand), a body: handed to the game's latch
[   27.750] [t22816] Grab: right grip on Willie_BP_C_2147481964.CharacterMesh0 bone Head (3.5 cm from the hand), a body: handed to the game's latch
[   27.752] [t22816] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   27.752] [t22816] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   28.278] [t22816] Joints: Willie_BP_C_2147481964's neck snaps (quick twist: both wrists 50 deg in 0.51 s, his neck 11 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 40)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   27.581] [t22816] Script: fake hand 0 to the foe's head: grab point 4.4 cm from where it should be, 2.9 cm from its collision, shift (-47, 33, 11) cm, player at (424, 469), foe bone at (424, 525, 146)
[   27.582] [t22816] Script: fake hand 1 to the foe's head: grab point 2.7 cm from where it should be, 0.1 cm from its collision, shift (-6, 14, 12) cm, player at (424, 469), foe bone at (409, 534, 146)
[   27.692] [t22816] Script: fake hand 0 to the foe's head: grab point 2.8 cm from where it should be, 0.4 cm from its collision, shift (-54, 30, 5) cm, player at (424, 469), foe bone at (417, 525, 139)
[   27.693] [t22816] Script: fake hand 1 to the foe's head: grab point 3.6 cm from where it should be, 0.9 cm from its collision, shift (-13, 14, 6) cm, player at (424, 469), foe bone at (402, 534, 139)
```
- EXPECT FAIL: none

### quick_strong (FAIL, pass 5 fail 3, spawn 482 958, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[   48.748] [t22816] Grab: right grip on Willie_BP_C_2147480677.CharacterMesh0 bone upperarm_l (12.6 cm from the hand), a body: handed to the game's latch
[   48.751] [t22816] Grab: right hand: the game latched bone upperarm_l (the mod picked upperarm_l; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines:
```
[   48.748] [t22816] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_4.Sphere still, (not scenery) AI_BP_C_2147480645.Sphere still, (not scenery) AI_BP_C_2147480662.Sphere still, (not scenery) Willie_BP_C_2147480677.Threat Detector still, (not scenery) Willie_BP_C_2147480677.CollisionCylinder still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   48.581] [t22816] Script: fake hand 0 to the foe's head: grab point 5.1 cm from where it should be, 1.6 cm from its collision, shift (41, 24, 11) cm, player at (491, 927), foe bone at (449, 911, 136)
[   48.581] [t22816] Script: fake hand 1 to the foe's head: grab point 1.2 cm from where it should be, 3.1 cm from its collision, shift (-35, 35, 4) cm, player at (491, 927), foe bone at (465, 903, 135)
[   48.692] [t22816] Script: fake hand 0 to the foe's head: grab point 19.6 cm from where it should be, 19.1 cm from its collision, shift (39, 14, -15) cm, player at (489, 925), foe bone at (448, 911, 134)
[   48.692] [t22816] Script: fake hand 1 to the foe's head: grab point 1.9 cm from where it should be, 6.6 cm from its collision, shift (-34, 36, 2) cm, player at (489, 925), foe bone at (464, 903, 133)
```
- EXPECT FAIL:
```
[   50.858] [t22816] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
[   50.858] [t22816] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### two_hand_head_70 (FAIL, pass 4 fail 3, spawn 482 958, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[   70.771] [t22816] Grab: right grip on Willie_BP_C_2147479567.CharacterMesh0 bone Head (2.1 cm from the hand), a body: handed to the game's latch
[   70.774] [t22816] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines:
```
[   70.771] [t22816] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) Willie_BP_C_2147479567.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479535.Sphere still, (not scenery) AI_BP_C_2147479552.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   70.589] [t22816] Script: fake hand 0 to the foe's head: grab point 1.2 cm from where it should be, 0.0 cm from its collision, shift (61, -2, 9) cm, player at (482, 958), foe bone at (486, 912, 156)
[   70.589] [t22816] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.3 cm from its collision, shift (7, -6, 20) cm, player at (482, 958), foe bone at (502, 905, 156)
[   70.700] [t22816] Script: fake hand 0 to the foe's head: grab point 5.2 cm from where it should be, 0.0 cm from its collision, shift (62, 4, 7) cm, player at (482, 958), foe bone at (486, 912, 156)
[   70.700] [t22816] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 0.7 cm from its collision, shift (7, -6, 20) cm, player at (482, 958), foe bone at (502, 905, 156)
```
- EXPECT FAIL:
```
[   72.853] [t22816] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### two_hand_head (FAIL, pass 4 fail 3, spawn 945 490, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[   98.764] [t22816] Grab: right grip on Willie_BP_C_2147478441.CharacterMesh0 bone Head (11.7 cm from the hand), a body: handed to the game's latch
[   98.767] [t22816] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines:
```
[   98.764] [t22816] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478426.Sphere still, (not scenery) AI_BP_C_2147478409.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   98.596] [t22816] Script: fake hand 0 to the foe's head: grab point 33.4 cm from where it should be, 25.6 cm from its collision, shift (41, -55, -4) cm, player at (919, 566), foe bone at (968, 544, 140)
[   98.597] [t22816] Script: fake hand 1 to the foe's head: grab point 1.5 cm from where it should be, 9.8 cm from its collision, shift (53, -66, 11) cm, player at (919, 566), foe bone at (954, 554, 139)
[   98.708] [t22816] Script: fake hand 0 to the foe's head: grab point 51.6 cm from where it should be, 45.4 cm from its collision, shift (41, -55, -4) cm, player at (920, 570), foe bone at (975, 545, 132)
[   98.708] [t22816] Script: fake hand 1 to the foe's head: grab point 2.5 cm from where it should be, 1.6 cm from its collision, shift (54, -63, 9) cm, player at (920, 570), foe bone at (959, 552, 132)
```
- EXPECT FAIL:
```
[  100.874] [t22816] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_weak_b (FAIL, pass 3 fail 4, spawn 482 958, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  126.748] [t22816] Grab: right grip on Willie_BP_C_2147477306.CharacterMesh0 bone upperarm_r (15.9 cm from the hand), a body: handed to the game's latch
[  126.751] [t22816] Grab: right hand: the game latched bone upperarm_r (the mod picked upperarm_r; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines:
```
[  126.747] [t22816] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) Willie_BP_C_2147477306.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477291.Sphere still, (not scenery) AI_BP_C_2147477311.Sphere still, (not scenery) Willie_BP_C_2147477306.Threat Detector still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  126.580] [t22816] Script: fake hand 0 to the foe's head: grab point 32.6 cm from where it should be, 41.6 cm from its collision, shift (-44, 40, 5) cm, player at (519, 902), foe bone at (510, 905, 159)
[  126.580] [t22816] Script: fake hand 1 to the foe's head: grab point 23.0 cm from where it should be, 9.4 cm from its collision, shift (-76, -13, -2) cm, player at (519, 902), foe bone at (516, 920, 162)
[  126.691] [t22816] Script: fake hand 0 to the foe's head: grab point 56.5 cm from where it should be, 52.0 cm from its collision, shift (-44, 40, 5) cm, player at (531, 892), foe bone at (512, 904, 157)
[  126.691] [t22816] Script: fake hand 1 to the foe's head: grab point 48.9 cm from where it should be, 23.6 cm from its collision, shift (-76, -13, -2) cm, player at (531, 892), foe bone at (518, 920, 161)
```
- EXPECT FAIL:
```
[  128.858] [t22816] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
[  128.858] [t22816] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_strong_b (FAIL, pass 6 fail 1, spawn 482 958, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  150.790] [t22816] Grab: left grip on Willie_BP_C_2147476058.CharacterMesh0 bone hand_l (9.2 cm from the hand), a body: handed to the game's latch
[  150.791] [t22816] Grab: right grip on Willie_BP_C_2147476058.CharacterMesh0 bone Head (6.2 cm from the hand), a body: handed to the game's latch
[  150.794] [t22816] Grab: left hand: the game latched bone hand_l (the mod picked hand_l; neck only within the aimed-hand 10 cm)
[  150.794] [t22816] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  150.623] [t22816] Script: fake hand 0 to the foe's head: grab point 2.3 cm from where it should be, 5.1 cm from its collision, shift (63, -12, -3) cm, player at (482, 958), foe bone at (488, 917, 155)
[  150.623] [t22816] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 4.5 cm from its collision, shift (8, -0, 20) cm, player at (482, 958), foe bone at (505, 910, 156)
[  150.734] [t22816] Script: fake hand 0 to the foe's head: grab point 2.5 cm from where it should be, 1.1 cm from its collision, shift (64, -8, -8) cm, player at (482, 958), foe bone at (489, 920, 155)
[  150.734] [t22816] Script: fake hand 1 to the foe's head: grab point 1.2 cm from where it should be, 1.5 cm from its collision, shift (8, 1, 20) cm, player at (482, 958), foe bone at (505, 913, 156)
```
- EXPECT FAIL:
```
[  150.915] [t22816] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### two_hand_head_70_b (FAIL, pass 3 fail 4, spawn 722 442, fps 72)
- grabbed both: no (left)
- hand latches (Grab ... bone):
```
[  170.791] [t22816] Grab: left grip on Willie_BP_C_2147474881.CharacterMesh0 bone lowerarm_r (10.5 cm from the hand), a body: handed to the game's latch
[  170.794] [t22816] Grab: left hand: the game latched bone lowerarm_r (the mod picked lowerarm_r; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines:
```
[  170.791] [t22816] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) Willie_BP_C_2147474881.CharacterMesh0:upperarm_r sim, BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474866.Sphere still, (not scenery) AI_BP_C_2147474849.Sphere still, (not scenery) Willie_BP_C_2147474881.CollisionCylinder still, (not scenery) Willie_BP_C_2147474881.Threat Detector still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  170.623] [t22816] Script: fake hand 0 to the foe's head: grab point 9.6 cm from where it should be, 1.0 cm from its collision, shift (-44, -7, -16) cm, player at (777, 492), foe bone at (789, 457, 128)
[  170.623] [t22816] Script: fake hand 1 to the foe's head: grab point 1.5 cm from where it should be, 5.7 cm from its collision, shift (-28, -63, -5) cm, player at (777, 492), foe bone at (786, 475, 126)
[  170.734] [t22816] Script: fake hand 0 to the foe's head: grab point 50.7 cm from where it should be, 40.5 cm from its collision, shift (-47, -13, -12) cm, player at (782, 492), foe bone at (782, 455, 138)
[  170.734] [t22816] Script: fake hand 1 to the foe's head: grab point 9.0 cm from where it should be, 7.9 cm from its collision, shift (-38, -67, 2) cm, player at (782, 492), foe bone at (777, 472, 137)
```
- EXPECT FAIL:
```
[  172.901] [t22816] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
[  172.901] [t22816] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### one_hand_wrench (pass, pass 4 fail 0, spawn 722 442, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  197.295] [t22816] Grab: right grip on Willie_BP_C_2147473787.CharacterMesh0 bone neck_02 (1.1 cm from the hand), a body: handed to the game's latch
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none
