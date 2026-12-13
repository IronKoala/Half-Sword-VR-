# 5r52lg r4 summary (PC session, 2026-12-13)

- Built tip 65ec0bfc: main.dll SHA1 1662754A95B98A3EC99C2C982E5D1EE85BF008FA. Test copy C:\HSTest\5r52lg, 3 runs of list-5r52lg-r4, -NoConfirm.
- Pass counts: run1 3/8, run2 5/8, run3 5/8. No wrong snaps. Every failure is still a missed head grip.
- player_hold almost never had to act: 3 put-backs in all 24 cases, the largest 4.0 cm. The player is not being shoved in r4, but hands still miss.
  18 hands regripped. 15 used all 12 tries without holding (10 left, 5 right). 3 held after 2-4 tries.
- In the missed cases the foe is the one who moved off. The fake hand's "grab point ... from where it should be" during the regrips:
  run1 quick_weak_b about 225 cm, with his head bone at z 34 (he is down on the floor);
  run2 two_hand_head 358 -> 429 cm and growing (his head keeps moving away, walking off);
  run1 two_hand_head a steady 55 cm (he stands just out of reach).
  So the follow can't reach a foe who falls or walks away after the unfreeze, and holding the player doesn't change that.
- Snaps where both hands held: two_hand_head_70_b r1/r2/r3, quick_weak_b r2, quick_weak r3, two_hand_head r3 (all weak or hurt foes; none awake and unhurt).


## run1

