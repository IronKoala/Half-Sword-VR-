# sweep-k7qk7k-main-2026-12-11T074354Z, sweep-k7qk7k-main-rest-2026-12-11T085534Z, sweep-k7qk7k-main-rest2-2026-12-11T091050Z

102 cases: 81 pass (of which 2 LEAK: fail shared, pass fresh), 21 fail/timeout in the final run, 0 only SLOW.

## Failed or timed out (final run)

### neck-grab__two_hand_head_70 - FAIL (fresh run: passed 3 failed 1, result FAIL, 21 s, spawn 460 477, min fps 72)

WAIT TIMEOUT:
```
[   32.202] [t04320] WAIT TIMEOUT: neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wrench on an awake foe snaps his neck
```
40 log lines before the first failure:
```
[   31.706] [t04320] Pose: right shoulder reaches 100%: 10.3 cm forward of where the chest has it; last frame's prediction off by 0.0 cm
[   31.706] [t04320] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 128, chest 54, hips 54 (chest -0 from hips)
[   31.706] [t04320] Pose: wrists: left twist 90 deg, bend 56 deg; right twist 78 deg, bend 85 deg (twist before the forearm's share)
[   31.706] [t04320] Pose: actor (381, 577, 86) heading 54, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (435, 554, 150) target (438, 556, 153), hand_r (416, 561, 153) target (428, 576, 160)
[   31.707] [t04320] Pose: anchor (388, 584, 169) base yaw 48 (camera yaw 54), camera (283, 470, 215), head bone found, first person
[   31.730] [t04320] Body grab: left 5.89 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 0, sheathing 0, unsheathing 0
[   31.730] [t04320] Body grab: left 5.89 s: joint force 1874 / torque 11994, release rate 0.00, stretch -7.2 cm; victim strangle 0.00, choke 0.000, consciousness 97, throat force 0, being grabbed 1, moving 0 cm/s
[   31.730] [t04320] Body grab: right 5.89 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 1, sheathing 0, unsheathing 0
[   31.730] [t04320] Body grab: right 5.89 s: joint force 839 / torque 11890, release rate 0.00, stretch -8.0 cm; victim strangle 0.00, choke 0.000, consciousness 97, throat force 0, being grabbed 1, moving 0 cm/s
[   31.841] [t04320] Body grab: left 6.00 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 0, sheathing 0, unsheathing 0
[   31.841] [t04320] Body grab: left 6.00 s: joint force 1855 / torque 12586, release rate 0.00, stretch -6.9 cm; victim strangle 0.00, choke 0.000, consciousness 97, throat force 0, being grabbed 1, moving 0 cm/s
[   31.841] [t04320] Body grab: right 6.00 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 1, sheathing 0, unsheathing 0
[   31.841] [t04320] Body grab: right 6.00 s: joint force 779 / torque 11209, release rate 0.00, stretch -7.8 cm; victim strangle 0.00, choke 0.000, consciousness 97, throat force 0, being grabbed 1, moving 0 cm/s
[   31.873] [t04320] Pose: right arm stretched x1.01 (B&S): hand 0.6 cm past his reach
[   31.884] [t04320] Joints: Willie_BP_C_2147481944 (neck dislocated 0, snapped 0, arm R/L dislocated 0/0, invulnerable 0, dislocation blocked 0): neck_01(of spine_05): bend 14 deg (dot 0.97) twist 27 [strain 0.00 state 0.00 health 100] neck_02(of neck_01): bend 10 deg (dot 0.98) twist 27 Head(of neck_02): bend 19 deg (dot 0.95) twist -18 upperarm_r(of clavicle_r): bend 64 deg (dot 0.43) twist -26
[   31.912] [t04320] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.3, Pain Stumble Delayed 0.4, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   31.916] [t04320] Arm lag: left hand carries 13.3 kg (half his body (by the head)), arm at x0.84 of fresh (tonus 1.00 x upper body 1.00 x extra 1.00 = 1.00, x 1.68 All Body Tonus 100 / stamina 68): hand 0.1 cm behind your controller (most 1.7), 5 N into the load; arm 1.91 kg at the hand, spring 4798 N/m (fresh 5716), cap 8459 N; grip T 585, slip 0.00
[   31.938] [t04320] Grab hold: left hand pulls CharacterMesh0 bone Head: 11.8 cm off where you took it, 580 N (cap 580, grip T 117, bone 8.4 kg), speed 79 cm/s (top 417)
[   31.938] [t04320] Grab hold: right hand pulls CharacterMesh0 bone Head: 17.9 cm off where you took it, 581 N (cap 581, grip T 117, bone 8.4 kg), speed 79 cm/s (top 417)
[   31.942] [t04320] Arm lag: right hand carries 13.3 kg (half his body (by the head)), arm at x0.84 of fresh (tonus 1.00 x upper body 1.00 x extra 1.00 = 1.00, x 1.68 All Body Tonus 100 / stamina 68): hand 0.1 cm behind your controller (most 1.6), 4 N into the load; arm 1.91 kg at the hand, spring 4800 N/m (fresh 5716), cap 8456 N; grip T 585, slip 0.00
[   31.952] [t04320] Body grab: left 6.11 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 0, sheathing 0, unsheathing 0
[   31.952] [t04320] Body grab: left 6.11 s: joint force 1848 / torque 12623, release rate 0.00, stretch -6.9 cm; victim strangle 0.00, choke 0.000, consciousness 97, throat force 0, being grabbed 1, moving 0 cm/s
[   31.952] [t04320] Body grab: right 6.11 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 1, sheathing 0, unsheathing 0
[   31.952] [t04320] Body grab: right 6.11 s: joint force 796 / torque 11741, release rate 0.00, stretch -7.6 cm; victim strangle 0.00, choke 0.000, consciousness 97, throat force 0, being grabbed 1, moving 0 cm/s
[   31.970] [t04320] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 127, chest 54, hips 54 (chest -0 from hips)
[   31.970] [t04320] Pose: wrists: left twist 92 deg, bend 57 deg; right twist 78 deg, bend 85 deg (twist before the forearm's share)
[   31.970] [t04320] Pose: actor (381, 577, 86) heading 54, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (436, 556, 150) target (440, 557, 153), hand_r (417, 562, 153) target (429, 577, 160)
[   32.063] [t04320] Body grab: left 6.22 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 0, sheathing 0, unsheathing 0
[   32.063] [t04320] Body grab: left 6.22 s: joint force 1902 / torque 12553, release rate 0.00, stretch -7.1 cm; victim strangle 0.00, choke 0.000, consciousness 97, throat force 0, being grabbed 1, moving 0 cm/s
[   32.063] [t04320] Body grab: right 6.22 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 1, sheathing 0, unsheathing 0
[   32.063] [t04320] Body grab: right 6.22 s: joint force 844 / torque 11821, release rate 0.00, stretch -7.5 cm; victim strangle 0.00, choke 0.000, consciousness 97, throat force 0, being grabbed 1, moving 0 cm/s
[   32.092] [t04320] Joints: Willie_BP_C_2147481944 (neck dislocated 0, snapped 0, arm R/L dislocated 0/0, invulnerable 0, dislocation blocked 0): neck_01(of spine_05): bend 15 deg (dot 0.97) twist 27 [strain 0.00 state 0.00 health 100] neck_02(of neck_01): bend 10 deg (dot 0.98) twist 27 Head(of neck_02): bend 22 deg (dot 0.93) twist -18 upperarm_r(of clavicle_r): bend 64 deg (dot 0.43) twist -28
[   32.134] [t04320] Joints: your wrist turns Willie_BP_C_2147481944's neck_01: wrist 70 deg, his 63 deg since you took hold (63 from rest), 11 N m on head (cap 145)
[   32.174] [t04320] Body grab: left 6.33 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 0, sheathing 0, unsheathing 0
[   32.174] [t04320] Body grab: left 6.33 s: joint force 1920 / torque 13348, release rate 0.00, stretch -7.0 cm; victim strangle 0.00, choke 0.000, consciousness 98, throat force 0, being grabbed 1, moving 0 cm/s
[   32.174] [t04320] Body grab: right 6.33 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 1, sheathing 0, unsheathing 0
[   32.174] [t04320] Body grab: right 6.33 s: joint force 893 / torque 12544, release rate 0.00, stretch -7.6 cm; victim strangle 0.00, choke 0.000, consciousness 98, throat force 0, being grabbed 1, moving 0 cm/s
[   32.176] [t04320] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.2, Pain Stumble Delayed 0.3, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   32.176] [t04320] AiSee: 32.18 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   32.177] [t04320] AiSee: 32.18 foe Willie_BP_C_2147481944: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.02227 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 10 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging
```

### neck-grab__two_hand_head - FAIL (fresh run: passed 3 failed 1, result FAIL, 20 s, spawn 945 490, min fps 70.6)

WAIT TIMEOUT:
```
[   31.202] [t39524] WAIT TIMEOUT: neck_snaps = 1 (is 0) after 4.00 s - the two-handed wrench snaps his neck
```
40 log lines before the first failure:
```
[   30.757] [t39524] Body grab: right 5.11 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 1, sheathing 0, unsheathing 0
[   30.757] [t39524] Body grab: right 5.11 s: joint force 1860 / torque 21916, release rate 0.00, stretch -5.7 cm; victim strangle 0.00, choke 0.000, consciousness 66, throat force 0, being grabbed 1, moving 0 cm/s
[   30.762] [t39524] Arm lag: left hand carries 1.7 kg (his arm), arm at x0.89 of fresh (tonus 1.00 x upper body 1.00 x extra 1.00 = 1.00, x 1.78 All Body Tonus 100 / stamina 78): hand 0.0 cm behind your controller (most 0.6), 17 N into the load; arm 1.91 kg at the hand, spring 5089 N/m (fresh 5716), cap 8963 N; grip T 586, slip 0.00
[   30.762] [t39524] Arm lag: right hand carries 14.2 kg (half his body (by the head)), arm at x0.89 of fresh (tonus 1.00 x upper body 1.00 x extra 1.00 = 1.00, x 1.78 All Body Tonus 100 / stamina 78): hand 0.1 cm behind your controller (most 3.3), 24 N into the load; arm 1.91 kg at the hand, spring 5088 N/m (fresh 5716), cap 8963 N; grip T 585, slip 0.00
[   30.828] [t39524] Joints: Willie_BP_C_2147482024 (neck dislocated 0, snapped 0, arm R/L dislocated 0/0, invulnerable 0, dislocation blocked 0): neck_01(of spine_05): bend 28 deg (dot 0.88) twist -34 [strain 0.00 state 0.00 health 99] neck_02(of neck_01): bend 14 deg (dot 0.97) twist -24 Head(of neck_02): bend 28 deg (dot 0.88) twist 27 upperarm_r(of clavicle_r): bend 63 deg (dot 0.46) twist -36
[   30.868] [t39524] Body grab: left 5.22 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 0, sheathing 0, unsheathing 0
[   30.868] [t39524] Body grab: left 5.22 s: joint force 1014 / torque 14857, release rate 0.00, stretch 3.8 cm; victim strangle 0.00, choke 0.000, consciousness 64, throat force 0, being grabbed 1, moving 0 cm/s
[   30.868] [t39524] Body grab: right 5.22 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 1, sheathing 0, unsheathing 0
[   30.868] [t39524] Body grab: right 5.22 s: joint force 1559 / torque 23003, release rate 0.00, stretch -5.8 cm; victim strangle 0.00, choke 0.000, consciousness 64, throat force 0, being grabbed 1, moving 0 cm/s
[   30.870] [t39524] AiSee: 30.87 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   30.871] [t39524] AiSee: 30.87 foe Willie_BP_C_2147482024: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 22 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging - sta
[   30.888] [t39524] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -141, chest 148, hips 148 (chest -0 from hips)
[   30.888] [t39524] Pose: wrists: left twist 91 deg, bend 45 deg; right twist 109 deg, bend 80 deg (twist before the forearm's share)
[   30.888] [t39524] Pose: actor (918, 486, 86) heading 148, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (891, 517, 133) target (886, 522, 139), hand_r (897, 468, 145) target (895, 476, 144)
[   30.898] [t39524] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.2, Pain Stumble Delayed 0.3, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   30.979] [t39524] Body grab: left 5.33 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 0, sheathing 0, unsheathing 0
[   30.979] [t39524] Body grab: left 5.33 s: joint force 985 / torque 12512, release rate 0.00, stretch 2.0 cm; victim strangle 0.00, choke 0.000, consciousness 63, throat force 0, being grabbed 1, moving 0 cm/s
[   30.979] [t39524] Body grab: right 5.33 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 1, sheathing 0, unsheathing 0
[   30.979] [t39524] Body grab: right 5.33 s: joint force 1832 / torque 18203, release rate 0.00, stretch -5.8 cm; victim strangle 0.00, choke 0.000, consciousness 63, throat force 0, being grabbed 1, moving 0 cm/s
[   30.995] [t39524] Joints: Willie_BP_C_2147482024 upperarm_r strains: BD 0.005 (bend dot 0.31, twist 5 deg from rest, counted 5, your wrist 0, free 999 -> dot 1.00), strain 0.02, state 0.00; his resistance 0.06 (consciousness 62, pain 27.7)
[   31.036] [t39524] Joints: Willie_BP_C_2147482024 (neck dislocated 0, snapped 0, arm R/L dislocated 0/0, invulnerable 0, dislocation blocked 0): neck_01(of spine_05): bend 14 deg (dot 0.97) twist -32 [strain 0.00 state 0.00 health 99] neck_02(of neck_01): bend 26 deg (dot 0.90) twist -25 Head(of neck_02): bend 27 deg (dot 0.89) twist 26 upperarm_r(of clavicle_r): bend 74 deg (dot 0.27) twist -46
[   31.091] [t39524] Body grab: left 5.44 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 0, sheathing 0, unsheathing 0
[   31.091] [t39524] Body grab: left 5.44 s: joint force 928 / torque 11903, release rate 0.00, stretch 0.7 cm; victim strangle 0.00, choke 0.000, consciousness 61, throat force 0, being grabbed 1, moving 0 cm/s
[   31.091] [t39524] Body grab: right 5.44 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 1, sheathing 0, unsheathing 0
[   31.091] [t39524] Body grab: right 5.44 s: joint force 1742 / torque 14533, release rate 0.00, stretch -6.2 cm; victim strangle 0.00, choke 0.000, consciousness 61, throat force 0, being grabbed 1, moving 0 cm/s
[   31.109] [t39524] Wrap: left middle on CharacterMesh0 bone clavicle_l: curls -9.00/-9.00/-9.00 (159 queries, finger radius 0.87 cm; palm 8.8 cm from it, snapshot hand 0.3 cm from the drawn hand)
[   31.109] [t39524] Wrap: left middle shown 0.45/0.00/0.00
[   31.110] [t39524] Wrap: right middle on CharacterMesh0 bone Head: curls -9.00/-9.00/-9.00 (159 queries, finger radius 0.87 cm; palm 2.6 cm from it, snapshot hand 0.1 cm from the drawn hand)
[   31.110] [t39524] Wrap: right middle shown 0.80/0.80/0.80
[   31.134] [t39524] Elbow: left arm near Willie_BP_C_2147482024: forearm 18.2 cm from his upperarm_r, speed 11 cm/s (needs 370), in contact since last hit 0
[   31.151] [t39524] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -140, chest 148, hips 148 (chest +0 from hips)
[   31.151] [t39524] Pose: wrists: left twist 90 deg, bend 51 deg; right twist 43 deg, bend 100 deg (twist before the forearm's share)
[   31.151] [t39524] Pose: actor (918, 486, 86) heading 148, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (894, 515, 136) target (887, 521, 140), hand_r (896, 469, 146) target (895, 475, 145)
[   31.162] [t39524] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.2, Pain Stumble Delayed 0.2, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   31.188] [t39524] Vignette values: consciousness 98.2, wake up rate 1.00, temperature 5.15
[   31.188] [t39524] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.02, ArmLSta 0.97, ArmRSta 0.69, Vignette_Hot 0.46
[   31.202] [t39524] Body grab: left 5.55 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 0, sheathing 0, unsheathing 0
[   31.202] [t39524] Body grab: left 5.55 s: joint force 723 / torque 9289, release rate 0.00, stretch -0.8 cm; victim strangle 0.00, choke 0.000, consciousness 60, throat force 0, being grabbed 1, moving 0 cm/s
[   31.202] [t39524] Body grab: right 5.55 s: his grip T~117 (arm tonus 1.00, body tonus 100.00, consciousness 98, pain 0.0, muscle 0.38, arm health 100); gates: invulnerable 0, dress-up 0, block drop 1, two-handed 0, soft not attached 1, sheathing 0, unsheathing 0
[   31.202] [t39524] Body grab: right 5.55 s: joint force 592 / torque 4845, release rate 0.00, stretch -4.5 cm; victim strangle 0.00, choke 0.000, consciousness 60, throat force 0, being grabbed 1, moving 0 cm/s
```

### controls__click_sprint - FAIL (fresh run: passed 9 failed 1, result FAIL, 15 s, spawn 722 1001, min fps 72)

Failed expects:
```
[   24.999] [t44536] EXPECT FAIL: move_sprint >= 0.8 (is 0.505512) - sprint ratio
```
40 log lines before the first failure:
```
[   24.542] [t44536] Speed: MaxWalkSpeed 285 cm/s = the game's 260 x direction 1.00 (game's 0.89 taken out) x carried 1.1 kg 0.97 x bad leg 1.00; stick 1.00, Walk Speed Rate Run 1.00 (run 0.00), Stamina 100, Equipment Weight To Strength 0.98, Aim Swing Speed 0, Leg Tonus R 1.00 L 1.00
[   24.585] [t44536] Pose: capsule velocity (-272, -84, 0) mode 1, torso twist 0 deg asked; on screen: head -101, chest -90, hips -96 (chest +6 from hips)
[   24.585] [t44536] Pose: wrists: left twist 48 deg, bend 56 deg; right twist -65 deg, bend 34 deg (twist before the forearm's share)
[   24.585] [t44536] Pose: actor (534, 943, 86) heading -163, pelvis gap 3 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (492, 956, 145) target (492, 956, 145), hand_r (526, 920, 147) target (526, 920, 147)
[   24.597] [t44536] Knock sample: capsule 284 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 200 cm
[   24.600] [t44536] Body: spine pitch 2, chest yaw -90 (heading -163), hips 95 cm over the floor (0 down), knees 47 / 10 deg, heels 0 / 4, hips held up 0.0 / pulled down 0.4 cm, crouch back 1.5 cm, soles 7.3 / 7.3 cm under the ankles (ankles up 0.4 / 0.3), walking on B&S clips (B&S weight 0.00), left stepping right stepping, 0 steps; drawn vs sent worst 0.00 cm (head) mean 0.00
[   24.625] [t44536] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 28.6, Climbing In Air 0.0
[   24.642] [t44536] Pose: left hand re-aimed from this frame's shoulder: it had moved 0.01 cm since the solve; hand now 0.00 cm off its target
[   24.651] [t44536] Script: 17 s: hsvr.stick_click 1 (07:48:52.103 UTC)
[   24.651] [t44536] Script: hsvr.stick_click 1
[   24.652] [t44536] Knock sample: capsule 288 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 216 cm
[   24.652] [t44536] Sprint: left stick click while walking: sprint on
[   24.665] [t44536] Vignette values: consciousness 99.7, wake up rate 1.00, temperature 1.09
[   24.665] [t44536] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette_Hot 0.01
[   24.666] [t44536] Sprint: arm swing 0.00 / 0.00 m/s, button 1 -> run 0.05, Walk Speed Rate Run 1.05 (walk 1.00, run 2.00)
[   24.708] [t44536] Knock sample: capsule 308 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 233 cm
[   24.764] [t44536] Knock sample: capsule 319 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 250 cm
[   24.765] [t44536] Holster jitter (5 s) seen per slot (rad/s): Sheath_Slot_L_2 mean 2.002 worst 92.18; his drawn chest (spine_05) against his pelvis mean 0.199 worst 3.58; the back item against his chest mean 0.000 worst 0.00; his physics bodies off their drawn bones, change a frame: pelvis mean 0.000 worst 0.00 cm, spine_05 mean 0.000 worst 0.00 cm
[   24.765] [t44536] Holster jitter (5 s): drawn pelvis moves worst 3.20 m/s mean 0.500, turns worst 92.18 rad/s mean 0.396; slotted items seen turning on him worst 92.18 rad/s mean 2.002; their physics spin worst 91.27 rad/s, mean 1.66; against what they hang from worst 91.27, mean 1.66; worst 13.83 m/s off the pelvis as drawn; the pelvis's physics body worst 2.39 m/s off the drawn pelvis. Now: S
[   24.767] [t44536] View: anchor moved 4.6 cm this frame (capsule 4.6 cm)
[   24.790] [t44536] Script: 17 s: hsvr.stick_click 0 (07:48:52.242 UTC)
[   24.790] [t44536] Script: hsvr.stick_click 0
[   24.819] [t44536] Knock sample: capsule 352 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 269 cm
[   24.836] [t44536] Pose: capsule velocity (-341, -106, 0) mode 1, torso twist 0 deg asked; on screen: head -96, chest -90, hips -92 (chest +2 from hips)
[   24.836] [t44536] Pose: wrists: left twist 51 deg, bend 62 deg; right twist -58 deg, bend 26 deg (twist before the forearm's share)
[   24.836] [t44536] Pose: actor (460, 920, 86) heading -163, pelvis gap 3 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (415, 932, 149) target (415, 932, 149), hand_r (449, 896, 142) target (449, 896, 141)
[   24.860] [t44536] Script: 17 s: hsvr.expect move_sprint_button = 1 click while walking: sprint on (07:48:52.312 UTC)
[   24.860] [t44536] EXPECT PASS: move_sprint_button = 1 (is 1) - click while walking: sprint on
[   24.860] [t44536] Script: 17 s: hsvr.expect kicks = 0 not a kick (07:48:52.312 UTC)
[   24.860] [t44536] EXPECT PASS: kicks = 0 (is 0) - not a kick
[   24.860] [t44536] Script: 17 s: hsvr.wait walk_speed >= 370 2.5 0 running from the click, cm/s (07:48:52.312 UTC)
[   24.861] [t44536] AiSee: 24.86 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   24.862] [t44536] AiSee: 24.86 foe Willie_BP_C_2147482009: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.09031 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 1 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging 
[   24.864] [t44536] Body: spine pitch 2, chest yaw -90 (heading -163), hips 94 cm over the floor (0 down), knees 54 / 10 deg, heels 0 / 10, hips held up 0.0 / pulled down 2.0 cm, crouch back 1.5 cm, soles 7.5 / 8.7 cm under the ankles (ankles up 0.5 / 1.8), walking on B&S clips (B&S weight 0.00), left stepping right stepping, 0 steps; drawn vs sent worst 0.00 cm (foot_r) mean 0.00
[   24.875] [t44536] Knock sample: capsule 374 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 290 cm
[   24.887] [t44536] WAIT OK: walk_speed >= 370 (is 374.117) after 0.03 s - running from the click, cm/s
[   24.889] [t44536] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 38.0, Climbing In Air 0.0
[   24.930] [t44536] Knock sample: capsule 412 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 311 cm
[   24.986] [t44536] Knock sample: capsule 413 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 334 cm
[   24.999] [t44536] Script: 17 s: hsvr.expect move_sprint >= 0.8 sprint ratio (07:48:52.450 UTC)
```

### controls__click_sprint_centre - FAIL (fresh run: passed 6 failed 1, result FAIL, 14 s, spawn 722 1001, min fps 72)

