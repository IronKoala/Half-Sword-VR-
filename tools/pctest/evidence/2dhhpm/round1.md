# 2dhhpm round 1: belt-drift list

Build 734218cb (9484eac + compile fix: `using namespace hsvr` in hsvr.slot_where), main.dll sha1 ef4ea603. Test copy C:\HSTest\G (save 29c8a837, buckler Shield_Buckler_3 in Sheath_Slot_L_2), -Window offscreen, re-run of failures in their own launch (fresh). Run 2026-12-11 15:10Z, 6 min. His game was not running; his install, ini and save untouched.

## Results

```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
vr_1,shared,1,1,3,0,pass,18,1010 708,,72
flat_1,shared,1,2,3,0,pass,24,460 477,,72
noanc_1,shared,2,1,1,2,FAIL,18,923 927,replay-2026-12-11_09-12-03.csv,71.9
vr_2,shared,3,1,1,2,FAIL,18,460 477,replay-2026-12-11_09-12-44.csv,72
flat_2,shared,3,2,3,0,pass,24,460 477,,72
noanc_2,shared,4,1,1,2,FAIL,18,1010 708,replay-2026-12-11_09-13-48.csv,72
noanc_1,fresh,5,1,1,2,FAIL,18,923 927,replay-2026-12-11_09-14-29.csv,69.2
vr_2,fresh,6,1,1,2,FAIL,18,433 708,replay-2026-12-11_09-15-10.csv,72
noanc_2,fresh,7,1,1,2,FAIL,18,433 708,replay-2026-12-11_09-15-52.csv,68.7
```

## Reading (PC session)

- Every VR failure (vr_2, noanc_1, noanc_2, both fresh re-runs) is the same: the pawn does not move (pawn at the same spot, speed 0.0), but the **pelvis yaws by ~55-65 deg** (quat z -0.83 -> -0.27, or 0.84 -> 0.28) about 1 s after the room mark. The buckler stays put in the pelvis frame (~(10.5, -12.2, 8.4), 18 cm out, before and after) and is just carried round with the hips: an 18 cm lever turned ~60 deg = the 31 cm room_moved counts ("Shield_Buckler_3 moved 31 cm since the mark").
- vr_1 passed only because the same hip turn (z 0.77 -> 0.65) happened at the mark itself (25.66 s, buckler speed 92), so the mark was taken after it.
- noanc (pose_slot_anchor_belt=0) fails the same way as vr: the belt anchor is not the cause. The buckler joint is Shield_Buckler_3.BaseMesh[None] - Willie_BP.SphereComponent[pelvis] in all VR cases.
- Flat never turns (pelvis rot constant), both flat cases pass.
- So it is not the buckler drifting on its joint: it is Willie's hips turning in place under the VR rig (fake head/hands still) a few seconds into the test room, and the belt item going with them.

## flat_1: full log lines

```
[   38.649] [t45452] TestRoom: the game loaded the save; test values put back
[   38.908] [t45452] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   38.911] [t45452] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   39.054] [t45452] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   39.057] [t45452] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   39.259] [t45452] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   39.262] [t45452] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   40.231] [t45452] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   40.233] [t45452] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   40.252] [t45452] TestRoom: in the room (Willie_BP_C /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147481172)
[   41.626] [t45452] Slot anchor: a kinematic sphere carried by his pelvis, at his Mesh's place against it (-0.0, 0.0, -92.1) cm, scale 0.960
[   41.626] [t45452] Slot anchor: NODE_AddPhysicsConstraintComponent-51 (Shield_Buckler_3_C_2147481120.BaseMesh) now held by the kinematic anchor carried by his pelvis, not his body (1)
[   43.264] [t45452] TestRoom: Willie_BP_C_2147481189 stood at (241, 502, 86), facing him
[   43.264] [t45452] TestRoom: 1 passive foe(s)
[   43.265] [t45452] TestRoom: 44 hay bundle(s) and barrel(s) hold still (test_room_freeze_props)
[   43.265] [t45452] TestRoom: wall layout: cleared StaticMeshActor_10 (SM_Prop_Hay_Scattered_A_001) at (585, 1308, 2)
[   43.265] [t45452] TestRoom: wall layout: cleared StaticMeshActor_12 (SM_Prop_Hay_Bundle_A_001) at (563, 1270, 21)
[   43.265] [t45452] TestRoom: wall layout: cleared StaticMeshActor_13 (SM_Prop_Hay_Bundle_A_001) at (676, 1273, 16)
[   43.265] [t45452] TestRoom: wall layout: cleared StaticMeshActor_25 (SM_Prop_Cooking_Plate_002) at (943, 1401, 89)
[   43.266] [t45452] TestRoom: wall layout: cleared StaticMeshActor_23 (SM_Prop_Furniture_Table_005) at (958, 1426, 4)
[   43.266] [t45452] TestRoom: wall layout: cleared StaticMeshActor_24 (SM_Prop_Admin_Hourglass_B_001) at (990, 1423, 89)
[   43.266] [t45452] TestRoom: wall layout: cleared StaticMeshActor_56 (SM_Prop_Furniture_Stool_002) at (1041, 1469, 7)
[   43.267] [t45452] TestRoom: wall layout: candle stand at x 1100: wall/pillar face y 1468 ( 3 up: 1468 (StaticMeshActor_202); 6 up: 1470 (StaticMeshActor_202); 12 up: 1473 (StaticMeshActor_202); 30 up: 1482 (StaticMeshActor_202); 60 up: 1482 (StaticMeshActor_202); 100 up: 1482 (StaticMeshActor_202);)
[   43.267] [t45452] TestRoom: wall layout: candle stand at x 1455: wall/pillar face y 1500 ( 12 up: 1500 (StaticMeshActor_2); 30 up: 1500 (StaticMeshActor_2); 60 up: 1500 (StaticMeshActor_2); 100 up: 1500 (StaticMeshActor_2);)
[   43.267] [t45452] TestRoom: wall layout: candle stand at x 745: wall/pillar face y 1500 ( 6 up: 1500 (StaticMeshActor_0); 12 up: 1500 (StaticMeshActor_0); 30 up: 1500 (StaticMeshActor_0); 60 up: 1500 (StaticMeshActor_0); 100 up: 1500 (StaticMeshActor_0);)
[   43.268] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   43.268] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: actor (root) at (840, 1451, 6), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   43.268] [t45452] TestRoom: wall layout: candle stand at x 1100: (1100, 1415), 53 cm off the face behind it (y 1468); ground under its feet 1.0 to 8.2 (floor 3.6)
[   43.269] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   43.269] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: actor (root) at (1100, 1415, 11), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   43.269] [t45452] TestRoom: wall layout: light over the candle stand SpotLight_16 moved with it
[   43.269] [t45452] TestRoom: wall layout: light over the candle stand SpotLight_6 moved with it
[   43.269] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: colliding bounds (1047, 1366, 9)..(1149, 1465, 168)
[   43.269] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: actor (root) at (1100, 1415, 11), its stand mesh Holder at (1100, 1415, 10) simulating 0, attached to nothing; 3 candle(s) on it
[   43.269] [t45452] TestRoom: wall layout: map's candle stand BP_Prop_Light_Candle_Stand_001_C_0 moved from (840, 1451) to (1100, 1415); 2 of 2 light(s) over it went with it
[   43.269] [t45452] TestRoom: wall layout: candle stand at x 1455: (1455, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 8.0 (floor 3.6)
[   43.271] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481117 copy: colliding bounds (1406, 1398, 11)..(1504, 1496, 168)
[   43.271] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481117 copy: actor (root) at (1455, 1447, 11), its stand mesh Holder at (1455, 1447, 11) simulating 0, attached to nothing; 3 candle(s) on it
[   43.271] [t45452] TestRoom: wall layout: candle stand at x 745: (745, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 6.2 (floor 3.6)
[   43.272] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481112 copy: colliding bounds (696, 1398, 9)..(794, 1496, 166)
[   43.272] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481112 copy: actor (root) at (745, 1447, 9), its stand mesh Holder at (745, 1447, 9) simulating 0, attached to nothing; 3 candle(s) on it
[   43.272] [t45452] TestRoom: wall layout: north wall face at y 1500; 7 loose thing(s) cleared off the strip
[   43.280] [t45452] TestRoom: weapon table StaticMeshActor_2147481107 at (950, 1425, 4) (static)
[   43.280] [t45452] TestRoom: weapon table StaticMeshActor_2147481106 at (1250, 1425, 4) (static)
[   43.299] [t45452] TestRoom: sword 1H: the game has none at tier 0
[   43.299] [t45452] TestRoom: sword 1H: the game has none at tier 1
[   43.303] [t45452] TestRoom: sword 1H (tier 2) made at (1005, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481092)
[   43.303] [t45452] TestRoom: ModularWeaponBP_C_2147481092 laid down: surface z 103.6 (7 of 7 traces), moved -5.1 cm
[   43.307] [t45452] TestRoom: sword 2H (tier 2) made at (975, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481068)
[   43.307] [t45452] TestRoom: ModularWeaponBP_C_2147481068 laid down: surface z 103.7 (7 of 7 traces), moved -3.1 cm
[   43.309] [t45452] TestRoom: mace 1H (tier 4) made at (1005, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481050)
[   43.309] [t45452] TestRoom: ModularWeaponBP_C_2147481050 laid down: surface z 103.7 (7 of 7 traces), moved -12.5 cm
[   43.312] [t45452] TestRoom: mace 2H (tier 2) made at (975, 1441, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481039)
[   43.312] [t45452] TestRoom: ModularWeaponBP_C_2147481039 laid down: surface z 103.8 (7 of 7 traces), moved -16.6 cm
[   43.314] [t45452] TestRoom: shield (tier 1) made at (950, 1457, 124): BP_Weapon_Improv_Barrel_Lid_Small_C (BP_Weapon_Improv_Barrel_Lid_Small_C_2147481031)
[   43.314] [t45452] TestRoom: BP_Weapon_Improv_Barrel_Lid_Small_C_2147481031 laid on its face: heights 47 / 46 / 7 cm, took 2
[   43.314] [t45452] TestRoom: BP_Weapon_Improv_Barrel_Lid_Small_C_2147481031 laid down: surface z 103.8 (7 of 7 traces), moved -18.4 cm
[   43.314] [t45452] TestRoom: hafted 1H: the game has none at tier 1
[   43.315] [t45452] TestRoom: hafted 1H: the game has none at tier 0
[   43.315] [t45452] TestRoom: hafted 1H: the game has none at tier 2
[   43.317] [t45452] TestRoom: hafted 1H (tier 3) made at (1305, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481022)
[   43.317] [t45452] TestRoom: ModularWeaponBP_C_2147481022 laid down: surface z 103.6 (7 of 7 traces), moved -11.7 cm
[   43.319] [t45452] TestRoom: hafted 2H (tier 5) made at (1275, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481011)
[   43.319] [t45452] TestRoom: ModularWeaponBP_C_2147481011 laid down: surface z 103.7 (7 of 7 traces), moved -7.7 cm
[   43.322] [t45452] TestRoom: polearm (tier 6) made at (1305, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481000)
[   43.322] [t45452] TestRoom: ModularWeaponBP_C_2147481000 laid down: surface z 103.7 (7 of 7 traces), moved -11.0 cm
[   43.322] [t45452] TestRoom: ModularWeaponBP_C_2147481000 slid -32 cm along the table (205 cm long, centre 29 from the table's middle, centre of mass 63)
[   43.324] [t45452] TestRoom: secondary (tier 6) made at (1275, 1441, 124): ModularWeaponBP_Axe_Hulbat_D_001_C (ModularWeaponBP_Axe_Hulbat_D_001_C_2147480992)
[   43.324] [t45452] TestRoom: ModularWeaponBP_Axe_Hulbat_D_001_C_2147480992 laid down: surface z 103.8 (7 of 7 traces), moved -6.0 cm
[   43.330] [t45452] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   43.330] [t45452] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   43.330] [t45452] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   43.330] [t45452] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   43.330] [t45452] TestRoom: weapon board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   43.330] [t45452] TestRoom: weapon page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   43.331] [t45452] TestRoom: weapon book at (815, 1455, 4), page centre (815, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   43.331] [t45452] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   43.331] [t45452] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   43.331] [t45452] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   43.331] [t45452] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   43.331] [t45452] TestRoom: Willie board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   43.331] [t45452] TestRoom: Willie page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   43.332] [t45452] TestRoom: Willie book at (1385, 1455, 4), page centre (1385, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   43.332] [t45452] TestRoom: room put up in 69 ms
[   43.332] [t45452] TestRoom: respawn: Enemy Count 1 -> 100 (the match is never won while foes respawn)
[   43.509] [t45452] TestRoom: watch +0.25 s: ModularWeaponBP_C_2147481011 moved 4 cm to (1276, 1409, 109)
[   43.565] [t45452] TestRoom: watch +0.30 s: ModularWeaponBP_Axe_Hulbat_D_001_C_2147480992 moved 4 cm to (1278, 1441, 110)
[   43.675] [t45452] TestRoom: 1 foe(s) back to physics
[   44.677] [t45452] TestRoom: SkeletalMeshComponent /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147481189.CharacterMesh0 settled, pelvis at (241, 500, 86)
[   44.871] [t45452] TestRoom: the room is ready
[   49.672] [t45452] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (458.1, 477.6, 87.4) rot (-0.005, 0.008, -0.834, 0.552)
[   49.672] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481120 at (444.3, 472.3, 104.1), in pelvis frame (10.3, -10.9, 16.5) 22.3 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481120.BaseMesh[None] - Willie_BP_C_2147481172.SphereComponent_2147481119[pelvis]
[   49.773] [t45452] EXPECT PASS: room_mark > 0 (is 11) - marked the weapons
[   49.853] [t45452] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (457.9, 477.8, 87.4) rot (-0.006, 0.009, -0.834, 0.552)
[   49.853] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481120 at (444.3, 472.3, 104.1), in pelvis frame (10.4, -10.8, 16.5) 22.2 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481120.BaseMesh[None] - Willie_BP_C_2147481172.SphereComponent_2147481119[pelvis]
[   50.353] [t45452] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (457.7, 477.9, 87.3) rot (-0.007, 0.010, -0.833, 0.552)
[   50.353] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481120 at (444.3, 472.3, 104.1), in pelvis frame (10.4, -10.6, 16.5) 22.2 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481120.BaseMesh[None] - Willie_BP_C_2147481172.SphereComponent_2147481119[pelvis]
[   50.853] [t45452] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (457.8, 477.9, 87.3) rot (-0.007, 0.011, -0.833, 0.552)
[   50.853] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481120 at (444.3, 472.3, 104.1), in pelvis frame (10.4, -10.6, 16.5) 22.2 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481120.BaseMesh[None] - Willie_BP_C_2147481172.SphereComponent_2147481119[pelvis]
[   51.353] [t45452] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (457.7, 477.9, 87.3) rot (-0.007, 0.011, -0.833, 0.552)
[   51.353] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481120 at (444.3, 472.3, 104.1), in pelvis frame (10.4, -10.6, 16.5) 22.2 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481120.BaseMesh[None] - Willie_BP_C_2147481172.SphereComponent_2147481119[pelvis]
[   51.853] [t45452] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (457.6, 477.9, 87.3) rot (-0.007, 0.011, -0.833, 0.552)
[   51.853] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481120 at (444.3, 472.3, 104.1), in pelvis frame (10.4, -10.5, 16.5) 22.2 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481120.BaseMesh[None] - Willie_BP_C_2147481172.SphereComponent_2147481119[pelvis]
[   52.353] [t45452] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (457.7, 477.9, 87.2) rot (-0.007, 0.011, -0.833, 0.552)
[   52.353] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481120 at (444.3, 472.3, 104.1), in pelvis frame (10.4, -10.6, 16.5) 22.2 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481120.BaseMesh[None] - Willie_BP_C_2147481172.SphereComponent_2147481119[pelvis]
[   52.769] [t45452] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (457.8, 477.9, 87.2) rot (-0.007, 0.011, -0.833, 0.552)
[   52.770] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481120 at (444.3, 472.3, 104.1), in pelvis frame (10.4, -10.7, 16.6) 22.3 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481120.BaseMesh[None] - Willie_BP_C_2147481172.SphereComponent_2147481119[pelvis]
[   52.812] [t45452] EXPECT PASS: room_moved = 0 (is 0) - nothing moved in 3 s (as room_built)
[   53.853] [t45452] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (457.7, 477.9, 87.2) rot (-0.007, 0.011, -0.833, 0.552)
[   53.853] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481120 at (444.3, 472.3, 104.1), in pelvis frame (10.4, -10.6, 16.6) 22.3 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481120.BaseMesh[None] - Willie_BP_C_2147481172.SphereComponent_2147481119[pelvis]
[   55.353] [t45452] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (458.2, 477.7, 87.1) rot (-0.007, 0.011, -0.833, 0.552)
[   55.353] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481120 at (444.3, 472.3, 104.1), in pelvis frame (10.4, -11.2, 16.6) 22.6 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481120.BaseMesh[None] - Willie_BP_C_2147481172.SphereComponent_2147481119[pelvis]
[   57.353] [t45452] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (458.4, 477.6, 87.1) rot (-0.007, 0.011, -0.833, 0.552)
[   57.353] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481120 at (444.3, 472.3, 104.1), in pelvis frame (10.4, -11.4, 16.7) 22.8 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481120.BaseMesh[None] - Willie_BP_C_2147481172.SphereComponent_2147481119[pelvis]
[   59.353] [t45452] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (458.5, 477.6, 87.0) rot (-0.007, 0.011, -0.833, 0.552)
[   59.353] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481120 at (444.3, 472.3, 104.1), in pelvis frame (10.4, -11.4, 16.8) 22.8 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481120.BaseMesh[None] - Willie_BP_C_2147481172.SphereComponent_2147481119[pelvis]
[   59.563] [t45452] EXPECT PASS: room_moved = 0 (is 0) - nothing moved in 10 s
[   59.673] [t45452] Slot dump Sheath_Slot_L_2: Shield_Buckler_3_C_2147481120 on NODE_AddPhysicsConstraintComponent-51 joins 'None' to 'SphereComponent_2147481119' bone 'pelvis'; linear 1/1/1 limit 5.00 soft 0 k 0.0 c 0.0; swing 1/1 25.0/25.0 deg soft 1 k 50.0 c 5.0; twist 1 25.0 deg soft 1 k 50.0 c 5.0; no collision 1, parent dominates 1, projection 1; drives lin pos 0/0/0 vel 0 (k 50 c 1 max 0), ang slerp pos 1 vel 0 (k 50 c 1 max 0)
[   59.673] [t45452] Slot dump Sheath_Slot_L_2:   part BaseMesh (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his spine_02 6.0 cm; response to his Mesh 0, CM_Cuirass 2
[   59.674] [t45452] Slot dump Sheath_Slot_L_2:   part SubModule 2 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   59.674] [t45452] Slot dump Sheath_Slot_L_2:   part Pommel (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   59.674] [t45452] Slot dump Sheath_Slot_L_2:   part Guard (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   59.674] [t45452] Slot dump Sheath_Slot_L_2:   part Head (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   59.674] [t45452] Slot dump Sheath_Slot_L_2:   part Grip (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   59.674] [t45452] Slot dump Sheath_Slot_L_2:   part Sub Module 1 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   59.674] [t45452] Slot dump Sheath_Slot_L_2:   part Buckler (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his upperarm_l 0.0 cm; response to his Mesh 0, CM_Cuirass 0
```

## flat_2: full log lines