### quick_weak (FAIL, pass 4 fail 3, spawn 482 958, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   28.349] [t34116] Grab: left grip on Willie_BP_C_2147481961.CharacterMesh0 bone spine_05 (0.0 cm from the hand), a body: handed to the game's latch
[   28.349] [t34116] Grab: right grip on Willie_BP_C_2147481961.CharacterMesh0 bone Head (1.6 cm from the hand), a body: handed to the game's latch
[   28.709] [t34116] Grab: left grip on Willie_BP_C_2147481961.CharacterMesh0 bone hand_r (11.7 cm from the hand), a body: handed to the game's latch
[   28.352] [t34116] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   28.364] [t34116] Grab: left hand: the game latched bone spine_05 (the mod picked spine_05; neck only within the aimed-hand 10 cm)
[   28.713] [t34116] Grab: left hand: the game latched bone hand_r (the mod picked hand_r; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 1, largest 3.5 cm
- "nothing to grab" lines:
```
[   29.084] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147481938.Sphere still, (not scenery) AI_BP_C_2147481928.Sphere still, (not scenery) Willie_BP_C_2147481961.Threat Detector still, (not scenery) )
[   29.445] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147481938.Sphere still, (not scenery) AI_BP_C_2147481928.Sphere still, (not scenery) Willie_BP_C_2147481961.Threat Detector still, (not scenery) )
[   29.822] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147481938.Sphere still, (not scenery) AI_BP_C_2147481928.Sphere still, (not scenery) Willie_BP_C_2147481961.Threat Detector still, (not scenery) )
[   30.195] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147481938.Sphere still, (not scenery) AI_BP_C_2147481928.Sphere still, (not scenery) Willie_BP_C_2147481961.Threat Detector still, (not scenery) )
[   30.557] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147481938.Sphere still, (not scenery) AI_BP_C_2147481928.Sphere still, (not scenery) Willie_BP_C_2147481961.Threat Detector still, (not scenery) )
[   30.918] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147481938.Sphere still, (not scenery) AI_BP_C_2147481928.Sphere still, (not scenery) Willie_BP_C_2147481961.Threat Detector still, (not scenery) )
[   31.279] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147481938.Sphere still, (not scenery) AI_BP_C_2147481928.Sphere still, (not scenery) Willie_BP_C_2147481961.Threat Detector still, (not scenery) )
[   31.640] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147481938.Sphere still, (not scenery) AI_BP_C_2147481928.Sphere still, (not scenery) Willie_BP_C_2147481961.Threat Detector still, (not scenery) )
[   32.001] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147481938.Sphere still, (not scenery) AI_BP_C_2147481928.Sphere still, (not scenery) Willie_BP_C_2147481961.Threat Detector still, (not scenery) )
[   32.363] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147481938.Sphere still, (not scenery) AI_BP_C_2147481928.Sphere still, (not scenery) Willie_BP_C_2147481961.Threat Detector still, (not scenery) )
[   32.723] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_16.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147481938.Sphere still, (not scenery) AI_BP_C_2147481928.Sphere still, (not scenery) Willie_BP_C_2147481961.Threat Detector still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   28.139] [t34116] Script: 20 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:39:28.532 UTC)
[   28.139] [t34116] Script: 20 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:39:28.533 UTC)
[   28.361] [t34116] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[   28.597] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (1)
[   28.972] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (2)
[   29.333] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   29.708] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   30.083] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   30.444] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   30.805] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   31.167] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   31.528] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   31.889] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   32.250] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   32.611] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   28.181] [t34116] Script: fake hand 0 to the foe's head: grab point 1.3 cm from where it should be, 0.4 cm from its collision, shift (28, 60, -1) cm, player at (482, 958), foe bone at (526, 961, 155)
[   28.181] [t34116] Script: fake hand 1 to the foe's head: grab point 1.1 cm from where it should be, 1.9 cm from its collision, shift (-6, 22, 23) cm, player at (482, 958), foe bone at (535, 976, 156)
[   28.292] [t34116] Script: fake hand 0 to the foe's head: grab point 1.2 cm from where it should be, 1.6 cm from its collision, shift (28, 62, -3) cm, player at (482, 958), foe bone at (527, 960, 155)
[   28.292] [t34116] Script: fake hand 1 to the foe's head: grab point 0.9 cm from where it should be, 1.4 cm from its collision, shift (-4, 21, 22) cm, player at (482, 958), foe bone at (536, 976, 156)
```
- EXPECT FAIL:
```
[   33.458] [t34116] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_strong (pass, pass 7 fail 0, spawn 1010 708, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   55.428] [t34116] Grab: left grip on Willie_BP_C_2147481031.CharacterMesh0 bone Head (10.9 cm from the hand), a body: handed to the game's latch
[   55.429] [t34116] Grab: right grip on Willie_BP_C_2147481031.CharacterMesh0 bone Head (6.6 cm from the hand), a body: handed to the game's latch
[   55.432] [t34116] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   55.432] [t34116] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   55.219] [t34116] Script: 47 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:39:55.612 UTC)
[   55.219] [t34116] Script: 47 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:39:55.612 UTC)
[   55.441] [t34116] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   55.441] [t34116] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   55.261] [t34116] Script: fake hand 0 to the foe's head: grab point 2.2 cm from where it should be, 0.1 cm from its collision, shift (58, -68, 3) cm, player at (1010, 708), foe bone at (1013, 675, 134)
[   55.261] [t34116] Script: fake hand 1 to the foe's head: grab point 1.9 cm from where it should be, 2.7 cm from its collision, shift (36, -11, 0) cm, player at (1010, 708), foe bone at (1016, 658, 134)
[   55.372] [t34116] Script: fake hand 0 to the foe's head: grab point 1.4 cm from where it should be, 2.2 cm from its collision, shift (57, -68, -2) cm, player at (1010, 708), foe bone at (1014, 676, 127)
[   55.372] [t34116] Script: fake hand 1 to the foe's head: grab point 2.7 cm from where it should be, 2.6 cm from its collision, shift (37, -11, -7) cm, player at (1010, 708), foe bone at (1017, 658, 126)
```
- EXPECT FAIL: none

### two_hand_head_70 (FAIL, pass 3 fail 5, spawn 482 958, fps 72)
- grabbed both: no (none)
- hand latches (Grab ... bone): none
- player_hold put-backs: 0
- "nothing to grab" lines:
```
[   75.432] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) Willie_BP_C_2147479923.CollisionCylinder still, (not scenery) )
[   75.433] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) Willie_BP_C_2147479923.CollisionCylinder still, (not scenery) )
[   75.793] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) Willie_BP_C_2147479923.CollisionCylinder still, (not scenery) )
[   75.794] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) Willie_BP_C_2147479923.Threat Detector still, (not scenery) Willie_BP_C_2147479923.CollisionCylinder still, (not scenery) )
[   76.155] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) )
[   76.155] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) )
[   76.516] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) )
[   76.530] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) )
[   76.891] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) )
[   76.905] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) )
[   77.252] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) )
[   77.266] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) )
[   77.613] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) )
[   77.641] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) Willie_BP_C_2147479923.Threat Detector still, (not scenery) )
[   77.974] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) )
[   78.016] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) Willie_BP_C_2147479923.Threat Detector still, (not scenery) )
[   78.349] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) )
[   78.377] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) Willie_BP_C_2147479923.Threat Detector still, (not scenery) )
[   78.724] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) )
[   78.752] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) Willie_BP_C_2147479923.Threat Detector still, (not scenery) )
[   79.085] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) )
[   79.113] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) )
[   79.460] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) )
[   79.474] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) )
[   79.836] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) Willie_BP_C_2147479923.CollisionCylinder still, (not scenery) )
[   79.849] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479908.Sphere still, (not scenery) AI_BP_C_2147479891.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   75.210] [t34116] Script: 67 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:40:15.603 UTC)
[   75.210] [t34116] Script: 67 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:40:15.603 UTC)
[   75.681] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   75.682] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   76.043] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   76.043] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   76.404] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   76.418] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   76.779] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   76.793] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   77.140] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   77.154] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   77.501] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   77.529] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   77.862] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   77.904] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   78.237] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   78.265] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   78.612] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   78.640] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   78.973] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   79.001] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   79.348] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   79.362] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   79.723] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
[   79.737] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   75.266] [t34116] Script: fake hand 0 to the foe's head: grab point 9.3 cm from where it should be, 17.0 cm from its collision, shift (56, -22, 23) cm, player at (482, 958), foe bone at (487, 914, 156)
[   75.266] [t34116] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 13.3 cm from its collision, shift (7, -4, 20) cm, player at (482, 958), foe bone at (504, 907, 156)
[   75.376] [t34116] Script: fake hand 0 to the foe's head: grab point 7.4 cm from where it should be, 7.4 cm from its collision, shift (56, -15, 22) cm, player at (482, 958), foe bone at (487, 914, 156)
[   75.376] [t34116] Script: fake hand 1 to the foe's head: grab point 0.0 cm from where it should be, 10.5 cm from its collision, shift (7, -3, 20) cm, player at (482, 958), foe bone at (503, 907, 156)
```
- EXPECT FAIL:
```
[   85.529] [t34116] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
[   85.529] [t34116] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### two_hand_head (FAIL, pass 4 fail 3, spawn 1010 708, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  111.451] [t34116] Grab: right grip on Willie_BP_C_2147478839.CharacterMesh0 bone Head (7.2 cm from the hand), a body: handed to the game's latch
[  111.453] [t34116] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- "nothing to grab" lines:
```
[  111.450] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147478839.CollisionCylinder still, (not scenery) AI_BP_C_2147478807.Sphere still, (not scenery) Willie_BP_C_2147478839.Threat Detector still, (not scenery) AI_BP_C_2147478824.Sphere still, (not scenery) )
[  111.811] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147478839.CollisionCylinder still, (not scenery) AI_BP_C_2147478807.Sphere still, (not scenery) Willie_BP_C_2147478839.Threat Detector still, (not scenery) AI_BP_C_2147478824.Sphere still, (not scenery) )
[  112.173] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147478839.CollisionCylinder still, (not scenery) AI_BP_C_2147478807.Sphere still, (not scenery) Willie_BP_C_2147478839.Threat Detector still, (not scenery) AI_BP_C_2147478824.Sphere still, (not scenery) )
[  112.547] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147478839.CollisionCylinder still, (not scenery) AI_BP_C_2147478807.Sphere still, (not scenery) Willie_BP_C_2147478839.Threat Detector still, (not scenery) AI_BP_C_2147478824.Sphere still, (not scenery) )
[  112.922] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147478839.CollisionCylinder still, (not scenery) AI_BP_C_2147478807.Sphere still, (not scenery) Willie_BP_C_2147478839.Threat Detector still, (not scenery) AI_BP_C_2147478824.Sphere still, (not scenery) )
[  113.284] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147478839.CollisionCylinder still, (not scenery) AI_BP_C_2147478807.Sphere still, (not scenery) Willie_BP_C_2147478839.Threat Detector still, (not scenery) AI_BP_C_2147478824.Sphere still, (not scenery) )
[  113.658] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478807.Sphere still, (not scenery) Willie_BP_C_2147478839.Threat Detector still, (not scenery) AI_BP_C_2147478824.Sphere still, (not scenery) )
[  114.019] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478807.Sphere still, (not scenery) Willie_BP_C_2147478839.Threat Detector still, (not scenery) AI_BP_C_2147478824.Sphere still, (not scenery) )
[  114.395] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478807.Sphere still, (not scenery) Willie_BP_C_2147478839.Threat Detector still, (not scenery) AI_BP_C_2147478824.Sphere still, (not scenery) )
[  114.755] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478807.Sphere still, (not scenery) Willie_BP_C_2147478839.Threat Detector still, (not scenery) AI_BP_C_2147478824.Sphere still, (not scenery) )
[  115.130] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478807.Sphere still, (not scenery) Willie_BP_C_2147478839.Threat Detector still, (not scenery) AI_BP_C_2147478824.Sphere still, (not scenery) )
[  115.491] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478807.Sphere still, (not scenery) Willie_BP_C_2147478839.Threat Detector still, (not scenery) AI_BP_C_2147478824.Sphere still, (not scenery) )
[  115.852] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478807.Sphere still, (not scenery) Willie_BP_C_2147478839.Threat Detector still, (not scenery) AI_BP_C_2147478824.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  111.227] [t34116] Script: 103 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:40:51.619 UTC)
[  111.227] [t34116] Script: 103 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:40:51.620 UTC)
[  111.463] [t34116] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[  111.699] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  112.060] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  112.435] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  112.810] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  113.171] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  113.546] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  113.907] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  114.282] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  114.643] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  115.018] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  115.379] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  115.741] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  111.282] [t34116] Script: fake hand 0 to the foe's head: grab point 8.4 cm from where it should be, 3.7 cm from its collision, shift (82, 13, -3) cm, player at (1010, 708), foe bone at (1048, 699, 138)
[  111.283] [t34116] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 4.1 cm from its collision, shift (38, 37, 4) cm, player at (1010, 708), foe bone at (1065, 694, 137)
[  111.394] [t34116] Script: fake hand 0 to the foe's head: grab point 4.7 cm from where it should be, 4.0 cm from its collision, shift (76, 5, 16) cm, player at (1010, 708), foe bone at (1048, 699, 138)
[  111.394] [t34116] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 2.8 cm from its collision, shift (38, 37, 4) cm, player at (1010, 708), foe bone at (1065, 694, 138)
```
- EXPECT FAIL:
```
[  116.560] [t34116] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_weak_b (FAIL, pass 3 fail 5, spawn 923 927, fps 72)
- grabbed both: no (none)
- hand latches (Grab ... bone): none
- player_hold put-backs: 0
- "nothing to grab" lines:
```
[  142.454] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) Willie_BP_C_2147477739.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) )
[  142.455] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) Willie_BP_C_2147477739.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) )
[  142.815] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) Willie_BP_C_2147477739.CollisionCylinder still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) )
[  142.816] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) Willie_BP_C_2147477739.CollisionCylinder still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) )
[  143.177] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) )
[  143.177] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) Willie_BP_C_2147477739.Threat Detector still, (not scenery) )
[  143.538] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) Willie_BP_C_2147477739.Threat Detector still, (not scenery) )
[  143.552] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) Willie_BP_C_2147477739.Threat Detector still, (not scenery) )
[  143.899] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) Willie_BP_C_2147477739.Threat Detector still, (not scenery) )
[  143.927] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) Willie_BP_C_2147477739.Threat Detector still, (not scenery) )
[  144.260] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) Willie_BP_C_2147477739.Threat Detector still, (not scenery) )
[  144.288] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) Willie_BP_C_2147477739.Threat Detector still, (not scenery) )
[  144.635] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) )
[  144.663] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) Willie_BP_C_2147477739.Threat Detector still, (not scenery) )
[  145.010] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) )
[  145.024] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) Willie_BP_C_2147477739.Threat Detector still, (not scenery) )
[  145.385] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) )
[  145.399] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) Willie_BP_C_2147477739.Threat Detector still, (not scenery) )
[  145.746] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[  145.774] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) Willie_BP_C_2147477739.Threat Detector still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) )
[  146.107] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[  146.149] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) )
[  146.482] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[  146.510] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) )
[  146.843] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) )
[  146.886] [t34116] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477724.Sphere still, (not scenery) AI_BP_C_2147477744.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_7.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  142.232] [t34116] Script: 134 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:41:22.624 UTC)
[  142.232] [t34116] Script: 134 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:41:22.625 UTC)
[  142.704] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  142.704] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  143.065] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  143.065] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  143.426] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  143.440] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  143.787] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  143.815] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  144.148] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  144.176] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  144.523] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  144.551] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  144.898] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  144.912] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  145.273] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  145.287] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  145.634] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  145.662] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  145.995] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  146.037] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  146.370] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  146.398] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  146.731] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
[  146.773] [t34116] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  142.273] [t34116] Script: fake hand 0 to the foe's head: grab point 3.9 cm from where it should be, 8.9 cm from its collision, shift (83, -43, -16) cm, player at (923, 927), foe bone at (962, 881, 115)
[  142.273] [t34116] Script: fake hand 1 to the foe's head: grab point 3.8 cm from where it should be, 3.1 cm from its collision, shift (57, -11, -7) cm, player at (923, 927), foe bone at (975, 869, 115)
[  142.384] [t34116] Script: fake hand 0 to the foe's head: grab point 4.2 cm from where it should be, 16.3 cm from its collision, shift (88, -39, -23) cm, player at (923, 927), foe bone at (963, 880, 100)
[  142.384] [t34116] Script: fake hand 1 to the foe's head: grab point 3.9 cm from where it should be, 11.8 cm from its collision, shift (58, -12, -22) cm, player at (923, 927), foe bone at (976, 868, 100)
```
- EXPECT FAIL:
```
[  152.537] [t34116] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
[  152.537] [t34116] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_strong_b (FAIL, pass 5 fail 3, spawn 722 442, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  174.455] [t34116] Grab: right grip on Willie_BP_C_2147476693.CharacterMesh0 bone Head (5.5 cm from the hand), a body: handed to the game's latch
[  174.457] [t34116] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- "nothing to grab" lines:
```
[  174.454] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147476678.Sphere still, (not scenery) Willie_BP_C_2147476693.Threat Detector still, (not scenery) Willie_BP_C_2147476693.CollisionCylinder still, (not scenery) AI_BP_C_2147476661.Sphere still, (not scenery) )
[  174.815] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147476678.Sphere still, (not scenery) Willie_BP_C_2147476693.Threat Detector still, (not scenery) Willie_BP_C_2147476693.CollisionCylinder still, (not scenery) AI_BP_C_2147476661.Sphere still, (not scenery) )
[  175.176] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147476678.Sphere still, (not scenery) AI_BP_C_2147476661.Sphere still, (not scenery) Willie_BP_C_2147476693.CollisionCylinder still, (not scenery) Willie_BP_C_2147476693.Threat Detector still, (not scenery) )
[  175.551] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147476678.Sphere still, (not scenery) AI_BP_C_2147476661.Sphere still, (not scenery) Willie_BP_C_2147476693.Threat Detector still, (not scenery) Willie_BP_C_2147476693.CollisionCylinder still, (not scenery) )
[  175.926] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147476678.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147476661.Sphere still, (not scenery) Willie_BP_C_2147476693.Threat Detector still, (not scenery) Willie_BP_C_2147476693.CollisionCylinder still, (not scenery) )
[  176.287] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147476678.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147476661.Sphere still, (not scenery) Willie_BP_C_2147476693.Threat Detector still, (not scenery) )
[  176.648] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147476661.Sphere still, (not scenery) )
[  177.023] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147476661.Sphere still, (not scenery) )
[  177.384] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147476661.Sphere still, (not scenery) )
[  177.745] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147476661.Sphere still, (not scenery) )
[  178.106] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147476661.Sphere still, (not scenery) )
[  178.481] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147476661.Sphere still, (not scenery) )
[  178.842] [t34116] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147476661.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  174.231] [t34116] Script: 166 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:41:54.624 UTC)
[  174.231] [t34116] Script: 166 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:41:54.624 UTC)
[  174.467] [t34116] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[  174.703] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  175.064] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  175.439] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  175.814] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  176.175] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  176.536] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  176.911] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  177.272] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  177.633] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  177.994] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  178.369] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  178.731] [t34116] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  174.272] [t34116] Script: fake hand 0 to the foe's head: grab point 6.7 cm from where it should be, 0.6 cm from its collision, shift (-25, 64, 8) cm, player at (722, 442), foe bone at (766, 466, 152)
[  174.272] [t34116] Script: fake hand 1 to the foe's head: grab point 2.5 cm from where it should be, 8.0 cm from its collision, shift (11, 1, 19) cm, player at (722, 442), foe bone at (761, 483, 152)
[  174.383] [t34116] Script: fake hand 0 to the foe's head: grab point 6.8 cm from where it should be, 3.4 cm from its collision, shift (-24, 58, 33) cm, player at (722, 442), foe bone at (770, 461, 147)
[  174.384] [t34116] Script: fake hand 1 to the foe's head: grab point 2.4 cm from where it should be, 0.0 cm from its collision, shift (16, -4, 14) cm, player at (722, 442), foe bone at (766, 478, 148)
```
- EXPECT FAIL:
```
[  179.564] [t34116] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
[  179.717] [t34116] EXPECT FAIL: foe_yields = 0 (is 1) - (rig) he is awake and not yielding before the twist
```

### two_hand_head_70_b (pass, pass 5 fail 0, spawn 433 708, fps 71.8)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  199.449] [t34116] Grab: left grip on Willie_BP_C_2147475589.CharacterMesh0 bone Head (14.6 cm from the hand), a body: handed to the game's latch
[  199.450] [t34116] Grab: right grip on Willie_BP_C_2147475589.CharacterMesh0 bone Head (3.9 cm from the hand), a body: handed to the game's latch
[  199.453] [t34116] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  199.453] [t34116] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 1, largest 3.8 cm
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  200.255] [t34116] Joints: Willie_BP_C_2147475589's neck snaps (quick twist: both wrists 40 deg in 0.60 s, his neck 35 deg from straight; health 91, Fallen 1 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 62)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  199.226] [t34116] Script: 191 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:42:19.619 UTC)
[  199.226] [t34116] Script: 191 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:42:19.619 UTC)
[  199.462] [t34116] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  199.462] [t34116] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  199.281] [t34116] Script: fake hand 0 to the foe's head: grab point 4.4 cm from where it should be, 0.0 cm from its collision, shift (61, 31, 23) cm, player at (433, 708), foe bone at (472, 680, 156)
[  199.281] [t34116] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 0.0 cm from its collision, shift (10, 11, 24) cm, player at (433, 708), foe bone at (489, 685, 156)
[  199.392] [t34116] Script: fake hand 0 to the foe's head: grab point 8.0 cm from where it should be, 0.0 cm from its collision, shift (55, 38, 28) cm, player at (433, 708), foe bone at (471, 679, 156)
[  199.392] [t34116] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 1.5 cm from its collision, shift (11, 12, 23) cm, player at (433, 708), foe bone at (488, 685, 156)
```
- EXPECT FAIL: none

