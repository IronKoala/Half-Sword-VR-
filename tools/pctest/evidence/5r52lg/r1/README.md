# 5r52lg r1 summary (PC session, 2026-12-13 ~06:50Z)

- Built branch tip c79d6016 (contains 15f7c5e6): main.dll SHA1 59A3D8325D9EAD1F62740699A6974158ECE349BA. Test copy C:\HSTest\5r52lg (new, -Away).
- run1: quick_weak pass, quick_strong FAIL (grab_head_r), two_hand_head_70 FAIL (left missed), quick_weak_gb pass, quick_strong_gb pass,
  two_hand_head_70_gb pass, quick_weak_gb2 FAIL (right missed), quick_strong_gb2 FAIL (left missed).
- run2: quick_weak pass, quick_strong pass, two_hand_head_70 FAIL (grab_head_l), quick_weak_gb pass, quick_strong_gb pass,
  two_hand_head_70_gb FAIL (left missed), quick_weak_gb2 pass, quick_strong_gb2 FAIL (neck_snaps = 1 on a foe at Asleep 1, consciousness 0).
- **No "Grab: (test" line appears in any case, in either run.** Both new test lines (hsvr.grab_bone's take and the missed-grab
  Head-collision line) are gated on `!cfg.dev_script.empty()`, but run-suite.ps1 sets `dev_script = ""` and feeds the steps through
  HalfSwordVR_commands.txt, so the gate is always false under the suite: hsvr.grab_bone is logged as set ("Script: hsvr.grab_bone 0 head")
  but never applied; the _gb squeezes went through the normal overlap search and missed the same way as the plain cases.
  The gate needs another test-run flag (e.g. cfg.test_room or cfg.dev_fake_headset) for the _gb cases to test anything.
- When both hands do latch on the head, the quick twist reaches the twist and the weak cases snap (both wrists 50 deg in ~0.57 s).


## run1

### quick_weak (pass, pass 5 fail 0, spawn 945 490, fps 70.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   42.549] [t34752] Grab: left grip on Willie_BP_C_2147481867.CharacterMesh0 bone Head (2.4 cm from the hand), a body: handed to the game's latch
[   42.550] [t34752] Grab: right grip on Willie_BP_C_2147481867.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   42.552] [t34752] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   42.552] [t34752] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "Grab: (test" lines: none
- "Joints:" snap lines (neck snaps + your wrist turns his neck):
```
[   43.037] [t34752] Joints: your wrist turns Willie_BP_C_2147481867's neck_01: wrist 25 deg, his -6 deg since you took hold (-6 from rest), 46 N m on head (cap 155)
[   43.133] [t34752] Joints: Willie_BP_C_2147481867's neck snaps (quick twist: both wrists 50 deg in 0.57 s, his neck -22 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 87)
```
- fake hand distance to collision, last 0.5 s before the squeeze:
```
[   42.100] [t34752] Script: fake hand 0 to the foe's head: grab point 11.9 cm from where it should be, 9.3 cm from its collision, shift (-23, -48, 15) cm, player at (945, 490), foe bone at (915, 492, 154)
[   42.101] [t34752] Script: fake hand 1 to the foe's head: grab point 6.4 cm from where it should be, 7.3 cm from its collision, shift (-2, -15, 19) cm, player at (945, 490), foe bone at (898, 475, 154)
[   42.212] [t34752] Script: fake hand 0 to the foe's head: grab point 0.8 cm from where it should be, 1.6 cm from its collision, shift (-2, -68, 4) cm, player at (945, 490), foe bone at (921, 483, 149)
[   42.212] [t34752] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.0 cm from its collision, shift (13, -24, 13) cm, player at (945, 490), foe bone at (908, 471, 149)
[   42.340] [t34752] Script: fake hand 0 to the foe's head: grab point 12.2 cm from where it should be, 10.7 cm from its collision, shift (-2, -75, 1) cm, player at (945, 490), foe bone at (928, 477, 142)
[   42.340] [t34752] Script: fake hand 1 to the foe's head: grab point 3.6 cm from where it should be, 0.0 cm from its collision, shift (16, -26, 10) cm, player at (945, 490), foe bone at (913, 466, 144)
[   42.450] [t34752] Script: fake hand 0 to the foe's head: grab point 6.8 cm from where it should be, 9.1 cm from its collision, shift (-7, -78, 0) cm, player at (945, 490), foe bone at (933, 472, 133)
[   42.451] [t34752] Script: fake hand 1 to the foe's head: grab point 2.0 cm from where it should be, 6.8 cm from its collision, shift (24, -33, -1) cm, player at (945, 490), foe bone at (920, 461, 133)
```
- EXPECT FAIL: none

### quick_strong (FAIL, pass 5 fail 1, spawn 945 490, fps 71.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   63.653] [t34752] Grab: left grip on Willie_BP_C_2147480804.CharacterMesh0 bone Head (6.0 cm from the hand), a body: handed to the game's latch
[   63.653] [t34752] Grab: right grip on Willie_BP_C_2147480804.CharacterMesh0 bone neck_02 (9.5 cm from the hand), a body: handed to the game's latch
[   63.657] [t34752] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "Grab: (test" lines: none
- "Joints:" snap lines (neck snaps + your wrist turns his neck): none
- fake hand distance to collision, last 0.5 s before the squeeze:
```
[   63.193] [t34752] Script: fake hand 0 to the foe's head: grab point 9.8 cm from where it should be, 9.4 cm from its collision, shift (44, -71, 13) cm, player at (945, 490), foe bone at (940, 455, 154)
[   63.194] [t34752] Script: fake hand 1 to the foe's head: grab point 8.2 cm from where it should be, 8.1 cm from its collision, shift (27, -25, 19) cm, player at (945, 490), foe bone at (940, 431, 155)
[   63.305] [t34752] Script: fake hand 0 to the foe's head: grab point 1.2 cm from where it should be, 0.0 cm from its collision, shift (36, -83, -3) cm, player at (945, 490), foe bone at (954, 452, 150)
[   63.305] [t34752] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 4.5 cm from its collision, shift (50, -37, 14) cm, player at (945, 490), foe bone at (948, 435, 150)
[   63.416] [t34752] Script: fake hand 0 to the foe's head: grab point 3.2 cm from where it should be, 3.9 cm from its collision, shift (33, -88, -0) cm, player at (954, 488), foe bone at (964, 451, 145)
[   63.416] [t34752] Script: fake hand 1 to the foe's head: grab point 4.1 cm from where it should be, 5.0 cm from its collision, shift (49, -45, 11) cm, player at (954, 488), foe bone at (953, 437, 145)
[   63.527] [t34752] Script: fake hand 0 to the foe's head: grab point 2.3 cm from where it should be, 3.3 cm from its collision, shift (17, -91, 4) cm, player at (958, 487), foe bone at (972, 450, 139)
[   63.527] [t34752] Script: fake hand 1 to the foe's head: grab point 1.5 cm from where it should be, 4.2 cm from its collision, shift (48, -55, 5) cm, player at (958, 487), foe bone at (959, 438, 139)
[   63.638] [t34752] Script: fake hand 0 to the foe's head: grab point 2.6 cm from where it should be, 1.8 cm from its collision, shift (18, -85, 1) cm, player at (962, 486), foe bone at (975, 450, 135)
[   63.638] [t34752] Script: fake hand 1 to the foe's head: grab point 1.8 cm from where it should be, 0.0 cm from its collision, shift (48, -53, -0) cm, player at (962, 486), foe bone at (962, 438, 135)
```
- EXPECT FAIL:
```
[   63.819] [t34752] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
```