Failed expects:
```
[   24.843] [t40768] EXPECT FAIL: move_sprint >= 0.8 (is 0.67625) - ratio kept through centre
```
40 log lines before the first failure:
```
[   24.441] [t40768] Script: 17 s: hsvr.stick_click 0 (07:54:32.443 UTC)
[   24.441] [t40768] Script: hsvr.stick_click 0
[   24.445] [t40768] Pose: anchor (552, 939, 169) base yaw -90 (camera yaw -163), camera (730, 975, 214), head bone found, first person
[   24.458] [t40768] View: anchor moved 4.9 cm this frame (capsule 4.9 cm)
[   24.482] [t40768] Script: 17 s: hsvr.expect move_sprint_button = 1 click while walking: sprint on (07:54:32.484 UTC)
[   24.482] [t40768] EXPECT PASS: move_sprint_button = 1 (is 1) - click while walking: sprint on
[   24.482] [t40768] Script: 17 s: hsvr.wait walk_speed >= 370 2.5 0 running from the click, cm/s (07:54:32.484 UTC)
[   24.483] [t40768] Knock sample: capsule 365 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 192 cm
[   24.497] [t40768] Walk: stick 1.00 toward -163 deg, speed 368 cm/s
[   24.497] [t40768] Speed: MaxWalkSpeed 389 cm/s = the game's 349 x direction 1.00 (game's 0.87 taken out) x carried 1.1 kg 0.97 x bad leg 1.00; stick 1.00, Walk Speed Rate Run 1.36 (run 0.36), Stamina 100, Equipment Weight To Strength 0.98, Aim Swing Speed 0, Leg Tonus R 1.00 L 1.00
[   24.523] [t40768] WAIT OK: walk_speed >= 370 (is 373.916) after 0.05 s - running from the click, cm/s
[   24.525] [t40768] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 38.0, Climbing In Air 0.0
[   24.527] [t40768] Pose: capsule velocity (-363, -112, 0) mode 1, torso twist 0 deg asked; on screen: head -102, chest -90, hips -98 (chest +8 from hips)
[   24.527] [t40768] Pose: wrists: left twist 47 deg, bend 54 deg; right twist -67 deg, bend 35 deg (twist before the forearm's share)
[   24.527] [t40768] Pose: actor (523, 940, 86) heading -163, pelvis gap 3 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (482, 953, 144) target (481, 953, 144), hand_r (516, 917, 148) target (516, 917, 148)
[   24.539] [t40768] Knock sample: capsule 375 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 213 cm
[   24.555] [t40768] Body: spine pitch 2, chest yaw -90 (heading -163), hips 95 cm over the floor (0 down), knees 65 / 10 deg, heels 0 / 6, hips held up 0.0 / pulled down 0.4 cm, crouch back 1.5 cm, soles 7.3 / 7.8 cm under the ankles (ankles up 0.4 / 0.9), walking on B&S clips (B&S weight 0.00), left stepping right stepping, 0 steps; drawn vs sent worst 0.00 cm (foot_r) mean 0.00
[   24.555] [t40768] Pose: left hand re-aimed from this frame's shoulder: it had moved 0.01 cm since the solve; hand now 0.00 cm off its target
[   24.579] [t40768] Vignette values: consciousness 99.7, wake up rate 1.00, temperature 1.09
[   24.579] [t40768] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette_Hot 0.01
[   24.594] [t40768] Knock sample: capsule 407 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 235 cm
[   24.635] [t40768] Script: 17 s: hsvr.stick 0 0 (07:54:32.637 UTC)
[   24.635] [t40768] Script: hsvr.stick 0.00 0.00
[   24.649] [t40768] Knock sample: capsule 419 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 258 cm
[   24.690] [t40768] Script: 17 s: hsvr.stick 0 1 (07:54:32.693 UTC)
[   24.690] [t40768] Script: hsvr.stick 0.00 1.00
[   24.692] [t40768] Holster jitter (5 s) seen per slot (rad/s): Sheath_Slot_L_2 mean 2.004 worst 91.43; his drawn chest (spine_05) against his pelvis mean 0.203 worst 3.46; the back item against his chest mean 0.000 worst 0.00; his physics bodies off their drawn bones, change a frame: pelvis mean 0.000 worst 0.00 cm, spine_05 mean 0.000 worst 0.00 cm
[   24.692] [t40768] Holster jitter (5 s): drawn pelvis moves worst 4.52 m/s mean 0.548, turns worst 91.43 rad/s mean 0.399; slotted items seen turning on him worst 91.43 rad/s mean 2.004; their physics spin worst 91.84 rad/s, mean 1.67; against what they hang from worst 91.84, mean 1.67; worst 13.77 m/s off the pelvis as drawn; the pelvis's physics body worst 2.36 m/s off the drawn pelvis. Now: S
[   24.705] [t40768] Knock sample: capsule 405 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 281 cm
[   24.709] [t40768] View: anchor moved 5.6 cm this frame (capsule 5.6 cm)
[   24.761] [t40768] Knock sample: capsule 421 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 304 cm
[   24.775] [t40768] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 43.0, Climbing In Air 0.0
[   24.778] [t40768] Pose: capsule velocity (-410, -126, 0) mode 1, torso twist 0 deg asked; on screen: head -97, chest -90, hips -99 (chest +9 from hips)
[   24.778] [t40768] Pose: wrists: left twist 51 deg, bend 61 deg; right twist -60 deg, bend 28 deg (twist before the forearm's share)
[   24.778] [t40768] Pose: actor (426, 910, 86) heading -163, pelvis gap 3 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (382, 922, 148) target (381, 922, 149), hand_r (416, 886, 143) target (416, 886, 143)
[   24.805] [t40768] Body: spine pitch 2, chest yaw -90 (heading -163), hips 92 cm over the floor (0 down), knees 42 / 10 deg, heels 0 / 11, hips held up 0.0 / pulled down 3.6 cm, crouch back 1.5 cm, soles 7.4 / 8.9 cm under the ankles (ankles up 0.5 / 2.0), walking on B&S clips (B&S weight 0.00), left stepping right stepping, 0 steps; drawn vs sent worst 0.00 cm (spine_05) mean 0.00
[   24.816] [t40768] Knock sample: capsule 451 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 328 cm
[   24.843] [t40768] Script: 17 s: hsvr.expect move_sprint_button = 1 stick crossed centre 50 ms: sprint still on (07:54:32.845 UTC)
[   24.843] [t40768] EXPECT PASS: move_sprint_button = 1 (is 1) - stick crossed centre 50 ms: sprint still on
[   24.843] [t40768] Script: 17 s: hsvr.expect move_sprint >= 0.8 ratio kept through centre (07:54:32.845 UTC)
```

### pavise-bash__bash_light_r - FAIL (fresh run: passed 15 failed 1, result FAIL, 23 s, spawn 1010 708, min fps 72)

Failed expects:
```
[   34.053] [t41244] EXPECT FAIL: held_r = 0 (is 1) - the right hand stays free (strapped on)
```
40 log lines before the first failure:
```
[   33.860] [t41244] Joint hold: right hand turning joint made on Weapon_Fists_C_2147481672 at (0.0, 0.0, 0.0) on it
[   33.860] [t41244] Hold: right Weapon_Fists_C_2147481672 (flat arm, one hand on its grip): grip 15.0 cm / 0 deg off (0 past the wrist's limit); pull 242 N/m, 24 N s/m (cap 257 N), turn 0.2 N m/rad, 0.02 N m s/rad (cap 0.7 N m: its weight about the grip 0.0 of his 0.7, the heavy-weapon cut x1.00 on the rest; 0% into the wrist's edge); carried 0 N, 0.0 N m | pull along the joint's X/Y/Z 288/207/23
[   33.861] [t41244] Hold: right Weapon_Fists_C_2147481672 trails 15.0 cm: 11.2 out from him, -9.9 to the side, -0.1 up; hand pull 0 N, turn 0.0 N m; tilted 41 deg (hand wants 41, 0 apart); joint stretch 15.0 cm, its anchor 0.0 cm from the point held; hand's sphere moving 0 cm/s (its target 171 cm/s); hanging: none
[   33.863] [t41244] Hold: right drawn hand 12.8 cm / 0 deg from its grip on Weapon_Fists_C_2147481672; item 18.3 cm from your controller
[   33.872] [t41244] Helmet pairs: right hand: 7 made, weapon [BaseMesh, SubModule 2 Mesh, Pommel, Guard, Head, Grip, Sub Module 1 Mesh] x his helmet [CM_Helmet]
[   33.872] [t41244] Blocker: right hold stopped 13.3 cm (trails 15.0); along the weapon: BP_LightDetectionCollider_Box_C_3.Box c1 @0-0 cm r14=0; BP_LightDetectionCollider_Sphere_C_1.Sphere c1 @0-0 cm r14=0; BP_LightDetectionCollider_Sphere_C_7.Sphere c1 @0-0 cm r14=0; AI_BP_C_2147481988.Sphere c1 @0-0 cm r14=0; OWN.Threat Detector c1 @0-0 cm r14=0; Shield_Pavise_Light_C_2147481767.Pavise c3 @0-0 
[   33.873] [t41244] Blocker: right joint drive X 5760.01/576.001/513981 (pos 1 vel 1), Y 4134.39/413.439/513981 (1 1), Z 4641.09/464.109/513981 (1 1) stiffness/damping/max force; limit 40 cm (motions 1 1 1); item 131 cm/s, simulating 1; sphere 0.0 cm from the hold's target
[   33.873] [t41244] Fist trace 0.055 s: right weapon Weapon_Fists_C_2147481672, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 96
[   33.886] [t41244] Fist trace 0.068 s: right weapon Weapon_Fists_C_2147481672, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 96
[   33.900] [t41244] Fist trace 0.082 s: right weapon Weapon_Fists_C_2147481672, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 96
[   33.914] [t41244] Vignette values: consciousness 96.4, wake up rate 1.00, temperature 1.09
[   33.914] [t41244] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.04, Vignette_Hot 0.01
[   33.914] [t41244] Fist trace 0.096 s: right weapon Weapon_Fists_C_2147481672, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 96
[   33.928] [t41244] Fist trace 0.110 s: right weapon Weapon_Fists_C_2147481672, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 96
[   33.941] [t41244] Fist trace 0.123 s: right weapon Weapon_Fists_C_2147481672, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 96
[   33.955] [t41244] Fist trace 0.137 s: right weapon Weapon_Fists_C_2147481672, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 96
[   33.955] [t41244] Script: 26 s: hsvr.expect foe_cons >= 0 (record) his consciousness after three punches (07:55:56.010 UTC)
[   33.956] [t41244] EXPECT PASS: foe_cons >= 0 (is 82.3579) - (record) his consciousness after three punches
[   33.956] [t41244] Script: 26 s: hsvr.expect foe_health >= 0 (record) his health after (07:55:56.010 UTC)
[   33.956] [t41244] EXPECT PASS: foe_health >= 0 (is 100) - (record) his health after
[   33.956] [t41244] Script: 26 s: hsvr.expect stamina >= 0 (record) your stamina after (07:55:56.011 UTC)
[   33.956] [t41244] EXPECT PASS: stamina >= 0 (is 100) - (record) your stamina after
[   33.969] [t41244] Fist trace 0.151 s: right weapon Weapon_Fists_C_2147481672, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 96
[   33.983] [t41244] Fist trace 0.165 s: right weapon Weapon_Fists_C_2147481672, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 96
[   33.997] [t41244] Fist trace 0.179 s: right weapon Weapon_Fists_C_2147481672, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 96
[   33.998] [t41244] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 88.2, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   34.001] [t41244] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -116, chest -172, hips -172 (chest +0 from hips)
[   34.001] [t41244] Pose: wrists: left twist 63 deg, bend 34 deg; right twist -60 deg, bend 43 deg (twist before the forearm's share)
[   34.001] [t41244] Pose: actor (967, 702, 88) heading -172, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (929, 733, 151) target (930, 733, 151), hand_r (952, 670, 146) target (956, 669, 146)
[   34.011] [t41244] Fist trace 0.193 s: right weapon Weapon_Fists_C_2147481672, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 96
[   34.013] [t41244] AiSee: 34.01 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0.02647 lenR 0 lenL 0 combat 0 tip  (946,673,145) 35 cm/s
[   34.013] [t41244] AiSee: 34.01 foe Willie_BP_C_2147482011: tip->chest 154 cm closing -35 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 3 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist
[   34.025] [t41244] Fist trace 0.207 s: right weapon Weapon_Fists_C_2147481672, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 96
[   34.039] [t41244] Fist trace 0.221 s: right weapon Weapon_Fists_C_2147481672, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 96
[   34.053] [t41244] Fist trace 0.235 s: right weapon Weapon_Fists_C_2147481672, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 96
[   34.053] [t41244] Script: 27 s: hsvr.expect foe_dist < 300 (record) distance after three punches (07:55:56.107 UTC)
[   34.053] [t41244] EXPECT PASS: foe_dist < 300 (is 168.841) - (record) distance after three punches
[   34.053] [t41244] Script: 27 s: hsvr.expect mount_off_r < 8 the pavise still in its place on the forearm (07:55:56.108 UTC)
[   34.053] [t41244] EXPECT PASS: mount_off_r < 8 (is 1.38482) - the pavise still in its place on the forearm
[   34.053] [t41244] Script: 27 s: hsvr.expect held_r = 0 the right hand stays free (strapped on) (07:55:56.108 UTC)
```

### pavise-bash__grip_twist_fist - FAIL (fresh run: passed 2 failed 12, result FAIL, 41 s, spawn 460 477, min fps 72)

Failed expects:
```
[   34.356] [t47444] EXPECT FAIL: strap_r = 1 (is 0) - B1: in the hand by the strap
[   51.245] [t47444] EXPECT FAIL: mount_handle_l = 1 (is 0) - grip: fist on a handle, strapped on
[   51.245] [t47444] EXPECT FAIL: fingers_tracked_l = 0 (is 1) - grip: fingers show the grip round the handle, not your curls (Matthew 12-07: "bend unnaturally")
[   54.954] [t47444] EXPECT FAIL: mount_handle_l = 1 (is 0) - fist: grip + trigger closes on the handle, strapped on (12-07: 159 "waits ... inside loose Shield_Pavise_Light")
[   54.954] [t47444] EXPECT FAIL: fingers_tracked_l = 0 (is 1) - fist: fingers round the handle
```
WAIT TIMEOUT:
```
[   34.245] [t47444] WAIT TIMEOUT: strap_r = 1 (is 0) after 2.00 s - in the hand by the strap
```
Expects/waits the installed dll cannot read (test-only measure: rig artefact):
```
[   34.356] [t47444] EXPECT FAIL: could not read "hsvr.expect mount_r = 0 B1: not on the forearm"
[   44.745] [t47444] EXPECT FAIL: could not read "hsvr.expect mount_l = 1 B3: on the other forearm"
[   44.745] [t47444] EXPECT FAIL: could not read "hsvr.expect item_r = 0 B3: let go"
[   44.745] [t47444] EXPECT FAIL: could not read "hsvr.expect item_l = 0 B3: Weapon of that side stays None"
[   52.954] [t47444] EXPECT FAIL: could not read "hsvr.expect mount_l = 1 open: still strapped"
[   54.954] [t47444] EXPECT FAIL: could not read "hsvr.expect mount_l = 1 fist: still strapped"
```
40 log lines before the first failure:
```
[   33.010] [t47444] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.231] [t47444] Vignette values: consciousness 97.3, wake up rate 1.00, temperature 1.30
[   33.231] [t47444] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.03, Vignette_Hot 0.03
[   33.234] [t47444] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 122, chest 58, hips 58 (chest -0 from hips)
[   33.234] [t47444] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   33.234] [t47444] Pose: actor (460, 477, 86) heading 58, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (506, 485, 136) target (506, 485, 136), hand_r (446, 522, 136) target (446, 522, 136)
[   33.274] [t47444] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.314] [t47444] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   33.315] [t47444] Turn: view straight ahead 50, body 58 (+8 from it), crouch 0 cm
[   33.316] [t47444] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   33.361] [t47444] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/0/0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/-0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> 0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 27/
[   33.361] [t47444] Fingers right (splay 0.12): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -24/23/10 -> -36/0/0 deg, spread 42->39, tip 13.3 cm from hand, palmward 4.6->1.5; index 0.05: 22/15/13 -> -0/4/-0 deg, spread 7->1, tip 19.0 cm from hand, palmward 4.5->-0.2; middle 1.00: 29/21/10 -> 78/100/65 deg, spread 4->0, tip 9.7 cm from hand, palmward 5.5->1.4; ring 1.00:
[   33.399] [t47444] AiSee: 33.40 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   33.399] [t47444] AiSee: 33.40 foe Willie_BP_C_2147481990: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 3 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging - stam
[   33.426] [t47444] Body: actor (460, 477, 86) pelvis (460, 477, 96) head (460, 478, 160) hand_l (506, 485, 136) hand_r (446, 522, 136) | head above actor 74 cm, physics pelvis 0
[   33.439] [t47444] Perf inside (ms a frame, calls a frame): tick:watch_input 0.05 (1.0), tick:grab_button 0.02 (1.0), tick:watch_vars_tick 0.05 (1.0), tick:test_room_tick 0.03 (1.0), pose:leg_guard 0.05 (1.0), pose:arms_and_log 0.08 (1.0), anim:pose_body 0.16 (1.0), after:weapon_spring_after_tick 0.06 (1.0)
[   33.439] [t47444] Perf find all (ms a frame, calls a frame): 0.096 ms, 0.53 calls in all: Willie_BP_C 0.028 (0.16), StaticMeshComponent 0.019 (0.04), UI_Dialog_Widget_Fencer_FreeMode_C 0.008 (0.05), AI_BP_C 0.007 (0.05), Blood_BP_P4_C 0.007 (0.05), RunningBlood_BP_C 0.006 (0.05), UI_WIN_C 0.005 (0.03), UI_DeathDoor_C 0.004 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), BP_HalfSwor
[   33.439] [t47444] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.66 ms a frame, tick 0.21 (1 calls), before tick 0.10 (497 calls), after tick 0.16 (497 calls), pose 0.16 (497 calls), fingers 0.01 (497 calls), feet 0.01 (497 calls), finger copy 0.02 (497 calls), body hit 0.00 (12 calls); config reads 100 a frame; log 1 lines a frame, 0.004 ms
[   33.439] [t47444] Perf game thread: 6.08 ms CPU a frame (44% busy)
[   33.498] [t47444] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 119, chest 58, hips 58 (chest -0 from hips)
[   33.498] [t47444] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   33.498] [t47444] Pose: actor (460, 477, 86) heading 58, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (506, 485, 136) target (506, 485, 136), hand_r (446, 522, 136) target (446, 522, 136)
[   33.510] [t47444] LookDot: Willie_BP_C_2147481990: his AI's own -0.29 -> from your head -0.29 (144 cm)
[   33.513] [t47444] Pose: anchor (466, 485, 169) base yaw 50 (camera yaw 58), camera (371, 363, 214), head bone found, first person
[   33.524] [t47444] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.762] [t47444] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 117, chest 58, hips 58 (chest +0 from hips)
[   33.762] [t47444] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   33.762] [t47444] Pose: actor (460, 477, 86) heading 58, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (506, 485, 136) target (506, 485, 136), hand_r (445, 522, 136) target (445, 522, 136)
[   33.789] [t47444] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.899] [t47444] AiSee: 33.90 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   33.899] [t47444] AiSee: 33.90 foe Willie_BP_C_2147481990: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging - stam
[   34.012] [t47444] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 114, chest 58, hips 58 (chest -0 from hips)
[   34.012] [t47444] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   34.012] [t47444] Pose: actor (460, 477, 86) heading 58, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (506, 484, 136) target (506, 484, 136), hand_r (445, 522, 136) target (445, 522, 136)
[   34.023] [t47444] Fingers shown: right curls -0.50/0.05/1.00/1.00/1.00; _03 from the hand bone: thumb 10.4, index 15.9, middle 10.8, ring 10.4, pinky 9.3 cm (four-finger mean 11.6)
[   34.052] [t47444] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   34.162] [t47444] Strength: training: Muscle Rate 0.3845, Muscle Growth Due 0.00042, Mass Scale 1.0961 | Stamina Burn 0.173 (Swing R 0.131, Swing L 0.131, Lower Body 0.000), Stamina 100.0, Movement Dislocation 3.9, Muscles Growth Rate 1.000, SMH Energy 1.000 -> gain a minute 0.000375 from effort + 0.000851 from movement
[   34.162] [t47444] Strength: rest: Rest Rate 0.0890, Rest 0, Asleep 0, Get Up Rate 0.000, Aim Swing Speed 0.0, Dodge Rate 0.000, Pain 0.00, Temperature 1.294, In Light Meter (Pre Armor) 0.875, Nutrients Due 1.000, Body Liquid 0.998, Dehydration 0.00000, Consciousness 97.0, DressUp 0
[   34.231] [t47444] Vignette values: consciousness 97.0, wake up rate 1.00, temperature 1.29
[   34.231] [t47444] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.03, Vignette_Hot 0.03
```

### pavise-bash__two_hand_strapped - FAIL (fresh run: passed 10 failed 11, result FAIL, 52 s, spawn 433 708, min fps 71.6)