### one_hand_wrench (pass, pass 4 fail 0, spawn 460 477, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  220.984] [t34116] Grab: right grip on Willie_BP_C_2147474434.CharacterMesh0 bone neck_02 (0.0 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

## run2

### quick_weak (FAIL, pass 4 fail 3, spawn 923 927, fps 72)
- grabbed both: no (left)
- hand latches (Grab ... bone):
```
[   28.936] [t06772] Grab: left grip on Willie_BP_C_2147482019.CharacterMesh0 bone Head (11.6 cm from the hand), a body: handed to the game's latch
[   28.938] [t06772] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- "nothing to grab" lines:
```
[   27.825] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) AI_BP_C_2147481996.Sphere still, (not scenery) Willie_BP_C_2147482019.CollisionCylinder still, (not scenery) AI_BP_C_2147481986.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   27.826] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481996.Sphere still, (not scenery) Willie_BP_C_2147482019.CollisionCylinder still, (not scenery) AI_BP_C_2147481986.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   28.186] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) AI_BP_C_2147481996.Sphere still, (not scenery) Willie_BP_C_2147482019.Threat Detector still, (not scenery) Willie_BP_C_2147482019.CollisionCylinder still, (not scenery) AI_BP_C_2147481986.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   28.187] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481996.Sphere still, (not scenery) Willie_BP_C_2147482019.CollisionCylinder still, (not scenery) AI_BP_C_2147481986.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   28.547] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481996.Sphere still, (not scenery) Willie_BP_C_2147482019.Threat Detector still, (not scenery) Willie_BP_C_2147482019.CollisionCylinder still, (not scenery) AI_BP_C_2147481986.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   28.561] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_15.Sphere still, (not scenery) AI_BP_C_2147481996.Sphere still, (not scenery) Willie_BP_C_2147482019.Threat Detector still, (not scenery) Willie_BP_C_2147482019.CollisionCylinder still, (not scenery) AI_BP_C_2147481986.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   28.922] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481996.Sphere still, (not scenery) Willie_BP_C_2147482019.Lock On Detector Beacon still, (not scenery) Willie_BP_C_2147482019.CharacterMesh0:upperarm_r sim, Willie_BP_C_2147482019.CollisionCylinder still, (not scenery) Willie_BP_C_2147482019.Threat Detector still, (not scenery) AI_BP_C_2147481986.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   29.298] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481986.Sphere still, (not scenery) AI_BP_C_2147481996.Sphere still, (not scenery) Willie_BP_C_2147482019.CollisionCylinder still, (not scenery) Willie_BP_C_2147482019.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   29.672] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481986.Sphere still, (not scenery) AI_BP_C_2147481996.Sphere still, (not scenery) Willie_BP_C_2147482019.Threat Detector still, (not scenery) Willie_BP_C_2147482019.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   30.033] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481996.Sphere still, (not scenery) AI_BP_C_2147481986.Sphere still, (not scenery) Willie_BP_C_2147482019.Threat Detector still, (not scenery) Willie_BP_C_2147482019.Lock On Detector Beacon still, (not scenery) Willie_BP_C_2147482019.CharacterMesh0:upperarm_r sim, Willie_BP_C_2147482019.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   30.394] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481986.Sphere still, (not scenery) AI_BP_C_2147481996.Sphere still, (not scenery) Willie_BP_C_2147482019.Threat Detector still, (not scenery) Willie_BP_C_2147482019.Lock On Detector Beacon still, (not scenery) Willie_BP_C_2147482019.CharacterMesh0:upperarm_r sim, Willie_BP_C_2147482019.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   30.755] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481986.Sphere still, (not scenery) AI_BP_C_2147481996.Sphere still, (not scenery) Willie_BP_C_2147482019.Threat Detector still, (not scenery) Willie_BP_C_2147482019.CharacterMesh0:upperarm_r sim, Willie_BP_C_2147482019.Lock On Detector Beacon still, (not scenery) Willie_BP_C_2147482019.CharacterMesh0:upperarm_r sim, Willie_BP_C_2147482019.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   31.116] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481986.Sphere still, (not scenery) AI_BP_C_2147481996.Sphere still, (not scenery) Willie_BP_C_2147482019.Threat Detector still, (not scenery) Willie_BP_C_2147482019.Lock On Detector Beacon still, (not scenery) Willie_BP_C_2147482019.CharacterMesh0:upperarm_r sim, Willie_BP_C_2147482019.CharacterMesh0:upperarm_r sim, Willie_BP_C_2147482019.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   31.491] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481986.Sphere still, (not scenery) AI_BP_C_2147481996.Sphere still, (not scenery) Willie_BP_C_2147482019.Threat Detector still, (not scenery) Willie_BP_C_2147482019.Lock On Detector Beacon still, (not scenery) Willie_BP_C_2147482019.CharacterMesh0:upperarm_r sim, Willie_BP_C_2147482019.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   31.853] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481986.Sphere still, (not scenery) AI_BP_C_2147481996.Sphere still, (not scenery) Willie_BP_C_2147482019.Threat Detector still, (not scenery) Willie_BP_C_2147482019.Lock On Detector Beacon still, (not scenery) Willie_BP_C_2147482019.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   32.227] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147481986.Sphere still, (not scenery) AI_BP_C_2147481996.Sphere still, (not scenery) Willie_BP_C_2147482019.Threat Detector still, (not scenery) Willie_BP_C_2147482019.Lock On Detector Beacon still, (not scenery) Willie_BP_C_2147482019.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   27.616] [t06772] Script: 20 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:43:21.361 UTC)
[   27.616] [t06772] Script: 20 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:43:21.361 UTC)
[   28.074] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   28.074] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   28.435] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   28.449] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   28.810] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   28.824] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   28.949] [t06772] Script: fake hand 0 holds something: stops following the foe's head (after 3 regrip(s))
[   29.185] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   29.560] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   29.921] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   30.282] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   30.643] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   31.004] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   31.379] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   31.740] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   32.116] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   27.658] [t06772] Script: fake hand 0 to the foe's head: grab point 3.3 cm from where it should be, 11.8 cm from its collision, shift (59, -23, 29) cm, player at (923, 927), foe bone at (925, 885, 156)
[   27.658] [t06772] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 7.7 cm from its collision, shift (10, -2, 20) cm, player at (923, 927), foe bone at (940, 876, 156)
[   27.768] [t06772] Script: fake hand 0 to the foe's head: grab point 13.8 cm from where it should be, 4.7 cm from its collision, shift (58, -20, 27) cm, player at (923, 927), foe bone at (925, 883, 158)
[   27.768] [t06772] Script: fake hand 1 to the foe's head: grab point 1.0 cm from where it should be, 9.3 cm from its collision, shift (10, -3, 20) cm, player at (923, 927), foe bone at (940, 875, 156)
```
- EXPECT FAIL:
```
[   32.935] [t06772] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
```

### quick_strong (FAIL, pass 6 fail 2, spawn 722 1001, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   55.847] [t06772] Grab: left grip on Willie_BP_C_2147480876.CharacterMesh0 bone spine_03 (15.5 cm from the hand), a body: handed to the game's latch
[   55.847] [t06772] Grab: right grip on Willie_BP_C_2147480876.CharacterMesh0 bone Head (2.1 cm from the hand), a body: handed to the game's latch
[   55.850] [t06772] Grab: left hand: the game latched bone spine_04 (the mod picked spine_03; neck only within the aimed-hand 10 cm)
[   55.850] [t06772] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- "nothing to grab" lines:
```
[   56.207] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) Willie_BP_C_2147480876.Threat Detector still, (not scenery) Willie_BP_C_2147480876.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480844.Sphere still, (not scenery) AI_BP_C_2147480861.Sphere still, (not scenery) )
[   56.568] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480844.Sphere still, (not scenery) AI_BP_C_2147480861.Sphere still, (not scenery) )
[   56.929] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480844.Sphere still, (not scenery) AI_BP_C_2147480861.Sphere still, (not scenery) )
[   57.290] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480844.Sphere still, (not scenery) AI_BP_C_2147480861.Sphere still, (not scenery) )
[   57.652] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) Willie_BP_C_2147480876.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480844.Sphere still, (not scenery) AI_BP_C_2147480861.Sphere still, (not scenery) )
[   58.027] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480844.Sphere still, (not scenery) AI_BP_C_2147480861.Sphere still, (not scenery) )
[   58.388] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) Willie_BP_C_2147480876.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480844.Sphere still, (not scenery) AI_BP_C_2147480861.Sphere still, (not scenery) )
[   58.763] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) Willie_BP_C_2147480876.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480844.Sphere still, (not scenery) AI_BP_C_2147480861.Sphere still, (not scenery) )
[   59.124] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) Willie_BP_C_2147480876.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480844.Sphere still, (not scenery) AI_BP_C_2147480861.Sphere still, (not scenery) )
[   59.499] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) Willie_BP_C_2147480876.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480844.Sphere still, (not scenery) AI_BP_C_2147480861.Sphere still, (not scenery) )
[   59.874] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) Willie_BP_C_2147480876.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480844.Sphere still, (not scenery) AI_BP_C_2147480861.Sphere still, (not scenery) )
[   60.235] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) Willie_BP_C_2147480876.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480844.Sphere still, (not scenery) AI_BP_C_2147480861.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   55.623] [t06772] Script: 48 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:43:49.368 UTC)
[   55.623] [t06772] Script: 48 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:43:49.368 UTC)
[   55.859] [t06772] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[   56.095] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (1)
[   56.456] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   56.818] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   57.179] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   57.540] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   57.915] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   58.276] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   58.651] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   59.012] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   59.387] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   59.762] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   60.123] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   55.679] [t06772] Script: fake hand 0 to the foe's head: grab point 5.1 cm from where it should be, 6.2 cm from its collision, shift (74, 20, 9) cm, player at (722, 1001), foe bone at (752, 983, 152)
[   55.679] [t06772] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 2.3 cm from its collision, shift (11, 16, 19) cm, player at (722, 1001), foe bone at (770, 984, 154)
[   55.790] [t06772] Script: fake hand 0 to the foe's head: grab point 7.5 cm from where it should be, 3.7 cm from its collision, shift (81, 37, -6) cm, player at (722, 1001), foe bone at (752, 983, 152)
[   55.790] [t06772] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 1.6 cm from its collision, shift (11, 16, 19) cm, player at (722, 1001), foe bone at (770, 983, 154)
```
- EXPECT FAIL:
```
[   60.957] [t06772] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### two_hand_head_70 (pass, pass 5 fail 0, spawn 923 927, fps 71.6)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   80.841] [t06772] Grab: left grip on Willie_BP_C_2147479821.CharacterMesh0 bone Head (3.6 cm from the hand), a body: handed to the game's latch
[   80.841] [t06772] Grab: right grip on Willie_BP_C_2147479821.CharacterMesh0 bone Head (3.4 cm from the hand), a body: handed to the game's latch
[   80.844] [t06772] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   80.844] [t06772] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   80.631] [t06772] Script: 73 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:44:14.376 UTC)
[   80.631] [t06772] Script: 73 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:44:14.376 UTC)
[   80.853] [t06772] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   80.853] [t06772] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   80.673] [t06772] Script: fake hand 0 to the foe's head: grab point 1.0 cm from where it should be, 0.8 cm from its collision, shift (73, -25, 3) cm, player at (923, 927), foe bone at (944, 880, 144)
[   80.673] [t06772] Script: fake hand 1 to the foe's head: grab point 1.5 cm from where it should be, 2.9 cm from its collision, shift (30, -4, 10) cm, player at (923, 927), foe bone at (959, 871, 144)
[   80.784] [t06772] Script: fake hand 0 to the foe's head: grab point 1.6 cm from where it should be, 6.0 cm from its collision, shift (74, -29, 2) cm, player at (923, 927), foe bone at (948, 880, 136)
[   80.784] [t06772] Script: fake hand 1 to the foe's head: grab point 3.9 cm from where it should be, 4.6 cm from its collision, shift (33, -4, 4) cm, player at (923, 927), foe bone at (963, 871, 136)
```
- EXPECT FAIL: none

### two_hand_head (FAIL, pass 3 fail 5, spawn 482 958, fps 72)
- grabbed both: no (none)
- hand latches (Grab ... bone): none
- player_hold put-backs: 0
- "nothing to grab" lines:
```
[  102.857] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478586.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) Willie_BP_C_2147478601.Threat Detector still, (not scenery) Willie_BP_C_2147478601.CollisionCylinder still, (not scenery) )
[  102.858] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478586.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) Willie_BP_C_2147478601.Threat Detector still, (not scenery) Willie_BP_C_2147478601.CollisionCylinder still, (not scenery) )
[  103.218] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478586.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) Willie_BP_C_2147478601.Threat Detector still, (not scenery) )
[  103.219] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478586.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) Willie_BP_C_2147478601.Threat Detector still, (not scenery) )
[  103.593] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478586.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) Willie_BP_C_2147478601.Threat Detector still, (not scenery) )
[  103.594] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478586.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) Willie_BP_C_2147478601.Threat Detector still, (not scenery) )
[  103.954] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478586.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) Willie_BP_C_2147478601.Threat Detector still, (not scenery) )
[  103.955] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478586.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) Willie_BP_C_2147478601.Threat Detector still, (not scenery) )
[  104.330] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478586.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) Willie_BP_C_2147478601.Threat Detector still, (not scenery) )
[  104.330] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478586.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) Willie_BP_C_2147478601.Threat Detector still, (not scenery) )
[  104.690] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478586.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) Willie_BP_C_2147478601.Threat Detector still, (not scenery) )
[  104.704] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478586.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) Willie_BP_C_2147478601.Threat Detector still, (not scenery) )
[  105.065] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478586.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) )
[  105.079] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478586.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) )
[  105.441] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478586.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) )
[  105.441] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) )
[  105.801] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) )
[  105.802] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) )
[  106.163] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) )
[  106.177] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) )
[  106.538] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) )
[  106.552] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) )
[  106.899] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) )
[  106.926] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) )
[  107.260] [t06772] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) )
[  107.288] [t06772] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147478569.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  102.648] [t06772] Script: 95 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:44:36.393 UTC)
[  102.648] [t06772] Script: 95 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:44:36.393 UTC)
[  103.106] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  103.106] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  103.481] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  103.481] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  103.842] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  103.842] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  104.217] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  104.217] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  104.579] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  104.592] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  104.954] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  104.967] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  105.328] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  105.329] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  105.690] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  105.690] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  106.051] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  106.065] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  106.426] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  106.440] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  106.787] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  106.815] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  107.148] [t06772] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
[  107.176] [t06772] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  102.690] [t06772] Script: fake hand 0 to the foe's head: grab point 4.8 cm from where it should be, 9.2 cm from its collision, shift (21, 55, 29) cm, player at (481, 958), foe bone at (521, 960, 156)
[  102.690] [t06772] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 4.0 cm from its collision, shift (1, 9, 20) cm, player at (481, 958), foe bone at (531, 975, 156)
[  102.801] [t06772] Script: fake hand 0 to the foe's head: grab point 0.7 cm from where it should be, 8.8 cm from its collision, shift (19, 56, 24) cm, player at (481, 958), foe bone at (518, 960, 155)
[  102.801] [t06772] Script: fake hand 1 to the foe's head: grab point 1.1 cm from where it should be, 7.4 cm from its collision, shift (-2, 9, 20) cm, player at (481, 958), foe bone at (527, 975, 155)
```
- EXPECT FAIL:
```
[  112.954] [t06772] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
[  112.954] [t06772] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_weak_b (pass, pass 5 fail 0, spawn 722 442, fps 71.5)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  138.867] [t06772] Grab: left grip on Willie_BP_C_2147477554.CharacterMesh0 bone Head (3.0 cm from the hand), a body: handed to the game's latch
[  138.867] [t06772] Grab: right grip on Willie_BP_C_2147477554.CharacterMesh0 bone Head (3.4 cm from the hand), a body: handed to the game's latch
[  138.870] [t06772] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  138.870] [t06772] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  139.396] [t06772] Joints: Willie_BP_C_2147477554's neck snaps (quick twist: both wrists 50 deg in 0.51 s, his neck 14 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 59)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  138.644] [t06772] Script: 131 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:45:12.389 UTC)
[  138.644] [t06772] Script: 131 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:45:12.389 UTC)
[  138.880] [t06772] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  138.880] [t06772] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  138.699] [t06772] Script: fake hand 0 to the foe's head: grab point 10.5 cm from where it should be, 2.1 cm from its collision, shift (-39, -82, 17) cm, player at (722, 443), foe bone at (689, 422, 158)
[  138.699] [t06772] Script: fake hand 1 to the foe's head: grab point 3.2 cm from where it should be, 1.2 cm from its collision, shift (-4, -48, 22) cm, player at (722, 443), foe bone at (673, 416, 158)
[  138.810] [t06772] Script: fake hand 0 to the foe's head: grab point 12.3 cm from where it should be, 3.4 cm from its collision, shift (-51, -66, 25) cm, player at (722, 442), foe bone at (689, 423, 154)
[  138.810] [t06772] Script: fake hand 1 to the foe's head: grab point 7.5 cm from where it should be, 0.2 cm from its collision, shift (-9, -57, 22) cm, player at (722, 442), foe bone at (671, 421, 154)
```
- EXPECT FAIL: none

### quick_strong_b (pass, pass 7 fail 0, spawn 945 490, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  159.908] [t06772] Grab: left grip on Willie_BP_C_2147476084.CharacterMesh0 bone Head (0.4 cm from the hand), a body: handed to the game's latch
[  159.909] [t06772] Grab: right grip on Willie_BP_C_2147476084.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  159.911] [t06772] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  159.911] [t06772] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  159.685] [t06772] Script: 152 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:45:33.430 UTC)
[  159.685] [t06772] Script: 152 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:45:33.430 UTC)
[  159.921] [t06772] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  159.921] [t06772] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  159.740] [t06772] Script: fake hand 0 to the foe's head: grab point 3.0 cm from where it should be, 0.0 cm from its collision, shift (44, -49, 12) cm, player at (945, 490), foe bone at (921, 453, 156)
[  159.740] [t06772] Script: fake hand 1 to the foe's head: grab point 0.7 cm from where it should be, 0.0 cm from its collision, shift (2, -5, 22) cm, player at (945, 490), foe bone at (930, 437, 156)
[  159.851] [t06772] Script: fake hand 0 to the foe's head: grab point 2.4 cm from where it should be, 0.3 cm from its collision, shift (46, -47, 12) cm, player at (945, 490), foe bone at (921, 453, 156)
[  159.851] [t06772] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 1.2 cm from its collision, shift (2, -5, 22) cm, player at (945, 490), foe bone at (930, 437, 156)
```
- EXPECT FAIL: none

