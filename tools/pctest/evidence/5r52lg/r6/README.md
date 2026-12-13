# 5r52lg r6 summary (PC session, 2026-12-13)

- Built tip 953fd83c: main.dll SHA1 E5E1EAB39C8CE5BAF123E84189756206CB904496. Test copy C:\HSTest\5r52lg, 3 runs of list-5r52lg-r6, -NoConfirm.
- Pass counts (12 cases): run1 8/12 (+ neck_drag SLOW 62.4 fps), run2 10/12, run3 7/12. No crash; all restores True.
- Result vs r5 (first 8 cases): r5 5/5/5, r6 5/7/4.
- **The fix works where it should.** "the game holds bone" now replaces the mod's pick (e.g. "left hand: the game holds bone Head, the mod's pick was upperarm_l").
  Every quick_weak/_b run where both hands held his head snapped (5/5). The only quick_weak_b without a snap (run2) had the left hand not on his head.
- quick_strong/_b: no snap with "foe_cons > 30" passing. The one snap (run3 quick_strong_b) was on a foe at consciousness 0.009 (foe_cons > 30 FAILED).
- Remaining failures are left-hand misses (grab_head_l), as in r5.

## INSTALL GATE: FAILS, not installed
- crash: none (ok)
- quick_weak/_b held-both all snapped (ok)
- quick_strong/_b no snap with foe_cons > 30 passing (ok)
- sanity: neck10 pass x3, chest10 pass x3, neck_drag SLOW/pass/pass (ok); **neck_deep pass/FAIL/FAIL** (needs pass):
  "EXPECT FAIL: grab_palm_in_r >= -1.5 (is -3.16)" in run2 and "(is -6.30)" in run3.
- Extra check (local, not in the queue): neck_deep x3 on the r5 build 207CC2D1 vs this build E5E1EAB3, one launch each:
  r5 build FAIL x3 (grab_palm_in_r -7.76, -7.90, -9.66); r6 build FAIL x3 (-4.74, -7.72, -5.64).
  neck_deep's palm check already fails on the build before this fix, so the fix isn't the cause (it is no worse). But the gate as written isn't met.


## run1

