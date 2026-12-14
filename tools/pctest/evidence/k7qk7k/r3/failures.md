# sweep-k7qk7k-reg-2026-12-11T092804Z

132 cases: 117 pass (of which 4 LEAK: fail shared, pass fresh), 15 fail/timeout in the final run, 0 only SLOW.

## Failed or timed out (final run)

### reg-crossbow__xbow_r - FAIL (fresh run: passed 19 failed 3, result FAIL, 43 s, spawn 722 1001, min fps 68.8)

Failed expects:
```
[   46.770] [t51992] EXPECT FAIL: bolt_l = 1 (is 0) - bolt from quiver
[   46.770] [t51992] EXPECT FAIL: xbow_quiver = 19 (is 20) - one fewer
[   50.770] [t51992] EXPECT FAIL: xbow_bolt = 1 (is 0) - bolt in the cradle
```
40 log lines before the first failure:
```
[   46.105] [t51992] AiSee: 46.10 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 3 gripL 5 massR 1.516 lenR 49.91 lenL 30.56 combat 0 tip  (659,952,175) 26 cm/s
[   46.105] [t51992] AiSee: 46.10 foe Willie_BP_C_2147482002: tip->chest 276 cm closing -12 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.04634 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 1 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 
[   46.132] [t51992] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   46.135] [t51992] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -159, chest -163, hips -163 (chest -0 from hips)
[   46.135] [t51992] Pose: wrists: left twist 1 deg, bend 84 deg; right twist -35 deg, bend 30 deg (twist before the forearm's share)
[   46.135] [t51992] Pose: actor (722, 1001, 86) heading -163, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (730, 1022, 100) target (731, 1022, 101), hand_r (696, 956, 135) target (696, 956, 137)
[   46.188] [t51992] Stamina: right hand (flat arm): bar 100.0, burn 5.85 = joint 12 + 129 (read; 8 N, 0.9 N m) x 0.01 x Muscle Rate 0.38 -> 0.88 x twist 1.00 (gate 0) x 3.0 x weapon tier 1.00 x swing cap 1.56, joint read / tuning gain 1.00; game's swing burn 0.76 a second, Stamina Burn 0.71, Aim Swing Speed 0
[   46.298] [t51992] Whoosh: left Shield_Buckler_3_C_2147481932 (VR hand, B&S 300-1400 cm/s): whoosh point speed max 613 cm/s, intensity max 0.04, volume max 0.00, sliding 0/38 ticks
[   46.343] [t51992] Pose: left shoulder reaches 3%: 0.3 cm forward of where the chest has it; last frame's prediction off by 0.1 cm
[   46.383] [t51992] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   46.383] [t51992] Grip: left spring mass 1.66 kg force 0 gap 7.0 cm slip 0.00, weapon 7 cm from hand, simulating 1, scale 1.00; right spring mass 1.76 kg force 0 gap 0.2 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   46.383] [t51992] Grip: contacts: his bodies within 4 cm of the weapon axis: hand_r 0.5, 
[   46.383] [t51992] Grip: contacts: overlapping components: BaseMesh touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; BaseMesh touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sph
[   46.383] [t51992] Grip: left weapon at (725, 1017, 100), hand at (730, 1022, 100), visible 1, joint between BaseMesh:None CharacterMesh0:hand_l 
[   46.383] [t51992] Grip: left joint stretch 1.3 cm (-0.5, -0.5, -1.1) world, (0.9, -0.9, -0.3) hand frame, hand anchor Pos2 (-0.0, -0.0, 0.1) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 6, posed mesh is the joint's 1, hand bones apart 0.0]
[   46.383] [t51992] Grip: left turning error 129.1 deg
[   46.383] [t51992] Hold: left point held 1.3 cm and 1.0 deg behind the controller, hand force 5 N, torque 0.4 N m, dt 0.0144, stopped 1.3 cm, hand on weapon 1.00, contact miss 0.00 cm
[   46.383] [t51992] Grip: left bodies: hand body centre (7.3, 0.0, 0.0) in the hand bone's frame, weapon body centre (-8.0, 0.0, -0.0) in its frame
[   46.383] [t51992] Grip: right weapon at (685, 957, 135), hand at (693, 955, 135), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   46.383] [t51992] Grip: right joint stretch 1.2 cm (0.0, 0.0, -1.2) world, (-0.2, -1.2, -0.2) hand frame, hand anchor Pos2 (-0.0, -0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 6, posed mesh is the joint's 1, hand bones apart 0.0]
[   46.383] [t51992] Grip: right turning error 0.0 deg
[   46.383] [t51992] Hold: right point held 1.2 cm and 0.6 deg behind the controller, hand force 8 N, torque 0.9 N m, dt 0.0144, stopped 1.2 cm, hand on weapon 1.00, contact miss 0.00 cm
[   46.383] [t51992] Grip: right bodies: hand body centre (-7.3, 0.0, 0.0) in the hand bone's frame, weapon body centre (1.1, -0.0, 8.5) in its frame
[   46.385] [t51992] Test: xbow_hand left: target 5, grab point 0.0 cm from it
[   46.385] [t51992] Hold: left drawn hand 0.1 cm / 0 deg from its grip on Shield_Buckler_3_C_2147481932; item 1.3 cm from your controller
[   46.385] [t51992] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -156, chest -163, hips -163 (chest +0 from hips)
[   46.385] [t51992] Pose: wrists: left twist 1 deg, bend 89 deg; right twist -35 deg, bend 30 deg (twist before the forearm's share)
[   46.385] [t51992] Pose: actor (722, 1001, 86) heading -163, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (730, 1022, 100) target (731, 1023, 102), hand_r (693, 955, 135) target (693, 955, 136)
[   46.465] [t51992] Turn: view straight ahead -90, body -163 (-73 from it), crouch 0 cm
[   46.466] [t51992] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   46.492] [t51992] Body: actor (722, 1001, 86) pelvis (722, 1001, 96) head (707, 996, 158) hand_l (730, 1022, 100) hand_r (692, 955, 135) | head above actor 72 cm, physics pelvis 0
[   46.593] [t51992] Pose: anchor (722, 991, 169) base yaw -90 (camera yaw -163), camera (875, 1018, 214), head bone found, first person
[   46.605] [t51992] Hold: left Shield_Buckler_3_C_2147481932 (flat arm, one hand on its handle): grip 1.3 cm / 1 deg off (0 past the wrist's limit); pull 1508 N/m, 151 N s/m (cap 4685 N), turn 18.0 N m/rad, 1.80 N m s/rad (cap 17.2 N m: its weight about the grip 1.1 of his 17.2, the heavy-weapon cut x1.00 on the rest; 0% into the wrist's edge); carried 5 N, 0.4 N m | pull along the joint's X/Y/Z 
[   46.605] [t51992] AiSee: 46.61 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 3 gripL 5 massR 1.516 lenR 49.91 lenL 30.56 combat 0 tip  (655,951,174) 4 cm/s
[   46.605] [t51992] AiSee: 46.61 foe Willie_BP_C_2147482002: tip->chest 277 cm closing -2 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.04634 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 1 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0
[   46.646] [t51992] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   46.648] [t51992] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -153, chest -163, hips -163 (chest -0 from hips)
[   46.648] [t51992] Pose: wrists: left twist 1 deg, bend 91 deg; right twist -35 deg, bend 30 deg (twist before the forearm's share)
[   46.648] [t51992] Pose: actor (722, 1001, 86) heading -163, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (730, 1022, 100) target (731, 1023, 102), hand_r (692, 955, 135) target (692, 955, 136)
[   46.770] [t51992] Script: 39 s: hsvr.expect bolt_l = 1 bolt from quiver (09:33:34.040 UTC)
```

### reg-crossbow__xbow_l - FAIL (fresh run: passed 18 failed 3, result FAIL, 45 s, spawn 482 958, min fps 69.3)

Failed expects:
```
[   51.486] [t23868] EXPECT FAIL: bolt_r = 1 (is 0) - bolt from quiver
[   51.486] [t23868] EXPECT FAIL: xbow_quiver = 19 (is 20) - one fewer
[   55.486] [t23868] EXPECT FAIL: xbow_bolt = 1 (is 0) - bolt in the cradle
```
40 log lines before the first failure:
```
[   50.905] [t23868] Grip: right turning error 130.7 deg
[   50.905] [t23868] Hold: right point held 1.5 cm and 0.8 deg behind the controller, hand force 5 N, torque 0.4 N m, dt 0.0147, stopped 1.5 cm, hand on weapon 1.00, contact miss 0.00 cm
[   50.905] [t23868] Grip: right bodies: hand body centre (-7.3, -0.0, -0.0) in the hand bone's frame, weapon body centre (-8.0, 0.0, -0.0) in its frame
[   50.908] [t23868] Hold: left drawn hand 0.0 cm / 0 deg from its grip on BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147481741; item 1.2 cm from your controller
[   50.908] [t23868] Test: xbow_hand right: target 5, grab point 0.2 cm from it
[   51.014] [t23868] Whoosh: right Shield_Buckler_3_C_2147481925 (VR hand, B&S 300-1400 cm/s): whoosh point speed max 650 cm/s, intensity max 0.06, volume max 0.00, sliding 0/38 ticks
[   51.043] [t23868] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   51.057] [t23868] Stance: left hand -21 cm ahead of you, 48 cm above your middle, blade 0.23 ahead 0.80 up, hand 1 cm/s (by your view)
[   51.101] [t23868] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -23, chest -115, hips -115 (chest -0 from hips)
[   51.101] [t23868] Pose: wrists: left twist 35 deg, bend 30 deg; right twist 45 deg, bend 81 deg (twist before the forearm's share)
[   51.101] [t23868] Pose: actor (482, 958, 86) heading -115, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (436, 945, 135) target (436, 945, 136), hand_r (478, 976, 100) target (478, 976, 101)
[   51.168] [t23868] Hold: left BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147481741 (flat arm, one hand on its grip): grip 1.2 cm / 0 deg off (0 past the wrist's limit); pull 1828 N/m, 183 N s/m (cap 4831 N), turn 37.6 N m/rad, 3.76 N m s/rad (cap 16.9 N m: its weight about the grip 0.8 of his 17.9, the heavy-weapon cut x0.94 on the rest; 0% into the wrist's edge); carried 9 N, 0.9 N m | pull alon
[   51.210] [t23868] Stamina: left hand (flat arm): bar 100.0, burn 5.92 = joint 12 + 131 (read; 9 N, 1.0 N m) x 0.01 x Muscle Rate 0.38 -> 0.88 x twist 1.00 (gate 0) x 3.0 x weapon tier 1.00 x swing cap 1.56, joint read / tuning gain 1.00; game's swing burn 0.74 a second, Stamina Burn 0.71, Aim Swing Speed 0
[   51.291] [t23868] Vignette values: consciousness 94.9, wake up rate 1.00, temperature 1.33
[   51.291] [t23868] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.05, ArmLSta 0.06, ArmRSta 0.03, Vignette_Hot 0.04
[   51.293] [t23868] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   51.307] [t23868] AiSee: 51.31 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 5 gripL 3 massR 1.116 lenR 0 lenL 49.91 combat 0 tip  (459,958,124) 0 cm/s
[   51.307] [t23868] AiSee: 51.31 foe Willie_BP_C_2147481994: tip->chest 143 cm closing -0 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 3 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 
[   51.364] [t23868] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -18, chest -115, hips -115 (chest +0 from hips)
[   51.364] [t23868] Pose: wrists: left twist 35 deg, bend 30 deg; right twist 45 deg, bend 81 deg (twist before the forearm's share)
[   51.364] [t23868] Pose: actor (482, 958, 86) heading -115, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (436, 945, 135) target (436, 945, 136), hand_r (478, 976, 100) target (478, 976, 101)
[   51.418] [t23868] Grip: left spring mass 1.76 kg force 0 gap 0.3 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00; right spring mass 1.66 kg force 0 gap 7.0 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   51.418] [t23868] Grip: contacts: his bodies within 4 cm of the weapon axis: pelvis 1.9, spine_02 3.1, hand_r 0.4, 
[   51.418] [t23868] Grip: contacts: overlapping components: BaseMesh touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; BaseMesh touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sph
[   51.418] [t23868] Grip: left weapon at (437, 937, 134), hand at (436, 945, 135), visible 1, joint between BaseMesh:None CharacterMesh0:hand_l 
[   51.418] [t23868] Grip: left joint stretch 1.2 cm (0.0, -0.0, -1.2) world, (0.3, -1.2, -0.2) hand frame, hand anchor Pos2 (-0.0, 0.0, -0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 6, posed mesh is the joint's 1, hand bones apart 0.0]
[   51.418] [t23868] Grip: left turning error 0.0 deg
[   51.418] [t23868] Hold: left point held 1.2 cm and 0.3 deg behind the controller, hand force 9 N, torque 1.0 N m, dt 0.0134, stopped 1.2 cm, hand on weapon 1.00, contact miss 0.00 cm
[   51.418] [t23868] Grip: left bodies: hand body centre (7.3, -0.0, 0.0) in the hand bone's frame, weapon body centre (1.1, -0.0, 8.5) in its frame
[   51.418] [t23868] Grip: right weapon at (472, 971, 99), hand at (478, 976, 100), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   51.418] [t23868] Grip: right joint stretch 1.4 cm (0.4, -0.3, -1.4) world, (-0.3, -1.4, 0.3) hand frame, hand anchor Pos2 (-0.0, -0.0, 0.1) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 6, posed mesh is the joint's 1, hand bones apart 0.0]
[   51.418] [t23868] Grip: right turning error 130.7 deg
[   51.418] [t23868] Hold: right point held 1.4 cm and 1.0 deg behind the controller, hand force 6 N, torque 0.4 N m, dt 0.0134, stopped 1.4 cm, hand on weapon 1.00, contact miss 0.00 cm
[   51.418] [t23868] Grip: right bodies: hand body centre (-7.3, -0.0, 0.0) in the hand bone's frame, weapon body centre (-8.0, 0.0, -0.0) in its frame
[   51.421] [t23868] Hold: left drawn hand 0.0 cm / 0 deg from its grip on BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147481741; item 1.2 cm from your controller
[   51.421] [t23868] Test: xbow_hand right: target 5, grab point 0.0 cm from it
[   51.431] [t23868] Turn: view straight ahead -40, body -115 (-75 from it), crouch 0 cm
[   51.431] [t23868] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   51.472] [t23868] Body: actor (482, 958, 86) pelvis (482, 958, 96) head (481, 957, 160) hand_l (436, 945, 135) hand_r (478, 976, 100) | head above actor 74 cm, physics pelvis 0
[   51.486] [t23868] Script: 44 s: hsvr.expect bolt_r = 1 bolt from quiver (09:34:41.861 UTC)
```

### reg-crossbow__xbow_roll_p - FAIL (fresh run: passed 6 failed 1, result FAIL, 20 s, spawn 433 708, min fps 72)