### two_hand_head_70_b (pass, pass 5 fail 0, spawn 433 708, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  179.956] [t06772] Grab: left grip on Willie_BP_C_2147475015.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  179.957] [t06772] Grab: right grip on Willie_BP_C_2147475015.CharacterMesh0 bone Head (3.5 cm from the hand), a body: handed to the game's latch
[  179.960] [t06772] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  179.960] [t06772] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  181.277] [t06772] Joints: Willie_BP_C_2147475015's neck snaps (quick twist: both wrists 40 deg in 0.60 s, his neck 40 deg from straight; health 73, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 30)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  179.734] [t06772] Script: 172 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:45:53.479 UTC)
[  179.734] [t06772] Script: 172 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:45:53.479 UTC)
[  179.970] [t06772] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  179.970] [t06772] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  179.789] [t06772] Script: fake hand 0 to the foe's head: grab point 5.9 cm from where it should be, 7.5 cm from its collision, shift (-18, 67, 18) cm, player at (433, 708), foe bone at (458, 746, 156)
[  179.789] [t06772] Script: fake hand 1 to the foe's head: grab point 2.9 cm from where it should be, 6.4 cm from its collision, shift (-8, 18, 20) cm, player at (433, 708), foe bone at (456, 764, 155)
[  179.900] [t06772] Script: fake hand 0 to the foe's head: grab point 1.2 cm from where it should be, 1.1 cm from its collision, shift (-30, 69, 13) cm, player at (433, 708), foe bone at (453, 750, 154)
[  179.900] [t06772] Script: fake hand 1 to the foe's head: grab point 2.1 cm from where it should be, 4.9 cm from its collision, shift (-14, 22, 18) cm, player at (433, 708), foe bone at (451, 767, 154)
```
- EXPECT FAIL: none

### one_hand_wrench (pass, pass 4 fail 0, spawn 482 958, fps 70.9)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  200.456] [t06772] Grab: right grip on Willie_BP_C_2147473913.CharacterMesh0 bone neck_02 (0.0 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

## run3

### quick_weak (pass, pass 5 fail 0, spawn 460 477, fps 71.7)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   27.753] [t51472] Grab: right grip on Willie_BP_C_2147481923.CharacterMesh0 bone Head (10.1 cm from the hand), a body: handed to the game's latch
[   28.489] [t51472] Grab: left grip on Willie_BP_C_2147481923.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   27.755] [t51472] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   28.491] [t51472] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- "nothing to grab" lines:
```
[   27.752] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147481900.Sphere still, (not scenery) Willie_BP_C_2147481923.CollisionCylinder still, (not scenery) AI_BP_C_2147481890.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) )
[   28.113] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147481900.Sphere still, (not scenery) Willie_BP_C_2147481923.Threat Detector still, (not scenery) Willie_BP_C_2147481923.CollisionCylinder still, (not scenery) AI_BP_C_2147481890.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines:
```
[   28.906] [t51472] Joints: Willie_BP_C_2147481923's neck snaps (quick twist: both wrists 50 deg in 0.40 s, his neck -8 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 76)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   27.530] [t51472] Script: 20 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:46:54.077 UTC)
[   27.530] [t51472] Script: 20 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:46:54.077 UTC)
[   27.766] [t51472] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[   28.001] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   28.376] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   28.501] [t51472] Script: fake hand 0 holds something: stops following the foe's head (after 2 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   27.585] [t51472] Script: fake hand 0 to the foe's head: grab point 1.5 cm from where it should be, 0.0 cm from its collision, shift (-57, 22, 26) cm, player at (460, 477), foe bone at (458, 524, 156)
[   27.585] [t51472] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 1.2 cm from its collision, shift (-9, 6, 20) cm, player at (460, 477), foe bone at (444, 533, 156)
[   27.696] [t51472] Script: fake hand 0 to the foe's head: grab point 13.6 cm from where it should be, 7.5 cm from its collision, shift (-56, 23, 29) cm, player at (460, 477), foe bone at (459, 524, 144)
[   27.696] [t51472] Script: fake hand 1 to the foe's head: grab point 12.2 cm from where it should be, 7.1 cm from its collision, shift (-9, 6, 20) cm, player at (460, 477), foe bone at (444, 533, 144)
```
- EXPECT FAIL: none

