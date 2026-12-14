# 5r52lg r3 summary (PC session, 2026-12-13)

- Built tip 13299635: main.dll SHA1 65373D1D1CE7A452025E48F3A4E3AF5CAB9F1C6B. Test copy C:\HSTest\5r52lg, 3 runs of list-5r52lg-r3, -NoConfirm.
- Pass counts: run1 5/8, run2 5/8 (plus two_hand_head_70_b SLOW at 41.8 fps), run3 4/8. one_hand_wrench passed 3/3.
- Regrip doesn't rescue a missed hand. 13 hands failed to hold his head, and every one ran all 12 tries without holding (10 left, 3 right).
  Only 5 hands held after more than one try: run1 quick_strong L after 2, run2 two_hand_head_70 R after 5, and 3 more R after 1.
  A grip that misses the first squeeze almost always keeps missing. The left hand (fake hand 0) accounts for most of the misses.
- **New wrong snap:** in run2 quick_strong, the neck of an awake foe at health 96 snapped, with consciousness down to 26 by the twist.
  That fails "neck_snaps = 0 - a quick 50 deg twist does not snap an awake, unhurt foe". His consciousness dropped while the hands regripped.
- run3 quick_strong: the rig's own check foe_yields = 0 failed (he was yielding before the twist).
- Weak-foe snaps where both hands held: quick_weak r1/r3 and quick_weak_b r2/r3, plus two_hand_head r2 (health 73, consciousness 30).


## run1

### quick_weak (pass, pass 5 fail 0, spawn 722 1001, fps 69.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   27.851] [t45108] Grab: left grip on Willie_BP_C_2147481923.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   27.851] [t45108] Grab: right grip on Willie_BP_C_2147481923.CharacterMesh0 bone Head (1.4 cm from the hand), a body: handed to the game's latch
[   27.854] [t45108] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   27.854] [t45108] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   28.380] [t45108] Joints: Willie_BP_C_2147481923's neck snaps (quick twist: both wrists 50 deg in 0.51 s, his neck 32 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 53)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   27.628] [t45108] Script: 20 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:08:59.119 UTC)
[   27.628] [t45108] Script: 20 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:08:59.119 UTC)
[   27.863] [t45108] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   27.863] [t45108] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   27.683] [t45108] Script: fake hand 0 to the foe's head: grab point 4.4 cm from where it should be, 2.8 cm from its collision, shift (92, 55, 1) cm, player at (690, 969), foe bone at (751, 978, 154)
[   27.683] [t45108] Script: fake hand 1 to the foe's head: grab point 1.1 cm from where it should be, 1.6 cm from its collision, shift (43, 43, 10) cm, player at (690, 969), foe bone at (769, 980, 155)
[   27.794] [t45108] Script: fake hand 0 to the foe's head: grab point 6.4 cm from where it should be, 1.3 cm from its collision, shift (92, 52, 4) cm, player at (687, 965), foe bone at (751, 976, 155)
[   27.794] [t45108] Script: fake hand 1 to the foe's head: grab point 1.0 cm from where it should be, 1.5 cm from its collision, shift (45, 44, 10) cm, player at (687, 965), foe bone at (769, 978, 155)
```
- EXPECT FAIL: none

### quick_strong (pass, pass 7 fail 0, spawn 433 708, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   48.861] [t45108] Grab: right grip on Willie_BP_C_2147480519.CharacterMesh0 bone Head (3.2 cm from the hand), a body: handed to the game's latch
[   49.582] [t45108] Grab: left grip on Willie_BP_C_2147480519.CharacterMesh0 bone Head (15.2 cm from the hand), a body: handed to the game's latch
[   48.863] [t45108] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   49.585] [t45108] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines:
```
[   48.860] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480504.Sphere still, (not scenery) Willie_BP_C_2147480519.Threat Detector still, (not scenery) AI_BP_C_2147480487.Sphere still, (not scenery) )
[   49.221] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480504.Sphere still, (not scenery) Willie_BP_C_2147480519.Threat Detector still, (not scenery) AI_BP_C_2147480487.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_1.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   48.651] [t45108] Script: 41 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:09:20.142 UTC)
[   48.651] [t45108] Script: 41 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:09:20.142 UTC)
[   48.873] [t45108] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[   49.109] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   49.470] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   49.596] [t45108] Script: fake hand 0 holds something: stops following the foe's head (after 2 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   48.693] [t45108] Script: fake hand 0 to the foe's head: grab point 9.8 cm from where it should be, 14.5 cm from its collision, shift (52, 68, 20) cm, player at (413, 676), foe bone at (436, 698, 119)
[   48.693] [t45108] Script: fake hand 1 to the foe's head: grab point 3.8 cm from where it should be, 4.2 cm from its collision, shift (-6, 61, -19) cm, player at (413, 676), foe bone at (449, 706, 115)
[   48.804] [t45108] Script: fake hand 0 to the foe's head: grab point 6.1 cm from where it should be, 10.4 cm from its collision, shift (43, 84, 7) cm, player at (413, 676), foe bone at (433, 700, 112)
[   48.804] [t45108] Script: fake hand 1 to the foe's head: grab point 1.7 cm from where it should be, 5.6 cm from its collision, shift (-6, 57, -24) cm, player at (413, 676), foe bone at (449, 705, 110)
```
- EXPECT FAIL: none

### two_hand_head_70 (pass, pass 5 fail 0, spawn 945 490, fps 70.3)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   68.866] [t45108] Grab: left grip on Willie_BP_C_2147479454.CharacterMesh0 bone Head (0.5 cm from the hand), a body: handed to the game's latch
[   68.867] [t45108] Grab: right grip on Willie_BP_C_2147479454.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   68.869] [t45108] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   68.869] [t45108] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   68.643] [t45108] Script: 61 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:09:40.133 UTC)
[   68.643] [t45108] Script: 61 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:09:40.134 UTC)
[   68.879] [t45108] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   68.879] [t45108] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   68.698] [t45108] Script: fake hand 0 to the foe's head: grab point 1.6 cm from where it should be, 0.3 cm from its collision, shift (-77, -74, 16) cm, player at (990, 520), foe bone at (902, 501, 156)
[   68.698] [t45108] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 0.5 cm from its collision, shift (-48, -47, 17) cm, player at (990, 520), foe bone at (889, 490, 156)
[   68.809] [t45108] Script: fake hand 0 to the foe's head: grab point 0.7 cm from where it should be, 0.7 cm from its collision, shift (-78, -73, 17) cm, player at (991, 521), foe bone at (902, 503, 156)
[   68.809] [t45108] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 0.8 cm from its collision, shift (-49, -46, 17) cm, player at (991, 521), foe bone at (889, 491, 156)
```
- EXPECT FAIL: none