Failed expects:
```
[   34.372] [t38956] EXPECT FAIL: strap_r = 1 (is 0) - B1: in the hand by the strap
[   55.467] [t38956] EXPECT FAIL: mount_beside_two_l = 1 (is 0) - two hands: the sword and the strapped pavise do not collide
```
WAIT TIMEOUT:
```
[   34.274] [t38956] WAIT TIMEOUT: strap_r = 1 (is 0) after 2.00 s - in the hand by the strap
```
Expects/waits the installed dll cannot read (test-only measure: rig artefact):
```
[   34.372] [t38956] EXPECT FAIL: could not read "hsvr.expect mount_r = 0 B1: not on the forearm"
[   44.775] [t38956] EXPECT FAIL: could not read "hsvr.expect mount_l = 1 B3: on the other forearm"
[   44.775] [t38956] EXPECT FAIL: could not read "hsvr.expect item_r = 0 B3: let go"
[   44.775] [t38956] EXPECT FAIL: could not read "hsvr.expect item_l = 0 B3: Weapon of that side stays None"
[   51.078] [t38956] EXPECT FAIL: could not read "hsvr.expect mount_l = 1 still strapped on the left forearm"
[   55.467] [t38956] EXPECT FAIL: could not read "hsvr.expect mount_l = 1 two hands: pavise still strapped"
[   61.967] [t38956] EXPECT FAIL: could not read "hsvr.expect mount_l = 1 slow swing: pavise still strapped"
[   65.967] [t38956] EXPECT FAIL: could not read "hsvr.expect mount_l = 1 fast swing: pavise still strapped"
```
40 log lines before the first failure:
```
[   33.024] [t38956] Fingers shown: right curls -0.50/0.05/1.00/1.00/1.00; _03 from the hand bone: thumb 10.4, index 15.9, middle 10.8, ring 10.4, pinky 9.3 cm (four-finger mean 11.6)
[   33.234] [t38956] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.236] [t38956] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 72, chest 8, hips 8 (chest -0 from hips)
[   33.236] [t38956] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   33.236] [t38956] Pose: actor (433, 708, 86) heading 8, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (469, 677, 136) target (469, 677, 136), hand_r (459, 748, 136) target (459, 748, 136)
[   33.330] [t38956] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   33.345] [t38956] Turn: view straight ahead 0, body 8 (+8 from it), crouch 0 cm
[   33.345] [t38956] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   33.376] [t38956] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/-0/-0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> 0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 27
[   33.376] [t38956] Fingers right (splay 0.12): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -24/23/10 -> -36/-0/-0 deg, spread 42->39, tip 13.3 cm from hand, palmward 4.6->1.5; index 0.05: 22/15/13 -> 0/4/-0 deg, spread 7->1, tip 19.0 cm from hand, palmward 4.5->-0.2; middle 1.00: 29/21/10 -> 78/100/65 deg, spread 4->0, tip 9.7 cm from hand, palmward 5.5->1.4; ring 1.00
[   33.415] [t38956] AiSee: 33.42 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   33.415] [t38956] AiSee: 33.42 foe Willie_BP_C_2147481958: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 3 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging - stam
[   33.469] [t38956] Perf inside (ms a frame, calls a frame): tick:watch_input 0.05 (1.0), tick:grab_button 0.03 (1.0), tick:watch_vars_tick 0.05 (1.0), tick:test_room_tick 0.03 (1.0), pose:leg_guard 0.06 (1.0), pose:arms_and_log 0.08 (1.0), anim:pose_body 0.16 (1.0), after:weapon_spring_after_tick 0.06 (1.0)
[   33.469] [t38956] Perf find all (ms a frame, calls a frame): 0.096 ms, 0.53 calls in all: Willie_BP_C 0.026 (0.15), StaticMeshComponent 0.020 (0.04), UI_Dialog_Widget_Fencer_FreeMode_C 0.008 (0.05), AI_BP_C 0.007 (0.05), Blood_BP_P4_C 0.007 (0.05), RunningBlood_BP_C 0.006 (0.05), UI_WIN_C 0.005 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_HalfSwor
[   33.469] [t38956] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.67 ms a frame, tick 0.22 (1 calls), before tick 0.10 (498 calls), after tick 0.16 (498 calls), pose 0.16 (498 calls), fingers 0.01 (498 calls), feet 0.01 (498 calls), finger copy 0.02 (498 calls), body hit 0.00 (12 calls); config reads 100 a frame; log 0 lines a frame, 0.005 ms
[   33.469] [t38956] Perf game thread: 5.86 ms CPU a frame (42% busy)
[   33.485] [t38956] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.487] [t38956] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 70, chest 8, hips 8 (chest +0 from hips)
[   33.487] [t38956] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   33.487] [t38956] Pose: actor (433, 708, 86) heading 8, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (469, 677, 136) target (469, 677, 136), hand_r (459, 748, 136) target (459, 748, 136)
[   33.497] [t38956] Body: actor (433, 708, 86) pelvis (433, 708, 96) head (434, 708, 160) hand_l (469, 677, 136) hand_r (459, 748, 136) | head above actor 74 cm, physics pelvis 0
[   33.499] [t38956] LookDot: Willie_BP_C_2147481958: his AI's own -0.34 -> from your head -0.34 (225 cm)
[   33.502] [t38956] Pose: anchor (443, 708, 169) base yaw 0 (camera yaw 8), camera (292, 711, 214), head bone found, first person
[   33.748] [t38956] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.750] [t38956] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 67, chest 8, hips 8 (chest -0 from hips)
[   33.750] [t38956] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   33.750] [t38956] Pose: actor (433, 708, 86) heading 8, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (468, 677, 136) target (468, 677, 136), hand_r (458, 748, 136) target (458, 748, 136)
[   33.872] [t38956] Vignette values: consciousness 96.4, wake up rate 1.00, temperature 1.10
[   33.872] [t38956] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.04, Vignette_Hot 0.01
[   33.915] [t38956] AiSee: 33.92 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   33.915] [t38956] AiSee: 33.92 foe Willie_BP_C_2147481958: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging - stam
[   33.997] [t38956] Watch: 33.997 pawn.Force Refresh Pa Strength 0 -> 1
[   34.012] [t38956] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   34.014] [t38956] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 64, chest 8, hips 8 (chest -0 from hips)
[   34.014] [t38956] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   34.014] [t38956] Pose: actor (433, 708, 86) heading 8, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (468, 677, 136) target (468, 677, 136), hand_r (458, 748, 136) target (458, 748, 136)
[   34.024] [t38956] Fingers shown: right curls -0.50/0.05/1.00/1.00/1.00; _03 from the hand bone: thumb 10.4, index 15.9, middle 10.8, ring 10.4, pinky 9.3 cm (four-finger mean 11.6)
[   34.024] [t38956] Watch: 34.024 pawn.Force Refresh Pa Strength 1 -> 0
[   34.177] [t38956] Strength: training: Muscle Rate 0.3845, Muscle Growth Due 0.00042, Mass Scale 1.0961 | Stamina Burn 0.173 (Swing R 0.131, Swing L 0.131, Lower Body 0.000), Stamina 100.0, Movement Dislocation 3.9, Muscles Growth Rate 1.000, SMH Energy 1.000 -> gain a minute 0.000375 from effort + 0.000851 from movement
[   34.177] [t38956] Strength: rest: Rest Rate 0.1110, Rest 0, Asleep 0, Get Up Rate 0.000, Aim Swing Speed 0.0, Dodge Rate 0.000, Pain 0.00, Temperature 1.096, In Light Meter (Pre Armor) 0.625, Nutrients Due 1.000, Body Liquid 0.998, Dehydration 0.00000, Consciousness 96.3, DressUp 0
```

### pavise-bash__sm_grip_heavy_l - FAIL (fresh run: passed 5 failed 16, result FAIL, 50 s, spawn 460 477, min fps 72)

Failed expects:
```
[   34.387] [t27536] EXPECT FAIL: strap_l = 1 (is 0) - B1: in the hand by the strap
[   42.790] [t27536] EXPECT FAIL: strap_r = 1 (is 0) - B2: passed, by the strap
[   44.290] [t27536] EXPECT FAIL: strap_r = 1 (is 0) - B2: the first hand opening takes nothing away
[   60.290] [t27536] EXPECT FAIL: mount_handle_l = 1 (is 0) - grip: fist on its handle
[   62.498] [t27536] EXPECT FAIL: mount_handle_l = 1 (is 0) - held: fist still on the handle
```
WAIT TIMEOUT:
```
[   34.275] [t27536] WAIT TIMEOUT: strap_l = 1 (is 0) after 2.00 s - in the hand by the strap
[   42.678] [t27536] WAIT TIMEOUT: strap_r = 1 (is 0) after 2.00 s - in the hand by the strap
```
Expects/waits the installed dll cannot read (test-only measure: rig artefact):
```
[   34.387] [t27536] EXPECT FAIL: could not read "hsvr.expect mount_l = 0 B1: not on the forearm"
[   42.790] [t27536] EXPECT FAIL: could not read "hsvr.expect item_l = 0 B2: the first hand has it no more"
[   54.678] [t27536] EXPECT FAIL: could not read "hsvr.expect mount_l = 1 B3: on the other forearm"
[   54.678] [t27536] EXPECT FAIL: could not read "hsvr.expect item_r = 0 B3: let go"
[   54.678] [t27536] EXPECT FAIL: could not read "hsvr.expect item_l = 0 B3: Weapon of that side stays None"
[   60.290] [t27536] EXPECT FAIL: could not read "hsvr.expect mount_l = 1 grip: still strapped on the forearm"
[   62.498] [t27536] EXPECT FAIL: could not read "hsvr.expect mount_l = 1 held: still strapped after 3 s"
[   63.290] [t27536] EXPECT FAIL: could not read "hsvr.expect mount_l = 1 open: still strapped"
[   64.679] [t27536] EXPECT FAIL: could not read "hsvr.expect mount_l = 1 open: still mounted, not dropped"
```
40 log lines before the first failure:
```
[   33.318] [t27536] Turn: view straight ahead 50, body 58 (+8 from it), crouch 0 cm
[   33.333] [t27536] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.333] [t27536] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   33.335] [t27536] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 121, chest 58, hips 58 (chest +0 from hips)
[   33.335] [t27536] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   33.335] [t27536] Pose: actor (460, 477, 86) heading 58, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (506, 485, 136) target (506, 485, 136), hand_r (446, 522, 136) target (446, 522, 136)
[   33.336] [t27536] Fingers left (splay 0.12): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -24/23/10 -> -36/0/0 deg, spread 42->39, tip 13.3 cm from hand, palmward 4.6->1.5; index 0.05: 22/15/13 -> 0/4/0 deg, spread 7->1, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 1.00: 29/21/10 -> 78/100/65 deg, spread 4->0, tip 9.7 cm from hand, palmward 5.5->1.4; ring 1.00: 27
[   33.336] [t27536] Fingers right (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/-0/0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/-0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> 0/15/6 deg, spread 4->1, tip 19.5 cm from hand, palmward 5.5->0.6; ring 0.15: 2
[   33.359] [t27536] Fingers shown: left curls -0.50/0.05/1.00/1.00/1.00; _03 from the hand bone: thumb 10.4, index 15.9, middle 10.9, ring 10.4, pinky 9.3 cm (four-finger mean 11.6)
[   33.461] [t27536] Pose: anchor (466, 485, 169) base yaw 50 (camera yaw 58), camera (371, 363, 214), head bone found, first person
[   33.470] [t27536] Perf inside (ms a frame, calls a frame): tick:watch_input 0.05 (1.0), tick:grab_button 0.03 (1.0), tick:watch_vars_tick 0.05 (1.0), tick:test_room_tick 0.04 (1.0), pose:leg_guard 0.06 (1.0), pose:arms_and_log 0.06 (1.0), anim:pose_body 0.14 (1.0), after:weapon_spring_after_tick 0.06 (1.0), after:elbow_tick 0.04 (1.0)
[   33.470] [t27536] Perf find all (ms a frame, calls a frame): 0.104 ms, 0.56 calls in all: Willie_BP_C 0.026 (0.16), StaticMeshComponent 0.019 (0.04), UI_Dialog_Widget_Fencer_FreeMode_C 0.013 (0.06), Blood_BP_P4_C 0.009 (0.06), AI_BP_C 0.009 (0.06), RunningBlood_BP_C 0.007 (0.06), UI_WIN_C 0.005 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_HalfSwor
[   33.470] [t27536] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.68 ms a frame, tick 0.22 (1 calls), before tick 0.10 (512 calls), after tick 0.18 (512 calls), pose 0.14 (512 calls), fingers 0.01 (512 calls), feet 0.01 (512 calls), finger copy 0.02 (512 calls), body hit 0.00 (12 calls), weapon hit 0.00 (3 calls), weapon hit post 0.00 (3 calls); config reads 103 a frame; log 1 lin
[   33.470] [t27536] Perf game thread: 4.34 ms CPU a frame (31% busy)
[   33.486] [t27536] AiSee: 33.49 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   33.486] [t27536] AiSee: 33.49 foe Willie_BP_C_2147482019: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.08537 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 3 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging 
[   33.525] [t27536] Body: actor (460, 477, 86) pelvis (460, 477, 96) head (460, 478, 160) hand_l (506, 485, 136) hand_r (446, 522, 136) | head above actor 74 cm, physics pelvis 0
[   33.527] [t27536] LookDot: Willie_BP_C_2147482019: his AI's own 0.09 -> from your head 0.08 (74 cm)
[   33.597] [t27536] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.599] [t27536] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 118, chest 58, hips 58 (chest +0 from hips)
[   33.599] [t27536] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   33.599] [t27536] Pose: actor (460, 477, 86) heading 58, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (506, 485, 136) target (506, 485, 136), hand_r (446, 522, 136) target (446, 522, 136)
[   33.721] [t27536] Elbow: right arm near Willie_BP_C_2147482019: upper arm 25.7 cm from his lowerarm_r, speed 2 cm/s (needs 370), in contact since last hit 0
[   33.860] [t27536] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.863] [t27536] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 115, chest 58, hips 58 (chest -0 from hips)
[   33.863] [t27536] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   33.863] [t27536] Pose: actor (460, 477, 86) heading 58, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (506, 485, 136) target (506, 485, 136), hand_r (445, 522, 136) target (445, 522, 136)
[   33.900] [t27536] Watch: 33.900 pawn.Force Refresh Pa Strength 0 -> 1
[   33.928] [t27536] Watch: 33.928 pawn.Force Refresh Pa Strength 1 -> 0
[   33.999] [t27536] AiSee: 34.00 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   33.999] [t27536] AiSee: 34.00 foe Willie_BP_C_2147482019: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.08537 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging 
[   34.025] [t27536] Fingers shown: right curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 15.9, middle 16.5, ring 15.8, pinky 14.3 cm (four-finger mean 15.6)
[   34.124] [t27536] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   34.126] [t27536] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 112, chest 58, hips 58 (chest -0 from hips)
[   34.126] [t27536] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   34.126] [t27536] Pose: actor (460, 477, 86) heading 58, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (506, 484, 136) target (506, 484, 136), hand_r (445, 522, 136) target (445, 522, 136)
[   34.207] [t27536] Strength: training: Muscle Rate 0.3845, Muscle Growth Due 0.00039, Mass Scale 1.0961 | Stamina Burn 0.173 (Swing R 0.131, Swing L 0.131, Lower Body 0.000), Stamina 100.0, Movement Dislocation 3.9, Muscles Growth Rate 1.000, SMH Energy 1.000 -> gain a minute 0.000375 from effort + 0.000851 from movement
[   34.207] [t27536] Strength: rest: Rest Rate 0.0894, Rest 0, Asleep 0, Get Up Rate 0.000, Aim Swing Speed 0.0, Dodge Rate 0.000, Pain 0.00, Temperature 1.294, In Light Meter (Pre Armor) 0.875, Nutrients Due 1.000, Body Liquid 0.998, Dehydration 0.00000, Consciousness 97.0, DressUp 0
[   34.262] [t27536] Vignette values: consciousness 97.0, wake up rate 1.00, temperature 1.29
[   34.262] [t27536] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.03, Vignette_Hot 0.03
```

### pavise-bash__sm_unmount_light_l - FAIL (fresh run: passed 1 failed 13, result FAIL, 43 s, spawn 945 490, min fps 68.8)

Failed expects:
```
[   34.777] [t34144] EXPECT FAIL: strap_r = 1 (is 0) - B1: in the hand by the strap
[   50.673] [t34144] EXPECT FAIL: mount_handle_l = 1 (is 0) - grip: fist on its handle
[   56.589] [t34144] EXPECT FAIL: strap_r = 1 (is 0) - unmount: the other hand took it by its back strap
[   58.395] [t34144] EXPECT FAIL: strap_r = 1 (is 0) - unmount: the left opening does nothing to it
```
WAIT TIMEOUT:
```
[   34.680] [t34144] WAIT TIMEOUT: strap_r = 1 (is 0) after 2.00 s - in the hand by the strap
[   56.492] [t34144] WAIT TIMEOUT: strap_r = 1 (is 0) after 2.00 s - in the right hand by the strap
```
Expects/waits the installed dll cannot read (test-only measure: rig artefact):
```
[   34.777] [t34144] EXPECT FAIL: could not read "hsvr.expect mount_r = 0 B1: not on the forearm"
[   45.180] [t34144] EXPECT FAIL: could not read "hsvr.expect mount_l = 1 B3: on the other forearm"
[   45.180] [t34144] EXPECT FAIL: could not read "hsvr.expect item_r = 0 B3: let go"
[   45.180] [t34144] EXPECT FAIL: could not read "hsvr.expect item_l = 0 B3: Weapon of that side stays None"
[   50.673] [t34144] EXPECT FAIL: could not read "hsvr.expect mount_l = 1 grip: still strapped"
[   56.589] [t34144] EXPECT FAIL: could not read "hsvr.expect mount_l = 0 unmount: off the forearm"
[   58.395] [t34144] EXPECT FAIL: could not read "hsvr.expect mount_l = 0 unmount: not mounted again"
```
40 log lines before the first failure:
```
[   33.596] [t34144] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.03, Vignette_Hot 0.03
[   33.694] [t34144] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   33.711] [t34144] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -153, chest 148, hips 148 (chest +0 from hips)
[   33.711] [t34144] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   33.711] [t34144] Pose: actor (945, 490, 86) heading 148, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (937, 537, 136) target (937, 537, 136), hand_r (899, 476, 136) target (899, 476, 136)
[   33.723] [t34144] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.751] [t34144] Turn: view straight ahead 140, body 148 (+8 from it), crouch 0 cm
[   33.751] [t34144] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   33.754] [t34144] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/0/-0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/-0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> 0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 27
[   33.754] [t34144] Fingers right (splay 0.12): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -24/23/10 -> -36/-0/-0 deg, spread 42->39, tip 13.3 cm from hand, palmward 4.6->1.5; index 0.05: 22/15/13 -> 0/4/-0 deg, spread 7->1, tip 19.0 cm from hand, palmward 4.5->-0.2; middle 1.00: 29/21/10 -> 78/100/65 deg, spread 4->0, tip 9.7 cm from hand, palmward 5.5->1.4; ring 1.00
[   33.848] [t34144] AiSee: 33.85 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   33.848] [t34144] AiSee: 33.85 foe Willie_BP_C_2147481967: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 3 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging - stam
[   33.860] [t34144] Perf inside (ms a frame, calls a frame): tick:watch_input 0.06 (1.0), tick:grab_button 0.03 (1.0), tick:watch_vars_tick 0.05 (1.0), tick:test_room_tick 0.04 (1.0), pose:leg_guard 0.06 (1.0), pose:arms_and_log 0.08 (1.0), anim:pose_body 0.16 (1.0), after:weapon_spring_after_tick 0.06 (1.0)
[   33.860] [t34144] Perf find all (ms a frame, calls a frame): 0.106 ms, 0.56 calls in all: Willie_BP_C 0.028 (0.16), StaticMeshComponent 0.020 (0.04), UI_Dialog_Widget_Fencer_FreeMode_C 0.011 (0.06), Blood_BP_P4_C 0.010 (0.06), AI_BP_C 0.008 (0.06), RunningBlood_BP_C 0.007 (0.06), UI_WIN_C 0.006 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_HalfSwor
[   33.860] [t34144] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.69 ms a frame, tick 0.22 (1 calls), before tick 0.10 (510 calls), after tick 0.17 (510 calls), pose 0.16 (510 calls), fingers 0.01 (510 calls), feet 0.01 (510 calls), finger copy 0.02 (510 calls), body hit 0.00 (24 calls); config reads 100 a frame; log 1 lines a frame, 0.004 ms
[   33.860] [t34144] Perf game thread: 5.53 ms CPU a frame (40% busy)
[   33.902] [t34144] Body: actor (945, 490, 86) pelvis (945, 490, 96) head (943, 491, 160) hand_l (937, 537, 136) hand_r (899, 476, 136) | head above actor 74 cm, physics pelvis 0
[   33.917] [t34144] LookDot: Willie_BP_C_2147481967: his AI's own -0.51 -> from your head -0.51 (198 cm)
[   33.948] [t34144] Pose: anchor (937, 497, 169) base yaw 140 (camera yaw 148), camera (1070, 390, 214), head bone found, first person
[   33.961] [t34144] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -156, chest 148, hips 148 (chest +0 from hips)
[   33.961] [t34144] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   33.961] [t34144] Pose: actor (945, 490, 86) heading 148, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (937, 537, 136) target (937, 537, 136), hand_r (900, 476, 136) target (900, 476, 136)
[   33.987] [t34144] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   34.211] [t34144] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -159, chest 148, hips 148 (chest +0 from hips)
[   34.211] [t34144] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   34.211] [t34144] Pose: actor (945, 490, 86) heading 148, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (937, 537, 136) target (937, 537, 136), hand_r (900, 476, 136) target (900, 476, 136)
[   34.237] [t34144] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   34.348] [t34144] AiSee: 34.35 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   34.348] [t34144] AiSee: 34.35 foe Willie_BP_C_2147481967: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 1 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging - stam
[   34.402] [t34144] Fingers shown: right curls -0.50/0.05/1.00/1.00/1.00; _03 from the hand bone: thumb 10.4, index 15.9, middle 10.8, ring 10.4, pinky 9.3 cm (four-finger mean 11.6)
[   34.416] [t34144] Watch: 34.416 pawn.Force Refresh Pa Strength 0 -> 1
[   34.444] [t34144] Watch: 34.444 pawn.Force Refresh Pa Strength 1 -> 0
[   34.462] [t34144] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -162, chest 148, hips 148 (chest +0 from hips)
[   34.462] [t34144] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   34.462] [t34144] Pose: actor (945, 490, 86) heading 148, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (937, 536, 136) target (937, 536, 136), hand_r (900, 476, 136) target (900, 476, 136)
[   34.501] [t34144] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   34.596] [t34144] Vignette values: consciousness 96.9, wake up rate 1.00, temperature 1.29
[   34.597] [t34144] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.03, Vignette_Hot 0.03
[   34.597] [t34144] Strength: training: Muscle Rate 0.3845, Muscle Growth Due 0.00042, Mass Scale 1.0961 | Stamina Burn 0.173 (Swing R 0.131, Swing L 0.131, Lower Body 0.000), Stamina 100.0, Movement Dislocation 3.9, Muscles Growth Rate 1.000, SMH Energy 1.000 -> gain a minute 0.000375 from effort + 0.000851 from movement
[   34.597] [t34144] Strength: rest: Rest Rate 0.0919, Rest 0, Asleep 0, Get Up Rate 0.000, Aim Swing Speed 0.0, Dodge Rate 0.000, Pain 0.00, Temperature 1.293, In Light Meter (Pre Armor) 0.875, Nutrients Due 1.000, Body Liquid 0.998, Dehydration 0.00000, Consciousness 96.9, DressUp 0
```

### stairs__stairs_run_down_old - FAIL (fresh run: passed 5 failed 2, result FAIL, 62 s, spawn 315 292, min fps 72)