### two_hand_head_70 (FAIL, pass 4 fail 3, spawn 923 927, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[   82.675] [t34752] Grab: right grip on Willie_BP_C_2147479522.CharacterMesh0 bone Head (14.3 cm from the hand), a body: handed to the game's latch
[   82.678] [t34752] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "Grab: (test" lines: none
- "Joints:" snap lines (neck snaps + your wrist turns his neck): none
- fake hand distance to collision, last 0.5 s before the squeeze:
```
[   82.229] [t34752] Script: fake hand 0 to the foe's head: grab point 5.5 cm from where it should be, 4.8 cm from its collision, shift (39, 31, 16) cm, player at (923, 927), foe bone at (960, 906, 156)
[   82.229] [t34752] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 1.9 cm from its collision, shift (10, 5, 19) cm, player at (923, 927), foe bone at (980, 919, 156)
[   82.340] [t34752] Script: fake hand 0 to the foe's head: grab point 0.3 cm from where it should be, 1.6 cm from its collision, shift (46, 29, 20) cm, player at (923, 927), foe bone at (962, 908, 155)
[   82.340] [t34752] Script: fake hand 1 to the foe's head: grab point 0.0 cm from where it should be, 1.5 cm from its collision, shift (7, 4, 19) cm, player at (923, 927), foe bone at (977, 918, 155)
[   82.451] [t34752] Script: fake hand 0 to the foe's head: grab point 3.4 cm from where it should be, 3.7 cm from its collision, shift (49, 37, 21) cm, player at (923, 927), foe bone at (966, 909, 156)
[   82.451] [t34752] Script: fake hand 1 to the foe's head: grab point 0.9 cm from where it should be, 4.1 cm from its collision, shift (10, 5, 19) cm, player at (923, 927), foe bone at (981, 919, 155)
[   82.562] [t34752] Script: fake hand 0 to the foe's head: grab point 3.1 cm from where it should be, 6.4 cm from its collision, shift (52, 52, 19) cm, player at (923, 927), foe bone at (973, 911, 156)
[   82.562] [t34752] Script: fake hand 1 to the foe's head: grab point 1.1 cm from where it should be, 1.8 cm from its collision, shift (17, 9, 18) cm, player at (923, 927), foe bone at (988, 920, 155)
```
- EXPECT FAIL:
```
[   84.840] [t34752] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_weak_gb (pass, pass 5 fail 0, spawn 923 927, fps 71.7)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  110.728] [t34752] Grab: left grip on Willie_BP_C_2147478432.CharacterMesh0 bone Head (10.3 cm from the hand), a body: handed to the game's latch
[  110.729] [t34752] Grab: right grip on Willie_BP_C_2147478432.CharacterMesh0 bone Head (1.8 cm from the hand), a body: handed to the game's latch
[  110.732] [t34752] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  110.732] [t34752] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "Grab: (test" lines: none
- "Joints:" snap lines (neck snaps + your wrist turns his neck):
```
[  111.216] [t34752] Joints: your wrist turns Willie_BP_C_2147478432's neck_01: wrist 25 deg, his -13 deg since you took hold (-13 from rest), 58 N m on head (cap 155)
[  111.313] [t34752] Joints: Willie_BP_C_2147478432's neck snaps (quick twist: both wrists 50 deg in 0.57 s, his neck 44 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 40)
```
- fake hand distance to collision, last 0.5 s before the squeeze:
```
[  110.269] [t34752] Script: fake hand 0 to the foe's head: grab point 4.7 cm from where it should be, 6.0 cm from its collision, shift (60, 72, 18) cm, player at (900, 888), foe bone at (965, 905, 157)
[  110.269] [t34752] Script: fake hand 1 to the foe's head: grab point 1.4 cm from where it should be, 0.8 cm from its collision, shift (34, 50, 16) cm, player at (900, 888), foe bone at (984, 917, 157)
[  110.380] [t34752] Script: fake hand 0 to the foe's head: grab point 0.8 cm from where it should be, 0.7 cm from its collision, shift (65, 76, 16) cm, player at (897, 884), foe bone at (966, 905, 157)
[  110.380] [t34752] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.0 cm from its collision, shift (34, 52, 15) cm, player at (897, 884), foe bone at (981, 914, 157)
[  110.491] [t34752] Script: fake hand 0 to the foe's head: grab point 7.3 cm from where it should be, 0.5 cm from its collision, shift (68, 88, 14) cm, player at (895, 881), foe bone at (965, 905, 157)
[  110.492] [t34752] Script: fake hand 1 to the foe's head: grab point 0.9 cm from where it should be, 0.0 cm from its collision, shift (35, 54, 15) cm, player at (895, 881), foe bone at (980, 914, 157)
[  110.602] [t34752] Script: fake hand 0 to the foe's head: grab point 6.7 cm from where it should be, 3.6 cm from its collision, shift (76, 77, 13) cm, player at (893, 879), foe bone at (964, 903, 157)
[  110.603] [t34752] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 0.0 cm from its collision, shift (36, 55, 14) cm, player at (893, 879), foe bone at (979, 913, 157)
[  110.714] [t34752] Script: fake hand 0 to the foe's head: grab point 4.4 cm from where it should be, 0.0 cm from its collision, shift (71, 85, 16) cm, player at (892, 877), foe bone at (963, 903, 157)
[  110.714] [t34752] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 0.0 cm from its collision, shift (37, 56, 14) cm, player at (892, 877), foe bone at (978, 912, 157)
```
- EXPECT FAIL: none

### quick_strong_gb (pass, pass 6 fail 0, spawn 923 927, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  131.784] [t34752] Grab: left grip on Willie_BP_C_2147477049.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  131.785] [t34752] Grab: right grip on Willie_BP_C_2147477049.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  131.789] [t34752] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  131.789] [t34752] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "Grab: (test" lines: none
- "Joints:" snap lines (neck snaps + your wrist turns his neck):
```
[  132.271] [t34752] Joints: your wrist turns Willie_BP_C_2147477049's neck_01: wrist 25 deg, his -5 deg since you took hold (-5 from rest), 46 N m on head (cap 152)
[  132.771] [t34752] Joints: your wrist turns Willie_BP_C_2147477049's neck_01: wrist 50 deg, his 36 deg since you took hold (36 from rest), 21 N m on head (cap 153)
[  133.285] [t34752] Joints: your wrist turns Willie_BP_C_2147477049's neck_01: wrist 50 deg, his 27 deg since you took hold (27 from rest), 35 N m on head (cap 154)
[  133.785] [t34752] Joints: your wrist turns Willie_BP_C_2147477049's neck_01: wrist 50 deg, his 28 deg since you took hold (28 from rest), 33 N m on head (cap 154)
[  134.300] [t34752] Joints: your wrist turns Willie_BP_C_2147477049's neck_01: wrist 50 deg, his 41 deg since you took hold (41 from rest), 14 N m on head (cap 155)
[  134.812] [t34752] Joints: your wrist turns Willie_BP_C_2147477049's neck_01: wrist 50 deg, his 39 deg since you took hold (39 from rest), 16 N m on head (cap 155)
[  135.312] [t34752] Joints: your wrist turns Willie_BP_C_2147477049's neck_01: wrist 50 deg, his 45 deg since you took hold (45 from rest), 7 N m on head (cap 155)
[  135.813] [t34752] Joints: your wrist turns Willie_BP_C_2147477049's neck_01: wrist 50 deg, his 34 deg since you took hold (34 from rest), 24 N m on head (cap 155)
```
- fake hand distance to collision, last 0.5 s before the squeeze:
```
[  131.338] [t34752] Script: fake hand 0 to the foe's head: grab point 6.9 cm from where it should be, 1.6 cm from its collision, shift (69, -32, -0) cm, player at (960, 940), foe bone at (966, 882, 136)
[  131.339] [t34752] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 0.3 cm from its collision, shift (23, -14, 2) cm, player at (960, 940), foe bone at (986, 870, 136)
[  131.449] [t34752] Script: fake hand 0 to the foe's head: grab point 1.5 cm from where it should be, 4.3 cm from its collision, shift (46, -41, 11) cm, player at (960, 940), foe bone at (962, 881, 143)
[  131.450] [t34752] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.0 cm from its collision, shift (13, -13, 8) cm, player at (960, 940), foe bone at (977, 872, 143)
[  131.561] [t34752] Script: fake hand 0 to the foe's head: grab point 3.1 cm from where it should be, 0.3 cm from its collision, shift (43, -40, 16) cm, player at (960, 940), foe bone at (954, 881, 149)
[  131.561] [t34752] Script: fake hand 1 to the foe's head: grab point 3.0 cm from where it should be, 0.0 cm from its collision, shift (6, -15, 12) cm, player at (960, 940), foe bone at (969, 872, 149)
[  131.672] [t34752] Script: fake hand 0 to the foe's head: grab point 2.4 cm from where it should be, 0.0 cm from its collision, shift (35, -37, 18) cm, player at (960, 940), foe bone at (945, 881, 154)
[  131.672] [t34752] Script: fake hand 1 to the foe's head: grab point 1.8 cm from where it should be, 0.0 cm from its collision, shift (-3, -14, 16) cm, player at (960, 940), foe bone at (960, 872, 154)
```
- EXPECT FAIL: none

### two_hand_head_70_gb (pass, pass 5 fail 0, spawn 722 1001, fps 71.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  151.810] [t34752] Grab: left grip on Willie_BP_C_2147475883.CharacterMesh0 bone Head (9.3 cm from the hand), a body: handed to the game's latch
[  151.811] [t34752] Grab: right grip on Willie_BP_C_2147475883.CharacterMesh0 bone Head (8.6 cm from the hand), a body: handed to the game's latch
[  151.814] [t34752] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  151.814] [t34752] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "Grab: (test" lines: none
- "Joints:" snap lines (neck snaps + your wrist turns his neck):
```
[  152.478] [t34752] Joints: your wrist turns Willie_BP_C_2147475883's neck_01: wrist 30 deg, his 13 deg since you took hold (13 from rest), 25 N m on head (cap 153)
[  152.979] [t34752] Joints: your wrist turns Willie_BP_C_2147475883's neck_01: wrist 70 deg, his 57 deg since you took hold (57 from rest), 20 N m on head (cap 153)
[  153.089] [t34752] Joints: Willie_BP_C_2147475883's neck snaps (quick twist: both wrists 40 deg in 0.60 s, his neck 53 deg from straight; health 66, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 29)
```
- fake hand distance to collision, last 0.5 s before the squeeze:
```
[  151.351] [t34752] Script: fake hand 0 to the foe's head: grab point 5.0 cm from where it should be, 4.0 cm from its collision, shift (89, 6, 11) cm, player at (688, 1025), foe bone at (708, 990, 149)
[  151.351] [t34752] Script: fake hand 1 to the foe's head: grab point 3.0 cm from where it should be, 8.4 cm from its collision, shift (21, 9, 17) cm, player at (688, 1025), foe bone at (731, 986, 149)
[  151.462] [t34752] Script: fake hand 0 to the foe's head: grab point 2.7 cm from where it should be, 12.9 cm from its collision, shift (56, 6, 23) cm, player at (686, 1027), foe bone at (713, 990, 145)
[  151.462] [t34752] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 4.0 cm from its collision, shift (7, 3, 12) cm, player at (686, 1027), foe bone at (731, 992, 145)
[  151.573] [t34752] Script: fake hand 0 to the foe's head: grab point 10.6 cm from where it should be, 13.7 cm from its collision, shift (62, 10, 12) cm, player at (684, 1028), foe bone at (716, 994, 139)
[  151.573] [t34752] Script: fake hand 1 to the foe's head: grab point 3.0 cm from where it should be, 5.2 cm from its collision, shift (11, 5, 8) cm, player at (684, 1028), foe bone at (734, 996, 139)
[  151.684] [t34752] Script: fake hand 0 to the foe's head: grab point 7.4 cm from where it should be, 5.5 cm from its collision, shift (71, 16, 2) cm, player at (682, 1029), foe bone at (717, 994, 136)
[  151.684] [t34752] Script: fake hand 1 to the foe's head: grab point 1.7 cm from where it should be, 4.0 cm from its collision, shift (14, 5, 3) cm, player at (682, 1029), foe bone at (734, 997, 135)
[  151.795] [t34752] Script: fake hand 0 to the foe's head: grab point 8.5 cm from where it should be, 5.6 cm from its collision, shift (74, 19, 2) cm, player at (682, 1030), foe bone at (717, 994, 129)
[  151.796] [t34752] Script: fake hand 1 to the foe's head: grab point 1.5 cm from where it should be, 4.7 cm from its collision, shift (15, 3, -3) cm, player at (682, 1030), foe bone at (734, 996, 129)
```
- EXPECT FAIL: none

### quick_weak_gb2 (FAIL, pass 4 fail 3, spawn 1010 708, fps 72)
- grabbed both: no (left)
- hand latches (Grab ... bone):
```
[  174.919] [t34752] Grab: left grip on Willie_BP_C_2147474709.CharacterMesh0 bone Head (5.5 cm from the hand), a body: handed to the game's latch
[  174.922] [t34752] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "Grab: (test" lines: none
- "Joints:" snap lines (neck snaps + your wrist turns his neck): none
- fake hand distance to collision, last 0.5 s before the squeeze:
```
[  174.460] [t34752] Script: fake hand 0 to the foe's head: grab point 2.5 cm from where it should be, 6.3 cm from its collision, shift (-44, -68, 26) cm, player at (969, 741), foe bone at (977, 744, 156)
[  174.460] [t34752] Script: fake hand 1 to the foe's head: grab point 4.1 cm from where it should be, 6.8 cm from its collision, shift (26, -34, 22) cm, player at (969, 741), foe bone at (954, 738, 157)
[  174.571] [t34752] Script: fake hand 0 to the foe's head: grab point 30.1 cm from where it should be, 32.1 cm from its collision, shift (-27, -40, -11) cm, player at (969, 741), foe bone at (983, 754, 153)
[  174.571] [t34752] Script: fake hand 1 to the foe's head: grab point 9.0 cm from where it should be, 16.8 cm from its collision, shift (50, -18, 22) cm, player at (969, 741), foe bone at (966, 749, 154)
[  174.682] [t34752] Script: fake hand 0 to the foe's head: grab point 43.7 cm from where it should be, 43.1 cm from its collision, shift (-27, -40, -11) cm, player at (969, 741), foe bone at (988, 761, 150)
[  174.682] [t34752] Script: fake hand 1 to the foe's head: grab point 1.7 cm from where it should be, 16.7 cm from its collision, shift (48, -13, 22) cm, player at (969, 741), foe bone at (971, 756, 149)
[  174.793] [t34752] Script: fake hand 0 to the foe's head: grab point 30.2 cm from where it should be, 32.9 cm from its collision, shift (10, -16, -25) cm, player at (969, 741), foe bone at (992, 766, 145)
[  174.794] [t34752] Script: fake hand 1 to the foe's head: grab point 1.3 cm from where it should be, 22.6 cm from its collision, shift (55, -5, 18) cm, player at (969, 741), foe bone at (975, 761, 145)
[  174.904] [t34752] Script: fake hand 0 to the foe's head: grab point 47.7 cm from where it should be, 30.5 cm from its collision, shift (10, -16, -25) cm, player at (969, 741), foe bone at (989, 777, 136)
[  174.905] [t34752] Script: fake hand 1 to the foe's head: grab point 5.1 cm from where it should be, 9.5 cm from its collision, shift (55, -1, 12) cm, player at (969, 741), foe bone at (976, 768, 139)
```
- EXPECT FAIL:
```
[  177.072] [t34752] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
```