Failed expects:
```
[   32.002] [t54168] EXPECT FAIL: xforearm_l < -0.2 (is 0.00712596) - front forearm under the stock
```
40 log lines before the first failure:
```
[   31.450] [t54168] Pose: actor (433, 708, 86) heading -73, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (483, 729, 130) target (491, 744, 112), hand_r (464, 702, 135) target (464, 698, 137)
[   31.462] [t54168] AiSee: 31.46 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 14 gripL 0 massR 1.516 lenR 49.91 lenL 0 combat 0 tip  (485,747,118) 286 cm/s
[   31.462] [t54168] AiSee: 31.46 foe Willie_BP_C_2147481937: tip->chest 276 cm closing 237 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.0201 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 3 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0
[   31.487] [t54168] Perf inside (ms a frame, calls a frame): tick:watch_input 0.05 (1.0), tick:grab_button 0.06 (1.0), tick:test_room_tick 0.04 (1.0), pose:leg_guard 0.03 (1.0), pose:lamp_probe 0.04 (1.0), pose:arms_and_log 0.18 (1.0), anim:pose_body 0.26 (1.0), after:weapon_spring_after_tick 0.22 (1.0)
[   31.487] [t54168] Perf find all (ms a frame, calls a frame): 0.105 ms, 0.55 calls in all: StaticMeshComponent 0.027 (0.06), Willie_BP_C 0.026 (0.15), Blood_BP_P4_C 0.010 (0.05), UI_Dialog_Widget_Fencer_FreeMode_C 0.009 (0.06), AI_BP_C 0.008 (0.06), RunningBlood_BP_C 0.006 (0.05), UI_WIN_C 0.004 (0.03), UI_NextFIght_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), BP_HalfSwor
[   31.487] [t54168] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.94 ms a frame, tick 0.20 (1 calls), before tick 0.12 (682 calls), after tick 0.32 (682 calls), pose 0.25 (682 calls), fingers 0.01 (682 calls), feet 0.01 (682 calls), finger copy 0.02 (682 calls), body hit 0.00 (20 calls); config reads 109 a frame; log 1 lines a frame, 0.007 ms
[   31.487] [t54168] Perf game thread: 6.51 ms CPU a frame (47% busy)
[   31.488] [t54168] Body: actor (433, 708, 86) pelvis (433, 708, 96) head (432, 706, 160) hand_l (477, 725, 127) hand_r (461, 697, 136) | head above actor 74 cm, physics pelvis 0
[   31.489] [t54168] Two hands trail: hands 64.0 cm apart for 32.6 on the weapon, weapon 204 deg/s, main grip 12.2 cm behind, pull 17 N, turn 3.2 N m, hand speeds 0.0 / 2.8 m/s
[   31.520] [t54168] Pose: anchor (443, 708, 169) base yaw 0 (camera yaw -73), camera (422, 858, 214), head bone found, first person
[   31.531] [t54168] Hold: BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147481678 (flat arms, two hands, two handles): right grip 5.4 cm / 3 deg off (0 past the wrist), pull 1975 N/m, turn 14.2 N m/rad, carried 30 N, 4.3 N m; left grip 20.3 cm / 0 deg off (0 past the wrist), pull 701 N/m, turn 18.2 N m/rad, carried 31 N, 1.3 N m; arms K 10491 / 10491, mass at the hand 1.91 / 1.91 kg
[   31.545] [t54168] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   31.572] [t54168] LookDot: Willie_BP_C_2147481937: his AI's own -0.97 -> from your head -0.97 (225 cm)
[   31.574] [t54168] Test: xbow_hand left: target 2, grab point 0.7 cm from it
[   31.585] [t54168] Blocker: right hold stopped 3.5 cm (trails 3.4); along the weapon: BP_LightDetectionCollider_Box_C_3.Box c1 @0-50 cm r14=0; BP_LightDetectionCollider_Sphere_C_1.Sphere c1 @0-50 cm r14=0; BP_LightDetectionCollider_Sphere_C_7.Sphere c1 @0-50 cm r14=0; AI_BP_C_2147481904.Sphere c1 @0-50 cm r14=0; OWN.Threat Detector c1 @0-29 cm r14=0; OWN.CharacterMesh0 c3 @0-37 cm near hand_l 5 
[   31.585] [t54168] Blocker: right joint drive X 967.927/72.5946/363279 (pos 1 vel 1), Y 1424.53/106.84/456552 (1 1), Z 1298.43/97.3823/465182 (1 1) stiffness/damping/max force; limit 40 cm (motions 1 1 1); item 46 cm/s, simulating 1; sphere 0.0 cm from the hold's target
[   31.627] [t54168] Whoosh: right BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147481678 (VR hand, B&S 300-1400 cm/s): whoosh point speed max 528 cm/s, intensity max 0.09, volume max 0.00, sliding 0/37 ticks
[   31.628] [t54168] Grip: left - mass 0.00 kg force 0 gap 0.0 cm slip 0.00, weapon 0 cm from hand, simulating -1, scale 0.00; right spring mass 1.76 kg force 0 gap 0.3 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   31.629] [t54168] Grip: contacts: his bodies within 4 cm of the weapon axis: lowerarm_r 4.0, hand_r 0.5, lowerarm_l 0.0, hand_l 2.0, 
[   31.629] [t54168] Grip: contacts: overlapping components: BaseMesh touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; BaseMesh touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sph
[   31.629] [t54168] Grip: right weapon at (466, 690, 138), hand at (460, 689, 142), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   31.629] [t54168] Grip: right joint stretch 4.4 cm (4.2, -0.5, 1.3) world, (-1.2, -0.6, -4.2) hand frame, hand anchor Pos2 (-0.0, 0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 3, posed mesh is the joint's 1, hand bones apart 0.0]
[   31.629] [t54168] Grip: right turning error 0.0 deg
[   31.629] [t54168] Hold: right point held 4.4 cm and 158.1 deg behind the controller, hand force 50 N, torque 11.2 N m, dt 0.0140, stopped 4.4 cm, hand on weapon 1.00, contact miss 0.00 cm
[   31.629] [t54168] Grip: right bodies: hand body centre (-7.3, 0.0, 0.0) in the hand bone's frame, weapon body centre (1.1, -0.0, 8.5) in its frame
[   31.672] [t54168] Hold: right drawn hand 0.4 cm / 3 deg from its grip on BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147481678; item 5.7 cm from your controller
[   31.714] [t54168] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 80, chest -26, hips -73 (chest +47 from hips)
[   31.714] [t54168] Pose: wrists: left twist -73 deg, bend 67 deg; right twist 82 deg, bend 49 deg (twist before the forearm's share)
[   31.714] [t54168] Pose: actor (433, 708, 86) heading -73, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (481, 714, 128) target (487, 727, 108), hand_r (461, 691, 143) target (464, 699, 137)
[   31.795] [t54168] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   31.932] [t54168] Vignette values: consciousness 95.0, wake up rate 1.00, temperature 1.39
[   31.932] [t54168] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.05, ArmLSta 0.08, ArmRSta 0.15, Vignette_Hot 0.04
[   31.962] [t54168] AiSee: 31.96 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 14 gripL 0 massR 1.516 lenR 49.91 lenL 0 combat 0 tip  (495,726,120) 41 cm/s
[   31.962] [t54168] AiSee: 31.96 foe Willie_BP_C_2147481937: tip->chest 284 cm closing 30 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.0201 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 
[   31.964] [t54168] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 79, chest -26, hips -73 (chest +47 from hips)
[   31.964] [t54168] Pose: wrists: left twist -76 deg, bend 66 deg; right twist 95 deg, bend 41 deg (twist before the forearm's share)
[   31.965] [t54168] Pose: actor (433, 708, 86) heading -73, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (484, 709, 128) target (490, 722, 106), hand_r (455, 695, 139) target (463, 699, 136)
[   32.002] [t54168] Script: 24 s: hsvr.expect two_hand = 1 front grip taken by grip (09:35:27.103 UTC)
[   32.002] [t54168] EXPECT PASS: two_hand = 1 (is 1) - front grip taken by grip
[   32.002] [t54168] Script: 24 s: hsvr.expect xforearm_l < -0.2 front forearm under the stock (09:35:27.103 UTC)
```

### reg-crossbow__xbow_pitch_m - FAIL (fresh run: passed 6 failed 1, result FAIL, 20 s, spawn 482 958, min fps 72)

Failed expects:
```
[   31.794] [t43544] EXPECT FAIL: xforearm_l < -0.2 (is 0.242088) - front forearm under the stock
```
40 log lines before the first failure:
```
[   31.239] [t43544] Two hands trail: hands 77.0 cm apart for 32.6 on the weapon, weapon 73 deg/s, main grip 16.3 cm behind, pull 54 N, turn 11.9 N m, hand speeds 0.0 / 1.7 m/s
[   31.268] [t43544] AiSee: 31.27 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 14 gripL 0 massR 1.516 lenR 49.91 lenL 0 combat 0 tip  (541,956,124) 149 cm/s
[   31.268] [t43544] AiSee: 31.27 foe Willie_BP_C_2147481976: tip->chest 203 cm closing 19 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 3 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 
[   31.294] [t43544] Perf inside (ms a frame, calls a frame): tick:watch_input 0.06 (1.0), tick:grab_button 0.06 (1.0), tick:test_room_tick 0.04 (1.0), pose:leg_guard 0.05 (1.0), pose:lamp_probe 0.02 (1.0), pose:arms_and_log 0.18 (1.0), anim:pose_body 0.27 (1.0), after:weapon_spring_after_tick 0.22 (1.0)
[   31.294] [t43544] Perf find all (ms a frame, calls a frame): 0.108 ms, 0.54 calls in all: StaticMeshComponent 0.028 (0.06), Willie_BP_C 0.024 (0.15), UI_Dialog_Widget_Fencer_FreeMode_C 0.011 (0.06), Blood_BP_P4_C 0.009 (0.05), AI_BP_C 0.009 (0.06), RunningBlood_BP_C 0.006 (0.05), UI_WIN_C 0.005 (0.03), UI_Lose_C 0.004 (0.03), UI_NextFIght_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_HalfSwor
[   31.294] [t43544] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.96 ms a frame, tick 0.21 (1 calls), before tick 0.12 (682 calls), after tick 0.32 (682 calls), pose 0.26 (682 calls), fingers 0.01 (682 calls), feet 0.01 (682 calls), finger copy 0.02 (682 calls), body hit 0.00 (15 calls); config reads 109 a frame; log 1 lines a frame, 0.007 ms
[   31.294] [t43544] Perf game thread: 4.23 ms CPU a frame (30% busy)
[   31.323] [t43544] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   31.323] [t43544] Hold: BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147481722 (flat arms, two hands, two handles): right grip 9.4 cm / 1 deg off (0 past the wrist), pull 1887 N/m, turn 14.2 N m/rad, carried 78 N, 17.8 N m; left grip 30.9 cm / 0 deg off (0 past the wrist), pull 508 N/m, turn 18.2 N m/rad, carried 82 N, 4.8 N m; arms K 10491 / 10491, mass at the hand 1.91 / 1.91 kg
[   31.339] [t43544] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 40, chest -66, hips -113 (chest +47 from hips)
[   31.339] [t43544] Pose: wrists: left twist -61 deg, bend 37 deg; right twist -94 deg, bend 86 deg (twist before the forearm's share)
[   31.339] [t43544] Pose: actor (482, 958, 86) heading -113, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (524, 937, 142) target (557, 943, 138), hand_r (492, 926, 142) target (499, 931, 137)
[   31.351] [t43544] Two hands trail: hands 67.4 cm apart for 32.6 on the weapon, weapon 228 deg/s, main grip 9.6 cm behind, pull 80 N, turn 18.3 N m (cap), hand speeds 0.0 / 2.0 m/s
[   31.363] [t43544] Body: actor (482, 958, 86) pelvis (482, 958, 96) head (479, 957, 160) hand_l (523, 934, 146) hand_r (491, 926, 142) | head above actor 74 cm, physics pelvis 0
[   31.363] [t43544] Blocker: right hold stopped 9.8 cm (trails 9.8); along the weapon: BP_LightDetectionCollider_Box_C_3.Box c1 @0-50 cm r14=0; BP_LightDetectionCollider_Sphere_C_1.Sphere c1 @0-50 cm r14=0; BP_LightDetectionCollider_Sphere_C_7.Sphere c1 @0-50 cm r14=0; AI_BP_C_2147481943.Sphere c1 @0-50 cm r14=0; OWN.Threat Detector c1 @0-25 cm r14=0; OWN.CharacterMesh0 c3 @0-37 cm near hand_l 5 
[   31.363] [t43544] Blocker: right joint drive X 917.017/68.7763/363279 (pos 1 vel 1), Y 1638.45/122.884/456552 (1 1), Z 1207.88/90.5907/465182 (1 1) stiffness/damping/max force; limit 40 cm (motions 1 1 1); item 61 cm/s, simulating 1; sphere 0.0 cm from the hold's target
[   31.365] [t43544] LookDot: Willie_BP_C_2147481976: his AI's own -0.94 -> from your head -0.94 (164 cm)
[   31.368] [t43544] Pose: anchor (489, 952, 169) base yaw -40 (camera yaw -113), camera (572, 1087, 214), head bone found, first person
[   31.379] [t43544] Stance: threatening (guard; the nearest foe 157 cm away; the game's own was 0)
[   31.381] [t43544] Test: xbow_hand left: target 2, grab point 1.8 cm from it
[   31.419] [t43544] Whoosh: right BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147481722 (VR hand, B&S 300-1400 cm/s): whoosh point speed max 732 cm/s, intensity max 0.15, volume max 0.00, sliding 0/37 ticks
[   31.434] [t43544] Grip: left - mass 0.00 kg force 0 gap 0.0 cm slip 0.00, weapon 0 cm from hand, simulating -1, scale 0.00; right spring mass 1.76 kg force 0 gap 0.3 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   31.435] [t43544] Grip: contacts: his bodies within 4 cm of the weapon axis: hand_r 0.5, lowerarm_l 1.2, hand_l 2.0, 
[   31.435] [t43544] Grip: contacts: overlapping components: BaseMesh touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; BaseMesh touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sph
[   31.435] [t43544] Grip: right weapon at (495, 922, 142), hand at (490, 928, 139), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   31.435] [t43544] Grip: right joint stretch 7.2 cm (2.4, -3.7, 5.6) world, (-4.0, 1.2, -5.8) hand frame, hand anchor Pos2 (-0.0, -0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 3, posed mesh is the joint's 1, hand bones apart 0.0]
[   31.435] [t43544] Grip: right turning error 0.0 deg
[   31.435] [t43544] Hold: right point held 7.2 cm and 109.7 deg behind the controller, hand force 26 N, torque 7.5 N m, dt 0.0141, stopped 7.2 cm, hand on weapon 1.00, contact miss 0.00 cm
[   31.435] [t43544] Grip: right bodies: hand body centre (-7.3, -0.0, -0.0) in the hand bone's frame, weapon body centre (1.1, -0.0, 8.5) in its frame
[   31.492] [t43544] Hold: right drawn hand 1.0 cm / 2 deg from its grip on BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147481722; item 2.8 cm from your controller
[   31.573] [t43544] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   31.590] [t43544] Pose: left shoulder reaches 100%: 10.3 cm forward of where the chest has it; last frame's prediction off by 0.0 cm
[   31.590] [t43544] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 40, chest -66, hips -113 (chest +47 from hips)
[   31.590] [t43544] Pose: wrists: left twist -77 deg, bend 45 deg; right twist -53 deg, bend 55 deg (twist before the forearm's share)
[   31.590] [t43544] Pose: actor (482, 958, 86) heading -113, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (517, 925, 148) target (549, 928, 143), hand_r (489, 934, 131) target (499, 931, 137)
[   31.768] [t43544] AiSee: 31.77 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 14 gripL 0 massR 1.516 lenR 49.91 lenL 0 combat 0 tip  (543,935,138) 99 cm/s
[   31.768] [t43544] AiSee: 31.77 foe Willie_BP_C_2147481976: tip->chest 217 cm closing -1 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 
[   31.794] [t43544] Script: 24 s: hsvr.expect two_hand = 1 front grip taken by grip (09:36:46.962 UTC)
[   31.794] [t43544] EXPECT PASS: two_hand = 1 (is 1) - front grip taken by grip
[   31.794] [t43544] Script: 24 s: hsvr.expect xforearm_l < -0.2 front forearm under the stock (09:36:46.962 UTC)
```

### reg-test-room__room_built - FAIL (fresh run: passed 13 failed 1, result FAIL, 15 s, spawn 923 927, min fps 72)

Failed expects:
```
[   25.898] [t08988] EXPECT FAIL: room_moved = 0 (is 1) - nothing moved in 3 s
```
40 log lines before the first failure:
```
[   24.857] [t08988] AiSee: 24.86 foe Willie_BP_C_2147482006: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.04889 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 1 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging 
[   25.065] [t08988] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   25.067] [t08988] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -131, chest 157, hips 157 (chest +0 from hips)
[   25.067] [t08988] Pose: wrists: left twist 76 deg, bend 41 deg; right twist -32 deg, bend 26 deg (twist before the forearm's share)
[   25.067] [t08988] Pose: actor (923, 927, 86) heading 157, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (914, 970, 151) target (914, 970, 151), hand_r (876, 909, 135) target (876, 909, 134)
[   25.299] [t08988] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   25.299] [t08988] Fingers shown: right curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 15.9, middle 16.5, ring 15.8, pinky 14.3 cm (four-finger mean 15.6)
[   25.328] [t08988] Input: keyboard goes to another program (claude.exe, window class Chrome_WidgetWin_1), game paused: no, pointer showing: yes, game wants a pointer: no, gamepads: none; view heading 169, turning +47 degrees a second
[   25.329] [t08988] Vignette values: consciousness 97.4, wake up rate 1.00, temperature 1.31
[   25.329] [t08988] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.03, Vignette_Hot 0.03
[   25.329] [t08988] Turn: view straight ahead -130, body 172 (-58 from it), turning, crouch 0 cm
[   25.330] [t08988] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   25.330] [t08988] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   25.332] [t08988] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -126, chest 172, hips 172 (chest -0 from hips)
[   25.332] [t08988] Pose: wrists: left twist 72 deg, bend 39 deg; right twist -18 deg, bend 18 deg (twist before the forearm's share)
[   25.332] [t08988] Pose: actor (923, 927, 86) heading 172, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (900, 967, 150) target (899, 967, 150), hand_r (882, 897, 127) target (882, 897, 126)
[   25.333] [t08988] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/-0/-0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> -0/4/0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> 0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 2
[   25.333] [t08988] Fingers right (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/-0/-0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> 0/15/6 deg, spread 4->1, tip 19.5 cm from hand, palmward 5.5->0.6; ring 0.15: 2
[   25.370] [t08988] AiSee: 25.37 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   25.370] [t08988] AiSee: 25.37 foe Willie_BP_C_2147482006: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.04889 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging 
[   25.456] [t08988] Pose: anchor (917, 920, 169) base yaw -130 (camera yaw -170), camera (1086, 930, 214), head bone found, first person
[   25.466] [t08988] Body: actor (923, 927, 86) pelvis (923, 927, 96) head (922, 927, 160) hand_l (886, 957, 149) hand_r (895, 886, 123) | head above actor 74 cm, physics pelvis 0
[   25.508] [t08988] Perf inside (ms a frame, calls a frame): tick:watch_input 0.06 (1.0), tick:test_room_tick 0.04 (1.0), pose:leg_guard 0.07 (1.0), pose:arms_and_log 0.06 (1.0), anim:pose_body 0.17 (1.0), after:weapon_spring_after_tick 0.05 (1.0), after:elbow_tick 0.02 (1.0)
[   25.508] [t08988] Perf find all (ms a frame, calls a frame): 0.100 ms, 0.54 calls in all: Willie_BP_C 0.024 (0.15), StaticMeshComponent 0.019 (0.04), UI_Dialog_Widget_Fencer_FreeMode_C 0.011 (0.06), Blood_BP_P4_C 0.010 (0.06), AI_BP_C 0.008 (0.06), RunningBlood_BP_C 0.007 (0.06), UI_WIN_C 0.006 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_HalfSwor
[   25.508] [t08988] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.61 ms a frame, tick 0.16 (1 calls), before tick 0.09 (488 calls), after tick 0.16 (488 calls), pose 0.17 (488 calls), fingers 0.01 (488 calls), feet 0.01 (488 calls), finger copy 0.02 (488 calls), body hit 0.00 (12 calls); config reads 100 a frame; log 0 lines a frame, 0.004 ms
[   25.508] [t08988] Perf game thread: 4.67 ms CPU a frame (34% busy)
[   25.509] [t08988] LookDot: Willie_BP_C_2147482006: his AI's own -0.97 -> from your head -0.97 (194 cm)
[   25.593] [t08988] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   25.595] [t08988] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -121, chest -149, hips -149 (chest -0 from hips)
[   25.595] [t08988] Pose: wrists: left twist 64 deg, bend 34 deg; right twist -8 deg, bend 15 deg (twist before the forearm's share)
[   25.595] [t08988] Pose: actor (923, 927, 86) heading -149, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (877, 941, 147) target (877, 941, 146), hand_r (912, 879, 120) target (912, 879, 119)
[   25.650] [t08988] Pose: right shoulder reaches 0%: 0.0 cm forward of where the chest has it; last frame's prediction off by 18.8 cm
[   25.856] [t08988] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   25.859] [t08988] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -116, chest -122, hips -122 (chest +0 from hips)
[   25.859] [t08988] Pose: wrists: left twist 49 deg, bend 30 deg; right twist -2 deg, bend 19 deg (twist before the forearm's share)
[   25.859] [t08988] Pose: actor (923, 927, 86) heading -122, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (875, 917, 141) target (875, 917, 141), hand_r (937, 882, 114) target (937, 882, 114)
[   25.870] [t08988] AiSee: 25.87 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   25.870] [t08988] AiSee: 25.87 foe Willie_BP_C_2147482006: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.04889 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 1 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging 
[   25.896] [t08988] Script: 18 s: hsvr.expect room_moved = 0 nothing moved in 3 s (09:37:22.075 UTC)
[   25.898] [t08988] TestRoom: Shield_Buckler_3_C_2147481936 moved 35 cm since the mark, from (945, 935, 103) to (913, 947, 105)
```