```
[   37.506] [t33852] TestRoom: the game loaded the save; test values put back
[   37.763] [t33852] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   37.767] [t33852] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   37.916] [t33852] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   37.919] [t33852] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   38.129] [t33852] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   38.133] [t33852] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   39.124] [t33852] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   39.128] [t33852] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   39.149] [t33852] TestRoom: in the room (Willie_BP_C /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147481241)
[   40.511] [t33852] Slot anchor: a kinematic sphere carried by his pelvis, at his Mesh's place against it (-0.0, 0.0, -92.1) cm, scale 0.960
[   40.511] [t33852] Slot anchor: NODE_AddPhysicsConstraintComponent-51 (Shield_Buckler_3_C_2147481189.BaseMesh) now held by the kinematic anchor carried by his pelvis, not his body (1)
[   42.163] [t33852] TestRoom: Willie_BP_C_2147481258 stood at (318, 309, 86), facing him
[   42.163] [t33852] TestRoom: 1 passive foe(s)
[   42.164] [t33852] TestRoom: 44 hay bundle(s) and barrel(s) hold still (test_room_freeze_props)
[   42.164] [t33852] TestRoom: wall layout: cleared StaticMeshActor_10 (SM_Prop_Hay_Scattered_A_001) at (585, 1308, 2)
[   42.164] [t33852] TestRoom: wall layout: cleared StaticMeshActor_12 (SM_Prop_Hay_Bundle_A_001) at (563, 1270, 21)
[   42.164] [t33852] TestRoom: wall layout: cleared StaticMeshActor_13 (SM_Prop_Hay_Bundle_A_001) at (676, 1273, 16)
[   42.164] [t33852] TestRoom: wall layout: cleared StaticMeshActor_25 (SM_Prop_Cooking_Plate_002) at (943, 1401, 89)
[   42.164] [t33852] TestRoom: wall layout: cleared StaticMeshActor_23 (SM_Prop_Furniture_Table_005) at (958, 1426, 4)
[   42.164] [t33852] TestRoom: wall layout: cleared StaticMeshActor_24 (SM_Prop_Admin_Hourglass_B_001) at (990, 1423, 89)
[   42.164] [t33852] TestRoom: wall layout: cleared StaticMeshActor_56 (SM_Prop_Furniture_Stool_002) at (1041, 1469, 7)
[   42.166] [t33852] TestRoom: wall layout: candle stand at x 1100: wall/pillar face y 1468 ( 3 up: 1468 (StaticMeshActor_202); 6 up: 1470 (StaticMeshActor_202); 12 up: 1473 (StaticMeshActor_202); 30 up: 1482 (StaticMeshActor_202); 60 up: 1482 (StaticMeshActor_202); 100 up: 1482 (StaticMeshActor_202);)
[   42.166] [t33852] TestRoom: wall layout: candle stand at x 1455: wall/pillar face y 1500 ( 12 up: 1500 (StaticMeshActor_2); 30 up: 1500 (StaticMeshActor_2); 60 up: 1500 (StaticMeshActor_2); 100 up: 1500 (StaticMeshActor_2);)
[   42.166] [t33852] TestRoom: wall layout: candle stand at x 745: wall/pillar face y 1500 ( 6 up: 1500 (StaticMeshActor_0); 12 up: 1500 (StaticMeshActor_0); 30 up: 1500 (StaticMeshActor_0); 60 up: 1500 (StaticMeshActor_0); 100 up: 1500 (StaticMeshActor_0);)
[   42.167] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   42.167] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: actor (root) at (840, 1451, 6), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   42.167] [t33852] TestRoom: wall layout: candle stand at x 1100: (1100, 1415), 53 cm off the face behind it (y 1468); ground under its feet 1.0 to 8.2 (floor 3.6)
[   42.167] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   42.167] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: actor (root) at (1100, 1415, 11), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   42.167] [t33852] TestRoom: wall layout: light over the candle stand SpotLight_16 moved with it
[   42.167] [t33852] TestRoom: wall layout: light over the candle stand SpotLight_6 moved with it
[   42.168] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: colliding bounds (1047, 1366, 9)..(1149, 1465, 168)
[   42.168] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: actor (root) at (1100, 1415, 11), its stand mesh Holder at (1100, 1415, 10) simulating 0, attached to nothing; 3 candle(s) on it
[   42.168] [t33852] TestRoom: wall layout: map's candle stand BP_Prop_Light_Candle_Stand_001_C_0 moved from (840, 1451) to (1100, 1415); 2 of 2 light(s) over it went with it
[   42.168] [t33852] TestRoom: wall layout: candle stand at x 1455: (1455, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 8.0 (floor 3.6)
[   42.169] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481186 copy: colliding bounds (1406, 1398, 11)..(1504, 1496, 168)
[   42.169] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481186 copy: actor (root) at (1455, 1447, 11), its stand mesh Holder at (1455, 1447, 11) simulating 0, attached to nothing; 3 candle(s) on it
[   42.169] [t33852] TestRoom: wall layout: candle stand at x 745: (745, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 6.2 (floor 3.6)
[   42.171] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481181 copy: colliding bounds (696, 1398, 9)..(794, 1496, 166)
[   42.171] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481181 copy: actor (root) at (745, 1447, 9), its stand mesh Holder at (745, 1447, 9) simulating 0, attached to nothing; 3 candle(s) on it
[   42.171] [t33852] TestRoom: wall layout: north wall face at y 1500; 7 loose thing(s) cleared off the strip
[   42.178] [t33852] TestRoom: weapon table StaticMeshActor_2147481176 at (950, 1425, 4) (static)
[   42.178] [t33852] TestRoom: weapon table StaticMeshActor_2147481175 at (1250, 1425, 4) (static)
[   42.199] [t33852] TestRoom: sword 1H (tier 2) made at (1005, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481162)
[   42.200] [t33852] TestRoom: ModularWeaponBP_C_2147481162 laid down: surface z 103.6 (7 of 7 traces), moved -4.6 cm
[   42.203] [t33852] TestRoom: sword 2H (tier 7) made at (975, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481137)
[   42.204] [t33852] TestRoom: ModularWeaponBP_C_2147481137 laid down: surface z 103.7 (7 of 7 traces), moved 0.8 cm
[   42.204] [t33852] TestRoom: ModularWeaponBP_C_2147481137 slid -8 cm along the table (147 cm long, centre 19 from the table's middle, centre of mass -3)
[   42.206] [t33852] TestRoom: mace 1H (tier 2) made at (1005, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481119)
[   42.206] [t33852] TestRoom: ModularWeaponBP_C_2147481119 laid down: surface z 103.7 (7 of 7 traces), moved -16.0 cm
[   42.208] [t33852] TestRoom: mace 2H (tier 5) made at (975, 1441, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481108)
[   42.208] [t33852] TestRoom: ModularWeaponBP_C_2147481108 laid down: surface z 103.8 (7 of 7 traces), moved -15.6 cm
[   42.210] [t33852] TestRoom: shield (tier 4) made at (950, 1457, 124): Shield_Pavise_Heavy_C (Shield_Pavise_Heavy_C_2147481100)
[   42.210] [t33852] TestRoom: Shield_Pavise_Heavy_C_2147481100 laid on its face: heights 88 / 18 / 54 cm, took 1
[   42.210] [t33852] TestRoom: Shield_Pavise_Heavy_C_2147481100 laid down: surface z 103.8 (7 of 7 traces), moved -11.1 cm
[   42.211] [t33852] TestRoom: hafted 1H: the game has none at tier 2
[   42.211] [t33852] TestRoom: hafted 1H: the game has none at tier 1
[   42.213] [t33852] TestRoom: hafted 1H (tier 3) made at (1305, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481092)
[   42.213] [t33852] TestRoom: ModularWeaponBP_C_2147481092 laid down: surface z 103.6 (7 of 7 traces), moved -8.1 cm
[   42.215] [t33852] TestRoom: hafted 2H (tier 3) made at (1275, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481081)
[   42.215] [t33852] TestRoom: ModularWeaponBP_C_2147481081 laid down: surface z 103.7 (7 of 7 traces), moved -13.6 cm
[   42.219] [t33852] TestRoom: polearm (tier 3) made at (1305, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481066)
[   42.219] [t33852] TestRoom: ModularWeaponBP_C_2147481066 laid down: surface z 103.7 (7 of 7 traces), moved -11.1 cm
[   42.219] [t33852] TestRoom: ModularWeaponBP_C_2147481066 slid -8 cm along the table (136 cm long, centre 4 from the table's middle, centre of mass 68)
[   42.220] [t33852] TestRoom: secondary (tier 1) made at (1275, 1441, 124): BP_Weapon_Reforged_Baurnwehr_E_C (BP_Weapon_Reforged_Baurnwehr_E_C_2147481054)
[   42.221] [t33852] TestRoom: BP_Weapon_Reforged_Baurnwehr_E_C_2147481054 laid down: surface z 103.8 (7 of 7 traces), moved -16.3 cm
[   42.227] [t33852] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   42.227] [t33852] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   42.227] [t33852] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   42.227] [t33852] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   42.227] [t33852] TestRoom: weapon board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   42.228] [t33852] TestRoom: weapon page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   42.228] [t33852] TestRoom: weapon book at (815, 1455, 4), page centre (815, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   42.228] [t33852] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   42.228] [t33852] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   42.228] [t33852] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   42.228] [t33852] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   42.228] [t33852] TestRoom: Willie board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   42.229] [t33852] TestRoom: Willie page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   42.229] [t33852] TestRoom: Willie book at (1385, 1455, 4), page centre (1385, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   42.229] [t33852] TestRoom: room put up in 67 ms
[   42.229] [t33852] TestRoom: respawn: Enemy Count 1 -> 100 (the match is never won while foes respawn)
[   42.405] [t33852] TestRoom: watch +0.24 s: ModularWeaponBP_C_2147481092 moved 4 cm to (1306, 1393, 110)
[   42.571] [t33852] TestRoom: 1 foe(s) back to physics
[   43.571] [t33852] TestRoom: SkeletalMeshComponent /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147481258.CharacterMesh0 settled, pelvis at (334, 322, 93)
[   43.766] [t33852] TestRoom: the room is ready
[   48.488] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (457.8, 477.9, 87.5) rot (-0.005, 0.008, -0.833, 0.553)
[   48.488] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481189 at (444.2, 472.4, 104.1), in pelvis frame (10.3, -10.7, 16.4) 22.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481189.BaseMesh[None] - Willie_BP_C_2147481241.SphereComponent_2147481188[pelvis]
[   48.573] [t33852] EXPECT PASS: room_mark > 0 (is 11) - marked the weapons
[   48.669] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (457.7, 477.9, 87.4) rot (-0.006, 0.009, -0.833, 0.553)
[   48.669] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481189 at (444.2, 472.4, 104.1), in pelvis frame (10.3, -10.6, 16.4) 22.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481189.BaseMesh[None] - Willie_BP_C_2147481241.SphereComponent_2147481188[pelvis]
[   49.169] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (457.6, 478.0, 87.4) rot (-0.007, 0.010, -0.833, 0.553)
[   49.169] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481189 at (444.2, 472.4, 104.1), in pelvis frame (10.3, -10.5, 16.4) 22.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481189.BaseMesh[None] - Willie_BP_C_2147481241.SphereComponent_2147481188[pelvis]
[   49.669] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (457.7, 477.9, 87.4) rot (-0.007, 0.011, -0.833, 0.553)
[   49.669] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481189 at (444.2, 472.4, 104.1), in pelvis frame (10.3, -10.7, 16.4) 22.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481189.BaseMesh[None] - Willie_BP_C_2147481241.SphereComponent_2147481188[pelvis]
[   50.169] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (457.7, 477.9, 87.4) rot (-0.007, 0.011, -0.833, 0.553)
[   50.169] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481189 at (444.2, 472.4, 104.1), in pelvis frame (10.3, -10.7, 16.4) 22.2 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481189.BaseMesh[None] - Willie_BP_C_2147481241.SphereComponent_2147481188[pelvis]
[   50.669] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (457.6, 478.0, 87.3) rot (-0.007, 0.011, -0.833, 0.553)
[   50.669] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481189 at (444.2, 472.4, 104.1), in pelvis frame (10.3, -10.6, 16.5) 22.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481189.BaseMesh[None] - Willie_BP_C_2147481241.SphereComponent_2147481188[pelvis]
[   51.169] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (457.6, 477.9, 87.3) rot (-0.007, 0.011, -0.833, 0.553)
[   51.169] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481189 at (444.2, 472.4, 104.1), in pelvis frame (10.3, -10.6, 16.5) 22.2 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481189.BaseMesh[None] - Willie_BP_C_2147481241.SphereComponent_2147481188[pelvis]
[   51.571] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (457.7, 477.9, 87.3) rot (-0.007, 0.011, -0.833, 0.553)
[   51.572] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481189 at (444.2, 472.4, 104.1), in pelvis frame (10.3, -10.8, 16.5) 22.2 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481189.BaseMesh[None] - Willie_BP_C_2147481241.SphereComponent_2147481188[pelvis]
[   51.628] [t33852] EXPECT PASS: room_moved = 0 (is 0) - nothing moved in 3 s (as room_built)
[   52.669] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (458.1, 477.7, 87.2) rot (-0.007, 0.011, -0.833, 0.553)
[   52.669] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481189 at (444.2, 472.4, 104.1), in pelvis frame (10.3, -11.1, 16.5) 22.5 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481189.BaseMesh[None] - Willie_BP_C_2147481241.SphereComponent_2147481188[pelvis]
[   54.169] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (458.3, 477.6, 87.2) rot (-0.007, 0.011, -0.833, 0.553)
[   54.169] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481189 at (444.2, 472.4, 104.1), in pelvis frame (10.3, -11.4, 16.6) 22.6 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481189.BaseMesh[None] - Willie_BP_C_2147481241.SphereComponent_2147481188[pelvis]
[   56.169] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (458.4, 477.6, 87.1) rot (-0.007, 0.011, -0.833, 0.553)
[   56.169] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481189 at (444.2, 472.4, 104.1), in pelvis frame (10.3, -11.5, 16.7) 22.7 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481189.BaseMesh[None] - Willie_BP_C_2147481241.SphereComponent_2147481188[pelvis]
[   58.169] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (458.5, 477.6, 87.0) rot (-0.007, 0.011, -0.833, 0.553)
[   58.169] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481189 at (444.2, 472.4, 104.1), in pelvis frame (10.3, -11.6, 16.7) 22.8 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481189.BaseMesh[None] - Willie_BP_C_2147481241.SphereComponent_2147481188[pelvis]
[   58.379] [t33852] EXPECT PASS: room_moved = 0 (is 0) - nothing moved in 10 s
[   58.488] [t33852] Slot dump Sheath_Slot_L_2: Shield_Buckler_3_C_2147481189 on NODE_AddPhysicsConstraintComponent-51 joins 'None' to 'SphereComponent_2147481188' bone 'pelvis'; linear 1/1/1 limit 5.00 soft 0 k 0.0 c 0.0; swing 1/1 25.0/25.0 deg soft 1 k 50.0 c 5.0; twist 1 25.0 deg soft 1 k 50.0 c 5.0; no collision 1, parent dominates 1, projection 1; drives lin pos 0/0/0 vel 0 (k 50 c 1 max 0), ang slerp pos 1 vel 0 (k 50 c 1 max 0)
[   58.489] [t33852] Slot dump Sheath_Slot_L_2:   part BaseMesh (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his spine_02 6.1 cm; response to his Mesh 0, CM_Cuirass 2
[   58.489] [t33852] Slot dump Sheath_Slot_L_2:   part SubModule 2 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   58.489] [t33852] Slot dump Sheath_Slot_L_2:   part Pommel (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   58.489] [t33852] Slot dump Sheath_Slot_L_2:   part Guard (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   58.490] [t33852] Slot dump Sheath_Slot_L_2:   part Head (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   58.490] [t33852] Slot dump Sheath_Slot_L_2:   part Grip (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   58.490] [t33852] Slot dump Sheath_Slot_L_2:   part Sub Module 1 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   58.490] [t33852] Slot dump Sheath_Slot_L_2:   part Buckler (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his upperarm_l 0.0 cm; response to his Mesh 0, CM_Cuirass 0
```

## noanc_1: full log lines