Failed expects:
```
[   50.467] [t42504] EXPECT FAIL: move_foot_float_max < 12 (is 144.258) - feet posed on the stairs that are there, cm
[   50.467] [t42504] EXPECT FAIL: move_ffr_max < 0.25 (is 0.477452) - no fall scream (the game screams at Free Fall Rate 0.25)
```
40 log lines before the first failure:
```
[   49.941] [t42504] Turn: view straight ahead -135, body 152 (-73 from it), crouch 0 cm
[   49.941] [t42504] Hold: hand targets carried to this frame: left mean 1.28 max 10.34 cm, right mean 1.28 max 10.34 cm (capsule)
[   49.967] [t42504] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   49.967] [t42504] Fingers shown: right curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 15.9, middle 16.5, ring 15.8, pinky 14.3 cm (four-finger mean 15.6)
[   49.972] [t42504] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/-0/-0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> -0/4/0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> 0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 2
[   49.972] [t42504] Fingers right (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/-0/-0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> -0/4/-0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> -0/15/6 deg, spread 4->1, tip 19.5 cm from hand, palmward 5.5->0.6; ring 0.15
[   50.024] [t42504] Capsule: the game moved it sideways up to 1.4 cm in a tick (put back), height 81.7, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 9.2, Pain Stumble Delayed 11.3, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   50.027] [t42504] Body: spine pitch 2, chest yaw -135 (heading 152), hips 96 cm over the floor (0 down), knees 10 / 10 deg, heels 3 / 5, hips held up 0.0 / pulled down 0.0 cm, crouch back 1.7 cm, soles 8.1 / 8.5 cm under the ankles (ankles up 1.2 / 1.6), standing on B&S clips (B&S weight 0.56), left stepping right stepping, 1 steps; drawn vs sent worst 0.00 cm (head) mean 0.00
[   50.027] [t42504] Pose: capsule velocity (-0, 43, 0) mode 1, torso twist 0 deg asked; on screen: head -140, chest -135, hips -126 (chest -9 from hips)
[   50.027] [t42504] Pose: wrists: left twist 57 deg, bend 69 deg; right twist -57 deg, bend 24 deg (twist before the forearm's share)
[   50.027] [t42504] Pose: actor (-706, 707, 82) heading 152, pelvis gap 3 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (-727, 741, 143) target (-731, 747, 144), hand_r (-734, 696, 133) target (-734, 696, 133)
[   50.162] [t42504] Controllers: not read yet (headset session not running, or no action set)
[   50.162] [t42504] Body: actor (-706, 712, 82) pelvis (-704, 715, 91) head (-706, 712, 155) hand_l (-727, 746, 144) hand_r (-734, 702, 130) | head above actor 74 cm, physics pelvis 0
[   50.162] [t42504] Vignette values: consciousness 100.0, wake up rate 1.00, temperature 1.26
[   50.162] [t42504] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette_Hot 0.03
[   50.164] [t42504] Wall: he walks into StaticMeshActor_1056
[   50.166] [t42504] Arm lag: left hand carries 0.0 kg (nothing), arm at x0.79 of fresh (tonus 1.00 x upper body 0.79 x extra 1.00 = 0.79, x 2.00 All Body Tonus 100 / stamina 100): hand 0.0 cm behind your controller (most 11.2), 0 N into the load; arm 1.91 kg at the hand, spring 4498 N/m (fresh 5716), cap 10067 N; grip T -1, slip 0.00
[   50.166] [t42504] Arm lag: right hand carries 0.0 kg (nothing), arm at x0.79 of fresh (tonus 1.00 x upper body 0.79 x extra 1.00 = 0.79, x 2.00 All Body Tonus 100 / stamina 100): hand 0.0 cm behind your controller (most 11.5), 0 N into the load; arm 1.91 kg at the hand, spring 4498 N/m (fresh 5716), cap 10067 N; grip T -1, slip 0.00
[   50.191] [t42504] Wall: he walks into StaticMeshActor_1068
[   50.205] [t42504] Wall: he walks into StaticMeshActor_1056
[   50.218] [t42504] Wall: he walks into StaticMeshActor_1068
[   50.222] [t42504] Pose: anchor (-713, 705, 164) base yaw -135 (camera yaw 152), camera (-574, 620, 210), head bone found, first person
[   50.247] [t42504] Wall: he walks into StaticMeshActor_1056
[   50.259] [t42504] Script: 41 s: hsvr.stick 0 0 (08:06:31.435 UTC)
[   50.259] [t42504] Script: hsvr.stick 0.00 0.00
[   50.259] [t42504] Script: 41 s: hsvr.fake_swing 0 (08:06:31.436 UTC)
[   50.259] [t42504] Script: hsvr.fake_swing 0.00 m/s
[   50.259] [t42504] Script: 41 s: hsvr.expect walk_speed >= 0 (record) speed at the end, cm/s (08:06:31.436 UTC)
[   50.259] [t42504] EXPECT PASS: walk_speed >= 0 (is 2.25264) - (record) speed at the end, cm/s
[   50.259] [t42504] Script: 41 s: hsvr.expect move_speed_max >= 300 ran (08:06:31.436 UTC)
[   50.259] [t42504] EXPECT PASS: move_speed_max >= 300 (is 561.257) - ran
[   50.288] [t42504] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 81.8, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 7.1, Pain Stumble Delayed 8.7, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   50.290] [t42504] Body: spine pitch 2, chest yaw -135 (heading 152), hips 95 cm over the floor (0 down), knees 10 / 10 deg, heels 5 / 8, hips held up 0.0 / pulled down 0.4 cm, crouch back 1.4 cm, soles 8.7 / 9.0 cm under the ankles (ankles up 1.7 / 2.1), standing on B&S clips (B&S weight 0.88), right stepping, 2 steps; drawn vs sent worst 0.00 cm (head) mean 0.00
[   50.290] [t42504] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -135, chest -135, hips -128 (chest -7 from hips)
[   50.290] [t42504] Pose: wrists: left twist 57 deg, bend 73 deg; right twist -46 deg, bend 14 deg (twist before the forearm's share)
[   50.290] [t42504] Pose: actor (-706, 712, 82) heading 152, pelvis gap 3 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (-728, 745, 144) target (-734, 755, 145), hand_r (-734, 702, 126) target (-734, 702, 126)
[   50.302] [t42504] AiSee: 50.30 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   50.467] [t42504] Script: 42 s: hsvr.expect actor_z >= 0 (record) capsule z after (landing minus 270 = reached the bottom) (08:06:31.643 UTC)
[   50.467] [t42504] EXPECT PASS: actor_z >= 0 (is 81.7934) - (record) capsule z after (landing minus 270 = reached the bottom)
[   50.467] [t42504] Script: 42 s: hsvr.expect move_foot_float_max < 12 feet posed on the stairs that are there, cm (08:06:31.644 UTC)
```

### no-stick__stab_frozen_1 - FAIL (fresh run: passed 6 failed 2, result FAIL, 22 s, spawn 433 708, min fps 72) - RIG ARTEFACT ONLY (every failure is a measure this dll lacks)

Expects/waits the installed dll cannot read (test-only measure: rig artefact):
```
[   33.491] [t42068] EXPECT FAIL: could not read "hsvr.expect thrust_sticks_r >= 0 (record) thrusts the game stuck in him"
[   33.491] [t42068] EXPECT FAIL: could not read "hsvr.expect thrust_kept_r = 0 no stick lasted to the next tick"
```
40 log lines before the first failure:
```
[   32.787] [t42068] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 75, chest -73, hips -73 (chest +0 from hips)
[   32.787] [t42068] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -70 deg, bend 68 deg (twist before the forearm's share)
[   32.787] [t42068] Pose: actor (417, 761, 86) heading -73, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (392, 721, 136) target (392, 721, 136), hand_r (458, 735, 203) target (458, 736, 204)
[   32.936] [t42068] Vignette values: consciousness 94.8, wake up rate 1.00, temperature 1.15
[   32.936] [t42068] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.05, ArmRSta 0.02, Vignette_Hot 0.02
[   32.980] [t42068] AiSee: 32.98 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 2 gripL 0 massR 1.051 lenR 65.22 lenL 0 combat 0 tip  (465,685,251) 2 cm/s
[   32.980] [t42068] AiSee: 32.98 foe Willie_BP_C_2147481983: tip->chest 128 cm closing -1 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 1 threat 1 immed 1 dir (-22,-39,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 d
[   33.048] [t42068] Grip: right joint before his tick: linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.048] [t42068] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.1, Pain Stumble Delayed 0.1, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.048] [t42068] Grip: right joint after his tick (the game's): linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.048] [t42068] Grip: right joint after the mod's change: linX pos 0 k 0 c 0 max 0, slerp 0 k 50 max 0, mode 0, X motion 0, swing1 0
[   33.050] [t42068] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 73, chest -73, hips -73 (chest -0 from hips)
[   33.050] [t42068] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -70 deg, bend 68 deg (twist before the forearm's share)
[   33.050] [t42068] Pose: actor (417, 761, 86) heading -73, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (392, 721, 136) target (392, 721, 136), hand_r (459, 735, 203) target (458, 736, 204)
[   33.090] [t42068] Stamina: right hand (flat arm): bar 100.0, burn 2.03 = joint 7 + 44 (read; 5 N, 0.3 N m) x 0.01 x Muscle Rate 0.50 -> 0.85 x twist 1.00 (gate 0) x 3.0 x weapon tier 1.00 x swing cap 1.56, joint read / tuning gain 1.00; game's swing burn 0.26 a second, Stamina Burn 0.18, Aim Swing Speed 0
[   33.090] [t42068] Grip: left - mass 0.00 kg force 0 gap 0.0 cm slip 0.00, weapon 0 cm from hand, simulating -1, scale 0.00; right spring mass 1.56 kg force 0 gap 0.3 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   33.090] [t42068] Grip: contacts: his bodies within 4 cm of the weapon axis: lowerarm_r 1.8, hand_r 0.5, 
[   33.090] [t42068] Grip: contacts: overlapping components: Head touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; Head touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sphere_C_1.
[   33.090] [t42068] Grip: right weapon at (457, 727, 202), hand at (459, 735, 203), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   33.090] [t42068] Grip: right joint stretch 1.7 cm (0.2, -0.9, -1.3) world, (-1.2, -1.1, -0.1) hand frame, hand anchor Pos2 (0.0, 0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 6, posed mesh is the joint's 1, hand bones apart 0.0]
[   33.090] [t42068] Grip: right turning error 0.0 deg
[   33.091] [t42068] Hold: right point held 1.7 cm and 0.3 deg behind the controller, hand force 5 N, torque 0.3 N m, dt 0.0139, stopped 1.7 cm, hand on weapon 1.00, contact miss 0.00 cm
[   33.091] [t42068] Grip: right bodies: hand body centre (-7.3, -0.0, -0.0) in the hand bone's frame, weapon body centre (-0.0, 0.0, 9.3) in its frame
[   33.148] [t42068] Hold: right drawn hand 0.0 cm / 0 deg from its grip on ModularWeaponBP_C_2147481729; item 1.7 cm from your controller
[   33.188] [t42068] Hold: right ModularWeaponBP_C_2147481729 (flat arm, one hand on its grip): grip 1.7 cm / 0 deg off (0 past the wrist's limit); pull 1428 N/m, 124 N s/m (cap 4532 N), turn 21.5 N m/rad, 1.76 N m s/rad (cap 16.5 N m: its weight about the grip 0.9 of his 17.9, the heavy-weapon cut x0.92 on the rest; 0% into the wrist's edge); carried 5 N, 0.3 N m | pull along the joint's X/Y/Z 32
[   33.217] [t42068] Pose: right shoulder reaches 100%: 10.3 cm forward of where the chest has it; last frame's prediction off by 0.0 cm
[   33.287] [t42068] Pose: right arm stretched x1.19 (B&S): hand 10.1 cm past his reach
[   33.312] [t42068] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.1, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   33.314] [t42068] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 71, chest -73, hips -73 (chest +0 from hips)
[   33.314] [t42068] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -70 deg, bend 68 deg (twist before the forearm's share)
[   33.314] [t42068] Pose: actor (417, 761, 86) heading -73, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (392, 720, 136) target (392, 720, 136), hand_r (459, 734, 203) target (458, 735, 204)
[   33.325] [t42068] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   33.354] [t42068] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   33.381] [t42068] Turn: view straight ahead 0, body -73 (-73 from it), crouch 0 cm
[   33.385] [t42068] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/0/-0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/-0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> 0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 27
[   33.463] [t42068] Perf inside (ms a frame, calls a frame): tick:watch_input 0.05 (1.0), tick:grab_button 0.07 (1.0), tick:test_room_tick 0.04 (1.0), pose:leg_guard 0.03 (1.0), pose:arms_and_log 0.12 (1.0), anim:pose_body 0.18 (1.0), after:weapon_spring_after_tick 0.20 (1.0), after:elbow_tick 0.04 (1.0)
[   33.464] [t42068] Perf find all (ms a frame, calls a frame): 0.106 ms, 0.54 calls in all: StaticMeshComponent 0.027 (0.06), Willie_BP_C 0.022 (0.13), Blood_BP_P4_C 0.011 (0.06), AI_BP_C 0.009 (0.06), UI_Dialog_Widget_Fencer_FreeMode_C 0.009 (0.06), RunningBlood_BP_C 0.007 (0.06), UI_WIN_C 0.005 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_HalfSwor
[   33.464] [t42068] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.87 ms a frame, tick 0.20 (1 calls), before tick 0.11 (636 calls), after tick 0.33 (636 calls), pose 0.18 (636 calls), fingers 0.01 (636 calls), feet 0.01 (636 calls), finger copy 0.02 (636 calls), body hit 0.00 (18 calls); config reads 105 a frame; log 1 lines a frame, 0.006 ms
[   33.464] [t42068] Perf game thread: 5.10 ms CPU a frame (37% busy)
[   33.491] [t42068] Script: 26 s: hsvr.expect thrust_sticks_r >= 0 (record) thrusts the game stuck in him (08:13:33.887 UTC)
```

### dec07-foe__foe_sword_down - FAIL (fresh run: passed 2 failed 4, result FAIL, 29 s, spawn 945 490, min fps 72)

Failed expects:
```
[   43.292] [t36532] EXPECT FAIL: sheathes_seated >= 1 (is 0) - on your belt with its scabbard, not dropped
```
WAIT TIMEOUT:
```
[   36.459] [t36532] WAIT TIMEOUT: held_r = 1 (is 0) after 2.00 s - in the hand
```
Expects/waits the installed dll cannot read (test-only measure: rig artefact):
```
[   24.334] [t36532] WAIT FAIL: could not read foe_slot_r1 =
[   36.584] [t36532] WAIT FAIL: could not read foe_slot_r1 =
```
40 log lines before the first failure:
```
[   35.404] [t36532] Turn: view straight ahead 140, body 148 (+8 from it), crouch 0 cm
[   35.404] [t36532] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   35.435] [t36532] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/0/0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> -0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 27/
[   35.435] [t36532] Fingers right (splay 0.12): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -24/23/10 -> -36/0/-0 deg, spread 42->39, tip 13.3 cm from hand, palmward 4.6->1.5; index 0.05: 22/15/13 -> 0/4/-0 deg, spread 7->1, tip 19.0 cm from hand, palmward 4.5->-0.2; middle 1.00: 29/21/10 -> 78/100/65 deg, spread 4->0, tip 9.7 cm from hand, palmward 5.5->1.4; ring 1.00:
[   35.473] [t36532] Body: actor (945, 490, 86) pelvis (945, 490, 96) head (944, 491, 160) hand_l (937, 537, 136) hand_r (900, 476, 136) | head above actor 74 cm, physics pelvis 0
[   35.474] [t36532] AiSee: 35.47 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   35.474] [t36532] AiSee: 35.47 foe Willie_BP_C_2147482051: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.5433 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 51 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 0 range 0 fear 1 defend 0 retreat 1 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging 
[   35.500] [t36532] Perf inside (ms a frame, calls a frame): tick:watch_input 0.05 (1.0), tick:grab_button 0.03 (1.0), tick:test_room_tick 0.02 (1.0), pose:leg_guard 0.08 (1.0), pose:arms_and_log 0.06 (1.0), anim:pose_body 0.15 (1.0), after:weapon_spring_after_tick 0.04 (1.0)
[   35.500] [t36532] Perf find all (ms a frame, calls a frame): 0.094 ms, 0.49 calls in all: StaticMeshComponent 0.020 (0.04), Willie_BP_C 0.018 (0.10), UI_Dialog_Widget_Fencer_FreeMode_C 0.010 (0.06), Blood_BP_P4_C 0.010 (0.06), AI_BP_C 0.008 (0.06), RunningBlood_BP_C 0.007 (0.06), UI_WIN_C 0.005 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), ModularWeap
[   35.500] [t36532] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.61 ms a frame, tick 0.16 (1 calls), before tick 0.10 (572 calls), after tick 0.15 (572 calls), pose 0.16 (572 calls), fingers 0.01 (572 calls), feet 0.01 (572 calls), finger copy 0.02 (572 calls), body hit 0.00 (91 calls), weapon hit 0.00 (3 calls), weapon hit post 0.00 (3 calls); config reads 97 a frame; log 1 line
[   35.500] [t36532] Perf game thread: 6.94 ms CPU a frame (50% busy)
[   35.544] [t36532] LookDot: Willie_BP_C_2147482051: his AI's own -0.92 -> from your head -0.93 (234 cm)
[   35.585] [t36532] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   35.588] [t36532] Pose: anchor (937, 497, 169) base yaw 140 (camera yaw 148), camera (1070, 390, 214), head bone found, first person
[   35.657] [t36532] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 179, chest 148, hips 148 (chest +0 from hips)
[   35.657] [t36532] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   35.657] [t36532] Pose: actor (945, 490, 86) heading 148, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (937, 537, 136) target (937, 537, 136), hand_r (900, 476, 136) target (900, 476, 136)
[   35.835] [t36532] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   35.908] [t36532] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 175, chest 148, hips 148 (chest +0 from hips)
[   35.908] [t36532] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   35.908] [t36532] Pose: actor (945, 490, 86) heading 148, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (937, 537, 136) target (937, 537, 136), hand_r (899, 476, 136) target (899, 476, 136)
[   35.974] [t36532] AiSee: 35.97 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   35.974] [t36532] AiSee: 35.97 foe Willie_BP_C_2147482051: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.5433 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 52 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 0 range 0 fear 1 defend 0 retreat 1 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging 
[   36.099] [t36532] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   36.171] [t36532] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 170, chest 148, hips 148 (chest +0 from hips)
[   36.171] [t36532] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   36.171] [t36532] Pose: actor (945, 490, 86) heading 148, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (937, 537, 136) target (937, 537, 136), hand_r (900, 476, 136) target (900, 476, 136)
[   36.264] [t36532] Vignette values: consciousness 96.6, wake up rate 1.00, temperature 1.29
[   36.264] [t36532] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.03, Vignette_Hot 0.03
[   36.292] [t36532] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   36.292] [t36532] Fingers shown: right curls -0.50/0.05/1.00/1.00/1.00; _03 from the hand bone: thumb 10.4, index 15.9, middle 10.8, ring 10.4, pinky 9.3 cm (four-finger mean 11.6)
[   36.310] [t36532] Pose: left hand re-aimed from this frame's shoulder: it had moved 0.03 cm since the solve; hand now 0.00 cm off its target
[   36.349] [t36532] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   36.404] [t36532] Turn: view straight ahead 140, body 148 (+8 from it), crouch 0 cm
[   36.405] [t36532] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   36.421] [t36532] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 165, chest 148, hips 148 (chest +0 from hips)
[   36.421] [t36532] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   36.421] [t36532] Pose: actor (945, 490, 86) heading 148, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (937, 536, 136) target (937, 536, 136), hand_r (900, 476, 136) target (900, 476, 136)
[   36.448] [t36532] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/-0/0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> -0/4/-0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> 0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 2
[   36.448] [t36532] Fingers right (splay 0.12): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -24/23/10 -> -36/0/-0 deg, spread 42->39, tip 13.3 cm from hand, palmward 4.6->1.5; index 0.05: 22/15/13 -> 0/4/0 deg, spread 7->1, tip 19.0 cm from hand, palmward 4.5->-0.2; middle 1.00: 29/21/10 -> 78/100/65 deg, spread 4->-0, tip 9.7 cm from hand, palmward 5.5->1.4; ring 1.00:
```

### dec07-foe__foe_sword_standing - FAIL (fresh run: passed 3 failed 4, result FAIL, 20 s, spawn 482 958, min fps 72)

Failed expects:
```
[   34.570] [t30364] EXPECT FAIL: sheathes_seated >= 1 (is 0) - on your belt with its scabbard, not dropped
```
WAIT TIMEOUT:
```
[   27.737] [t30364] WAIT TIMEOUT: held_r = 1 (is 0) after 2.00 s - in the hand
```
Expects/waits the installed dll cannot read (test-only measure: rig artefact):
```
[   24.334] [t30364] WAIT FAIL: could not read foe_slot_r1 =
[   27.862] [t30364] WAIT FAIL: could not read foe_slot_r1 =
```
40 log lines before the first failure:
```
[   27.474] [t30364]   Graphics: r.Lumen.ScreenProbeGather.StochasticInterpolation = 1.000
[   27.474] [t30364]   Graphics: r.Lumen.ScreenProbeGather.FullResolutionJitterWidth = 1.000
[   27.474] [t30364]   Graphics: r.Lumen.ScreenProbeGather.FixedJitterIndex = -1.000
[   27.474] [t30364]   Graphics: r.Lumen.ScreenProbeGather.ScreenTraces = 1.000
[   27.474] [t30364]   Graphics: r.Lumen.ScreenProbeGather.ScreenTraces.HZBTraversal.FullResDepth = 0.000
[   27.474] [t30364]   Graphics: r.Lumen.ScreenProbeGather.ShortRangeAO = 1.000
[   27.474] [t30364]   Graphics: r.Lumen.ScreenProbeGather.Temporal.MaxFramesAccumulated = 10.000
[   27.474] [t30364]   Graphics: r.Lumen.ScreenProbeGather.TemporalFilterProbes = 0.000
[   27.474] [t30364]   Graphics: r.Lumen.ScreenProbeGather.TwoSidedFoliageBackfaceDiffuse = 0.000
[   27.474] [t30364]   Graphics: r.Lumen.ScreenProbeGather.RadianceCache.ProbeResolution = 8.000
[   27.474] [t30364]   Graphics: r.LumenScene.Radiosity.ProbeSpacing = 12.000
[   27.474] [t30364]   Graphics: r.DistanceFieldAO = 0.000
[   27.474] [t30364]   Graphics: r.AOQuality = 2.000
[   27.474] [t30364]   Graphics: r.Shadow.Virtual.Enable = 0.000
[   27.474] [t30364]   Graphics: r.MaxAnisotropy = 1.000
[   27.474] [t30364]   Graphics: r.MipMapLODBias = 0.000
[   27.474] [t30364]   Graphics: r.VSync = 0.000
[   27.474] [t30364]   Graphics: t.MaxFPS = 72.000
[   27.474] [t30364]   Graphics: sg.ResolutionQuality = 50.000
[   27.474] [t30364]   Graphics: sg.ViewDistanceQuality = 2.000
[   27.474] [t30364]   Graphics: sg.AntiAliasingQuality = 0.000
[   27.474] [t30364]   Graphics: sg.ShadowQuality = 0.000
[   27.474] [t30364]   Graphics: sg.GlobalIlluminationQuality = 0.000
[   27.474] [t30364]   Graphics: sg.ReflectionQuality = 0.000
[   27.474] [t30364]   Graphics: sg.PostProcessQuality = 0.000
[   27.474] [t30364]   Graphics: sg.TextureQuality = 0.000
[   27.474] [t30364]   Graphics: sg.EffectsQuality = 0.000
[   27.474] [t30364]   Graphics: sg.FoliageQuality = 0.000
[   27.474] [t30364]   Graphics: sg.ShadingQuality = 0.000
[   27.474] [t30364] Graphics: end of list
[   27.501] [t30364] Perf inside (ms a frame, calls a frame): tick:watch_input 0.06 (1.0), tick:test_room_tick 0.02 (1.0), pose:leg_guard 0.07 (1.0), pose:arms_and_log 0.07 (1.0), anim:pose_body 0.18 (1.0), after:capsule_hold 0.02 (1.0), after:weapon_spring_after_tick 0.04 (1.0)
[   27.501] [t30364] Perf find all (ms a frame, calls a frame): 0.095 ms, 0.47 calls in all: StaticMeshComponent 0.020 (0.04), Willie_BP_C 0.018 (0.10), UI_Dialog_Widget_Fencer_FreeMode_C 0.011 (0.05), Blood_BP_P4_C 0.010 (0.06), AI_BP_C 0.008 (0.05), RunningBlood_BP_C 0.007 (0.06), UI_WIN_C 0.006 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), UserWidget 
[   27.501] [t30364] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.63 ms a frame, tick 0.16 (1 calls), before tick 0.10 (531 calls), after tick 0.15 (531 calls), pose 0.18 (531 calls), fingers 0.01 (531 calls), feet 0.01 (531 calls), finger copy 0.02 (531 calls), body hit 0.00 (38 calls); config reads 100 a frame; log 1 lines a frame, 0.006 ms
[   27.501] [t30364] Perf game thread: 4.77 ms CPU a frame (34% busy)
[   27.517] [t30364] LookDot: Willie_BP_C_2147481985: his AI's own -0.64 -> from your head -0.64 (183 cm)
[   27.533] [t30364] Pose: anchor (489, 952, 169) base yaw -40 (camera yaw -32), camera (378, 1058, 214), head bone found, first person
[   27.600] [t30364] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   27.616] [t30364] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 7, chest -32, hips -32 (chest +0 from hips)
[   27.616] [t30364] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   27.616] [t30364] Pose: actor (482, 958, 86) heading -32, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (489, 911, 136) target (489, 911, 136), hand_r (527, 972, 136) target (527, 972, 136)
```

### dec07-foe__foe_sword_wheel - FAIL (fresh run: passed 3 failed 5, result FAIL, 16 s, spawn 1010 708, min fps 72)