### reg-two-hand__two_crossbow - FAIL (fresh run: passed 17 failed 2, result FAIL, 34 s, spawn 433 708, min fps 71)

Failed expects:
```
[   33.472] [t24196] EXPECT FAIL: two_off_max < 3 (is 4.05993) - static: grips on the pose
[   48.972] [t24196] EXPECT FAIL: two_off_max < 3 (is 3.94877) - rest: grips on the pose
```
40 log lines before the first failure:
```
[   32.600] [t24196] Hold: right point held 1.3 cm and 135.1 deg behind the controller, hand force 5 N, torque 0.1 N m, dt 0.0150, stopped 1.2 cm, hand on weapon 1.00, contact miss 0.00 cm
[   32.600] [t24196] Grip: right bodies: hand body centre (-7.3, 0.0, -0.0) in the hand bone's frame, weapon body centre (1.1, -0.0, 8.5) in its frame
[   32.602] [t24196] Pose: left arm stretched x1.11 (B&S): hand 5.7 cm past his reach
[   32.614] [t24196] Hold: right drawn hand 0.0 cm / 0 deg from its grip on BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147481820; item 1.2 cm from your controller
[   32.684] [t24196] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 76, chest -26, hips -73 (chest +47 from hips)
[   32.684] [t24196] Pose: wrists: left twist -84 deg, bend 75 deg; right twist 97 deg, bend 43 deg (twist before the forearm's share)
[   32.684] [t24196] Pose: actor (433, 708, 86) heading -73, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (484, 707, 124) target (496, 733, 102), hand_r (458, 694, 141) target (463, 699, 136)
[   32.806] [t24196] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   32.889] [t24196] Vignette values: consciousness 94.8, wake up rate 1.00, temperature 1.31
[   32.889] [t24196] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.05, Vignette_Hot 0.03
[   32.948] [t24196] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 74, chest -26, hips -73 (chest +47 from hips)
[   32.948] [t24196] Pose: wrists: left twist -85 deg, bend 76 deg; right twist 97 deg, bend 43 deg (twist before the forearm's share)
[   32.948] [t24196] Pose: actor (433, 708, 86) heading -73, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (484, 707, 124) target (496, 733, 103), hand_r (458, 694, 142) target (463, 699, 137)
[   33.002] [t24196] Stance: right hand 30 cm ahead of you, 49 cm above your middle, blade 0.64 ahead -0.42 up, hand 2 cm/s (by your view)
[   33.028] [t24196] Grip: right joint before his tick: linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.029] [t24196] Grip: right joint after his tick (the game's): linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.029] [t24196] Hold: BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147481820 (flat arms, two hands, two handles): right grip 1.2 cm / 0 deg off (0 past the wrist), pull 1974 N/m, turn 14.2 N m/rad, carried 5 N, 0.1 N m; left grip 30.1 cm / 0 deg off (0 past the wrist), pull 455 N/m, turn 18.2 N m/rad, carried 4 N, 0.0 N m; arms K 10491 / 10491, mass at the hand 1.91 / 1.91 kg
[   33.029] [t24196] Grip: right joint after the mod's change: linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.056] [t24196] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.071] [t24196] AiSee: 33.07 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 14 gripL 0 massR 1.516 lenR 49.91 lenL 0 combat 0 tip  (495,724,114) 2 cm/s
[   33.071] [t24196] AiSee: 33.07 foe Willie_BP_C_2147482075: tip->chest 283 cm closing -0 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.03097 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 3 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0
[   33.098] [t24196] Stamina: right hand (flat arm, two hands): bar 100.0, burn 0.43 = joint 7 + 13 (read; 5 N, 0.1 N m) x 0.01 x Muscle Rate 0.38 -> 0.88 x twist 0.50 (gate 0) x 3.0 x weapon tier 1.00 x swing cap 1.56, joint read / tuning gain 1.00; game's swing burn 0.06 a second, Stamina Burn 0.07, Aim Swing Speed 0
[   33.113] [t24196] Grip: left - mass 0.00 kg force 0 gap 0.0 cm slip 0.00, weapon 0 cm from hand, simulating -1, scale 0.00; right spring mass 1.76 kg force 0 gap 0.3 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   33.113] [t24196] Grip: contacts: his bodies within 4 cm of the weapon axis: hand_r 0.5, lowerarm_l 0.0, hand_l 2.0, 
[   33.113] [t24196] Grip: contacts: overlapping components: BaseMesh touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; BaseMesh touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sph
[   33.113] [t24196] Grip: right weapon at (463, 691, 135), hand at (459, 694, 142), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   33.113] [t24196] Grip: right joint stretch 1.2 cm (0.6, 0.6, -0.8) world, (-0.8, 0.8, 0.2) hand frame, hand anchor Pos2 (-0.0, -0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 3, posed mesh is the joint's 1, hand bones apart 0.0]
[   33.113] [t24196] Grip: right turning error 0.0 deg
[   33.113] [t24196] Hold: right point held 1.2 cm and 135.1 deg behind the controller, hand force 5 N, torque 0.1 N m, dt 0.0144, stopped 1.1 cm, hand on weapon 1.00, contact miss 0.00 cm
[   33.113] [t24196] Grip: right bodies: hand body centre (-7.3, -0.0, -0.0) in the hand bone's frame, weapon body centre (1.1, -0.0, 8.5) in its frame
[   33.115] [t24196] Hold: right drawn hand 0.0 cm / 0 deg from its grip on BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147481820; item 1.2 cm from your controller
[   33.211] [t24196] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 72, chest -26, hips -73 (chest +47 from hips)
[   33.211] [t24196] Pose: wrists: left twist -85 deg, bend 76 deg; right twist 97 deg, bend 43 deg (twist before the forearm's share)
[   33.211] [t24196] Pose: actor (433, 708, 86) heading -73, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (484, 706, 124) target (496, 732, 103), hand_r (459, 693, 142) target (464, 698, 137)
[   33.320] [t24196] Turn: view straight ahead 0, body -73 (-73 from it), crouch 0 cm
[   33.320] [t24196] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.320] [t24196] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   33.472] [t24196] Script: 26 s: hsvr.expect two_line_max < 6 static: follows the two-hand pose (09:44:11.979 UTC)
[   33.472] [t24196] EXPECT PASS: two_line_max < 6 (is 3.92667) - static: follows the two-hand pose
[   33.472] [t24196] Script: 26 s: hsvr.expect two_off_max < 3 static: grips on the pose (09:44:11.979 UTC)
```

### reg-two-hand__ctl_longsword - FAIL (fresh run: passed 21 failed 2, result FAIL, 40 s, spawn 1010 708, min fps 65.2)

Failed expects:
```
[   33.579] [t36752] EXPECT FAIL: two_line_max < 6 (is 13.6756) - static: follows the two-hand pose
[   49.075] [t36752] EXPECT FAIL: two_line_max < 6 (is 13.7305) - rest: follows the two-hand pose
```
40 log lines before the first failure:
```
[   32.777] [t36752] Pose: actor (1010, 708, 86) heading 107, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (972, 720, 127) target (972, 720, 128), hand_r (964, 727, 136) target (967, 727, 136)
[   32.833] [t36752] Pose: left shoulder reaches 76%: 9.0 cm forward of where the chest has it; last frame's prediction off by 0.0 cm
[   32.845] [t36752] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   32.996] [t36752] Vignette values: consciousness 94.8, wake up rate 1.00, temperature 1.20
[   32.996] [t36752] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.05, ArmRSta 0.07, Vignette_Hot 0.02
[   33.027] [t36752] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -106, chest 107, hips 107 (chest +0 from hips)
[   33.027] [t36752] Pose: wrists: left twist -23 deg, bend 70 deg; right twist -37 deg, bend 30 deg (twist before the forearm's share)
[   33.027] [t36752] Pose: actor (1010, 708, 86) heading 107, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (972, 720, 127) target (972, 721, 127), hand_r (964, 727, 136) target (967, 728, 136)
[   33.054] [t36752] AiSee: 33.05 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 11 gripL 0 massR 1.486 lenR 105.1 lenL 0 combat 0 tip  (957,806,212) 2 cm/s
[   33.055] [t36752] AiSee: 33.05 foe Willie_BP_C_2147481972: tip->chest 299 cm closing -1 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 
[   33.108] [t36752] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.123] [t36752] Stance: right hand 44 cm ahead of you, 49 cm above your middle, blade 0.09 ahead 0.73 up, hand 2 cm/s (by your view)
[   33.136] [t36752] Grip: right joint before his tick: linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.136] [t36752] Grip: right joint after his tick (the game's): linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.137] [t36752] Hold: ModularWeaponBP_C_2147481708 (flat arms, two hands, one handle): right grip 2.6 cm / 3 deg off (0 past the wrist), pull 1779 N/m, turn 38.8 N m/rad, carried 16 N, 2.4 N m; left grip 0.7 cm / 11 deg off (0 past the wrist), pull 2710 N/m, turn 0.0 N m/rad, carried 16 N, 0.0 N m; arms K 10491 / 10491, mass at the hand 1.91 / 1.91 kg
[   33.137] [t36752] Grip: right joint after the mod's change: linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.192] [t36752] Stamina: right hand (flat arm, two hands): bar 100.0, burn 7.39 = joint 22 + 334 (read; 16 N, 2.4 N m) x 0.01 x Muscle Rate 0.38 -> 0.88 x twist 0.50 (gate 0) x 3.0 x weapon tier 1.00 x swing cap 1.56, joint read / tuning gain 1.00; game's swing burn 0.93 a second, Stamina Burn 0.69, Aim Swing Speed 0
[   33.234] [t36752] Grip: left - mass 0.00 kg force 0 gap 0.0 cm slip 0.00, weapon 0 cm from hand, simulating -1, scale 0.00; right spring mass 2.21 kg force 0 gap 0.3 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   33.234] [t36752] Grip: contacts: his bodies within 4 cm of the weapon axis: lowerarm_r 3.2, hand_r 0.9, hand_l 0.8, 
[   33.234] [t36752] Grip: contacts: overlapping components: Head touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; Head touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sphere_C_1.
[   33.234] [t36752] Grip: right weapon at (966, 735, 135), hand at (964, 727, 136), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   33.234] [t36752] Grip: right joint stretch 2.6 cm (-2.4, -0.8, -0.5) world, (0.3, -0.9, 2.4) hand frame, hand anchor Pos2 (0.0, 0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 3, posed mesh is the joint's 1, hand bones apart 0.0]
[   33.234] [t36752] Grip: right turning error 0.0 deg
[   33.234] [t36752] Hold: right point held 2.6 cm and 3.1 deg behind the controller, hand force 16 N, torque 2.4 N m, dt 0.0140, stopped 2.6 cm, hand on weapon 1.00, contact miss 0.00 cm
[   33.234] [t36752] Grip: right bodies: hand body centre (-7.3, 0.0, 0.0) in the hand bone's frame, weapon body centre (-0.0, -0.0, 20.0) in its frame
[   33.264] [t36752] Hold: right drawn hand 0.0 cm / 0 deg from its grip on ModularWeaponBP_C_2147481708; item 2.6 cm from your controller
[   33.291] [t36752] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -109, chest 107, hips 107 (chest +0 from hips)
[   33.291] [t36752] Pose: wrists: left twist -23 deg, bend 70 deg; right twist -37 deg, bend 30 deg (twist before the forearm's share)
[   33.291] [t36752] Pose: actor (1010, 708, 86) heading 107, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (972, 721, 127) target (972, 721, 127), hand_r (964, 727, 136) target (967, 728, 136)
[   33.358] [t36752] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.441] [t36752] Turn: view straight ahead 180, body 107 (-73 from it), crouch 0 cm
[   33.442] [t36752] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   33.482] [t36752] Body: actor (1010, 708, 86) pelvis (1010, 708, 96) head (1009, 709, 160) hand_l (972, 721, 127) hand_r (964, 727, 136) | head above actor 74 cm, physics pelvis 0
[   33.555] [t36752] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -111, chest 107, hips 107 (chest +0 from hips)
[   33.555] [t36752] Pose: wrists: left twist -23 deg, bend 70 deg; right twist -37 deg, bend 30 deg (twist before the forearm's share)
[   33.555] [t36752] Pose: actor (1010, 708, 86) heading 107, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (972, 721, 127) target (972, 721, 127), hand_r (964, 727, 136) target (967, 728, 136)
[   33.568] [t36752] AiSee: 33.57 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 11 gripL 0 massR 1.486 lenR 105.1 lenL 0 combat 0 tip  (957,807,211) 1 cm/s
[   33.568] [t36752] AiSee: 33.57 foe Willie_BP_C_2147481972: tip->chest 300 cm closing 0 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 3 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1
[   33.571] [t36752] Pose: anchor (1000, 708, 169) base yaw 180 (camera yaw 107), camera (1041, 558, 214), head bone found, first person
[   33.579] [t36752] Script: 26 s: hsvr.expect two_line_max < 6 static: follows the two-hand pose (09:50:52.942 UTC)
```

### reg-two-hand__ctl_polehammer - FAIL (fresh run: passed 12 failed 7, result FAIL, 34 s, spawn 482 958, min fps 72)