```
[    9.132] [t43776] TestRoom: on (test_room=1); the game goes to /Game/Maps/Arenas/Map_Arena_Cellar from the first menu
[   11.125] [t43776] TestRoom: the game saves in C:\HSTest\G\user\Saved\
[   11.150] [t43776] TestRoom: the save equals the newest copy C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak; using it for this launch
[   11.150] [t43776] TestRoom: watching Function /Game/Blueprints/GameInstances/GI_Settings.GI_Settings_C:Load Game
[   13.462] [t43776] TestRoom: the game loaded the save; test values put back
[   13.700] [t43776] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.703] [t43776] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.859] [t43776] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.863] [t43776] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.088] [t43776] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.092] [t43776] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   15.055] [t43776] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   15.059] [t43776] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   15.081] [t43776] TestRoom: in the room (Willie_BP_C /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147482006)
[   18.086] [t43776] TestRoom: Willie_BP_C_2147482031 stood at (1142, 907, 86), facing him
[   18.086] [t43776] TestRoom: 1 passive foe(s)
[   18.087] [t43776] TestRoom: 44 hay bundle(s) and barrel(s) hold still (test_room_freeze_props)
[   18.087] [t43776] TestRoom: wall layout: cleared StaticMeshActor_10 (SM_Prop_Hay_Scattered_A_001) at (585, 1308, 2)
[   18.087] [t43776] TestRoom: wall layout: cleared StaticMeshActor_12 (SM_Prop_Hay_Bundle_A_001) at (567, 1273, 19)
[   18.087] [t43776] TestRoom: wall layout: cleared StaticMeshActor_13 (SM_Prop_Hay_Bundle_A_001) at (678, 1272, 17)
[   18.087] [t43776] TestRoom: wall layout: cleared StaticMeshActor_25 (SM_Prop_Cooking_Plate_002) at (943, 1401, 89)
[   18.088] [t43776] TestRoom: wall layout: cleared StaticMeshActor_23 (SM_Prop_Furniture_Table_005) at (958, 1426, 4)
[   18.088] [t43776] TestRoom: wall layout: cleared StaticMeshActor_24 (SM_Prop_Admin_Hourglass_B_001) at (990, 1423, 89)
[   18.088] [t43776] TestRoom: wall layout: cleared StaticMeshActor_56 (SM_Prop_Furniture_Stool_002) at (1042, 1468, 7)
[   18.089] [t43776] TestRoom: wall layout: candle stand at x 1100: wall/pillar face y 1468 ( 3 up: 1468 (StaticMeshActor_202); 6 up: 1470 (StaticMeshActor_202); 12 up: 1473 (StaticMeshActor_202); 30 up: 1482 (StaticMeshActor_202); 60 up: 1482 (StaticMeshActor_202); 100 up: 1482 (StaticMeshActor_202);)
[   18.089] [t43776] TestRoom: wall layout: candle stand at x 1455: wall/pillar face y 1500 ( 12 up: 1500 (StaticMeshActor_2); 30 up: 1500 (StaticMeshActor_2); 60 up: 1500 (StaticMeshActor_2); 100 up: 1500 (StaticMeshActor_2);)
[   18.089] [t43776] TestRoom: wall layout: candle stand at x 745: wall/pillar face y 1500 ( 6 up: 1500 (StaticMeshActor_0); 12 up: 1500 (StaticMeshActor_0); 30 up: 1500 (StaticMeshActor_0); 60 up: 1500 (StaticMeshActor_0); 100 up: 1500 (StaticMeshActor_0);)
[   18.090] [t43776] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   18.090] [t43776] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: actor (root) at (840, 1451, 6), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   18.090] [t43776] TestRoom: wall layout: candle stand at x 1100: (1100, 1415), 53 cm off the face behind it (y 1468); ground under its feet 1.0 to 8.2 (floor 3.6)
[   18.090] [t43776] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   18.090] [t43776] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: actor (root) at (1100, 1415, 11), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   18.091] [t43776] TestRoom: wall layout: light over the candle stand SpotLight_16 moved with it
[   18.091] [t43776] TestRoom: wall layout: light over the candle stand SpotLight_6 moved with it
[   18.091] [t43776] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: colliding bounds (1047, 1366, 9)..(1149, 1465, 168)
[   18.091] [t43776] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: actor (root) at (1100, 1415, 11), its stand mesh Holder at (1100, 1415, 10) simulating 0, attached to nothing; 3 candle(s) on it
[   18.091] [t43776] TestRoom: wall layout: map's candle stand BP_Prop_Light_Candle_Stand_001_C_0 moved from (840, 1451) to (1100, 1415); 2 of 2 light(s) over it went with it
[   18.091] [t43776] TestRoom: wall layout: candle stand at x 1455: (1455, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 8.0 (floor 3.6)
[   18.093] [t43776] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481960 copy: colliding bounds (1406, 1398, 11)..(1504, 1496, 168)
[   18.093] [t43776] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481960 copy: actor (root) at (1455, 1447, 11), its stand mesh Holder at (1455, 1447, 11) simulating 0, attached to nothing; 3 candle(s) on it
[   18.093] [t43776] TestRoom: wall layout: candle stand at x 745: (745, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 6.2 (floor 3.6)
[   18.094] [t43776] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481955 copy: colliding bounds (696, 1398, 9)..(794, 1496, 166)
[   18.094] [t43776] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481955 copy: actor (root) at (745, 1447, 9), its stand mesh Holder at (745, 1447, 9) simulating 0, attached to nothing; 3 candle(s) on it
[   18.094] [t43776] TestRoom: wall layout: north wall face at y 1500; 7 loose thing(s) cleared off the strip
[   18.094] [t43776] TestRoom: weapon table StaticMeshActor_2147481950 at (950, 1425, 4) (static)
[   18.094] [t43776] TestRoom: weapon table StaticMeshActor_2147481949 at (1250, 1425, 4) (static)
[   18.119] [t43776] TestRoom: sword 1H (tier 5) made at (1005, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481941)
[   18.119] [t43776] TestRoom: ModularWeaponBP_C_2147481941 laid down: surface z 103.6 (7 of 7 traces), moved -12.2 cm
[   18.124] [t43776] TestRoom: sword 2H (tier 7) made at (975, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481920)
[   18.124] [t43776] TestRoom: ModularWeaponBP_C_2147481920 laid down: surface z 103.7 (7 of 7 traces), moved 9.8 cm
[   18.124] [t43776] TestRoom: ModularWeaponBP_C_2147481920 slid -10 cm along the table (146 cm long, centre 22 from the table's middle, centre of mass -7)
[   18.127] [t43776] TestRoom: mace 1H (tier 6) made at (1005, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481902)
[   18.127] [t43776] TestRoom: ModularWeaponBP_C_2147481902 laid down: surface z 103.7 (7 of 7 traces), moved -14.9 cm
[   18.130] [t43776] TestRoom: mace 2H (tier 6) made at (975, 1441, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481891)
[   18.130] [t43776] TestRoom: ModularWeaponBP_C_2147481891 laid down: surface z 103.8 (7 of 7 traces), moved -15.0 cm
[   18.131] [t43776] TestRoom: shield (tier 0) made at (950, 1457, 124): BP_Weapon_Tool_Lid_A_C (BP_Weapon_Tool_Lid_A_C_2147481883)
[   18.132] [t43776] TestRoom: BP_Weapon_Tool_Lid_A_C_2147481883 laid on its face: heights 29 / 29 / 9 cm, took 2
[   18.132] [t43776] TestRoom: BP_Weapon_Tool_Lid_A_C_2147481883 laid down: surface z 103.8 (7 of 7 traces), moved -18.4 cm
[   18.132] [t43776] TestRoom: hafted 1H: the game has none at tier 0
[   18.133] [t43776] TestRoom: hafted 1H: the game has none at tier 1
[   18.133] [t43776] TestRoom: hafted 1H: the game has none at tier 2
[   18.135] [t43776] TestRoom: hafted 1H (tier 3) made at (1305, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481874)
[   18.135] [t43776] TestRoom: ModularWeaponBP_C_2147481874 laid down: surface z 103.6 (7 of 7 traces), moved -13.7 cm
[   18.136] [t43776] TestRoom: hafted 2H: the game has none at tier 1
[   18.136] [t43776] TestRoom: hafted 2H: the game has none at tier 0
[   18.136] [t43776] TestRoom: hafted 2H: the game has none at tier 2
[   18.139] [t43776] TestRoom: hafted 2H (tier 3) made at (1275, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481860)
[   18.139] [t43776] TestRoom: ModularWeaponBP_C_2147481860 laid down: surface z 103.7 (7 of 7 traces), moved -7.5 cm
[   18.141] [t43776] TestRoom: polearm (tier 5) made at (1305, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481849)
[   18.142] [t43776] TestRoom: ModularWeaponBP_C_2147481849 laid down: surface z 103.7 (7 of 7 traces), moved -11.7 cm
[   18.142] [t43776] TestRoom: ModularWeaponBP_C_2147481849 slid -40 cm along the table (205 cm long, centre 28 from the table's middle, centre of mass 72)
[   18.143] [t43776] TestRoom: secondary (tier 2) made at (1275, 1441, 124): BP_Weapon_Reforged_Baurnwehr_D_C (BP_Weapon_Reforged_Baurnwehr_D_C_2147481841)
[   18.143] [t43776] TestRoom: BP_Weapon_Reforged_Baurnwehr_D_C_2147481841 laid down: surface z 103.8 (7 of 7 traces), moved -16.3 cm
[   18.152] [t43776] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   18.152] [t43776] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   18.152] [t43776] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   18.152] [t43776] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   18.152] [t43776] TestRoom: weapon board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   18.152] [t43776] TestRoom: weapon page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   18.153] [t43776] TestRoom: text colour 255,170,40: SetTextRenderColor ran (param found), property written, now 255,170,40
[   18.153] [t43776] TestRoom: text colour 255,238,200: SetTextRenderColor ran (param found), property written, now 255,238,200
[   18.153] [t43776] TestRoom: weapon book at (815, 1455, 4), page centre (815, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   18.153] [t43776] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   18.153] [t43776] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   18.153] [t43776] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   18.153] [t43776] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   18.153] [t43776] TestRoom: Willie board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   18.154] [t43776] TestRoom: Willie page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   18.154] [t43776] TestRoom: Willie book at (1385, 1455, 4), page centre (1385, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   18.154] [t43776] TestRoom: room put up in 69 ms
[   18.154] [t43776] TestRoom: respawn: watching Function /Game/UI/UI_WinScreen.UI_WinScreen_C:Construct
[   18.154] [t43776] TestRoom: respawn: Enemy Count 1 -> 100 (the match is never won while foes respawn)
[   18.330] [t43776] TestRoom: watch +0.25 s: ModularWeaponBP_C_2147481860 moved 3 cm to (1276, 1409, 111)
[   18.497] [t43776] TestRoom: 1 foe(s) back to physics
[   19.497] [t43776] TestRoom: SkeletalMeshComponent /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147482031.CharacterMesh0 settled, pelvis at (1143, 909, 93)
[   19.691] [t43776] TestRoom: the room is ready
[   24.497] [t43776] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.550, 0.835)
[   24.497] [t43776] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481962 at (937.5, 932.2, 102.2), in pelvis frame (10.1, -11.4, 6.6) 16.6 cm, sim 1 speed 89.2, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481962.BaseMesh[None] - Willie_BP_C_2147482006.CharacterMesh0[pelvis]
[   24.582] [t43776] EXPECT PASS: room_mark > 0 (is 11) - marked the weapons
[   24.677] [t43776] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.550, 0.835)
[   24.677] [t43776] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481962 at (937.5, 932.2, 102.2), in pelvis frame (10.1, -11.3, 6.6) 16.5 cm, sim 1 speed 89.8, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481962.BaseMesh[None] - Willie_BP_C_2147482006.CharacterMesh0[pelvis]
[   25.177] [t43776] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.550, 0.835)
[   25.177] [t43776] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481962 at (937.5, 932.2, 102.2), in pelvis frame (10.1, -11.3, 6.5) 16.5 cm, sim 1 speed 91.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481962.BaseMesh[None] - Willie_BP_C_2147482006.CharacterMesh0[pelvis]
[   25.677] [t43776] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (0.000, -0.000, 0.919, 0.393)
[   25.677] [t43776] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481962 at (924.8, 943.3, 102.2), in pelvis frame (10.3, -12.2, 6.6) 17.3 cm, sim 1 speed 120.2, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481962.BaseMesh[None] - Willie_BP_C_2147482006.CharacterMesh0[pelvis]
[   26.177] [t43776] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.961, 0.276)
[   26.177] [t43776] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481962 at (920.3, 942.3, 102.2), in pelvis frame (10.3, -11.2, 6.6) 16.5 cm, sim 1 speed 88.5, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481962.BaseMesh[None] - Willie_BP_C_2147482006.CharacterMesh0[pelvis]
[   26.677] [t43776] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.961, 0.276)
[   26.677] [t43776] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481962 at (920.7, 942.4, 102.2), in pelvis frame (10.0, -11.5, 6.6) 16.6 cm, sim 1 speed 91.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481962.BaseMesh[None] - Willie_BP_C_2147482006.CharacterMesh0[pelvis]
[   27.177] [t43776] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.961, 0.276)
[   27.177] [t43776] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481962 at (920.5, 942.4, 102.2), in pelvis frame (10.2, -11.4, 6.6) 16.6 cm, sim 1 speed 87.8, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481962.BaseMesh[None] - Willie_BP_C_2147482006.CharacterMesh0[pelvis]
[   27.580] [t43776] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.961, 0.276)
[   27.580] [t43776] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481962 at (920.6, 942.4, 102.2), in pelvis frame (10.1, -11.4, 6.6) 16.6 cm, sim 1 speed 88.8, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481962.BaseMesh[None] - Willie_BP_C_2147482006.CharacterMesh0[pelvis]
[   27.638] [t43776] TestRoom: Shield_Buckler_3_C_2147481962 moved 29 cm since the mark, from (944, 935, 99) to (918, 949, 99)
[   27.638] [t43776] EXPECT FAIL: room_moved = 0 (is 1) - nothing moved in 3 s (as room_built)
[   28.677] [t43776] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.961, 0.276)
[   28.677] [t43776] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481962 at (920.5, 942.3, 102.2), in pelvis frame (10.2, -11.3, 6.6) 16.6 cm, sim 1 speed 87.1, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481962.BaseMesh[None] - Willie_BP_C_2147482006.CharacterMesh0[pelvis]
[   30.181] [t43776] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.961, 0.276)
[   30.181] [t43776] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481962 at (920.6, 942.3, 102.1), in pelvis frame (10.1, -11.3, 6.5) 16.5 cm, sim 1 speed 95.9, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481962.BaseMesh[None] - Willie_BP_C_2147482006.CharacterMesh0[pelvis]
[   32.181] [t43776] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.961, 0.276)
[   32.181] [t43776] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481962 at (920.6, 942.4, 102.2), in pelvis frame (10.1, -11.3, 6.5) 16.5 cm, sim 1 speed 89.8, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481962.BaseMesh[None] - Willie_BP_C_2147482006.CharacterMesh0[pelvis]
[   34.182] [t43776] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.961, 0.276)
[   34.182] [t43776] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481962 at (920.5, 942.3, 102.2), in pelvis frame (10.1, -11.3, 6.5) 16.5 cm, sim 1 speed 91.9, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481962.BaseMesh[None] - Willie_BP_C_2147482006.CharacterMesh0[pelvis]
[   34.377] [t43776] TestRoom: Shield_Buckler_3_C_2147481962 moved 29 cm since the mark, from (944, 935, 99) to (919, 949, 99)
[   34.377] [t43776] EXPECT FAIL: room_moved = 0 (is 1) - nothing moved in 10 s
[   34.487] [t43776] Slot dump Sheath_Slot_L_2: Shield_Buckler_3_C_2147481962 on NODE_AddPhysicsConstraintComponent-51 joins 'None' to 'CharacterMesh0' bone 'pelvis'; linear 1/1/1 limit 5.00 soft 0 k 0.0 c 0.0; swing 1/1 25.0/25.0 deg soft 1 k 50.0 c 5.0; twist 1 25.0 deg soft 1 k 50.0 c 5.0; no collision 1, parent dominates 1, projection 1; drives lin pos 0/0/0 vel 0 (k 50 c 1 max 0), ang slerp pos 1 vel 0 (k 50 c 1 max 0)
[   34.487] [t43776] Slot dump Sheath_Slot_L_2:   part BaseMesh (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.23 rad/s; nearest of his pelvis 3.0 cm; response to his Mesh 0, CM_Cuirass 2
[   34.487] [t43776] Slot dump Sheath_Slot_L_2:   part SubModule 2 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.488] [t43776] Slot dump Sheath_Slot_L_2:   part Pommel (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.488] [t43776] Slot dump Sheath_Slot_L_2:   part Guard (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.488] [t43776] Slot dump Sheath_Slot_L_2:   part Head (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.488] [t43776] Slot dump Sheath_Slot_L_2:   part Grip (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.488] [t43776] Slot dump Sheath_Slot_L_2:   part Sub Module 1 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.488] [t43776] Slot dump Sheath_Slot_L_2:   part Buckler (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.23 rad/s; nearest of his CM_Leg_L 3.3 cm; response to his Mesh 0, CM_Cuirass 0
```

## noanc_1-fresh: full log lines