### quick_strong (FAIL, pass 5 fail 4, spawn 433 708, fps 72)
- grabbed both: no (left)
- hand latches (Grab ... bone):
```
[   50.951] [t51472] Grab: left grip on Willie_BP_C_2147480528.CharacterMesh0 bone upperarm_r (16.3 cm from the hand), a body: handed to the game's latch
[   50.954] [t51472] Grab: left hand: the game latched bone upperarm_r (the mod picked upperarm_r; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 1, largest 4.0 cm
- "nothing to grab" lines:
```
[   48.743] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) Willie_BP_C_2147480528.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   48.744] [t51472] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) Willie_BP_C_2147480528.CollisionCylinder still, (not scenery) Willie_BP_C_2147480528.Threat Detector still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   49.118] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   49.118] [t51472] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   49.493] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   49.494] [t51472] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   49.854] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   49.855] [t51472] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   50.215] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   50.229] [t51472] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   50.576] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) Willie_BP_C_2147480528.Threat Detector still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   50.604] [t51472] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) Willie_BP_C_2147480528.Threat Detector still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   50.979] [t51472] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) Willie_BP_C_2147480528.Threat Detector still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   51.326] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) Willie_BP_C_2147480528.Threat Detector still, (not scenery) Willie_BP_C_2147480528.CollisionCylinder still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   51.354] [t51472] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) Willie_BP_C_2147480528.Threat Detector still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   51.687] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) Willie_BP_C_2147480528.Threat Detector still, (not scenery) Willie_BP_C_2147480528.CollisionCylinder still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   51.729] [t51472] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) Willie_BP_C_2147480528.Threat Detector still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   52.049] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) Willie_BP_C_2147480528.Threat Detector still, (not scenery) Willie_BP_C_2147480528.CollisionCylinder still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   52.104] [t51472] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) Willie_BP_C_2147480528.Threat Detector still, (not scenery) Willie_BP_C_2147480528.CollisionCylinder still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   52.423] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) Willie_BP_C_2147480528.Threat Detector still, (not scenery) Willie_BP_C_2147480528.CollisionCylinder still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   52.466] [t51472] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) Willie_BP_C_2147480528.Threat Detector still, (not scenery) Willie_BP_C_2147480528.CollisionCylinder still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   52.799] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   52.840] [t51472] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) Willie_BP_C_2147480528.Threat Detector still, (not scenery) Willie_BP_C_2147480528.CollisionCylinder still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   53.174] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   53.215] [t51472] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147480513.Sphere still, (not scenery) Willie_BP_C_2147480528.CollisionCylinder still, (not scenery) Willie_BP_C_2147480528.Threat Detector still, (not scenery) AI_BP_C_2147480496.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   48.534] [t51472] Script: 41 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:47:15.081 UTC)
[   48.534] [t51472] Script: 41 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:47:15.081 UTC)
[   49.006] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   49.006] [t51472] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   49.381] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   49.381] [t51472] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   49.742] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   49.742] [t51472] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   50.103] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   50.118] [t51472] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   50.464] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   50.492] [t51472] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   50.839] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   50.867] [t51472] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   51.214] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (7)
[   51.242] [t51472] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   51.575] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   51.617] [t51472] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   51.936] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   51.992] [t51472] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   52.311] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   52.353] [t51472] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   52.686] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   52.728] [t51472] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   53.061] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
[   53.103] [t51472] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   48.575] [t51472] Script: fake hand 0 to the foe's head: grab point 11.1 cm from where it should be, 11.1 cm from its collision, shift (21, 71, -6) cm, player at (433, 708), foe bone at (442, 695, 150)
[   48.576] [t51472] Script: fake hand 1 to the foe's head: grab point 6.2 cm from where it should be, 0.0 cm from its collision, shift (-11, 20, 21) cm, player at (433, 708), foe bone at (460, 699, 151)
[   48.687] [t51472] Script: fake hand 0 to the foe's head: grab point 11.8 cm from where it should be, 8.0 cm from its collision, shift (23, 74, -7) cm, player at (433, 708), foe bone at (428, 707, 131)
[   48.687] [t51472] Script: fake hand 1 to the foe's head: grab point 11.0 cm from where it should be, 12.4 cm from its collision, shift (-26, 31, 2) cm, player at (433, 708), foe bone at (445, 712, 131)
```
- EXPECT FAIL:
```
[   58.839] [t51472] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
[   58.840] [t51472] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### two_hand_head_70 (FAIL, pass 4 fail 3, spawn 433 708, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[   78.732] [t51472] Grab: right grip on Willie_BP_C_2147479425.CharacterMesh0 bone Head (2.1 cm from the hand), a body: handed to the game's latch
[   78.735] [t51472] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- "nothing to grab" lines:
```
[   78.731] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479410.Sphere still, (not scenery) AI_BP_C_2147479430.Sphere still, (not scenery) Willie_BP_C_2147479425.Threat Detector still, (not scenery) )
[   79.093] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479410.Sphere still, (not scenery) AI_BP_C_2147479430.Sphere still, (not scenery) Willie_BP_C_2147479425.Threat Detector still, (not scenery) Willie_BP_C_2147479425.CollisionCylinder still, (not scenery) )
[   79.467] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479410.Sphere still, (not scenery) AI_BP_C_2147479430.Sphere still, (not scenery) Willie_BP_C_2147479425.Threat Detector still, (not scenery) Willie_BP_C_2147479425.CollisionCylinder still, (not scenery) )
[   79.828] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479410.Sphere still, (not scenery) AI_BP_C_2147479430.Sphere still, (not scenery) Willie_BP_C_2147479425.Threat Detector still, (not scenery) )
[   80.190] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479410.Sphere still, (not scenery) AI_BP_C_2147479430.Sphere still, (not scenery) Willie_BP_C_2147479425.Threat Detector still, (not scenery) )
[   80.565] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479410.Sphere still, (not scenery) AI_BP_C_2147479430.Sphere still, (not scenery) Willie_BP_C_2147479425.Threat Detector still, (not scenery) )
[   80.926] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479410.Sphere still, (not scenery) AI_BP_C_2147479430.Sphere still, (not scenery) Willie_BP_C_2147479425.Threat Detector still, (not scenery) )
[   81.287] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479410.Sphere still, (not scenery) AI_BP_C_2147479430.Sphere still, (not scenery) Willie_BP_C_2147479425.Threat Detector still, (not scenery) )
[   81.648] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479410.Sphere still, (not scenery) AI_BP_C_2147479430.Sphere still, (not scenery) Willie_BP_C_2147479425.Threat Detector still, (not scenery) )
[   82.023] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479410.Sphere still, (not scenery) AI_BP_C_2147479430.Sphere still, (not scenery) Willie_BP_C_2147479425.Threat Detector still, (not scenery) )
[   82.384] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479410.Sphere still, (not scenery) AI_BP_C_2147479430.Sphere still, (not scenery) Willie_BP_C_2147479425.Threat Detector still, (not scenery) )
[   82.759] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479410.Sphere still, (not scenery) AI_BP_C_2147479430.Sphere still, (not scenery) Willie_BP_C_2147479425.Threat Detector still, (not scenery) )
[   83.120] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147479410.Sphere still, (not scenery) AI_BP_C_2147479430.Sphere still, (not scenery) Willie_BP_C_2147479425.Threat Detector still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   78.509] [t51472] Script: 71 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:47:45.056 UTC)
[   78.509] [t51472] Script: 71 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:47:45.056 UTC)
[   78.745] [t51472] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[   78.980] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   79.355] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   79.717] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   80.078] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   80.453] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   80.814] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   81.175] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   81.536] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   81.911] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   82.272] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   82.647] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   83.008] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   78.564] [t51472] Script: fake hand 0 to the foe's head: grab point 1.1 cm from where it should be, 14.2 cm from its collision, shift (-85, 46, 6) cm, player at (433, 708), foe bone at (425, 737, 134)
[   78.564] [t51472] Script: fake hand 1 to the foe's head: grab point 1.6 cm from where it should be, 13.2 cm from its collision, shift (-57, 7, 5) cm, player at (433, 708), foe bone at (423, 754, 135)
[   78.675] [t51472] Script: fake hand 0 to the foe's head: grab point 10.6 cm from where it should be, 9.0 cm from its collision, shift (-81, 50, 10) cm, player at (433, 708), foe bone at (434, 737, 139)
[   78.675] [t51472] Script: fake hand 1 to the foe's head: grab point 6.5 cm from where it should be, 1.3 cm from its collision, shift (-53, 7, 5) cm, player at (433, 708), foe bone at (431, 754, 139)
```
- EXPECT FAIL:
```
[   83.842] [t51472] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### two_hand_head (pass, pass 5 fail 0, spawn 1010 708, fps 71.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  108.743] [t51472] Grab: left grip on Willie_BP_C_2147478303.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  108.744] [t51472] Grab: right grip on Willie_BP_C_2147478303.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  108.746] [t51472] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  108.746] [t51472] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  110.077] [t51472] Joints: Willie_BP_C_2147478303's neck snaps (quick twist: both wrists 50 deg in 0.60 s, his neck 27 deg from straight; health 73, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 29)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  108.534] [t51472] Script: 101 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:48:15.081 UTC)
[  108.534] [t51472] Script: 101 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:48:15.081 UTC)
[  108.756] [t51472] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  108.756] [t51472] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  108.575] [t51472] Script: fake hand 0 to the foe's head: grab point 1.3 cm from where it should be, 0.0 cm from its collision, shift (69, -11, 19) cm, player at (1010, 708), foe bone at (1023, 666, 158)
[  108.575] [t51472] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 0.0 cm from its collision, shift (11, -0, 22) cm, player at (1010, 708), foe bone at (1040, 661, 157)
[  108.686] [t51472] Script: fake hand 0 to the foe's head: grab point 1.3 cm from where it should be, 0.0 cm from its collision, shift (67, -11, 18) cm, player at (1010, 708), foe bone at (1023, 666, 158)
[  108.686] [t51472] Script: fake hand 1 to the foe's head: grab point 0.6 cm from where it should be, 0.0 cm from its collision, shift (11, 1, 22) cm, player at (1010, 708), foe bone at (1040, 661, 157)
```
- EXPECT FAIL: none