Failed expects:
```
[   33.497] [t30280] EXPECT FAIL: two_line_max < 6 (is 7.14649) - static: follows the two-hand pose
[   36.997] [t30280] EXPECT FAIL: two_line_max < 8 (is 16.424) - spread + wrist: follows the two-hand pose
[   36.997] [t30280] EXPECT FAIL: two_off_max < 5 (is 8.79448) - spread + wrist: grips on the pose
[   41.497] [t30280] EXPECT FAIL: two_line_max < 15 (is 20.5401) - slow swing: follows the two-hand pose
[   41.497] [t30280] EXPECT FAIL: two_off_max < 8 (is 12.4581) - slow swing: grips on the pose
[   45.497] [t30280] EXPECT FAIL: two_off_max < 15 (is 18.9187) - fast swing: grips on the pose
[   48.997] [t30280] EXPECT FAIL: two_line_max < 6 (is 8.82953) - rest: follows the two-hand pose
```
40 log lines before the first failure:
```
[   32.874] [t30280] Hold: right point held 2.1 cm and 9.4 deg behind the controller, hand force 28 N, torque 0.0 N m, dt 0.0139, stopped 2.1 cm, hand on weapon 1.00, contact miss 0.00 cm
[   32.874] [t30280] Grip: right bodies: hand body centre (-7.3, -0.0, 0.0) in the hand bone's frame, weapon body centre (-0.6, -0.0, 102.7) in its frame
[   32.876] [t30280] Hold: right drawn hand 0.0 cm / 0 deg from its grip on ModularWeaponBP_C_2147481737; item 2.1 cm from your controller
[   32.943] [t30280] AiSee: 32.94 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 13 gripL 0 massR 2.497 lenR 148.7 lenL 0 combat 0 tip  (455,823,234) 2 cm/s
[   32.944] [t30280] AiSee: 32.94 foe Willie_BP_C_2147481991: tip->chest 282 cm closing -2 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.06625 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 3 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0
[   33.013] [t30280] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.015] [t30280] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 34, chest -66, hips -113 (chest +47 from hips)
[   33.015] [t30280] Pose: wrists: left twist -54 deg, bend 64 deg; right twist -49 deg, bend 34 deg (twist before the forearm's share)
[   33.015] [t30280] Pose: actor (482, 958, 86) heading -113, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (484, 913, 156) target (482, 912, 154), hand_r (498, 932, 135) target (499, 931, 137)
[   33.027] [t30280] Stance: right hand 28 cm ahead of you, 48 cm above your middle, blade 0.26 ahead 0.67 up, hand 2 cm/s (by your view)
[   33.081] [t30280] Grip: right joint before his tick: linX pos 0 k 4500 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.096] [t30280] Hold: ModularWeaponBP_C_2147481737 (flat arms, two hands, one handle): right grip 2.1 cm / 9 deg off (0 past the wrist), pull 1676 N/m, turn 0.0 N m/rad, carried 28 N, 0.0 N m; left grip 1.9 cm / 7 deg off (0 past the wrist), pull 1734 N/m, turn 36.4 N m/rad, carried 19 N, 14.2 N m; arms K 9789 / 9789, mass at the hand 1.91 / 1.91 kg
[   33.205] [t30280] Vignette values: consciousness 96.1, wake up rate 1.00, temperature 2.58
[   33.205] [t30280] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.04, ArmLSta 0.83, Vignette_Hot 0.18
[   33.263] [t30280] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.263] [t30280] Grip: right joint after his tick (the game's): linX pos 0 k 4500 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.263] [t30280] Grip: right joint after the mod's change: linX pos 0 k 4500 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.277] [t30280] Stamina: right hand (flat arm, two hands): bar 100.0, burn 0.81 = joint 39 + 0 (read; 28 N, 0.0 N m) x 0.01 x Muscle Rate 0.38 -> 0.88 x twist 0.50 (gate 0) x 3.0 x weapon tier 1.00 x swing cap 1.56, joint read / tuning gain 1.00; game's swing burn 0.11 a second, Stamina Burn 6.87, Aim Swing Speed 0
[   33.279] [t30280] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 31, chest -66, hips -113 (chest +47 from hips)
[   33.279] [t30280] Pose: wrists: left twist -54 deg, bend 64 deg; right twist -49 deg, bend 34 deg (twist before the forearm's share)
[   33.279] [t30280] Pose: actor (482, 958, 86) heading -113, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (484, 913, 156) target (482, 912, 154), hand_r (498, 932, 135) target (499, 931, 137)
[   33.332] [t30280] Turn: view straight ahead -40, body -113 (-73 from it), crouch 0 cm
[   33.332] [t30280] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   33.374] [t30280] Grip: left - mass 0.00 kg force 0 gap 0.0 cm slip 0.00, weapon 0 cm from hand, simulating -1, scale 0.00; right spring mass 3.73 kg force 0 gap 9.6 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   33.374] [t30280] Grip: contacts: his bodies within 4 cm of the weapon axis: hand_r 0.5, hand_l 0.6, 
[   33.374] [t30280] Grip: contacts: overlapping components: Head touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; Head touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sphere_C_1.
[   33.374] [t30280] Grip: right weapon at (492, 926, 134), hand at (498, 932, 135), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   33.374] [t30280] Grip: right joint stretch 2.1 cm (-0.8, 0.3, -1.9) world, (-0.7, -1.8, -0.9) hand frame, hand anchor Pos2 (0.0, 0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 3, posed mesh is the joint's 1, hand bones apart 0.0]
[   33.374] [t30280] Grip: right turning error 0.0 deg
[   33.374] [t30280] Hold: right point held 2.1 cm and 9.5 deg behind the controller, hand force 28 N, torque 0.0 N m, dt 0.0140, stopped 2.1 cm, hand on weapon 1.00, contact miss 0.00 cm
[   33.374] [t30280] Grip: right bodies: hand body centre (-7.3, 0.0, -0.0) in the hand bone's frame, weapon body centre (-0.6, -0.0, 102.7) in its frame
[   33.377] [t30280] Hold: right drawn hand 0.0 cm / 0 deg from its grip on ModularWeaponBP_C_2147481737; item 2.1 cm from your controller
[   33.444] [t30280] AiSee: 33.44 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 13 gripL 0 massR 2.497 lenR 148.7 lenL 0 combat 0 tip  (455,822,234) 0 cm/s
[   33.444] [t30280] AiSee: 33.44 foe Willie_BP_C_2147481991: tip->chest 283 cm closing 0 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.06625 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 3 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 
[   33.483] [t30280] Body: actor (482, 958, 86) pelvis (482, 958, 96) head (479, 957, 160) hand_l (484, 913, 156) hand_r (498, 932, 135) | head above actor 74 cm, physics pelvis 0
[   33.497] [t30280] Perf inside (ms a frame, calls a frame): tick:watch_input 0.05 (1.0), tick:grab_button 0.06 (1.0), tick:test_room_tick 0.04 (1.0), pose:leg_guard 0.05 (1.0), pose:arms_and_log 0.06 (1.0), anim:pose_body 0.15 (1.0), after:weapon_spring_after_tick 0.24 (1.0)
[   33.497] [t30280] Perf find all (ms a frame, calls a frame): 0.104 ms, 0.55 calls in all: StaticMeshComponent 0.027 (0.06), Willie_BP_C 0.026 (0.15), UI_Dialog_Widget_Fencer_FreeMode_C 0.009 (0.05), Blood_BP_P4_C 0.009 (0.06), AI_BP_C 0.007 (0.05), RunningBlood_BP_C 0.007 (0.06), UI_WIN_C 0.005 (0.03), UI_DeathDoor_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_NextFIght_C 0.004 (0.03), BP_HalfSwor
[   33.497] [t30280] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.84 ms a frame, tick 0.20 (1 calls), before tick 0.11 (584 calls), after tick 0.34 (584 calls), pose 0.15 (584 calls), fingers 0.01 (584 calls), feet 0.01 (584 calls), finger copy 0.01 (584 calls), body hit 0.01 (22 calls); config reads 113 a frame; log 1 lines a frame, 0.006 ms
[   33.497] [t30280] Perf game thread: 4.12 ms CPU a frame (30% busy)
[   33.497] [t30280] Script: 26 s: hsvr.expect two_line_max < 6 static: follows the two-hand pose (09:51:54.024 UTC)
```

### reg-two-hand__ctl_warstaff - FAIL (fresh run: passed 9 failed 10, result FAIL, 34 s, spawn 722 1001, min fps 71.9)

Failed expects:
```
[   33.465] [t18568] EXPECT FAIL: two_line_max < 6 (is 12.9185) - static: follows the two-hand pose
[   33.465] [t18568] EXPECT FAIL: two_off_max < 3 (is 3.51054) - static: grips on the pose
[   36.964] [t18568] EXPECT FAIL: two_line_max < 8 (is 15.411) - spread + wrist: follows the two-hand pose
[   36.964] [t18568] EXPECT FAIL: two_off_max < 5 (is 6.71664) - spread + wrist: grips on the pose
[   41.464] [t18568] EXPECT FAIL: two_line_max < 15 (is 22.8279) - slow swing: follows the two-hand pose
[   41.464] [t18568] EXPECT FAIL: two_off_max < 8 (is 11.5696) - slow swing: grips on the pose
[   45.465] [t18568] EXPECT FAIL: two_line_max < 30 (is 38.3707) - fast swing: follows the two-hand pose
[   45.465] [t18568] EXPECT FAIL: two_off_max < 15 (is 21.6418) - fast swing: grips on the pose
[   48.964] [t18568] EXPECT FAIL: two_line_max < 6 (is 13.7135) - rest: follows the two-hand pose
[   48.964] [t18568] EXPECT FAIL: two_off_max < 3 (is 3.6409) - rest: grips on the pose
```
40 log lines before the first failure:
```
[   32.715] [t18568] Blocker: right joint drive X 722.294/46.4454/241532 (pos 1 vel 1), Y 1847.62/118.807/968573 (1 1), Z 2567.12/165.073/968572 (1 1) stiffness/damping/max force; limit 40 cm (motions 1 1 1); item 2 cm/s, simulating 1; sphere 0.0 cm from the hold's target
[   32.718] [t18568] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -14, chest -116, hips -163 (chest +47 from hips)
[   32.719] [t18568] Pose: wrists: left twist -37 deg, bend 73 deg; right twist -68 deg, bend 39 deg (twist before the forearm's share)
[   32.719] [t18568] Pose: actor (722, 1001, 86) heading -163, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (683, 975, 146) target (683, 978, 142), hand_r (712, 971, 136) target (713, 970, 136)
[   32.743] [t18568] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   32.746] [t18568] Hold: right drawn hand 0.0 cm / 0 deg from its grip on ModularWeaponBP_WarStaff_A_C_2147481751; item 3.6 cm from your controller
[   32.839] [t18568] Vignette values: consciousness 95.2, wake up rate 1.00, temperature 2.33
[   32.839] [t18568] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.05, ArmLSta 0.80, Vignette_Hot 0.15
[   32.939] [t18568] AiSee: 32.94 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 13 gripL 0 massR 1.916 lenR 178.6 lenL 0 combat 0 tip  (540,953,198) 3 cm/s
[   32.939] [t18568] AiSee: 32.94 foe Willie_BP_C_2147482007: tip->chest 329 cm closing -1 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.005753 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 1 threat 1 immed 1 dir (-18,41,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 sta
[   32.969] [t18568] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -16, chest -116, hips -163 (chest +47 from hips)
[   32.969] [t18568] Pose: wrists: left twist -37 deg, bend 74 deg; right twist -68 deg, bend 39 deg (twist before the forearm's share)
[   32.969] [t18568] Pose: actor (722, 1001, 86) heading -163, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (683, 975, 147) target (682, 978, 142), hand_r (711, 971, 137) target (713, 970, 137)
[   32.980] [t18568] Stance: right hand 27 cm ahead of you, 46 cm above your middle, blade 0.11 ahead 0.36 up, hand 2 cm/s (by your view)
[   32.994] [t18568] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.007] [t18568] Grip: right joint before his tick: linX pos 0 k 5000 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.036] [t18568] Hold: ModularWeaponBP_WarStaff_A_C_2147481751 (flat arms, two hands, one handle): right grip 3.6 cm / 28 deg off (0 past the wrist), pull 1736 N/m, turn 0.0 N m/rad, carried 31 N, 0.0 N m; left grip 2.9 cm / 30 deg off (0 past the wrist), pull 1675 N/m, turn 36.4 N m/rad, carried 24 N, 13.5 N m; arms K 9789 / 9789, mass at the hand 1.91 / 1.91 kg
[   33.133] [t18568] Grip: right joint after his tick (the game's): linX pos 0 k 5000 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.133] [t18568] Grip: right joint after the mod's change: linX pos 0 k 5000 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.175] [t18568] Stamina: right hand (flat arm, two hands): bar 100.0, burn 0.90 = joint 43 + 0 (read; 30 N, 0.0 N m) x 0.01 x Muscle Rate 0.38 -> 0.88 x twist 0.50 (gate 0) x 3.0 x weapon tier 1.00 x swing cap 1.56, joint read / tuning gain 1.00; game's swing burn 0.12 a second, Stamina Burn 6.61, Aim Swing Speed 0
[   33.202] [t18568] Grip: left - mass 0.00 kg force 0 gap 0.0 cm slip 0.00, weapon 0 cm from hand, simulating -1, scale 0.00; right spring mass 2.86 kg force 0 gap 19.4 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   33.202] [t18568] Grip: contacts: his bodies within 4 cm of the weapon axis: hand_r 0.5, hand_l 0.4, 
[   33.203] [t18568] Grip: contacts: overlapping components: Grip touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; Grip touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sphere_C_1.
[   33.203] [t18568] Grip: right weapon at (704, 973, 133), hand at (711, 971, 137), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   33.203] [t18568] Grip: right joint stretch 3.6 cm (-0.4, 1.6, -3.2) world, (-2.2, -2.1, -2.0) hand frame, hand anchor Pos2 (0.0, 0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 3, posed mesh is the joint's 1, hand bones apart 0.0]
[   33.203] [t18568] Grip: right turning error 0.0 deg
[   33.203] [t18568] Hold: right point held 3.6 cm and 27.5 deg behind the controller, hand force 31 N, torque 0.0 N m, dt 0.0139, stopped 3.6 cm, hand on weapon 1.00, contact miss 0.00 cm
[   33.203] [t18568] Grip: right bodies: hand body centre (-7.3, -0.0, -0.0) in the hand bone's frame, weapon body centre (-0.0, 0.0, 107.5) in its frame
[   33.214] [t18568] Blocker: right hold stopped 3.6 cm (trails 3.6); along the weapon: BP_LightDetectionCollider_Box_C_3.Box c1 @0-179 cm r14=0; BP_LightDetectionCollider_Sphere_C_1.Sphere c1 @0-179 cm r14=0; BP_LightDetectionCollider_Sphere_C_7.Sphere c1 @0-179 cm r14=0; OWN.Threat Detector c1 @0-60 cm r14=0; OWN.CharacterMesh0 c3 @0-30 cm near hand_r 8 cm r14=2; OWN.CollisionCylinder c3 @0-0 cm
[   33.215] [t18568] Blocker: right joint drive X 721.232/46.3771/241532 (pos 1 vel 1), Y 1850.95/119.021/968573 (1 1), Z 2564.69/164.916/968573 (1 1) stiffness/damping/max force; limit 40 cm (motions 1 1 1); item 2 cm/s, simulating 1; sphere 0.0 cm from the hold's target
[   33.232] [t18568] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -18, chest -116, hips -163 (chest +47 from hips)
[   33.232] [t18568] Pose: wrists: left twist -38 deg, bend 75 deg; right twist -68 deg, bend 39 deg (twist before the forearm's share)
[   33.232] [t18568] Pose: actor (722, 1001, 86) heading -163, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (683, 975, 147) target (682, 978, 142), hand_r (711, 971, 137) target (712, 970, 137)
[   33.246] [t18568] Hold: right drawn hand 0.0 cm / 0 deg from its grip on ModularWeaponBP_WarStaff_A_C_2147481751; item 3.6 cm from your controller
[   33.257] [t18568] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.312] [t18568] Turn: view straight ahead -90, body -163 (-73 from it), crouch 0 cm
[   33.327] [t18568] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   33.453] [t18568] AiSee: 33.45 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 13 gripL 0 massR 1.916 lenR 178.6 lenL 0 combat 0 tip  (539,953,199) 1 cm/s
[   33.453] [t18568] AiSee: 33.45 foe Willie_BP_C_2147482007: tip->chest 330 cm closing 0 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.005753 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 3 | AI: DED 1 level 1 threat 1 immed 1 dir (-18,41,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stag
[   33.465] [t18568] Script: 26 s: hsvr.expect two_line_max < 6 static: follows the two-hand pose (09:52:47.722 UTC)
```

### reg-two-hand__ctl_crossbow - FAIL (fresh run: passed 15 failed 4, result FAIL, 33 s, spawn 722 1001, min fps 72)