Failed expects:
```
[   29.086] [t48104] EXPECT FAIL: wheel_holsters >= 1 (is 0) - put away on right belt slot 1
[   30.697] [t48104] EXPECT FAIL: slot_r1 = 1 (is 0) - it hangs on right belt slot 1
```
WAIT TIMEOUT:
```
[   26.780] [t48104] WAIT TIMEOUT: held_r = 1 (is 0) after 2.00 s - in the hand
```
Expects/waits the installed dll cannot read (test-only measure: rig artefact):
```
[   23.364] [t48104] WAIT FAIL: could not read foe_slot_r1 =
[   26.891] [t48104] WAIT FAIL: could not read foe_slot_r1 =
```
40 log lines before the first failure:
```
[   25.516] [t48104] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.59 ms a frame, tick 0.16 (1 calls), before tick 0.10 (521 calls), after tick 0.15 (521 calls), pose 0.14 (521 calls), fingers 0.01 (521 calls), feet 0.01 (521 calls), finger copy 0.02 (521 calls), body hit 0.00 (39 calls), weapon hit 0.00 (2 calls), weapon hit post 0.00 (2 calls); config reads 102 a frame; log 1 lin
[   25.516] [t48104] Perf game thread: 4.99 ms CPU a frame (36% busy)
[   25.534] [t48104] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -172, chest 107, hips 107 (chest +0 from hips)
[   25.534] [t48104] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   25.534] [t48104] Pose: actor (1010, 708, 86) heading 107, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (1035, 748, 136) target (1035, 748, 136), hand_r (967, 727, 136) target (967, 727, 136)
[   25.558] [t48104] Body: actor (1010, 708, 86) pelvis (1010, 708, 96) head (1009, 709, 160) hand_l (1035, 748, 136) hand_r (967, 727, 136) | head above actor 74 cm, physics pelvis 0
[   25.560] [t48104] LookDot: Willie_BP_C_2147481932: his AI's own -0.97 -> from your head -0.97 (226 cm)
[   25.563] [t48104] Pose: anchor (1000, 708, 169) base yaw 180 (camera yaw 107), camera (1041, 558, 214), head bone found, first person
[   25.615] [t48104] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   25.798] [t48104] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -167, chest 107, hips 107 (chest +0 from hips)
[   25.798] [t48104] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   25.798] [t48104] Pose: actor (1010, 708, 86) heading 107, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (1035, 748, 136) target (1035, 748, 136), hand_r (967, 727, 136) target (967, 727, 136)
[   25.879] [t48104] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   25.893] [t48104] AiSee: 25.89 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   25.893] [t48104] AiSee: 25.89 foe Willie_BP_C_2147481932: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.5646 actR 0 actL 0 gripL 7 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 2 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging -
[   25.905] [t48104] Vignette values: consciousness 96.4, wake up rate 1.00, temperature 1.09
[   25.905] [t48104] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.04
[   26.061] [t48104] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -162, chest 107, hips 107 (chest +0 from hips)
[   26.061] [t48104] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   26.061] [t48104] Pose: actor (1010, 708, 86) heading 107, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (1035, 748, 136) target (1035, 748, 136), hand_r (967, 727, 136) target (967, 727, 136)
[   26.143] [t48104] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   26.325] [t48104] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -156, chest 107, hips 107 (chest +0 from hips)
[   26.326] [t48104] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   26.326] [t48104] Pose: actor (1010, 708, 86) heading 107, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (1035, 747, 136) target (1035, 747, 136), hand_r (967, 726, 136) target (967, 726, 136)
[   26.350] [t48104] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   26.350] [t48104] Fingers shown: right curls -0.50/0.05/1.00/1.00/1.00; _03 from the hand bone: thumb 10.4, index 15.9, middle 10.8, ring 10.4, pinky 9.3 cm (four-finger mean 11.6)
[   26.365] [t48104] Turn: view straight ahead 180, body 107 (-73 from it), crouch 0 cm
[   26.365] [t48104] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   26.368] [t48104] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/-0/0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> -0/4/-0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> 0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 2
[   26.368] [t48104] Fingers right (splay 0.12): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -24/23/10 -> -36/-0/0 deg, spread 42->39, tip 13.3 cm from hand, palmward 4.6->1.5; index 0.05: 22/15/13 -> -0/4/0 deg, spread 7->1, tip 19.0 cm from hand, palmward 4.5->-0.2; middle 1.00: 29/21/10 -> 78/100/65 deg, spread 4->0, tip 9.7 cm from hand, palmward 5.5->1.4; ring 1.00:
[   26.394] [t48104] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   26.394] [t48104] AiSee: 26.39 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   26.394] [t48104] AiSee: 26.39 foe Willie_BP_C_2147481932: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.5646 actR 0 actL 0 gripL 7 stanceF 0 bobW 0 lean 0 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 2 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging -
[   26.535] [t48104] Pose: left hand re-aimed from this frame's shoulder: it had moved 0.01 cm since the solve; hand now 0.00 cm off its target
[   26.572] [t48104] Body: actor (1010, 708, 86) pelvis (1010, 708, 96) head (1010, 708, 160) hand_l (1035, 747, 136) hand_r (967, 726, 136) | head above actor 74 cm, physics pelvis 0
[   26.577] [t48104] Pose: anchor (1000, 708, 169) base yaw 180 (camera yaw 107), camera (1041, 557, 214), head bone found, first person
[   26.589] [t48104] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -152, chest 107, hips 107 (chest +0 from hips)
[   26.589] [t48104] Pose: wrists: left twist 36 deg, bend 31 deg; right twist -36 deg, bend 31 deg (twist before the forearm's share)
[   26.589] [t48104] Pose: actor (1010, 708, 86) heading 107, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (1035, 747, 136) target (1035, 747, 136), hand_r (967, 726, 136) target (967, 726, 136)
[   26.657] [t48104] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
```

### foe-aim__wk_armet_1 - FAIL (fresh run: passed 4 failed 1, result FAIL, 69 s, spawn 1 438, min fps 69.1)

Failed expects:
```
[   30.615] [t42024] EXPECT FAIL: worn >= 11 (is 2) - the armet is worn
```
40 log lines before the first failure:
```
[   29.522] [t42024] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/0/-0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> -0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 27
[   29.522] [t42024] Fingers right (splay 0.12): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -24/23/10 -> -36/-0/-0 deg, spread 42->39, tip 13.3 cm from hand, palmward 4.6->1.5; index 0.05: 22/15/13 -> 0/4/0 deg, spread 7->1, tip 19.0 cm from hand, palmward 4.5->-0.2; middle 1.00: 29/21/10 -> 78/100/65 deg, spread 4->-0, tip 9.7 cm from hand, palmward 5.5->1.4; ring 1.00
[   29.536] [t42024] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -19, chest 91, hips 91 (chest +0 from hips)
[   29.536] [t42024] Pose: wrists: left twist 71 deg, bend 39 deg; right twist 140 deg, bend 46 deg (twist before the forearm's share)
[   29.536] [t42024] Pose: actor (1, 438, 83) heading 91, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (36, 468, 146) target (36, 468, 146), hand_r (-1, 432, 158) target (-1, 432, 158)
[   29.590] [t42024] AiSee: 29.59 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   29.590] [t42024] AiSee: 29.59 foe Willie_BP_C_2147481973: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.6299 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 3 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging -
[   29.643] [t42024] Body: actor (1, 438, 83) pelvis (1, 438, 92) head (1, 440, 156) hand_l (36, 470, 145) hand_r (-1, 432, 158) | head above actor 74 cm, physics pelvis 0
[   29.643] [t42024] Vignette values: consciousness 96.5, wake up rate 1.00, temperature 1.03
[   29.643] [t42024] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.04
[   29.644] [t42024] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 82.6, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   29.689] [t42024] Pose: anchor (1, 429, 165) base yaw -90 (camera yaw 91), camera (-11, 288, 210), head bone found, first person
[   29.714] [t42024] LookDot: Willie_BP_C_2147481973: his AI's own 0.99 -> from your head 0.99 (186 cm)
[   29.799] [t42024] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -16, chest 91, hips 91 (chest +0 from hips)
[   29.799] [t42024] Pose: wrists: left twist 63 deg, bend 34 deg; right twist 140 deg, bend 47 deg (twist before the forearm's share)
[   29.799] [t42024] Pose: actor (1, 438, 83) heading 91, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (36, 471, 143) target (36, 472, 142), hand_r (-1, 432, 158) target (-1, 432, 158)
[   29.881] [t42024] Holster jitter (5 s) seen per slot (rad/s): Sheath_Slot_L_2 mean 0.313 worst 1.47; his drawn chest (spine_05) against his pelvis mean 0.088 worst 0.15; the back item against his chest mean 0.000 worst 0.00; his physics bodies off their drawn bones, change a frame: pelvis mean 0.000 worst 0.00 cm, spine_05 mean 0.000 worst 0.00 cm
[   29.881] [t42024] Holster jitter (5 s): drawn pelvis moves worst 0.00 m/s mean 0.000, turns worst 0.00 rad/s mean 0.000; slotted items seen turning on him worst 1.47 rad/s mean 0.313; their physics spin worst 1.38 rad/s, mean 0.31; against what they hang from worst 1.38, mean 0.31; worst 0.09 m/s off the pelvis as drawn; the pelvis's physics body worst 2.10 m/s off the drawn pelvis. Now: Shield
[   29.894] [t42024] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 82.6, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   30.049] [t42024] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -15, chest 91, hips 91 (chest +0 from hips)
[   30.049] [t42024] Pose: wrists: left twist 48 deg, bend 29 deg; right twist 140 deg, bend 47 deg (twist before the forearm's share)
[   30.049] [t42024] Pose: actor (1, 438, 83) heading 91, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (36, 473, 137) target (36, 474, 137), hand_r (-1, 431, 158) target (-1, 431, 158)
[   30.103] [t42024] AiSee: 30.10 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   30.103] [t42024] AiSee: 30.10 foe Willie_BP_C_2147481973: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.6299 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging -
[   30.145] [t42024] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 82.6, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   30.315] [t42024] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -13, chest 91, hips 91 (chest +0 from hips)
[   30.315] [t42024] Pose: wrists: left twist 28 deg, bend 24 deg; right twist 139 deg, bend 48 deg (twist before the forearm's share)
[   30.315] [t42024] Pose: actor (1, 438, 83) heading 91, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (36, 474, 130) target (36, 474, 129), hand_r (-1, 430, 158) target (-1, 430, 158)
[   30.395] [t42024] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 82.6, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   30.426] [t42024] Pose: left hand re-aimed from this frame's shoulder: it had moved 0.01 cm since the solve; hand now 0.00 cm off its target
[   30.477] [t42024] Turn: view straight ahead -90, body 91 (-179 from it), crouch 0 cm
[   30.478] [t42024] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   30.490] [t42024] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   30.490] [t42024] Fingers shown: right curls -0.50/0.05/1.00/1.00/1.00; _03 from the hand bone: thumb 10.4, index 15.9, middle 10.8, ring 10.4, pinky 9.3 cm (four-finger mean 11.6)
[   30.537] [t42024] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/-0/-0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> -0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 2
[   30.537] [t42024] Fingers right (splay 0.12): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -24/23/10 -> -36/0/0 deg, spread 42->39, tip 13.3 cm from hand, palmward 4.6->1.5; index 0.05: 22/15/13 -> -0/4/-0 deg, spread 7->1, tip 19.0 cm from hand, palmward 4.5->-0.2; middle 1.00: 29/21/10 -> 78/100/65 deg, spread 4->0, tip 9.7 cm from hand, palmward 5.5->1.4; ring 1.00:
[   30.577] [t42024] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -12, chest 91, hips 91 (chest +0 from hips)
[   30.577] [t42024] Pose: wrists: left twist 16 deg, bend 16 deg; right twist 139 deg, bend 49 deg (twist before the forearm's share)
[   30.577] [t42024] Pose: actor (1, 438, 83) heading 91, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (36, 474, 122) target (36, 474, 122), hand_r (-1, 430, 158) target (-1, 430, 158)
[   30.615] [t42024] Script: 23 s: hsvr.expect worn >= 11 the armet is worn (08:40:00.050 UTC)
```

### neck-grab__quick_weak - FAIL (fresh run: passed 3 failed 3, result FAIL, 20 s, spawn 722 1001, min fps 72)

WAIT TIMEOUT:
```
[   26.928] [t47248] WAIT TIMEOUT: grabbed_r = 1 (is 0) after 2.00 s - his head is held (right)
[   28.928] [t47248] WAIT TIMEOUT: grabbed_l = 1 (is 0) after 2.00 s - his head is held (left)
[   33.123] [t47248] WAIT TIMEOUT: neck_snaps = 1 (is 0) after 2.00 s - a quick two-handed twist snaps a badly hurt foe's neck
```
40 log lines before the first failure:
```
[   25.905] [t47248] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -75, chest -79, hips -82 (chest +3 from hips)
[   25.905] [t47248] Pose: wrists: left twist 6 deg, bend 18 deg; right twist -5 deg, bend 20 deg (twist before the forearm's share)
[   25.905] [t47248] Pose: actor (722, 1126, 88) heading -82, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (721, 1012, 147) target (721, 1012, 147), hand_r (767, 1037, 146) target (767, 1037, 146)
[   25.916] [t47248] Shove: 1 hit(s) 17 kg cm/s (59 kg), stumbles 19.8 cm, body 9.8 cm off at 49 cm/s: moved 0.7 cm
[   25.930] [t47248] Capsule: the game moved it sideways up to 14.1 cm in a tick (put back), height 88.1, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 28.2, Pain Stumble Delayed 20.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   25.946] [t47248] Body contact: your lowerarm_r hit by Willie_BP_C_2147482025's hand_l: impulse 107 kept (closing 131 cm/s, cap 108) [tracked hand + arm]
[   25.958] [t47248] AiSee: 25.96 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   25.958] [t47248] AiSee: 25.96 foe Willie_BP_C_2147482025: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 4 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging - stam
[   25.998] [t47248] Vignette values: consciousness 94.6, wake up rate 1.00, temperature 1.09
[   25.998] [t47248] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.05
[   26.169] [t47248] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -70, chest -80, hips -82 (chest +2 from hips)
[   26.169] [t47248] Pose: wrists: left twist 5 deg, bend 18 deg; right twist -5 deg, bend 20 deg (twist before the forearm's share)
[   26.169] [t47248] Pose: actor (720, 1139, 88) heading -82, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (718, 1025, 147) target (718, 1025, 147), hand_r (765, 1050, 146) target (765, 1050, 146)
[   26.194] [t47248] Capsule: the game moved it sideways up to 14.5 cm in a tick (put back), height 88.0, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 21.6, Pain Stumble Delayed 20.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   26.266] [t47248] Arm lag: left hand carries 0.0 kg (nothing), arm at x0.98 of fresh (tonus 1.00 x upper body 0.98 x extra 1.00 = 0.98, x 2.00 All Body Tonus 100 / stamina 100): hand 0.0 cm behind your controller (most 0.6), 0 N into the load; arm 1.91 kg at the hand, spring 5577 N/m (fresh 5716), cap 10067 N; grip T -1, slip 0.00
[   26.266] [t47248] Arm lag: right hand carries 0.0 kg (nothing), arm at x0.92 of fresh (tonus 0.94 x upper body 0.98 x extra 1.00 = 0.92, x 2.00 All Body Tonus 100 / stamina 100): hand 0.0 cm behind your controller (most 1.9), 0 N into the load; arm 1.91 kg at the hand, spring 5259 N/m (fresh 5716), cap 10067 N; grip T -1, slip 0.00
[   26.364] [t47248] Pose: left hand re-aimed from this frame's shoulder: it had moved 0.01 cm since the solve; hand now 0.00 cm off its target
[   26.419] [t47248] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -65, chest -80, hips -82 (chest +1 from hips)
[   26.419] [t47248] Pose: wrists: left twist 5 deg, bend 18 deg; right twist -5 deg, bend 20 deg (twist before the forearm's share)
[   26.419] [t47248] Pose: actor (719, 1150, 88) heading -82, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (717, 1037, 147) target (717, 1037, 147), hand_r (763, 1062, 146) target (763, 1062, 146)
[   26.419] [t47248] Fingers left (splay 0.12): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -24/23/10 -> -36/0/-0 deg, spread 42->39, tip 13.3 cm from hand, palmward 4.6->1.5; index 0.05: 22/15/13 -> 0/4/0 deg, spread 7->1, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 1.00: 29/21/10 -> 78/100/65 deg, spread 4->-0, tip 9.7 cm from hand, palmward 5.5->1.4; ring 1.00: 
[   26.419] [t47248] Fingers right (splay 0.12): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -24/23/10 -> -36/-0/0 deg, spread 42->39, tip 13.3 cm from hand, palmward 4.6->1.5; index 0.05: 22/15/13 -> 0/4/0 deg, spread 7->1, tip 19.0 cm from hand, palmward 4.5->-0.2; middle 1.00: 29/21/10 -> 78/100/65 deg, spread 4->-0, tip 9.7 cm from hand, palmward 5.5->1.4; ring 1.00:
[   26.428] [t47248] Fingers shown: left curls -0.50/0.05/1.00/1.00/1.00; _03 from the hand bone: thumb 10.4, index 15.9, middle 10.9, ring 10.4, pinky 9.3 cm (four-finger mean 11.6)
[   26.428] [t47248] Fingers shown: right curls -0.50/0.05/1.00/1.00/1.00; _03 from the hand bone: thumb 10.4, index 15.9, middle 10.8, ring 10.4, pinky 9.3 cm (four-finger mean 11.6)
[   26.429] [t47248] Turn: view straight ahead -90, body -82 (+8 from it), crouch 0 cm
[   26.430] [t47248] Hold: hand targets carried to this frame: left mean 0.67 max 0.73 cm, right mean 0.67 max 0.73 cm (capsule)
[   26.444] [t47248] Capsule: the game moved it sideways up to 14.5 cm in a tick (put back), height 88.0, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 16.8, Pain Stumble Delayed 18.8, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   26.460] [t47248] Pose: left arm stretched x2.00 (B&S): hand 52.3 cm past his reach
[   26.460] [t47248] Pose: right shoulder reaches 100%: 10.3 cm forward of where the chest has it; last frame's prediction off by 0.5 cm
[   26.472] [t47248] AiSee: 26.47 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   26.472] [t47248] AiSee: 26.47 foe Willie_BP_C_2147482025: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging - stam
[   26.529] [t47248] Pinned item: BP_Weapon_Trap_GEN_VARIABLE_BP_Weapon_Trap_Kettle_C_CAT_0 on your lowerarm_l: velocity 4782 -> 0 cm/s, impulse 4782 -> 0 (closing 0 cm/s, your part 1215 cm/s, item 11.0 kg, part 1.6 kg)
[   26.614] [t47248] Pose: anchor (718, 1146, 170) base yaw -90 (camera yaw -82), camera (732, 1308, 216), head bone found, first person
[   26.637] [t47248] Body: actor (718, 1156, 88) pelvis (718, 1156, 97) head (719, 1157, 161) hand_l (716, 1043, 147) hand_r (762, 1067, 146) | head above actor 73 cm, physics pelvis 0
[   26.683] [t47248] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -60, chest -81, hips -82 (chest +1 from hips)
[   26.683] [t47248] Pose: wrists: left twist 5 deg, bend 18 deg; right twist -5 deg, bend 20 deg (twist before the forearm's share)
[   26.683] [t47248] Pose: actor (718, 1157, 88) heading -82, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (715, 1044, 147) target (715, 1044, 147), hand_r (762, 1068, 146) target (762, 1068, 146)
[   26.694] [t47248] Capsule: the game moved it sideways up to 13.3 cm in a tick (put back), height 88.0, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 13.1, Pain Stumble Delayed 15.6, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   26.780] [t47248] Pose: left shoulder reaches 100%: 10.3 cm forward of where the chest has it; last frame's prediction off by 0.1 cm
[   26.780] [t47248] Arm lag: right hand carries 0.0 kg (nothing), arm at x0.95 of fresh (tonus 0.97 x upper body 0.99 x extra 1.00 = 0.95, x 2.00 All Body Tonus 100 / stamina 100): hand 0.0 cm behind your controller (most 1.9), 0 N into the load; arm 1.91 kg at the hand, spring 5441 N/m (fresh 5716), cap 10067 N; grip T -1, slip 0.00
```

### e3ufm3__room_built - FAIL (fresh run: passed 13 failed 1, result FAIL, 14 s, spawn 945 490, min fps 72)

Failed expects:
```
[   25.866] [t14668] EXPECT FAIL: room_moved = 0 (is 1) - nothing moved in 3 s
```
40 log lines before the first failure:
```
[   24.783] [t14668] AiSee: 24.78 foe Willie_BP_C_2147482053: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 1 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging - stam
[   25.019] [t14668] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   25.022] [t14668] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 138, chest 65, hips 65 (chest -0 from hips)
[   25.022] [t14668] Pose: wrists: left twist 76 deg, bend 41 deg; right twist -35 deg, bend 27 deg (twist before the forearm's share)
[   25.022] [t14668] Pose: actor (945, 490, 86) heading 65, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (987, 497, 151) target (987, 497, 151), hand_r (927, 537, 136) target (927, 537, 136)
[   25.198] [t14668] Vignette values: consciousness 97.5, wake up rate 1.00, temperature 1.37
[   25.198] [t14668] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.03, Vignette_Hot 0.04
[   25.282] [t14668] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   25.282] [t14668] Fingers shown: right curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 15.9, middle 16.5, ring 15.8, pinky 14.3 cm (four-finger mean 15.6)
[   25.283] [t14668] Turn: view straight ahead 140, body 86 (-54 from it), turning, crouch 0 cm
[   25.283] [t14668] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   25.283] [t14668] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   25.285] [t14668] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/0/0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> -0/4/-0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> -0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 2
[   25.285] [t14668] Fingers right (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/0/0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> 0/15/6 deg, spread 4->1, tip 19.5 cm from hand, palmward 5.5->0.6; ring 0.15: 27/
[   25.286] [t14668] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 143, chest 86, hips 86 (chest -0 from hips)
[   25.286] [t14668] Pose: wrists: left twist 73 deg, bend 40 deg; right twist -20 deg, bend 19 deg (twist before the forearm's share)
[   25.286] [t14668] Pose: actor (945, 490, 86) heading 86, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (982, 516, 151) target (982, 516, 151), hand_r (912, 529, 128) target (912, 529, 128)
[   25.296] [t14668] AiSee: 25.30 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   25.297] [t14668] AiSee: 25.30 foe Willie_BP_C_2147482053: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 3 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging - stam
[   25.309] [t14668] Input: keyboard goes to another program (claude.exe, window class Chrome_WidgetWin_1), game paused: no, pointer showing: yes, game wants a pointer: no, gamepads: none; view heading 88, turning +92 degrees a second
[   25.434] [t14668] Body: actor (945, 490, 86) pelvis (945, 490, 96) head (944, 492, 160) hand_l (970, 529, 149) hand_r (900, 514, 124) | head above actor 74 cm, physics pelvis 0
[   25.448] [t14668] Perf inside (ms a frame, calls a frame): tick:watch_input 0.05 (1.0), tick:test_room_tick 0.04 (1.0), pose:leg_guard 0.05 (1.0), pose:arms_and_log 0.06 (1.0), anim:pose_body 0.15 (1.0), after:capsule_hold 0.02 (1.0), after:weapon_spring_after_tick 0.05 (1.0)
[   25.448] [t14668] Perf find all (ms a frame, calls a frame): 0.098 ms, 0.54 calls in all: Willie_BP_C 0.024 (0.15), StaticMeshComponent 0.019 (0.04), Blood_BP_P4_C 0.011 (0.06), UI_Dialog_Widget_Fencer_FreeMode_C 0.011 (0.06), AI_BP_C 0.008 (0.06), RunningBlood_BP_C 0.007 (0.06), UI_WIN_C 0.005 (0.03), UI_NextFIght_C 0.003 (0.03), UI_DeathDoor_C 0.003 (0.03), UI_Lose_C 0.003 (0.03), BP_HalfSwor
[   25.448] [t14668] Perf: 72.0 fps (frame 13.9 ms mean, 14 worst) over 2 s; mod 0.58 ms a frame, tick 0.14 (1 calls), before tick 0.09 (473 calls), after tick 0.15 (473 calls), pose 0.15 (473 calls), fingers 0.01 (473 calls), feet 0.01 (473 calls), finger copy 0.02 (473 calls), body hit 0.00 (12 calls); config reads 100 a frame; log 0 lines a frame, 0.005 ms
[   25.448] [t14668] Perf game thread: 4.99 ms CPU a frame (36% busy)
[   25.480] [t14668] Pose: anchor (937, 496, 169) base yaw 140 (camera yaw 115), camera (997, 344, 214), head bone found, first person
[   25.505] [t14668] LookDot: Willie_BP_C_2147482053: his AI's own -0.97 -> from your head -0.97 (231 cm)
[   25.546] [t14668] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   25.549] [t14668] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 148, chest 126, hips 126 (chest -0 from hips)
[   25.549] [t14668] Pose: wrists: left twist 65 deg, bend 35 deg; right twist -10 deg, bend 15 deg (twist before the forearm's share)
[   25.549] [t14668] Pose: actor (945, 490, 86) heading 126, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (955, 537, 148) target (955, 537, 147), hand_r (896, 498, 121) target (896, 498, 121)
[   25.660] [t14668] Pose: right shoulder reaches 0%: 0.0 cm forward of where the chest has it; last frame's prediction off by 22.7 cm
[   25.810] [t14668] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   25.810] [t14668] AiSee: 25.81 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   25.811] [t14668] AiSee: 25.81 foe Willie_BP_C_2147482053: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 2 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging - stam
[   25.813] [t14668] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 154, chest 146, hips 146 (chest +0 from hips)
[   25.813] [t14668] Pose: wrists: left twist 52 deg, bend 30 deg; right twist -3 deg, bend 18 deg (twist before the forearm's share)
[   25.813] [t14668] Pose: actor (945, 490, 86) heading 146, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (936, 539, 142) target (936, 539, 142), hand_r (899, 478, 115) target (899, 478, 115)
[   25.864] [t14668] Script: 18 s: hsvr.expect room_moved = 0 nothing moved in 3 s (09:01:52.336 UTC)
[   25.866] [t14668] TestRoom: Shield_Buckler_3_C_2147481983 moved 33 cm since the mark, from (952, 468, 103) to (964, 499, 104)
```