### quick_weak (pass, pass 5 fail 0, spawn 923 927, fps 71.7)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   28.632] [t50904] Grab: left grip on Willie_BP_C_2147482002.CharacterMesh0 bone Head (7.2 cm from the hand), a body: handed to the game's latch
[   28.632] [t50904] Grab: right grip on Willie_BP_C_2147482002.CharacterMesh0 bone Head (5.7 cm from the hand), a body: handed to the game's latch
[   28.636] [t50904] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   28.636] [t50904] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 1, largest 5.5 cm
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   29.161] [t50904] Joints: Willie_BP_C_2147482002's neck snaps (quick twist: both wrists 50 deg in 0.51 s, his neck 13 deg from straight; health 19, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 51)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   28.408] [t50904] Script: 20 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:40:19.946 UTC)
[   28.408] [t50904] Script: 20 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:40:19.946 UTC)
[   28.644] [t50904] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   28.644] [t50904] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   28.463] [t50904] Script: fake hand 0 to the foe's head: grab point 2.1 cm from where it should be, 4.2 cm from its collision, shift (74, -2, -7) cm, player at (923, 927), foe bone at (948, 909, 128)
[   28.463] [t50904] Script: fake hand 1 to the foe's head: grab point 2.9 cm from where it should be, 5.8 cm from its collision, shift (33, 21, -5) cm, player at (923, 927), foe bone at (963, 900, 128)
[   28.574] [t50904] Script: fake hand 0 to the foe's head: grab point 7.8 cm from where it should be, 12.0 cm from its collision, shift (88, 7, -20) cm, player at (923, 927), foe bone at (952, 914, 114)
[   28.575] [t50904] Script: fake hand 1 to the foe's head: grab point 3.8 cm from where it should be, 9.1 cm from its collision, shift (35, 24, -15) cm, player at (923, 927), foe bone at (965, 902, 117)
```
- EXPECT FAIL: none

### quick_strong (FAIL, pass 7 fail 2, spawn 1010 708, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   49.641] [t50904] Grab: left grip on Willie_BP_C_2147480746.CharacterMesh0 bone neck_02 (16.8 cm from the hand), a body: handed to the game's latch
[   50.003] [t50904] Grab: right grip on Willie_BP_C_2147480746.CharacterMesh0 bone clavicle_l (12.4 cm from the hand), a body: handed to the game's latch
[   50.364] [t50904] Grab: right grip on Willie_BP_C_2147480746.CharacterMesh0 bone Head (0.3 cm from the hand), a body: handed to the game's latch
[   50.045] [t50904] Grab: right hand: the game latched bone neck_02 (the mod picked clavicle_l; neck only within the aimed-hand 10 cm)
[   50.367] [t50904] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze (fake hand 0 lines, 90): first (1015.0, 738.0, 93.0), last (967.0, 732.0, 149.0), farthest from first 81 cm
- foe head after the squeeze (fake hand 1 lines, 7): first (998.0, 733.0, 93.0), last (975.0, 733.0, 148.0), farthest from first 60 cm
- "the game holds bone" lines:
```
[   50.057] [t50904] Body grab: right hand: the game holds bone neck_02, the mod's pick was clavicle_l; the hold now counts neck_02
```
- "nothing to grab" lines:
```
[   49.641] [t50904] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480714.Sphere still, (not scenery) AI_BP_C_2147480731.Sphere still, (not scenery) Willie_BP_C_2147480746.Threat Detector still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:clavicle_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:clavicle_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:clavicle_l still, (not scenery) Willie_BP_C_2147480746.Lock On Detector Beacon still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:clavicle_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:clavicle_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:clavicle_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:clavicle_l still, (not scenery) Willie_BP_C_2147480746.CollisionCylinder still, (not scenery) BP_SpawnerPoint_Willies_C_0.Sphere still, (not scenery) )
[   50.363] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480731.Sphere still, (not scenery) AI_BP_C_2147480714.Sphere still, (not scenery) Willie_BP_C_2147480746.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_0.Sphere still, (not scenery) )
[   51.085] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480731.Sphere still, (not scenery) AI_BP_C_2147480714.Sphere still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.Threat Detector still, (not scenery) Willie_BP_C_2147480746.CollisionCylinder still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) BP_SpawnerPoint_Willies_C_0.Sphere still, (not scenery) )
[   51.460] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480731.Sphere still, (not scenery) AI_BP_C_2147480714.Sphere still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CollisionCylinder still, (not scenery) Willie_BP_C_2147480746.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_0.Sphere still, (not scenery) )
[   51.835] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480731.Sphere still, (not scenery) AI_BP_C_2147480714.Sphere still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CollisionCylinder still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_0.Sphere still, (not scenery) )
[   52.196] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480731.Sphere still, (not scenery) AI_BP_C_2147480714.Sphere still, (not scenery) Willie_BP_C_2147480746.CollisionCylinder still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_0.Sphere still, (not scenery) )
[   52.558] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480731.Sphere still, (not scenery) AI_BP_C_2147480714.Sphere still, (not scenery) Willie_BP_C_2147480746.CollisionCylinder still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_0.Sphere still, (not scenery) )
[   52.932] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480731.Sphere still, (not scenery) AI_BP_C_2147480714.Sphere still, (not scenery) Willie_BP_C_2147480746.CollisionCylinder still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_0.Sphere still, (not scenery) )
[   53.294] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480731.Sphere still, (not scenery) AI_BP_C_2147480714.Sphere still, (not scenery) Willie_BP_C_2147480746.CollisionCylinder still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_0.Sphere still, (not scenery) )
[   53.668] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480731.Sphere still, (not scenery) AI_BP_C_2147480714.Sphere still, (not scenery) Willie_BP_C_2147480746.CollisionCylinder still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_0.Sphere still, (not scenery) )
[   54.030] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480731.Sphere still, (not scenery) AI_BP_C_2147480714.Sphere still, (not scenery) Willie_BP_C_2147480746.CollisionCylinder still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.CharacterMesh0:thigh_l still, (not scenery) Willie_BP_C_2147480746.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_0.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   49.432] [t50904] Script: 41 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:40:40.970 UTC)
[   49.432] [t50904] Script: 41 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:40:40.970 UTC)
[   49.890] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (1)
[   49.890] [t50904] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   50.251] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   50.251] [t50904] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (2)
[   50.376] [t50904] Script: fake hand 1 holds something: stops following the foe's head (after 2 regrip(s))
[   50.612] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   50.973] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   51.348] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   51.723] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   52.084] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   52.446] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   52.820] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   53.182] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   53.557] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   53.918] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   49.473] [t50904] Script: fake hand 0 to the foe's head: grab point 0.4 cm from where it should be, 1.9 cm from its collision, shift (-13, -20, -15) cm, player at (1010, 708), foe bone at (1014, 738, 119)
[   49.473] [t50904] Script: fake hand 1 to the foe's head: grab point 1.2 cm from where it should be, 3.2 cm from its collision, shift (29, -2, -15) cm, player at (1010, 708), foe bone at (997, 733, 119)
[   49.584] [t50904] Script: fake hand 0 to the foe's head: grab point 4.8 cm from where it should be, 3.0 cm from its collision, shift (-12, -19, -25) cm, player at (1010, 708), foe bone at (1014, 738, 114)
[   49.585] [t50904] Script: fake hand 1 to the foe's head: grab point 2.0 cm from where it should be, 11.3 cm from its collision, shift (29, -2, -20) cm, player at (1010, 708), foe bone at (997, 733, 114)
```
- EXPECT FAIL:
```
[   55.376] [t50904] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### two_hand_head_70 (pass, pass 5 fail 0, spawn 482 958, fps 71.8)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   75.667] [t50904] Grab: left grip on Willie_BP_C_2147479213.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   75.668] [t50904] Grab: right grip on Willie_BP_C_2147479213.CharacterMesh0 bone Head (1.6 cm from the hand), a body: handed to the game's latch
[   75.671] [t50904] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   75.671] [t50904] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   76.960] [t50904] Joints: Willie_BP_C_2147479213's neck snaps (quick twist: both wrists 40 deg in 0.60 s, his neck 91 deg from straight; health 68, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 29)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   75.445] [t50904] Script: 67 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:41:06.982 UTC)
[   75.445] [t50904] Script: 67 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:41:06.982 UTC)
[   75.681] [t50904] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   75.681] [t50904] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   75.500] [t50904] Script: fake hand 0 to the foe's head: grab point 4.5 cm from where it should be, 1.6 cm from its collision, shift (51, -15, 19) cm, player at (481, 958), foe bone at (486, 912, 157)
[   75.500] [t50904] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 0.0 cm from its collision, shift (8, -2, 23) cm, player at (481, 958), foe bone at (502, 904, 157)
[   75.611] [t50904] Script: fake hand 0 to the foe's head: grab point 12.2 cm from where it should be, 9.7 cm from its collision, shift (45, -14, 22) cm, player at (481, 958), foe bone at (489, 914, 154)
[   75.611] [t50904] Script: fake hand 1 to the foe's head: grab point 3.2 cm from where it should be, 0.0 cm from its collision, shift (-2, -3, 23) cm, player at (481, 958), foe bone at (506, 911, 154)
```
- EXPECT FAIL: none

### two_hand_head (FAIL, pass 4 fail 3, spawn 923 927, fps 70)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[   98.663] [t50904] Grab: right grip on Willie_BP_C_2147477699.CharacterMesh0 bone Head (2.7 cm from the hand), a body: handed to the game's latch
[   98.666] [t50904] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 1, largest 9.3 cm
- foe head after the squeeze (fake hand 0 lines, 138): first (870.0, 909.0, 158.0), last (872.0, 912.0, 136.0), farthest from first 58 cm
- "the game holds bone" lines: none
- "nothing to grab" lines:
```
[   98.663] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477684.Sphere still, (not scenery) Willie_BP_C_2147477699.CollisionCylinder still, (not scenery) Willie_BP_C_2147477699.Lock On Detector Beacon still, (not scenery) Willie_BP_C_2147477699.CharacterMesh0:neck_02 sim, Willie_BP_C_2147477699.CharacterMesh0:neck_02 sim, Willie_BP_C_2147477699.CharacterMesh0:neck_02 sim, Willie_BP_C_2147477699.Threat Detector still, (not scenery) AI_BP_C_2147477667.Sphere still, (not scenery) )
[   99.024] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477684.Sphere still, (not scenery) Willie_BP_C_2147477699.Threat Detector still, (not scenery) Willie_BP_C_2147477699.CollisionCylinder still, (not scenery) AI_BP_C_2147477667.Sphere still, (not scenery) )
[   99.399] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477684.Sphere still, (not scenery) Willie_BP_C_2147477699.Threat Detector still, (not scenery) Willie_BP_C_2147477699.CollisionCylinder still, (not scenery) AI_BP_C_2147477667.Sphere still, (not scenery) )
[   99.760] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477684.Sphere still, (not scenery) Willie_BP_C_2147477699.Threat Detector still, (not scenery) Willie_BP_C_2147477699.CollisionCylinder still, (not scenery) AI_BP_C_2147477667.Sphere still, (not scenery) )
[  100.121] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477684.Sphere still, (not scenery) Willie_BP_C_2147477699.CollisionCylinder still, (not scenery) Willie_BP_C_2147477699.Threat Detector still, (not scenery) AI_BP_C_2147477667.Sphere still, (not scenery) )
[  100.482] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147477699.Threat Detector still, (not scenery) Willie_BP_C_2147477699.CollisionCylinder still, (not scenery) AI_BP_C_2147477684.Sphere still, (not scenery) AI_BP_C_2147477667.Sphere still, (not scenery) )
[  100.843] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477667.Sphere still, (not scenery) )
[  101.218] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477667.Sphere still, (not scenery) )
[  101.579] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477667.Sphere still, (not scenery) )
[  101.954] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477667.Sphere still, (not scenery) )
[  102.316] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477667.Sphere still, (not scenery) )
[  102.677] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477667.Sphere still, (not scenery) )
[  103.038] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147477667.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   98.440] [t50904] Script: 90 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:41:29.978 UTC)
[   98.440] [t50904] Script: 90 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:41:29.978 UTC)
[   98.676] [t50904] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[   98.912] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   99.287] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   99.648] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  100.009] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  100.370] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  100.731] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  101.106] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  101.468] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  101.842] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  102.204] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  102.565] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  102.926] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   98.495] [t50904] Script: fake hand 0 to the foe's head: grab point 22.1 cm from where it should be, 19.9 cm from its collision, shift (8, -51, -7) cm, player at (923, 928), foe bone at (878, 920, 156)
[   98.495] [t50904] Script: fake hand 1 to the foe's head: grab point 3.4 cm from where it should be, 0.0 cm from its collision, shift (-5, -9, 20) cm, player at (923, 928), foe bone at (871, 904, 156)
[   98.606] [t50904] Script: fake hand 0 to the foe's head: grab point 12.1 cm from where it should be, 8.9 cm from its collision, shift (-8, -73, -8) cm, player at (923, 927), foe bone at (878, 920, 156)
[   98.606] [t50904] Script: fake hand 1 to the foe's head: grab point 1.1 cm from where it should be, 0.6 cm from its collision, shift (-13, -11, 16) cm, player at (923, 927), foe bone at (871, 904, 156)
```
- EXPECT FAIL:
```
[  103.774] [t50904] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_weak_b (pass, pass 5 fail 0, spawn 722 442, fps 70.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  129.668] [t50904] Grab: left grip on Willie_BP_C_2147476402.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  129.668] [t50904] Grab: right grip on Willie_BP_C_2147476402.CharacterMesh0 bone Head (1.3 cm from the hand), a body: handed to the game's latch
[  129.672] [t50904] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  129.672] [t50904] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  130.197] [t50904] Joints: Willie_BP_C_2147476402's neck snaps (quick twist: both wrists 50 deg in 0.51 s, his neck 19 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 89)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  129.445] [t50904] Script: 121 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:42:00.983 UTC)
[  129.445] [t50904] Script: 121 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:42:00.983 UTC)
[  129.681] [t50904] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  129.681] [t50904] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  129.500] [t50904] Script: fake hand 0 to the foe's head: grab point 3.8 cm from where it should be, 1.1 cm from its collision, shift (-61, -14, 15) cm, player at (722, 442), foe bone at (693, 477, 156)
[  129.500] [t50904] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.0 cm from its collision, shift (-10, -0, 20) cm, player at (722, 442), foe bone at (675, 476, 156)
[  129.611] [t50904] Script: fake hand 0 to the foe's head: grab point 3.2 cm from where it should be, 0.5 cm from its collision, shift (-59, -16, 18) cm, player at (722, 442), foe bone at (696, 480, 155)
[  129.611] [t50904] Script: fake hand 1 to the foe's head: grab point 4.2 cm from where it should be, 1.2 cm from its collision, shift (-10, -0, 20) cm, player at (722, 442), foe bone at (679, 478, 155)
```
- EXPECT FAIL: none

### quick_strong_b (pass, pass 8 fail 0, spawn 433 708, fps 67.3)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  150.675] [t50904] Grab: left grip on Willie_BP_C_2147475105.CharacterMesh0 bone Head (2.8 cm from the hand), a body: handed to the game's latch
[  150.675] [t50904] Grab: right grip on Willie_BP_C_2147475105.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  150.679] [t50904] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  150.679] [t50904] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  150.466] [t50904] Script: 142 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:42:22.004 UTC)
[  150.466] [t50904] Script: 142 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:42:22.004 UTC)
[  150.688] [t50904] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  150.688] [t50904] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  150.507] [t50904] Script: fake hand 0 to the foe's head: grab point 1.7 cm from where it should be, 0.6 cm from its collision, shift (44, 19, 27) cm, player at (433, 708), foe bone at (460, 674, 157)
[  150.507] [t50904] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 0.0 cm from its collision, shift (1, 4, 24) cm, player at (433, 708), foe bone at (477, 679, 157)
[  150.618] [t50904] Script: fake hand 0 to the foe's head: grab point 1.7 cm from where it should be, 0.0 cm from its collision, shift (48, 15, 26) cm, player at (433, 708), foe bone at (461, 674, 157)
[  150.618] [t50904] Script: fake hand 1 to the foe's head: grab point 0.5 cm from where it should be, 0.5 cm from its collision, shift (2, 4, 24) cm, player at (433, 708), foe bone at (478, 679, 157)
```
- EXPECT FAIL: none