```
[    8.521] [t31976] TestRoom: on (test_room=1); the game goes to /Game/Maps/Arenas/Map_Arena_Cellar from the first menu
[   10.528] [t31976] TestRoom: the game saves in C:\HSTest\G\user\Saved\
[   10.552] [t31976] TestRoom: the save equals the newest copy C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak; using it for this launch
[   10.552] [t31976] TestRoom: watching Function /Game/Blueprints/GameInstances/GI_Settings.GI_Settings_C:Load Game
[   12.850] [t31976] TestRoom: the game loaded the save; test values put back
[   13.108] [t31976] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.112] [t31976] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.263] [t31976] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.266] [t31976] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.476] [t31976] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.480] [t31976] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.460] [t31976] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.464] [t31976] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.486] [t31976] TestRoom: in the room (Willie_BP_C /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147481938)
[   17.493] [t31976] TestRoom: Willie_BP_C_2147481963 stood at (1065, 1095, 86), facing him
[   17.493] [t31976] TestRoom: 1 passive foe(s)
[   17.494] [t31976] TestRoom: 44 hay bundle(s) and barrel(s) hold still (test_room_freeze_props)
[   17.495] [t31976] TestRoom: wall layout: cleared StaticMeshActor_10 (SM_Prop_Hay_Scattered_A_001) at (585, 1308, 2)
[   17.495] [t31976] TestRoom: wall layout: cleared StaticMeshActor_13 (SM_Prop_Hay_Bundle_A_001) at (675, 1270, 16)
[   17.495] [t31976] TestRoom: wall layout: cleared StaticMeshActor_25 (SM_Prop_Cooking_Plate_002) at (943, 1401, 89)
[   17.495] [t31976] TestRoom: wall layout: cleared StaticMeshActor_23 (SM_Prop_Furniture_Table_005) at (958, 1426, 4)
[   17.495] [t31976] TestRoom: wall layout: cleared StaticMeshActor_24 (SM_Prop_Admin_Hourglass_B_001) at (990, 1423, 89)
[   17.495] [t31976] TestRoom: wall layout: cleared StaticMeshActor_56 (SM_Prop_Furniture_Stool_002) at (1041, 1468, 8)
[   17.497] [t31976] TestRoom: wall layout: candle stand at x 1100: wall/pillar face y 1468 ( 3 up: 1468 (StaticMeshActor_202); 6 up: 1470 (StaticMeshActor_202); 12 up: 1473 (StaticMeshActor_202); 30 up: 1482 (StaticMeshActor_202); 60 up: 1482 (StaticMeshActor_202); 100 up: 1482 (StaticMeshActor_202);)
[   17.497] [t31976] TestRoom: wall layout: candle stand at x 1455: wall/pillar face y 1500 ( 12 up: 1500 (StaticMeshActor_2); 30 up: 1500 (StaticMeshActor_2); 60 up: 1500 (StaticMeshActor_2); 100 up: 1500 (StaticMeshActor_2);)
[   17.497] [t31976] TestRoom: wall layout: candle stand at x 745: wall/pillar face y 1500 ( 6 up: 1500 (StaticMeshActor_0); 12 up: 1500 (StaticMeshActor_0); 30 up: 1500 (StaticMeshActor_0); 60 up: 1500 (StaticMeshActor_0); 100 up: 1500 (StaticMeshActor_0);)
[   17.498] [t31976] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   17.498] [t31976] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: actor (root) at (840, 1451, 6), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   17.498] [t31976] TestRoom: wall layout: candle stand at x 1100: (1100, 1415), 53 cm off the face behind it (y 1468); ground under its feet 1.0 to 8.2 (floor 3.6)
[   17.498] [t31976] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   17.498] [t31976] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: actor (root) at (1100, 1415, 11), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   17.499] [t31976] TestRoom: wall layout: light over the candle stand SpotLight_16 moved with it
[   17.499] [t31976] TestRoom: wall layout: light over the candle stand SpotLight_6 moved with it
[   17.499] [t31976] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: colliding bounds (1047, 1366, 9)..(1149, 1465, 168)
[   17.499] [t31976] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: actor (root) at (1100, 1415, 11), its stand mesh Holder at (1100, 1415, 10) simulating 0, attached to nothing; 3 candle(s) on it
[   17.499] [t31976] TestRoom: wall layout: map's candle stand BP_Prop_Light_Candle_Stand_001_C_0 moved from (840, 1451) to (1100, 1415); 2 of 2 light(s) over it went with it
[   17.499] [t31976] TestRoom: wall layout: candle stand at x 1455: (1455, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 8.0 (floor 3.6)
[   17.500] [t31976] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481892 copy: colliding bounds (1406, 1398, 11)..(1504, 1496, 168)
[   17.500] [t31976] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481892 copy: actor (root) at (1455, 1447, 11), its stand mesh Holder at (1455, 1447, 11) simulating 0, attached to nothing; 3 candle(s) on it
[   17.500] [t31976] TestRoom: wall layout: candle stand at x 745: (745, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 6.2 (floor 3.6)
[   17.502] [t31976] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481887 copy: colliding bounds (696, 1398, 9)..(794, 1496, 166)
[   17.502] [t31976] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481887 copy: actor (root) at (745, 1447, 9), its stand mesh Holder at (745, 1447, 9) simulating 0, attached to nothing; 3 candle(s) on it
[   17.502] [t31976] TestRoom: wall layout: north wall face at y 1500; 6 loose thing(s) cleared off the strip
[   17.502] [t31976] TestRoom: weapon table StaticMeshActor_2147481882 at (950, 1425, 4) (static)
[   17.502] [t31976] TestRoom: weapon table StaticMeshActor_2147481881 at (1250, 1425, 4) (static)
[   17.523] [t31976] TestRoom: sword 1H: the game has none at tier 0
[   17.523] [t31976] TestRoom: sword 1H: the game has none at tier 1
[   17.527] [t31976] TestRoom: sword 1H (tier 2) made at (1005, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481866)
[   17.527] [t31976] TestRoom: ModularWeaponBP_C_2147481866 laid down: surface z 103.6 (7 of 7 traces), moved -4.2 cm
[   17.531] [t31976] TestRoom: sword 2H (tier 7) made at (975, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481841)
[   17.531] [t31976] TestRoom: ModularWeaponBP_C_2147481841 laid down: surface z 103.7 (7 of 7 traces), moved 0.7 cm
[   17.531] [t31976] TestRoom: ModularWeaponBP_C_2147481841 slid -8 cm along the table (143 cm long, centre 21 from the table's middle, centre of mass -1)
[   17.533] [t31976] TestRoom: mace 1H (tier 7) made at (1005, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481823)
[   17.533] [t31976] TestRoom: ModularWeaponBP_C_2147481823 laid down: surface z 103.7 (7 of 7 traces), moved -15.4 cm
[   17.536] [t31976] TestRoom: mace 2H (tier 5) made at (975, 1441, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481812)
[   17.536] [t31976] TestRoom: ModularWeaponBP_C_2147481812 laid down: surface z 103.8 (7 of 7 traces), moved -15.6 cm
[   17.537] [t31976] TestRoom: shield (tier 6) made at (950, 1457, 124): Shield_Pavise_Heavy_C (Shield_Pavise_Heavy_C_2147481804)
[   17.538] [t31976] TestRoom: Shield_Pavise_Heavy_C_2147481804 laid on its face: heights 88 / 18 / 54 cm, took 1
[   17.538] [t31976] TestRoom: Shield_Pavise_Heavy_C_2147481804 laid down: surface z 103.8 (7 of 7 traces), moved -11.1 cm
[   17.540] [t31976] TestRoom: hafted 1H (tier 5) made at (1305, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481797)
[   17.540] [t31976] TestRoom: ModularWeaponBP_C_2147481797 laid down: surface z 103.6 (7 of 7 traces), moved -13.7 cm
[   17.541] [t31976] TestRoom: hafted 2H: the game has none at tier 2
[   17.541] [t31976] TestRoom: hafted 2H: the game has none at tier 1
[   17.543] [t31976] TestRoom: hafted 2H (tier 3) made at (1275, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481784)
[   17.543] [t31976] TestRoom: ModularWeaponBP_C_2147481784 laid down: surface z 103.7 (7 of 7 traces), moved -13.2 cm
[   17.545] [t31976] TestRoom: polearm (tier 4) made at (1305, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481773)
[   17.545] [t31976] TestRoom: ModularWeaponBP_C_2147481773 laid down: surface z 103.7 (7 of 7 traces), moved -14.8 cm
[   17.546] [t31976] TestRoom: ModularWeaponBP_C_2147481773 slid -35 cm along the table (203 cm long, centre 27 from the table's middle, centre of mass 68)
[   17.547] [t31976] TestRoom: secondary (tier 0) made at (1275, 1441, 124): BP_Weapon_Tool_Axe_D_C (BP_Weapon_Tool_Axe_D_C_2147481765)
[   17.547] [t31976] TestRoom: BP_Weapon_Tool_Axe_D_C_2147481765 laid down: surface z 103.8 (7 of 7 traces), moved -1.0 cm
[   17.555] [t31976] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   17.555] [t31976] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   17.556] [t31976] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   17.556] [t31976] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   17.556] [t31976] TestRoom: weapon board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   17.556] [t31976] TestRoom: weapon page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   17.556] [t31976] TestRoom: text colour 255,170,40: SetTextRenderColor ran (param found), property written, now 255,170,40
[   17.556] [t31976] TestRoom: text colour 255,238,200: SetTextRenderColor ran (param found), property written, now 255,238,200
[   17.556] [t31976] TestRoom: weapon book at (815, 1455, 4), page centre (815, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   17.556] [t31976] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   17.556] [t31976] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   17.557] [t31976] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   17.557] [t31976] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   17.557] [t31976] TestRoom: Willie board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   17.557] [t31976] TestRoom: Willie page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   17.557] [t31976] TestRoom: Willie book at (1385, 1455, 4), page centre (1385, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   17.557] [t31976] TestRoom: room put up in 65 ms
[   17.557] [t31976] TestRoom: respawn: watching Function /Game/UI/UI_WinScreen.UI_WinScreen_C:Construct
[   17.557] [t31976] TestRoom: respawn: Enemy Count 1 -> 100 (the match is never won while foes respawn)
[   17.623] [t31976] TestRoom: watch +0.13 s: BP_Weapon_Tool_Hammer_B_C_2147481897 moved 19 cm to (1048, 1123, 81)
[   17.679] [t31976] TestRoom: watch +0.19 s: BP_Weapon_Tool_Hammer_B_C_2147481897 moved 8 cm to (1041, 1120, 83)
[   17.734] [t31976] TestRoom: watch +0.24 s: BP_Weapon_Tool_Hammer_B_C_2147481897 moved 4 cm to (1040, 1118, 86)
[   17.901] [t31976] TestRoom: 1 foe(s) back to physics
[   17.957] [t31976] TestRoom: watch +0.46 s: BP_Weapon_Tool_Hammer_B_C_2147481897 moved 3 cm to (1043, 1120, 90)
[   18.901] [t31976] TestRoom: SkeletalMeshComponent /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147481963.CharacterMesh0 settled, pelvis at (1059, 1095, 101)
[   19.095] [t31976] TestRoom: the room is ready
[   19.123] [t31976] TestRoom: watch +1.63 s: BP_Weapon_Tool_Hammer_B_C_2147481897 moved 3 cm to (1031, 1107, 87)
[   19.179] [t31976] TestRoom: watch +1.69 s: BP_Weapon_Tool_Hammer_B_C_2147481897 moved 3 cm to (1029, 1105, 87)
[   19.234] [t31976] TestRoom: watch +1.74 s: BP_Weapon_Tool_Hammer_B_C_2147481897 moved 3 cm to (1026, 1104, 87)
[   19.568] [t31976] TestRoom: watch +2.07 s: BP_Weapon_Tool_Hammer_B_C_2147481897 moved 3 cm to (1010, 1099, 87)
[   19.624] [t31976] TestRoom: watch +2.13 s: BP_Weapon_Tool_Hammer_B_C_2147481897 moved 3 cm to (1007, 1098, 87)
[   20.846] [t31976] TestRoom: watch +3.35 s: BP_Weapon_Tool_Hammer_B_C_2147481897 moved 5 cm to (980, 1087, 89)
[   23.901] [t31976] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.547, 0.837)
[   23.901] [t31976] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481894 at (937.6, 932.1, 102.2), in pelvis frame (10.1, -11.3, 6.6) 16.5 cm, sim 1 speed 89.4, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481894.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   24.000] [t31976] EXPECT PASS: room_mark > 0 (is 11) - marked the weapons
[   24.082] [t31976] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.547, 0.837)
[   24.082] [t31976] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481894 at (937.6, 932.1, 102.2), in pelvis frame (10.1, -11.3, 6.6) 16.5 cm, sim 1 speed 89.3, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481894.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   24.582] [t31976] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.547, 0.837)
[   24.582] [t31976] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481894 at (937.6, 932.1, 102.2), in pelvis frame (10.1, -11.3, 6.5) 16.5 cm, sim 1 speed 90.3, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481894.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   25.082] [t31976] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.547, 0.837)
[   25.082] [t31976] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481894 at (937.6, 932.1, 102.2), in pelvis frame (10.1, -11.3, 6.5) 16.5 cm, sim 1 speed 90.5, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481894.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   25.582] [t31976] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (0.000, -0.000, 0.877, 0.481)
[   25.582] [t31976] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481894 at (928.0, 942.4, 102.2), in pelvis frame (10.0, -12.2, 6.6) 17.1 cm, sim 1 speed 119.3, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481894.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   26.082] [t31976] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.960, 0.280)
[   26.082] [t31976] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481894 at (920.5, 942.2, 102.2), in pelvis frame (10.1, -11.1, 6.6) 16.4 cm, sim 1 speed 88.7, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481894.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   26.582] [t31976] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.960, 0.280)
[   26.582] [t31976] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481894 at (921.0, 942.4, 102.2), in pelvis frame (9.9, -11.5, 6.6) 16.5 cm, sim 1 speed 90.9, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481894.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   26.999] [t31976] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.960, 0.280)
[   26.999] [t31976] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481894 at (920.4, 942.2, 102.3), in pelvis frame (10.2, -11.1, 6.6) 16.5 cm, sim 1 speed 86.4, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481894.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   27.041] [t31976] TestRoom: Shield_Buckler_3_C_2147481894 moved 29 cm since the mark, from (944, 935, 99) to (918, 949, 99)
[   27.042] [t31976] EXPECT FAIL: room_moved = 0 (is 1) - nothing moved in 3 s (as room_built)
[   28.082] [t31976] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.960, 0.280)
[   28.082] [t31976] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481894 at (920.7, 942.4, 102.2), in pelvis frame (10.1, -11.4, 6.6) 16.6 cm, sim 1 speed 87.3, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481894.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   29.585] [t31976] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.960, 0.280)
[   29.585] [t31976] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481894 at (920.6, 942.3, 102.2), in pelvis frame (10.2, -11.3, 6.5) 16.5 cm, sim 1 speed 90.1, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481894.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   31.592] [t31976] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.960, 0.280)
[   31.592] [t31976] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481894 at (920.7, 942.4, 102.2), in pelvis frame (10.1, -11.3, 6.5) 16.5 cm, sim 1 speed 90.1, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481894.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   33.592] [t31976] Slot where: pawn at (923.1, 927.4, 86.4) speed 0.0, pelvis at (923.1, 927.4, 95.6) rot (-0.000, -0.000, 0.960, 0.280)
[   33.592] [t31976] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481894 at (920.7, 942.4, 102.2), in pelvis frame (10.1, -11.3, 6.5) 16.5 cm, sim 1 speed 90.7, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481894.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   33.789] [t31976] TestRoom: Shield_Buckler_3_C_2147481894 moved 28 cm since the mark, from (944, 935, 99) to (919, 949, 99)
[   33.789] [t31976] EXPECT FAIL: room_moved = 0 (is 1) - nothing moved in 10 s
[   33.898] [t31976] Slot dump Sheath_Slot_L_2: Shield_Buckler_3_C_2147481894 on NODE_AddPhysicsConstraintComponent-51 joins 'None' to 'CharacterMesh0' bone 'pelvis'; linear 1/1/1 limit 5.00 soft 0 k 0.0 c 0.0; swing 1/1 25.0/25.0 deg soft 1 k 50.0 c 5.0; twist 1 25.0 deg soft 1 k 50.0 c 5.0; no collision 1, parent dominates 1, projection 1; drives lin pos 0/0/0 vel 0 (k 50 c 1 max 0), ang slerp pos 1 vel 0 (k 50 c 1 max 0)
[   33.899] [t31976] Slot dump Sheath_Slot_L_2:   part BaseMesh (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.20 rad/s; nearest of his pelvis 3.0 cm; response to his Mesh 0, CM_Cuirass 2
[   33.900] [t31976] Slot dump Sheath_Slot_L_2:   part SubModule 2 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   33.900] [t31976] Slot dump Sheath_Slot_L_2:   part Pommel (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   33.900] [t31976] Slot dump Sheath_Slot_L_2:   part Guard (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   33.900] [t31976] Slot dump Sheath_Slot_L_2:   part Head (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   33.900] [t31976] Slot dump Sheath_Slot_L_2:   part Grip (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   33.900] [t31976] Slot dump Sheath_Slot_L_2:   part Sub Module 1 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   33.900] [t31976] Slot dump Sheath_Slot_L_2:   part Buckler (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.20 rad/s; nearest of his CM_Leg_L 3.3 cm; response to his Mesh 0, CM_Cuirass 0
```

## noanc_2: full log lines

```
[    8.258] [t35676] TestRoom: on (test_room=1); the game goes to /Game/Maps/Arenas/Map_Arena_Cellar from the first menu
[   10.252] [t35676] TestRoom: the game saves in C:\HSTest\G\user\Saved\
[   10.276] [t35676] TestRoom: the save equals the newest copy C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak; using it for this launch
[   10.276] [t35676] TestRoom: watching Function /Game/Blueprints/GameInstances/GI_Settings.GI_Settings_C:Load Game
[   12.564] [t35676] TestRoom: the game loaded the save; test values put back
[   12.793] [t35676] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   12.797] [t35676] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   12.941] [t35676] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   12.944] [t35676] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.153] [t35676] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.156] [t35676] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.120] [t35676] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.122] [t35676] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.142] [t35676] TestRoom: in the room (Willie_BP_C /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147481938)
[   17.145] [t35676] TestRoom: Willie_BP_C_2147481963 stood at (1230, 708, 86), facing him
[   17.145] [t35676] TestRoom: 1 passive foe(s)
[   17.146] [t35676] TestRoom: 44 hay bundle(s) and barrel(s) hold still (test_room_freeze_props)
[   17.147] [t35676] TestRoom: wall layout: cleared StaticMeshActor_10 (SM_Prop_Hay_Scattered_A_001) at (585, 1308, 2)
[   17.147] [t35676] TestRoom: wall layout: cleared StaticMeshActor_12 (SM_Prop_Hay_Bundle_A_001) at (560, 1273, 20)
[   17.147] [t35676] TestRoom: wall layout: cleared StaticMeshActor_13 (SM_Prop_Hay_Bundle_A_001) at (677, 1273, 17)
[   17.147] [t35676] TestRoom: wall layout: cleared StaticMeshActor_25 (SM_Prop_Cooking_Plate_002) at (943, 1401, 89)
[   17.148] [t35676] TestRoom: wall layout: cleared StaticMeshActor_23 (SM_Prop_Furniture_Table_005) at (958, 1426, 4)
[   17.148] [t35676] TestRoom: wall layout: cleared StaticMeshActor_24 (SM_Prop_Admin_Hourglass_B_001) at (990, 1423, 89)
[   17.148] [t35676] TestRoom: wall layout: cleared StaticMeshActor_56 (SM_Prop_Furniture_Stool_002) at (1042, 1468, 7)
[   17.148] [t35676] TestRoom: wall layout: candle stand at x 1100: wall/pillar face y 1468 ( 3 up: 1468 (StaticMeshActor_202); 6 up: 1470 (StaticMeshActor_202); 12 up: 1473 (StaticMeshActor_202); 30 up: 1482 (StaticMeshActor_202); 60 up: 1482 (StaticMeshActor_202); 100 up: 1482 (StaticMeshActor_202);)
[   17.148] [t35676] TestRoom: wall layout: candle stand at x 1455: wall/pillar face y 1500 ( 12 up: 1500 (StaticMeshActor_2); 30 up: 1500 (StaticMeshActor_2); 60 up: 1500 (StaticMeshActor_2); 100 up: 1500 (StaticMeshActor_2);)
[   17.148] [t35676] TestRoom: wall layout: candle stand at x 745: wall/pillar face y 1500 ( 6 up: 1500 (StaticMeshActor_0); 12 up: 1500 (StaticMeshActor_0); 30 up: 1500 (StaticMeshActor_0); 60 up: 1500 (StaticMeshActor_0); 100 up: 1500 (StaticMeshActor_0);)
[   17.149] [t35676] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   17.149] [t35676] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: actor (root) at (840, 1451, 6), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   17.149] [t35676] TestRoom: wall layout: candle stand at x 1100: (1100, 1415), 53 cm off the face behind it (y 1468); ground under its feet 1.0 to 8.2 (floor 3.6)
[   17.150] [t35676] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   17.150] [t35676] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: actor (root) at (1100, 1415, 11), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   17.150] [t35676] TestRoom: wall layout: light over the candle stand SpotLight_16 moved with it
[   17.150] [t35676] TestRoom: wall layout: light over the candle stand SpotLight_6 moved with it
[   17.150] [t35676] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: colliding bounds (1047, 1366, 9)..(1149, 1465, 168)
[   17.150] [t35676] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: actor (root) at (1100, 1415, 11), its stand mesh Holder at (1100, 1415, 10) simulating 0, attached to nothing; 3 candle(s) on it
[   17.150] [t35676] TestRoom: wall layout: map's candle stand BP_Prop_Light_Candle_Stand_001_C_0 moved from (840, 1451) to (1100, 1415); 2 of 2 light(s) over it went with it
[   17.150] [t35676] TestRoom: wall layout: candle stand at x 1455: (1455, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 8.0 (floor 3.6)
[   17.152] [t35676] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481891 copy: colliding bounds (1406, 1398, 11)..(1504, 1496, 168)
[   17.152] [t35676] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481891 copy: actor (root) at (1455, 1447, 11), its stand mesh Holder at (1455, 1447, 11) simulating 0, attached to nothing; 3 candle(s) on it
[   17.152] [t35676] TestRoom: wall layout: candle stand at x 745: (745, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 6.2 (floor 3.6)
[   17.153] [t35676] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481886 copy: colliding bounds (696, 1398, 9)..(794, 1496, 166)
[   17.153] [t35676] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481886 copy: actor (root) at (745, 1447, 9), its stand mesh Holder at (745, 1447, 9) simulating 0, attached to nothing; 3 candle(s) on it
[   17.153] [t35676] TestRoom: wall layout: north wall face at y 1500; 7 loose thing(s) cleared off the strip
[   17.153] [t35676] TestRoom: weapon table StaticMeshActor_2147481881 at (950, 1425, 4) (static)
[   17.153] [t35676] TestRoom: weapon table StaticMeshActor_2147481880 at (1250, 1425, 4) (static)
[   17.173] [t35676] TestRoom: sword 1H (tier 2) made at (1005, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481872)
[   17.173] [t35676] TestRoom: ModularWeaponBP_C_2147481872 laid down: surface z 103.6 (7 of 7 traces), moved -12.5 cm
[   17.176] [t35676] TestRoom: sword 2H (tier 4) made at (975, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481851)
[   17.177] [t35676] TestRoom: ModularWeaponBP_C_2147481851 laid down: surface z 103.7 (7 of 7 traces), moved 2.4 cm
[   17.179] [t35676] TestRoom: mace 1H (tier 4) made at (1005, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481833)
[   17.179] [t35676] TestRoom: ModularWeaponBP_C_2147481833 laid down: surface z 103.7 (7 of 7 traces), moved -15.3 cm
[   17.180] [t35676] TestRoom: mace 2H: the game has none at tier 7
[   17.183] [t35676] TestRoom: mace 2H (tier 6) made at (975, 1441, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481821)
[   17.183] [t35676] TestRoom: ModularWeaponBP_C_2147481821 laid down: surface z 103.8 (7 of 7 traces), moved -15.1 cm
[   17.185] [t35676] TestRoom: shield (tier 0) made at (950, 1457, 124): BP_Weapon_Tool_Lid_A_C (BP_Weapon_Tool_Lid_A_C_2147481813)
[   17.185] [t35676] TestRoom: BP_Weapon_Tool_Lid_A_C_2147481813 laid on its face: heights 29 / 29 / 9 cm, took 2
[   17.185] [t35676] TestRoom: BP_Weapon_Tool_Lid_A_C_2147481813 laid down: surface z 103.8 (7 of 7 traces), moved -18.4 cm
[   17.187] [t35676] TestRoom: hafted 1H (tier 6) made at (1305, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481807)
[   17.187] [t35676] TestRoom: ModularWeaponBP_C_2147481807 laid down: surface z 103.6 (7 of 7 traces), moved -7.5 cm
[   17.189] [t35676] TestRoom: hafted 2H (tier 5) made at (1275, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481796)
[   17.190] [t35676] TestRoom: ModularWeaponBP_C_2147481796 laid down: surface z 103.7 (7 of 7 traces), moved -7.3 cm
[   17.192] [t35676] TestRoom: polearm (tier 7) made at (1305, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481785)
[   17.192] [t35676] TestRoom: ModularWeaponBP_C_2147481785 laid down: surface z 103.7 (7 of 7 traces), moved -16.1 cm
[   17.192] [t35676] TestRoom: ModularWeaponBP_C_2147481785 slid -39 cm along the table (216 cm long, centre 34 from the table's middle, centre of mass 65)
[   17.193] [t35676] TestRoom: secondary (tier 5) made at (1275, 1441, 124): ModularWeaponBP_Axe_Hulbat_C_002_C (ModularWeaponBP_Axe_Hulbat_C_002_C_2147481777)
[   17.194] [t35676] TestRoom: ModularWeaponBP_Axe_Hulbat_C_002_C_2147481777 laid down: surface z 103.8 (7 of 7 traces), moved -5.1 cm
[   17.200] [t35676] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   17.200] [t35676] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   17.200] [t35676] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   17.200] [t35676] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   17.200] [t35676] TestRoom: weapon board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   17.200] [t35676] TestRoom: weapon page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   17.201] [t35676] TestRoom: text colour 255,170,40: SetTextRenderColor ran (param found), property written, now 255,170,40
[   17.201] [t35676] TestRoom: text colour 255,238,200: SetTextRenderColor ran (param found), property written, now 255,238,200
[   17.201] [t35676] TestRoom: weapon book at (815, 1455, 4), page centre (815, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   17.201] [t35676] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   17.201] [t35676] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   17.201] [t35676] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   17.201] [t35676] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   17.201] [t35676] TestRoom: Willie board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   17.201] [t35676] TestRoom: Willie page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   17.202] [t35676] TestRoom: Willie book at (1385, 1455, 4), page centre (1385, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   17.202] [t35676] TestRoom: room put up in 58 ms
[   17.202] [t35676] TestRoom: respawn: watching Function /Game/UI/UI_WinScreen.UI_WinScreen_C:Construct
[   17.202] [t35676] TestRoom: respawn: Enemy Count 1 -> 100 (the match is never won while foes respawn)
[   17.322] [t35676] TestRoom: watch +0.18 s: ModularWeaponBP_C_2147481807 moved 3 cm to (1306, 1393, 113)
[   17.378] [t35676] TestRoom: watch +0.23 s: ModularWeaponBP_C_2147481807 moved 5 cm to (1306, 1393, 107)
[   17.378] [t35676] TestRoom: watch +0.23 s: ModularWeaponBP_C_2147481796 moved 4 cm to (1276, 1409, 111)
[   17.558] [t35676] TestRoom: 1 foe(s) back to physics
[   18.558] [t35676] TestRoom: SkeletalMeshComponent /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147481963.CharacterMesh0 settled, pelvis at (1232, 708, 88)
[   18.752] [t35676] TestRoom: the room is ready
[   23.586] [t35676] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.149, 0.989)
[   23.586] [t35676] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481893 at (1022.9, 700.1, 102.2), in pelvis frame (10.1, -11.4, 6.5) 16.5 cm, sim 1 speed 89.8, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481893.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   23.684] [t35676] EXPECT PASS: room_mark > 0 (is 11) - marked the weapons
[   23.766] [t35676] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.149, 0.989)
[   23.766] [t35676] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481893 at (1022.9, 700.1, 102.2), in pelvis frame (10.1, -11.3, 6.5) 16.5 cm, sim 1 speed 90.3, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481893.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   24.266] [t35676] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.149, 0.989)
[   24.266] [t35676] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481893 at (1022.9, 700.1, 102.2), in pelvis frame (10.1, -11.3, 6.5) 16.5 cm, sim 1 speed 90.8, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481893.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   24.766] [t35676] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.149, 0.989)
[   24.766] [t35676] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481893 at (1022.9, 700.2, 102.2), in pelvis frame (10.1, -11.3, 6.5) 16.5 cm, sim 1 speed 91.1, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481893.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   25.266] [t35676] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.185, 0.983)
[   25.266] [t35676] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481893 at (1023.0, 700.3, 102.2), in pelvis frame (9.4, -11.9, 6.5) 16.5 cm, sim 1 speed 92.3, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481893.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   25.766] [t35676] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.744, 0.668)
[   25.766] [t35676] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481893 at (1020.6, 719.8, 102.2), in pelvis frame (10.6, -11.9, 6.6) 17.3 cm, sim 1 speed 118.1, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481893.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   26.266] [t35676] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.756, 0.654)
[   26.266] [t35676] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481893 at (1019.7, 719.8, 102.2), in pelvis frame (10.3, -11.4, 6.6) 16.7 cm, sim 1 speed 90.1, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481893.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   26.683] [t35676] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.756, 0.654)
[   26.683] [t35676] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481893 at (1019.8, 719.6, 102.2), in pelvis frame (10.0, -11.5, 6.6) 16.6 cm, sim 1 speed 91.5, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481893.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   26.726] [t35676] TestRoom: Shield_Buckler_3_C_2147481893 moved 29 cm since the mark, from (1029, 697, 99) to (1023, 725, 99)
[   26.726] [t35676] EXPECT FAIL: room_moved = 0 (is 1) - nothing moved in 3 s (as room_built)
[   27.766] [t35676] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.756, 0.654)
[   27.766] [t35676] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481893 at (1019.5, 719.7, 102.3), in pelvis frame (10.2, -11.2, 6.6) 16.5 cm, sim 1 speed 86.7, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481893.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   29.267] [t35676] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.756, 0.654)
[   29.267] [t35676] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481893 at (1019.7, 719.6, 102.2), in pelvis frame (10.0, -11.4, 6.6) 16.5 cm, sim 1 speed 89.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481893.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   31.267] [t35676] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.756, 0.654)
[   31.267] [t35676] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481893 at (1019.6, 719.6, 102.2), in pelvis frame (10.1, -11.3, 6.5) 16.5 cm, sim 1 speed 90.3, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481893.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   33.267] [t35676] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.756, 0.654)
[   33.267] [t35676] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481893 at (1019.6, 719.6, 102.2), in pelvis frame (10.1, -11.3, 6.5) 16.5 cm, sim 1 speed 91.5, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481893.BaseMesh[None] - Willie_BP_C_2147481938.CharacterMesh0[pelvis]
[   33.477] [t35676] TestRoom: Shield_Buckler_3_C_2147481893 moved 29 cm since the mark, from (1029, 697, 99) to (1024, 725, 99)
[   33.477] [t35676] EXPECT FAIL: room_moved = 0 (is 1) - nothing moved in 10 s
[   33.587] [t35676] Slot dump Sheath_Slot_L_2: Shield_Buckler_3_C_2147481893 on NODE_AddPhysicsConstraintComponent-51 joins 'None' to 'CharacterMesh0' bone 'pelvis'; linear 1/1/1 limit 5.00 soft 0 k 0.0 c 0.0; swing 1/1 25.0/25.0 deg soft 1 k 50.0 c 5.0; twist 1 25.0 deg soft 1 k 50.0 c 5.0; no collision 1, parent dominates 1, projection 1; drives lin pos 0/0/0 vel 0 (k 50 c 1 max 0), ang slerp pos 1 vel 0 (k 50 c 1 max 0)
[   33.588] [t35676] Slot dump Sheath_Slot_L_2:   part BaseMesh (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.24 rad/s; nearest of his pelvis 3.0 cm; response to his Mesh 0, CM_Cuirass 2
[   33.588] [t35676] Slot dump Sheath_Slot_L_2:   part SubModule 2 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   33.588] [t35676] Slot dump Sheath_Slot_L_2:   part Pommel (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   33.588] [t35676] Slot dump Sheath_Slot_L_2:   part Guard (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   33.588] [t35676] Slot dump Sheath_Slot_L_2:   part Head (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   33.588] [t35676] Slot dump Sheath_Slot_L_2:   part Grip (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   33.589] [t35676] Slot dump Sheath_Slot_L_2:   part Sub Module 1 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   33.589] [t35676] Slot dump Sheath_Slot_L_2:   part Buckler (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.24 rad/s; nearest of his CM_Leg_L 3.3 cm; response to his Mesh 0, CM_Cuirass 0
```