### quick_weak_b (FAIL, pass 4 fail 3, spawn 945 490, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  131.862] [t51472] Grab: right grip on Willie_BP_C_2147477103.CharacterMesh0 bone neck_02 (11.6 cm from the hand), a body: handed to the game's latch
[  132.223] [t51472] Grab: right grip on Willie_BP_C_2147477103.CharacterMesh0 bone Head (1.7 cm from the hand), a body: handed to the game's latch
[  132.226] [t51472] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- "nothing to grab" lines:
```
[  130.750] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477088.Sphere still, (not scenery) AI_BP_C_2147477071.Sphere still, (not scenery) Willie_BP_C_2147477103.CollisionCylinder still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) )
[  130.751] [t51472] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477088.Sphere still, (not scenery) AI_BP_C_2147477071.Sphere still, (not scenery) Willie_BP_C_2147477103.CollisionCylinder still, (not scenery) )
[  131.125] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477088.Sphere still, (not scenery) AI_BP_C_2147477071.Sphere still, (not scenery) Willie_BP_C_2147477103.CollisionCylinder still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) )
[  131.126] [t51472] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477088.Sphere still, (not scenery) AI_BP_C_2147477071.Sphere still, (not scenery) Willie_BP_C_2147477103.CollisionCylinder still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) )
[  131.486] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477088.Sphere still, (not scenery) AI_BP_C_2147477071.Sphere still, (not scenery) Willie_BP_C_2147477103.CollisionCylinder still, (not scenery) Willie_BP_C_2147477103.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) )
[  131.487] [t51472] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477088.Sphere still, (not scenery) AI_BP_C_2147477071.Sphere still, (not scenery) Willie_BP_C_2147477103.CollisionCylinder still, (not scenery) Willie_BP_C_2147477103.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_18.Sphere still, (not scenery) )
[  131.861] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477088.Sphere still, (not scenery) AI_BP_C_2147477071.Sphere still, (not scenery) )
[  132.222] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477071.Sphere still, (not scenery) )
[  132.584] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477071.Sphere still, (not scenery) )
[  132.959] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477071.Sphere still, (not scenery) )
[  133.320] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477071.Sphere still, (not scenery) )
[  133.694] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477071.Sphere still, (not scenery) )
[  134.069] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477071.Sphere still, (not scenery) )
[  134.431] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477071.Sphere still, (not scenery) )
[  134.792] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477071.Sphere still, (not scenery) )
[  135.153] [t51472] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477071.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  130.527] [t51472] Script: 123 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:48:37.074 UTC)
[  130.528] [t51472] Script: 123 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:48:37.074 UTC)
[  131.013] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  131.013] [t51472] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  131.374] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  131.374] [t51472] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  131.749] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  131.749] [t51472] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  132.110] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  132.111] [t51472] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (4)
[  132.236] [t51472] Script: fake hand 1 holds something: stops following the foe's head (after 4 regrip(s))
[  132.471] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  132.846] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  133.208] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  133.583] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  133.958] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  134.319] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  134.680] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  135.041] [t51472] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  130.583] [t51472] Script: fake hand 0 to the foe's head: grab point 3.3 cm from where it should be, 11.3 cm from its collision, shift (-18, -79, 21) cm, player at (945, 490), foe bone at (909, 485, 157)
[  130.583] [t51472] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 8.7 cm from its collision, shift (4, -15, 22) cm, player at (945, 490), foe bone at (899, 471, 157)
[  130.694] [t51472] Script: fake hand 0 to the foe's head: grab point 27.5 cm from where it should be, 22.6 cm from its collision, shift (-17, -68, 24) cm, player at (945, 490), foe bone at (914, 473, 126)
[  130.694] [t51472] Script: fake hand 1 to the foe's head: grab point 32.2 cm from where it should be, 24.4 cm from its collision, shift (7, -18, 21) cm, player at (945, 490), foe bone at (903, 459, 125)
```
- EXPECT FAIL:
```
[  137.236] [t51472] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_strong_b (pass, pass 7 fail 0, spawn 722 442, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  159.753] [t51472] Grab: left grip on Willie_BP_C_2147476046.CharacterMesh0 bone Head (1.4 cm from the hand), a body: handed to the game's latch
[  159.753] [t51472] Grab: right grip on Willie_BP_C_2147476046.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  159.756] [t51472] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  159.756] [t51472] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  159.530] [t51472] Script: 152 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:49:06.077 UTC)
[  159.530] [t51472] Script: 152 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:49:06.077 UTC)
[  159.766] [t51472] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  159.766] [t51472] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  159.585] [t51472] Script: fake hand 0 to the foe's head: grab point 5.7 cm from where it should be, 1.3 cm from its collision, shift (-6, -70, 7) cm, player at (722, 442), foe bone at (678, 427, 156)
[  159.585] [t51472] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 0.0 cm from its collision, shift (-7, -13, 19) cm, player at (722, 442), foe bone at (672, 410, 156)
[  159.696] [t51472] Script: fake hand 0 to the foe's head: grab point 5.1 cm from where it should be, 0.0 cm from its collision, shift (-7, -68, 11) cm, player at (722, 442), foe bone at (685, 432, 153)
[  159.697] [t51472] Script: fake hand 1 to the foe's head: grab point 9.0 cm from where it should be, 1.8 cm from its collision, shift (-6, -12, 19) cm, player at (722, 442), foe bone at (679, 415, 154)
```
- EXPECT FAIL: none