Failed expects:
```
[   40.507] [t39464] EXPECT FAIL: two_line_max < 15 (is 16.6378) - slow swing: follows the two-hand pose
[   40.507] [t39464] EXPECT FAIL: two_off_max < 8 (is 20.758) - slow swing: grips on the pose
[   44.507] [t39464] EXPECT FAIL: two_line_max < 30 (is 31.0452) - fast swing: follows the two-hand pose
[   44.507] [t39464] EXPECT FAIL: two_off_max < 15 (is 41.9923) - fast swing: grips on the pose
```
40 log lines before the first failure:
```
[   39.965] [t39464] Vignette values: consciousness 94.0, wake up rate 1.00, temperature 1.22
[   39.965] [t39464] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.06, ArmLSta 0.14, ArmRSta 0.13, Vignette_Hot 0.02
[   39.983] [t39464] Pose: right shoulder reaches 0%: 0.0 cm forward of where the chest has it; last frame's prediction off by 0.8 cm
[   39.994] [t39464] Two hands trail: hands 73.4 cm apart for 32.6 on the weapon, weapon 55 deg/s, main grip 14.3 cm behind, pull 83 N, turn 3.1 N m, hand speeds 0.3 / 0.3 m/s
[   40.007] [t39464] Blocker: right hold stopped 14.6 cm (trails 14.3); along the weapon: BP_LightDetectionCollider_Box_C_3.Box c1 @0-50 cm r14=0; BP_LightDetectionCollider_Sphere_C_1.Sphere c1 @0-50 cm r14=0; BP_LightDetectionCollider_Sphere_C_7.Sphere c1 @0-50 cm r14=0; BP_SpawnerPoint_Willies_C_2.Sphere c1 @0-50 cm r14=0; AI_BP_C_2147481924.Sphere c1 @0-50 cm r14=0; OWN.Threat Detector c1 @0-50
[   40.007] [t39464] Blocker: right joint drive X 742.859/55.7144/363279 (pos 1 vel 1), Y 870.635/65.2976/456552 (1 1), Z 5900.82/442.561/465182 (1 1) stiffness/damping/max force; limit 40 cm (motions 1 1 1); item 54 cm/s, simulating 1; sphere 0.0 cm from the hold's target
[   40.008] [t39464] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   40.024] [t39464] Blocker: hit OWN Willie_BP_C_2147481932.? (hit shape CharacterMesh0, bone spine_02) by BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147481691, impulse 427
[   40.092] [t39464] Stance: right hand -9 cm ahead of you, 24 cm above your middle, blade 0.22 ahead -0.73 up, hand 17 cm/s (by your view)
[   40.106] [t39464] Two hands trail: hands 73.4 cm apart for 32.6 on the weapon, weapon 25 deg/s, main grip 13.9 cm behind, pull 63 N, turn 3.8 N m, hand speeds 0.2 / 0.2 m/s
[   40.147] [t39464] Grip: right joint before his tick: linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   40.148] [t39464] Grip: right joint after his tick (the game's): linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   40.148] [t39464] Grip: right joint after the mod's change: linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   40.189] [t39464] Stamina: right hand (flat arm, two hands): bar 100.0, burn 26.55 = joint 48 + 1232 (read; 35 N, 8.9 N m) x 0.01 x Muscle Rate 0.38 -> 0.88 x twist 0.50 (gate 0) x 3.0 x weapon tier 1.00 x swing cap 1.56, joint read / tuning gain 1.00; game's swing burn 3.43 a second, Stamina Burn 4.67, Aim Swing Speed 0
[   40.203] [t39464] Hold: BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147481691 (flat arms, two hands, two handles): right grip 10.2 cm / 11 deg off (0 past the wrist), pull 2393 N/m, turn 14.2 N m/rad, carried 34 N, 7.1 N m; left grip 31.3 cm / 0 deg off (0 past the wrist), pull 525 N/m, turn 18.2 N m/rad, carried 27 N, 4.1 N m; arms K 10491 / 10491, mass at the hand 1.91 / 1.91 kg
[   40.203] [t39464] AiSee: 40.20 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 14 gripL 0 massR 1.516 lenR 49.91 lenL 0 combat 0 tip  (732,999,79) 103 cm/s
[   40.203] [t39464] AiSee: 40.20 foe Willie_BP_C_2147481957: tip->chest 228 cm closing 15 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 1 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 
[   40.205] [t39464] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -137, chest -116, hips -163 (chest +47 from hips)
[   40.205] [t39464] Pose: wrists: left twist 80 deg, bend 57 deg; right twist 53 deg, bend 65 deg (twist before the forearm's share)
[   40.205] [t39464] Pose: actor (722, 1001, 86) heading -163, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (713, 1002, 90) target (740, 1008, 66), hand_r (695, 1004, 119) target (697, 1006, 120)
[   40.216] [t39464] Two hands trail: hands 73.4 cm apart for 32.6 on the weapon, weapon 443 deg/s, main grip 10.2 cm behind, pull 34 N, turn 7.1 N m, hand speeds 0.1 / 0.2 m/s
[   40.245] [t39464] Grip: left - mass 0.00 kg force 0 gap 0.0 cm slip 0.00, weapon 0 cm from hand, simulating -1, scale 0.00; right spring mass 1.76 kg force 0 gap 0.3 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   40.245] [t39464] Grip: contacts: his bodies within 4 cm of the weapon axis: pelvis 0.0, spine_02 0.0, hand_r 0.5, thigh_r 1.4, upperarm_l 1.1, lowerarm_l 0.0, hand_l 2.0, thigh_l 0.0, 
[   40.245] [t39464] Grip: contacts: overlapping components: BaseMesh touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; BaseMesh touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sph
[   40.245] [t39464] Grip: right weapon at (695, 1008, 113), hand at (695, 1005, 120), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   40.245] [t39464] Grip: right joint stretch 8.7 cm (5.8, -0.3, -6.4) world, (-5.0, 7.0, 0.3) hand frame, hand anchor Pos2 (-0.0, 0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 3, posed mesh is the joint's 1, hand bones apart 0.0]
[   40.245] [t39464] Grip: right turning error 0.0 deg
[   40.245] [t39464] Hold: right point held 8.7 cm and 172.5 deg behind the controller, hand force 32 N, torque 2.7 N m, dt 0.0138, stopped 8.8 cm, hand on weapon 1.00, contact miss 0.00 cm
[   40.245] [t39464] Grip: right bodies: hand body centre (-7.3, 0.0, -0.0) in the hand bone's frame, weapon body centre (1.1, -0.0, 8.5) in its frame
[   40.259] [t39464] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   40.259] [t39464] Hold: right BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147481691 trails 8.2 cm: -5.5 out from him, -0.7 to the side, -6.1 up; hand pull 30 N, turn 2.3 N m; tilted 130 deg (hand wants 41, 173 apart); joint stretch 8.2 cm, its anchor 0.0 cm from the point held; hand's sphere moving 0 cm/s (its target 10 cm/s); hanging: 0.90 kg centred -30 cm out, -4 to the side, -25 up from the g
[   40.318] [t39464] Hold: right drawn hand 0.4 cm / 2 deg from its grip on BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147481691; item 6.4 cm from your controller
[   40.411] [t39464] Turn: view straight ahead -90, body -163 (-73 from it), crouch 0 cm
[   40.453] [t39464] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   40.456] [t39464] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -141, chest -116, hips -163 (chest +47 from hips)
[   40.456] [t39464] Pose: wrists: left twist 80 deg, bend 41 deg; right twist 46 deg, bend 58 deg (twist before the forearm's share)
[   40.456] [t39464] Pose: actor (722, 1001, 86) heading -163, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (711, 999, 97) target (740, 1008, 65), hand_r (692, 1006, 124) target (697, 1006, 120)
[   40.507] [t39464] Script: 33 s: hsvr.expect two_hand = 1 slow swing: still held (09:53:48.470 UTC)
[   40.507] [t39464] EXPECT PASS: two_hand = 1 (is 1) - slow swing: still held
[   40.507] [t39464] Script: 33 s: hsvr.expect two_line_max < 15 slow swing: follows the two-hand pose (09:53:48.470 UTC)
```

### reg-two-hand__ctl_bastard_knight2 - FAIL (fresh run: passed 21 failed 2, result FAIL, 39 s, spawn 1010 708, min fps 72)

Failed expects:
```
[   32.535] [t33184] EXPECT FAIL: two_line_max < 6 (is 14.4988) - static: follows the two-hand pose
[   48.035] [t33184] EXPECT FAIL: two_line_max < 6 (is 14.4988) - rest: follows the two-hand pose
```
40 log lines before the first failure:
```
[   31.677] [t33184] Grip: right bodies: hand body centre (-7.3, 0.0, 0.0) in the hand bone's frame, weapon body centre (-0.0, -0.0, 17.2) in its frame
[   31.719] [t33184] Hold: right drawn hand 0.0 cm / 0 deg from its grip on ModularWeaponBP_C_2147481758; item 2.9 cm from your controller
[   31.747] [t33184] Pose: left arm stretched x1.02 (B&S): hand 0.9 cm past his reach
[   31.762] [t33184] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -100, chest 107, hips 107 (chest +0 from hips)
[   31.762] [t33184] Pose: wrists: left twist -25 deg, bend 69 deg; right twist -34 deg, bend 30 deg (twist before the forearm's share)
[   31.762] [t33184] Pose: actor (1010, 708, 86) heading 107, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (972, 722, 127) target (972, 721, 127), hand_r (964, 727, 135) target (967, 728, 136)
[   31.801] [t33184] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   31.803] [t33184] Pose: left shoulder reaches 77%: 9.2 cm forward of where the chest has it; last frame's prediction off by 0.0 cm
[   31.924] [t33184] Vignette values: consciousness 95.0, wake up rate 1.00, temperature 1.19
[   31.924] [t33184] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.05, ArmLSta 0.01, ArmRSta 0.07, Vignette_Hot 0.02
[   31.981] [t33184] AiSee: 31.98 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 11 gripL 0 massR 1.26 lenR 90.01 lenL 0 combat 0 tip  (957,794,201) 2 cm/s
[   31.982] [t33184] AiSee: 31.98 foe Willie_BP_C_2147482007: tip->chest 293 cm closing 1 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 1 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1
[   32.026] [t33184] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -101, chest 107, hips 107 (chest +0 from hips)
[   32.026] [t33184] Pose: wrists: left twist -25 deg, bend 69 deg; right twist -34 deg, bend 30 deg (twist before the forearm's share)
[   32.026] [t33184] Pose: actor (1010, 708, 86) heading 107, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (972, 721, 128) target (972, 721, 127), hand_r (964, 726, 136) target (967, 728, 136)
[   32.064] [t33184] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   32.065] [t33184] Stance: right hand 44 cm ahead of you, 48 cm above your middle, blade 0.10 ahead 0.74 up, hand 2 cm/s (by your view)
[   32.106] [t33184] Hold: ModularWeaponBP_C_2147481758 (flat arms, two hands, one handle): right grip 2.9 cm / 2 deg off (0 past the wrist), pull 1775 N/m, turn 38.4 N m/rad, carried 20 N, 2.2 N m; left grip 1.3 cm / 10 deg off (0 past the wrist), pull 2786 N/m, turn 0.0 N m/rad, carried 19 N, 0.0 N m; arms K 10491 / 10491, mass at the hand 1.91 / 1.91 kg
[   32.119] [t33184] Grip: right joint before his tick: linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   32.120] [t33184] Grip: right joint after his tick (the game's): linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   32.120] [t33184] Grip: right joint after the mod's change: linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   32.148] [t33184] Stamina: right hand (flat arm, two hands): bar 100.0, burn 6.78 = joint 28 + 299 (read; 21 N, 2.2 N m) x 0.01 x Muscle Rate 0.38 -> 0.88 x twist 0.50 (gate 0) x 3.0 x weapon tier 1.00 x swing cap 1.56, joint read / tuning gain 1.00; game's swing burn 0.85 a second, Stamina Burn 0.66, Aim Swing Speed 0
[   32.190] [t33184] Grip: left - mass 0.00 kg force 0 gap 0.0 cm slip 0.00, weapon 0 cm from hand, simulating -1, scale 0.00; right spring mass 1.87 kg force 0 gap 0.3 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   32.190] [t33184] Grip: contacts: his bodies within 4 cm of the weapon axis: lowerarm_r 3.9, hand_r 0.6, hand_l 0.5, 
[   32.190] [t33184] Grip: contacts: overlapping components: Head touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; Head touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sphere_C_1.
[   32.190] [t33184] Grip: right weapon at (966, 734, 135), hand at (964, 726, 136), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   32.190] [t33184] Grip: right joint stretch 2.9 cm (-2.5, -1.2, -0.9) world, (0.6, -1.4, 2.5) hand frame, hand anchor Pos2 (0.0, 0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 3, posed mesh is the joint's 1, hand bones apart 0.0]
[   32.190] [t33184] Grip: right turning error 0.0 deg
[   32.190] [t33184] Hold: right point held 2.9 cm and 1.9 deg behind the controller, hand force 20 N, torque 2.1 N m, dt 0.0141, stopped 3.0 cm, hand on weapon 1.00, contact miss 0.00 cm
[   32.190] [t33184] Grip: right bodies: hand body centre (-7.3, 0.0, 0.0) in the hand bone's frame, weapon body centre (-0.0, -0.0, 17.2) in its frame
[   32.220] [t33184] Hold: right drawn hand 0.0 cm / 0 deg from its grip on ModularWeaponBP_C_2147481758; item 3.0 cm from your controller
[   32.289] [t33184] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -102, chest 107, hips 107 (chest +0 from hips)
[   32.289] [t33184] Pose: wrists: left twist -25 deg, bend 69 deg; right twist -34 deg, bend 30 deg (twist before the forearm's share)
[   32.289] [t33184] Pose: actor (1010, 708, 86) heading 107, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (972, 721, 128) target (972, 720, 128), hand_r (964, 726, 136) target (967, 727, 136)
[   32.328] [t33184] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   32.397] [t33184] Turn: view straight ahead 180, body 107 (-73 from it), crouch 0 cm
[   32.398] [t33184] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   32.495] [t33184] AiSee: 32.49 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 11 gripL 0 massR 1.26 lenR 90.01 lenL 0 combat 0 tip  (957,794,202) 0 cm/s
[   32.495] [t33184] AiSee: 32.49 foe Willie_BP_C_2147482007: tip->chest 292 cm closing -0 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 0 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 
[   32.535] [t33184] Script: 25 s: hsvr.expect two_line_max < 6 static: follows the two-hand pose (09:54:34.516 UTC)
```

### reg-two-hand__pull2_spin_longsword - FAIL (fresh run: passed 6 failed 1, result FAIL, 18 s, spawn 1010 708, min fps 72)

Failed expects:
```
[   29.104] [t34684] EXPECT FAIL: held_spin_r < 120 (is 142.417) - 2.5 s after: back at rest in the still hand (deg/s)
```
40 log lines before the first failure:
```
[   28.344] [t34684] Pose: actor (1010, 708, 86) heading 107, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (1035, 747, 136) target (1035, 747, 136), hand_r (973, 729, 134) target (967, 727, 136)
[   28.451] [t34684] Controllers: not read yet (headset session not running, or no action set)
[   28.451] [t34684] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   28.508] [t34684] Turn: view straight ahead 180, body 107 (-73 from it), crouch 0 cm
[   28.508] [t34684] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   28.511] [t34684] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/-0/0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> -0/4/0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> 0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 27
[   28.522] [t34684] AiSee: 28.52 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 11 gripL 0 massR 1.486 lenR 105.1 lenL 0 combat 0 tip  (876,751,180) 438 cm/s
[   28.522] [t34684] AiSee: 28.52 foe Willie_BP_C_2147481964: tip->chest 359 cm closing 97 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.08183 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 1 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0
[   28.536] [t34684] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   28.548] [t34684] Body: actor (1010, 708, 86) pelvis (1010, 708, 96) head (1010, 707, 160) hand_l (1035, 747, 136) hand_r (971, 727, 133) | head above actor 74 cm, physics pelvis 0
[   28.607] [t34684] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -119, chest 107, hips 107 (chest -0 from hips)
[   28.607] [t34684] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -45 deg, bend 39 deg (twist before the forearm's share)
[   28.607] [t34684] Pose: actor (1010, 708, 86) heading 107, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (1035, 747, 136) target (1035, 747, 136), hand_r (969, 727, 134) target (967, 727, 136)
[   28.636] [t34684] Pose: anchor (1000, 708, 169) base yaw 180 (camera yaw 107), camera (1041, 557, 214), head bone found, first person
[   28.650] [t34684] Pose: left hand re-aimed from this frame's shoulder: it had moved 0.01 cm since the solve; hand now 0.00 cm off its target
[   28.674] [t34684] Whoosh: swing: your right ModularWeaponBP_C_2147481711 peak 5.8 m/s relative to Willie_BP_C_2147481939 -> volume 0.38
[   28.688] [t34684] Whoosh: right ModularWeaponBP_C_2147481711 (VR hand, B&S 300-1400 cm/s): whoosh point speed max 622 cm/s, intensity max 0.36, volume max 0.00, sliding 0/37 ticks
[   28.689] [t34684] Grip: left - mass 0.00 kg force 0 gap 0.0 cm slip 0.00, weapon 0 cm from hand, simulating -1, scale 0.00; right spring mass 2.21 kg force 0 gap 0.3 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   28.689] [t34684] Grip: contacts: his bodies within 4 cm of the weapon axis: lowerarm_r 3.3, hand_r 0.9, 
[   28.690] [t34684] Grip: contacts: overlapping components: Head touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; Head touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sphere_C_1.
[   28.690] [t34684] Grip: right weapon at (968, 735, 135), hand at (967, 727, 135), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   28.690] [t34684] Grip: right joint stretch 1.4 cm (-0.5, 0.2, -1.2) world, (-0.6, -1.1, 0.4) hand frame, hand anchor Pos2 (0.0, 0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 6, posed mesh is the joint's 1, hand bones apart 0.0]
[   28.690] [t34684] Grip: right turning error 0.0 deg
[   28.690] [t34684] Hold: right point held 1.4 cm and 6.6 deg behind the controller, hand force 5 N, torque 6.6 N m (at its cap), dt 0.0140, stopped 1.4 cm, hand on weapon 1.00, contact miss 0.00 cm
[   28.690] [t34684] Grip: right bodies: hand body centre (-7.3, 0.0, -0.0) in the hand bone's frame, weapon body centre (-0.0, -0.0, 20.0) in its frame
[   28.719] [t34684] Hold: right drawn hand 0.2 cm / 3 deg from its grip on ModularWeaponBP_C_2147481711; item 1.2 cm from your controller
[   28.744] [t34684] Hold: right ModularWeaponBP_C_2147481711 (flat arm, one hand on its grip): grip 1.3 cm / 8 deg off (0 past the wrist's limit); pull 1062 N/m, 92 N s/m (cap 5409 N), turn 22.3 N m/rad, 1.60 N m s/rad (cap 5.8 N m: its weight about the grip 3.1 of his 18.5, the heavy-weapon cut x0.18 on the rest; 0% into the wrist's edge); carried 7 N, 6.7 N m | pull along the joint's X/Y/Z 1339
[   28.800] [t34684] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   28.871] [t34684] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -116, chest 107, hips 107 (chest +0 from hips)
[   28.871] [t34684] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -17 deg, bend 36 deg (twist before the forearm's share)
[   28.871] [t34684] Pose: actor (1010, 708, 86) heading 107, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (1035, 747, 136) target (1035, 747, 136), hand_r (966, 729, 136) target (967, 727, 136)
[   28.897] [t34684] Stance: not threatening (none; the nearest foe 220 cm away; the game's own was 0)
[   29.022] [t34684] AiSee: 29.02 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 11 gripL 0 massR 1.486 lenR 105.1 lenL 0 combat 0 tip  (991,811,203) 220 cm/s
[   29.022] [t34684] AiSee: 29.02 foe Willie_BP_C_2147481964: tip->chest 268 cm closing -202 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.08183 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage
[   29.050] [t34684] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   29.062] [t34684] Vignette values: consciousness 95.6, wake up rate 1.00, temperature 1.56
[   29.062] [t34684] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.04, ArmRSta 0.09, Vignette_Hot 0.06
[   29.104] [t34684] Script: 22 s: hsvr.expect held_r = 1 still in the hand (10:12:30.825 UTC)
[   29.104] [t34684] EXPECT PASS: held_r = 1 (is 1) - still in the hand
[   29.104] [t34684] Script: 22 s: hsvr.expect held_spin_r < 120 2.5 s after: back at rest in the still hand (deg/s) (10:12:30.825 UTC)
```