## noanc_2-fresh: full log lines

```
[    8.947] [t33180] TestRoom: on (test_room=1); the game goes to /Game/Maps/Arenas/Map_Arena_Cellar from the first menu
[   10.956] [t33180] TestRoom: the game saves in C:\HSTest\G\user\Saved\
[   10.981] [t33180] TestRoom: the save equals the newest copy C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak; using it for this launch
[   10.982] [t33180] TestRoom: watching Function /Game/Blueprints/GameInstances/GI_Settings.GI_Settings_C:Load Game
[   13.308] [t33180] TestRoom: the game loaded the save; test values put back
[   13.592] [t33180] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.596] [t33180] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.773] [t33180] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.777] [t33180] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.117] [t33180] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.121] [t33180] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   15.044] [t33180] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   15.048] [t33180] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   15.075] [t33180] TestRoom: in the room (Willie_BP_C /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147481989)
[   18.081] [t33180] TestRoom: Willie_BP_C_2147482014 stood at (305, 887, 86), facing him
[   18.081] [t33180] TestRoom: 1 passive foe(s)
[   18.083] [t33180] TestRoom: 44 hay bundle(s) and barrel(s) hold still (test_room_freeze_props)
[   18.083] [t33180] TestRoom: wall layout: cleared StaticMeshActor_10 (SM_Prop_Hay_Scattered_A_001) at (585, 1308, 2)
[   18.083] [t33180] TestRoom: wall layout: cleared StaticMeshActor_13 (SM_Prop_Hay_Bundle_A_001) at (675, 1273, 16)
[   18.083] [t33180] TestRoom: wall layout: cleared StaticMeshActor_25 (SM_Prop_Cooking_Plate_002) at (943, 1401, 89)
[   18.085] [t33180] TestRoom: wall layout: cleared StaticMeshActor_23 (SM_Prop_Furniture_Table_005) at (958, 1426, 4)
[   18.085] [t33180] TestRoom: wall layout: cleared StaticMeshActor_24 (SM_Prop_Admin_Hourglass_B_001) at (990, 1423, 89)
[   18.085] [t33180] TestRoom: wall layout: cleared StaticMeshActor_56 (SM_Prop_Furniture_Stool_002) at (1044, 1469, 10)
[   18.087] [t33180] TestRoom: wall layout: candle stand at x 1100: wall/pillar face y 1468 ( 3 up: 1468 (StaticMeshActor_202); 6 up: 1470 (StaticMeshActor_202); 12 up: 1473 (StaticMeshActor_202); 30 up: 1482 (StaticMeshActor_202); 60 up: 1482 (StaticMeshActor_202); 100 up: 1482 (StaticMeshActor_202);)
[   18.087] [t33180] TestRoom: wall layout: candle stand at x 1455: wall/pillar face y 1500 ( 12 up: 1500 (StaticMeshActor_2); 30 up: 1500 (StaticMeshActor_2); 60 up: 1500 (StaticMeshActor_2); 100 up: 1500 (StaticMeshActor_2);)
[   18.088] [t33180] TestRoom: wall layout: candle stand at x 745: wall/pillar face y 1500 ( 6 up: 1500 (StaticMeshActor_0); 12 up: 1500 (StaticMeshActor_0); 30 up: 1500 (StaticMeshActor_0); 60 up: 1500 (StaticMeshActor_0); 100 up: 1500 (StaticMeshActor_0);)
[   18.089] [t33180] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   18.089] [t33180] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: actor (root) at (840, 1451, 6), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   18.090] [t33180] TestRoom: wall layout: candle stand at x 1100: (1100, 1415), 53 cm off the face behind it (y 1468); ground under its feet 1.0 to 8.2 (floor 3.6)
[   18.091] [t33180] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   18.091] [t33180] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: actor (root) at (1100, 1415, 11), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   18.091] [t33180] TestRoom: wall layout: light over the candle stand SpotLight_16 moved with it
[   18.091] [t33180] TestRoom: wall layout: light over the candle stand SpotLight_6 moved with it
[   18.092] [t33180] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: colliding bounds (1047, 1366, 9)..(1149, 1465, 168)
[   18.092] [t33180] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: actor (root) at (1100, 1415, 11), its stand mesh Holder at (1100, 1415, 10) simulating 0, attached to nothing; 3 candle(s) on it
[   18.092] [t33180] TestRoom: wall layout: map's candle stand BP_Prop_Light_Candle_Stand_001_C_0 moved from (840, 1451) to (1100, 1415); 2 of 2 light(s) over it went with it
[   18.092] [t33180] TestRoom: wall layout: candle stand at x 1455: (1455, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 8.0 (floor 3.6)
[   18.095] [t33180] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481939 copy: colliding bounds (1406, 1398, 11)..(1504, 1496, 168)
[   18.095] [t33180] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481939 copy: actor (root) at (1455, 1447, 11), its stand mesh Holder at (1455, 1447, 11) simulating 0, attached to nothing; 3 candle(s) on it
[   18.096] [t33180] TestRoom: wall layout: candle stand at x 745: (745, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 6.2 (floor 3.6)
[   18.098] [t33180] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481934 copy: colliding bounds (696, 1398, 9)..(794, 1496, 166)
[   18.098] [t33180] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481934 copy: actor (root) at (745, 1447, 9), its stand mesh Holder at (745, 1447, 9) simulating 0, attached to nothing; 3 candle(s) on it
[   18.098] [t33180] TestRoom: wall layout: north wall face at y 1500; 6 loose thing(s) cleared off the strip
[   18.098] [t33180] TestRoom: weapon table StaticMeshActor_2147481929 at (950, 1425, 4) (static)
[   18.099] [t33180] TestRoom: weapon table StaticMeshActor_2147481928 at (1250, 1425, 4) (static)
[   18.152] [t33180] TestRoom: sword 1H (tier 4) made at (1005, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481915)
[   18.152] [t33180] TestRoom: ModularWeaponBP_C_2147481915 laid down: surface z 103.6 (7 of 7 traces), moved -9.8 cm
[   18.157] [t33180] TestRoom: sword 2H (tier 6) made at (975, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481889)
[   18.157] [t33180] TestRoom: ModularWeaponBP_C_2147481889 laid down: surface z 103.7 (7 of 7 traces), moved 0.9 cm
[   18.158] [t33180] TestRoom: mace 1H: the game has none at tier 0
[   18.158] [t33180] TestRoom: mace 1H: the game has none at tier 1
[   18.162] [t33180] TestRoom: mace 1H (tier 2) made at (1005, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481869)
[   18.162] [t33180] TestRoom: ModularWeaponBP_C_2147481869 laid down: surface z 103.7 (7 of 7 traces), moved -16.7 cm
[   18.165] [t33180] TestRoom: mace 2H (tier 4) made at (975, 1441, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481858)
[   18.166] [t33180] TestRoom: ModularWeaponBP_C_2147481858 laid down: surface z 103.8 (7 of 7 traces), moved -15.5 cm
[   18.168] [t33180] TestRoom: shield (tier 1) made at (950, 1457, 124): BP_Weapon_Improv_Barrel_Lid_Small_C (BP_Weapon_Improv_Barrel_Lid_Small_C_2147481850)
[   18.168] [t33180] TestRoom: BP_Weapon_Improv_Barrel_Lid_Small_C_2147481850 laid on its face: heights 47 / 46 / 7 cm, took 2
[   18.169] [t33180] TestRoom: BP_Weapon_Improv_Barrel_Lid_Small_C_2147481850 laid down: surface z 103.8 (7 of 7 traces), moved -18.4 cm
[   18.172] [t33180] TestRoom: hafted 1H (tier 4) made at (1305, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481844)
[   18.173] [t33180] TestRoom: ModularWeaponBP_C_2147481844 laid down: surface z 103.6 (7 of 7 traces), moved -12.1 cm
[   18.176] [t33180] TestRoom: hafted 2H (tier 3) made at (1275, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481833)
[   18.176] [t33180] TestRoom: ModularWeaponBP_C_2147481833 laid down: surface z 103.7 (7 of 7 traces), moved -7.5 cm
[   18.181] [t33180] TestRoom: polearm (tier 5) made at (1305, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481816)
[   18.181] [t33180] TestRoom: ModularWeaponBP_C_2147481816 laid down: surface z 103.8 (7 of 7 traces), moved -12.6 cm
[   18.185] [t33180] TestRoom: secondary (tier 0) made at (1275, 1441, 124): BP_Weapon_Tool_Axe_D_C (BP_Weapon_Tool_Axe_D_C_2147481802)
[   18.185] [t33180] TestRoom: BP_Weapon_Tool_Axe_D_C_2147481802 laid down: surface z 103.8 (7 of 7 traces), moved -1.0 cm
[   18.199] [t33180] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   18.199] [t33180] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   18.199] [t33180] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   18.199] [t33180] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   18.199] [t33180] TestRoom: weapon board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   18.201] [t33180] TestRoom: weapon page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   18.202] [t33180] TestRoom: text colour 255,170,40: SetTextRenderColor ran (param found), property written, now 255,170,40
[   18.202] [t33180] TestRoom: text colour 255,238,200: SetTextRenderColor ran (param found), property written, now 255,238,200
[   18.202] [t33180] TestRoom: weapon book at (815, 1455, 4), page centre (815, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   18.202] [t33180] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   18.202] [t33180] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   18.202] [t33180] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   18.202] [t33180] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   18.202] [t33180] TestRoom: Willie board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   18.203] [t33180] TestRoom: Willie page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   18.203] [t33180] TestRoom: Willie book at (1385, 1455, 4), page centre (1385, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   18.203] [t33180] TestRoom: room put up in 124 ms
[   18.204] [t33180] TestRoom: respawn: watching Function /Game/UI/UI_WinScreen.UI_WinScreen_C:Construct
[   18.204] [t33180] TestRoom: respawn: Enemy Count 1 -> 100 (the match is never won while foes respawn)
[   18.396] [t33180] TestRoom: watch +0.32 s: ModularWeaponBP_C_2147481833 moved 4 cm to (1276, 1409, 109)
[   18.492] [t33180] TestRoom: 1 foe(s) back to physics
[   19.126] [t33180] TestRoom: watch +1.05 s: BP_Weapon_Tool_Axe_D_C_2147481802 moved 3 cm to (1281, 1449, 109)
[   19.348] [t33180] TestRoom: watch +1.27 s: BP_Weapon_Tool_Axe_D_C_2147481802 moved 3 cm to (1282, 1448, 106)
[   19.486] [t33180] TestRoom: SkeletalMeshComponent /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147482014.CharacterMesh0 settled, pelvis at (302, 888, 86)
[   19.680] [t33180] TestRoom: the room is ready
[   24.551] [t33180] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.989, 0.148)
[   24.552] [t33180] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481941 at (419.8, 715.9, 102.1), in pelvis frame (10.1, -11.4, 6.5) 16.5 cm, sim 1 speed 94.3, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481941.BaseMesh[None] - Willie_BP_C_2147481989.CharacterMesh0[pelvis]
[   24.637] [t33180] EXPECT PASS: room_mark > 0 (is 11) - marked the weapons
[   24.732] [t33180] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.989, 0.148)
[   24.732] [t33180] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481941 at (419.8, 715.9, 102.2), in pelvis frame (10.1, -11.3, 6.5) 16.5 cm, sim 1 speed 92.8, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481941.BaseMesh[None] - Willie_BP_C_2147481989.CharacterMesh0[pelvis]
[   25.232] [t33180] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.989, 0.148)
[   25.232] [t33180] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481941 at (419.8, 715.9, 102.2), in pelvis frame (10.1, -11.3, 6.5) 16.5 cm, sim 1 speed 92.3, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481941.BaseMesh[None] - Willie_BP_C_2147481989.CharacterMesh0[pelvis]
[   25.732] [t33180] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.707, 0.707)
[   25.732] [t33180] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481941 at (420.7, 697.5, 102.2), in pelvis frame (10.5, -12.1, 6.6) 17.3 cm, sim 1 speed 119.8, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481941.BaseMesh[None] - Willie_BP_C_2147481989.CharacterMesh0[pelvis]
[   26.232] [t33180] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.654, 0.756)
[   26.232] [t33180] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481941 at (423.1, 696.2, 102.2), in pelvis frame (10.3, -11.3, 6.6) 16.6 cm, sim 1 speed 90.3, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481941.BaseMesh[None] - Willie_BP_C_2147481989.CharacterMesh0[pelvis]
[   26.732] [t33180] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.654, 0.756)
[   26.732] [t33180] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481941 at (422.9, 696.3, 102.2), in pelvis frame (10.1, -11.4, 6.6) 16.6 cm, sim 1 speed 91.1, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481941.BaseMesh[None] - Willie_BP_C_2147481989.CharacterMesh0[pelvis]
[   27.232] [t33180] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.654, 0.756)
[   27.232] [t33180] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481941 at (422.9, 696.4, 102.2), in pelvis frame (10.1, -11.4, 6.6) 16.6 cm, sim 1 speed 88.3, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481941.BaseMesh[None] - Willie_BP_C_2147481989.CharacterMesh0[pelvis]
[   27.635] [t33180] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.654, 0.756)
[   27.635] [t33180] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481941 at (423.0, 696.3, 102.2), in pelvis frame (10.1, -11.4, 6.6) 16.6 cm, sim 1 speed 88.4, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481941.BaseMesh[None] - Willie_BP_C_2147481989.CharacterMesh0[pelvis]
[   27.691] [t33180] TestRoom: Shield_Buckler_3_C_2147481941 moved 29 cm since the mark, from (414, 719, 99) to (420, 690, 99)
[   27.692] [t33180] EXPECT FAIL: room_moved = 0 (is 1) - nothing moved in 3 s (as room_built)
[   28.732] [t33180] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.654, 0.756)
[   28.732] [t33180] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481941 at (423.1, 696.3, 102.2), in pelvis frame (10.2, -11.3, 6.6) 16.5 cm, sim 1 speed 87.3, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481941.BaseMesh[None] - Willie_BP_C_2147481989.CharacterMesh0[pelvis]
[   30.240] [t33180] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.654, 0.756)
[   30.240] [t33180] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481941 at (423.0, 696.4, 102.2), in pelvis frame (10.1, -11.3, 6.5) 16.5 cm, sim 1 speed 91.4, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481941.BaseMesh[None] - Willie_BP_C_2147481989.CharacterMesh0[pelvis]
[   32.229] [t33180] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.654, 0.756)
[   32.229] [t33180] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481941 at (422.9, 696.4, 102.4), in pelvis frame (10.0, -11.4, 6.8) 16.6 cm, sim 1 speed 49.7, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481941.BaseMesh[None] - Willie_BP_C_2147481989.CharacterMesh0[pelvis]
[   34.240] [t33180] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.654, 0.756)
[   34.240] [t33180] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481941 at (423.1, 696.4, 102.2), in pelvis frame (10.1, -11.3, 6.5) 16.5 cm, sim 1 speed 93.2, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481941.BaseMesh[None] - Willie_BP_C_2147481989.CharacterMesh0[pelvis]
[   34.437] [t33180] TestRoom: Shield_Buckler_3_C_2147481941 moved 29 cm since the mark, from (414, 719, 99) to (419, 691, 99)
[   34.437] [t33180] EXPECT FAIL: room_moved = 0 (is 1) - nothing moved in 10 s
[   34.546] [t33180] Slot dump Sheath_Slot_L_2: Shield_Buckler_3_C_2147481941 on NODE_AddPhysicsConstraintComponent-51 joins 'None' to 'CharacterMesh0' bone 'pelvis'; linear 1/1/1 limit 5.00 soft 0 k 0.0 c 0.0; swing 1/1 25.0/25.0 deg soft 1 k 50.0 c 5.0; twist 1 25.0 deg soft 1 k 50.0 c 5.0; no collision 1, parent dominates 1, projection 1; drives lin pos 0/0/0 vel 0 (k 50 c 1 max 0), ang slerp pos 1 vel 0 (k 50 c 1 max 0)
[   34.546] [t33180] Slot dump Sheath_Slot_L_2:   part BaseMesh (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.23 rad/s; nearest of his pelvis 3.0 cm; response to his Mesh 0, CM_Cuirass 2
[   34.546] [t33180] Slot dump Sheath_Slot_L_2:   part SubModule 2 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.547] [t33180] Slot dump Sheath_Slot_L_2:   part Pommel (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.547] [t33180] Slot dump Sheath_Slot_L_2:   part Guard (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.547] [t33180] Slot dump Sheath_Slot_L_2:   part Head (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.547] [t33180] Slot dump Sheath_Slot_L_2:   part Grip (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.547] [t33180] Slot dump Sheath_Slot_L_2:   part Sub Module 1 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.547] [t33180] Slot dump Sheath_Slot_L_2:   part Buckler (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.23 rad/s; nearest of his CM_Leg_L 3.3 cm; response to his Mesh 0, CM_Cuirass 0
```