### two_hand_head_70_b (pass, pass 5 fail 0, spawn 433 708, fps 71.8)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  179.752] [t51472] Grab: left grip on Willie_BP_C_2147474699.CharacterMesh0 bone Head (14.5 cm from the hand), a body: handed to the game's latch
[  179.752] [t51472] Grab: right grip on Willie_BP_C_2147474699.CharacterMesh0 bone Head (3.7 cm from the hand), a body: handed to the game's latch
[  179.755] [t51472] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  179.755] [t51472] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  180.961] [t51472] Joints: Willie_BP_C_2147474699's neck snaps (quick twist: both wrists 50 deg in 0.60 s, his neck 35 deg from straight; health 65, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 30)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  179.529] [t51472] Script: 172 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (07:49:26.076 UTC)
[  179.529] [t51472] Script: 172 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (07:49:26.076 UTC)
[  179.765] [t51472] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  179.765] [t51472] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  179.584] [t51472] Script: fake hand 0 to the foe's head: grab point 5.8 cm from where it should be, 2.5 cm from its collision, shift (-31, 73, 15) cm, player at (433, 708), foe bone at (452, 750, 154)
[  179.584] [t51472] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 1.9 cm from its collision, shift (-23, 16, 26) cm, player at (433, 708), foe bone at (449, 767, 153)
[  179.695] [t51472] Script: fake hand 0 to the foe's head: grab point 8.6 cm from where it should be, 0.9 cm from its collision, shift (-49, 75, 9) cm, player at (433, 708), foe bone at (452, 748, 146)
[  179.696] [t51472] Script: fake hand 1 to the foe's head: grab point 8.5 cm from where it should be, 4.6 cm from its collision, shift (-26, 20, 24) cm, player at (433, 708), foe bone at (450, 766, 146)
```
- EXPECT FAIL: none

### one_hand_wrench (pass, pass 4 fail 0, spawn 433 708, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  201.243] [t51472] Grab: right grip on Willie_BP_C_2147473050.CharacterMesh0 bone neck_01 (1.7 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none