### walk-trail__trail_a - FAIL (fresh run: passed 2 failed 1, result FAIL, 24 s, spawn 945 490, min fps 72)

Failed expects:
```
[   30.403] [t53328] EXPECT FAIL: lag_r < 12 (is 34.1991) - sword with the hand at the end of forward burst 1
```
40 log lines before the first failure:
```
[   29.907] [t53328] Pose: wrists: left twist -29 deg, bend 12 deg; right twist -51 deg, bend 11 deg (twist before the forearm's share)
[   29.907] [t53328] Pose: actor (964, 536, 86) heading 67, pelvis gap 6 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (996, 540, 92) target (996, 539, 92), hand_r (927, 543, 125) target (928, 547, 127)
[   29.918] [t53328] Knock sample: capsule 198 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 52 cm
[   29.973] [t53328] Knock sample: capsule 217 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 64 cm
[   30.029] [t53328] Knock sample: capsule 251 cm/s, stumble 0 cm, lean 4 deg, Fallen 0, moved 77 cm
[   30.084] [t53328] Knock sample: capsule 260 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 91 cm
[   30.113] [t53328] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 26.1, Climbing In Air 0.0
[   30.130] [t53328] View: anchor moved 3.6 cm this frame (capsule 3.6 cm)
[   30.140] [t53328] Knock sample: capsule 261 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 106 cm
[   30.170] [t53328] Body: spine pitch 3, chest yaw 106 (heading 67), hips 92 cm over the floor (0 down), knees 10 / 64 deg, heels 2 / 0, hips held up 0.0 / pulled down 0.0 cm, crouch back 0.0 cm, soles 7.2 / 7.0 cm under the ankles (ankles up 0.2 / 0.1), walking on B&S clips (B&S weight 0.00), left stepping right stepping, 2 steps; drawn vs sent worst 0.00 cm (foot_r) mean 0.00
[   30.171] [t53328] Pose: capsule velocity (101, 240, 0) mode 1, torso twist 0 deg asked; on screen: head -144, chest 106, hips 100 (chest +6 from hips)
[   30.171] [t53328] Pose: wrists: left twist -22 deg, bend 10 deg; right twist -33 deg, bend 15 deg (twist before the forearm's share)
[   30.171] [t53328] Pose: actor (988, 594, 86) heading 67, pelvis gap 8 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (1021, 594, 92) target (1021, 594, 92), hand_r (955, 611, 130) target (955, 611, 133)
[   30.194] [t53328] Vignette values: consciousness 100.0, wake up rate 1.00, temperature 1.45
[   30.194] [t53328] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): ArmRSta 0.10, Vignette_Hot 0.05
[   30.195] [t53328] Knock sample: capsule 256 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 120 cm
[   30.236] [t53328] Whoosh: right ModularWeaponBP_C_2147481782 (VR hand, B&S 300-1400 cm/s): whoosh point speed max 360 cm/s, intensity max 0.06, volume max 0.00, sliding 0/37 ticks
[   30.238] [t53328] Grip: left - mass 0.05 kg force 0 gap 0.3 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00; right spring mass 1.87 kg force 0 gap 0.3 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   30.238] [t53328] Grip: contacts: his bodies within 4 cm of the weapon axis: hand_r 0.5, 
[   30.238] [t53328] Grip: contacts: overlapping components: Head touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; Head touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sphere_C_1.
[   30.238] [t53328] Grip: right weapon at (962, 629, 139), hand at (960, 624, 133), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   30.238] [t53328] Grip: right joint stretch 4.4 cm (-1.1, -3.6, -2.3) world, (4.1, 0.8, 1.5) hand frame, hand anchor Pos2 (0.0, 0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 6, posed mesh is the joint's 1, hand bones apart 0.0]
[   30.238] [t53328] Grip: right turning error 0.0 deg
[   30.238] [t53328] Hold: right point held 4.4 cm and 2.6 deg behind the controller, hand force 7 N, torque 4.1 N m, dt 0.0140, stopped 1.9 cm, hand on weapon 1.00, contact miss 0.00 cm
[   30.238] [t53328] Grip: right bodies: hand body centre (-7.3, -0.0, 0.0) in the hand bone's frame, weapon body centre (-0.0, -0.0, 17.2) in its frame
[   30.241] [t53328] Hold: right drawn hand 0.6 cm / 0 deg from its grip on ModularWeaponBP_C_2147481782; item 2.4 cm from your controller
[   30.251] [t53328] Knock sample: capsule 255 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 135 cm
[   30.251] [t53328] Turn: view straight ahead 140, body 67 (-73 from it), crouch 0 cm
[   30.252] [t53328] Hold: hand targets carried to this frame: left mean 1.87 max 3.62 cm, right mean 1.87 max 3.62 cm (capsule)
[   30.264] [t53328] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   30.267] [t53328] Pose: left shoulder reaches 17%: 2.0 cm forward of where the chest has it; last frame's prediction off by 3.6 cm
[   30.282] [t53328] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/-0/-0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/-0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> -0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 
[   30.293] [t53328] Hold: right ModularWeaponBP_C_2147481782 (flat arm, one hand on its grip): grip 4.5 cm / 4 deg off (0 past the wrist's limit); pull 996 N/m, 87 N s/m (cap 4990 N), turn 21.7 N m/rad, 1.56 N m s/rad (cap 7.9 N m: its weight about the grip 0.9 of his 18.0, the heavy-weapon cut x0.41 on the rest; 0% into the wrist's edge); carried 5 N, 1.9 N m | pull along the joint's X/Y/Z 908/1
[   30.306] [t53328] Knock sample: capsule 261 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 149 cm
[   30.362] [t53328] Knock sample: capsule 256 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 164 cm
[   30.363] [t53328] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 26.1, Climbing In Air 0.0
[   30.363] [t53328] AiSee: 30.36 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 11 gripL 0 massR 1.26 lenR 90.01 lenL 0 combat 0 tip  (959,649,230) 416 cm/s
[   30.363] [t53328] AiSee: 30.36 foe Willie_BP_C_2147482025: tip->chest 320 cm closing -316 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.04194 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 1 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage
[   30.393] [t53328] View: anchor moved 3.6 cm this frame (capsule 3.6 cm)
[   30.403] [t53328] Script: 23 s: hsvr.expect lag_r < 12 sword with the hand at the end of forward burst 1 (09:08:32.901 UTC)
```

### walk-trail__trail_b_no_follow - FAIL (fresh run: passed 2 failed 1, result FAIL, 24 s, spawn 433 708, min fps 72)

Failed expects:
```
[   30.458] [t18364] EXPECT FAIL: lag_r < 12 (is 26.183) - sword with the hand at the end of forward burst 1
```
40 log lines before the first failure:
```
[   30.056] [t18364] Knock sample: capsule 239 cm/s, stumble 0 cm, lean 4 deg, Fallen 0, moved 70 cm
[   30.111] [t18364] Knock sample: capsule 254 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 84 cm
[   30.167] [t18364] Knock sample: capsule 263 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 99 cm
[   30.170] [t18364] Pose: capsule velocity (68, -251, 0) mode 1, torso twist 0 deg asked; on screen: head 76, chest -36, hips -42 (chest +6 from hips)
[   30.170] [t18364] Pose: wrists: left twist -22 deg, bend 10 deg; right twist -36 deg, bend 15 deg (twist before the forearm's share)
[   30.170] [t18364] Pose: actor (459, 613, 86) heading -75, pelvis gap 8 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (433, 593, 92) target (433, 593, 92), hand_r (495, 621, 130) target (495, 621, 131)
[   30.171] [t18364] View: anchor moved 3.6 cm this frame (capsule 3.6 cm)
[   30.195] [t18364] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 26.1, Climbing In Air 0.0
[   30.197] [t18364] Body: spine pitch 3, chest yaw -36 (heading -75), hips 92 cm over the floor (0 down), knees 10 / 54 deg, heels 3 / 0, hips held up 0.0 / pulled down 0.0 cm, crouch back 0.1 cm, soles 7.0 / 6.9 cm under the ankles (ankles up 0.1 / 0.0), walking on B&S clips (B&S weight 0.00), left stepping right stepping, 2 steps; drawn vs sent worst 0.00 cm (foot_r) mean 0.00
[   30.223] [t18364] Knock sample: capsule 264 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 113 cm
[   30.236] [t18364] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   30.278] [t18364] Knock sample: capsule 266 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 127 cm
[   30.306] [t18364] Whoosh: right ModularWeaponBP_C_2147481699 (VR hand, B&S 300-1400 cm/s): whoosh point speed max 355 cm/s, intensity max 0.05, volume max 0.00, sliding 0/37 ticks
[   30.307] [t18364] Grip: left - mass 0.05 kg force 0 gap 0.5 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00; right spring mass 1.87 kg force 0 gap 1.5 cm slip 0.00, weapon 7 cm from hand, simulating 1, scale 1.00
[   30.307] [t18364] Grip: contacts: his bodies within 4 cm of the weapon axis: lowerarm_r 3.9, hand_r 0.6, 
[   30.307] [t18364] Grip: contacts: overlapping components: Head touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; Head touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sphere_C_1.
[   30.307] [t18364] Grip: right weapon at (506, 584, 140), hand at (505, 589, 136), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   30.307] [t18364] Grip: right joint stretch 4.6 cm (-1.4, 3.7, -2.3) world, (4.2, 0.7, 1.8) hand frame, hand anchor Pos2 (0.0, 0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 6, posed mesh is the joint's 1, hand bones apart 0.0]
[   30.307] [t18364] Grip: right turning error 4.3 deg
[   30.307] [t18364] Hold: right point held 4.6 cm and 5.3 deg behind the controller, hand force 6 N, torque 5.2 N m, dt 0.0140, stopped 1.8 cm, hand on weapon 0.37, contact miss 0.00 cm
[   30.307] [t18364] Grip: right bodies: hand body centre (-7.3, 0.0, -0.0) in the hand bone's frame, weapon body centre (-0.0, -0.0, 17.2) in its frame
[   30.309] [t18364] Pose: left shoulder reaches 17%: 2.0 cm forward of where the chest has it; last frame's prediction off by 3.6 cm
[   30.334] [t18364] Knock sample: capsule 258 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 142 cm
[   30.334] [t18364] Turn: view straight ahead 0, body -75 (-75 from it), crouch 0 cm
[   30.335] [t18364] Hold: right ModularWeaponBP_C_2147481699 (flat arm, one hand on its grip): grip 4.5 cm / 4 deg off (0 past the wrist's limit); pull 1007 N/m, 88 N s/m (cap 4990 N), turn 21.7 N m/rad, 1.55 N m s/rad (cap 7.8 N m: its weight about the grip 0.9 of his 18.0, the heavy-weapon cut x0.41 on the rest; 0% into the wrist's edge); carried 6 N, 2.7 N m | pull along the joint's X/Y/Z 876/
[   30.349] [t18364] Hold: hand targets carried to this frame: left mean 1.99 max 3.62 cm, right mean 1.99 max 3.62 cm (capsule)
[   30.352] [t18364] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/0/-0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> -0/4/0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> 0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 27
[   30.389] [t18364] Knock sample: capsule 262 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 156 cm
[   30.418] [t18364] AiSee: 30.42 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 1 RactR 0 downR 0 gripR 11 gripL 0 massR 1.26 lenR 90.01 lenL 0 combat 0 tip  (521,572,231) 450 cm/s
[   30.418] [t18364] AiSee: 30.42 foe Willie_BP_C_2147481939: tip->chest 352 cm closing -357 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.007993 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 0 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stag
[   30.421] [t18364] Pose: capsule velocity (68, -251, 0) mode 1, torso twist 0 deg asked; on screen: head 78, chest -34, hips -46 (chest +13 from hips)
[   30.421] [t18364] Pose: wrists: left twist -20 deg, bend 10 deg; right twist -40 deg, bend 17 deg (twist before the forearm's share)
[   30.421] [t18364] Pose: actor (476, 550, 86) heading -75, pelvis gap 9 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (450, 530, 92) target (450, 529, 92), hand_r (516, 558, 138) target (517, 558, 138)
[   30.422] [t18364] View: anchor moved 3.6 cm this frame (capsule 3.6 cm)
[   30.445] [t18364] Knock sample: capsule 255 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 171 cm
[   30.446] [t18364] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 26.1, Climbing In Air 0.0
[   30.448] [t18364] Body: spine pitch 4, chest yaw -32 (heading -75), hips 93 cm over the floor (0 down), knees 10 / 72 deg, heels 1 / 0, hips held up 0.0 / pulled down 0.0 cm, crouch back 0.3 cm, soles 7.2 / 7.2 cm under the ankles (ankles up 0.3 / 0.3), walking on B&S clips (B&S weight 0.00), left stepping right stepping, 2 steps; drawn vs sent worst 0.00 cm (foot_r) mean 0.00
[   30.449] [t18364] Pose: anchor (487, 543, 169) base yaw 0 (camera yaw -75), camera (467, 713, 211), head bone found, first person
[   30.458] [t18364] Body: actor (477, 543, 86) pelvis (471, 551, 93) head (475, 548, 157) hand_l (452, 522, 92) hand_r (520, 551, 138) | head above actor 71 cm, physics pelvis 0
[   30.458] [t18364] Script: 23 s: hsvr.expect lag_r < 12 sword with the hand at the end of forward burst 1 (09:09:16.739 UTC)
```

### walk-trail__trail_c_no_self - FAIL (fresh run: passed 2 failed 1, result FAIL, 24 s, spawn 482 958, min fps 72)

Failed expects:
```
[   30.458] [t44472] EXPECT FAIL: lag_r < 12 (is 33.9382) - sword with the hand at the end of forward burst 1
```
40 log lines before the first failure:
```
[   29.961] [t44472] Foot hit: your foot_r by StaticMeshActor_260.StaticMeshComponent0 (None), impulse 174 at z 0.0 (bone z 7.9, kinematic, body speed 115 cm/s; solver: planted, lift 0.0, floor 7.9, crouch 0)
[   30.015] [t44472] Knock sample: capsule 216 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 61 cm
[   30.070] [t44472] Knock sample: capsule 235 cm/s, stumble 0 cm, lean 4 deg, Fallen 0, moved 74 cm
[   30.101] [t44472] Pose: capsule velocity (-97, -230, 0) mode 1, torso twist 0 deg asked; on screen: head 36, chest -76, hips -82 (chest +6 from hips)
[   30.101] [t44472] Pose: wrists: left twist -22 deg, bend 11 deg; right twist -38 deg, bend 14 deg (twist before the forearm's share)
[   30.101] [t44472] Pose: actor (450, 884, 86) heading -113, pelvis gap 8 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (418, 885, 90) target (418, 885, 90), hand_r (484, 867, 125) target (484, 868, 128)
[   30.126] [t44472] Knock sample: capsule 271 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 88 cm
[   30.154] [t44472] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 26.1, Climbing In Air 0.0
[   30.181] [t44472] Knock sample: capsule 259 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 102 cm
[   30.185] [t44472] View: anchor moved 3.6 cm this frame (capsule 3.6 cm)
[   30.211] [t44472] Body: spine pitch 3, chest yaw -74 (heading -113), hips 92 cm over the floor (0 down), knees 10 / 59 deg, heels 2 / 0, hips held up 0.0 / pulled down 0.0 cm, crouch back 0.1 cm, soles 7.1 / 7.0 cm under the ankles (ankles up 0.2 / 0.1), walking on B&S clips (B&S weight 0.00), left stepping right stepping, 2 steps; drawn vs sent worst 0.00 cm (spine_05) mean 0.00
[   30.222] [t44472] Vignette values: consciousness 100.0, wake up rate 1.00, temperature 1.48
[   30.222] [t44472] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): ArmRSta 0.10, Vignette_Hot 0.05
[   30.237] [t44472] Knock sample: capsule 262 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 117 cm
[   30.292] [t44472] Knock sample: capsule 254 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 131 cm
[   30.293] [t44472] Turn: view straight ahead -40, body -113 (-73 from it), crouch 0 cm
[   30.293] [t44472] Hold: hand targets carried to this frame: left mean 1.80 max 3.62 cm, right mean 1.80 max 3.62 cm (capsule)
[   30.305] [t44472] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   30.306] [t44472] Whoosh: right ModularWeaponBP_C_2147481690 (VR hand, B&S 300-1400 cm/s): whoosh point speed max 361 cm/s, intensity max 0.06, volume max 0.00, sliding 0/37 ticks
[   30.307] [t44472] Hold: right ModularWeaponBP_C_2147481690 (flat arm, one hand on its grip): grip 4.5 cm / 4 deg off (0 past the wrist's limit); pull 1002 N/m, 87 N s/m (cap 4990 N), turn 21.7 N m/rad, 1.56 N m s/rad (cap 7.9 N m: its weight about the grip 1.0 of his 18.0, the heavy-weapon cut x0.41 on the rest; 0% into the wrist's edge); carried 6 N, 3.6 N m | pull along the joint's X/Y/Z 907/
[   30.307] [t44472] Grip: left - mass 0.05 kg force 0 gap 0.3 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00; right spring mass 1.87 kg force 0 gap 0.4 cm slip 0.00, weapon 8 cm from hand, simulating 1, scale 1.00
[   30.307] [t44472] Grip: contacts: his bodies within 4 cm of the weapon axis: hand_r 0.5, 
[   30.307] [t44472] Grip: contacts: overlapping components: Head touches BoxComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Box_C_3.Box; Head touches SphereComponent /Game/Maps/Lighting/Arena_Cellar_Map_Lighting_LevelInstance_1.Arena_Cellar_Map_Lighting:PersistentLevel.BP_LightDetectionCollider_Sphere_C_1.
[   30.307] [t44472] Grip: right weapon at (463, 816, 139), hand at (465, 820, 133), visible 1, joint between BaseMesh:None CharacterMesh0:hand_r 
[   30.307] [t44472] Grip: right joint stretch 4.5 cm (1.1, 3.7, -2.3) world, (4.1, 0.9, 1.6) hand frame, hand anchor Pos2 (0.0, 0.0, 0.0) [spring -1, k x1, gravity -1, collision -1, target (0, 0, 0), broken 0, arm ignored 20, posed mesh is the joint's 1, hand bones apart 0.0]
[   30.307] [t44472] Grip: right turning error 0.0 deg
[   30.307] [t44472] Hold: right point held 4.5 cm and 3.8 deg behind the controller, hand force 6 N, torque 3.6 N m, dt 0.0137, stopped 1.8 cm, hand on weapon 1.00, contact miss 0.00 cm
[   30.307] [t44472] Grip: right bodies: hand body centre (-7.3, -0.0, -0.0) in the hand bone's frame, weapon body centre (-0.0, -0.0, 17.2) in its frame
[   30.323] [t44472] Pose: left shoulder reaches 17%: 2.0 cm forward of where the chest has it; last frame's prediction off by 3.6 cm
[   30.324] [t44472] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/0/0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/-0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> -0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 27
[   30.348] [t44472] Knock sample: capsule 261 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 146 cm
[   30.351] [t44472] Hold: right drawn hand 0.6 cm / 2 deg from its grip on ModularWeaponBP_C_2147481690; item 2.1 cm from your controller
[   30.365] [t44472] Pose: capsule velocity (-102, -240, 0) mode 1, torso twist 0 deg asked; on screen: head 37, chest -74, hips -83 (chest +10 from hips)
[   30.365] [t44472] Pose: wrists: left twist -22 deg, bend 10 deg; right twist -34 deg, bend 17 deg (twist before the forearm's share)
[   30.365] [t44472] Pose: actor (423, 821, 86) heading -113, pelvis gap 9 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (391, 821, 92) target (391, 821, 92), hand_r (458, 803, 135) target (459, 803, 138)
[   30.374] [t44472] Body: actor (423, 821, 86) pelvis (424, 830, 93) head (425, 826, 157) hand_l (391, 821, 92) hand_r (459, 803, 136) | head above actor 71 cm, physics pelvis 0
[   30.403] [t44472] Knock sample: capsule 260 cm/s, stumble 0 cm, lean 3 deg, Fallen 0, moved 160 cm
[   30.404] [t44472] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 26.1, Climbing In Air 0.0
[   30.435] [t44472] View: anchor moved 3.6 cm this frame (capsule 3.6 cm)
[   30.458] [t44472] Script: 23 s: hsvr.expect lag_r < 12 sword with the hand at the end of forward burst 1 (09:10:01.480 UTC)
```

### neck-grab__quick_strong - FAIL (fresh run: passed 4 failed 2, result FAIL, 18 s, spawn 433 708, min fps 70.7)