## vr_1: full log lines

```
[   10.262] [t45452] TestRoom: on (test_room=1); the game goes to /Game/Maps/Arenas/Map_Arena_Cellar from the first menu
[   12.265] [t45452] TestRoom: the game saves in C:\HSTest\G\user\Saved\
[   12.293] [t45452] TestRoom: the save equals the newest copy C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak; using it for this launch
[   12.293] [t45452] TestRoom: watching Function /Game/Blueprints/GameInstances/GI_Settings.GI_Settings_C:Load Game
[   14.595] [t45452] TestRoom: the game loaded the save; test values put back
[   14.838] [t45452] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.842] [t45452] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.998] [t45452] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   15.002] [t45452] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   15.212] [t45452] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   15.216] [t45452] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   16.209] [t45452] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   16.212] [t45452] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   16.235] [t45452] TestRoom: in the room (Willie_BP_C /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147481987)
[   17.251] [t45452] Falling (the game's): Free Fall Rate 0.14, Activate Constraint 1, Feet Near Ground 1, R/L Foot Near Ground 0/0, Blocking Hit R/L 1/1, Constraint Rate 0.99, Ass touching ground 0
[   17.753] [t45452] Slot anchor: a kinematic sphere carried by his pelvis, at his Mesh's place against it (0.0, 0.0, -92.1) cm, scale 0.960
[   17.753] [t45452] Slot anchor: NODE_AddPhysicsConstraintComponent-51 (Shield_Buckler_3_C_2147481942.BaseMesh) now held by the kinematic anchor carried by his pelvis, not his body (1)
[   19.239] [t45452] TestRoom: Willie_BP_C_2147482012 stood at (1089, 503, 86), facing him
[   19.239] [t45452] TestRoom: 1 passive foe(s)
[   19.240] [t45452] TestRoom: 44 hay bundle(s) and barrel(s) hold still (test_room_freeze_props)
[   19.240] [t45452] TestRoom: wall layout: cleared StaticMeshActor_10 (SM_Prop_Hay_Scattered_A_001) at (585, 1308, 2)
[   19.240] [t45452] TestRoom: wall layout: cleared StaticMeshActor_13 (SM_Prop_Hay_Bundle_A_001) at (676, 1273, 16)
[   19.240] [t45452] TestRoom: wall layout: cleared StaticMeshActor_25 (SM_Prop_Cooking_Plate_002) at (943, 1401, 89)
[   19.241] [t45452] TestRoom: wall layout: cleared StaticMeshActor_23 (SM_Prop_Furniture_Table_005) at (958, 1426, 4)
[   19.241] [t45452] TestRoom: wall layout: cleared StaticMeshActor_24 (SM_Prop_Admin_Hourglass_B_001) at (990, 1423, 89)
[   19.241] [t45452] TestRoom: wall layout: cleared StaticMeshActor_56 (SM_Prop_Furniture_Stool_002) at (1042, 1467, 8)
[   19.242] [t45452] TestRoom: wall layout: candle stand at x 1100: wall/pillar face y 1468 ( 3 up: 1468 (StaticMeshActor_202); 6 up: 1470 (StaticMeshActor_202); 12 up: 1473 (StaticMeshActor_202); 30 up: 1482 (StaticMeshActor_202); 60 up: 1482 (StaticMeshActor_202); 100 up: 1482 (StaticMeshActor_202);)
[   19.242] [t45452] TestRoom: wall layout: candle stand at x 1455: wall/pillar face y 1500 ( 12 up: 1500 (StaticMeshActor_2); 30 up: 1500 (StaticMeshActor_2); 60 up: 1500 (StaticMeshActor_2); 100 up: 1500 (StaticMeshActor_2);)
[   19.242] [t45452] TestRoom: wall layout: candle stand at x 745: wall/pillar face y 1500 ( 6 up: 1500 (StaticMeshActor_0); 12 up: 1500 (StaticMeshActor_0); 30 up: 1500 (StaticMeshActor_0); 60 up: 1500 (StaticMeshActor_0); 100 up: 1500 (StaticMeshActor_0);)
[   19.243] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   19.243] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: actor (root) at (840, 1451, 6), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   19.243] [t45452] TestRoom: wall layout: candle stand at x 1100: (1100, 1415), 53 cm off the face behind it (y 1468); ground under its feet 1.0 to 8.2 (floor 3.6)
[   19.244] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   19.244] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: actor (root) at (1100, 1415, 11), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   19.244] [t45452] TestRoom: wall layout: light over the candle stand SpotLight_16 moved with it
[   19.244] [t45452] TestRoom: wall layout: light over the candle stand SpotLight_6 moved with it
[   19.245] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: colliding bounds (1047, 1366, 9)..(1149, 1465, 168)
[   19.245] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: actor (root) at (1100, 1415, 11), its stand mesh Holder at (1100, 1415, 10) simulating 0, attached to nothing; 3 candle(s) on it
[   19.245] [t45452] TestRoom: wall layout: map's candle stand BP_Prop_Light_Candle_Stand_001_C_0 moved from (840, 1451) to (1100, 1415); 2 of 2 light(s) over it went with it
[   19.245] [t45452] TestRoom: wall layout: candle stand at x 1455: (1455, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 8.0 (floor 3.6)
[   19.246] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481937 copy: colliding bounds (1406, 1398, 11)..(1504, 1496, 168)
[   19.246] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481937 copy: actor (root) at (1455, 1447, 11), its stand mesh Holder at (1455, 1447, 11) simulating 0, attached to nothing; 3 candle(s) on it
[   19.246] [t45452] TestRoom: wall layout: candle stand at x 745: (745, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 6.2 (floor 3.6)
[   19.248] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481932 copy: colliding bounds (696, 1398, 9)..(794, 1496, 166)
[   19.248] [t45452] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481932 copy: actor (root) at (745, 1447, 9), its stand mesh Holder at (745, 1447, 9) simulating 0, attached to nothing; 3 candle(s) on it
[   19.248] [t45452] TestRoom: wall layout: north wall face at y 1500; 6 loose thing(s) cleared off the strip
[   19.248] [t45452] TestRoom: weapon table StaticMeshActor_2147481927 at (950, 1425, 4) (static)
[   19.248] [t45452] TestRoom: weapon table StaticMeshActor_2147481926 at (1250, 1425, 4) (static)
[   19.276] [t45452] TestRoom: sword 1H (tier 3) made at (1005, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481918)
[   19.276] [t45452] TestRoom: ModularWeaponBP_C_2147481918 laid down: surface z 103.6 (7 of 7 traces), moved -12.6 cm
[   19.280] [t45452] TestRoom: sword 2H (tier 4) made at (975, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481898)
[   19.280] [t45452] TestRoom: ModularWeaponBP_C_2147481898 laid down: surface z 103.7 (7 of 7 traces), moved 2.0 cm
[   19.283] [t45452] TestRoom: mace 1H (tier 4) made at (1005, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481880)
[   19.283] [t45452] TestRoom: ModularWeaponBP_C_2147481880 laid down: surface z 103.7 (7 of 7 traces), moved -15.4 cm
[   19.286] [t45452] TestRoom: mace 2H (tier 6) made at (975, 1441, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481869)
[   19.287] [t45452] TestRoom: ModularWeaponBP_C_2147481869 laid down: surface z 103.8 (7 of 7 traces), moved -13.6 cm
[   19.289] [t45452] TestRoom: shield (tier 5) made at (950, 1457, 124): Shield_Pavise_Tower_C (Shield_Pavise_Tower_C_2147481861)
[   19.289] [t45452] TestRoom: Shield_Pavise_Tower_C_2147481861 laid on its face: heights 129 / 22 / 54 cm, took 1
[   19.289] [t45452] TestRoom: Shield_Pavise_Tower_C_2147481861 laid down: surface z 143.5 (7 of 7 traces), moved 24.6 cm
[   19.293] [t45452] TestRoom: hafted 1H (tier 5) made at (1305, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481854)
[   19.293] [t45452] TestRoom: ModularWeaponBP_C_2147481854 laid down: surface z 103.6 (7 of 7 traces), moved -12.2 cm
[   19.297] [t45452] TestRoom: hafted 2H (tier 4) made at (1275, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481843)
[   19.297] [t45452] TestRoom: ModularWeaponBP_C_2147481843 laid down: surface z 103.7 (7 of 7 traces), moved -13.7 cm
[   19.300] [t45452] TestRoom: polearm (tier 7) made at (1305, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481832)
[   19.300] [t45452] TestRoom: ModularWeaponBP_C_2147481832 laid down: surface z 103.7 (7 of 7 traces), moved -11.0 cm
[   19.300] [t45452] TestRoom: ModularWeaponBP_C_2147481832 slid -33 cm along the table (205 cm long, centre 29 from the table's middle, centre of mass 65)
[   19.302] [t45452] TestRoom: secondary (tier 1) made at (1275, 1441, 124): BP_Weapon_Tool_Sickle_D_C (BP_Weapon_Tool_Sickle_D_C_2147481824)
[   19.302] [t45452] TestRoom: BP_Weapon_Tool_Sickle_D_C_2147481824 laid down: surface z 103.8 (7 of 7 traces), moved -11.0 cm
[   19.312] [t45452] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   19.312] [t45452] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   19.312] [t45452] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   19.312] [t45452] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   19.312] [t45452] TestRoom: weapon board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   19.312] [t45452] TestRoom: weapon page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   19.313] [t45452] TestRoom: text colour 255,170,40: SetTextRenderColor ran (param found), property written, now 255,170,40
[   19.313] [t45452] TestRoom: text colour 255,238,200: SetTextRenderColor ran (param found), property written, now 255,238,200
[   19.313] [t45452] TestRoom: weapon book at (815, 1455, 4), page centre (815, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   19.313] [t45452] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   19.313] [t45452] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   19.313] [t45452] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   19.313] [t45452] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   19.313] [t45452] TestRoom: Willie board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   19.314] [t45452] TestRoom: Willie page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   19.314] [t45452] TestRoom: Willie book at (1385, 1455, 4), page centre (1385, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   19.314] [t45452] TestRoom: room put up in 77 ms
[   19.315] [t45452] TestRoom: respawn: watching Function /Game/UI/UI_WinScreen.UI_WinScreen_C:Construct
[   19.315] [t45452] TestRoom: respawn: Enemy Count 1 -> 100 (the match is never won while foes respawn)
[   19.550] [t45452] TestRoom: watch +0.31 s: Shield_Pavise_Tower_C_2147481861 moved 4 cm to (950, 1456, 139)
[   19.605] [t45452] TestRoom: watch +0.37 s: Shield_Pavise_Tower_C_2147481861 moved 5 cm to (951, 1456, 135)
[   19.646] [t45452] TestRoom: 1 foe(s) back to physics
[   19.661] [t45452] TestRoom: watch +0.42 s: Shield_Pavise_Tower_C_2147481861 moved 4 cm to (950, 1455, 130)
[   19.716] [t45452] TestRoom: watch +0.48 s: Shield_Pavise_Tower_C_2147481861 moved 5 cm to (949, 1455, 126)
[   20.647] [t45452] TestRoom: SkeletalMeshComponent /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147482012.CharacterMesh0 settled, pelvis at (1091, 502, 94)
[   20.842] [t45452] TestRoom: the room is ready
[   25.660] [t45452] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.640, 0.768)
[   25.660] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481942 at (1026.3, 716.3, 104.7), in pelvis frame (11.2, -14.7, 9.0) 20.5 cm, sim 1 speed 92.3, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481942.BaseMesh[None] - Willie_BP_C_2147481987.SphereComponent_2147481940[pelvis]
[   25.745] [t45452] EXPECT PASS: room_mark > 0 (is 11) - marked the weapons
[   25.841] [t45452] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.756, 0.654)
[   25.841] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481942 at (1018.3, 722.3, 105.1), in pelvis frame (12.9, -10.4, 9.5) 19.1 cm, sim 1 speed 65.4, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481942.BaseMesh[None] - Willie_BP_C_2147481987.SphereComponent_2147481940[pelvis]
[   26.341] [t45452] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.756, 0.654)
[   26.341] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481942 at (1019.6, 718.5, 104.4), in pelvis frame (9.0, -11.2, 8.8) 16.8 cm, sim 1 speed 35.1, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481942.BaseMesh[None] - Willie_BP_C_2147481987.SphereComponent_2147481940[pelvis]
[   26.841] [t45452] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.756, 0.654)
[   26.841] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481942 at (1020.0, 718.1, 104.5), in pelvis frame (8.6, -11.4, 8.9) 16.8 cm, sim 1 speed 7.9, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481942.BaseMesh[None] - Willie_BP_C_2147481987.SphereComponent_2147481940[pelvis]
[   27.341] [t45452] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.756, 0.654)
[   27.341] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481942 at (1019.6, 719.0, 104.3), in pelvis frame (9.5, -11.2, 8.6) 17.0 cm, sim 1 speed 21.9, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481942.BaseMesh[None] - Willie_BP_C_2147481987.SphereComponent_2147481940[pelvis]
[   27.841] [t45452] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.756, 0.654)
[   27.841] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481942 at (1019.9, 720.1, 104.1), in pelvis frame (10.6, -11.6, 8.4) 17.8 cm, sim 1 speed 25.3, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481942.BaseMesh[None] - Willie_BP_C_2147481987.SphereComponent_2147481940[pelvis]
[   28.341] [t45452] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.756, 0.654)
[   28.341] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481942 at (1021.0, 720.3, 104.1), in pelvis frame (10.6, -12.8, 8.4) 18.6 cm, sim 1 speed 16.9, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481942.BaseMesh[None] - Willie_BP_C_2147481987.SphereComponent_2147481940[pelvis]
[   28.744] [t45452] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.756, 0.654)
[   28.744] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481942 at (1020.6, 720.0, 104.1), in pelvis frame (10.3, -12.3, 8.4) 18.1 cm, sim 1 speed 14.8, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481942.BaseMesh[None] - Willie_BP_C_2147481987.SphereComponent_2147481940[pelvis]
[   28.802] [t45452] EXPECT PASS: room_moved = 0 (is 0) - nothing moved in 3 s (as room_built)
[   29.841] [t45452] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.756, 0.654)
[   29.841] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481942 at (1020.8, 720.3, 104.1), in pelvis frame (10.6, -12.5, 8.4) 18.5 cm, sim 1 speed 0.6, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481942.BaseMesh[None] - Willie_BP_C_2147481987.SphereComponent_2147481940[pelvis]
[   31.341] [t45452] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.756, 0.654)
[   31.341] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481942 at (1020.5, 720.1, 104.1), in pelvis frame (10.5, -12.2, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481942.BaseMesh[None] - Willie_BP_C_2147481987.SphereComponent_2147481940[pelvis]
[   33.341] [t45452] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.756, 0.654)
[   33.341] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481942 at (1020.4, 720.1, 104.1), in pelvis frame (10.5, -12.2, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481942.BaseMesh[None] - Willie_BP_C_2147481987.SphereComponent_2147481940[pelvis]
[   35.341] [t45452] Slot where: pawn at (1009.9, 708.0, 86.4) speed 0.0, pelvis at (1009.9, 708.0, 95.6) rot (-0.000, -0.000, 0.756, 0.654)
[   35.341] [t45452] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481942 at (1020.4, 720.1, 104.1), in pelvis frame (10.4, -12.2, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481942.BaseMesh[None] - Willie_BP_C_2147481987.SphereComponent_2147481940[pelvis]
[   35.551] [t45452] EXPECT PASS: room_moved = 0 (is 0) - nothing moved in 10 s
[   35.661] [t45452] Slot dump Sheath_Slot_L_2: Shield_Buckler_3_C_2147481942 on NODE_AddPhysicsConstraintComponent-51 joins 'None' to 'SphereComponent_2147481940' bone 'pelvis'; linear 1/1/1 limit 5.00 soft 0 k 0.0 c 0.0; swing 1/1 25.0/25.0 deg soft 1 k 50.0 c 5.0; twist 1 25.0 deg soft 1 k 50.0 c 5.0; no collision 1, parent dominates 1, projection 1; drives lin pos 0/0/0 vel 0 (k 50 c 1 max 0), ang slerp pos 1 vel 0 (k 50 c 1 max 0)
[   35.661] [t45452] Slot dump Sheath_Slot_L_2:   part BaseMesh (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.05 rad/s; nearest of his pelvis 4.8 cm; response to his Mesh 0, CM_Cuirass 2
[   35.661] [t45452] Slot dump Sheath_Slot_L_2:   part SubModule 2 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   35.661] [t45452] Slot dump Sheath_Slot_L_2:   part Pommel (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   35.661] [t45452] Slot dump Sheath_Slot_L_2:   part Guard (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   35.661] [t45452] Slot dump Sheath_Slot_L_2:   part Head (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   35.661] [t45452] Slot dump Sheath_Slot_L_2:   part Grip (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   35.662] [t45452] Slot dump Sheath_Slot_L_2:   part Sub Module 1 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   35.662] [t45452] Slot dump Sheath_Slot_L_2:   part Buckler (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.05 rad/s; nearest of his lowerarm_l 6.1 cm; response to his Mesh 0, CM_Cuirass 0
```