### quick_strong_gb2 (FAIL, pass 5 fail 2, spawn 722 442, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  199.920] [t34752] Grab: right grip on Willie_BP_C_2147473640.CharacterMesh0 bone Head (4.8 cm from the hand), a body: handed to the game's latch
[  199.924] [t34752] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "Grab: (test" lines: none
- "Joints:" snap lines (neck snaps + your wrist turns his neck): none
- fake hand distance to collision, last 0.5 s before the squeeze:
```
[  199.459] [t34752] Script: fake hand 0 to the foe's head: grab point 25.3 cm from where it should be, 11.9 cm from its collision, shift (-26, 13, 14) cm, player at (733, 474), foe bone at (758, 471, 156)
[  199.460] [t34752] Script: fake hand 1 to the foe's head: grab point 2.8 cm from where it should be, 1.9 cm from its collision, shift (-5, -23, 21) cm, player at (733, 474), foe bone at (752, 494, 155)
[  199.571] [t34752] Script: fake hand 0 to the foe's head: grab point 0.3 cm from where it should be, 0.5 cm from its collision, shift (-41, 6, -18) cm, player at (733, 474), foe bone at (760, 472, 155)
[  199.571] [t34752] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.5 cm from its collision, shift (-4, -26, 20) cm, player at (733, 474), foe bone at (755, 489, 154)
[  199.682] [t34752] Script: fake hand 0 to the foe's head: grab point 16.4 cm from where it should be, 11.4 cm from its collision, shift (-27, 20, -27) cm, player at (733, 474), foe bone at (762, 473, 152)
[  199.682] [t34752] Script: fake hand 1 to the foe's head: grab point 0.7 cm from where it should be, 1.7 cm from its collision, shift (-4, -27, 20) cm, player at (733, 474), foe bone at (755, 489, 154)
[  199.793] [t34752] Script: fake hand 0 to the foe's head: grab point 24.0 cm from where it should be, 15.7 cm from its collision, shift (-4, 52, 5) cm, player at (733, 474), foe bone at (762, 475, 153)
[  199.793] [t34752] Script: fake hand 1 to the foe's head: grab point 1.4 cm from where it should be, 1.8 cm from its collision, shift (-7, -25, 19) cm, player at (733, 474), foe bone at (754, 490, 154)
[  199.904] [t34752] Script: fake hand 0 to the foe's head: grab point 56.7 cm from where it should be, 39.8 cm from its collision, shift (-4, 52, 5) cm, player at (739, 479), foe bone at (762, 476, 153)
[  199.904] [t34752] Script: fake hand 1 to the foe's head: grab point 3.0 cm from where it should be, 4.7 cm from its collision, shift (-17, -31, 19) cm, player at (739, 479), foe bone at (754, 491, 154)
```
- EXPECT FAIL:
```
[  202.071] [t34752] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

## run2

### quick_weak (pass, pass 5 fail 0, spawn 722 442, fps 71.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   28.964] [t34288] Grab: left grip on Willie_BP_C_2147481984.CharacterMesh0 bone Head (13.5 cm from the hand), a body: handed to the game's latch
[   28.965] [t34288] Grab: right grip on Willie_BP_C_2147481984.CharacterMesh0 bone Head (13.5 cm from the hand), a body: handed to the game's latch
[   28.968] [t34288] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   28.968] [t34288] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "Grab: (test" lines: none
- "Joints:" snap lines (neck snaps + your wrist turns his neck):
```
[   29.451] [t34288] Joints: your wrist turns Willie_BP_C_2147481984's neck_01: wrist 25 deg, his 15 deg since you took hold (15 from rest), 14 N m on head (cap 154)
[   29.534] [t34288] Joints: Willie_BP_C_2147481984's neck snaps (quick twist: both wrists 50 deg in 0.56 s, his neck 29 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 76)
```
- fake hand distance to collision, last 0.5 s before the squeeze:
```
[   28.504] [t34288] Script: fake hand 0 to the foe's head: grab point 5.7 cm from where it should be, 1.7 cm from its collision, shift (-54, -18, 14) cm, player at (722, 442), foe bone at (697, 476, 156)
[   28.504] [t34288] Script: fake hand 1 to the foe's head: grab point 1.2 cm from where it should be, 5.2 cm from its collision, shift (-13, -2, 20) cm, player at (722, 442), foe bone at (674, 473, 156)
[   28.615] [t34288] Script: fake hand 0 to the foe's head: grab point 0.4 cm from where it should be, 0.9 cm from its collision, shift (-56, -11, 17) cm, player at (722, 442), foe bone at (697, 473, 156)
[   28.615] [t34288] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 1.9 cm from its collision, shift (-6, -5, 20) cm, player at (722, 442), foe bone at (679, 471, 156)
[   28.726] [t34288] Script: fake hand 0 to the foe's head: grab point 0.9 cm from where it should be, 3.1 cm from its collision, shift (-53, -11, 19) cm, player at (722, 442), foe bone at (697, 474, 156)
[   28.727] [t34288] Script: fake hand 1 to the foe's head: grab point 0.6 cm from where it should be, 3.0 cm from its collision, shift (-6, -5, 20) cm, player at (722, 442), foe bone at (679, 471, 156)
[   28.838] [t34288] Script: fake hand 0 to the foe's head: grab point 0.2 cm from where it should be, 4.5 cm from its collision, shift (-54, -9, 20) cm, player at (722, 442), foe bone at (695, 475, 156)
[   28.838] [t34288] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 4.3 cm from its collision, shift (-8, -4, 20) cm, player at (722, 442), foe bone at (678, 472, 156)
[   28.949] [t34288] Script: fake hand 0 to the foe's head: grab point 1.6 cm from where it should be, 5.9 cm from its collision, shift (-55, -10, 20) cm, player at (722, 442), foe bone at (695, 475, 156)
[   28.949] [t34288] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 6.6 cm from its collision, shift (-8, -3, 20) cm, player at (722, 442), foe bone at (677, 473, 156)
```
- EXPECT FAIL: none

### quick_strong (pass, pass 6 fail 0, spawn 722 1001, fps 71.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   49.023] [t34288] Grab: left grip on Willie_BP_C_2147480817.CharacterMesh0 bone Head (16.5 cm from the hand), a body: handed to the game's latch
[   49.023] [t34288] Grab: right grip on Willie_BP_C_2147480817.CharacterMesh0 bone Head (14.9 cm from the hand), a body: handed to the game's latch
[   49.026] [t34288] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   49.026] [t34288] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "Grab: (test" lines: none
- "Joints:" snap lines (neck snaps + your wrist turns his neck):
```
[   49.510] [t34288] Joints: your wrist turns Willie_BP_C_2147480817's neck_01: wrist 25 deg, his 26 deg since you took hold (26 from rest), -2 N m on head (cap 154)
[   50.010] [t34288] Joints: your wrist turns Willie_BP_C_2147480817's neck_01: wrist 50 deg, his 37 deg since you took hold (37 from rest), 20 N m on head (cap 154)
[   50.524] [t34288] Joints: your wrist turns Willie_BP_C_2147480817's neck_01: wrist 52 deg, his 52 deg since you took hold (52 from rest), 0 N m on head (cap 154)
[   51.038] [t34288] Joints: your wrist turns Willie_BP_C_2147480817's neck_01: wrist 50 deg, his 43 deg since you took hold (43 from rest), 10 N m on head (cap 154)
[   51.552] [t34288] Joints: your wrist turns Willie_BP_C_2147480817's neck_01: wrist 50 deg, his 43 deg since you took hold (43 from rest), 11 N m on head (cap 154)
[   52.053] [t34288] Joints: your wrist turns Willie_BP_C_2147480817's neck_01: wrist 50 deg, his 44 deg since you took hold (44 from rest), 9 N m on head (cap 155)
[   52.566] [t34288] Joints: your wrist turns Willie_BP_C_2147480817's neck_01: wrist 50 deg, his 34 deg since you took hold (34 from rest), 25 N m on head (cap 155)
[   53.079] [t34288] Joints: your wrist turns Willie_BP_C_2147480817's neck_01: wrist 50 deg, his 28 deg since you took hold (28 from rest), 33 N m on head (cap 155)
```
- fake hand distance to collision, last 0.5 s before the squeeze:
```
[   48.564] [t34288] Script: fake hand 0 to the foe's head: grab point 11.6 cm from where it should be, 9.4 cm from its collision, shift (63, -55, 17) cm, player at (690, 1016), foe bone at (697, 982, 156)
[   48.564] [t34288] Script: fake hand 1 to the foe's head: grab point 6.2 cm from where it should be, 17.5 cm from its collision, shift (39, -20, 19) cm, player at (690, 1016), foe bone at (704, 959, 156)
[   48.675] [t34288] Script: fake hand 0 to the foe's head: grab point 2.4 cm from where it should be, 3.4 cm from its collision, shift (82, -45, 13) cm, player at (689, 1016), foe bone at (708, 991, 149)
[   48.675] [t34288] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 7.5 cm from its collision, shift (56, 1, 15) cm, player at (689, 1016), foe bone at (713, 974, 149)
[   48.786] [t34288] Script: fake hand 0 to the foe's head: grab point 4.5 cm from where it should be, 3.3 cm from its collision, shift (78, -50, 17) cm, player at (688, 1017), foe bone at (713, 996, 143)
[   48.786] [t34288] Script: fake hand 1 to the foe's head: grab point 2.8 cm from where it should be, 5.5 cm from its collision, shift (59, 4, 11) cm, player at (688, 1017), foe bone at (718, 980, 143)
[   48.897] [t34288] Script: fake hand 0 to the foe's head: grab point 3.2 cm from where it should be, 6.3 cm from its collision, shift (75, -39, 9) cm, player at (688, 1017), foe bone at (715, 999, 139)
[   48.897] [t34288] Script: fake hand 1 to the foe's head: grab point 0.7 cm from where it should be, 9.4 cm from its collision, shift (63, 8, 5) cm, player at (688, 1017), foe bone at (721, 982, 139)
[   49.008] [t34288] Script: fake hand 0 to the foe's head: grab point 2.3 cm from where it should be, 8.6 cm from its collision, shift (76, -39, 12) cm, player at (688, 1017), foe bone at (717, 1000, 137)
[   49.008] [t34288] Script: fake hand 1 to the foe's head: grab point 0.7 cm from where it should be, 10.6 cm from its collision, shift (63, 9, 3) cm, player at (688, 1017), foe bone at (722, 983, 137)
```
- EXPECT FAIL: none

### two_hand_head_70 (FAIL, pass 4 fail 2, spawn 482 958, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   68.067] [t34288] Grab: left grip on Willie_BP_C_2147479209.CharacterMesh0 bone neck_02 (14.7 cm from the hand), a body: handed to the game's latch
[   68.068] [t34288] Grab: right grip on Willie_BP_C_2147479209.CharacterMesh0 bone Head (0.5 cm from the hand), a body: handed to the game's latch
[   68.071] [t34288] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "Grab: (test" lines: none
- "Joints:" snap lines (neck snaps + your wrist turns his neck): none
- fake hand distance to collision, last 0.5 s before the squeeze:
```
[   67.608] [t34288] Script: fake hand 0 to the foe's head: grab point 5.3 cm from where it should be, 0.0 cm from its collision, shift (51, 44, 14) cm, player at (473, 955), foe bone at (524, 939, 156)
[   67.609] [t34288] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 3.0 cm from its collision, shift (19, 11, 19) cm, player at (473, 955), foe bone at (543, 954, 156)
[   67.719] [t34288] Script: fake hand 0 to the foe's head: grab point 0.4 cm from where it should be, 1.8 cm from its collision, shift (50, 41, 15) cm, player at (472, 955), foe bone at (526, 941, 155)
[   67.720] [t34288] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 2.2 cm from its collision, shift (17, 11, 18) cm, player at (472, 955), foe bone at (540, 953, 155)
[   67.831] [t34288] Script: fake hand 0 to the foe's head: grab point 0.5 cm from where it should be, 0.0 cm from its collision, shift (49, 42, 14) cm, player at (471, 955), foe bone at (526, 942, 155)
[   67.831] [t34288] Script: fake hand 1 to the foe's head: grab point 0.7 cm from where it should be, 0.9 cm from its collision, shift (18, 10, 19) cm, player at (471, 955), foe bone at (540, 953, 155)
[   67.942] [t34288] Script: fake hand 0 to the foe's head: grab point 3.0 cm from where it should be, 0.0 cm from its collision, shift (51, 54, 5) cm, player at (470, 955), foe bone at (525, 943, 153)
[   67.942] [t34288] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 3.2 cm from its collision, shift (18, 10, 19) cm, player at (470, 955), foe bone at (540, 953, 155)
[   68.053] [t34288] Script: fake hand 0 to the foe's head: grab point 2.3 cm from where it should be, 0.0 cm from its collision, shift (49, 61, 6) cm, player at (470, 955), foe bone at (525, 943, 154)
[   68.053] [t34288] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 1.1 cm from its collision, shift (18, 11, 19) cm, player at (470, 955), foe bone at (540, 953, 155)
```
- EXPECT FAIL:
```
[   68.233] [t34288] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_weak_gb (pass, pass 5 fail 0, spawn 460 477, fps 71.4)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   93.113] [t34288] Grab: left grip on Willie_BP_C_2147478068.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   93.113] [t34288] Grab: right grip on Willie_BP_C_2147478068.CharacterMesh0 bone Head (2.2 cm from the hand), a body: handed to the game's latch
[   93.116] [t34288] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   93.116] [t34288] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "Grab: (test" lines: none
- "Joints:" snap lines (neck snaps + your wrist turns his neck):
```
[   93.586] [t34288] Joints: your wrist turns Willie_BP_C_2147478068's neck_01: wrist 25 deg, his -5 deg since you took hold (-5 from rest), 45 N m on head (cap 153)
[   93.684] [t34288] Joints: Willie_BP_C_2147478068's neck snaps (quick twist: both wrists 50 deg in 0.56 s, his neck 2 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 89)
```
- fake hand distance to collision, last 0.5 s before the squeeze:
```
[   92.654] [t34288] Script: fake hand 0 to the foe's head: grab point 4.0 cm from where it should be, 1.4 cm from its collision, shift (-40, 34, 17) cm, player at (460, 477), foe bone at (473, 519, 156)
[   92.654] [t34288] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 3.5 cm from its collision, shift (-8, 10, 20) cm, player at (460, 477), foe bone at (457, 536, 156)
[   92.765] [t34288] Script: fake hand 0 to the foe's head: grab point 0.5 cm from where it should be, 0.9 cm from its collision, shift (-39, 41, 20) cm, player at (460, 477), foe bone at (471, 521, 156)
[   92.765] [t34288] Script: fake hand 1 to the foe's head: grab point 0.0 cm from where it should be, 0.4 cm from its collision, shift (-7, 7, 20) cm, player at (460, 477), foe bone at (458, 534, 156)
[   92.876] [t34288] Script: fake hand 0 to the foe's head: grab point 2.1 cm from where it should be, 0.0 cm from its collision, shift (-45, 38, 20) cm, player at (460, 477), foe bone at (468, 521, 156)
[   92.876] [t34288] Script: fake hand 1 to the foe's head: grab point 0.9 cm from where it should be, 3.2 cm from its collision, shift (-8, 7, 20) cm, player at (460, 477), foe bone at (456, 534, 156)
[   92.987] [t34288] Script: fake hand 0 to the foe's head: grab point 2.0 cm from where it should be, 0.0 cm from its collision, shift (-53, 39, 19) cm, player at (460, 477), foe bone at (466, 521, 156)
[   92.987] [t34288] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 2.4 cm from its collision, shift (-11, 7, 20) cm, player at (460, 477), foe bone at (454, 534, 156)
[   93.098] [t34288] Script: fake hand 0 to the foe's head: grab point 2.4 cm from where it should be, 1.9 cm from its collision, shift (-58, 38, 17) cm, player at (460, 477), foe bone at (467, 521, 156)
[   93.098] [t34288] Script: fake hand 1 to the foe's head: grab point 0.9 cm from where it should be, 1.6 cm from its collision, shift (-11, 7, 20) cm, player at (460, 477), foe bone at (456, 534, 156)
```
- EXPECT FAIL: none