### two_hand_head (FAIL, pass 4 fail 3, spawn 923 927, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[   91.873] [t45108] Grab: right grip on Willie_BP_C_2147478206.CharacterMesh0 bone Head (7.5 cm from the hand), a body: handed to the game's latch
[   91.876] [t45108] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines:
```
[   91.873] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478191.Sphere still, (not scenery) AI_BP_C_2147478174.Sphere still, (not scenery) Willie_BP_C_2147478206.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   92.234] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478191.Sphere still, (not scenery) AI_BP_C_2147478174.Sphere still, (not scenery) Willie_BP_C_2147478206.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   92.609] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478191.Sphere still, (not scenery) AI_BP_C_2147478174.Sphere still, (not scenery) Willie_BP_C_2147478206.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   92.970] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478191.Sphere still, (not scenery) AI_BP_C_2147478174.Sphere still, (not scenery) Willie_BP_C_2147478206.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   93.345] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478191.Sphere still, (not scenery) AI_BP_C_2147478174.Sphere still, (not scenery) Willie_BP_C_2147478206.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   93.706] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478191.Sphere still, (not scenery) AI_BP_C_2147478174.Sphere still, (not scenery) Willie_BP_C_2147478206.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   94.067] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478191.Sphere still, (not scenery) AI_BP_C_2147478174.Sphere still, (not scenery) Willie_BP_C_2147478206.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   94.442] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478191.Sphere still, (not scenery) AI_BP_C_2147478174.Sphere still, (not scenery) Willie_BP_C_2147478206.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   94.817] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478191.Sphere still, (not scenery) AI_BP_C_2147478174.Sphere still, (not scenery) Willie_BP_C_2147478206.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   95.192] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478191.Sphere still, (not scenery) AI_BP_C_2147478174.Sphere still, (not scenery) Willie_BP_C_2147478206.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   95.567] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478191.Sphere still, (not scenery) AI_BP_C_2147478174.Sphere still, (not scenery) Willie_BP_C_2147478206.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   95.928] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478191.Sphere still, (not scenery) AI_BP_C_2147478174.Sphere still, (not scenery) Willie_BP_C_2147478206.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[   96.303] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478191.Sphere still, (not scenery) AI_BP_C_2147478174.Sphere still, (not scenery) Willie_BP_C_2147478206.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   91.650] [t45108] Script: 84 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:10:03.140 UTC)
[   91.650] [t45108] Script: 84 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:10:03.141 UTC)
[   91.886] [t45108] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[   92.122] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   92.497] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   92.858] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   93.233] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   93.594] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   93.955] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   94.330] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   94.705] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   95.080] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   95.455] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   95.816] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   96.191] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   91.691] [t45108] Script: fake hand 0 to the foe's head: grab point 2.7 cm from where it should be, 2.4 cm from its collision, shift (93, 1, 2) cm, player at (923, 927), foe bone at (939, 911, 137)
[   91.691] [t45108] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 2.0 cm from its collision, shift (32, 19, 2) cm, player at (923, 927), foe bone at (950, 897, 137)
[   91.802] [t45108] Script: fake hand 0 to the foe's head: grab point 2.9 cm from where it should be, 6.9 cm from its collision, shift (92, -5, 13) cm, player at (923, 927), foe bone at (942, 911, 134)
[   91.803] [t45108] Script: fake hand 1 to the foe's head: grab point 1.9 cm from where it should be, 4.9 cm from its collision, shift (35, 19, -0) cm, player at (923, 927), foe bone at (954, 897, 133)
```
- EXPECT FAIL:
```
[   96.955] [t45108] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_weak_b (FAIL, pass 4 fail 3, spawn 433 708, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  121.889] [t45108] Grab: right grip on Willie_BP_C_2147477050.CharacterMesh0 bone Head (8.6 cm from the hand), a body: handed to the game's latch
[  121.892] [t45108] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines:
```
[  121.889] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477018.Sphere still, (not scenery) AI_BP_C_2147477035.Sphere still, (not scenery) Willie_BP_C_2147477050.Threat Detector still, (not scenery) )
[  122.250] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477018.Sphere still, (not scenery) AI_BP_C_2147477035.Sphere still, (not scenery) Willie_BP_C_2147477050.Threat Detector still, (not scenery) )
[  122.611] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477018.Sphere still, (not scenery) AI_BP_C_2147477035.Sphere still, (not scenery) Willie_BP_C_2147477050.Threat Detector still, (not scenery) )
[  122.986] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477018.Sphere still, (not scenery) AI_BP_C_2147477035.Sphere still, (not scenery) Willie_BP_C_2147477050.Threat Detector still, (not scenery) )
[  123.347] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477018.Sphere still, (not scenery) AI_BP_C_2147477035.Sphere still, (not scenery) Willie_BP_C_2147477050.Threat Detector still, (not scenery) )
[  123.723] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477018.Sphere still, (not scenery) AI_BP_C_2147477035.Sphere still, (not scenery) Willie_BP_C_2147477050.Threat Detector still, (not scenery) )
[  124.097] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477018.Sphere still, (not scenery) AI_BP_C_2147477035.Sphere still, (not scenery) Willie_BP_C_2147477050.Threat Detector still, (not scenery) )
[  124.458] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477018.Sphere still, (not scenery) AI_BP_C_2147477035.Sphere still, (not scenery) Willie_BP_C_2147477050.Threat Detector still, (not scenery) )
[  124.819] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477018.Sphere still, (not scenery) AI_BP_C_2147477035.Sphere still, (not scenery) Willie_BP_C_2147477050.Threat Detector still, (not scenery) )
[  125.194] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477018.Sphere still, (not scenery) AI_BP_C_2147477035.Sphere still, (not scenery) Willie_BP_C_2147477050.Threat Detector still, (not scenery) )
[  125.555] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477018.Sphere still, (not scenery) AI_BP_C_2147477035.Sphere still, (not scenery) Willie_BP_C_2147477050.Threat Detector still, (not scenery) )
[  125.917] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477018.Sphere still, (not scenery) AI_BP_C_2147477035.Sphere still, (not scenery) Willie_BP_C_2147477050.Threat Detector still, (not scenery) )
[  126.277] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477018.Sphere still, (not scenery) AI_BP_C_2147477035.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  121.666] [t45108] Script: 114 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:10:33.156 UTC)
[  121.666] [t45108] Script: 114 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:10:33.156 UTC)
[  121.902] [t45108] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[  122.138] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  122.499] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  122.874] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  123.235] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  123.610] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  123.985] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  124.346] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  124.707] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  125.082] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  125.443] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  125.805] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  126.166] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  121.707] [t45108] Script: fake hand 0 to the foe's head: grab point 20.7 cm from where it should be, 16.4 cm from its collision, shift (-3, 29, 7) cm, player at (489, 663), foe bone at (471, 675, 155)
[  121.708] [t45108] Script: fake hand 1 to the foe's head: grab point 2.5 cm from where it should be, 4.5 cm from its collision, shift (-48, 48, 23) cm, player at (489, 663), foe bone at (488, 680, 156)
[  121.819] [t45108] Script: fake hand 0 to the foe's head: grab point 19.2 cm from where it should be, 20.3 cm from its collision, shift (-3, 29, 7) cm, player at (492, 666), foe bone at (472, 675, 156)
[  121.819] [t45108] Script: fake hand 1 to the foe's head: grab point 2.1 cm from where it should be, 6.0 cm from its collision, shift (-44, 37, 22) cm, player at (492, 666), foe bone at (489, 681, 156)
```
- EXPECT FAIL:
```
[  126.972] [t45108] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_strong_b (FAIL, pass 6 fail 2, spawn 460 477, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  149.930] [t45108] Grab: right grip on Willie_BP_C_2147475940.CharacterMesh0 bone Head (5.9 cm from the hand), a body: handed to the game's latch
[  149.933] [t45108] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines:
```
[  149.929] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475925.Sphere still, (not scenery) AI_BP_C_2147475908.Sphere still, (not scenery) Willie_BP_C_2147475940.Threat Detector still, (not scenery) )
[  150.290] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475908.Sphere still, (not scenery) AI_BP_C_2147475925.Sphere still, (not scenery) Willie_BP_C_2147475940.Threat Detector still, (not scenery) )
[  150.652] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475908.Sphere still, (not scenery) AI_BP_C_2147475925.Sphere still, (not scenery) )
[  151.026] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475908.Sphere still, (not scenery) AI_BP_C_2147475925.Sphere still, (not scenery) )
[  151.388] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475925.Sphere still, (not scenery) )
[  151.763] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475925.Sphere still, (not scenery) )
[  152.137] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475925.Sphere still, (not scenery) )
[  152.499] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475925.Sphere still, (not scenery) )
[  152.874] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475925.Sphere still, (not scenery) )
[  153.249] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475925.Sphere still, (not scenery) )
[  153.624] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475925.Sphere still, (not scenery) )
[  153.985] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475925.Sphere still, (not scenery) )
[  154.360] [t45108] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475925.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  149.706] [t45108] Script: 142 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:11:01.197 UTC)
[  149.707] [t45108] Script: 142 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:11:01.197 UTC)
[  149.942] [t45108] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[  150.178] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  150.539] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  150.914] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  151.276] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  151.651] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  152.026] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  152.387] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  152.762] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  153.137] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  153.512] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  153.873] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  154.248] [t45108] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  149.762] [t45108] Script: fake hand 0 to the foe's head: grab point 41.1 cm from where it should be, 35.5 cm from its collision, shift (-15, 12, 3) cm, player at (536, 491), foe bone at (509, 488, 154)
[  149.762] [t45108] Script: fake hand 1 to the foe's head: grab point 1.1 cm from where it should be, 8.6 cm from its collision, shift (-72, 2, 22) cm, player at (536, 491), foe bone at (518, 503, 156)
[  149.873] [t45108] Script: fake hand 0 to the foe's head: grab point 63.8 cm from where it should be, 52.9 cm from its collision, shift (-15, 12, 3) cm, player at (544, 491), foe bone at (507, 489, 153)
[  149.873] [t45108] Script: fake hand 1 to the foe's head: grab point 3.2 cm from where it should be, 4.7 cm from its collision, shift (-80, 4, 23) cm, player at (544, 491), foe bone at (517, 504, 156)
```
- EXPECT FAIL:
```
[  155.040] [t45108] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### two_hand_head_70_b (pass, pass 5 fail 0, spawn 945 490, fps 71.8)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  174.928] [t45108] Grab: left grip on Willie_BP_C_2147474826.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  174.929] [t45108] Grab: right grip on Willie_BP_C_2147474826.CharacterMesh0 bone Head (2.7 cm from the hand), a body: handed to the game's latch
[  174.931] [t45108] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  174.931] [t45108] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  174.705] [t45108] Script: 167 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:11:26.195 UTC)
[  174.705] [t45108] Script: 167 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:11:26.196 UTC)
[  174.941] [t45108] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  174.941] [t45108] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  174.760] [t45108] Script: fake hand 0 to the foe's head: grab point 1.7 cm from where it should be, 0.9 cm from its collision, shift (-52, 15, 13) cm, player at (945, 490), foe bone at (940, 533, 156)
[  174.760] [t45108] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 0.0 cm from its collision, shift (-6, 2, 20) cm, player at (945, 490), foe bone at (923, 540, 156)
[  174.871] [t45108] Script: fake hand 0 to the foe's head: grab point 1.5 cm from where it should be, 0.0 cm from its collision, shift (-54, 15, 15) cm, player at (945, 490), foe bone at (939, 534, 156)
[  174.872] [t45108] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 0.0 cm from its collision, shift (-7, 3, 20) cm, player at (945, 490), foe bone at (922, 541, 156)
```
- EXPECT FAIL: none