### two_hand_head_70_b (FAIL, pass 4 fail 3, spawn 460 477, fps 67.6)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  170.674] [t50904] Grab: left grip on Willie_BP_C_2147473946.CharacterMesh0 bone neck_02 (13.1 cm from the hand), a body: handed to the game's latch
[  170.674] [t50904] Grab: right grip on Willie_BP_C_2147473946.CharacterMesh0 bone Head (1.1 cm from the hand), a body: handed to the game's latch
[  170.677] [t50904] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 1, largest 6.2 cm
- foe head after the squeeze (fake hand 0 lines, 138): first (498.0, 480.0, 156.0), last (506.0, 487.0, 146.0), farthest from first 20 cm
- "the game holds bone" lines: none
- "nothing to grab" lines:
```
[  171.034] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473931.Sphere still, (not scenery) AI_BP_C_2147473951.Sphere still, (not scenery) Willie_BP_C_2147473946.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) )
[  171.409] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473931.Sphere still, (not scenery) AI_BP_C_2147473951.Sphere still, (not scenery) Willie_BP_C_2147473946.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) )
[  171.784] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473931.Sphere still, (not scenery) AI_BP_C_2147473951.Sphere still, (not scenery) Willie_BP_C_2147473946.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) )
[  172.159] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473931.Sphere still, (not scenery) AI_BP_C_2147473951.Sphere still, (not scenery) Willie_BP_C_2147473946.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) )
[  172.534] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473931.Sphere still, (not scenery) AI_BP_C_2147473951.Sphere still, (not scenery) Willie_BP_C_2147473946.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) )
[  172.909] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473931.Sphere still, (not scenery) AI_BP_C_2147473951.Sphere still, (not scenery) Willie_BP_C_2147473946.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) )
[  173.284] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473931.Sphere still, (not scenery) AI_BP_C_2147473951.Sphere still, (not scenery) Willie_BP_C_2147473946.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) )
[  173.645] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473931.Sphere still, (not scenery) AI_BP_C_2147473951.Sphere still, (not scenery) Willie_BP_C_2147473946.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) )
[  174.006] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473931.Sphere still, (not scenery) AI_BP_C_2147473951.Sphere still, (not scenery) Willie_BP_C_2147473946.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) )
[  174.381] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473931.Sphere still, (not scenery) AI_BP_C_2147473951.Sphere still, (not scenery) Willie_BP_C_2147473946.Threat Detector still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) )
[  174.756] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473951.Sphere still, (not scenery) Willie_BP_C_2147473946.Threat Detector still, (not scenery) AI_BP_C_2147473931.Sphere still, (not scenery) )
[  175.118] [t50904] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473951.Sphere still, (not scenery) Willie_BP_C_2147473946.Threat Detector still, (not scenery) AI_BP_C_2147473931.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  170.464] [t50904] Script: 162 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:42:42.002 UTC)
[  170.464] [t50904] Script: 162 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:42:42.002 UTC)
[  170.686] [t50904] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[  170.922] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (1)
[  171.297] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  171.672] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  172.047] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  172.422] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  172.797] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  173.172] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  173.533] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  173.894] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  174.269] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  174.644] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  175.005] [t50904] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  170.505] [t50904] Script: fake hand 0 to the foe's head: grab point 2.9 cm from where it should be, 3.9 cm from its collision, shift (11, 41, 9) cm, player at (460, 477), foe bone at (504, 483, 156)
[  170.506] [t50904] Script: fake hand 1 to the foe's head: grab point 1.4 cm from where it should be, 3.4 cm from its collision, shift (-3, 4, 25) cm, player at (460, 477), foe bone at (511, 499, 156)
[  170.616] [t50904] Script: fake hand 0 to the foe's head: grab point 2.0 cm from where it should be, 1.5 cm from its collision, shift (10, 43, 10) cm, player at (460, 477), foe bone at (505, 483, 156)
[  170.617] [t50904] Script: fake hand 1 to the foe's head: grab point 1.9 cm from where it should be, 3.7 cm from its collision, shift (-5, 9, 25) cm, player at (460, 477), foe bone at (511, 499, 156)
```
- EXPECT FAIL:
```
[  175.783] [t50904] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### one_hand_wrench (pass, pass 4 fail 0, spawn 722 1001, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  200.185] [t50904] Grab: right grip on Willie_BP_C_2147472857.CharacterMesh0 bone neck_02 (1.6 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### neck_deep (pass, pass 7 fail 0, spawn 923 927, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  220.066] [t50904] Grab: right grip on Willie_BP_C_2147471829.CharacterMesh0 bone neck_01 (2.1 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines:
```
[  220.079] [t50904] Body grab: right hand: the game holds bone neck_02, the mod's pick was neck_01; the hold now counts neck_02
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### neck10 (pass, pass 8 fail 0, spawn 722 442, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  237.097] [t50904] Grab: right grip on Willie_BP_C_2147470835.CharacterMesh0 bone upperarm_l (11.5 cm from the hand), a body: handed to the game's latch
[  237.100] [t50904] Grab: right hand: the game latched bone clavicle_l (the mod picked upperarm_l; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines:
```
[  237.111] [t50904] Body grab: right hand: the game holds bone clavicle_l, the mod's pick was upperarm_l; the hold now counts clavicle_l
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### chest10 (pass, pass 8 fail 0, spawn 433 708, fps 71.7)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  254.095] [t50904] Grab: right grip on Willie_BP_C_2147469740.CharacterMesh0 bone spine_04 (2.8 cm from the hand), a body: handed to the game's latch
[  254.098] [t50904] Grab: right hand: the game latched bone spine_04 (the mod picked spine_04; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### neck_drag (SLOW, pass 4 fail 0, spawn 1010 708, fps 62.4)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  270.620] [t50904] Grab: right grip on Willie_BP_C_2147468552.CharacterMesh0 bone neck_02 (0.1 cm from the hand), a body: handed to the game's latch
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

### quick_weak (pass, pass 5 fail 0, spawn 923 927, fps 71.3)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   31.756] [t52660] Grab: left grip on Willie_BP_C_2147481952.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   31.758] [t52660] Grab: right grip on Willie_BP_C_2147481952.CharacterMesh0 bone Head (1.4 cm from the hand), a body: handed to the game's latch
[   31.762] [t52660] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   31.762] [t52660] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   32.284] [t52660] Joints: Willie_BP_C_2147481952's neck snaps (quick twist: both wrists 50 deg in 0.51 s, his neck 28 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 85)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   31.532] [t52660] Script: 20 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:45:07.039 UTC)
[   31.533] [t52660] Script: 20 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:45:07.040 UTC)
[   31.768] [t52660] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   31.768] [t52660] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   31.588] [t52660] Script: fake hand 0 to the foe's head: grab point 4.5 cm from where it should be, 7.3 cm from its collision, shift (26, 11, 22) cm, player at (923, 927), foe bone at (947, 888, 156)
[   31.588] [t52660] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 8.3 cm from its collision, shift (-11, -14, 21) cm, player at (923, 927), foe bone at (961, 898, 156)
[   31.699] [t52660] Script: fake hand 0 to the foe's head: grab point 0.5 cm from where it should be, 10.3 cm from its collision, shift (27, 12, 22) cm, player at (923, 927), foe bone at (946, 889, 156)
[   31.700] [t52660] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 8.8 cm from its collision, shift (-11, -14, 21) cm, player at (923, 927), foe bone at (961, 898, 156)
```
- EXPECT FAIL: none

### quick_strong (pass, pass 8 fail 0, spawn 482 958, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   52.772] [t52660] Grab: left grip on Willie_BP_C_2147480326.CharacterMesh0 bone Head (1.9 cm from the hand), a body: handed to the game's latch
[   52.772] [t52660] Grab: right grip on Willie_BP_C_2147480326.CharacterMesh0 bone Head (2.5 cm from the hand), a body: handed to the game's latch
[   52.775] [t52660] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   52.775] [t52660] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   52.548] [t52660] Script: 41 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:45:28.056 UTC)
[   52.549] [t52660] Script: 41 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:45:28.056 UTC)
[   52.784] [t52660] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   52.784] [t52660] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   52.604] [t52660] Script: fake hand 0 to the foe's head: grab point 7.6 cm from where it should be, 6.6 cm from its collision, shift (30, 47, 24) cm, player at (482, 958), foe bone at (526, 959, 156)
[   52.604] [t52660] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 3.6 cm from its collision, shift (5, 7, 21) cm, player at (482, 958), foe bone at (535, 974, 156)
[   52.715] [t52660] Script: fake hand 0 to the foe's head: grab point 6.5 cm from where it should be, 1.1 cm from its collision, shift (20, 50, 16) cm, player at (481, 958), foe bone at (526, 959, 156)
[   52.715] [t52660] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 2.3 cm from its collision, shift (5, 7, 21) cm, player at (481, 958), foe bone at (535, 974, 156)
```
- EXPECT FAIL: none

### two_hand_head_70 (pass, pass 5 fail 0, spawn 1010 708, fps 71.6)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   71.767] [t52660] Grab: left grip on Willie_BP_C_2147479238.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   71.768] [t52660] Grab: right grip on Willie_BP_C_2147479238.CharacterMesh0 bone Head (1.5 cm from the hand), a body: handed to the game's latch
[   71.771] [t52660] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   71.771] [t52660] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 1, largest 4.3 cm
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   72.504] [t52660] Joints: Willie_BP_C_2147479238's neck snaps (quick twist: both wrists 40 deg in 0.60 s, his neck 60 deg from straight; health 80, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 8)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   71.558] [t52660] Script: 60 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:45:47.065 UTC)
[   71.558] [t52660] Script: 60 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:45:47.065 UTC)
[   71.780] [t52660] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   71.780] [t52660] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   71.600] [t52660] Script: fake hand 0 to the foe's head: grab point 2.7 cm from where it should be, 0.0 cm from its collision, shift (-59, -31, 24) cm, player at (1010, 708), foe bone at (970, 738, 156)
[   71.600] [t52660] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.0 cm from its collision, shift (-15, -15, 21) cm, player at (1010, 708), foe bone at (953, 732, 156)
[   71.711] [t52660] Script: fake hand 0 to the foe's head: grab point 3.9 cm from where it should be, 0.9 cm from its collision, shift (-57, -22, 16) cm, player at (1010, 708), foe bone at (970, 738, 156)
[   71.711] [t52660] Script: fake hand 1 to the foe's head: grab point 0.3 cm from where it should be, 0.0 cm from its collision, shift (-15, -15, 21) cm, player at (1010, 708), foe bone at (953, 733, 156)
```
- EXPECT FAIL: none