## vr_2: full log lines

```
[    9.122] [t33852] TestRoom: on (test_room=1); the game goes to /Game/Maps/Arenas/Map_Arena_Cellar from the first menu
[   11.122] [t33852] TestRoom: the game saves in C:\HSTest\G\user\Saved\
[   11.156] [t33852] TestRoom: the save equals the newest copy C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak; using it for this launch
[   11.157] [t33852] TestRoom: watching Function /Game/Blueprints/GameInstances/GI_Settings.GI_Settings_C:Load Game
[   13.419] [t33852] TestRoom: the game loaded the save; test values put back
[   13.651] [t33852] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.654] [t33852] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.794] [t33852] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.798] [t33852] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.004] [t33852] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.007] [t33852] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.986] [t33852] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.989] [t33852] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   15.010] [t33852] TestRoom: in the room (Willie_BP_C /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147481951)
[   16.379] [t33852] Slot anchor: a kinematic sphere carried by his pelvis, at his Mesh's place against it (-0.0, 0.0, -92.1) cm, scale 0.960
[   16.379] [t33852] Slot anchor: NODE_AddPhysicsConstraintComponent-51 (Shield_Buckler_3_C_2147481907.BaseMesh) now held by the kinematic anchor carried by his pelvis, not his body (1)
[   18.016] [t33852] TestRoom: Willie_BP_C_2147481976 stood at (240, 483, 86), facing him
[   18.016] [t33852] TestRoom: 1 passive foe(s)
[   18.017] [t33852] TestRoom: 44 hay bundle(s) and barrel(s) hold still (test_room_freeze_props)
[   18.018] [t33852] TestRoom: wall layout: cleared StaticMeshActor_10 (SM_Prop_Hay_Scattered_A_001) at (585, 1308, 2)
[   18.018] [t33852] TestRoom: wall layout: cleared StaticMeshActor_12 (SM_Prop_Hay_Bundle_A_001) at (562, 1272, 20)
[   18.018] [t33852] TestRoom: wall layout: cleared StaticMeshActor_13 (SM_Prop_Hay_Bundle_A_001) at (677, 1272, 16)
[   18.018] [t33852] TestRoom: wall layout: cleared StaticMeshActor_25 (SM_Prop_Cooking_Plate_002) at (943, 1401, 89)
[   18.019] [t33852] TestRoom: wall layout: cleared StaticMeshActor_23 (SM_Prop_Furniture_Table_005) at (958, 1426, 4)
[   18.019] [t33852] TestRoom: wall layout: cleared StaticMeshActor_24 (SM_Prop_Admin_Hourglass_B_001) at (990, 1423, 89)
[   18.019] [t33852] TestRoom: wall layout: cleared StaticMeshActor_56 (SM_Prop_Furniture_Stool_002) at (1041, 1468, 7)
[   18.020] [t33852] TestRoom: wall layout: candle stand at x 1100: wall/pillar face y 1468 ( 3 up: 1468 (StaticMeshActor_202); 6 up: 1470 (StaticMeshActor_202); 12 up: 1473 (StaticMeshActor_202); 30 up: 1482 (StaticMeshActor_202); 60 up: 1482 (StaticMeshActor_202); 100 up: 1482 (StaticMeshActor_202);)
[   18.020] [t33852] TestRoom: wall layout: candle stand at x 1455: wall/pillar face y 1500 ( 12 up: 1500 (StaticMeshActor_2); 30 up: 1500 (StaticMeshActor_2); 60 up: 1500 (StaticMeshActor_2); 100 up: 1500 (StaticMeshActor_2);)
[   18.020] [t33852] TestRoom: wall layout: candle stand at x 745: wall/pillar face y 1500 ( 6 up: 1500 (StaticMeshActor_0); 12 up: 1500 (StaticMeshActor_0); 30 up: 1500 (StaticMeshActor_0); 60 up: 1500 (StaticMeshActor_0); 100 up: 1500 (StaticMeshActor_0);)
[   18.020] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   18.020] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: actor (root) at (840, 1451, 6), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   18.021] [t33852] TestRoom: wall layout: candle stand at x 1100: (1100, 1415), 53 cm off the face behind it (y 1468); ground under its feet 1.0 to 8.2 (floor 3.6)
[   18.021] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   18.021] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: actor (root) at (1100, 1415, 11), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   18.021] [t33852] TestRoom: wall layout: light over the candle stand SpotLight_16 moved with it
[   18.022] [t33852] TestRoom: wall layout: light over the candle stand SpotLight_6 moved with it
[   18.022] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: colliding bounds (1047, 1366, 9)..(1149, 1465, 168)
[   18.022] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: actor (root) at (1100, 1415, 11), its stand mesh Holder at (1100, 1415, 10) simulating 0, attached to nothing; 3 candle(s) on it
[   18.022] [t33852] TestRoom: wall layout: map's candle stand BP_Prop_Light_Candle_Stand_001_C_0 moved from (840, 1451) to (1100, 1415); 2 of 2 light(s) over it went with it
[   18.022] [t33852] TestRoom: wall layout: candle stand at x 1455: (1455, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 8.0 (floor 3.6)
[   18.024] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481902 copy: colliding bounds (1406, 1398, 11)..(1504, 1496, 168)
[   18.024] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481902 copy: actor (root) at (1455, 1447, 11), its stand mesh Holder at (1455, 1447, 11) simulating 0, attached to nothing; 3 candle(s) on it
[   18.024] [t33852] TestRoom: wall layout: candle stand at x 745: (745, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 6.2 (floor 3.6)
[   18.025] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481897 copy: colliding bounds (696, 1398, 9)..(794, 1496, 166)
[   18.025] [t33852] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481897 copy: actor (root) at (745, 1447, 9), its stand mesh Holder at (745, 1447, 9) simulating 0, attached to nothing; 3 candle(s) on it
[   18.025] [t33852] TestRoom: wall layout: north wall face at y 1500; 7 loose thing(s) cleared off the strip
[   18.025] [t33852] TestRoom: weapon table StaticMeshActor_2147481892 at (950, 1425, 4) (static)
[   18.025] [t33852] TestRoom: weapon table StaticMeshActor_2147481891 at (1250, 1425, 4) (static)
[   18.053] [t33852] TestRoom: sword 1H (tier 5) made at (1005, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481878)
[   18.053] [t33852] TestRoom: ModularWeaponBP_C_2147481878 laid down: surface z 103.6 (7 of 7 traces), moved -4.7 cm
[   18.054] [t33852] TestRoom: sword 2H: the game has none at tier 0
[   18.054] [t33852] TestRoom: sword 2H: the game has none at tier 1
[   18.057] [t33852] TestRoom: sword 2H (tier 2) made at (975, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481851)
[   18.057] [t33852] TestRoom: ModularWeaponBP_C_2147481851 laid down: surface z 103.7 (7 of 7 traces), moved -3.0 cm
[   18.057] [t33852] TestRoom: mace 1H: the game has none at tier 0
[   18.058] [t33852] TestRoom: mace 1H: the game has none at tier 1
[   18.060] [t33852] TestRoom: mace 1H (tier 2) made at (1005, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481831)
[   18.060] [t33852] TestRoom: ModularWeaponBP_C_2147481831 laid down: surface z 103.7 (7 of 7 traces), moved -12.1 cm
[   18.063] [t33852] TestRoom: mace 2H (tier 6) made at (975, 1441, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481820)
[   18.063] [t33852] TestRoom: ModularWeaponBP_C_2147481820 laid down: surface z 103.8 (7 of 7 traces), moved -15.6 cm
[   18.065] [t33852] TestRoom: shield (tier 5) made at (950, 1457, 124): Shield_Pavise_Heavy_C (Shield_Pavise_Heavy_C_2147481812)
[   18.065] [t33852] TestRoom: Shield_Pavise_Heavy_C_2147481812 laid on its face: heights 88 / 18 / 54 cm, took 1
[   18.065] [t33852] TestRoom: Shield_Pavise_Heavy_C_2147481812 laid down: surface z 103.8 (7 of 7 traces), moved -11.1 cm
[   18.068] [t33852] TestRoom: hafted 1H (tier 7) made at (1305, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481805)
[   18.068] [t33852] TestRoom: ModularWeaponBP_C_2147481805 laid down: surface z 103.6 (7 of 7 traces), moved -11.9 cm
[   18.068] [t33852] TestRoom: hafted 2H: the game has none at tier 0
[   18.069] [t33852] TestRoom: hafted 2H: the game has none at tier 1
[   18.069] [t33852] TestRoom: hafted 2H: the game has none at tier 2
[   18.071] [t33852] TestRoom: hafted 2H (tier 3) made at (1275, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481791)
[   18.071] [t33852] TestRoom: ModularWeaponBP_C_2147481791 laid down: surface z 103.7 (7 of 7 traces), moved -13.6 cm
[   18.074] [t33852] TestRoom: polearm (tier 4) made at (1305, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481776)
[   18.074] [t33852] TestRoom: ModularWeaponBP_C_2147481776 laid down: surface z 103.7 (7 of 7 traces), moved -4.5 cm
[   18.075] [t33852] TestRoom: ModularWeaponBP_C_2147481776 slid -8 cm along the table (136 cm long, centre 4 from the table's middle, centre of mass 68)
[   18.076] [t33852] TestRoom: secondary (tier 2) made at (1275, 1441, 124): BP_Weapon_Consumable_Bottle_BlutWein_C (BP_Weapon_Consumable_Bottle_BlutWein_C_2147481764)
[   18.076] [t33852] TestRoom: BP_Weapon_Consumable_Bottle_BlutWein_C_2147481764 laid down: surface z 103.8 (7 of 7 traces), moved -4.0 cm
[   18.085] [t33852] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   18.085] [t33852] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   18.085] [t33852] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   18.085] [t33852] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   18.085] [t33852] TestRoom: weapon board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   18.086] [t33852] TestRoom: weapon page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   18.086] [t33852] TestRoom: text colour 255,170,40: SetTextRenderColor ran (param found), property written, now 255,170,40
[   18.086] [t33852] TestRoom: text colour 255,238,200: SetTextRenderColor ran (param found), property written, now 255,238,200
[   18.086] [t33852] TestRoom: weapon book at (815, 1455, 4), page centre (815, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   18.086] [t33852] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   18.086] [t33852] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   18.086] [t33852] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   18.086] [t33852] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   18.086] [t33852] TestRoom: Willie board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   18.087] [t33852] TestRoom: Willie page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   18.087] [t33852] TestRoom: Willie book at (1385, 1455, 4), page centre (1385, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   18.087] [t33852] TestRoom: room put up in 72 ms
[   18.087] [t33852] TestRoom: respawn: watching Function /Game/UI/UI_WinScreen.UI_WinScreen_C:Construct
[   18.087] [t33852] TestRoom: respawn: Enemy Count 1 -> 100 (the match is never won while foes respawn)
[   18.209] [t33852] TestRoom: watch +0.19 s: BP_Weapon_Consumable_Bottle_BlutWein_C_2147481764 moved 3 cm to (1275, 1441, 116)
[   18.417] [t33852] TestRoom: 1 foe(s) back to physics
[   19.209] [t33852] TestRoom: watch +1.19 s: ModularWeaponBP_C_2147481776 moved 3 cm to (1314, 1418, 111)
[   19.265] [t33852] TestRoom: watch +1.25 s: ModularWeaponBP_C_2147481776 moved 4 cm to (1314, 1416, 107)
[   19.417] [t33852] TestRoom: SkeletalMeshComponent /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147481976.CharacterMesh0 settled, pelvis at (239, 483, 91)
[   19.598] [t33852] TestRoom: watch +1.58 s: ModularWeaponBP_C_2147481776 moved 5 cm to (1313, 1413, 111)
[   19.625] [t33852] TestRoom: the room is ready
[   19.654] [t33852] TestRoom: watch +1.64 s: ModularWeaponBP_C_2147481776 moved 7 cm to (1313, 1412, 118)
[   19.710] [t33852] TestRoom: watch +1.69 s: ModularWeaponBP_C_2147481776 moved 8 cm to (1311, 1410, 126)
[   19.765] [t33852] TestRoom: watch +1.75 s: ModularWeaponBP_C_2147481776 moved 7 cm to (1310, 1408, 133)
[   19.820] [t33852] TestRoom: watch +1.80 s: ModularWeaponBP_C_2147481776 moved 6 cm to (1309, 1406, 139)
[   19.876] [t33852] TestRoom: watch +1.86 s: ModularWeaponBP_C_2147481776 moved 5 cm to (1307, 1405, 144)
[   19.932] [t33852] TestRoom: watch +1.92 s: ModularWeaponBP_C_2147481776 moved 4 cm to (1306, 1405, 148)
[   19.987] [t33852] TestRoom: watch +1.97 s: ModularWeaponBP_C_2147481776 moved 4 cm to (1304, 1405, 151)
[   24.446] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (459.6, 477.1, 95.6) rot (-0.000, 0.000, -0.833, 0.553)
[   24.446] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481907 at (444.3, 472.2, 104.1), in pelvis frame (10.5, -12.2, 8.4) 18.1 cm, sim 1 speed 0.8, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481907.BaseMesh[None] - Willie_BP_C_2147481951.SphereComponent_2147481905[pelvis]
[   24.545] [t33852] EXPECT PASS: room_mark > 0 (is 11) - marked the weapons
[   24.641] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (459.6, 477.1, 95.6) rot (-0.000, 0.000, -0.833, 0.553)
[   24.641] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481907 at (444.3, 472.2, 104.1), in pelvis frame (10.5, -12.2, 8.4) 18.1 cm, sim 1 speed 0.6, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481907.BaseMesh[None] - Willie_BP_C_2147481951.SphereComponent_2147481905[pelvis]
[   25.141] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (459.6, 477.1, 95.6) rot (-0.000, 0.000, -0.833, 0.553)
[   25.141] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481907 at (444.3, 472.2, 104.1), in pelvis frame (10.5, -12.2, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481907.BaseMesh[None] - Willie_BP_C_2147481951.SphereComponent_2147481905[pelvis]
[   25.641] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (459.6, 477.1, 95.6) rot (-0.000, -0.000, -0.443, 0.896)
[   25.641] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481907 at (454.7, 459.4, 104.7), in pelvis frame (11.1, -14.6, 9.0) 20.4 cm, sim 1 speed 91.9, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481907.BaseMesh[None] - Willie_BP_C_2147481951.SphereComponent_2147481905[pelvis]
[   26.141] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (459.6, 477.1, 95.6) rot (-0.000, 0.000, -0.273, 0.962)
[   26.141] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481907 at (461.1, 458.8, 104.9), in pelvis frame (10.9, -14.8, 9.2) 20.6 cm, sim 1 speed 20.9, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481907.BaseMesh[None] - Willie_BP_C_2147481951.SphereComponent_2147481905[pelvis]
[   26.641] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (459.6, 477.1, 95.6) rot (-0.000, 0.000, -0.273, 0.962)
[   26.641] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481907 at (464.3, 459.7, 104.9), in pelvis frame (13.2, -12.4, 9.3) 20.3 cm, sim 1 speed 21.8, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481907.BaseMesh[None] - Willie_BP_C_2147481951.SphereComponent_2147481905[pelvis]
[   27.141] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (459.6, 477.1, 95.6) rot (-0.000, 0.000, -0.273, 0.962)
[   27.141] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481907 at (461.7, 460.0, 104.2), in pelvis frame (10.8, -13.4, 8.6) 19.2 cm, sim 1 speed 31.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481907.BaseMesh[None] - Willie_BP_C_2147481951.SphereComponent_2147481905[pelvis]
[   27.544] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (459.6, 477.1, 95.6) rot (-0.000, 0.000, -0.273, 0.962)
[   27.544] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481907 at (462.1, 459.8, 104.3), in pelvis frame (11.2, -13.4, 8.6) 19.5 cm, sim 1 speed 10.8, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481907.BaseMesh[None] - Willie_BP_C_2147481951.SphereComponent_2147481905[pelvis]
[   27.601] [t33852] TestRoom: Shield_Buckler_3_C_2147481907 moved 31 cm since the mark, from (437, 469, 103) to (465, 454, 103)
[   27.601] [t33852] EXPECT FAIL: room_moved = 0 (is 1) - nothing moved in 3 s (as room_built)
[   28.641] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (459.6, 477.1, 95.6) rot (-0.000, 0.000, -0.273, 0.962)
[   28.641] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481907 at (462.4, 461.4, 104.1), in pelvis frame (10.7, -11.9, 8.4) 18.1 cm, sim 1 speed 9.7, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481907.BaseMesh[None] - Willie_BP_C_2147481951.SphereComponent_2147481905[pelvis]
[   30.141] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (459.6, 477.1, 95.6) rot (-0.000, 0.000, -0.273, 0.962)
[   30.141] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481907 at (462.2, 461.3, 104.1), in pelvis frame (10.5, -12.1, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481907.BaseMesh[None] - Willie_BP_C_2147481951.SphereComponent_2147481905[pelvis]
[   32.141] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (459.6, 477.1, 95.6) rot (-0.000, 0.000, -0.273, 0.962)
[   32.141] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481907 at (462.1, 461.3, 104.1), in pelvis frame (10.4, -12.2, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481907.BaseMesh[None] - Willie_BP_C_2147481951.SphereComponent_2147481905[pelvis]
[   34.141] [t33852] Slot where: pawn at (459.6, 477.1, 86.4) speed 0.0, pelvis at (459.6, 477.1, 95.6) rot (-0.000, 0.000, -0.273, 0.962)
[   34.141] [t33852] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481907 at (462.1, 461.3, 104.1), in pelvis frame (10.4, -12.2, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481907.BaseMesh[None] - Willie_BP_C_2147481951.SphereComponent_2147481905[pelvis]
[   34.351] [t33852] TestRoom: Shield_Buckler_3_C_2147481907 moved 30 cm since the mark, from (437, 469, 103) to (464, 454, 103)
[   34.351] [t33852] EXPECT FAIL: room_moved = 0 (is 1) - nothing moved in 10 s
[   34.447] [t33852] Slot dump Sheath_Slot_L_2: Shield_Buckler_3_C_2147481907 on NODE_AddPhysicsConstraintComponent-51 joins 'None' to 'SphereComponent_2147481905' bone 'pelvis'; linear 1/1/1 limit 5.00 soft 0 k 0.0 c 0.0; swing 1/1 25.0/25.0 deg soft 1 k 50.0 c 5.0; twist 1 25.0 deg soft 1 k 50.0 c 5.0; no collision 1, parent dominates 1, projection 1; drives lin pos 0/0/0 vel 0 (k 50 c 1 max 0), ang slerp pos 1 vel 0 (k 50 c 1 max 0)
[   34.447] [t33852] Slot dump Sheath_Slot_L_2:   part BaseMesh (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.07 rad/s; nearest of his pelvis 4.8 cm; response to his Mesh 0, CM_Cuirass 2
[   34.447] [t33852] Slot dump Sheath_Slot_L_2:   part SubModule 2 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.447] [t33852] Slot dump Sheath_Slot_L_2:   part Pommel (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.447] [t33852] Slot dump Sheath_Slot_L_2:   part Guard (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.447] [t33852] Slot dump Sheath_Slot_L_2:   part Head (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.448] [t33852] Slot dump Sheath_Slot_L_2:   part Grip (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.448] [t33852] Slot dump Sheath_Slot_L_2:   part Sub Module 1 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.448] [t33852] Slot dump Sheath_Slot_L_2:   part Buckler (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.07 rad/s; nearest of his pelvis 8.3 cm; response to his Mesh 0, CM_Cuirass 0
```