### one_hand_wrench (pass, pass 4 fail 0, spawn 722 1001, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  196.428] [t45108] Grab: right grip on Willie_BP_C_2147473639.CharacterMesh0 bone neck_02 (0.0 cm from the hand), a body: handed to the game's latch
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

## run2

### quick_weak (FAIL, pass 3 fail 5, spawn 482 958, fps 71.3)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   27.705] [t34848] Grab: left grip on Willie_BP_C_2147481987.CharacterMesh0 bone clavicle_r (11.1 cm from the hand), a body: handed to the game's latch
[   27.706] [t34848] Grab: right grip on Willie_BP_C_2147481987.CharacterMesh0 bone neck_01 (10.3 cm from the hand), a body: handed to the game's latch
[   28.068] [t34848] Grab: right grip on Willie_BP_C_2147481987.CharacterMesh0 bone clavicle_l (10.1 cm from the hand), a body: handed to the game's latch
[   28.442] [t34848] Grab: right grip on Willie_BP_C_2147481987.CharacterMesh0 bone clavicle_l (17.9 cm from the hand), a body: handed to the game's latch
[   27.710] [t34848] Grab: left hand: the game latched bone spine_05 (the mod picked clavicle_r; neck only within the aimed-hand 10 cm)
[   28.070] [t34848] Grab: right hand: the game latched bone spine_05 (the mod picked clavicle_l; neck only within the aimed-hand 10 cm)
[   28.445] [t34848] Grab: right hand: the game latched bone spine_05 (the mod picked clavicle_l; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines:
```
[   28.067] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) Willie_BP_C_2147481987.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) )
[   28.441] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.Threat Detector still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) )
[   28.803] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) )
[   28.803] [t34848] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.Threat Detector still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) )
[   29.177] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) )
[   29.178] [t34848] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) )
[   29.539] [t34848] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) )
[   29.552] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) )
[   29.914] [t34848] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) )
[   29.928] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) )
[   30.275] [t34848] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) )
[   30.289] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) )
[   30.636] [t34848] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) )
[   30.650] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) )
[   30.997] [t34848] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) )
[   31.025] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) )
[   31.358] [t34848] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) )
[   31.386] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) )
[   31.733] [t34848] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) )
[   31.747] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) )
[   32.108] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) )
[   32.109] [t34848] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_21.Sphere still, (not scenery) AI_BP_C_2147481964.Sphere still, (not scenery) AI_BP_C_2147481954.Sphere still, (not scenery) Willie_BP_C_2147481987.CollisionCylinder still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   27.482] [t34848] Script: 20 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:12:27.680 UTC)
[   27.482] [t34848] Script: 20 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:12:27.681 UTC)
[   27.954] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (1)
[   27.954] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (1)
[   28.329] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   28.329] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (2)
[   28.690] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   28.691] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (3)
[   29.065] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   29.065] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   29.427] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   29.440] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   29.802] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   29.815] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   30.163] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   30.176] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   30.524] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   30.538] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   30.885] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   30.912] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   31.246] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   31.274] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   31.621] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   31.635] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   31.996] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
[   31.996] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   27.538] [t34848] Script: fake hand 0 to the foe's head: grab point 14.7 cm from where it should be, 2.5 cm from its collision, shift (16, 106, -7) cm, player at (456, 935), foe bone at (502, 979, 141)
[   27.538] [t34848] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 3.0 cm from its collision, shift (1, 56, 6) cm, player at (456, 935), foe bone at (512, 993, 142)
[   27.649] [t34848] Script: fake hand 0 to the foe's head: grab point 4.3 cm from where it should be, 4.5 cm from its collision, shift (32, 91, 11) cm, player at (455, 934), foe bone at (502, 978, 141)
[   27.649] [t34848] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 1.8 cm from its collision, shift (1, 57, 6) cm, player at (455, 934), foe bone at (511, 993, 142)
```
- EXPECT FAIL:
```
[   37.796] [t34848] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
[   37.796] [t34848] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_strong (FAIL, pass 6 fail 1, spawn 945 490, fps 71.2)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   60.724] [t34848] Grab: left grip on Willie_BP_C_2147480878.CharacterMesh0 bone Head (9.9 cm from the hand), a body: handed to the game's latch
[   60.725] [t34848] Grab: right grip on Willie_BP_C_2147480878.CharacterMesh0 bone Head (7.1 cm from the hand), a body: handed to the game's latch
[   60.728] [t34848] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   60.728] [t34848] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   61.407] [t34848] Joints: Willie_BP_C_2147480878's neck snaps (quick twist: both wrists 50 deg in 0.60 s, his neck 52 deg from straight; health 96, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 26)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   60.501] [t34848] Script: 53 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:13:00.699 UTC)
[   60.501] [t34848] Script: 53 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:13:00.699 UTC)
[   60.737] [t34848] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   60.737] [t34848] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   60.556] [t34848] Script: fake hand 0 to the foe's head: grab point 1.8 cm from where it should be, 0.2 cm from its collision, shift (58, -50, 11) cm, player at (936, 502), foe bone at (928, 448, 156)
[   60.556] [t34848] Script: fake hand 1 to the foe's head: grab point 1.4 cm from where it should be, 0.0 cm from its collision, shift (17, -20, 19) cm, player at (936, 502), foe bone at (937, 433, 156)
[   60.667] [t34848] Script: fake hand 0 to the foe's head: grab point 1.5 cm from where it should be, 4.1 cm from its collision, shift (61, -52, 11) cm, player at (934, 506), foe bone at (927, 448, 156)
[   60.667] [t34848] Script: fake hand 1 to the foe's head: grab point 2.0 cm from where it should be, 3.2 cm from its collision, shift (20, -22, 18) cm, player at (934, 506), foe bone at (937, 433, 156)
```
- EXPECT FAIL:
```
[   63.045] [t34848] EXPECT FAIL: neck_snaps = 0 (is 1) - a quick 50 deg twist does not snap an awake, unhurt foe
```

### two_hand_head_70 (FAIL, pass 4 fail 3, spawn 945 490, fps 71.5)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[   82.774] [t34848] Grab: right grip on Willie_BP_C_2147479737.CharacterMesh0 bone hand_l (16.9 cm from the hand), a body: handed to the game's latch
[   83.135] [t34848] Grab: right grip on Willie_BP_C_2147479737.CharacterMesh0 bone clavicle_r (17.0 cm from the hand), a body: handed to the game's latch
[   84.581] [t34848] Grab: right grip on Willie_BP_C_2147479737.CharacterMesh0 bone Head (3.1 cm from the hand), a body: handed to the game's latch
[   82.776] [t34848] Grab: right hand: the game latched bone hand_l (the mod picked hand_l; neck only within the aimed-hand 10 cm)
[   83.137] [t34848] Grab: right hand: the game latched bone clavicle_r (the mod picked clavicle_r; neck only within the aimed-hand 10 cm)
[   84.583] [t34848] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines:
```
[   82.773] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479722.Sphere still, (not scenery) Willie_BP_C_2147479737.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_25.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) AI_BP_C_2147479705.Sphere still, (not scenery) Willie_BP_C_2147479737.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   83.134] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_25.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) AI_BP_C_2147479705.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   83.496] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_25.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) AI_BP_C_2147479705.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   83.496] [t34848] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_25.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) AI_BP_C_2147479722.Sphere still, (not scenery) Willie_BP_C_2147479737.Threat Detector still, (not scenery) Willie_BP_C_2147479737.CollisionCylinder still, (not scenery) AI_BP_C_2147479705.Sphere still, (not scenery) )
[   83.856] [t34848] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_25.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) AI_BP_C_2147479722.Sphere still, (not scenery) Willie_BP_C_2147479737.Threat Detector still, (not scenery) Willie_BP_C_2147479737.CollisionCylinder still, (not scenery) AI_BP_C_2147479705.Sphere still, (not scenery) )
[   83.870] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_25.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) AI_BP_C_2147479705.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   84.218] [t34848] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_25.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) AI_BP_C_2147479722.Sphere still, (not scenery) Willie_BP_C_2147479737.Threat Detector still, (not scenery) Willie_BP_C_2147479737.CollisionCylinder still, (not scenery) AI_BP_C_2147479705.Sphere still, (not scenery) )
[   84.245] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_25.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) AI_BP_C_2147479705.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   84.608] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_25.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) AI_BP_C_2147479705.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   84.983] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_25.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) AI_BP_C_2147479722.Sphere still, (not scenery) AI_BP_C_2147479705.Sphere still, (not scenery) Willie_BP_C_2147479737.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   85.344] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479722.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_25.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) AI_BP_C_2147479705.Sphere still, (not scenery) Willie_BP_C_2147479737.CollisionCylinder still, (not scenery) Willie_BP_C_2147479737.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   85.706] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479722.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_25.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) AI_BP_C_2147479705.Sphere still, (not scenery) Willie_BP_C_2147479737.Threat Detector still, (not scenery) Willie_BP_C_2147479737.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   86.067] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_25.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) AI_BP_C_2147479722.Sphere still, (not scenery) AI_BP_C_2147479705.Sphere still, (not scenery) Willie_BP_C_2147479737.Threat Detector still, (not scenery) Willie_BP_C_2147479737.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   86.428] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_25.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) AI_BP_C_2147479722.Sphere still, (not scenery) AI_BP_C_2147479705.Sphere still, (not scenery) Willie_BP_C_2147479737.Threat Detector still, (not scenery) Willie_BP_C_2147479737.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   86.789] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479722.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_25.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) AI_BP_C_2147479705.Sphere still, (not scenery) Willie_BP_C_2147479737.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   87.150] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479722.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_25.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) AI_BP_C_2147479705.Sphere still, (not scenery) Willie_BP_C_2147479737.Threat Detector still, (not scenery) Willie_BP_C_2147479737.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   82.550] [t34848] Script: 75 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:13:22.748 UTC)
[   82.550] [t34848] Script: 75 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:13:22.749 UTC)
[   83.022] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   83.022] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (1)
[   83.383] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   83.383] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (2)
[   83.744] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   83.758] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   84.106] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   84.133] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   84.469] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   84.496] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   84.594] [t34848] Script: fake hand 1 holds something: stops following the foe's head (after 5 regrip(s))
[   84.871] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   85.233] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   85.593] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   85.955] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   86.316] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   86.677] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   87.038] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   82.606] [t34848] Script: fake hand 0 to the foe's head: grab point 1.1 cm from where it should be, 0.0 cm from its collision, shift (61, -58, 43) cm, player at (924, 482), foe bone at (928, 446, 157)
[   82.606] [t34848] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 0.0 cm from its collision, shift (30, -3, 22) cm, player at (924, 482), foe bone at (938, 432, 156)
[   82.717] [t34848] Script: fake hand 0 to the foe's head: grab point 10.2 cm from where it should be, 3.8 cm from its collision, shift (59, -56, 45) cm, player at (924, 482), foe bone at (926, 449, 147)
[   82.717] [t34848] Script: fake hand 1 to the foe's head: grab point 10.1 cm from where it should be, 3.6 cm from its collision, shift (28, -2, 21) cm, player at (924, 482), foe bone at (936, 434, 147)
```
- EXPECT FAIL:
```
[   89.594] [t34848] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### two_hand_head (pass, pass 5 fail 0, spawn 1010 708, fps 71.6)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  115.765] [t34848] Grab: left grip on Willie_BP_C_2147478595.CharacterMesh0 bone Head (17.6 cm from the hand), a body: handed to the game's latch
[  115.765] [t34848] Grab: right grip on Willie_BP_C_2147478595.CharacterMesh0 bone Head (6.5 cm from the hand), a body: handed to the game's latch
[  115.768] [t34848] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  115.768] [t34848] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  117.113] [t34848] Joints: Willie_BP_C_2147478595's neck snaps (quick twist: both wrists 50 deg in 0.60 s, his neck 47 deg from straight; health 73, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 30)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  115.556] [t34848] Script: 108 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:13:55.754 UTC)
[  115.556] [t34848] Script: 108 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:13:55.754 UTC)
[  115.778] [t34848] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  115.778] [t34848] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  115.597] [t34848] Script: fake hand 0 to the foe's head: grab point 2.6 cm from where it should be, 4.2 cm from its collision, shift (-6, -57, 23) cm, player at (1010, 708), foe bone at (969, 690, 156)
[  115.597] [t34848] Script: fake hand 1 to the foe's head: grab point 0.0 cm from where it should be, 2.3 cm from its collision, shift (-1, -9, 20) cm, player at (1010, 708), foe bone at (967, 673, 156)
[  115.708] [t34848] Script: fake hand 0 to the foe's head: grab point 2.6 cm from where it should be, 0.6 cm from its collision, shift (-5, -56, 20) cm, player at (1010, 708), foe bone at (969, 690, 156)
[  115.708] [t34848] Script: fake hand 1 to the foe's head: grab point 0.0 cm from where it should be, 1.4 cm from its collision, shift (-1, -9, 20) cm, player at (1010, 708), foe bone at (967, 673, 156)
```
- EXPECT FAIL: none

### quick_weak_b (pass, pass 5 fail 0, spawn 1010 708, fps 71.8)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  137.776] [t34848] Grab: left grip on Willie_BP_C_2147477396.CharacterMesh0 bone Head (2.7 cm from the hand), a body: handed to the game's latch
[  137.776] [t34848] Grab: right grip on Willie_BP_C_2147477396.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  137.779] [t34848] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  137.779] [t34848] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  138.291] [t34848] Joints: Willie_BP_C_2147477396's neck snaps (quick twist: both wrists 50 deg in 0.50 s, his neck 14 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 74)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  137.553] [t34848] Script: 130 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:14:17.751 UTC)
[  137.553] [t34848] Script: 130 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:14:17.751 UTC)
[  137.789] [t34848] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  137.789] [t34848] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  137.594] [t34848] Script: fake hand 0 to the foe's head: grab point 4.0 cm from where it should be, 5.5 cm from its collision, shift (83, -31, 10) cm, player at (1010, 708), foe bone at (1044, 644, 151)
[  137.594] [t34848] Script: fake hand 1 to the foe's head: grab point 1.3 cm from where it should be, 0.0 cm from its collision, shift (37, -16, 12) cm, player at (1010, 708), foe bone at (1060, 639, 149)
[  137.705] [t34848] Script: fake hand 0 to the foe's head: grab point 4.3 cm from where it should be, 0.2 cm from its collision, shift (88, -26, 9) cm, player at (1010, 708), foe bone at (1046, 643, 148)
[  137.705] [t34848] Script: fake hand 1 to the foe's head: grab point 1.7 cm from where it should be, 0.8 cm from its collision, shift (37, -16, 11) cm, player at (1010, 708), foe bone at (1063, 637, 147)
```
- EXPECT FAIL: none

### quick_strong_b (pass, pass 7 fail 0, spawn 482 958, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  158.780] [t34848] Grab: left grip on Willie_BP_C_2147476037.CharacterMesh0 bone Head (1.8 cm from the hand), a body: handed to the game's latch
[  158.781] [t34848] Grab: right grip on Willie_BP_C_2147476037.CharacterMesh0 bone Head (5.1 cm from the hand), a body: handed to the game's latch
[  158.783] [t34848] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  158.783] [t34848] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  158.571] [t34848] Script: 151 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:14:38.769 UTC)
[  158.571] [t34848] Script: 151 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:14:38.769 UTC)
[  158.793] [t34848] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  158.793] [t34848] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  158.613] [t34848] Script: fake hand 0 to the foe's head: grab point 2.1 cm from where it should be, 0.3 cm from its collision, shift (-45, 48, 13) cm, player at (482, 958), foe bone at (499, 1000, 156)
[  158.613] [t34848] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 0.4 cm from its collision, shift (-6, 10, 20) cm, player at (482, 958), foe bone at (490, 1015, 156)
[  158.724] [t34848] Script: fake hand 0 to the foe's head: grab point 2.3 cm from where it should be, 0.0 cm from its collision, shift (-42, 50, 14) cm, player at (482, 958), foe bone at (499, 1000, 156)
[  158.724] [t34848] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 2.0 cm from its collision, shift (-6, 10, 20) cm, player at (482, 958), foe bone at (490, 1015, 156)
```
- EXPECT FAIL: none