### two_hand_head (pass, pass 5 fail 0, spawn 722 1001, fps 71.4)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   95.469] [t52660] Grab: left grip on Willie_BP_C_2147477966.CharacterMesh0 bone Head (11.9 cm from the hand), a body: handed to the game's latch
[   96.206] [t52660] Grab: right grip on Willie_BP_C_2147477966.CharacterMesh0 bone neck_02 (16.0 cm from the hand), a body: handed to the game's latch
[   96.567] [t52660] Grab: right grip on Willie_BP_C_2147477966.CharacterMesh0 bone neck_02 (12.1 cm from the hand), a body: handed to the game's latch
[   96.928] [t52660] Grab: right grip on Willie_BP_C_2147477966.CharacterMesh0 bone neck_02 (13.2 cm from the hand), a body: handed to the game's latch
[   97.289] [t52660] Grab: right grip on Willie_BP_C_2147477966.CharacterMesh0 bone neck_02 (6.7 cm from the hand), a body: handed to the game's latch
[   97.650] [t52660] Grab: right grip on Willie_BP_C_2147477966.CharacterMesh0 bone Head (1.7 cm from the hand), a body: handed to the game's latch
[   95.473] [t52660] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   97.652] [t52660] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze (fake hand 0 lines, 13): first (741.0, 1012.0, 116.0), last (748.0, 972.0, 142.0), farthest from first 59 cm
- foe head after the squeeze (fake hand 1 lines, 33): first (745.0, 995.0, 118.0), last (746.0, 979.0, 142.0), farthest from first 57 cm
- "the game holds bone" lines: none
- "nothing to grab" lines:
```
[   93.997] [t52660] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147477934.Sphere still, (not scenery) AI_BP_C_2147477951.Sphere still, (not scenery) Willie_BP_C_2147477966.Threat Detector still, (not scenery) Willie_BP_C_2147477966.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   93.998] [t52660] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147477934.Sphere still, (not scenery) AI_BP_C_2147477951.Sphere still, (not scenery) Willie_BP_C_2147477966.Threat Detector still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:upperarm_r still, (not scenery) Willie_BP_C_2147477966.Lock On Detector Beacon still, (not scenery) Willie_BP_C_2147477966.CollisionCylinder still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:upperarm_r still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:upperarm_r still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:upperarm_r still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:upperarm_r still, (not scenery) BP_SpawnerPoint_Willies_C_2.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   94.359] [t52660] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147477934.Sphere still, (not scenery) AI_BP_C_2147477951.Sphere still, (not scenery) Willie_BP_C_2147477966.Threat Detector still, (not scenery) Willie_BP_C_2147477966.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   94.359] [t52660] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147477934.Sphere still, (not scenery) AI_BP_C_2147477951.Sphere still, (not scenery) Willie_BP_C_2147477966.Threat Detector still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:hand_r still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:hand_r still, (not scenery) Willie_BP_C_2147477966.CollisionCylinder still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:hand_r still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:hand_r still, (not scenery) BP_SpawnerPoint_Willies_C_2.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   94.719] [t52660] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147477934.Sphere still, (not scenery) AI_BP_C_2147477951.Sphere still, (not scenery) Willie_BP_C_2147477966.Threat Detector still, (not scenery) Willie_BP_C_2147477966.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   94.720] [t52660] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147477934.Sphere still, (not scenery) AI_BP_C_2147477951.Sphere still, (not scenery) Willie_BP_C_2147477966.Threat Detector still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:lowerarm_r still, (not scenery) Willie_BP_C_2147477966.CollisionCylinder still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:lowerarm_r still, (not scenery) BP_SpawnerPoint_Willies_C_2.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   95.094] [t52660] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147477934.Sphere still, (not scenery) AI_BP_C_2147477951.Sphere still, (not scenery) Willie_BP_C_2147477966.Threat Detector still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:hand_r still, (not scenery) Willie_BP_C_2147477966.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   95.095] [t52660] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147477934.Sphere still, (not scenery) AI_BP_C_2147477951.Sphere still, (not scenery) Willie_BP_C_2147477966.Threat Detector still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:lowerarm_r still, (not scenery) Willie_BP_C_2147477966.CollisionCylinder still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:lowerarm_r still, (not scenery) BP_SpawnerPoint_Willies_C_2.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   95.470] [t52660] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147477934.Sphere still, (not scenery) AI_BP_C_2147477951.Sphere still, (not scenery) Willie_BP_C_2147477966.Threat Detector still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:hand_r still, (not scenery) Willie_BP_C_2147477966.CollisionCylinder still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:hand_r still, (not scenery) BP_SpawnerPoint_Willies_C_2.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   95.844] [t52660] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147477934.Sphere still, (not scenery) AI_BP_C_2147477951.Sphere still, (not scenery) Willie_BP_C_2147477966.CollisionCylinder still, (not scenery) Willie_BP_C_2147477966.Lock On Detector Beacon still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:upperarm_r still, (not scenery) Willie_BP_C_2147477966.CharacterMesh0:upperarm_r still, (not scenery) Willie_BP_C_2147477966.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_2.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines:
```
[   98.790] [t52660] Joints: Willie_BP_C_2147477966's neck snaps (quick twist: both wrists 60 deg in 0.60 s, his neck 35 deg from straight; health 66, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 30)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   93.774] [t52660] Script: 82 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:46:09.281 UTC)
[   93.774] [t52660] Script: 82 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:46:09.282 UTC)
[   94.247] [t52660] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   94.247] [t52660] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   94.607] [t52660] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   94.607] [t52660] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   94.982] [t52660] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   94.982] [t52660] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   95.357] [t52660] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   95.357] [t52660] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   95.482] [t52660] Script: fake hand 0 holds something: stops following the foe's head (after 4 regrip(s))
[   95.732] [t52660] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   96.093] [t52660] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   96.454] [t52660] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (7)
[   96.816] [t52660] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (8)
[   97.177] [t52660] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (9)
[   97.538] [t52660] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (10)
[   97.663] [t52660] Script: fake hand 1 holds something: stops following the foe's head (after 10 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   93.816] [t52660] Script: fake hand 0 to the foe's head: grab point 4.3 cm from where it should be, 5.2 cm from its collision, shift (81, -37, 15) cm, player at (722, 1001), foe bone at (739, 1013, 136)
[   93.816] [t52660] Script: fake hand 1 to the foe's head: grab point 17.3 cm from where it should be, 13.2 cm from its collision, shift (34, 65, -25) cm, player at (722, 1001), foe bone at (737, 1006, 141)
[   93.927] [t52660] Script: fake hand 0 to the foe's head: grab point 20.6 cm from where it should be, 12.1 cm from its collision, shift (58, -36, 25) cm, player at (722, 1001), foe bone at (740, 1013, 130)
[   93.927] [t52660] Script: fake hand 1 to the foe's head: grab point 24.8 cm from where it should be, 13.5 cm from its collision, shift (34, 44, -25) cm, player at (722, 1001), foe bone at (740, 998, 138)
```
- EXPECT FAIL: none

### quick_weak_b (FAIL, pass 4 fail 3, spawn 722 442, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  119.015] [t52660] Grab: left grip on Willie_BP_C_2147476494.CharacterMesh0 bone neck_02 (11.0 cm from the hand), a body: handed to the game's latch
[  119.016] [t52660] Grab: right grip on Willie_BP_C_2147476494.CharacterMesh0 bone Head (0.5 cm from the hand), a body: handed to the game's latch
[  119.019] [t52660] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze (fake hand 0 lines, 111): first (696.0, 490.0, 159.0), last (689.0, 471.0, 144.0), farthest from first 51 cm
- "the game holds bone" lines: none
- "nothing to grab" lines:
```
[  119.376] [t52660] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147476462.Sphere still, (not scenery) AI_BP_C_2147476479.Sphere still, (not scenery) Willie_BP_C_2147476494.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[  119.751] [t52660] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147476479.Sphere still, (not scenery) AI_BP_C_2147476462.Sphere still, (not scenery) Willie_BP_C_2147476494.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[  120.126] [t52660] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147476479.Sphere still, (not scenery) AI_BP_C_2147476462.Sphere still, (not scenery) Willie_BP_C_2147476494.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[  120.502] [t52660] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147476479.Sphere still, (not scenery) AI_BP_C_2147476462.Sphere still, (not scenery) Willie_BP_C_2147476494.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[  120.863] [t52660] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147476479.Sphere still, (not scenery) AI_BP_C_2147476462.Sphere still, (not scenery) Willie_BP_C_2147476494.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[  121.238] [t52660] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147476479.Sphere still, (not scenery) AI_BP_C_2147476462.Sphere still, (not scenery) Willie_BP_C_2147476494.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[  121.613] [t52660] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147476479.Sphere still, (not scenery) AI_BP_C_2147476462.Sphere still, (not scenery) Willie_BP_C_2147476494.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[  121.988] [t52660] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147476479.Sphere still, (not scenery) AI_BP_C_2147476462.Sphere still, (not scenery) Willie_BP_C_2147476494.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[  122.363] [t52660] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147476479.Sphere still, (not scenery) AI_BP_C_2147476462.Sphere still, (not scenery) Willie_BP_C_2147476494.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[  122.737] [t52660] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147476479.Sphere still, (not scenery) AI_BP_C_2147476462.Sphere still, (not scenery) Willie_BP_C_2147476494.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[  123.098] [t52660] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147476479.Sphere still, (not scenery) AI_BP_C_2147476462.Sphere still, (not scenery) Willie_BP_C_2147476494.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[  123.460] [t52660] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147476479.Sphere still, (not scenery) AI_BP_C_2147476462.Sphere still, (not scenery) Willie_BP_C_2147476494.CollisionCylinder still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  118.806] [t52660] Script: 107 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:46:34.314 UTC)
[  118.806] [t52660] Script: 107 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:46:34.314 UTC)
[  119.029] [t52660] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[  119.264] [t52660] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (1)
[  119.639] [t52660] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  120.014] [t52660] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  120.389] [t52660] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  120.750] [t52660] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  121.125] [t52660] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  121.501] [t52660] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  121.876] [t52660] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  122.250] [t52660] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  122.625] [t52660] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  122.987] [t52660] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  123.348] [t52660] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  118.848] [t52660] Script: fake hand 0 to the foe's head: grab point 6.3 cm from where it should be, 3.4 cm from its collision, shift (-77, -7, 11) cm, player at (722, 442), foe bone at (703, 482, 156)
[  118.848] [t52660] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 1.5 cm from its collision, shift (-11, 1, 21) cm, player at (722, 442), foe bone at (685, 485, 156)
[  118.959] [t52660] Script: fake hand 0 to the foe's head: grab point 3.4 cm from where it should be, 0.0 cm from its collision, shift (-81, -10, 12) cm, player at (722, 442), foe bone at (704, 483, 156)
[  118.959] [t52660] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 2.0 cm from its collision, shift (-10, 2, 20) cm, player at (722, 442), foe bone at (686, 486, 156)
```
- EXPECT FAIL:
```
[  124.126] [t52660] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### quick_strong_b (pass, pass 8 fail 0, spawn 1010 708, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  147.048] [t52660] Grab: left grip on Willie_BP_C_2147475322.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  147.048] [t52660] Grab: right grip on Willie_BP_C_2147475322.CharacterMesh0 bone Head (0.7 cm from the hand), a body: handed to the game's latch
[  147.051] [t52660] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  147.051] [t52660] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  146.839] [t52660] Script: 135 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:47:02.346 UTC)
[  146.839] [t52660] Script: 135 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:47:02.346 UTC)
[  147.061] [t52660] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  147.061] [t52660] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  146.880] [t52660] Script: fake hand 0 to the foe's head: grab point 2.0 cm from where it should be, 0.0 cm from its collision, shift (-58, -21, 20) cm, player at (1010, 708), foe bone at (973, 738, 156)
[  146.880] [t52660] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.3 cm from its collision, shift (-12, -2, 21) cm, player at (1010, 708), foe bone at (956, 732, 156)
[  146.992] [t52660] Script: fake hand 0 to the foe's head: grab point 1.4 cm from where it should be, 0.0 cm from its collision, shift (-58, -25, 18) cm, player at (1010, 708), foe bone at (973, 738, 156)
[  146.992] [t52660] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.0 cm from its collision, shift (-12, -2, 21) cm, player at (1010, 708), foe bone at (956, 732, 156)
```
- EXPECT FAIL: none

### two_hand_head_70_b (pass, pass 5 fail 0, spawn 945 490, fps 71.2)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  166.054] [t52660] Grab: left grip on Willie_BP_C_2147474255.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  166.055] [t52660] Grab: right grip on Willie_BP_C_2147474255.CharacterMesh0 bone Head (1.9 cm from the hand), a body: handed to the game's latch
[  166.058] [t52660] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  166.058] [t52660] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  167.377] [t52660] Joints: Willie_BP_C_2147474255's neck snaps (quick twist: both wrists 40 deg in 0.60 s, his neck 70 deg from straight; health 69, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 28)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  165.831] [t52660] Script: 154 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:47:21.338 UTC)
[  165.831] [t52660] Script: 154 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:47:21.338 UTC)
[  166.067] [t52660] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  166.067] [t52660] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  165.887] [t52660] Script: fake hand 0 to the foe's head: grab point 1.8 cm from where it should be, 6.7 cm from its collision, shift (-38, -46, 25) cm, player at (945, 490), foe bone at (905, 502, 156)
[  165.887] [t52660] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 3.6 cm from its collision, shift (-4, -7, 20) cm, player at (945, 490), foe bone at (892, 490, 156)
[  165.998] [t52660] Script: fake hand 0 to the foe's head: grab point 2.2 cm from where it should be, 7.9 cm from its collision, shift (-37, -43, 25) cm, player at (945, 490), foe bone at (904, 503, 156)
[  165.998] [t52660] Script: fake hand 1 to the foe's head: grab point 0.4 cm from where it should be, 7.2 cm from its collision, shift (-5, -6, 20) cm, player at (945, 490), foe bone at (891, 491, 156)
```
- EXPECT FAIL: none