WAIT TIMEOUT:
```
[   27.887] [t47372] WAIT TIMEOUT: grabbed_r = 1 (is 0) after 2.00 s - his head is held (right)
[   29.887] [t47372] WAIT TIMEOUT: grabbed_l = 1 (is 0) after 2.00 s - his head is held (left)
```
40 log lines before the first failure:
```
[   27.542] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.2 -> 74.2, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.544] [t47372] Pose: anchor (406, 721, 169) base yaw 0 (camera yaw 8), camera (255, 724, 214), head bone found, first person
[   27.553] [t47372] Perf inside (ms a frame, calls a frame): tick:watch_input 0.06 (1.0), tick:grab_button 0.07 (1.0), tick:test_room_tick 0.04 (1.0), pose:leg_guard 0.06 (1.0), pose:arms_and_log 0.07 (1.0), anim:pose_body 0.16 (1.0), after:capsule_hold 0.02 (1.0), after:weapon_spring_after_tick 0.11 (1.0), after:elbow_tick 0.02 (1.0)
[   27.553] [t47372] Perf find all (ms a frame, calls a frame): 0.118 ms, 0.63 calls in all: Willie_BP_C 0.033 (0.20), StaticMeshComponent 0.020 (0.04), UI_Dialog_Widget_Fencer_FreeMode_C 0.012 (0.06), Blood_BP_P4_C 0.011 (0.06), AI_BP_C 0.008 (0.06), RunningBlood_BP_C 0.008 (0.06), UI_WIN_C 0.006 (0.03), UI_NextFIght_C 0.004 (0.03), UI_Lose_C 0.004 (0.03), UI_DeathDoor_C 0.004 (0.03), BP_HalfSwor
[   27.553] [t47372] Perf: 70.7 fps (frame 14.1 ms mean, 50 worst) over 2 s; mod 0.78 ms a frame, tick 0.23 (1 calls), before tick 0.10 (553 calls), after tick 0.23 (553 calls), pose 0.17 (553 calls), fingers 0.01 (553 calls), feet 0.01 (553 calls), finger copy 0.02 (553 calls), body hit 0.01 (29 calls), weapon hit 0.00 (3 calls), weapon hit post 0.00 (3 calls); config reads 105 a frame; log 5 lin
[   27.553] [t47372] Perf game thread: 5.39 ms CPU a frame (38% busy)
[   27.555] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.2 -> 74.2, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.569] [t47372] LookDot: Willie_BP_C_2147482006: his AI's own -0.90 -> from your head -0.90 (468 cm)
[   27.569] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.2 -> 74.2, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.583] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.2 -> 74.2, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.597] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.2 -> 74.2, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.599] [t47372] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 46, chest 8, hips 8 (chest +0 from hips)
[   27.599] [t47372] Pose: wrists: left twist 5 deg, bend 26 deg; right twist -12 deg, bend 35 deg (twist before the forearm's share)
[   27.599] [t47372] Pose: actor (396, 721, 86) heading 8, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (479, 693, 146) target (479, 693, 146), hand_r (453, 720, 146) target (453, 720, 146)
[   27.611] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.2 -> 74.2, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.624] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.2 -> 74.2, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.639] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.2 -> 74.1, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.651] [t47372] Controllers: not read yet (headset session not running, or no action set)
[   27.652] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.1 -> 74.1, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.666] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.1 -> 74.1, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.680] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.1 -> 74.1, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.694] [t47372] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.9, Pain Stumble Delayed 1.1, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   27.694] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.1 -> 74.1, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.708] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.1 -> 74.1, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.722] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.1 -> 74.1, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.735] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.1 -> 74.0, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.749] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.0 -> 74.0, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.763] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.0 -> 74.0, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.777] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.0 -> 74.0, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.791] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.0 -> 74.0, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.805] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.0 -> 74.0, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.818] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.0 -> 74.0, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.833] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.0 -> 74.0, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.847] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 74.0 -> 73.9, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.860] [t47372] TestRoom: respawn: the game put up its win screen; taken down (time, Rounds Won, Match Won and Enemy Count put back)
[   27.861] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 73.9 -> 73.9, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
[   27.863] [t47372] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 50, chest 8, hips 8 (chest +0 from hips)
[   27.863] [t47372] Pose: wrists: left twist 5 deg, bend 26 deg; right twist -12 deg, bend 35 deg (twist before the forearm's share)
[   27.863] [t47372] Pose: actor (396, 721, 86) heading 8, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (479, 693, 146) target (479, 693, 146), hand_r (453, 720, 146) target (453, 720, 146)
[   27.874] [t47372] Body hit: Willie_BP_C_2147482006 last hit impulse 0, health 73.9 -> 73.9, consciousness 0 -> 0, hit by limbs 0, by BP_Weapon_Tool_Hammer_B_C_2147481939.BaseMesh
```

## LEAK (failed shared, passed fresh)

### pavise-bash__bash_heavy_r - LEAK (shared run: passed 15 failed 1, result FAIL, 23 s, spawn 722 442, min fps 72)

Failed expects:
```
[   34.034] [t41052] EXPECT FAIL: held_r = 0 (is 1) - the right hand stays free (strapped on)
```
40 log lines before the first failure:
```
[   33.801] [t41052] Hold: right drawn hand 16.2 cm / 0 deg from its grip on Weapon_Fists_C_2147481572; item 22.8 cm from your controller
[   33.811] [t41052] Blocker: right hold stopped 16.2 cm (trails 18.3); along the weapon: BP_LightDetectionCollider_Box_C_3.Box c1 @0-0 cm r14=0; BP_LightDetectionCollider_Sphere_C_1.Sphere c1 @0-0 cm r14=0; BP_LightDetectionCollider_Sphere_C_7.Sphere c1 @0-0 cm r14=0; AI_BP_C_2147481909.Sphere c1 @0-0 cm r14=0; AI_BP_C_2147481899.Sphere c1 @0-0 cm r14=0; OWN.Threat Detector c1 @0-0 cm r14=0; OWN.
[   33.811] [t41052] Blocker: right joint drive X 5162.72/516.272/513981 (pos 1 vel 1), Y 7652.46/765.246/513981 (1 1), Z 3258.86/325.886/513981 (1 1) stiffness/damping/max force; limit 40 cm (motions 1 1 1); item 162 cm/s, simulating 1; sphere 0.0 cm from the hold's target
[   33.811] [t41052] Fist trace 0.054 s: right weapon Weapon_Fists_C_2147481572, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 82
[   33.825] [t41052] Fist trace 0.067 s: right weapon Weapon_Fists_C_2147481572, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 82
[   33.839] [t41052] Helmet pairs: right hand: 7 made, weapon [BaseMesh, SubModule 2 Mesh, Pommel, Guard, Head, Grip, Sub Module 1 Mesh] x his helmet [CM_Helmet]
[   33.839] [t41052] Fist trace 0.081 s: right weapon Weapon_Fists_C_2147481572, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 82
[   33.853] [t41052] Vignette values: consciousness 82.1, wake up rate 1.00, temperature 1.10
[   33.853] [t41052] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.18, Vignette_Hot 0.01
[   33.853] [t41052] Fist trace 0.095 s: right weapon Weapon_Fists_C_2147481572, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 82
[   33.867] [t41052] Fist trace 0.109 s: right weapon Weapon_Fists_C_2147481572, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 82
[   33.881] [t41052] Fist trace 0.123 s: right weapon Weapon_Fists_C_2147481572, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 82
[   33.895] [t41052] Fist trace 0.137 s: right weapon Weapon_Fists_C_2147481572, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 82
[   33.908] [t41052] Fist trace 0.151 s: right weapon Weapon_Fists_C_2147481572, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 82
[   33.922] [t41052] Fist trace 0.164 s: right weapon Weapon_Fists_C_2147481572, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 82
[   33.924] [t41052] AiSee: 33.92 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0.02647 lenR 0 lenL 0 combat 0 tip  (686,509,146) 59 cm/s
[   33.924] [t41052] AiSee: 33.92 foe Willie_BP_C_2147481932: tip->chest 228 cm closing -58 cm/s parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.07222 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 1 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 2 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 
[   33.936] [t41052] Fist trace 0.178 s: right weapon Weapon_Fists_C_2147481572, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 82
[   33.936] [t41052] Script: 26 s: hsvr.expect foe_cons >= 0 (record) his consciousness after three punches (07:50:16.026 UTC)
[   33.937] [t41052] EXPECT PASS: foe_cons >= 0 (is 70.0671) - (record) his consciousness after three punches
[   33.937] [t41052] Script: 26 s: hsvr.expect foe_health >= 0 (record) his health after (07:50:16.026 UTC)
[   33.937] [t41052] EXPECT PASS: foe_health >= 0 (is 94.7202) - (record) his health after
[   33.937] [t41052] Script: 26 s: hsvr.expect stamina >= 0 (record) your stamina after (07:50:16.026 UTC)
[   33.937] [t41052] EXPECT PASS: stamina >= 0 (is 100) - (record) your stamina after
[   33.950] [t41052] Fist trace 0.192 s: right weapon Weapon_Fists_C_2147481572, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 82
[   33.964] [t41052] Fist trace 0.206 s: right weapon Weapon_Fists_C_2147481572, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 82
[   33.978] [t41052] Fist trace 0.220 s: right weapon Weapon_Fists_C_2147481572, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 82
[   33.992] [t41052] Fist trace 0.234 s: right weapon Weapon_Fists_C_2147481572, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 82
[   33.996] [t41052] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head 154, chest 98, hips 98 (chest +0 from hips)
[   33.996] [t41052] Pose: wrists: left twist 63 deg, bend 34 deg; right twist -59 deg, bend 42 deg (twist before the forearm's share)
[   33.996] [t41052] Pose: actor (716, 485, 88) heading 98, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (747, 523, 151) target (746, 522, 151), hand_r (683, 499, 146) target (683, 496, 146)
[   34.006] [t41052] Fist trace 0.248 s: right weapon Weapon_Fists_C_2147481572, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 82
[   34.007] [t41052] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 88.2, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   34.020] [t41052] Fist trace 0.262 s: right weapon Weapon_Fists_C_2147481572, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 82
[   34.033] [t41052] Fist trace 0.276 s: right weapon Weapon_Fists_C_2147481572, Fist Spawned 1, Grabbed 0, Grab Target Found 0, Hand Active 0, GripType_Current 0, Free Fall Rate 0.00, Consciousness 82
[   34.033] [t41052] Script: 27 s: hsvr.expect foe_dist < 300 (record) distance after three punches (07:50:16.123 UTC)
[   34.034] [t41052] EXPECT PASS: foe_dist < 300 (is 258.894) - (record) distance after three punches
[   34.034] [t41052] Script: 27 s: hsvr.expect mount_off_r < 8 the pavise still in its place on the forearm (07:50:16.123 UTC)
[   34.034] [t41052] EXPECT PASS: mount_off_r < 8 (is 3.2027) - the pavise still in its place on the forearm
[   34.034] [t41052] Script: 27 s: hsvr.expect held_r = 0 the right hand stays free (strapped on) (07:50:16.123 UTC)
```

### e3ufm3__book_weapons - LEAK (shared run: passed 8 failed 2, result FAIL, 20 s, spawn 482 958, min fps 72)

Failed expects:
```
[   22.516] [t05616] EXPECT FAIL: room_jug_z > 50 (is 16.5462) - water jug made and standing on a table
[   31.129] [t05616] EXPECT FAIL: room_on_tables >= 10 (is 9) - tables filled
```
40 log lines before the first failure:
```
[   21.977] [t05616] Pose: actor (482, 958, 86) heading -113, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (435, 939, 132) target (435, 939, 132), hand_r (504, 920, 111) target (504, 920, 111)
[   22.002] [t05616] Script: 14 s: hsvr.wait room_ready = 1 6 0 room revealed (09:02:25.724 UTC)
[   22.015] [t05616] WAIT OK: room_ready = 1 (is 1) after 0.02 s - room revealed
[   22.127] [t05616] Script: 15 s: hsvr.book_click 0 1 1 (09:02:25.849 UTC)
[   22.127] [t05616] TestRoom: book: test click, weapon book line 1 (<     Tier: Random     >), u 1.00
[   22.127] [t05616] TestRoom: book: weapon tier Beggar
[   22.168] [t05616] Script: 15 s: hsvr.book_click 0 11 (09:02:25.890 UTC)
[   22.168] [t05616] TestRoom: book: test click, weapon book line 11 (Water jug), u 0.00
[   22.171] [t05616] TestRoom: BP_Weapon_Consumable_Bottle_Water_C_2147481774 laid down: surface z 2.7 (7 of 7 traces), moved -32.3 cm
[   22.171] [t05616] TestRoom: book: water jug -> BP_Weapon_Consumable_Bottle_Water_C_2147481774 on the floor (the tables are full); its up axis z 1.00, 1.00 full
[   22.172] [t05616] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   22.210] [t05616] Script: 15 s: hsvr.book_click 0 2 (09:02:25.932 UTC)
[   22.210] [t05616] TestRoom: book: test click, weapon book line 2 (Sword), u 0.00
[   22.211] [t05616] Feet: ground trace looked through BP_Weapon_Consumable_Bottle_Water_C_2147481774 at z 22 (41 cm below the hips)
[   22.212] [t05616] TestRoom: sword 1H: the game has none at tier 0
[   22.212] [t05616] TestRoom: sword 1H: the game has none at tier 1
[   22.215] [t05616] TestRoom: sword 1H (tier 2) made at (960, 1300, 34): ModularWeaponBP_C (ModularWeaponBP_C_2147481760)
[   22.215] [t05616] TestRoom: ModularWeaponBP_C_2147481760 laid down: surface z 3.9 (7 of 7 traces), moved -14.0 cm
[   22.216] [t05616] TestRoom: book: sword 1H (Beggar) -> ModularWeaponBP_C_2147481760 on the floor (the tables are full)
[   22.241] [t05616] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -93, chest -113, hips -113 (chest +0 from hips)
[   22.241] [t05616] Pose: wrists: left twist 14 deg, bend 16 deg; right twist -5 deg, bend 20 deg (twist before the forearm's share)
[   22.241] [t05616] Pose: actor (482, 958, 86) heading -113, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (435, 940, 124) target (435, 940, 124), hand_r (506, 924, 112) target (506, 924, 112)
[   22.279] [t05616] Vignette values: consciousness 98.3, wake up rate 1.00, temperature 1.38
[   22.279] [t05616] Vignette values: the game's blackout 0.00, knocked out 0.00 (layer hidden) -> dark 0.00 straight ahead, 0.00 at 27 deg, 0.00 at 30, 0.00 at 50 (cap 0.85); the game's HUD layers showing (alpha): Vignette 0.02, Vignette_Hot 0.04
[   22.294] [t05616] Turn: view straight ahead -40, body -113 (-73 from it), crouch 0 cm
[   22.298] [t05616] Pose: left hand re-aimed from this frame's shoulder: it had moved 0.01 cm since the solve; hand now 0.00 cm off its target
[   22.298] [t05616] Fingers left (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/0/0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> -0/15/6 deg, spread 4->1, tip 19.6 cm from hand, palmward 5.5->0.6; ring 0.15: 27/
[   22.298] [t05616] Fingers right (splay 0.44): axes vs knuckles: along 0.99, thumb side 0.97, palm 0.98; thumb -0.50: -28/22/10 -> -41/-0/0 deg, spread 42->45, tip 13.3 cm from hand, palmward 4.6->1.4; index 0.05: 22/15/13 -> 0/4/0 deg, spread 7->5, tip 19.1 cm from hand, palmward 4.5->-0.2; middle 0.15: 29/21/10 -> 0/15/6 deg, spread 4->1, tip 19.5 cm from hand, palmward 5.5->0.6; ring 0.15: 27
[   22.307] [t05616] Fingers shown: left curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 16.0, middle 16.6, ring 15.8, pinky 14.3 cm (four-finger mean 15.7)
[   22.307] [t05616] Fingers shown: right curls -0.50/0.05/0.15/0.15/0.15; _03 from the hand bone: thumb 10.4, index 15.9, middle 16.5, ring 15.8, pinky 14.3 cm (four-finger mean 15.6)
[   22.308] [t05616] Hold: hand targets carried to this frame: left mean 0.00 max 0.00 cm, right mean 0.00 max 0.00 cm (capsule)
[   22.309] [t05616] AiSee: 22.31 you: AV (0,0,0) AV0 (0,0,0) ASS 0 thrR 0 thrL 0 stance 0 RactR 0 downR 0 gripR 0 gripL 0 massR 0 lenR 0 lenL 0 combat 0 tip none (0,0,0) 0 cm/s
[   22.309] [t05616] AiSee: 22.31 foe Willie_BP_C_2147482016: parryR 0 parryL 0 rateR 0 rateL 0 thLocR (0,0,0) immed 0 danger 0 AV (0,0,0) AV0 (0,0,0) dodging 0 skill 0.003073 actR 0 actL 0 gripL 0 stanceF 0 bobW 0 lean 1 | AI: DED 1 level 0 threat 0 immed 0 dir (0,0,0) vel (0,0,0) boxes 1 threatened 0 intent 0 mode 2 range 0 fear 0 defend 0 retreat 0 seq 0 stage 0 dist 1e+04 reach 0 bob 0 dodging
[   22.434] [t05616] Capsule: the game moved it sideways up to 0.0 cm in a tick (put back), height 86.4, step offset taken out up to 0.0, climbs undone 0, rises back to standing kept 0, Pain Stumble Immediate 0.0, Pain Stumble Delayed 0.0, Stumble Direction 0.0, Dodge Vector 0.0, Capsule Max Dislocation 10.0, Climbing In Air 0.0
[   22.460] [t05616] Body: actor (482, 958, 86) pelvis (482, 958, 96) head (482, 959, 160) hand_l (436, 942, 119) hand_r (507, 926, 115) | head above actor 74 cm, physics pelvis 0
[   22.478] [t05616] Pose: anchor (489, 952, 169) base yaw -40 (camera yaw -113), camera (574, 1087, 214), head bone found, first person
[   22.505] [t05616] Pose: capsule velocity (0, 0, 0) mode 1, torso twist 0 deg asked; on screen: head -89, chest -113, hips -113 (chest +0 from hips)
[   22.505] [t05616] Pose: wrists: left twist 6 deg, bend 16 deg; right twist -11 deg, bend 16 deg (twist before the forearm's share)
[   22.505] [t05616] Pose: actor (482, 958, 86) heading -113, pelvis gap 0 cm, room moved (0, 0) this frame (0.0, 0.0), head not tracked, hands fake/fake, hand_l (436, 942, 118) target (436, 942, 117), hand_r (507, 927, 116) target (507, 927, 116)
[   22.515] [t05616] Script: 15 s: hsvr.expect room_jug_z > 50 water jug made and standing on a table (09:02:26.238 UTC)
```

## Only SLOW

none

## Record-only cases (all expects are (record))

