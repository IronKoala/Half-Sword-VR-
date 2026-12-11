# 2dhhpm round 2: room_moved leaves worn gear out

Build 7d3c7d31 (branch tip), main.dll sha1 870f21d95591544934273bbd4e71f3e01a4de341. Test copy C:\HSTest\G, -Window offscreen. Run 2026-12-11 15:20-15:28Z. His game not running; his install, ini and save untouched.

**PASS**: every belt-drift case passes room_moved (7/7, no re-runs), vr_nolook pelvis rot constant in both cases, test-room list 5/5 with no room_moved failure. No LogPhysics/constraint warnings.

## belt-drift list-r2

```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
vr_1,shared,1,1,3,0,pass,18,722 442,,72
vr_2,shared,1,2,3,0,pass,24,722 442,,70.8
vr_3,shared,1,3,3,0,pass,22,945 490,,71.7
noanc_1,shared,2,1,3,0,pass,18,1010 708,,70.8
flat_1,shared,3,1,3,0,pass,18,1010 708,,67.1
vr_nolook_1,shared,3,2,3,0,pass,24,722 442,,72
vr_nolook_2,shared,3,3,3,0,pass,24,482 958,,71.9
```

## test-room list

```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
room_built,shared,1,1,20,0,pass,10,923 927,,71.9
book_weapons,shared,1,2,10,0,pass,25,1010 708,,72
book_willies,shared,1,3,7,0,pass,21,923 927,,68.6
book_fighter,shared,1,4,1,0,pass,20,482 958,,66.2
wall_photo,shared,1,5,5,0,pass,26,460 477,,68.9
```

vr_nolook pelvis rot (all Slot where lines, unique): vr_nolook_1 rot (-0.000, 0.000, -0.592, 0.806) ; vr_nolook_2 rot (-0.000, -0.000, 0.980, 0.199) 

## vr_nolook_1: Slot where + EXPECT lines