### one_hand_wrench (pass, pass 4 fail 0, spawn 923 927, fps 71.8)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  187.581] [t52660] Grab: right grip on Willie_BP_C_2147472771.CharacterMesh0 bone neck_02 (1.7 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### neck_deep (FAIL, pass 6 fail 1, spawn 722 442, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  208.721] [t52660] Grab: right grip on Willie_BP_C_2147471644.CharacterMesh0 bone Head (7.1 cm from the hand), a body: handed to the game's latch
[  208.724] [t52660] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL:
```
[  210.137] [t52660] EXPECT FAIL: grab_palm_in_r >= -1.5 (is -3.16146) - drawn palm on his skin, not short of it (fingers close on him)
```

### neck10 (pass, pass 8 fail 0, spawn 1010 708, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  229.792] [t52660] Grab: right grip on Willie_BP_C_2147470569.CharacterMesh0 bone hand_l (9.3 cm from the hand), a body: handed to the game's latch
[  229.795] [t52660] Grab: right hand: the game latched bone hand_l (the mod picked hand_l; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### chest10 (pass, pass 8 fail 0, spawn 722 442, fps 71.7)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  246.790] [t52660] Grab: right grip on Willie_BP_C_2147469506.CharacterMesh0 bone upperarm_r (10.1 cm from the hand), a body: handed to the game's latch
[  246.792] [t52660] Grab: right hand: the game latched bone clavicle_r (the mod picked upperarm_r; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines:
```
[  246.803] [t52660] Body grab: right hand: the game holds bone clavicle_r, the mod's pick was upperarm_r; the hold now counts clavicle_r
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### neck_drag (pass, pass 4 fail 0, spawn 945 490, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  262.884] [t52660] Grab: right grip on Willie_BP_C_2147468462.CharacterMesh0 bone Head (1.0 cm from the hand), a body: handed to the game's latch
[  262.886] [t52660] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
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

### quick_weak (pass, pass 5 fail 0, spawn 945 490, fps 71.6)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   28.238] [t43444] Grab: left grip on Willie_BP_C_2147481929.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[   28.239] [t43444] Grab: right grip on Willie_BP_C_2147481929.CharacterMesh0 bone Head (1.6 cm from the hand), a body: handed to the game's latch
[   28.242] [t43444] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[   28.242] [t43444] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[   28.768] [t43444] Joints: Willie_BP_C_2147481929's neck snaps (quick twist: both wrists 50 deg in 0.52 s, his neck 12 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 81)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   28.029] [t43444] Script: 20 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:49:39.267 UTC)
[   28.029] [t43444] Script: 20 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:49:39.267 UTC)
[   28.251] [t43444] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[   28.251] [t43444] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   28.070] [t43444] Script: fake hand 0 to the foe's head: grab point 5.3 cm from where it should be, 2.2 cm from its collision, shift (-27, -58, 22) cm, player at (945, 490), foe bone at (900, 486, 156)
[   28.070] [t43444] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 1.4 cm from its collision, shift (-4, -12, 20) cm, player at (945, 490), foe bone at (891, 471, 156)
[   28.181] [t43444] Script: fake hand 0 to the foe's head: grab point 5.3 cm from where it should be, 2.4 cm from its collision, shift (-23, -55, 19) cm, player at (945, 490), foe bone at (900, 486, 156)
[   28.181] [t43444] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 1.7 cm from its collision, shift (-4, -12, 20) cm, player at (945, 490), foe bone at (891, 471, 156)
```
- EXPECT FAIL: none

### quick_strong (FAIL, pass 7 fail 2, spawn 722 1001, fps 72)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   48.272] [t43444] Grab: left grip on Willie_BP_C_2147480549.CharacterMesh0 bone neck_02 (6.4 cm from the hand), a body: handed to the game's latch
[   48.272] [t43444] Grab: right grip on Willie_BP_C_2147480549.CharacterMesh0 bone Head (2.4 cm from the hand), a body: handed to the game's latch
[   48.275] [t43444] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze (fake hand 0 lines, 84): first (691.0, 963.0, 160.0), last (702.0, 960.0, 144.0), farthest from first 56 cm
- "the game holds bone" lines: none
- "nothing to grab" lines:
```
[   48.633] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147480549.Threat Detector still, (not scenery) Willie_BP_C_2147480549.CollisionCylinder still, (not scenery) AI_BP_C_2147480517.Sphere still, (not scenery) AI_BP_C_2147480534.Sphere still, (not scenery) )
[   49.008] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147480549.Threat Detector still, (not scenery) Willie_BP_C_2147480549.CollisionCylinder still, (not scenery) AI_BP_C_2147480517.Sphere still, (not scenery) AI_BP_C_2147480534.Sphere still, (not scenery) )
[   49.383] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147480549.Threat Detector still, (not scenery) Willie_BP_C_2147480549.CollisionCylinder still, (not scenery) AI_BP_C_2147480517.Sphere still, (not scenery) AI_BP_C_2147480534.Sphere still, (not scenery) )
[   49.744] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147480549.Threat Detector still, (not scenery) Willie_BP_C_2147480549.CollisionCylinder still, (not scenery) AI_BP_C_2147480517.Sphere still, (not scenery) AI_BP_C_2147480534.Sphere still, (not scenery) )
[   50.119] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147480549.Threat Detector still, (not scenery) Willie_BP_C_2147480549.CollisionCylinder still, (not scenery) AI_BP_C_2147480517.Sphere still, (not scenery) AI_BP_C_2147480534.Sphere still, (not scenery) )
[   50.480] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147480549.Threat Detector still, (not scenery) Willie_BP_C_2147480549.CollisionCylinder still, (not scenery) AI_BP_C_2147480517.Sphere still, (not scenery) AI_BP_C_2147480534.Sphere still, (not scenery) )
[   50.841] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480517.Sphere still, (not scenery) AI_BP_C_2147480534.Sphere still, (not scenery) )
[   51.202] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480517.Sphere still, (not scenery) )
[   51.577] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480517.Sphere still, (not scenery) )
[   51.938] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480517.Sphere still, (not scenery) AI_BP_C_2147480534.Sphere still, (not scenery) )
[   52.299] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480517.Sphere still, (not scenery) AI_BP_C_2147480534.Sphere still, (not scenery) )
[   52.674] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147480517.Sphere still, (not scenery) AI_BP_C_2147480534.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   48.063] [t43444] Script: 40 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:49:59.301 UTC)
[   48.063] [t43444] Script: 40 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:49:59.301 UTC)
[   48.285] [t43444] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[   48.521] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (1)
[   48.896] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[   49.271] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   49.632] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   50.007] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   50.368] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   50.729] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   51.090] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   51.465] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   51.826] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   52.187] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   52.562] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   48.104] [t43444] Script: fake hand 0 to the foe's head: grab point 4.0 cm from where it should be, 3.9 cm from its collision, shift (23, -56, 1) cm, player at (722, 1001), foe bone at (693, 966, 155)
[   48.104] [t43444] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.0 cm from its collision, shift (3, -10, 20) cm, player at (722, 1001), foe bone at (698, 949, 156)
[   48.215] [t43444] Script: fake hand 0 to the foe's head: grab point 2.2 cm from where it should be, 0.0 cm from its collision, shift (28, -54, 6) cm, player at (722, 1001), foe bone at (693, 965, 156)
[   48.215] [t43444] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.0 cm from its collision, shift (3, -11, 20) cm, player at (722, 1001), foe bone at (698, 949, 156)
```
- EXPECT FAIL:
```
[   53.382] [t43444] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### two_hand_head_70 (FAIL, pass 4 fail 3, spawn 1010 708, fps 71.9)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[   73.334] [t43444] Grab: left grip on Willie_BP_C_2147479410.CharacterMesh0 bone upperarm_r (9.1 cm from the hand), a body: handed to the game's latch
[   73.335] [t43444] Grab: right grip on Willie_BP_C_2147479410.CharacterMesh0 bone Head (0.6 cm from the hand), a body: handed to the game's latch
[   73.337] [t43444] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze (fake hand 0 lines, 138): first (975.0, 740.0, 160.0), last (976.0, 738.0, 143.0), farthest from first 56 cm
- "the game holds bone" lines: none
- "nothing to grab" lines:
```
[   74.070] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479378.Sphere still, (not scenery) AI_BP_C_2147479395.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   74.432] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479378.Sphere still, (not scenery) AI_BP_C_2147479395.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   74.781] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479378.Sphere still, (not scenery) AI_BP_C_2147479395.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   75.153] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479378.Sphere still, (not scenery) AI_BP_C_2147479395.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   75.528] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479378.Sphere still, (not scenery) AI_BP_C_2147479395.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   75.903] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479378.Sphere still, (not scenery) AI_BP_C_2147479395.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   76.264] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479378.Sphere still, (not scenery) AI_BP_C_2147479395.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   76.625] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479378.Sphere still, (not scenery) AI_BP_C_2147479395.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   77.001] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479378.Sphere still, (not scenery) AI_BP_C_2147479395.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   77.362] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479378.Sphere still, (not scenery) AI_BP_C_2147479395.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
[   77.736] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) AI_BP_C_2147479378.Sphere still, (not scenery) AI_BP_C_2147479395.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[   73.125] [t43444] Script: 65 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:50:24.364 UTC)
[   73.125] [t43444] Script: 65 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:50:24.364 UTC)
[   73.347] [t43444] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
[   73.583] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[   73.958] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (2)
[   74.319] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[   74.680] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[   75.041] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[   75.416] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[   75.791] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[   76.152] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[   76.513] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[   76.888] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[   77.250] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[   77.625] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[   73.166] [t43444] Script: fake hand 0 to the foe's head: grab point 2.7 cm from where it should be, 0.0 cm from its collision, shift (-47, -25, -6) cm, player at (1010, 708), foe bone at (978, 736, 156)
[   73.167] [t43444] Script: fake hand 1 to the foe's head: grab point 0.2 cm from where it should be, 0.4 cm from its collision, shift (-7, -4, 22) cm, player at (1010, 708), foe bone at (961, 731, 156)
[   73.277] [t43444] Script: fake hand 0 to the foe's head: grab point 1.6 cm from where it should be, 0.7 cm from its collision, shift (-45, -22, -6) cm, player at (1010, 708), foe bone at (977, 736, 156)
[   73.278] [t43444] Script: fake hand 1 to the foe's head: grab point 0.1 cm from where it should be, 0.0 cm from its collision, shift (-8, -4, 22) cm, player at (1010, 708), foe bone at (961, 731, 156)
```
- EXPECT FAIL:
```
[   78.444] [t43444] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### two_hand_head (pass, pass 5 fail 0, spawn 482 958, fps 71.7)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  104.331] [t43444] Grab: left grip on Willie_BP_C_2147478215.CharacterMesh0 bone Head (1.0 cm from the hand), a body: handed to the game's latch
[  104.332] [t43444] Grab: right grip on Willie_BP_C_2147478215.CharacterMesh0 bone Head (0.2 cm from the hand), a body: handed to the game's latch
[  104.335] [t43444] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  104.335] [t43444] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  105.638] [t43444] Joints: Willie_BP_C_2147478215's neck snaps (quick twist: both wrists 60 deg in 0.60 s, his neck -41 deg from straight; health 74, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 0)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  104.122] [t43444] Script: 96 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:50:55.360 UTC)
[  104.122] [t43444] Script: 96 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:50:55.361 UTC)
[  104.344] [t43444] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  104.344] [t43444] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  104.164] [t43444] Script: fake hand 0 to the foe's head: grab point 1.0 cm from where it should be, 1.5 cm from its collision, shift (-13, 53, 12) cm, player at (481, 958), foe bone at (494, 959, 150)
[  104.164] [t43444] Script: fake hand 1 to the foe's head: grab point 1.2 cm from where it should be, 0.0 cm from its collision, shift (-27, 9, 15) cm, player at (481, 958), foe bone at (503, 973, 150)
[  104.275] [t43444] Script: fake hand 0 to the foe's head: grab point 2.3 cm from where it should be, 0.0 cm from its collision, shift (-11, 53, 14) cm, player at (482, 958), foe bone at (492, 959, 149)
[  104.275] [t43444] Script: fake hand 1 to the foe's head: grab point 0.6 cm from where it should be, 1.8 cm from its collision, shift (-29, 9, 13) cm, player at (482, 958), foe bone at (502, 974, 149)
```
- EXPECT FAIL: none

### quick_weak_b (pass, pass 5 fail 0, spawn 482 958, fps 68.4)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  126.343] [t43444] Grab: left grip on Willie_BP_C_2147476636.CharacterMesh0 bone Head (3.3 cm from the hand), a body: handed to the game's latch
[  126.343] [t43444] Grab: right grip on Willie_BP_C_2147476636.CharacterMesh0 bone Head (0.0 cm from the hand), a body: handed to the game's latch
[  126.347] [t43444] Grab: left hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
[  126.347] [t43444] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 1, largest 8.2 cm
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  126.858] [t43444] Joints: Willie_BP_C_2147476636's neck snaps (quick twist: both wrists 51 deg in 0.50 s, his neck 35 deg from straight; health 20, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 94)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  126.120] [t43444] Script: 118 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:51:17.359 UTC)
[  126.120] [t43444] Script: 118 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:51:17.359 UTC)
[  126.356] [t43444] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  126.356] [t43444] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  126.175] [t43444] Script: fake hand 0 to the foe's head: grab point 4.2 cm from where it should be, 6.9 cm from its collision, shift (18, -8, 23) cm, player at (482, 958), foe bone at (490, 904, 156)
[  126.175] [t43444] Script: fake hand 1 to the foe's head: grab point 4.2 cm from where it should be, 2.2 cm from its collision, shift (-26, -14, 22) cm, player at (482, 958), foe bone at (505, 914, 156)
[  126.286] [t43444] Script: fake hand 0 to the foe's head: grab point 3.2 cm from where it should be, 3.5 cm from its collision, shift (7, -4, 21) cm, player at (482, 958), foe bone at (493, 905, 155)
[  126.287] [t43444] Script: fake hand 1 to the foe's head: grab point 3.0 cm from where it should be, 0.0 cm from its collision, shift (-33, -27, 21) cm, player at (482, 958), foe bone at (504, 918, 155)
```
- EXPECT FAIL: none