### two_hand_head_70_b (SLOW, pass 4 fail 3, spawn 945 490, fps 41.8)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  178.148] [t34848] Grab: right grip on Willie_BP_C_2147474952.CharacterMesh0 bone Head (1.3 cm from the hand), a body: handed to the game's latch
[  178.151] [t34848] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines:
```
[  177.787] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474937.Sphere still, (not scenery) Willie_BP_C_2147474952.CollisionCylinder still, (not scenery) Willie_BP_C_2147474952.Threat Detector still, (not scenery) AI_BP_C_2147474920.Sphere still, (not scenery) )
[  177.788] [t34848] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474937.Sphere still, (not scenery) Willie_BP_C_2147474952.CollisionCylinder still, (not scenery) Willie_BP_C_2147474952.Threat Detector still, (not scenery) AI_BP_C_2147474920.Sphere still, (not scenery) )
[  178.148] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474937.Sphere still, (not scenery) Willie_BP_C_2147474952.CollisionCylinder still, (not scenery) Willie_BP_C_2147474952.Threat Detector still, (not scenery) AI_BP_C_2147474920.Sphere still, (not scenery) )
[  178.509] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474937.Sphere still, (not scenery) Willie_BP_C_2147474952.Threat Detector still, (not scenery) Willie_BP_C_2147474952.CollisionCylinder still, (not scenery) AI_BP_C_2147474920.Sphere still, (not scenery) )
[  178.870] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474937.Sphere still, (not scenery) Willie_BP_C_2147474952.Threat Detector still, (not scenery) Willie_BP_C_2147474952.CollisionCylinder still, (not scenery) AI_BP_C_2147474920.Sphere still, (not scenery) )
[  179.245] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474937.Sphere still, (not scenery) Willie_BP_C_2147474952.CollisionCylinder still, (not scenery) AI_BP_C_2147474920.Sphere still, (not scenery) )
[  179.606] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474937.Sphere still, (not scenery) AI_BP_C_2147474920.Sphere still, (not scenery) Willie_BP_C_2147474952.CollisionCylinder still, (not scenery) )
[  179.967] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474937.Sphere still, (not scenery) Willie_BP_C_2147474952.CollisionCylinder still, (not scenery) AI_BP_C_2147474920.Sphere still, (not scenery) )
[  180.328] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474937.Sphere still, (not scenery) AI_BP_C_2147474920.Sphere still, (not scenery) Willie_BP_C_2147474952.CollisionCylinder still, (not scenery) )
[  180.690] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474937.Sphere still, (not scenery) AI_BP_C_2147474920.Sphere still, (not scenery) Willie_BP_C_2147474952.CollisionCylinder still, (not scenery) )
[  181.064] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474937.Sphere still, (not scenery) AI_BP_C_2147474920.Sphere still, (not scenery) Willie_BP_C_2147474952.CollisionCylinder still, (not scenery) )
[  181.425] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474937.Sphere still, (not scenery) AI_BP_C_2147474920.Sphere still, (not scenery) Willie_BP_C_2147474952.CollisionCylinder still, (not scenery) )
[  181.800] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474937.Sphere still, (not scenery) AI_BP_C_2147474920.Sphere still, (not scenery) Willie_BP_C_2147474952.CollisionCylinder still, (not scenery) )
[  182.161] [t34848] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474937.Sphere still, (not scenery) AI_BP_C_2147474920.Sphere still, (not scenery) Willie_BP_C_2147474952.CollisionCylinder still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  177.564] [t34848] Script: 170 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:14:57.762 UTC)
[  177.564] [t34848] Script: 170 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:14:57.762 UTC)
[  178.036] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  178.036] [t34848] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  178.161] [t34848] Script: fake hand 1 holds something: stops following the foe's head (after 1 regrip(s))
[  178.397] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  178.758] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  179.133] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  179.494] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  179.855] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  180.216] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  180.577] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  180.952] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  181.313] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  181.688] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  182.050] [t34848] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  177.619] [t34848] Script: fake hand 0 to the foe's head: grab point 4.5 cm from where it should be, 4.0 cm from its collision, shift (21, -5, 19) cm, player at (908, 487), foe bone at (907, 529, 155)
[  177.619] [t34848] Script: fake hand 1 to the foe's head: grab point 2.3 cm from where it should be, 4.4 cm from its collision, shift (43, 34, 22) cm, player at (908, 487), foe bone at (899, 514, 155)
[  177.730] [t34848] Script: fake hand 0 to the foe's head: grab point 19.4 cm from where it should be, 14.6 cm from its collision, shift (28, -3, 20) cm, player at (902, 486), foe bone at (903, 525, 137)
[  177.730] [t34848] Script: fake hand 1 to the foe's head: grab point 18.5 cm from where it should be, 9.0 cm from its collision, shift (49, 35, 22) cm, player at (902, 486), foe bone at (894, 510, 137)
```
- EXPECT FAIL:
```
[  183.161] [t34848] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### one_hand_wrench (pass, pass 4 fail 0, spawn 482 958, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  207.601] [t34848] Grab: right grip on Willie_BP_C_2147473798.CharacterMesh0 bone neck_02 (1.8 cm from the hand), a body: handed to the game's latch
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

## run3

### quick_weak (pass, pass 5 fail 0, spawn 945 490, fps 71.8)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   27.186] [t31196] Grab: left grip on Willie_BP_C_2147481928.CharacterMesh0 bone Head (5.1 cm from the hand), a body: handed to the game's latch
[   27.186] [t31196] Grab: right grip on Willie_BP_C_2147481928.CharacterMesh0 bone Head (4.0 cm from the hand), a body: handed to the game's latch
[   27.189] [t31196] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   27.189] [t31196] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   27.714] [t31196] Joints: Willie_BP_C_2147481928's neck snaps (quick twist: both wrists 50 deg in 0.51 s, his neck -4 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 88)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   26.962] [t31196] Script: 19 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:16:06.636 UTC)
[   26.962] [t31196] Script: 19 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:16:06.636 UTC)
[   27.198] [t31196] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   27.198] [t31196] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   27.017] [t31196] Script: fake hand 0 to the foe's head: grab point 5.3 cm from where it should be, 1.3 cm from its collision, shift (-31, -41, 19) cm, player at (945, 490), foe bone at (900, 498, 156)
[   27.018] [t31196] Script: fake hand 1 to the foe's head: grab point 0.6 cm from where it should be, 0.0 cm from its collision, shift (-6, 1, 19) cm, player at (945, 490), foe bone at (891, 483, 156)
[   27.128] [t31196] Script: fake hand 0 to the foe's head: grab point 9.1 cm from where it should be, 4.3 cm from its collision, shift (-28, -50, 18) cm, player at (945, 490), foe bone at (907, 489, 146)
[   27.129] [t31196] Script: fake hand 1 to the foe's head: grab point 10.9 cm from where it should be, 9.0 cm from its collision, shift (-6, -7, 18) cm, player at (945, 490), foe bone at (898, 474, 146)
```
- EXPECT FAIL: none