### quick_strong_gb (pass, pass 6 fail 0, spawn 945 490, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  114.175] [t34288] Grab: left grip on Willie_BP_C_2147476810.CharacterMesh0 bone Head (7.6 cm from the hand), a body: handed to the game's latch
[  114.175] [t34288] Grab: right grip on Willie_BP_C_2147476810.CharacterMesh0 bone Head (1.7 cm from the hand), a body: handed to the game's latch
[  114.179] [t34288] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  114.179] [t34288] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "Grab: (test" lines: none
- "Joints:" snap lines (neck snaps + your wrist turns his neck):
```
[  114.662] [t34288] Joints: your wrist turns Willie_BP_C_2147476810's neck_01: wrist 25 deg, his 16 deg since you took hold (16 from rest), 13 N m on head (cap 151)
[  115.175] [t34288] Joints: your wrist turns Willie_BP_C_2147476810's neck_01: wrist 50 deg, his 37 deg since you took hold (37 from rest), 20 N m on head (cap 152)
[  115.689] [t34288] Joints: your wrist turns Willie_BP_C_2147476810's neck_01: wrist 50 deg, his 29 deg since you took hold (29 from rest), 32 N m on head (cap 153)
[  116.189] [t34288] Joints: your wrist turns Willie_BP_C_2147476810's neck_01: wrist 50 deg, his 26 deg since you took hold (26 from rest), 35 N m on head (cap 154)
[  116.689] [t34288] Joints: your wrist turns Willie_BP_C_2147476810's neck_01: wrist 50 deg, his 20 deg since you took hold (20 from rest), 45 N m on head (cap 154)
[  117.189] [t34288] Joints: your wrist turns Willie_BP_C_2147476810's neck_01: wrist 50 deg, his 26 deg since you took hold (26 from rest), 36 N m on head (cap 154)
[  117.703] [t34288] Joints: your wrist turns Willie_BP_C_2147476810's neck_01: wrist 50 deg, his 18 deg since you took hold (18 from rest), 48 N m on head (cap 154)
[  118.204] [t34288] Joints: your wrist turns Willie_BP_C_2147476810's neck_01: wrist 50 deg, his 11 deg since you took hold (11 from rest), 58 N m on head (cap 154)
```
- fake hand distance to collision, last 0.5 s before the squeeze:
```
[  113.729] [t34288] Script: fake hand 0 to the foe's head: grab point 5.0 cm from where it should be, 12.9 cm from its collision, shift (-5, -82, 11) cm, player at (945, 490), foe bone at (930, 452, 156)
[  113.729] [t34288] Script: fake hand 1 to the foe's head: grab point 3.9 cm from where it should be, 0.0 cm from its collision, shift (20, -54, 20) cm, player at (945, 490), foe bone at (915, 434, 156)
[  113.840] [t34288] Script: fake hand 0 to the foe's head: grab point 3.9 cm from where it should be, 0.0 cm from its collision, shift (-21, -99, 22) cm, player at (952, 498), foe bone at (930, 450, 156)
[  113.840] [t34288] Script: fake hand 1 to the foe's head: grab point 0.7 cm from where it should be, 3.4 cm from its collision, shift (4, -63, 15) cm, player at (952, 498), foe bone at (917, 439, 156)
[  113.951] [t34288] Script: fake hand 0 to the foe's head: grab point 1.2 cm from where it should be, 1.9 cm from its collision, shift (-26, -95, 17) cm, player at (955, 502), foe bone at (930, 452, 156)
[  113.951] [t34288] Script: fake hand 1 to the foe's head: grab point 1.7 cm from where it should be, 1.6 cm from its collision, shift (1, -64, 15) cm, player at (955, 502), foe bone at (917, 440, 156)
[  114.062] [t34288] Script: fake hand 0 to the foe's head: grab point 4.1 cm from where it should be, 0.0 cm from its collision, shift (-28, -114, 14) cm, player at (959, 506), foe bone at (930, 449, 157)
[  114.062] [t34288] Script: fake hand 1 to the foe's head: grab point 1.6 cm from where it should be, 0.9 cm from its collision, shift (-3, -69, 14) cm, player at (959, 506), foe bone at (917, 438, 156)
```
- EXPECT FAIL: none