### reg-two-hand__park_solid_axe2h - FAIL (fresh run: passed 3 failed 1, result FAIL, 20 s, spawn 945 490, min fps 72)

Failed expects:
```
[   31.558] [t08312] EXPECT FAIL: held_spin_max_r < 150 (is 192.268) - the free hand parked beside it: no wobble (deg/s)
```
40 log lines before the first failure:
```
[   31.101] [t08312] Stance: right hand 33 cm ahead of you, 44 cm above your middle, blade 0.02 ahead 0.57 up, hand 31 cm/s (by your view)
[   31.104] [t08312] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -140, chest 67, hips 67 (chest +0 from hips)
[   31.104] [t08312] Pose: wrists: left twist -47 deg, bend 74 deg; right twist -32 deg, bend 32 deg (twist before the forearm's share)
[   31.104] [t08312] Pose: actor (945, 490, 86) heading 67, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (915, 514, 123) target (919, 516, 118), hand_r (932, 531, 132) target (924, 533, 136)
[   31.114] [t08312] Grip: right joint before his tick: linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   31.115] [t08312] Grip: right joint after his tick (the game's): linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   31.115] [t08312] Grip: right joint after the mod's change: linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   31.143] [t08312] Grip: left - mass 0.00 kg force 0 gap 0.0 cm slip 0.00, weapon 0 cm from hand, simulating -1, scale 0.00; right spring mass 3.31 kg force 0 gap 0.3 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   31.143] [t08312] Grip: contacts: his bodies within 4 cm of the weapon axis: hand_r 0.5, 
[   31.143] [t08312] Grip: contacts: overlapping components: Grip touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; Grip touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sphere_C_1.
[   31.143] [t08312] Grip: right weapon at (939, 535, 131), hand at (932, 531, 132), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   31.143] [t08312] Grip: right joint stretch 10.5 cm (8.8, -2.8, -5.0) world, (-4.7, -2.3, -9.2) hand frame, hand anchor Pos2 (0.0, 0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 3, posed mesh is the joint's 1, hand bones apart 0.0]
[   31.143] [t08312] Grip: right turning error 0.0 deg
[   31.143] [t08312] Hold: right point held 10.5 cm and 12.2 deg behind the controller, hand force 59 N, torque 10.6 N m (at its cap), dt 0.0140, stopped 10.5 cm, hand on weapon 1.00, contact miss 0.00 cm
[   31.143] [t08312] Grip: right bodies: hand body centre (-7.3, 0.0, 0.0) in the hand bone's frame, weapon body centre (-3.1, -0.0, 36.8) in its frame
[   31.184] [t08312] Stamina: right hand (flat arm): bar 100.0, burn 27.84 = joint 54 + 1289 (read; 38 N, 9.0 N m) x 0.01 x Muscle Rate 0.38 -> 0.88 x twist 0.50 (gate 0) x 3.0 x weapon tier 1.00 x swing cap 1.56, joint read / tuning gain 1.00; game's swing burn 3.56 a second, Stamina Burn 2.35, Aim Swing Speed 0
[   31.200] [t08312] Hold: right ModularWeaponBP_Axe2H_C_2147481732 (flat arm, one hand on its grip): grip 10.8 cm / 12 deg off (0 past the wrist's limit); pull 803 N/m, 92 N s/m (cap 6388 N), turn 16.9 N m/rad, 1.93 N m s/rad (cap 10.3 N m: its weight about the grip 9.5 of his 18.4, the heavy-weapon cut x0.09 on the rest; 0% into the wrist's edge); carried 57 N, 7.9 N m | pull along the joint's X
[   31.202] [t08312] Hold: right drawn hand 0.4 cm / 0 deg from its grip on ModularWeaponBP_Axe2H_C_2147481732; item 10.4 cm from your controller
[   31.283] [t08312] Blocker: hit OWN Willie_BP_C_2147481978.? (hit shape CharacterMesh0, bone hand_l) by ModularWeaponBP_Axe2H_C_2147481732, impulse 241
[   31.349] [t08312] Vignette values: consciousness 96.2, wake up rate 1.00, temperature 1.68
[   31.349] [t08312] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.04, ArmRSta 0.19, Vignette_Hot 0.08
[   31.363] [t08312] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   31.365] [t08312] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   31.367] [t08312] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -140, chest 67, hips 67 (chest +0 from hips)
[   31.367] [t08312] Pose: wrists: left twist -47 deg, bend 74 deg; right twist -28 deg, bend 33 deg (twist before the forearm's share)
[   31.367] [t08312] Pose: actor (945, 490, 86) heading 67, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (916, 515, 123) target (919, 516, 118), hand_r (934, 531, 131) target (924, 533, 136)
[   31.409] [t08312] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/-0/0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> -0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 27
[   31.433] [t08312] Blocker: right hold stopped 12.7 cm (trails 13.1); along the weapon: BP_LightDetectionCollider_Box_C_3.Box c1 @0-64 cm r14=0; BP_LightDetectionCollider_Sphere_C_1.Sphere c1 @0-64 cm r14=0; BP_LightDetectionCollider_Sphere_C_7.Sphere c1 @0-64 cm r14=0; AI_BP_C_2147481970.Sphere c1 @0-64 cm r14=0; OWN.Threat Detector c1 @0-64 cm r14=0; OWN.CharacterMesh0 c3 @0-5 cm near hand_r 8
[   31.433] [t08312] Blocker: right joint drive X 294.91/33.766/197027 (pos 1 vel 1), Y 919.929/105.328/744332 (1 1), Z 701.239/80.2891/749646 (1 1) stiffness/damping/max force; limit 40 cm (motions 1 1 1); item 52 cm/s, simulating 1; sphere 0.0 cm from the hold's target
[   31.462] [t08312] Turn: view straight ahead 140, body 67 (-73 from it), crouch 0 cm
[   31.462] [t08312] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   31.462] [t08312] Hold: right ModularWeaponBP_Axe2H_C_2147481732 trails 11.0 cm: -4.5 out from him, -8.5 to the side, -5.2 up; hand pull 34 N, turn 5.2 N m; tilted 47 deg (hand wants 41, 9 apart); joint stretch 11.0 cm, its anchor 0.0 cm from the point held; hand's sphere moving 0 cm/s (its target 0 cm/s); hanging: none
[   31.491] [t08312] Blocker: hit OWN Willie_BP_C_2147481978.? (hit shape CharacterMesh0, bone hand_l) by ModularWeaponBP_Axe2H_C_2147481732, impulse 330
[   31.531] [t08312] AiSee: 31.53 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 10 gripL 0 massR 2.216 lenR 64.04 lenL 0 combat 0 tip  (970,577,167) 29 cm/s
[   31.532] [t08312] AiSee: 31.53 foe Willie_BP_C_2147482003: tip->chest 258 cm closing -23 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 3 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist
[   31.558] [t08312] Perf inside (ms a frame, calls a frame): tick:watch_input 0.05 (1.0), tick:screen_widgets 0.02 (1.0), tick:grab_button 0.06 (1.0), tick:test_room_tick 0.03 (1.0), pose:leg_guard 0.03 (1.0), pose:lamp_probe 0.02 (1.0), pose:arms_and_log 0.15 (1.0), anim:pose_body 0.21 (1.0), after:weapon_spring_after_tick 0.19 (1.0)
[   31.558] [t08312] Perf find all (ms a frame, calls a frame): 0.106 ms, 0.53 calls in all: StaticMeshComponent 0.026 (0.06), Willie_BP_C 0.024 (0.15), Blood_BP_P4_C 0.010 (0.05), UI_Dialog_Widget_Fencer_FreeMode_C 0.009 (0.06), AI_BP_C 0.008 (0.06), RunningBlood_BP_C 0.007 (0.05), UI_WIN_C 0.007 (0.03), UI_Lose_C 0.005 (0.03), UI_NextFIght_C 0.005 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_Altar_Ch
[   31.558] [t08312] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.91 ms a frame, tick 0.20 (1 calls), before tick 0.11 (660 calls), after tick 0.30 (660 calls), pose 0.21 (660 calls), fingers 0.01 (660 calls), feet 0.01 (660 calls), finger copy 0.02 (660 calls), body hit 0.03 (51 calls); config reads 128 a frame; log 1 lines a frame, 0.007 ms
[   31.558] [t08312] Perf game thread: 6.94 ms CPU a frame (50% busy)
[   31.558] [t08312] Script: 24 s: hsvr.expect held_spin_max_r < 150 the free hand parked beside it: no wobble (deg/s) (10:26:25.720 UTC)
```

### reg-two-hand__auto_polehammer - FAIL (fresh run: passed 6 failed 1, result FAIL, 22 s, spawn 923 927, min fps 72)

Failed expects:
```
[   33.580] [t50724] EXPECT FAIL: two_spot_off < 6 (is 9.24833) - hand moved along the shaft: its spot followed it (B&S rest gap 6-9 cm)
```
40 log lines before the first failure:
```
[   33.109] [t50724] Two hands trail: hands 12.6 cm apart for 30.9 on the weapon, weapon 1 deg/s, main grip 9.5 cm behind, pull 67 N, turn 0.0 N m, hand speeds 0.0 / 0.0 m/s
[   33.192] [t50724] Grip: right joint before his tick: linX pos 0 k 4500 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.193] [t50724] Hold: ModularWeaponBP_C_2147481800 (flat arms, two hands, one handle): right grip 9.5 cm / 12 deg off (0 past the wrist), pull 1605 N/m, turn 0.0 N m/rad, carried 72 N, 0.0 N m; left grip 9.2 cm / 5 deg off (0 past the wrist), pull 1762 N/m, turn 36.4 N m/rad, carried 63 N, 10.4 N m; arms K 9789 / 9789, mass at the hand 1.91 / 1.91 kg
[   33.219] [t50724] Blocker: right hold stopped 9.4 cm (trails 9.5); along the weapon: BP_LightDetectionCollider_Box_C_3.Box c1 @0-164 cm r14=0; BP_LightDetectionCollider_Sphere_C_1.Sphere c1 @0-164 cm r14=0; BP_LightDetectionCollider_Sphere_C_7.Sphere c1 @0-164 cm r14=0; AI_BP_C_2147482019.Sphere c1 @0-136 cm r14=0; OWN.Threat Detector c1 @0-95 cm r14=0; OWN.CollisionCylinder c3 @0-27 cm r14=0; 
[   33.219] [t50724] Blocker: right joint drive X 602.354/38.7329/213672 (pos 1 vel 1), Y 1467.98/94.3949/854712 (1 1), Z 1288.33/82.8429/854747 (1 1) stiffness/damping/max force; limit 40 cm (motions 1 1 1); item 3 cm/s, simulating 1; sphere 0.0 cm from the hold's target
[   33.221] [t50724] Two hands trail: hands 12.6 cm apart for 30.9 on the weapon, weapon 1 deg/s, main grip 9.5 cm behind, pull 72 N, turn 0.0 N m, hand speeds 0.0 / 0.0 m/s
[   33.332] [t50724] Two hands trail: hands 12.6 cm apart for 30.9 on the weapon, weapon 1 deg/s, main grip 9.5 cm behind, pull 73 N, turn 0.0 N m, hand speeds 0.0 / 0.0 m/s
[   33.346] [t50724] Hold: right ModularWeaponBP_C_2147481800 trails 9.4 cm: -3.8 out from him, 4.9 to the side, -7.1 up; hand pull 71 N, turn 0.0 N m; tilted 46 deg (hand wants 41, 12 apart); joint stretch 9.4 cm, its anchor 0.0 cm from the point held; hand's sphere moving 0 cm/s (its target 1 cm/s); hanging: none
[   33.360] [t50724] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.363] [t50724] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -59, chest -156, hips 157 (chest +47 from hips)
[   33.363] [t50724] Pose: wrists: left twist -60 deg, bend 63 deg; right twist -36 deg, bend 29 deg (twist before the forearm's share)
[   33.363] [t50724] Pose: actor (923, 927, 86) heading 157, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (883, 919, 152) target (889, 917, 145), hand_r (902, 908, 130) target (896, 910, 137)
[   33.373] [t50724] Grip: right joint after his tick (the game's): linX pos 0 k 4500 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.373] [t50724] Stamina: right hand (flat arm, two hands): bar 100.0, burn 2.08 = joint 100 + 0 (read; 76 N, 0.0 N m) x 0.01 x Muscle Rate 0.38 -> 0.88 x twist 0.50 (gate 0) x 3.0 x weapon tier 1.00 x swing cap 1.56, joint read / tuning gain 1.00; game's swing burn 0.27 a second, Stamina Burn 5.45, Aim Swing Speed 0
[   33.374] [t50724] Grip: right joint after the mod's change: linX pos 0 k 4500 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.443] [t50724] Two hands trail: hands 12.6 cm apart for 30.9 on the weapon, weapon 1 deg/s, main grip 9.4 cm behind, pull 73 N, turn 0.0 N m, hand speeds 0.0 / 0.0 m/s
[   33.456] [t50724] Turn: view straight ahead -130, body 157 (-73 from it), crouch 0 cm
[   33.457] [t50724] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   33.483] [t50724] Vignette values: consciousness 96.1, wake up rate 1.00, temperature 2.45
[   33.483] [t50724] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.04, ArmLSta 0.64, ArmRSta 0.02, Vignette_Hot 0.16
[   33.485] [t50724] Grip: left - mass 0.00 kg force 0 gap 0.0 cm slip 0.00, weapon 0 cm from hand, simulating -1, scale 0.00; right spring mass 3.73 kg force 0 gap 10.0 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   33.485] [t50724] Grip: contacts: his bodies within 4 cm of the weapon axis: hand_r 0.5, hand_l 0.6, 
[   33.485] [t50724] Grip: contacts: overlapping components: Head touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; Head touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sphere_C_1.
[   33.485] [t50724] Grip: right weapon at (897, 914, 129), hand at (902, 908, 130), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   33.485] [t50724] Grip: right joint stretch 9.4 cm (5.7, -2.6, -7.0) world, (4.2, -8.4, 0.3) hand frame, hand anchor Pos2 (0.0, 0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 3, posed mesh is the joint's 1, hand bones apart 0.0]
[   33.485] [t50724] Grip: right turning error 0.0 deg
[   33.485] [t50724] Hold: right point held 9.4 cm and 12.1 deg behind the controller, hand force 71 N, torque 0.0 N m, dt 0.0141, stopped 9.4 cm, hand on weapon 1.00, contact miss 0.00 cm
[   33.485] [t50724] Grip: right bodies: hand body centre (-7.3, 0.0, -0.0) in the hand bone's frame, weapon body centre (-0.6, -0.0, 102.7) in its frame
[   33.487] [t50724] Hold: right drawn hand 0.0 cm / 0 deg from its grip on ModularWeaponBP_C_2147481800; item 9.4 cm from your controller
[   33.497] [t50724] Body: actor (923, 927, 86) pelvis (923, 927, 96) head (922, 930, 160) hand_l (883, 919, 152) hand_r (902, 908, 130) | head above actor 74 cm, physics pelvis 0
[   33.554] [t50724] Two hands trail: hands 12.6 cm apart for 30.9 on the weapon, weapon 1 deg/s, main grip 9.4 cm behind, pull 75 N, turn 0.0 N m, hand speeds 0.0 / 0.0 m/s
[   33.566] [t50724] Perf inside (ms a frame, calls a frame): tick:watch_input 0.05 (1.0), tick:grab_button 0.05 (1.0), tick:test_room_tick 0.03 (1.0), pose:leg_guard 0.05 (1.0), pose:lamp_probe 0.03 (1.0), pose:arms_and_log 0.06 (1.0), anim:pose_body 0.15 (1.0), after:weapon_spring_after_tick 0.25 (1.0)
[   33.566] [t50724] Perf find all (ms a frame, calls a frame): 0.099 ms, 0.51 calls in all: StaticMeshComponent 0.029 (0.06), Willie_BP_C 0.023 (0.14), UI_Dialog_Widget_Fencer_FreeMode_C 0.010 (0.05), Blood_BP_P4_C 0.008 (0.06), RunningBlood_BP_C 0.007 (0.06), AI_BP_C 0.007 (0.05), UI_WIN_C 0.004 (0.02), UI_NextFIght_C 0.003 (0.02), UI_DeathDoor_C 0.003 (0.02), UI_Lose_C 0.003 (0.02), BP_HalfSwor
[   33.566] [t50724] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.84 ms a frame, tick 0.19 (1 calls), before tick 0.11 (587 calls), after tick 0.34 (587 calls), pose 0.16 (587 calls), fingers 0.01 (587 calls), feet 0.01 (587 calls), finger copy 0.01 (587 calls), body hit 0.01 (20 calls); config reads 115 a frame; log 1 lines a frame, 0.008 ms
[   33.566] [t50724] Perf game thread: 4.77 ms CPU a frame (34% busy)
[   33.568] [t50724] AiSee: 33.57 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 13 gripL 0 massR 2.497 lenR 148.7 lenL 0 combat 0 tip  (793,938,233) 2 cm/s
[   33.568] [t50724] AiSee: 33.57 foe Willie_BP_C_2147482052: tip->chest 280 cm closing 1 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.03238 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 4 | AI: DED 1 level 1 threat 1 immed 1 dir (10,44,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 
[   33.580] [t50724] Script: 26 s: hsvr.expect two_hand = 1 hand moved along the shaft: still held (10:44:19.138 UTC)
[   33.580] [t50724] EXPECT PASS: two_hand = 1 (is 1) - hand moved along the shaft: still held
[   33.580] [t50724] Script: 26 s: hsvr.expect two_spot_off < 6 hand moved along the shaft: its spot followed it (B&S rest gap 6-9 cm) (10:44:19.138 UTC)
```