### quick_strong (FAIL, pass 4 fail 5, spawn 722 442, fps 72)
- grabbed both: no (none)
- hand latches (Grab ... bone): none
- "nothing to grab" lines:
```
[   48.167] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) Willie_BP_C_2147480733.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_3.Sphere still, (not scenery) )
[   48.167] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) Willie_BP_C_2147480733.Threat Detector still, (not scenery) Willie_BP_C_2147480733.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) )
[   48.541] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_3.Sphere still, (not scenery) )
[   48.542] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) )
[   48.916] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_3.Sphere still, (not scenery) )
[   48.917] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) )
[   49.278] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) )
[   49.291] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_3.Sphere still, (not scenery) )
[   49.652] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) )
[   49.666] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_3.Sphere still, (not scenery) )
[   50.014] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) )
[   50.041] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_3.Sphere still, (not scenery) )
[   50.389] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) )
[   50.403] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_3.Sphere still, (not scenery) )
[   50.750] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) )
[   50.777] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.Threat Detector still, (not scenery) Willie_BP_C_2147480733.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_3.Sphere still, (not scenery) )
[   51.111] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) )
[   51.139] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.Threat Detector still, (not scenery) Willie_BP_C_2147480733.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_3.Sphere still, (not scenery) )
[   51.486] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) )
[   51.500] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.Threat Detector still, (not scenery) Willie_BP_C_2147480733.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_3.Sphere still, (not scenery) )
[   51.847] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) )
[   51.875] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.Threat Detector still, (not scenery) Willie_BP_C_2147480733.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_3.Sphere still, (not scenery) )
[   52.222] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) )
[   52.236] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.Threat Detector still, (not scenery) Willie_BP_C_2147480733.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_3.Sphere still, (not scenery) )
[   52.597] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) Willie_BP_C_2147480733.Threat Detector still, (not scenery) Willie_BP_C_2147480733.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_3.Sphere still, (not scenery) )
[   52.597] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480718.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480701.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   47.943] [t31196] Script: 40 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:16:27.617 UTC)
[   47.943] [t31196] Script: 40 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:16:27.617 UTC)
[   48.429] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   48.430] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   48.804] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   48.805] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   49.166] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   49.179] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   49.541] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   49.554] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   49.902] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   49.929] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   50.277] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   50.291] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   50.638] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   50.665] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   50.999] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   51.027] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   51.374] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   51.388] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   51.735] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   51.763] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   52.110] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   52.124] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   52.485] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
[   52.485] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   47.998] [t31196] Script: fake hand 0 to the foe's head: grab point 17.1 cm from where it should be, 18.3 cm from its collision, shift (-91, 7, 7) cm, player at (747, 446), foe bone at (723, 444, 133)
[   47.998] [t31196] Script: fake hand 1 to the foe's head: grab point 2.4 cm from where it should be, 11.2 cm from its collision, shift (-64, -25, 2) cm, player at (747, 446), foe bone at (717, 461, 134)
[   48.110] [t31196] Script: fake hand 0 to the foe's head: grab point 15.8 cm from where it should be, 8.0 cm from its collision, shift (-87, -4, -32) cm, player at (746, 451), foe bone at (720, 450, 121)
[   48.110] [t31196] Script: fake hand 1 to the foe's head: grab point 2.6 cm from where it should be, 10.2 cm from its collision, shift (-65, -30, -3) cm, player at (746, 451), foe bone at (715, 461, 130)
```
- EXPECT FAIL:
```
[   58.263] [t31196] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
[   58.263] [t31196] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
[   58.416] [t31196] EXPECT FAIL: foe_yields = 0 (is 1) - (rig) he is awake and not yielding before the twist
```