```
[   40.840] [t06364] Slot anchor: NODE_AddPhysicsConstraintComponent-51 (Shield_Buckler_3_C_2147481148.BaseMesh) now held by the kinematic anchor carried by his pelvis, not his body (1)
[   48.821] [t06364] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, 0.000, -0.592, 0.806)
[   48.821] [t06364] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481148 at (713.5, 428.5, 104.1), in pelvis frame (10.5, -12.2, 8.4) 18.1 cm, sim 1 speed 0.2, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481148.BaseMesh[None] - Willie_BP_C_2147481202.SphereComponent_2147481147[pelvis]
[   48.906] [t06364] EXPECT PASS: room_mark > 0 (is 10) - marked the weapons
[   49.002] [t06364] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, 0.000, -0.592, 0.806)
[   49.002] [t06364] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481148 at (713.5, 428.5, 104.1), in pelvis frame (10.5, -12.2, 8.4) 18.1 cm, sim 1 speed 0.6, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481148.BaseMesh[None] - Willie_BP_C_2147481202.SphereComponent_2147481147[pelvis]
[   49.502] [t06364] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, 0.000, -0.592, 0.806)
[   49.502] [t06364] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481148 at (713.5, 428.5, 104.1), in pelvis frame (10.4, -12.2, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481148.BaseMesh[None] - Willie_BP_C_2147481202.SphereComponent_2147481147[pelvis]
[   50.002] [t06364] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, 0.000, -0.592, 0.806)
[   50.002] [t06364] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481148 at (713.5, 428.5, 104.1), in pelvis frame (10.5, -12.2, 8.4) 18.1 cm, sim 1 speed 0.8, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481148.BaseMesh[None] - Willie_BP_C_2147481202.SphereComponent_2147481147[pelvis]
[   50.502] [t06364] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, 0.000, -0.592, 0.806)
[   50.502] [t06364] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481148 at (713.5, 428.5, 104.1), in pelvis frame (10.4, -12.2, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481148.BaseMesh[None] - Willie_BP_C_2147481202.SphereComponent_2147481147[pelvis]
[   51.002] [t06364] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, 0.000, -0.592, 0.806)
[   51.002] [t06364] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481148 at (713.5, 428.5, 104.1), in pelvis frame (10.5, -12.2, 8.4) 18.1 cm, sim 1 speed 0.7, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481148.BaseMesh[None] - Willie_BP_C_2147481202.SphereComponent_2147481147[pelvis]
[   51.502] [t06364] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, 0.000, -0.592, 0.806)
[   51.502] [t06364] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481148 at (713.5, 428.5, 104.1), in pelvis frame (10.5, -12.2, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481148.BaseMesh[None] - Willie_BP_C_2147481202.SphereComponent_2147481147[pelvis]
[   51.906] [t06364] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, 0.000, -0.592, 0.806)
[   51.906] [t06364] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481148 at (713.5, 428.5, 104.1), in pelvis frame (10.5, -12.2, 8.4) 18.1 cm, sim 1 speed 0.5, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481148.BaseMesh[None] - Willie_BP_C_2147481202.SphereComponent_2147481147[pelvis]
[   51.962] [t06364] EXPECT PASS: room_moved = 0 (is 0) - nothing moved in 3 s (as room_built)
[   53.002] [t06364] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, 0.000, -0.592, 0.806)
[   53.002] [t06364] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481148 at (713.5, 428.5, 104.1), in pelvis frame (10.5, -12.2, 8.4) 18.1 cm, sim 1 speed 0.8, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481148.BaseMesh[None] - Willie_BP_C_2147481202.SphereComponent_2147481147[pelvis]
[   54.502] [t06364] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, 0.000, -0.592, 0.806)
[   54.502] [t06364] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481148 at (713.5, 428.5, 104.1), in pelvis frame (10.4, -12.2, 8.4) 18.1 cm, sim 1 speed 0.5, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481148.BaseMesh[None] - Willie_BP_C_2147481202.SphereComponent_2147481147[pelvis]
[   56.503] [t06364] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, 0.000, -0.592, 0.806)
[   56.503] [t06364] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481148 at (713.5, 428.5, 104.1), in pelvis frame (10.4, -12.2, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481148.BaseMesh[None] - Willie_BP_C_2147481202.SphereComponent_2147481147[pelvis]
[   58.503] [t06364] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, 0.000, -0.592, 0.806)
[   58.503] [t06364] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481148 at (713.5, 428.5, 104.1), in pelvis frame (10.5, -12.2, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481148.BaseMesh[None] - Willie_BP_C_2147481202.SphereComponent_2147481147[pelvis]
[   58.712] [t06364] EXPECT PASS: room_moved = 0 (is 0) - nothing moved in 10 s
[   58.822] [t06364] Slot dump Sheath_Slot_L_2: Shield_Buckler_3_C_2147481148 on NODE_AddPhysicsConstraintComponent-51 joins 'None' to 'SphereComponent_2147481147' bone 'pelvis'; linear 1/1/1 limit 5.00 soft 0 k 0.0 c 0.0; swing 1/1 25.0/25.0 deg soft 1 k 50.0 c 5.0; twist 1 25.0 deg soft 1 k 50.0 c 5.0; no collision 1, parent dominates 1, projection 1; drives lin pos 0/0/0 vel 0 (k 50 c 1 max 0), ang slerp pos 1 vel 0 (k 50 c 1 max 0)
```

## vr_2: Slot where + EXPECT lines