### reg-two-hand__auto_warstaff - FAIL (fresh run: passed 6 failed 1, result FAIL, 23 s, spawn 722 442, min fps 71.9)

Failed expects:
```
[   34.667] [t46460] EXPECT FAIL: two_spot_off < 6 (is 8.06537) - hand moved along the shaft: its spot followed it (B&S rest gap 6-9 cm)
```
40 log lines before the first failure:
```
[   34.113] [t46460] Two hands trail: hands 12.1 cm apart for 29.3 on the weapon, weapon 5 deg/s, main grip 9.4 cm behind, pull 61 N, turn 0.0 N m, hand speeds 0.0 / 0.0 m/s
[   34.198] [t46460] AiSee: 34.20 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 13 gripL 0 massR 1.916 lenR 178.6 lenL 0 combat 0 tip  (868,534,225) 7 cm/s
[   34.199] [t46460] AiSee: 34.20 foe Willie_BP_C_2147482004: tip->chest 357 cm closing -1 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 1 | AI: DED 1 level 1 threat 1 immed 1 dir (-4,45,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dis
[   34.224] [t46460] Two hands trail: hands 12.1 cm apart for 29.3 on the weapon, weapon 3 deg/s, main grip 9.4 cm behind, pull 68 N, turn 0.0 N m, hand speeds 0.0 / 0.0 m/s
[   34.238] [t46460] Grip: right joint before his tick: linX pos 0 k 5000 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   34.280] [t46460] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   34.280] [t46460] Hold: ModularWeaponBP_WarStaff_A_C_2147481755 (flat arms, two hands, one handle): right grip 9.4 cm / 20 deg off (0 past the wrist), pull 1548 N/m, turn 0.0 N m/rad, carried 59 N, 0.0 N m; left grip 8.0 cm / 16 deg off (0 past the wrist), pull 1745 N/m, turn 36.4 N m/rad, carried 53 N, 8.7 N m; arms K 9789 / 9789, mass at the hand 1.91 / 1.91 kg
[   34.282] [t46460] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 150, chest 64, hips 17 (chest +47 from hips)
[   34.282] [t46460] Pose: wrists: left twist -53 deg, bend 68 deg; right twist -57 deg, bend 37 deg (twist before the forearm's share)
[   34.282] [t46460] Pose: actor (722, 442, 86) heading 17, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (749, 473, 148) target (743, 471, 141), hand_r (724, 469, 131) target (731, 473, 136)
[   34.335] [t46460] Two hands trail: hands 12.1 cm apart for 29.3 on the weapon, weapon 1 deg/s, main grip 9.4 cm behind, pull 58 N, turn 0.0 N m, hand speeds 0.0 / 0.0 m/s
[   34.377] [t46460] Grip: right joint after his tick (the game's): linX pos 0 k 5000 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   34.377] [t46460] Stamina: right hand (flat arm, two hands): bar 100.0, burn 1.72 = joint 83 + 0 (read; 61 N, 0.0 N m) x 0.01 x Muscle Rate 0.38 -> 0.88 x twist 0.50 (gate 0) x 3.0 x weapon tier 1.00 x swing cap 1.56, joint read / tuning gain 1.00; game's swing burn 0.22 a second, Stamina Burn 4.58, Aim Swing Speed 0
[   34.377] [t46460] Grip: right joint after the mod's change: linX pos 0 k 5000 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   34.431] [t46460] Strength: training: Muscle Rate 0.3845, Muscle Growth Due 0.00169, Mass Scale 1.0961 | Stamina Burn 4.586 (Swing R 0.221, Swing L 6.736, Lower Body 0.000), Stamina 100.0, Movement Dislocation 3.9, Muscles Growth Rate 0.852, SMH Energy 1.000 -> gain a minute 0.008458 from effort + 0.000713 from movement
[   34.431] [t46460] Strength: rest: Rest Rate 0.1477, Rest 0, Asleep 0, Get Up Rate 0.000, Aim Swing Speed 0.0, Dodge Rate 0.000, Pain 0.00, Temperature 2.106, In Light Meter (Pre Armor) 0.625, Nutrients Due 0.999, Body Liquid 0.997, Dehydration 0.00000, Consciousness 95.1, DressUp 0
[   34.447] [t46460] Two hands trail: hands 12.1 cm apart for 29.3 on the weapon, weapon 1 deg/s, main grip 9.4 cm behind, pull 60 N, turn 0.0 N m, hand speeds 0.0 / 0.0 m/s
[   34.447] [t46460] Hold: right ModularWeaponBP_WarStaff_A_C_2147481755 trails 9.4 cm: -5.1 out from him, 5.0 to the side, -6.1 up; hand pull 57 N, turn 0.0 N m; tilted 57 deg (hand wants 41, 20 apart); joint stretch 9.4 cm, its anchor 0.0 cm from the point held; hand's sphere moving 0 cm/s (its target 1 cm/s); hanging: none
[   34.447] [t46460] Grip: left - mass 0.00 kg force 0 gap 0.0 cm slip 0.00, weapon 0 cm from hand, simulating -1, scale 0.00; right spring mass 2.86 kg force 0 gap 19.3 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   34.448] [t46460] Grip: contacts: his bodies within 4 cm of the weapon axis: hand_r 0.5, hand_l 0.4, 
[   34.448] [t46460] Grip: contacts: overlapping components: Grip touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; Grip touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sphere_C_1.
[   34.448] [t46460] Grip: right weapon at (732, 468, 129), hand at (724, 469, 131), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   34.448] [t46460] Grip: right joint stretch 9.4 cm (-6.5, -3.0, -6.1) world, (3.5, -8.7, -0.7) hand frame, hand anchor Pos2 (0.0, 0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 3, posed mesh is the joint's 1, hand bones apart 0.0]
[   34.448] [t46460] Grip: right turning error 0.0 deg
[   34.448] [t46460] Hold: right point held 9.4 cm and 20.0 deg behind the controller, hand force 57 N, torque 0.0 N m, dt 0.0146, stopped 9.4 cm, hand on weapon 1.00, contact miss 0.00 cm
[   34.448] [t46460] Grip: right bodies: hand body centre (-7.3, 0.0, -0.0) in the hand bone's frame, weapon body centre (-0.0, 0.0, 107.5) in its frame
[   34.450] [t46460] Hold: right drawn hand 0.0 cm / 0 deg from its grip on ModularWeaponBP_WarStaff_A_C_2147481755; item 9.4 cm from your controller
[   34.530] [t46460] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   34.533] [t46460] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 147, chest 64, hips 17 (chest +47 from hips)
[   34.533] [t46460] Pose: wrists: left twist -52 deg, bend 67 deg; right twist -57 deg, bend 37 deg (twist before the forearm's share)
[   34.533] [t46460] Pose: actor (722, 442, 86) heading 17, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (749, 473, 148) target (742, 471, 141), hand_r (724, 469, 131) target (731, 473, 136)
[   34.558] [t46460] Two hands trail: hands 12.1 cm apart for 29.3 on the weapon, weapon 2 deg/s, main grip 9.4 cm behind, pull 60 N, turn 0.0 N m, hand speeds 0.0 / 0.0 m/s
[   34.584] [t46460] Blocker: right hold stopped 9.4 cm (trails 9.4); along the weapon: BP_LightDetectionCollider_Box_C_3.Box c1 @0-179 cm r14=0; BP_LightDetectionCollider_Sphere_C_1.Sphere c1 @0-179 cm r14=0; BP_LightDetectionCollider_Sphere_C_7.Sphere c1 @0-179 cm r14=0; OWN.CollisionCylinder c3 @0-0 cm r14=0; OWN.Threat Detector c1 @0-74 cm r14=0; OWN.CharacterMesh0 c3 @0-30 cm near hand_r 8 cm
[   34.584] [t46460] Blocker: right joint drive X 663.77/42.6821/241532 (pos 1 vel 1), Y 1743.37/112.103/968573 (1 1), Z 2122.76/136.499/968573 (1 1) stiffness/damping/max force; limit 40 cm (motions 1 1 1); item 3 cm/s, simulating 1; sphere 0.0 cm from the hold's target
[   34.613] [t46460] Turn: view straight ahead 90, body 17 (-73 from it), crouch 0 cm
[   34.613] [t46460] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   34.667] [t46460] Body: actor (722, 442, 86) pelvis (722, 442, 96) head (722, 441, 160) hand_l (749, 473, 148) hand_r (724, 469, 131) | head above actor 74 cm, physics pelvis 0
[   34.667] [t46460] Script: 27 s: hsvr.expect two_hand = 1 hand moved along the shaft: still held (10:45:03.049 UTC)
[   34.667] [t46460] EXPECT PASS: two_hand = 1 (is 1) - hand moved along the shaft: still held
[   34.667] [t46460] Script: 27 s: hsvr.expect two_spot_off < 6 hand moved along the shaft: its spot followed it (B&S rest gap 6-9 cm) (10:45:03.049 UTC)
```

## LEAK (failed shared, passed fresh)

### reg-crossbow__xbow_roll_m - LEAK (shared run: passed 6 failed 1, result FAIL, 26 s, spawn 460 477, min fps 72)

Failed expects:
```
[  158.037] [t32552] EXPECT FAIL: xforearm_l < -0.2 (is 0.513568) - front forearm under the stock
```
40 log lines before the first failure:
```
[  157.374] [t32552] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 130, chest 24, hips -23 (chest +47 from hips)
[  157.374] [t32552] Pose: wrists: left twist 41 deg, bend 57 deg; right twist -63 deg, bend 46 deg (twist before the forearm's share)
[  157.375] [t32552] Pose: actor (460, 477, 86) heading -23, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (522, 480, 136) target (534, 493, 120), hand_r (493, 496, 131) target (487, 495, 137)
[  157.414] [t32552] Turn: view straight ahead 50, body -23 (-73 from it), crouch 0 cm
[  157.414] [t32552] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[  157.442] [t32552] Two hands trail: hands 53.4 cm apart for 32.6 on the weapon, weapon 322 deg/s, main grip 14.7 cm behind, pull 117 N, turn 26.1 N m (cap), hand speeds 0.0 / 3.1 m/s
[  157.537] [t32552] Body: actor (460, 477, 86) pelvis (460, 477, 96) head (461, 475, 160) hand_l (513, 494, 104) hand_r (488, 497, 127) | head above actor 74 cm, physics pelvis 0
[  157.539] [t32552] Stance: not threatening (none; the nearest foe 154 cm away; the game's own was 0)
[  157.552] [t32552] Two hands trail: hands 63.3 cm apart for 32.6 on the weapon, weapon 376 deg/s, main grip 18.5 cm behind, pull 107 N, turn 24.1 N m (cap), hand speeds 0.0 / 3.5 m/s
[  157.567] [t32552] Hold: BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147478785 (flat arms, two hands, two handles): right grip 18.5 cm / 1 deg off (0 past the wrist), pull 1748 N/m, turn 14.2 N m/rad, carried 97 N, 22.2 N m; left grip 18.4 cm / 0 deg off (0 past the wrist), pull 519 N/m, turn 18.2 N m/rad, carried 84 N, 5.8 N m; arms K 10491 / 10491, mass at the hand 1.91 / 1.91 kg
[  157.569] [t32552] Pose: left shoulder reaches 100%: 10.3 cm forward of where the chest has it; last frame's prediction off by 0.0 cm
[  157.622] [t32552] Grip: left - mass 1.76 kg force 0 gap 0.3 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00; right spring mass 1.76 kg force 0 gap 0.3 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[  157.622] [t32552] Grip: contacts: his bodies within 4 cm of the weapon axis: hand_r 0.5, lowerarm_l 2.0, hand_l 2.0, 
[  157.623] [t32552] Grip: contacts: overlapping components: BaseMesh touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_4.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; BaseMesh touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_4.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sph
[  157.623] [t32552] Grip: right weapon at (483, 493, 122), hand at (486, 495, 129), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[  157.623] [t32552] Grip: right joint stretch 17.2 cm (-8.8, 4.8, -13.9) world, (-16.7, 2.1, 3.4) hand frame, hand anchor Pos2 (-0.0, 0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 3, posed mesh is the joint's 1, hand bones apart 0.0]
[  157.623] [t32552] Grip: right turning error 0.0 deg
[  157.623] [t32552] Hold: right point held 17.2 cm and 124.0 deg behind the controller, hand force 93 N, torque 21.9 N m (at its cap), dt 0.0140, stopped 17.2 cm, hand on weapon 1.00, contact miss 0.00 cm
[  157.623] [t32552] Grip: right bodies: hand body centre (-7.3, -0.0, -0.0) in the hand bone's frame, weapon body centre (1.1, -0.0, 8.5) in its frame
[  157.625] [t32552] Test: xbow_hand left: target 2, grab point 3.5 cm from it
[  157.625] [t32552] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 129, chest 24, hips -23 (chest +47 from hips)
[  157.625] [t32552] Pose: wrists: left twist 79 deg, bend 79 deg; right twist -171 deg, bend 86 deg (twist before the forearm's share)
[  157.625] [t32552] Pose: actor (460, 477, 86) heading -23, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (496, 498, 98) target (484, 518, 75), hand_r (486, 495, 129) target (487, 495, 137)
[  157.626] [t32552] Pose: anchor (466, 485, 169) base yaw 50 (camera yaw -23), camera (342, 557, 214), head bone found, first person
[  157.636] [t32552] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[  157.636] [t32552] LookDot: Willie_BP_C_2147479030: his AI's own -0.95 -> from your head -0.95 (162 cm)
[  157.649] [t32552] Blocker: right hold stopped 15.7 cm (trails 16.5); along the weapon: BP_LightDetectionCollider_Box_C_3.Box c1 @0-50 cm r14=0; BP_LightDetectionCollider_Sphere_C_1.Sphere c1 @0-50 cm r14=0; BP_LightDetectionCollider_Sphere_C_7.Sphere c1 @0-50 cm r14=0; AI_BP_C_2147479035.Sphere c1 @0-50 cm r14=0; OWN.Threat Detector c1 @0-50 cm r14=0; OWN.CharacterMesh0 c3 @0-37 cm near hand_l 
[  157.649] [t32552] Blocker: right joint drive X 879.135/65.9351/363279 (pos 1 vel 1), Y 1275.6/95.6703/456552 (1 1), Z 1368.72/102.654/465182 (1 1) stiffness/damping/max force; limit 40 cm (motions 1 1 1); item 90 cm/s, simulating 1; sphere 0.0 cm from the hold's target
[  157.663] [t32552] Whoosh: right BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147478785 (VR hand, B&S 300-1400 cm/s): whoosh point speed max 380 cm/s, intensity max 0.04, volume max 0.00, sliding 0/36 ticks
[  157.664] [t32552] Two hands trail: hands 64.1 cm apart for 32.6 on the weapon, weapon 368 deg/s, main grip 15.6 cm behind, pull 83 N, turn 20.2 N m (cap), hand speeds 0.0 / 3.0 m/s
[  157.708] [t32552] Hold: right drawn hand 1.1 cm / 5 deg from its grip on BP_Weapon_Ranged_Weapon_Crossbow_Light_C_2147478785; item 10.3 cm from your controller
[  157.748] [t32552] AiSee: 157.75 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 14 gripL 0 massR 1.516 lenR 49.91 lenL 0 combat 0 tip  (471,512,89) 238 cm/s
[  157.748] [t32552] AiSee: 157.75 foe Willie_BP_C_2147479030: tip->chest 194 cm closing 151 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.0989 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 
[  157.886] [t32552] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[  157.889] [t32552] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 128, chest 24, hips -23 (chest +47 from hips)
[  157.889] [t32552] Pose: wrists: left twist -153 deg, bend 55 deg; right twist -57 deg, bend 152 deg (twist before the forearm's share)
[  157.889] [t32552] Pose: actor (460, 477, 86) heading -23, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (470, 497, 117) target (454, 519, 109), hand_r (498, 489, 134) target (486, 495, 137)
[  158.037] [t32552] Script: 150 s: hsvr.expect two_hand = 1 front grip taken by grip (09:30:45.880 UTC)
[  158.037] [t32552] EXPECT PASS: two_hand = 1 (is 1) - front grip taken by grip
[  158.037] [t32552] Script: 150 s: hsvr.expect xforearm_l < -0.2 front forearm under the stock (09:30:45.880 UTC)
```

### reg-test-room__book_weapons - LEAK (shared run: passed 9 failed 1, result FAIL, 27 s, spawn 923 927, min fps 72)