### quick_strong_b (FAIL, pass 6 fail 2, spawn 433 708, fps 71.4)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  147.342] [t43444] Grab: left grip on Willie_BP_C_2147475307.CharacterMesh0 bone upperarm_l (12.5 cm from the hand), a body: handed to the game's latch
[  147.342] [t43444] Grab: right grip on Willie_BP_C_2147475307.CharacterMesh0 bone Head (2.8 cm from the hand), a body: handed to the game's latch
[  147.345] [t43444] Grab: left hand: the game latched bone Head (the mod picked upperarm_l; neck only within the aimed-hand 10 cm)
[  147.345] [t43444] Grab: right hand: the game latched bone Head (the mod picked Head; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 1, largest 4.6 cm
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines:
```
[  147.354] [t43444] Body grab: left hand: the game holds bone Head, the mod's pick was upperarm_l; the hold now counts Head
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines:
```
[  147.870] [t43444] Joints: Willie_BP_C_2147475307's neck snaps (quick twist: both wrists 50 deg in 0.51 s, his neck 5 deg from straight; health 50, Fallen 0 Downed 0 Give Up 0 Asleep 0 DED 0, consciousness 0)
```
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  147.118] [t43444] Script: 139 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:51:38.357 UTC)
[  147.118] [t43444] Script: 139 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:51:38.357 UTC)
[  147.354] [t43444] Script: fake hand 0 holds something: stops following the foe's head (after 0 regrip(s))
[  147.354] [t43444] Script: fake hand 1 holds something: stops following the foe's head (after 0 regrip(s))
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  147.174] [t43444] Script: fake hand 0 to the foe's head: grab point 5.2 cm from where it should be, 1.1 cm from its collision, shift (50, 25, 6) cm, player at (433, 708), foe bone at (468, 670, 157)
[  147.174] [t43444] Script: fake hand 1 to the foe's head: grab point 1.7 cm from where it should be, 2.1 cm from its collision, shift (9, -2, 22) cm, player at (433, 708), foe bone at (485, 675, 157)
[  147.285] [t43444] Script: fake hand 0 to the foe's head: grab point 7.8 cm from where it should be, 0.0 cm from its collision, shift (49, 34, 3) cm, player at (433, 708), foe bone at (472, 674, 155)
[  147.285] [t43444] Script: fake hand 1 to the foe's head: grab point 5.2 cm from where it should be, 1.2 cm from its collision, shift (10, -1, 23) cm, player at (433, 708), foe bone at (489, 679, 155)
```
- EXPECT FAIL:
```
[  147.744] [t43444] EXPECT FAIL: foe_cons > 30 (is 0.00933254) - (rig) he is still awake right before the twist
[  149.664] [t43444] EXPECT FAIL: neck_snaps = 0 (is 1) - a quick 50 deg twist does not snap an awake, unhurt foe
```

### two_hand_head_70_b (FAIL, pass 3 fail 5, spawn 460 477, fps 69.7)
- grabbed both: yes
- hand latches (Grab ... bone):
```
[  168.333] [t43444] Grab: left grip on Willie_BP_C_2147473932.CharacterMesh0 bone clavicle_l (0.0 cm from the hand), a body: handed to the game's latch
[  168.334] [t43444] Grab: right grip on Willie_BP_C_2147473932.CharacterMesh0 bone calf_l (23.8 cm from the hand), a body: handed to the game's latch
[  168.348] [t43444] Grab: left hand: the game latched bone neck_02 (the mod picked clavicle_l; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 2, largest 4.4 cm
- foe head after the squeeze (fake hand 0 lines, 183): first (474.0, 486.0, 95.0), last (474.0, 528.0, 160.0), farthest from first 77 cm
- foe head after the squeeze (fake hand 1 lines, 183): first (462.0, 498.0, 95.0), last (458.0, 522.0, 159.0), farthest from first 72 cm
- "the game holds bone" lines:
```
[  168.359] [t43444] Body grab: left hand: the game holds bone neck_02, the mod's pick was clavicle_l; the hold now counts neck_02
```
- "nothing to grab" lines:
```
[  169.068] [t43444] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147473932.CharacterMesh0:hand_l still, (not scenery) Willie_BP_C_2147473932.CharacterMesh0:hand_l still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) Willie_BP_C_2147473932.CollisionCylinder still, (not scenery) Willie_BP_C_2147473932.CharacterMesh0:hand_l still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) )
[  169.429] [t43444] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) )
[  169.443] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) )
[  169.804] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) )
[  169.805] [t43444] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) )
[  170.179] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) )
[  170.180] [t43444] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) )
[  170.540] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) )
[  170.541] [t43444] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) )
[  170.901] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) )
[  170.902] [t43444] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) )
[  171.263] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) )
[  171.264] [t43444] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) )
[  171.638] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) )
[  171.638] [t43444] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) )
[  172.013] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) )
[  172.013] [t43444] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) )
[  172.374] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) )
[  172.374] [t43444] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) )
[  172.735] [t43444] Grab: left grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) LightDetectorCollider_GEN_VARIABLE_BP_LightDetectionCollider_Sphere_C_CAT_17.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) )
[  172.735] [t43444] Grab: right grip squeezed, nothing to grab within 18 cm (overlapping: BP_LightDetectionCollider_Box_C_3.Box still, (not scenery) BP_LightDetectionCollider_Sphere_C_1.Sphere still, (not scenery) BP_LightDetectionCollider_Sphere_C_7.Sphere still, (not scenery) AI_BP_C_2147473917.Sphere still, (not scenery) Willie_BP_C_2147473932.Threat Detector still, (not scenery) AI_BP_C_2147473937.Sphere still, (not scenery) BP_SpawnerPoint_Willies_C_5.Sphere still, (not scenery) )
```
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines:
```
[  168.123] [t43444] Script: 160 s: hsvr.hand_to_foe_bone 0 9 head 9 regrip (08:51:59.362 UTC)
[  168.123] [t43444] Script: 160 s: hsvr.hand_to_foe_bone 1 9 head 9 regrip (08:51:59.362 UTC)
[  168.581] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (1)
[  168.581] [t43444] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (1)
[  168.956] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (2)
[  168.956] [t43444] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (another bone); opens and tries again (2)
[  169.317] [t43444] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  169.331] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (3)
[  169.692] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  169.692] [t43444] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (4)
[  170.067] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  170.067] [t43444] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (5)
[  170.428] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  170.428] [t43444] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (6)
[  170.789] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  170.790] [t43444] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (7)
[  171.150] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  171.151] [t43444] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (8)
[  171.525] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  171.526] [t43444] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (9)
[  171.901] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  171.901] [t43444] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (10)
[  172.262] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  172.262] [t43444] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (11)
[  172.623] [t43444] Script: fake hand 0: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
[  172.623] [t43444] Script: fake hand 1: no hold on his head 0.25 s after the squeeze (missed); opens and tries again (12)
```
- fake hand distance to collision, last 0.2 s before the squeeze:
```
[  168.165] [t43444] Script: fake hand 0 to the foe's head: grab point 10.1 cm from where it should be, 17.1 cm from its collision, shift (-51, -12, -39) cm, player at (460, 477), foe bone at (470, 469, 101)
[  168.165] [t43444] Script: fake hand 1 to the foe's head: grab point 19.2 cm from where it should be, 22.0 cm from its collision, shift (-11, -51, -34) cm, player at (460, 477), foe bone at (457, 481, 101)
[  168.276] [t43444] Script: fake hand 0 to the foe's head: grab point 8.5 cm from where it should be, 15.4 cm from its collision, shift (-35, -1, -43) cm, player at (460, 477), foe bone at (476, 472, 88)
[  168.276] [t43444] Script: fake hand 1 to the foe's head: grab point 13.1 cm from where it should be, 17.4 cm from its collision, shift (-4, -46, -56) cm, player at (460, 477), foe bone at (465, 486, 87)
```
- EXPECT FAIL:
```
[  178.437] [t43444] EXPECT FAIL: grab_head_r = 1 (is 0) - the right hand is on his head, not a shoulder or arm
[  178.437] [t43444] EXPECT FAIL: grab_head_l = 1 (is 0) - the left hand is on his head, not a shoulder or arm
```

### one_hand_wrench (pass, pass 4 fail 0, spawn 482 958, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  202.899] [t43444] Grab: right grip on Willie_BP_C_2147472119.CharacterMesh0 bone neck_02 (0.9 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### neck_deep (FAIL, pass 6 fail 1, spawn 433 708, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  223.808] [t43444] Grab: right grip on Willie_BP_C_2147471002.CharacterMesh0 bone neck_01 (2.5 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines:
```
[  223.821] [t43444] Body grab: right hand: the game holds bone neck_02, the mod's pick was neck_01; the hold now counts neck_02
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL:
```
[  225.210] [t43444] EXPECT FAIL: grab_palm_in_r >= -1.5 (is -6.30179) - drawn palm on his skin, not short of it (fingers close on him)
```