```
[   43.194] [t14216] Slot anchor: NODE_AddPhysicsConstraintComponent-51 (Shield_Buckler_3_C_2147481160.BaseMesh) now held by the kinematic anchor carried by his pelvis, not his body (1)
[   51.248] [t14216] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, -0.000, 0.063, 0.998)
[   51.248] [t14216] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481160 at (735.9, 430.3, 104.6), in pelvis frame (12.3, -13.5, 9.0) 20.3 cm, sim 1 speed 20.2, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481160.BaseMesh[None] - Willie_BP_C_2147481216.SphereComponent_2147481159[pelvis]
[   51.347] [t14216] EXPECT PASS: room_mark > 0 (is 10) - marked the weapons
[   51.442] [t14216] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, -0.000, 0.063, 0.998)
[   51.442] [t14216] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481160 at (730.9, 431.4, 105.1), in pelvis frame (7.5, -11.7, 9.4) 16.8 cm, sim 1 speed 9.5, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481160.BaseMesh[None] - Willie_BP_C_2147481216.SphereComponent_2147481159[pelvis]
[   51.942] [t14216] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, -0.000, 0.063, 0.998)
[   51.942] [t14216] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481160 at (732.6, 432.0, 104.3), in pelvis frame (9.3, -11.4, 8.6) 17.0 cm, sim 1 speed 20.3, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481160.BaseMesh[None] - Willie_BP_C_2147481216.SphereComponent_2147481159[pelvis]
[   52.442] [t14216] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, -0.000, 0.063, 0.998)
[   52.442] [t14216] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481160 at (734.2, 431.8, 104.1), in pelvis frame (10.8, -11.8, 8.4) 18.1 cm, sim 1 speed 25.8, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481160.BaseMesh[None] - Willie_BP_C_2147481216.SphereComponent_2147481159[pelvis]
[   52.942] [t14216] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, -0.000, 0.063, 0.998)
[   52.942] [t14216] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481160 at (734.4, 430.6, 104.1), in pelvis frame (10.9, -13.0, 8.5) 19.0 cm, sim 1 speed 21.4, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481160.BaseMesh[None] - Willie_BP_C_2147481216.SphereComponent_2147481159[pelvis]
[   53.442] [t14216] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, -0.000, 0.063, 0.998)
[   53.442] [t14216] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481160 at (734.7, 430.8, 104.2), in pelvis frame (11.2, -12.8, 8.5) 19.1 cm, sim 1 speed 12.4, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481160.BaseMesh[None] - Willie_BP_C_2147481216.SphereComponent_2147481159[pelvis]
[   53.942] [t14216] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, -0.000, 0.063, 0.998)
[   53.942] [t14216] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481160 at (734.2, 430.9, 104.1), in pelvis frame (10.7, -12.7, 8.4) 18.6 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481160.BaseMesh[None] - Willie_BP_C_2147481216.SphereComponent_2147481159[pelvis]
[   54.345] [t14216] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, -0.000, 0.063, 0.998)
[   54.345] [t14216] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481160 at (733.8, 431.5, 104.1), in pelvis frame (10.4, -12.0, 8.4) 18.0 cm, sim 1 speed 7.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481160.BaseMesh[None] - Willie_BP_C_2147481216.SphereComponent_2147481159[pelvis]
[   54.388] [t14216] EXPECT PASS: room_moved = 0 (is 0) - nothing moved in 3 s (as room_built)
[   55.444] [t14216] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, -0.000, 0.063, 0.998)
[   55.444] [t14216] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481160 at (733.9, 431.3, 104.1), in pelvis frame (10.5, -12.2, 8.4) 18.1 cm, sim 1 speed 2.2, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481160.BaseMesh[None] - Willie_BP_C_2147481216.SphereComponent_2147481159[pelvis]
[   56.945] [t14216] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, -0.000, 0.063, 0.998)
[   56.946] [t14216] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481160 at (733.9, 431.3, 104.1), in pelvis frame (10.4, -12.2, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481160.BaseMesh[None] - Willie_BP_C_2147481216.SphereComponent_2147481159[pelvis]
[   58.936] [t14216] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, -0.000, 0.063, 0.998)
[   58.936] [t14216] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481160 at (733.9, 431.3, 104.1), in pelvis frame (10.4, -12.2, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481160.BaseMesh[None] - Willie_BP_C_2147481216.SphereComponent_2147481159[pelvis]
[   60.936] [t14216] Slot where: pawn at (722.0, 442.1, 86.4) speed 0.0, pelvis at (722.0, 442.1, 95.6) rot (-0.000, -0.000, 0.063, 0.998)
[   60.936] [t14216] Slot where Sheath_Slot_L_2: Shield_Buckler_3_C_2147481160 at (733.9, 431.3, 104.1), in pelvis frame (10.4, -12.2, 8.4) 18.1 cm, sim 1 speed 0.0, sheathed 0; joint NODE_AddPhysicsConstraintComponent-51: Shield_Buckler_3_C_2147481160.BaseMesh[None] - Willie_BP_C_2147481216.SphereComponent_2147481159[pelvis]
[   61.146] [t14216] EXPECT PASS: room_moved = 0 (is 0) - nothing moved in 10 s
[   61.256] [t14216] Slot dump Sheath_Slot_L_2: Shield_Buckler_3_C_2147481160 on NODE_AddPhysicsConstraintComponent-51 joins 'None' to 'SphereComponent_2147481159' bone 'pelvis'; linear 1/1/1 limit 5.00 soft 0 k 0.0 c 0.0; swing 1/1 25.0/25.0 deg soft 1 k 50.0 c 5.0; twist 1 25.0 deg soft 1 k 50.0 c 5.0; no collision 1, parent dominates 1, projection 1; drives lin pos 0/0/0 vel 0 (k 50 c 1 max 0), ang slerp pos 1 vel 0 (k 50 c 1 max 0)
```


## Round 3 (install): NOT installed

2026-12-11 15:30Z: his game was closed, but the installed Mods\HalfSwordVR\dlls\main.dll has SHA1 6c77061688cdff018285fb4a42387470cba13990 (written 15:26:01Z), not AD5FA86A. Another thread installed since, so per the queue nothing was copied and no backup was made.