Failed expects:
```
[   53.333] [t08196] EXPECT FAIL: room_moved = 0 (is 1) - nothing moving 3 s later
```
40 log lines before the first failure:
```
[   52.001] [t08196] Pose: actor (923, 927, 86) heading -122, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (877, 920, 114) target (877, 920, 114), hand_r (944, 894, 120) target (944, 894, 120)
[   52.068] [t08196] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   52.193] [t08196] AiSee: 52.19 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   52.193] [t08196] AiSee: 52.19 foe Willie_BP_C_2147481322: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 0 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging - stam
[   52.265] [t08196] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -92, chest -122, hips -122 (chest +0 from hips)
[   52.265] [t08196] Pose: wrists: left twist 1 deg, bend 22 deg; right twist -25 deg, bend 22 deg (twist before the forearm's share)
[   52.265] [t08196] Pose: actor (923, 927, 86) heading -122, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (879, 923, 111) target (879, 923, 111), hand_r (945, 896, 127) target (945, 896, 127)
[   52.318] [t08196] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   52.321] [t08196] Pose: left hand re-aimed from this frame's shoulder: it had moved 0.76 cm since the solve; hand now 0.00 cm off its target
[   52.372] [t08196] Vignette values: consciousness 97.9, wake up rate 1.00, temperature 1.30
[   52.372] [t08196] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.02, Vignette_Hot 0.03
[   52.374] [t08196] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   52.377] [t08196] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/-0/-0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> -0/4/-0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> -0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15:
[   52.377] [t08196] Fingers right (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/0/0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/-0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> -0/15/6 deg, spread 4->1, tip 19.5 cm from hand, palmward 5.5->0.6; ring 0.15: 2
[   52.386] [t08196] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   52.386] [t08196] Fingers shown: right curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 15.9, middle 16.5, ring 15.8, pinky 14.3 cm (four-finger mean 15.6)
[   52.401] [t08196] Turn: view straight ahead -130, body -122 (+8 from it), crouch 0 cm
[   52.529] [t08196] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -87, chest -122, hips -122 (chest +0 from hips)
[   52.529] [t08196] Pose: wrists: left twist 4 deg, bend 20 deg; right twist -40 deg, bend 31 deg (twist before the forearm's share)
[   52.529] [t08196] Pose: actor (923, 927, 86) heading -122, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (881, 927, 112) target (881, 927, 112), hand_r (945, 896, 135) target (945, 896, 135)
[   52.557] [t08196] Pose: anchor (917, 920, 169) base yaw -130 (camera yaw -122), camera (1034, 1042, 214), head bone found, first person
[   52.567] [t08196] Body: actor (923, 927, 86) pelvis (923, 927, 96) head (923, 928, 160) hand_l (881, 927, 112) hand_r (945, 896, 136) | head above actor 74 cm, physics pelvis 0
[   52.568] [t08196] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   52.693] [t08196] AiSee: 52.69 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   52.693] [t08196] AiSee: 52.69 foe Willie_BP_C_2147481322: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 0 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging - stam
[   52.793] [t08196] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -83, chest -122, hips -122 (chest +0 from hips)
[   52.793] [t08196] Pose: wrists: left twist 10 deg, bend 17 deg; right twist -62 deg, bend 35 deg (twist before the forearm's share)
[   52.793] [t08196] Pose: actor (923, 927, 86) heading -122, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (883, 929, 115) target (883, 929, 115), hand_r (944, 894, 142) target (944, 894, 142)
[   52.818] [t08196] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   53.056] [t08196] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -79, chest -122, hips -122 (chest +0 from hips)
[   53.056] [t08196] Pose: wrists: left twist 18 deg, bend 17 deg; right twist -73 deg, bend 39 deg (twist before the forearm's share)
[   53.056] [t08196] Pose: actor (923, 927, 86) heading -122, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (884, 931, 121) target (884, 931, 121), hand_r (943, 892, 147) target (943, 891, 148)
[   53.082] [t08196] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   53.208] [t08196] AiSee: 53.21 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   53.208] [t08196] AiSee: 53.21 foe Willie_BP_C_2147481322: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging - stam
[   53.307] [t08196] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -75, chest -122, hips -122 (chest +0 from hips)
[   53.307] [t08196] Pose: wrists: left twist 27 deg, bend 23 deg; right twist -76 deg, bend 41 deg (twist before the forearm's share)
[   53.307] [t08196] Pose: actor (923, 927, 86) heading -122, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (884, 932, 128) target (884, 932, 128), hand_r (941, 888, 150) target (941, 888, 151)
[   53.331] [t08196] Script: 46 s: hsvr.expect room_moved = 0 nothing moving 3 s later (09:32:38.768 UTC)
[   53.333] [t08196] TestRoom: Shield_Buckler_3_C_2147481252 moved 29 cm since the mark, from (945, 935, 103) to (920, 950, 103)
```

### reg-two-hand__old_spin_longsword - LEAK (shared run: passed 6 failed 1, result FAIL, 24 s, spawn 1010 708, min fps 72)

Failed expects:
```
[  100.024] [t39820] EXPECT FAIL: held_spin_r < 120 (is 158.904) - 2.5 s after: back at rest in the still hand (deg/s)
```
40 log lines before the first failure:
```
[   99.275] [t39820] Turn: view straight ahead 180, body 180 (+0 from it), crouch 0 cm
[   99.275] [t39820] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   99.275] [t39820] AiSee: 99.28 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 11 gripL 0 massR 1.486 lenR 105.1 lenL 0 combat 0 tip  (955,573,149) 58 cm/s
[   99.276] [t39820] AiSee: 99.28 foe Willie_BP_C_2147479724: tip->chest 406 cm closing -16 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 3 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist
[   99.315] [t39820] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   99.319] [t39820] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/-0/-0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/-0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> -0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 
[   99.417] [t39820] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 158, chest 180, hips -180 (chest +0 from hips)
[   99.417] [t39820] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -47 deg, bend 50 deg (twist before the forearm's share)
[   99.417] [t39820] Pose: actor (1010, 708, 86) heading 180, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (979, 744, 136) target (979, 744, 136), hand_r (979, 677, 133) target (978, 673, 136)
[   99.428] [t39820] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   99.552] [t39820] Whoosh: swing: your right ModularWeaponBP_C_2147479466 peak 6.2 m/s relative to Willie_BP_C_2147479707 -> volume 0.42
[   99.566] [t39820] Whoosh: right ModularWeaponBP_C_2147479466 (VR hand, B&S 300-1400 cm/s): whoosh point speed max 658 cm/s, intensity max 0.39, volume max 0.00, sliding 0/36 ticks
[   99.567] [t39820] LookDot: Willie_BP_C_2147479724: his AI's own -0.99 -> from your head -0.99 (328 cm)
[   99.593] [t39820] Body: actor (1010, 708, 86) pelvis (1010, 708, 96) head (1009, 708, 160) hand_l (979, 744, 136) hand_r (978, 672, 135) | head above actor 74 cm, physics pelvis 0
[   99.595] [t39820] Grip: left - mass 0.00 kg force 0 gap 0.0 cm slip 0.00, weapon 0 cm from hand, simulating -1, scale 0.00; right spring mass 2.21 kg force 0 gap 0.5 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   99.595] [t39820] Grip: contacts: his bodies within 4 cm of the weapon axis: lowerarm_r 3.2, hand_r 0.8, 
[   99.595] [t39820] Grip: contacts: overlapping components: Head touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_4.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; Head touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_4.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sphere_C_1.
[   99.595] [t39820] Grip: right weapon at (970, 676, 134), hand at (978, 672, 135), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   99.595] [t39820] Grip: right joint stretch 1.2 cm (-0.6, -0.2, -1.1) world, (-0.8, -1.0, 0.2) hand frame, hand anchor Pos2 (0.0, 0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 6, posed mesh is the joint's 1, hand bones apart 0.0]
[   99.595] [t39820] Grip: right turning error 3.9 deg
[   99.595] [t39820] Hold: right point held 1.2 cm and 2.2 deg behind the controller, hand force 6 N, torque 6.9 N m (at its cap), dt 0.0141, stopped 1.2 cm, hand on weapon 1.00, contact miss 0.00 cm
[   99.595] [t39820] Grip: right bodies: hand body centre (-7.3, -0.0, -0.0) in the hand bone's frame, weapon body centre (-0.0, -0.0, 20.0) in its frame
[   99.623] [t39820] Hold: right ModularWeaponBP_C_2147479466 (flat arm, one hand on its grip): grip 1.2 cm / 8 deg off (0 past the wrist's limit); pull 1063 N/m, 93 N s/m (cap 5409 N), turn 22.3 N m/rad, 1.60 N m s/rad (cap 5.8 N m: its weight about the grip 3.1 of his 18.5, the heavy-weapon cut x0.18 on the rest; 0% into the wrist's edge); carried 7 N, 6.8 N m | pull along the joint's X/Y/Z 1347
[   99.639] [t39820] Hold: right drawn hand 0.2 cm / 3 deg from its grip on ModularWeaponBP_C_2147479466; item 1.4 cm from your controller
[   99.639] [t39820] Pose: anchor (1000, 708, 169) base yaw 180 (camera yaw 180), camera (1170, 683, 214), head bone found, first person
[   99.680] [t39820] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 163, chest -180, hips -180 (chest +0 from hips)
[   99.680] [t39820] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -22 deg, bend 34 deg (twist before the forearm's share)
[   99.680] [t39820] Pose: actor (1010, 708, 86) heading 180, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (979, 744, 136) target (979, 744, 136), hand_r (977, 672, 136) target (978, 673, 136)
[   99.692] [t39820] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   99.789] [t39820] AiSee: 99.79 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 11 gripL 0 massR 1.486 lenR 105.1 lenL 0 combat 0 tip  (910,736,196) 82 cm/s
[   99.789] [t39820] AiSee: 99.79 foe Willie_BP_C_2147479724: tip->chest 423 cm closing 38 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 
[   99.913] [t39820] Vignette values: consciousness 94.7, wake up rate 1.00, temperature 1.56
[   99.913] [t39820] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.05, ArmRSta 0.17, Vignette_Hot 0.06
[   99.930] [t39820] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 168, chest -180, hips -180 (chest +0 from hips)
[   99.930] [t39820] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -19 deg, bend 34 deg (twist before the forearm's share)
[   99.930] [t39820] Pose: actor (1010, 708, 86) heading 180, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (979, 744, 136) target (979, 744, 136), hand_r (978, 672, 136) target (978, 673, 136)
[   99.956] [t39820] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[  100.024] [t39820] Script: 93 s: hsvr.expect held_r = 1 still in the hand (10:07:17.523 UTC)
[  100.024] [t39820] EXPECT PASS: held_r = 1 (is 1) - still in the hand
[  100.024] [t39820] Script: 93 s: hsvr.expect held_spin_r < 120 2.5 s after: back at rest in the still hand (deg/s) (10:07:17.523 UTC)
```

### reg-two-hand__park_press_warstaff - LEAK (shared run: passed 3 failed 1, result FAIL, 25 s, spawn 722 442, min fps 71.9)

Failed expects:
```
[   74.553] [t40968] EXPECT FAIL: held_spin_max_r < 150 (is 258.467) - the free hand parked beside it: no wobble (deg/s)
```
40 log lines before the first failure:
```
[   73.928] [t40968] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.05, ArmRSta 0.28, Vignette_Hot 0.08
[   73.988] [t40968] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 62, chest 137, hips 90 (chest +47 from hips)
[   73.988] [t40968] Pose: wrists: left twist 17 deg, bend 65 deg; right twist -67 deg, bend 39 deg (twist before the forearm's share)
[   73.988] [t40968] Pose: actor (722, 442, 86) heading 90, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (685, 486, 135) target (685, 486, 134), hand_r (695, 462, 139) target (695, 460, 136)
[   74.027] [t40968] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   74.083] [t40968] Stance: right hand 24 cm ahead of you, 47 cm above your middle, blade 0.91 ahead 0.21 up, hand 3 cm/s (by your view)
[   74.096] [t40968] Grip: right joint before his tick: linX pos 0 k 5000 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   74.152] [t40968] AiSee: 74.15 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 13 gripL 0 massR 1.916 lenR 178.6 lenL 0 combat 0 tip  (764,629,168) 26 cm/s
[   74.152] [t40968] AiSee: 74.15 foe Willie_BP_C_2147480431: tip->chest 408 cm closing 3 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1
[   74.221] [t40968] Grip: right joint after his tick (the game's): linX pos 0 k 5000 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   74.222] [t40968] Stamina: right hand (flat arm): bar 100.0, burn 27.71 = joint 14 + 1322 (read; 10 N, 9.6 N m) x 0.01 x Muscle Rate 0.38 -> 0.88 x twist 0.50 (gate 0) x 3.0 x weapon tier 1.00 x swing cap 1.56, joint read / tuning gain 1.00; game's swing burn 3.47 a second, Stamina Burn 2.29, Aim Swing Speed 0
[   74.222] [t40968] Grip: right joint after the mod's change: linX pos 0 k 5000 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   74.251] [t40968] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 67, chest 137, hips 90 (chest +47 from hips)
[   74.251] [t40968] Pose: wrists: left twist 19 deg, bend 64 deg; right twist -68 deg, bend 38 deg (twist before the forearm's share)
[   74.251] [t40968] Pose: actor (722, 442, 86) heading 90, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (685, 485, 134) target (685, 485, 134), hand_r (695, 462, 138) target (695, 459, 136)
[   74.291] [t40968] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   74.294] [t40968] Pose: left hand re-aimed from this frame's shoulder: it had moved 0.01 cm since the solve; hand now 0.00 cm off its target
[   74.319] [t40968] Hold: right ModularWeaponBP_WarStaff_A_C_2147480175 (flat arm, one hand on its grip): grip 2.3 cm / 40 deg off (0 past the wrist's limit); pull 940 N/m, 94 N s/m (cap 6040 N), turn 19.5 N m/rad, 2.08 N m s/rad (cap 19.9 N m: its weight about the grip 19.9 of his 19.9, the heavy-weapon cut x0.10 on the rest; 2% into the wrist's edge); carried 10 N, 9.6 N m | pull along the join
[   74.319] [t40968] Grip: left - mass 0.00 kg force 0 gap 0.0 cm slip 0.00, weapon 0 cm from hand, simulating -1, scale 0.00; right spring mass 2.86 kg force 0 gap 18.4 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   74.319] [t40968] Grip: contacts: his bodies within 4 cm of the weapon axis: hand_r 0.5, lowerarm_l 2.1, 
[   74.319] [t40968] Grip: contacts: overlapping components: Grip touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_3.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; Grip touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_3.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sphere_C_1.
[   74.319] [t40968] Grip: right weapon at (699, 466, 133), hand at (695, 462, 138), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   74.319] [t40968] Grip: right joint stretch 2.3 cm (0.0, -0.0, -2.3) world, (-1.7, -1.4, -0.6) hand frame, hand anchor Pos2 (0.0, 0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 3, posed mesh is the joint's 1, hand bones apart 0.0]
[   74.319] [t40968] Grip: right turning error 0.0 deg
[   74.319] [t40968] Hold: right point held 2.3 cm and 40.0 deg behind the controller, hand force 10 N, torque 9.6 N m, dt 0.0138, stopped 2.3 cm, hand on weapon 1.00, contact miss 0.00 cm
[   74.319] [t40968] Grip: right bodies: hand body centre (-7.3, 0.0, -0.0) in the hand bone's frame, weapon body centre (-0.0, 0.0, 107.5) in its frame
[   74.321] [t40968] Hold: right drawn hand 0.0 cm / 0 deg from its grip on ModularWeaponBP_WarStaff_A_C_2147480175; item 2.3 cm from your controller
[   74.345] [t40968] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   74.360] [t40968] Turn: view straight ahead 90, body 90 (+0 from it), crouch 0 cm
[   74.361] [t40968] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   74.364] [t40968] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/-0/0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/-0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> 0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 27
[   74.456] [t40968] Body: actor (722, 442, 86) pelvis (722, 442, 96) head (724, 442, 160) hand_l (685, 485, 134) hand_r (695, 462, 138) | head above actor 74 cm, physics pelvis 0
[   74.484] [t40968] Perf inside (ms a frame, calls a frame): tick:watch_input 0.05 (1.0), tick:grab_button 0.06 (1.0), tick:test_room_tick 0.04 (1.0), pose:arms_and_log 0.16 (1.0), anim:pose_body 0.21 (1.0), after:weapon_spring_after_tick 0.19 (1.0)
[   74.484] [t40968] Perf find all (ms a frame, calls a frame): 0.099 ms, 0.56 calls in all: Willie_BP_C 0.026 (0.15), StaticMeshComponent 0.020 (0.06), UI_Dialog_Widget_Fencer_FreeMode_C 0.011 (0.06), Blood_BP_P4_C 0.007 (0.06), AI_BP_C 0.007 (0.06), RunningBlood_BP_C 0.007 (0.06), UI_WIN_C 0.005 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_HalfSwor
[   74.484] [t40968] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.85 ms a frame, tick 0.19 (1 calls), before tick 0.11 (597 calls), after tick 0.29 (597 calls), pose 0.21 (597 calls), fingers 0.01 (597 calls), feet 0.01 (597 calls), finger copy 0.02 (597 calls), body hit 0.00 (16 calls); config reads 105 a frame; log 1 lines a frame, 0.006 ms
[   74.484] [t40968] Perf game thread: 5.64 ms CPU a frame (41% busy)
[   74.502] [t40968] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 72, chest 137, hips 90 (chest +47 from hips)
[   74.502] [t40968] Pose: wrists: left twist 19 deg, bend 64 deg; right twist -71 deg, bend 39 deg (twist before the forearm's share)
[   74.502] [t40968] Pose: actor (722, 442, 86) heading 90, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (685, 485, 134) target (685, 485, 134), hand_r (695, 462, 138) target (695, 459, 136)
[   74.553] [t40968] Script: 67 s: hsvr.expect held_spin_max_r < 150 the free hand parked beside it: no wobble (deg/s) (10:27:52.400 UTC)
```

## Only SLOW

none

## Record-only cases (all expects are (record))

none