### neck10 (pass, pass 8 fail 0, spawn 482 958, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  244.822] [t43444] Grab: right grip on Willie_BP_C_2147469988.CharacterMesh0 bone upperarm_l (8.9 cm from the hand), a body: handed to the game's latch
[  244.826] [t43444] Grab: right hand: the game latched bone clavicle_l (the mod picked upperarm_l; neck only within the aimed-hand 10 cm)
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines:
```
[  244.835] [t43444] Body grab: right hand: the game holds bone clavicle_l, the mod's pick was upperarm_l; the hold now counts clavicle_l
```
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none

### chest10 (pass, pass 8 fail 0, spawn 1010 708, fps 72)
- grabbed both: no (right)
- hand latches (Grab ... bone):
```
[  261.826] [t43444] Grab: right grip on Willie_BP_C_2147468846.CharacterMesh0 bone spine_04 (3.3 cm from the hand), a body: handed to the game's latch
[  261.829] [t43444] Grab: right hand: the game latched bone spine_04 (the mod picked spine_04; neck only within the aimed-hand 10 cm)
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
[  277.894] [t43444] Grab: right grip on Willie_BP_C_2147467821.CharacterMesh0 bone neck_02 (1.4 cm from the hand), a body: handed to the game's latch
```
- player_hold put-backs: 0
- foe head after the squeeze: no fake-hand lines
- "the game holds bone" lines: none
- "nothing to grab" lines: none
- "Joints: ... neck snaps" lines: none
- "regrip" / "opens and tries again" / "stops following" lines: none
- fake hand distance to collision, last 0.2 s before the squeeze: none
- EXPECT FAIL: none