### two_hand_head_70 (pass, pass 5 fail 0, spawn 722 1001, fps 71.3)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   77.192] [t31196] Grab: left grip on Willie_BP_C_2147479545.CharacterMesh0 bone Head (7.7 cm from the hand), a body: handed to the game's latch
[   77.193] [t31196] Grab: right grip on Willie_BP_C_2147479545.CharacterMesh0 bone Head (6.0 cm from the hand), a body: handed to the game's latch
[   77.196] [t31196] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   77.196] [t31196] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   76.983] [t31196] Script: 69 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:16:56.657 UTC)
[   76.983] [t31196] Script: 69 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:16:56.657 UTC)
[   77.205] [t31196] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   77.205] [t31196] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   77.024] [t31196] Script: fake hand 0 to the foe's head: grab point 2.5 cm from where it should be, 5.0 cm from its collision, shift (-27, 54, 20) cm, player at (749, 947), foe bone at (701, 966, 154)
[   77.025] [t31196] Script: fake hand 1 to the foe's head: grab point 2.7 cm from where it should be, 3.3 cm from its collision, shift (-67, 55, 17) cm, player at (749, 947), foe bone at (719, 969, 154)
[   77.135] [t31196] Script: fake hand 0 to the foe's head: grab point 4.4 cm from where it should be, 9.0 cm from its collision, shift (-34, 58, 16) cm, player at (752, 943), foe bone at (700, 966, 150)
[   77.136] [t31196] Script: fake hand 1 to the foe's head: grab point 2.1 cm from where it should be, 4.7 cm from its collision, shift (-69, 55, 15) cm, player at (752, 943), foe bone at (718, 969, 150)
```
- EXPECT FAIL: none

### two_hand_head (FAIL, pass 4 fail 3, spawn 460 477, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  100.183] [t31196] Grab: right grip on Willie_BP_C_2147478172.CharacterMesh0 bone neck_02 (16.1 cm from the hand), a body: handed to the game's latch
[  100.557] [t31196] Grab: right grip on Willie_BP_C_2147478172.CharacterMesh0 bone Head (2.6 cm from the hand), a body: handed to the game's latch
[  100.560] [t31196] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines:
```
[  100.182] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478157.Sphere still, (not scenery) AI_BP_C_2147478140.Sphere still, (not scenery) Willie_BP_C_2147478172.Threat Detector still, (not scenery) Willie_BP_C_2147478172.CollisionCylinder still, (not scenery) )
[  100.543] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478140.Sphere still, (not scenery) AI_BP_C_2147478157.Sphere still, (not scenery) )
[  100.918] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478140.Sphere still, (not scenery) AI_BP_C_2147478157.Sphere still, (not scenery) )
[  101.293] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478157.Sphere still, (not scenery) AI_BP_C_2147478140.Sphere still, (not scenery) )
[  101.654] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478157.Sphere still, (not scenery) AI_BP_C_2147478140.Sphere still, (not scenery) )
[  102.015] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478157.Sphere still, (not scenery) AI_BP_C_2147478140.Sphere still, (not scenery) )
[  102.390] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478157.Sphere still, (not scenery) AI_BP_C_2147478140.Sphere still, (not scenery) )
[  102.765] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478157.Sphere still, (not scenery) AI_BP_C_2147478140.Sphere still, (not scenery) )
[  103.126] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478157.Sphere still, (not scenery) AI_BP_C_2147478140.Sphere still, (not scenery) )
[  103.487] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478157.Sphere still, (not scenery) AI_BP_C_2147478140.Sphere still, (not scenery) )
[  103.848] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478157.Sphere still, (not scenery) AI_BP_C_2147478140.Sphere still, (not scenery) )
[  104.223] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478157.Sphere still, (not scenery) AI_BP_C_2147478140.Sphere still, (not scenery) )
[  104.598] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478157.Sphere still, (not scenery) AI_BP_C_2147478140.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   99.959] [t31196] Script: 92 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:17:19.633 UTC)
[   99.959] [t31196] Script: 92 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:17:19.633 UTC)
[  100.431] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  100.445] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (1)
[  100.570] [t31196] Script: fake hand 1 holds something: stops following the foe's head (after 1 regrip(s))
[  100.806] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  101.181] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  101.542] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  101.903] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  102.278] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  102.653] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  103.014] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  103.375] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  103.736] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  104.111] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  104.486] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  100.014] [t31196] Script: fake hand 0 to the foe's head: grab point 34.6 cm from where it should be, 37.8 cm from its collision, shift (-2, 48, 38) cm, player at (482, 490), foe bone at (505, 486, 159)
[  100.014] [t31196] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 8.3 cm from its collision, shift (-18, -3, 22) cm, player at (482, 490), foe bone at (515, 500, 156)
[  100.125] [t31196] Script: fake hand 0 to the foe's head: grab point 42.0 cm from where it should be, 42.2 cm from its collision, shift (-2, 48, 38) cm, player at (482, 487), foe bone at (506, 484, 156)
[  100.126] [t31196] Script: fake hand 1 to the foe's head: grab point 1.0 cm from where it should be, 6.9 cm from its collision, shift (-17, -3, 21) cm, player at (482, 487), foe bone at (514, 500, 156)
```
- EXPECT FAIL:
```
[  105.570] [t31196] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_weak_b (pass, pass 5 fail 0, spawn 945 490, fps 71.8)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  131.197] [t31196] Grab: left grip on Willie_BP_C_2147477111.CharacterMesh0 bone Head (3.4 cm from the hand), a body: handed to the game's latch
[  131.198] [t31196] Grab: right grip on Willie_BP_C_2147477111.CharacterMesh0 bone Head (16.8 cm from the hand), a body: handed to the game's latch
[  131.201] [t31196] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  131.201] [t31196] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  131.727] [t31196] Joints: Willie_BP_C_2147477111's neck snaps (quick twist: both wrists 50 deg in 0.51 s, his neck 13 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 69)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  130.975] [t31196] Script: 123 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:17:50.649 UTC)
[  130.975] [t31196] Script: 123 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:17:50.649 UTC)
[  131.211] [t31196] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  131.211] [t31196] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  131.030] [t31196] Script: fake hand 0 to the foe's head: grab point 6.4 cm from where it should be, 3.5 cm from its collision, shift (-108, -156, 36) cm, player at (981, 556), foe bone at (896, 502, 157)
[  131.030] [t31196] Script: fake hand 1 to the foe's head: grab point 1.7 cm from where it should be, 0.6 cm from its collision, shift (-51, -91, 25) cm, player at (981, 556), foe bone at (886, 487, 157)
[  131.141] [t31196] Script: fake hand 0 to the foe's head: grab point 9.4 cm from where it should be, 4.5 cm from its collision, shift (-125, -167, 38) cm, player at (984, 560), foe bone at (896, 505, 157)
[  131.141] [t31196] Script: fake hand 1 to the foe's head: grab point 2.7 cm from where it should be, 0.8 cm from its collision, shift (-54, -90, 24) cm, player at (984, 560), foe bone at (886, 490, 157)
```
- EXPECT FAIL: none

### quick_strong_b (FAIL, pass 5 fail 4, spawn 460 477, fps 72)
- grabbed both: no (none)
- hand latches (Grab ... bone): none
- "nothing to grab" lines:
```
[  152.183] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475665.Sphere still, (not scenery) Willie_BP_C_2147475680.CollisionCylinder still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  152.183] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475665.Sphere still, (not scenery) Willie_BP_C_2147475680.CollisionCylinder still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  152.544] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475665.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  152.558] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475665.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  152.918] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  152.932] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  153.280] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  153.307] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  153.655] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  153.669] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  154.030] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  154.043] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  154.405] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  154.405] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  154.780] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  154.780] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  155.141] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  155.142] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  155.503] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  155.516] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  155.878] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  155.891] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  156.252] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  156.266] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  156.627] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
[  156.628] [t31196] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) AI_BP_C_2147475648.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  151.960] [t31196] Script: 144 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:18:11.634 UTC)
[  151.960] [t31196] Script: 144 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:18:11.634 UTC)
[  152.432] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  152.446] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  152.807] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  152.821] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  153.168] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  153.196] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  153.543] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  153.557] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  153.918] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  153.932] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  154.293] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  154.293] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  154.668] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  154.668] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  155.029] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  155.029] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  155.390] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  155.404] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  155.765] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  155.779] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  156.140] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  156.154] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  156.515] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
[  156.515] [t31196] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  152.015] [t31196] Script: fake hand 0 to the foe's head: grab point 0.6 cm from where it should be, 4.0 cm from its collision, shift (-5, -7, 19) cm, player at (459, 477), foe bone at (501, 485, 156)
[  152.015] [t31196] Script: fake hand 1 to the foe's head: grab point 0.8 cm from where it should be, 5.8 cm from its collision, shift (32, -34, 21) cm, player at (459, 477), foe bone at (485, 495, 156)
[  152.126] [t31196] Script: fake hand 0 to the foe's head: grab point 0.5 cm from where it should be, 6.2 cm from its collision, shift (-3, -7, 20) cm, player at (457, 478), foe bone at (500, 485, 156)
[  152.126] [t31196] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 8.3 cm from its collision, shift (35, -34, 20) cm, player at (457, 478), foe bone at (485, 495, 156)
```
- EXPECT FAIL:
```
[  162.279] [t31196] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
[  162.279] [t31196] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### two_hand_head_70_b (FAIL, pass 4 fail 3, spawn 433 708, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  182.201] [t31196] Grab: right grip on Willie_BP_C_2147474587.CharacterMesh0 bone Head (0.5 cm from the hand), a body: handed to the game's latch
[  182.203] [t31196] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "nothing to grab" lines:
```
[  182.200] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474555.Sphere still, (not scenery) Willie_BP_C_2147474587.Threat Detector still, (not scenery) AI_BP_C_2147474572.Sphere still, (not scenery) Willie_BP_C_2147474587.CollisionCylinder still, (not scenery) )
[  182.561] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474555.Sphere still, (not scenery) AI_BP_C_2147474572.Sphere still, (not scenery) Willie_BP_C_2147474587.CollisionCylinder still, (not scenery) )
[  182.936] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474555.Sphere still, (not scenery) AI_BP_C_2147474572.Sphere still, (not scenery) )
[  183.311] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474555.Sphere still, (not scenery) AI_BP_C_2147474572.Sphere still, (not scenery) )
[  183.672] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474555.Sphere still, (not scenery) AI_BP_C_2147474572.Sphere still, (not scenery) Willie_BP_C_2147474587.CollisionCylinder still, (not scenery) )
[  184.033] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474555.Sphere still, (not scenery) AI_BP_C_2147474572.Sphere still, (not scenery) Willie_BP_C_2147474587.CollisionCylinder still, (not scenery) )
[  184.409] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474555.Sphere still, (not scenery) AI_BP_C_2147474572.Sphere still, (not scenery) Willie_BP_C_2147474587.CollisionCylinder still, (not scenery) )
[  184.783] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474555.Sphere still, (not scenery) AI_BP_C_2147474572.Sphere still, (not scenery) Willie_BP_C_2147474587.CollisionCylinder still, (not scenery) )
[  185.144] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474555.Sphere still, (not scenery) AI_BP_C_2147474572.Sphere still, (not scenery) Willie_BP_C_2147474587.CollisionCylinder still, (not scenery) )
[  185.519] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474555.Sphere still, (not scenery) AI_BP_C_2147474572.Sphere still, (not scenery) Willie_BP_C_2147474587.CollisionCylinder still, (not scenery) )
[  185.894] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474555.Sphere still, (not scenery) AI_BP_C_2147474572.Sphere still, (not scenery) Willie_BP_C_2147474587.CollisionCylinder still, (not scenery) )
[  186.255] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474555.Sphere still, (not scenery) AI_BP_C_2147474572.Sphere still, (not scenery) Willie_BP_C_2147474587.CollisionCylinder still, (not scenery) )
[  186.631] [t31196] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147474555.Sphere still, (not scenery) AI_BP_C_2147474572.Sphere still, (not scenery) Willie_BP_C_2147474587.CollisionCylinder still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  181.977] [t31196] Script: 174 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:18:41.651 UTC)
[  181.977] [t31196] Script: 174 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:18:41.651 UTC)
[  182.213] [t31196] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[  182.449] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  182.824] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  183.199] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  183.560] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  183.921] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  184.296] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  184.671] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  185.032] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  185.407] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  185.782] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  186.143] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  186.518] [t31196] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  182.032] [t31196] Script: fake hand 0 to the foe's head: grab point 17.5 cm from where it should be, 17.3 cm from its collision, shift (-48, 104, 4) cm, player at (433, 651), foe bone at (422, 734, 138)
[  182.032] [t31196] Script: fake hand 1 to the foe's head: grab point 15.3 cm from where it should be, 12.5 cm from its collision, shift (-61, 60, 1) cm, player at (433, 651), foe bone at (418, 751, 138)
[  182.144] [t31196] Script: fake hand 0 to the foe's head: grab point 11.3 cm from where it should be, 3.2 cm from its collision, shift (-49, 105, 12) cm, player at (433, 650), foe bone at (427, 734, 144)
[  182.144] [t31196] Script: fake hand 1 to the foe's head: grab point 31.5 cm from where it should be, 13.3 cm from its collision, shift (-68, 52, 9) cm, player at (433, 650), foe bone at (423, 751, 144)
```
- EXPECT FAIL:
```
[  187.310] [t31196] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### one_hand_wrench (pass, pass 4 fail 0, spawn 1010 708, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  211.694] [t31196] Grab: right grip on Willie_BP_C_2147473454.CharacterMesh0 bone neck_02 (0.0 cm from the hand), a body: handed to the game's latch
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none