### two_hand_head_70_gb (FAIL, pass 4 fail 3, spawn 945 490, fps 71.9)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  132.180] [t34288] Grab: right grip on Willie_BP_C_2147475694.CharacterMesh0 bone Head (17.7 cm from the hand), a body: handed to the game's latch
[  132.182] [t34288] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "Grab: (test" lines: none
- "Joints:" snap lines (neck snaps + your wrist turns his neck): none
- fake hand distance to collision, last 0.5 s before the squeeze:
```
[  131.720] [t34288] Script: fake hand 0 to the foe's head: grab point 5.7 cm from where it should be, 5.4 cm from its collision, shift (4, -22, 20) cm, player at (945, 490), foe bone at (902, 477, 155)
[  131.720] [t34288] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 3.7 cm from its collision, shift (-19, 13, 20) cm, player at (945, 490), foe bone at (913, 456, 156)
[  131.831] [t34288] Script: fake hand 0 to the foe's head: grab point 4.4 cm from where it should be, 5.3 cm from its collision, shift (5, -25, 20) cm, player at (945, 490), foe bone at (902, 473, 155)
[  131.831] [t34288] Script: fake hand 1 to the foe's head: grab point 0.0 cm from where it should be, 3.0 cm from its collision, shift (-20, 15, 19) cm, player at (945, 490), foe bone at (912, 459, 155)
[  131.942] [t34288] Script: fake hand 0 to the foe's head: grab point 0.4 cm from where it should be, 5.1 cm from its collision, shift (6, -24, 19) cm, player at (945, 490), foe bone at (902, 473, 155)
[  131.942] [t34288] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 4.9 cm from its collision, shift (-20, 15, 19) cm, player at (945, 490), foe bone at (912, 459, 155)
[  132.053] [t34288] Script: fake hand 0 to the foe's head: grab point 0.1 cm from where it should be, 7.0 cm from its collision, shift (6, -23, 19) cm, player at (945, 490), foe bone at (902, 473, 155)
[  132.053] [t34288] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 6.2 cm from its collision, shift (-19, 15, 19) cm, player at (945, 490), foe bone at (912, 459, 155)
[  132.164] [t34288] Script: fake hand 0 to the foe's head: grab point 0.2 cm from where it should be, 7.7 cm from its collision, shift (6, -23, 19) cm, player at (945, 490), foe bone at (903, 473, 155)
[  132.164] [t34288] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 6.6 cm from its collision, shift (-19, 15, 19) cm, player at (945, 490), foe bone at (913, 459, 155)
```
- EXPECT FAIL:
```
[  134.333] [t34288] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_weak_gb2 (pass, pass 5 fail 0, spawn 923 927, fps 71.7)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  160.190] [t34288] Grab: left grip on Willie_BP_C_2147474598.CharacterMesh0 bone Head (2.1 cm from the hand), a body: handed to the game's latch
[  160.191] [t34288] Grab: right grip on Willie_BP_C_2147474598.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  160.194] [t34288] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  160.194] [t34288] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "Grab: (test" lines: none
- "Joints:" snap lines (neck snaps + your wrist turns his neck):
```
[  160.677] [t34288] Joints: your wrist turns Willie_BP_C_2147474598's neck_01: wrist 25 deg, his 21 deg since you took hold (21 from rest), 7 N m on head (cap 180)
[  160.775] [t34288] Joints: Willie_BP_C_2147474598's neck snaps (quick twist: both wrists 50 deg in 0.57 s, his neck 22 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 55)
```
- fake hand distance to collision, last 0.5 s before the squeeze:
```
[  159.745] [t34288] Script: fake hand 0 to the foe's head: grab point 0.9 cm from where it should be, 2.8 cm from its collision, shift (41, 53, 32) cm, player at (923, 927), foe bone at (961, 905, 157)
[  159.745] [t34288] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 0.7 cm from its collision, shift (8, 6, 21) cm, player at (923, 927), foe bone at (981, 918, 156)
[  159.856] [t34288] Script: fake hand 0 to the foe's head: grab point 0.8 cm from where it should be, 0.0 cm from its collision, shift (37, 56, 26) cm, player at (923, 927), foe bone at (963, 907, 157)
[  159.856] [t34288] Script: fake hand 1 to the foe's head: grab point 0.0 cm from where it should be, 0.0 cm from its collision, shift (6, 5, 21) cm, player at (923, 927), foe bone at (978, 917, 156)
[  159.967] [t34288] Script: fake hand 0 to the foe's head: grab point 3.0 cm from where it should be, 0.0 cm from its collision, shift (41, 58, 25) cm, player at (923, 927), foe bone at (963, 909, 157)
[  159.967] [t34288] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 0.0 cm from its collision, shift (6, 6, 21) cm, player at (923, 927), foe bone at (978, 918, 156)
[  160.078] [t34288] Script: fake hand 0 to the foe's head: grab point 1.9 cm from where it should be, 0.0 cm from its collision, shift (41, 63, 23) cm, player at (923, 927), foe bone at (963, 909, 157)
[  160.078] [t34288] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.0 cm from its collision, shift (6, 7, 21) cm, player at (923, 927), foe bone at (978, 918, 156)
```
- EXPECT FAIL: none

### quick_strong_gb2 (FAIL, pass 5 fail 1, spawn 482 958, fps 71.8)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  180.227] [t34288] Grab: left grip on Willie_BP_C_2147473021.CharacterMesh0 bone Head (14.1 cm from the hand), a body: handed to the game's latch
[  180.228] [t34288] Grab: right grip on Willie_BP_C_2147473021.CharacterMesh0 bone Head (11.3 cm from the hand), a body: handed to the game's latch
[  180.231] [t34288] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  180.231] [t34288] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- "Grab: (test" lines: none
- "Joints:" snap lines (neck snaps + your wrist turns his neck):
```
[  180.715] [t34288] Joints: your wrist turns Willie_BP_C_2147473021's neck_01: wrist 25 deg, his 22 deg since you took hold (22 from rest), 4 N m on head (cap 150)
[  180.811] [t34288] Joints: Willie_BP_C_2147473021's neck snaps (quick twist: both wrists 50 deg in 0.57 s, his neck 30 deg from straight; health 93, Fallen 0 Downed 0 Give Up 0 Asleep 1 DED 0, consciousness 0)
```
- fake hand distance to collision, last 0.5 s before the squeeze:
```
[  179.768] [t34288] Script: fake hand 0 to the foe's head: grab point 7.6 cm from where it should be, 2.0 cm from its collision, shift (34, 13, 17) cm, player at (468, 997), foe bone at (527, 956, 156)
[  179.768] [t34288] Script: fake hand 1 to the foe's head: grab point 3.1 cm from where it should be, 0.0 cm from its collision, shift (15, -17, 19) cm, player at (468, 997), foe bone at (540, 976, 156)
[  179.879] [t34288] Script: fake hand 0 to the foe's head: grab point 0.2 cm from where it should be, 3.8 cm from its collision, shift (33, 5, 18) cm, player at (469, 1004), foe bone at (528, 959, 156)
[  179.879] [t34288] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 1.1 cm from its collision, shift (11, -29, 19) cm, player at (469, 1004), foe bone at (538, 974, 156)
[  179.990] [t34288] Script: fake hand 0 to the foe's head: grab point 1.8 cm from where it should be, 2.9 cm from its collision, shift (33, 2, 18) cm, player at (470, 1010), foe bone at (528, 959, 156)
[  179.990] [t34288] Script: fake hand 1 to the foe's head: grab point 1.5 cm from where it should be, 2.1 cm from its collision, shift (11, -31, 19) cm, player at (470, 1010), foe bone at (538, 974, 156)
[  180.101] [t34288] Script: fake hand 0 to the foe's head: grab point 1.1 cm from where it should be, 5.2 cm from its collision, shift (33, -4, 18) cm, player at (471, 1015), foe bone at (528, 959, 156)
[  180.101] [t34288] Script: fake hand 1 to the foe's head: grab point 1.0 cm from where it should be, 4.5 cm from its collision, shift (10, -36, 18) cm, player at (471, 1015), foe bone at (538, 974, 156)
[  180.212] [t34288] Script: fake hand 0 to the foe's head: grab point 1.9 cm from where it should be, 4.9 cm from its collision, shift (33, -9, 19) cm, player at (472, 1020), foe bone at (528, 959, 156)
[  180.212] [t34288] Script: fake hand 1 to the foe's head: grab point 1.8 cm from where it should be, 3.3 cm from its collision, shift (9, -41, 18) cm, player at (472, 1020), foe bone at (538, 974, 156)
```
- EXPECT FAIL:
```
[  182.607] [t34288] EXPECT FAIL: neck_snaps = 0 (is 1) - a quick 50 deg twist does not snap an awake, unhurt foe
```