- stab-back__stuck_pull_fast_1 (shared): still holding the sword=1; the foe from him, cm=42.3467
- stab-back__stuck_pull_1 (shared): still holding the sword=1; the foe from him, cm=27.9079
- stab-back__stuck_pull_frozen_1 (shared): still holding the sword=1; the foe from him, cm=102.524
- fps__mod_cost (shared): 
- stamina-aim__s1_min (shared): his Muscle Rate=-0.999866; his Mass Scale=0.750034; bar at rest before=100; Aim Swing Speed: bar at rest before=0; bar after 2 s of fast cuts=94.7836; Aim Swing Speed: bar after 2 s of fast cuts=74.7355; bar after 4 s of fast cuts=76.8083; Aim Swing Speed: bar after 4 s of fast cuts=75; bar after 6 s of fast cuts=58.3904; Aim Swing Speed: bar after 6 s of fast cuts=74.3885; bar after 8 s of fast cuts=47.5259; Aim Swing Speed: bar after 8 s of fast cuts=73.1872; bar after 10 s of fast cuts=37.8781; Aim Swing Speed: bar after 10 s of fast cuts=75; bar after 12 s of fast cuts=43.2162; Aim Swing Speed: bar after 12 s of fast cuts=74.9999; bar after 14 s of fast cuts=48.5575; Aim Swing Speed: bar after 14 s of fast cuts=71.7299; bar after 16 s of fast cuts=53.0265; Aim Swing Speed: bar after 16 s of fast cuts=73.2619; bar after 18 s of fast cuts=55.7753; Aim Swing Speed: bar after 18 s of fast cuts=74.4019; bar after 20 s of fast cuts=58.0996; Aim Swing Speed: bar after 20 s of fast cuts=74.9999; bar after 2 s still=96.059; Aim Swing Speed: bar after 2 s still=0; bar after 4 s still=100; Aim Swing Speed: bar after 4 s still=0; bar after 6 s still=100; Aim Swing Speed: bar after 6 s still=0; bar after 8 s still=100; Aim Swing Speed: bar after 8 s still=0; bar after 10 s still=100; Aim Swing Speed: bar after 10 s still=0; bar after 2 s of wrist rolls=100; Aim Swing Speed: bar after 2 s of wrist rolls=0; bar after 4 s of wrist rolls=100; Aim Swing Speed: bar after 4 s of wrist rolls=0; bar after 6 s of wrist rolls=100; Aim Swing Speed: bar after 6 s of wrist rolls=0; bar after 8 s of wrist rolls=100; Aim Swing Speed: bar after 8 s of wrist rolls=0; bar after 10 s of wrist rolls=100; Aim Swing Speed: bar after 10 s of wrist rolls=0; still holding=1
- stamina-aim__p0_min (shared): his Muscle Rate=-0.999847; his Mass Scale=0.750038; bar at rest before=100; Aim Swing Speed: bar at rest before=0; bar after 2 s of fast cuts=99.8045; Aim Swing Speed: bar after 2 s of fast cuts=73.1987; bar after 4 s of fast cuts=96.1796; Aim Swing Speed: bar after 4 s of fast cuts=74.853; bar after 6 s of fast cuts=89.2995; Aim Swing Speed: bar after 6 s of fast cuts=74.8441; bar after 8 s of fast cuts=86.403; Aim Swing Speed: bar after 8 s of fast cuts=74.9999; bar after 10 s of fast cuts=84.6503; Aim Swing Speed: bar after 10 s of fast cuts=73.8821; bar after 12 s of fast cuts=84.5244; Aim Swing Speed: bar after 12 s of fast cuts=74.5237; bar after 14 s of fast cuts=83.8972; Aim Swing Speed: bar after 14 s of fast cuts=75; bar after 16 s of fast cuts=83.7944; Aim Swing Speed: bar after 16 s of fast cuts=74.9999; bar after 18 s of fast cuts=83.774; Aim Swing Speed: bar after 18 s of fast cuts=74.2641; bar after 20 s of fast cuts=83.9157; Aim Swing Speed: bar after 20 s of fast cuts=75; bar after 2 s still=100; Aim Swing Speed: bar after 2 s still=0; bar after 4 s still=100; Aim Swing Speed: bar after 4 s still=0; bar after 6 s still=100; Aim Swing Speed: bar after 6 s still=0; bar after 8 s still=100; Aim Swing Speed: bar after 8 s still=0; bar after 10 s still=100; Aim Swing Speed: bar after 10 s still=0; bar after 2 s of wrist rolls=100; Aim Swing Speed: bar after 2 s of wrist rolls=0; bar after 4 s of wrist rolls=100; Aim Swing Speed: bar after 4 s of wrist rolls=0; bar after 6 s of wrist rolls=100; Aim Swing Speed: bar after 6 s of wrist rolls=0; bar after 8 s of wrist rolls=100; Aim Swing Speed: bar after 8 s of wrist rolls=0; bar after 10 s of wrist rolls=100; Aim Swing Speed: bar after 10 s of wrist rolls=0; still holding=1
- stamina-aim__p2_min (shared): his Muscle Rate=-0.999847; his Mass Scale=0.750038; bar at rest before=100; Aim Swing Speed: bar at rest before=0; bar after 2 s of fast cuts=91.4538; Aim Swing Speed: bar after 2 s of fast cuts=75; bar after 4 s of fast cuts=69.977; Aim Swing Speed: bar after 4 s of fast cuts=75; bar after 6 s of fast cuts=54.0477; Aim Swing Speed: bar after 6 s of fast cuts=72.5482; bar after 8 s of fast cuts=45.1946; Aim Swing Speed: bar after 8 s of fast cuts=72.9948; bar after 10 s of fast cuts=44.0508; Aim Swing Speed: bar after 10 s of fast cuts=74.363; bar after 12 s of fast cuts=43.8663; Aim Swing Speed: bar after 12 s of fast cuts=74.6398; bar after 14 s of fast cuts=42.4917; Aim Swing Speed: bar after 14 s of fast cuts=71.8278; bar after 16 s of fast cuts=43.7284; Aim Swing Speed: bar after 16 s of fast cuts=74.0313; bar after 18 s of fast cuts=40.9334; Aim Swing Speed: bar after 18 s of fast cuts=75; bar after 20 s of fast cuts=43.2807; Aim Swing Speed: bar after 20 s of fast cuts=71.9114; bar after 2 s still=81.5441; Aim Swing Speed: bar after 2 s still=0; bar after 4 s still=100; Aim Swing Speed: bar after 4 s still=0; bar after 6 s still=100; Aim Swing Speed: bar after 6 s still=0; bar after 8 s still=100; Aim Swing Speed: bar after 8 s still=0; bar after 10 s still=100; Aim Swing Speed: bar after 10 s still=0; bar after 2 s of wrist rolls=100; Aim Swing Speed: bar after 2 s of wrist rolls=0; bar after 4 s of wrist rolls=100; Aim Swing Speed: bar after 4 s of wrist rolls=0; bar after 6 s of wrist rolls=100; Aim Swing Speed: bar after 6 s of wrist rolls=0; bar after 8 s of wrist rolls=100; Aim Swing Speed: bar after 8 s of wrist rolls=0; bar after 10 s of wrist rolls=100; Aim Swing Speed: bar after 10 s of wrist rolls=0; still holding=1
- stamina-aim__p3_min (shared): his Muscle Rate=-0.999866; his Mass Scale=0.750034; bar at rest before=100; Aim Swing Speed: bar at rest before=0; bar after 2 s of fast cuts=84.7613; Aim Swing Speed: bar after 2 s of fast cuts=75; bar after 4 s of fast cuts=54.8988; Aim Swing Speed: bar after 4 s of fast cuts=74.9999; bar after 6 s of fast cuts=37.1606; Aim Swing Speed: bar after 6 s of fast cuts=71.6108; bar after 8 s of fast cuts=29.9563; Aim Swing Speed: bar after 8 s of fast cuts=73.8962; bar after 10 s of fast cuts=26.7586; Aim Swing Speed: bar after 10 s of fast cuts=74.488; bar after 12 s of fast cuts=24.6696; Aim Swing Speed: bar after 12 s of fast cuts=68.5479; bar after 14 s of fast cuts=25.3846; Aim Swing Speed: bar after 14 s of fast cuts=70.6158; bar after 16 s of fast cuts=27.7208; Aim Swing Speed: bar after 16 s of fast cuts=72.4915; bar after 18 s of fast cuts=26.3543; Aim Swing Speed: bar after 18 s of fast cuts=73.9668; bar after 20 s of fast cuts=27.0959; Aim Swing Speed: bar after 20 s of fast cuts=71.1596; bar after 2 s still=63.4987; Aim Swing Speed: bar after 2 s still=0; bar after 4 s still=100; Aim Swing Speed: bar after 4 s still=0; bar after 6 s still=100; Aim Swing Speed: bar after 6 s still=0; bar after 8 s still=100; Aim Swing Speed: bar after 8 s still=0; bar after 10 s still=100; Aim Swing Speed: bar after 10 s still=0; bar after 2 s of wrist rolls=100; Aim Swing Speed: bar after 2 s of wrist rolls=0; bar after 4 s of wrist rolls=100; Aim Swing Speed: bar after 4 s of wrist rolls=0; bar after 6 s of wrist rolls=100; Aim Swing Speed: bar after 6 s of wrist rolls=0; bar after 8 s of wrist rolls=100; Aim Swing Speed: bar after 8 s of wrist rolls=0; bar after 10 s of wrist rolls=100; Aim Swing Speed: bar after 10 s of wrist rolls=0; still holding=1
- stamina-aim__s1_med (shared): his Muscle Rate=0.500151; his Mass Scale=1.12504; bar at rest before=100; Aim Swing Speed: bar at rest before=0; bar after 2 s of fast cuts=87.1038; Aim Swing Speed: bar after 2 s of fast cuts=74.4021; bar after 4 s of fast cuts=52.6431; Aim Swing Speed: bar after 4 s of fast cuts=74.3836; bar after 6 s of fast cuts=25.3532; Aim Swing Speed: bar after 6 s of fast cuts=73.1213; bar after 8 s of fast cuts=11.0753; Aim Swing Speed: bar after 8 s of fast cuts=64.0427; bar after 10 s of fast cuts=10.268; Aim Swing Speed: bar after 10 s of fast cuts=61.9715; bar after 12 s of fast cuts=12.0492; Aim Swing Speed: bar after 12 s of fast cuts=65.3744; bar after 14 s of fast cuts=12.7167; Aim Swing Speed: bar after 14 s of fast cuts=65.4651; bar after 16 s of fast cuts=12.3265; Aim Swing Speed: bar after 16 s of fast cuts=62.5525; bar after 18 s of fast cuts=12.546; Aim Swing Speed: bar after 18 s of fast cuts=64.6372; bar after 20 s of fast cuts=11.8143; Aim Swing Speed: bar after 20 s of fast cuts=65.0856; bar after 2 s still=51.6198; Aim Swing Speed: bar after 2 s still=0; bar after 4 s still=97.9352; Aim Swing Speed: bar after 4 s still=0; bar after 6 s still=100; Aim Swing Speed: bar after 6 s still=0; bar after 8 s still=100; Aim Swing Speed: bar after 8 s still=0; bar after 10 s still=100; Aim Swing Speed: bar after 10 s still=0; bar after 2 s of wrist rolls=100; Aim Swing Speed: bar after 2 s of wrist rolls=0; bar after 4 s of wrist rolls=100; Aim Swing Speed: bar after 4 s of wrist rolls=0; bar after 6 s of wrist rolls=100; Aim Swing Speed: bar after 6 s of wrist rolls=0; bar after 8 s of wrist rolls=100; Aim Swing Speed: bar after 8 s of wrist rolls=0; bar after 10 s of wrist rolls=100; Aim Swing Speed: bar after 10 s of wrist rolls=0; still holding=1
- stamina-aim__p2_med (shared): his Muscle Rate=0.500133; his Mass Scale=1.12503; bar at rest before=100; Aim Swing Speed: bar at rest before=0; bar after 2 s of fast cuts=72.3597; Aim Swing Speed: bar after 2 s of fast cuts=74.334; bar after 4 s of fast cuts=22.9401; Aim Swing Speed: bar after 4 s of fast cuts=74.1416; bar after 6 s of fast cuts=0.0343563; Aim Swing Speed: bar after 6 s of fast cuts=59.2493; bar after 8 s of fast cuts=3.77259; Aim Swing Speed: bar after 8 s of fast cuts=56.597; bar after 10 s of fast cuts=5.69667; Aim Swing Speed: bar after 10 s of fast cuts=60.5884; bar after 12 s of fast cuts=5.77992; Aim Swing Speed: bar after 12 s of fast cuts=61.4683; bar after 14 s of fast cuts=5.38692; Aim Swing Speed: bar after 14 s of fast cuts=57.3704; bar after 16 s of fast cuts=5.70596; Aim Swing Speed: bar after 16 s of fast cuts=59.5895; bar after 18 s of fast cuts=6.25178; Aim Swing Speed: bar after 18 s of fast cuts=60.5196; bar after 20 s of fast cuts=5.97321; Aim Swing Speed: bar after 20 s of fast cuts=60.3261; bar after 2 s still=47.5884; Aim Swing Speed: bar after 2 s still=0; bar after 4 s still=95.7941; Aim Swing Speed: bar after 4 s still=0; bar after 6 s still=100; Aim Swing Speed: bar after 6 s still=0; bar after 8 s still=100; Aim Swing Speed: bar after 8 s still=0; bar after 10 s still=100; Aim Swing Speed: bar after 10 s still=0; bar after 2 s of wrist rolls=100; Aim Swing Speed: bar after 2 s of wrist rolls=0; bar after 4 s of wrist rolls=100; Aim Swing Speed: bar after 4 s of wrist rolls=0; bar after 6 s of wrist rolls=100; Aim Swing Speed: bar after 6 s of wrist rolls=0; bar after 8 s of wrist rolls=100; Aim Swing Speed: bar after 8 s of wrist rolls=0; bar after 10 s of wrist rolls=100; Aim Swing Speed: bar after 10 s of wrist rolls=0; still holding=1
- stamina-aim__w2_min (shared): his Muscle Rate=-0.999847; his Mass Scale=0.750038; bar at rest before=100; Aim Swing Speed: bar at rest before=0; bar after 2 s of fast cuts=89.8715; Aim Swing Speed: bar after 2 s of fast cuts=74.2756; bar after 4 s of fast cuts=66.5577; Aim Swing Speed: bar after 4 s of fast cuts=75; bar after 6 s of fast cuts=51.7902; Aim Swing Speed: bar after 6 s of fast cuts=75; bar after 8 s of fast cuts=45.0432; Aim Swing Speed: bar after 8 s of fast cuts=73.4705; bar after 10 s of fast cuts=39.0628; Aim Swing Speed: bar after 10 s of fast cuts=74.665; bar after 12 s of fast cuts=36.0527; Aim Swing Speed: bar after 12 s of fast cuts=75; bar after 14 s of fast cuts=36.6065; Aim Swing Speed: bar after 14 s of fast cuts=71.1557; bar after 16 s of fast cuts=36.4613; Aim Swing Speed: bar after 16 s of fast cuts=73.5664; bar after 18 s of fast cuts=40.3955; Aim Swing Speed: bar after 18 s of fast cuts=73.7488; bar after 20 s of fast cuts=41.0119; Aim Swing Speed: bar after 20 s of fast cuts=74.604; bar after 2 s still=78.3125; Aim Swing Speed: bar after 2 s still=0; bar after 4 s still=100; Aim Swing Speed: bar after 4 s still=0; bar after 6 s still=100; Aim Swing Speed: bar after 6 s still=0; bar after 8 s still=100; Aim Swing Speed: bar after 8 s still=0; bar after 10 s still=100; Aim Swing Speed: bar after 10 s still=0; bar after 2 s of wrist rolls=100; Aim Swing Speed: bar after 2 s of wrist rolls=0; bar after 4 s of wrist rolls=100; Aim Swing Speed: bar after 4 s of wrist rolls=0; bar after 6 s of wrist rolls=100; Aim Swing Speed: bar after 6 s of wrist rolls=0; bar after 8 s of wrist rolls=100; Aim Swing Speed: bar after 8 s of wrist rolls=0; bar after 10 s of wrist rolls=100; Aim Swing Speed: bar after 10 s of wrist rolls=0; still holding=1
- stamina-aim__c2_min (shared): his Muscle Rate=-0.999847; his Mass Scale=0.750038; Temperature=-2.89316; bar at rest before=100; Aim Swing Speed: bar at rest before=0; bar after 2 s of fast cuts=54.9361; Aim Swing Speed: bar after 2 s of fast cuts=73.6709; bar after 4 s of fast cuts=16.3899; Aim Swing Speed: bar after 4 s of fast cuts=70.348; bar after 6 s of fast cuts=8.79986; Aim Swing Speed: bar after 6 s of fast cuts=64.0226; bar after 8 s of fast cuts=8.87849; Aim Swing Speed: bar after 8 s of fast cuts=58.4975; bar after 10 s of fast cuts=7.87496; Aim Swing Speed: bar after 10 s of fast cuts=60.7968; bar after 12 s of fast cuts=8.77995; Aim Swing Speed: bar after 12 s of fast cuts=61.8601; bar after 14 s of fast cuts=9.30428; Aim Swing Speed: bar after 14 s of fast cuts=62.4157; bar after 16 s of fast cuts=7.83278; Aim Swing Speed: bar after 16 s of fast cuts=59.9805; bar after 18 s of fast cuts=9.0767; Aim Swing Speed: bar after 18 s of fast cuts=60.5219; bar after 20 s of fast cuts=5.69715; Aim Swing Speed: bar after 20 s of fast cuts=60.9022; bar after 2 s still=50.2149; Aim Swing Speed: bar after 2 s still=0; bar after 4 s still=98.9376; Aim Swing Speed: bar after 4 s still=0; bar after 6 s still=100; Aim Swing Speed: bar after 6 s still=0; bar after 8 s still=100; Aim Swing Speed: bar after 8 s still=0; bar after 10 s still=100; Aim Swing Speed: bar after 10 s still=0; bar after 2 s of wrist rolls=100; Aim Swing Speed: bar after 2 s of wrist rolls=0; bar after 4 s of wrist rolls=100; Aim Swing Speed: bar after 4 s of wrist rolls=0; bar after 6 s of wrist rolls=100; Aim Swing Speed: bar after 6 s of wrist rolls=0; bar after 8 s of wrist rolls=100; Aim Swing Speed: bar after 8 s of wrist rolls=0; bar after 10 s of wrist rolls=100; Aim Swing Speed: bar after 10 s of wrist rolls=0; still holding=1
- stamina-aim__c2_med (shared): his Muscle Rate=0.500154; his Mass Scale=1.12504; Temperature=-2.88869; bar at rest before=100; Aim Swing Speed: bar at rest before=0; bar after 2 s of fast cuts=22.2198; Aim Swing Speed: bar after 2 s of fast cuts=73.4125; bar after 4 s of fast cuts=0.0375969; Aim Swing Speed: bar after 4 s of fast cuts=56.9199; bar after 6 s of fast cuts=0.426664; Aim Swing Speed: bar after 6 s of fast cuts=47.8829; bar after 8 s of fast cuts=2.50072; Aim Swing Speed: bar after 8 s of fast cuts=47.7732; bar after 10 s of fast cuts=0.171522; Aim Swing Speed: bar after 10 s of fast cuts=51.9631; bar after 12 s of fast cuts=0.8647; Aim Swing Speed: bar after 12 s of fast cuts=48.7132; bar after 14 s of fast cuts=0; Aim Swing Speed: bar after 14 s of fast cuts=51.3042; bar after 16 s of fast cuts=0.392368; Aim Swing Speed: bar after 16 s of fast cuts=49.2303; bar after 18 s of fast cuts=2.2836; Aim Swing Speed: bar after 18 s of fast cuts=49.5939; bar after 20 s of fast cuts=0; Aim Swing Speed: bar after 20 s of fast cuts=53.4047; bar after 2 s still=42.7596; Aim Swing Speed: bar after 2 s still=0; bar after 4 s still=91.8042; Aim Swing Speed: bar after 4 s still=0; bar after 6 s still=100; Aim Swing Speed: bar after 6 s still=0; bar after 8 s still=100; Aim Swing Speed: bar after 8 s still=0; bar after 10 s still=100; Aim Swing Speed: bar after 10 s still=0; bar after 2 s of wrist rolls=100; Aim Swing Speed: bar after 2 s of wrist rolls=0; bar after 4 s of wrist rolls=100; Aim Swing Speed: bar after 4 s of wrist rolls=0; bar after 6 s of wrist rolls=100; Aim Swing Speed: bar after 6 s of wrist rolls=0; bar after 8 s of wrist rolls=100; Aim Swing Speed: bar after 8 s of wrist rolls=0; bar after 10 s of wrist rolls=100; Aim Swing Speed: bar after 10 s of wrist rolls=0; still holding=1
- stamina-aim__c0_min (shared): his Muscle Rate=-0.999847; his Mass Scale=0.750038; Temperature=-2.90242; bar at rest before=100; Aim Swing Speed: bar at rest before=0; bar after 2 s of fast cuts=100; Aim Swing Speed: bar after 2 s of fast cuts=75; bar after 4 s of fast cuts=100; Aim Swing Speed: bar after 4 s of fast cuts=75; bar after 6 s of fast cuts=100; Aim Swing Speed: bar after 6 s of fast cuts=73.9608; bar after 8 s of fast cuts=100; Aim Swing Speed: bar after 8 s of fast cuts=74.795; bar after 10 s of fast cuts=100; Aim Swing Speed: bar after 10 s of fast cuts=75; bar after 12 s of fast cuts=100; Aim Swing Speed: bar after 12 s of fast cuts=75; bar after 14 s of fast cuts=100; Aim Swing Speed: bar after 14 s of fast cuts=74.262; bar after 16 s of fast cuts=99.6635; Aim Swing Speed: bar after 16 s of fast cuts=75; bar after 18 s of fast cuts=100; Aim Swing Speed: bar after 18 s of fast cuts=74.9999; bar after 20 s of fast cuts=100; Aim Swing Speed: bar after 20 s of fast cuts=73.3426; bar after 2 s still=100; Aim Swing Speed: bar after 2 s still=0; bar after 4 s still=100; Aim Swing Speed: bar after 4 s still=0; bar after 6 s still=100; Aim Swing Speed: bar after 6 s still=0; bar after 8 s still=100; Aim Swing Speed: bar after 8 s still=0; bar after 10 s still=100; Aim Swing Speed: bar after 10 s still=0; bar after 2 s of wrist rolls=100; Aim Swing Speed: bar after 2 s of wrist rolls=0; bar after 4 s of wrist rolls=100; Aim Swing Speed: bar after 4 s of wrist rolls=0; bar after 6 s of wrist rolls=100; Aim Swing Speed: bar after 6 s of wrist rolls=0; bar after 8 s of wrist rolls=100; Aim Swing Speed: bar after 8 s of wrist rolls=0; bar after 10 s of wrist rolls=100; Aim Swing Speed: bar after 10 s of wrist rolls=0; still holding=1
- shiver__vr_warm_r1 (shared): Shivers=0; Temperature=1.01241; still: top right hand speed vs capsule, cm/s=316.383; still: top weapon tip speed vs capsule, cm/s=2.13631; worst hand place off its animated target, cm=2.39109e-06; worst hand turn off its animated target, deg=2.50448e-06
- shiver__vr_cold_r1 (shared): Shivers=0; Temperature=-2.40438; still: top right hand speed vs capsule, cm/s=312.442; still: top weapon tip speed vs capsule, cm/s=1.88572; worst hand place off its animated target, cm=2.39101e-06; worst hand turn off its animated target, deg=2.50448e-06
- shiver__vr_cold_shiver_on (shared): Shivers=1; Temperature=-2.40245; still: top right hand speed vs capsule, cm/s=345.411; still: top weapon tip speed vs capsule, cm/s=59.4241; worst hand place off its animated target, cm=2.5258e-06; worst hand turn off its animated target, deg=2.50448e-06
- stamina-aim__w0_min (fresh): his Muscle Rate=-0.999847; his Mass Scale=0.750038; bar at rest before=100; Aim Swing Speed: bar at rest before=0; bar after 2 s of fast cuts=99.6377; Aim Swing Speed: bar after 2 s of fast cuts=75; bar after 4 s of fast cuts=96.546; Aim Swing Speed: bar after 4 s of fast cuts=73.9464; bar after 6 s of fast cuts=90.4645; Aim Swing Speed: bar after 6 s of fast cuts=74.9998; bar after 8 s of fast cuts=86.6561; Aim Swing Speed: bar after 8 s of fast cuts=73.8056; bar after 10 s of fast cuts=85.8869; Aim Swing Speed: bar after 10 s of fast cuts=72.8733; bar after 12 s of fast cuts=86.2339; Aim Swing Speed: bar after 12 s of fast cuts=73.8708; bar after 14 s of fast cuts=86.467; Aim Swing Speed: bar after 14 s of fast cuts=74.8648; bar after 16 s of fast cuts=85.8953; Aim Swing Speed: bar after 16 s of fast cuts=75; bar after 18 s of fast cuts=86.3372; Aim Swing Speed: bar after 18 s of fast cuts=74.2158; bar after 20 s of fast cuts=86.4213; Aim Swing Speed: bar after 20 s of fast cuts=74.2277; bar after 2 s still=100; Aim Swing Speed: bar after 2 s still=0; bar after 4 s still=100; Aim Swing Speed: bar after 4 s still=0; bar after 6 s still=100; Aim Swing Speed: bar after 6 s still=0; bar after 8 s still=100; Aim Swing Speed: bar after 8 s still=0; bar after 10 s still=100; Aim Swing Speed: bar after 10 s still=0; bar after 2 s of wrist rolls=100; Aim Swing Speed: bar after 2 s of wrist rolls=0; bar after 4 s of wrist rolls=100; Aim Swing Speed: bar after 4 s of wrist rolls=0; bar after 6 s of wrist rolls=100; Aim Swing Speed: bar after 6 s of wrist rolls=0; bar after 8 s of wrist rolls=100; Aim Swing Speed: bar after 8 s of wrist rolls=0; bar after 10 s of wrist rolls=100; Aim Swing Speed: bar after 10 s of wrist rolls=0; still holding=1
- stamina-aim__a_giga (fresh): his Muscle Rate=2.00015; his Mass Scale=1.50004; bar at rest before=100; Aim Swing Speed: bar at rest before=0; bar after 2 s of fast cuts=100; Aim Swing Speed: bar after 2 s of fast cuts=75; bar after 4 s of fast cuts=100; Aim Swing Speed: bar after 4 s of fast cuts=75; bar after 6 s of fast cuts=100; Aim Swing Speed: bar after 6 s of fast cuts=75; bar after 8 s of fast cuts=100; Aim Swing Speed: bar after 8 s of fast cuts=74.3036; bar after 10 s of fast cuts=100; Aim Swing Speed: bar after 10 s of fast cuts=74.9114; bar after 12 s of fast cuts=100; Aim Swing Speed: bar after 12 s of fast cuts=75; bar after 14 s of fast cuts=99.9232; Aim Swing Speed: bar after 14 s of fast cuts=73.2638; bar after 16 s of fast cuts=100; Aim Swing Speed: bar after 16 s of fast cuts=74.9275; bar after 18 s of fast cuts=99.9801; Aim Swing Speed: bar after 18 s of fast cuts=75; bar after 20 s of fast cuts=99.9874; Aim Swing Speed: bar after 20 s of fast cuts=74.5429; bar after 2 s still=100; Aim Swing Speed: bar after 2 s still=0; bar after 4 s still=100; Aim Swing Speed: bar after 4 s still=0; bar after 6 s still=100; Aim Swing Speed: bar after 6 s still=0; bar after 8 s still=100; Aim Swing Speed: bar after 8 s still=0; bar after 10 s still=100; Aim Swing Speed: bar after 10 s still=0; bar after 2 s of wrist rolls=100; Aim Swing Speed: bar after 2 s of wrist rolls=0; bar after 4 s of wrist rolls=100; Aim Swing Speed: bar after 4 s of wrist rolls=0; bar after 6 s of wrist rolls=100; Aim Swing Speed: bar after 6 s of wrist rolls=0; bar after 8 s of wrist rolls=100; Aim Swing Speed: bar after 8 s of wrist rolls=0; bar after 10 s of wrist rolls=100; Aim Swing Speed: bar after 10 s of wrist rolls=0; still holding=1
- stamina-aim__a_min (fresh): his Muscle Rate=-0.999847; his Mass Scale=0.750038; bar at rest before=100; Aim Swing Speed: bar at rest before=0; bar after 2 s of fast cuts=91.3683; Aim Swing Speed: bar after 2 s of fast cuts=74.0218; bar after 4 s of fast cuts=69.1774; Aim Swing Speed: bar after 4 s of fast cuts=71.918; bar after 6 s of fast cuts=54.994; Aim Swing Speed: bar after 6 s of fast cuts=74.2972; bar after 8 s of fast cuts=45.8902; Aim Swing Speed: bar after 8 s of fast cuts=74.8434; bar after 10 s of fast cuts=42.1853; Aim Swing Speed: bar after 10 s of fast cuts=74.4496; bar after 12 s of fast cuts=40.5641; Aim Swing Speed: bar after 12 s of fast cuts=73.1786; bar after 14 s of fast cuts=39.7819; Aim Swing Speed: bar after 14 s of fast cuts=72.8309; bar after 16 s of fast cuts=38.2148; Aim Swing Speed: bar after 16 s of fast cuts=75; bar after 18 s of fast cuts=40.3137; Aim Swing Speed: bar after 18 s of fast cuts=74.8757; bar after 20 s of fast cuts=39.6012; Aim Swing Speed: bar after 20 s of fast cuts=71.5689; bar after 2 s still=73.2659; Aim Swing Speed: bar after 2 s still=0; bar after 4 s still=100; Aim Swing Speed: bar after 4 s still=0; bar after 6 s still=100; Aim Swing Speed: bar after 6 s still=0; bar after 8 s still=100; Aim Swing Speed: bar after 8 s still=0; bar after 10 s still=100; Aim Swing Speed: bar after 10 s still=0; bar after 2 s of wrist rolls=100; Aim Swing Speed: bar after 2 s of wrist rolls=0; bar after 4 s of wrist rolls=100; Aim Swing Speed: bar after 4 s of wrist rolls=0; bar after 6 s of wrist rolls=100; Aim Swing Speed: bar after 6 s of wrist rolls=0; bar after 8 s of wrist rolls=100; Aim Swing Speed: bar after 8 s of wrist rolls=0; bar after 10 s of wrist rolls=100; Aim Swing Speed: bar after 10 s of wrist rolls=0; still holding=1