## vr_2-fresh: full log lines

```
[    8.672] [t12832] TestRoom: on (test_room=1); the game goes to /Game/Maps/Arenas/Map_Arena_Cellar from the first menu
[   10.672] [t12832] TestRoom: the game saves in C:\HSTest\G\user\Saved\
[   10.696] [t12832] TestRoom: the save equals the newest copy C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak; using it for this launch
[   10.697] [t12832] TestRoom: watching Function /Game/Blueprints/GameInstances/GI_Settings.GI_Settings_C:Load Game
[   12.995] [t12832] TestRoom: the game loaded the save; test values put back
[   13.236] [t12832] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.239] [t12832] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.392] [t12832] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.396] [t12832] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.594] [t12832] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   13.598] [t12832] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.584] [t12832] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.588] [t12832] TestRoom: save put back from C:\HSTest\G\game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\save_backups\GameProgress.sav.20261210-142706Z.bak (a save call returned)
[   14.609] [t12832] TestRoom: in the room (Willie_BP_C /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147482017)
[   15.994] [t12832] Slot anchor: a kinematic sphere carried by his pelvis, at his Mesh's place against it (-0.0, 0.0, -92.1) cm, scale 0.960
[   15.994] [t12832] Slot anchor: NODE_AddPhysicsConstraintComponent-51 (Shield_Buckler_3_C_2147481973.BaseMesh) now held by the kinematic anchor carried by his pelvis, not his body (1)
[   17.618] [t12832] TestRoom: Willie_BP_C_2147482042 stood at (214, 727, 86), facing him
[   17.618] [t12832] TestRoom: 1 passive foe(s)
[   17.619] [t12832] TestRoom: 44 hay bundle(s) and barrel(s) hold still (test_room_freeze_props)
[   17.619] [t12832] TestRoom: wall layout: cleared StaticMeshActor_10 (SM_Prop_Hay_Scattered_A_001) at (585, 1308, 2)
[   17.619] [t12832] TestRoom: wall layout: cleared StaticMeshActor_12 (SM_Prop_Hay_Bundle_A_001) at (563, 1270, 21)
[   17.619] [t12832] TestRoom: wall layout: cleared StaticMeshActor_13 (SM_Prop_Hay_Bundle_A_001) at (675, 1272, 16)
[   17.619] [t12832] TestRoom: wall layout: cleared StaticMeshActor_25 (SM_Prop_Cooking_Plate_002) at (943, 1401, 89)
[   17.620] [t12832] TestRoom: wall layout: cleared StaticMeshActor_23 (SM_Prop_Furniture_Table_005) at (958, 1426, 4)
[   17.620] [t12832] TestRoom: wall layout: cleared StaticMeshActor_24 (SM_Prop_Admin_Hourglass_B_001) at (990, 1423, 89)
[   17.620] [t12832] TestRoom: wall layout: cleared StaticMeshActor_56 (SM_Prop_Furniture_Stool_002) at (1040, 1469, 7)
[   17.622] [t12832] TestRoom: wall layout: candle stand at x 1100: wall/pillar face y 1468 ( 3 up: 1468 (StaticMeshActor_202); 6 up: 1470 (StaticMeshActor_202); 12 up: 1473 (StaticMeshActor_202); 30 up: 1482 (StaticMeshActor_202); 60 up: 1482 (StaticMeshActor_202); 100 up: 1482 (StaticMeshActor_202);)
[   17.622] [t12832] TestRoom: wall layout: candle stand at x 1455: wall/pillar face y 1500 ( 12 up: 1500 (StaticMeshActor_2); 30 up: 1500 (StaticMeshActor_2); 60 up: 1500 (StaticMeshActor_2); 100 up: 1500 (StaticMeshActor_2);)
[   17.622] [t12832] TestRoom: wall layout: candle stand at x 745: wall/pillar face y 1500 ( 6 up: 1500 (StaticMeshActor_0); 12 up: 1500 (StaticMeshActor_0); 30 up: 1500 (StaticMeshActor_0); 60 up: 1500 (StaticMeshActor_0); 100 up: 1500 (StaticMeshActor_0);)
[   17.623] [t12832] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   17.623] [t12832] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 before: actor (root) at (840, 1451, 6), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   17.623] [t12832] TestRoom: wall layout: candle stand at x 1100: (1100, 1415), 53 cm off the face behind it (y 1468); ground under its feet 1.0 to 8.2 (floor 3.6)
[   17.624] [t12832] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: colliding bounds (787, 1402, 3)..(890, 1501, 162)
[   17.624] [t12832] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after K2_SetActorLocation: actor (root) at (1100, 1415, 11), its stand mesh Holder at (840, 1451, 4) simulating 1, attached to nothing; 3 candle(s) on it
[   17.624] [t12832] TestRoom: wall layout: light over the candle stand SpotLight_16 moved with it
[   17.624] [t12832] TestRoom: wall layout: light over the candle stand SpotLight_6 moved with it
[   17.624] [t12832] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: colliding bounds (1047, 1366, 9)..(1149, 1465, 168)
[   17.624] [t12832] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_0 after: actor (root) at (1100, 1415, 11), its stand mesh Holder at (1100, 1415, 10) simulating 0, attached to nothing; 3 candle(s) on it
[   17.624] [t12832] TestRoom: wall layout: map's candle stand BP_Prop_Light_Candle_Stand_001_C_0 moved from (840, 1451) to (1100, 1415); 2 of 2 light(s) over it went with it
[   17.624] [t12832] TestRoom: wall layout: candle stand at x 1455: (1455, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 8.0 (floor 3.6)
[   17.626] [t12832] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481968 copy: colliding bounds (1406, 1398, 11)..(1504, 1496, 168)
[   17.626] [t12832] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481968 copy: actor (root) at (1455, 1447, 11), its stand mesh Holder at (1455, 1447, 11) simulating 0, attached to nothing; 3 candle(s) on it
[   17.626] [t12832] TestRoom: wall layout: candle stand at x 745: (745, 1447), 53 cm off the face behind it (y 1500); ground under its feet 3.6 to 6.2 (floor 3.6)
[   17.627] [t12832] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481963 copy: colliding bounds (696, 1398, 9)..(794, 1496, 166)
[   17.627] [t12832] TestRoom: wall layout: candle stand BP_Prop_Light_Candle_Stand_001_C_2147481963 copy: actor (root) at (745, 1447, 9), its stand mesh Holder at (745, 1447, 9) simulating 0, attached to nothing; 3 candle(s) on it
[   17.627] [t12832] TestRoom: wall layout: north wall face at y 1500; 7 loose thing(s) cleared off the strip
[   17.627] [t12832] TestRoom: weapon table StaticMeshActor_2147481958 at (950, 1425, 4) (static)
[   17.627] [t12832] TestRoom: weapon table StaticMeshActor_2147481957 at (1250, 1425, 4) (static)
[   17.647] [t12832] TestRoom: sword 1H (tier 4) made at (1005, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481949)
[   17.647] [t12832] TestRoom: ModularWeaponBP_C_2147481949 laid down: surface z 103.5 (7 of 7 traces), moved -11.6 cm
[   17.650] [t12832] TestRoom: sword 2H (tier 4) made at (975, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481928)
[   17.651] [t12832] TestRoom: ModularWeaponBP_C_2147481928 laid down: surface z 103.7 (7 of 7 traces), moved -4.7 cm
[   17.651] [t12832] TestRoom: mace 1H: the game has none at tier 0
[   17.651] [t12832] TestRoom: mace 1H: the game has none at tier 1
[   17.655] [t12832] TestRoom: mace 1H (tier 2) made at (1005, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481908)
[   17.655] [t12832] TestRoom: ModularWeaponBP_C_2147481908 laid down: surface z 103.7 (7 of 7 traces), moved -12.4 cm
[   17.655] [t12832] TestRoom: mace 2H: the game has none at tier 0
[   17.655] [t12832] TestRoom: mace 2H: the game has none at tier 1
[   17.658] [t12832] TestRoom: mace 2H (tier 2) made at (975, 1441, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481895)
[   17.658] [t12832] TestRoom: ModularWeaponBP_C_2147481895 laid down: surface z 103.8 (7 of 7 traces), moved -16.6 cm
[   17.659] [t12832] TestRoom: shield (tier 7) made at (950, 1457, 124): Shield_Tagre_C (Shield_Tagre_C_2147481887)
[   17.659] [t12832] TestRoom: Shield_Tagre_C_2147481887 laid on its face: heights 41 / 18 / 35 cm, took 1
[   17.659] [t12832] TestRoom: Shield_Tagre_C_2147481887 laid down: surface z 103.8 (7 of 7 traces), moved -12.2 cm
[   17.662] [t12832] TestRoom: hafted 1H (tier 7) made at (1305, 1393, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481880)
[   17.662] [t12832] TestRoom: ModularWeaponBP_C_2147481880 laid down: surface z 103.6 (7 of 7 traces), moved -13.7 cm
[   17.662] [t12832] TestRoom: hafted 2H: the game has none at tier 1
[   17.662] [t12832] TestRoom: hafted 2H: the game has none at tier 0
[   17.663] [t12832] TestRoom: hafted 2H: the game has none at tier 2
[   17.665] [t12832] TestRoom: hafted 2H (tier 3) made at (1275, 1409, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481866)
[   17.665] [t12832] TestRoom: ModularWeaponBP_C_2147481866 laid down: surface z 103.7 (7 of 7 traces), moved -13.5 cm
[   17.669] [t12832] TestRoom: polearm (tier 6) made at (1305, 1425, 124): ModularWeaponBP_C (ModularWeaponBP_C_2147481847)
[   17.669] [t12832] TestRoom: ModularWeaponBP_C_2147481847 laid down: surface z 103.7 (7 of 7 traces), moved -12.6 cm
[   17.669] [t12832] TestRoom: ModularWeaponBP_C_2147481847 slid -4 cm along the table (162 cm long, centre 8 from the table's middle, centre of mass 57)
[   17.671] [t12832] TestRoom: secondary (tier 1) made at (1275, 1441, 124): BP_Weapon_Reforged_Baurnwehr_B_1_C (BP_Weapon_Reforged_Baurnwehr_B_1_C_2147481831)
[   17.671] [t12832] TestRoom: BP_Weapon_Reforged_Baurnwehr_B_1_C_2147481831 laid down: surface z 103.8 (7 of 7 traces), moved -16.8 cm
[   17.677] [t12832] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   17.677] [t12832] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   17.678] [t12832] TestRoom: lectern bounds (784, 1428, 4)..(845, 1479, 147); 47 hits, 28 on its top
[   17.678] [t12832] TestRoom: lectern top at (815, 1458, 133), tilted 45 deg
[   17.678] [t12832] TestRoom: weapon board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   17.678] [t12832] TestRoom: weapon page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   17.678] [t12832] TestRoom: text colour 255,170,40: SetTextRenderColor ran (param found), property written, now 255,170,40
[   17.678] [t12832] TestRoom: text colour 255,238,200: SetTextRenderColor ran (param found), property written, now 255,238,200
[   17.678] [t12832] TestRoom: weapon book at (815, 1455, 4), page centre (815, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   17.678] [t12832] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   17.678] [t12832] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   17.679] [t12832] TestRoom: lectern bounds (1354, 1428, 4)..(1415, 1479, 147); 47 hits, 28 on its top
[   17.679] [t12832] TestRoom: lectern top at (1385, 1458, 133), tilted 45 deg
[   17.679] [t12832] TestRoom: Willie board runs -27 .. 16 cm along its slope from the hits' middle; lines 39 cm tall
[   17.679] [t12832] TestRoom: Willie page: the lectern came -1.0 cm through it; moved 0.5 cm out along its face, now -1.5
[   17.679] [t12832] TestRoom: Willie book at (1385, 1455, 4), page centre (1385, 1453, 130) facing (-0.00, -0.71, 0.71), 13 lines
[   17.679] [t12832] TestRoom: room put up in 62 ms
[   17.679] [t12832] TestRoom: respawn: watching Function /Game/UI/UI_WinScreen.UI_WinScreen_C:Construct
[   17.679] [t12832] TestRoom: respawn: Enemy Count 1 -> 100 (the match is never won while foes respawn)
[   17.800] [t12832] TestRoom: watch +0.18 s: Shield_Tagre_C_2147481887 moved 3 cm to (950, 1457, 108)
[   17.856] [t12832] TestRoom: watch +0.24 s: Shield_Tagre_C_2147481887 moved 3 cm to (950, 1457, 105)
[   17.911] [t12832] TestRoom: watch +0.29 s: ModularWeaponBP_C_2147481847 moved 7 cm to (1315, 1421, 108)
[   18.022] [t12832] TestRoom: 1 foe(s) back to physics
[   19.022] [t12832] TestRoom: SkeletalMeshComponent /Game/Maps/Arenas/Map_Arena_Cellar.Map_Arena_Cellar:PersistentLevel.Willie_BP_C_2147482042.CharacterMesh0 settled, pelvis at (211, 727, 100)
[   19.217] [t12832] TestRoom: the room is ready
[   24.022] [t12832] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.989, 0.145)
[   24.022] [t12832] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481973 at (419.3, 716.7, 104.1), in pelvis frame (10.5, -12.2, 8.4) 18.1 cm, sim 1 speed 0.4, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481973.BaseMesh[None] - Willie_BP_C_2147482017.SphereComponent_2147481971[pelvis]
[   24.107] [t12832] EXPECT PASS: room_mark > 0 (is 11) - marked the weapons
[   24.203] [t12832] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.989, 0.145)
[   24.203] [t12832] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481973 at (419.3, 716.7, 104.1), in pelvis frame (10.5, -12.2, 8.4) 18.1 cm, sim 1 speed 0.6, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481973.BaseMesh[None] - Willie_BP_C_2147482017.SphereComponent_2147481971[pelvis]
[   24.703] [t12832] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.989, 0.145)
[   24.703] [t12832] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481973 at (419.3, 716.7, 104.1), in pelvis frame (10.4, -12.2, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481973.BaseMesh[None] - Willie_BP_C_2147482017.SphereComponent_2147481971[pelvis]
[   25.203] [t12832] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.989, 0.145)
[   25.203] [t12832] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481973 at (419.3, 716.7, 104.1), in pelvis frame (10.5, -12.2, 8.4) 18.1 cm, sim 1 speed 0.7, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481973.BaseMesh[None] - Willie_BP_C_2147482017.SphereComponent_2147481971[pelvis]
[   25.703] [t12832] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.710, 0.704)
[   25.703] [t12832] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481973 at (418.5, 696.7, 104.6), in pelvis frame (11.4, -14.2, 8.9) 20.3 cm, sim 1 speed 94.3, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481973.BaseMesh[None] - Willie_BP_C_2147482017.SphereComponent_2147481971[pelvis]
[   26.203] [t12832] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.656, 0.754)
[   26.203] [t12832] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481973 at (421.5, 693.8, 104.6), in pelvis frame (12.5, -13.1, 9.0) 20.2 cm, sim 1 speed 27.2, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481973.BaseMesh[None] - Willie_BP_C_2147482017.SphereComponent_2147481971[pelvis]
[   26.703] [t12832] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.656, 0.754)
[   26.703] [t12832] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481973 at (422.8, 695.1, 104.2), in pelvis frame (11.4, -11.7, 8.5) 18.4 cm, sim 1 speed 33.4, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481973.BaseMesh[None] - Willie_BP_C_2147482017.SphereComponent_2147481971[pelvis]
[   27.106] [t12832] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.656, 0.754)
[   27.106] [t12832] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481973 at (421.0, 695.1, 104.3), in pelvis frame (11.1, -13.5, 8.6) 19.5 cm, sim 1 speed 30.2, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481973.BaseMesh[None] - Willie_BP_C_2147482017.SphereComponent_2147481971[pelvis]
[   27.163] [t12832] TestRoom: Shield_Buckler_3_C_2147481973 moved 29 cm since the mark, from (413, 720, 103) to (416, 692, 103)
[   27.163] [t12832] EXPECT FAIL: room_moved = 0 (is 1) - nothing moved in 3 s (as room_built)
[   28.203] [t12832] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.656, 0.754)
[   28.203] [t12832] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481973 at (422.6, 696.8, 104.2), in pelvis frame (9.7, -11.7, 8.5) 17.4 cm, sim 1 speed 9.1, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481973.BaseMesh[None] - Willie_BP_C_2147482017.SphereComponent_2147481971[pelvis]
[   29.703] [t12832] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.656, 0.754)
[   29.703] [t12832] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481973 at (422.1, 695.7, 104.1), in pelvis frame (10.7, -12.3, 8.4) 18.3 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481973.BaseMesh[None] - Willie_BP_C_2147482017.SphereComponent_2147481971[pelvis]
[   31.703] [t12832] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.656, 0.754)
[   31.703] [t12832] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481973 at (422.2, 696.0, 104.1), in pelvis frame (10.4, -12.2, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481973.BaseMesh[None] - Willie_BP_C_2147482017.SphereComponent_2147481971[pelvis]
[   33.703] [t12832] Slot where: pawn at (432.8, 708.0, 86.4) speed 0.0, pelvis at (432.8, 708.0, 95.6) rot (-0.000, 0.000, -0.656, 0.754)
[   33.703] [t12832] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481973 at (422.2, 696.0, 104.1), in pelvis frame (10.4, -12.2, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481973.BaseMesh[None] - Willie_BP_C_2147482017.SphereComponent_2147481971[pelvis]
[   33.913] [t12832] TestRoom: Shield_Buckler_3_C_2147481973 moved 30 cm since the mark, from (413, 720, 103) to (418, 690, 103)
[   33.913] [t12832] EXPECT FAIL: room_moved = 0 (is 1) - nothing moved in 10 s
[   34.023] [t12832] Slot dump Sheath_Slot_L_2: Shield_Buckler_3_C_2147481973 on NODE_AddPhysicsConstraintComponent-51 joins 'None' to 'SphereComponent_2147481971' bone 'pelvis'; linear 1/1/1 limit 5.00 soft 0 k 0.0 c 0.0; swing 1/1 25.0/25.0 deg soft 1 k 50.0 c 5.0; twist 1 25.0 deg soft 1 k 50.0 c 5.0; no collision 1, parent dominates 1, projection 1; drives lin pos 0/0/0 vel 0 (k 50 c 1 max 0), ang slerp pos 1 vel 0 (k 50 c 1 max 0)
[   34.023] [t12832] Slot dump Sheath_Slot_L_2:   part BaseMesh (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.05 rad/s; nearest of his pelvis 4.8 cm; response to his Mesh 0, CM_Cuirass 2
[   34.023] [t12832] Slot dump Sheath_Slot_L_2:   part SubModule 2 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.023] [t12832] Slot dump Sheath_Slot_L_2:   part Pommel (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.023] [t12832] Slot dump Sheath_Slot_L_2:   part Guard (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.023] [t12832] Slot dump Sheath_Slot_L_2:   part Head (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.023] [t12832] Slot dump Sheath_Slot_L_2:   part Grip (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.023] [t12832] Slot dump Sheath_Slot_L_2:   part Sub Module 1 Mesh (StaticMeshComponent): simulating 0, mass 0.00 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.00 rad/s; nearest of his - -1.0 cm; response to his Mesh 0, CM_Cuirass 0
[   34.023] [t12832] Slot dump Sheath_Slot_L_2:   part Buckler (StaticMeshComponent): simulating 1, mass 1.12 kg, damping lin 0.50 ang 0.50, collision 3, spin 0.05 rad/s; nearest of his pelvis 8.3 cm; response to his Mesh 0, CM_Cuirass 0
```

