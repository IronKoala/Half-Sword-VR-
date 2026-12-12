parry-24q9wu: extracts from Matthew's Dec 11 2026 playtest (07:27-07:53 local, dll 0235478C)

Sources (read only; nothing in the game folder was changed):
  mod log: C:\Games\Steam\steamapps\common\Half Sword\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\HalfSwordVR.log
           81,455 lines, t 0.002 .. 1525.494 s; contains "Guard: blow at Willie_BP_C_2147474637" (first at 560.640)
  deep:    ...\Mods\HalfSwordVR\logs\deep-2026-12-11_07-32-30\  (the only Dec 11 deep folder)
           frames.csv 41,042 lines, state.txt 119,159, events.txt 668,199, creatures.txt 10,324 (t 284.07 .. end)

Files (lines written):
  log-filtered.txt.gz      23,606  mod log lines containing Guard:/Parry:/Contact:/Body hit/Player hit/Threat:/BackOff/Stab:/Hold:/AiSee/Pinned/Cut watch/Hit:/Swing/blade
  log-552-600.txt.gz        4,442  all mod log lines with log time 550..600 s (untimed continuation lines kept with the previous time)
  events-hits.txt.gz       70,299  events.txt lines whose function (3rd tab column) contains Hit/Impact/Collision/Parry/Threat/Block, whole session
  events-552-600.txt.gz    41,808  events.txt lines, t 550..600
  creatures-540-610.txt.gz    655  creatures.txt lines, t 540..610
  frames-552-600.csv.gz     2,506  frames.csv header + rows t 550..600
  state-552-600.txt.gz      7,711  state.txt lines, t 550..600

Clock: the deep files use the mod log's clock (seconds since mod load). The log line
"[  284.071] Deep log: recording to logs\deep-2026-12-11_07-32-30\" matches the first deep rows at 284.0701.
Player in this fight = Willie_BP_C_2147474693 (gets the InpAxisEvt input events); foe = Willie_BP_C_2147474637.

First 3 lines of each deep file (long lines cut at 600 chars):
== frames.csv
t,dt,head_x,head_y,head_z,head_qx,head_qy,head_qz,head_qw,l_ctl_x,l_ctl_y,l_ctl_z,l_ctl_qx,l_ctl_qy,l_ctl_qz,l_ctl_qw,l_trigger,l_squeeze,l_stick_x,l_stick_y,l_buttons,l_target_x,l_target_y,l_target_z,l_hand_x,l_hand_y,l_hand_z,l_hand_qx,l_hand_qy,l_hand_qz,l_hand_qw,l_item,l_grip_x,l_grip_y,l_grip_z,l_item_qx,l_item_qy,l_item_qz,l_item_qw,l_item_vx,l_item_vy,l_item_vz,l_item_wx,l_item_wy,l_item_wz,l_lag_cm,l_turn_deg,l_force_n,l_torque_nm,l_capped,l_strength,l_on_item,l_sliding,l_drawing,l_scabbard,r_ctl_x,r_ctl_y,r_ctl_z,r_ctl_qx,r_ctl_qy,r_ctl_qz,r_ctl_qw,r_trigger,r_squeeze,r_stick_x,r_sti ...
284.0701,0.0000,-326.182,-312.587,186.698,-0.0215,-0.0208,-0.4084,-0.9123,-306.875,-338.275,106.015,0.2178,0.0482,-0.4514,-0.8640,0.000,0.000,0.000,0.000,0,-309.120,-338.635,115.516,-320.715,-345.308,111.446,0.1546,0.5443,-0.1070,0.8176,,,,,,,,,,,,,,,,,,,,,,,,0,-353.905,-291.459,106.795,-0.3029,-0.1449,-0.1543,-0.9292,0.000,0.000,0.000,0.000,0,-353.558,-295.069,115.888,-365.736,-302.455,111.784,-0.3400,-0.3514,-0.5975,0.6356,,,,,,,,,,,,,,,,,,,,,,,,0,-324.351,-314.677,78.155,-340.207,-326.001,101.951,-333.636,-319.504,177.484,-325.799,-327.697,16.248,-342.550,-312.366,16.430,0.000,0.000,0,100.0 ...
284.0899,0.0198,-326.027,-312.644,181.430,-0.0188,-0.0219,-0.4117,-0.9109,-306.825,-338.595,100.726,0.2202,0.0445,-0.4557,-0.8613,0.000,0.000,0.000,0.000,0,-309.394,-339.109,110.055,-308.898,-338.913,109.182,0.1482,0.5505,-0.1077,0.8145,,,,,,,,,,,,,,,,,,,,,,,,0,-353.537,-291.424,101.583,-0.3041,-0.1431,-0.1600,-0.9281,0.000,0.000,0.000,0.000,0,-353.569,-295.312,110.417,-353.317,-295.362,109.508,-0.3344,-0.3517,-0.5982,0.6376,,,,,,,,,,,,,,,,,,,,,,,,0,-324.351,-314.677,78.155,-338.955,-325.366,95.754,-333.242,-319.785,171.443,-326.149,-328.391,11.519,-342.945,-312.605,11.737,0.000,0.000,0,100.00 ...
== state.txt
284.0701	player	Willie_BP_C_2147480762	DM Sphere Spine_05 18 Heart=DM Sphere Spine_05 18 Heart	DM Sphere Head 11 Brain=DM Sphere Head 11 Brain	PhysicsConstraint_CM_Leg_L=PhysicsConstraint_CM_Leg_L	CM_Leg_L=CM_Leg_L	PhysicsConstraint_CM_Leg_R=PhysicsConstraint_CM_Leg_R	CM_Leg_R=CM_Leg_R	PhysicsConstraint_CM_Cuirass=PhysicsConstraint_CM_Cuirass	PhysicsConstraint_CM_Arm_L=PhysicsConstraint_CM_Arm_L	CM_Arm_L=CM_Arm_L	PhysicsConstraint_CM_Arm_R=PhysicsConstraint_CM_Arm_R	CM_Arm_R=CM_Arm_R	CM_Cuirass=CM_Cuirass	PhysicsConstraint_CM_Helmet=PhysicsConstraint_CM_Helmet	CM_Helmet=CM_Helmet	Box1=Box1	Gra ...
284.0701	player movement	CharMoveComp	CharacterOwner=Willie_BP_C_2147480762	GravityScale=1	MaxStepHeight=45	JumpZVelocity=700	JumpOffJumpZFactor=0.5	WalkableFloorAngle=44.765	WalkableFloorZ=0.71	GravityDirection=(0.00;0.00;-1.00)	MovementMode=1	CustomMovementMode=0	NetworkSmoothingMode=2	GroundFriction=8	MaxWalkSpeed=0.0078489	MaxWalkSpeedCrouched=0.0039244	MaxSwimSpeed=300	MaxFlySpeed=0	MaxCustomMovementSpeed=600	MaxAcceleration=200	MinAnalogWalkSpeed=0	BrakingFrictionFactor=1	BrakingFriction=0	BrakingSubStepTime=0.030303	BrakingDecelerationWalking=250	BrakingDecelerationFalling=250	BrakingDe ...
284.0701	foe	Willie_BP_C_2147480730	DM Sphere Spine_05 18 Heart=DM Sphere Spine_05 18 Heart	DM Sphere Head 11 Brain=DM Sphere Head 11 Brain	PhysicsConstraint_CM_Leg_L=PhysicsConstraint_CM_Leg_L	CM_Leg_L=CM_Leg_L	PhysicsConstraint_CM_Leg_R=PhysicsConstraint_CM_Leg_R	CM_Leg_R=CM_Leg_R	PhysicsConstraint_CM_Cuirass=PhysicsConstraint_CM_Cuirass	PhysicsConstraint_CM_Arm_L=PhysicsConstraint_CM_Arm_L	CM_Arm_L=CM_Arm_L	PhysicsConstraint_CM_Arm_R=PhysicsConstraint_CM_Arm_R	CM_Arm_R=CM_Arm_R	CM_Cuirass=CM_Cuirass	PhysicsConstraint_CM_Helmet=PhysicsConstraint_CM_Helmet	CM_Helmet=CM_Helmet	Box1=Box1	Grabbe ...
== events.txt
284.0715	Willie_BP_C_2147480762	K2_GetActorLocation	ReturnValue=(-324.35;-314.68;78.16)
284.0715	Willie_BP_C_2147480762	K2_GetActorLocation	ReturnValue=(-324.35;-314.68;78.16)
284.0715	Willie_BP_C_2147480762	K2_GetActorLocation	ReturnValue=(-324.35;-314.68;78.16)
== creatures.txt
284.0701	Willie_BP_C_2147480730	actor (468.1;1.5;113.3)	pelvis (468.1;1.5;113.3)	head (468.1;1.5;177.0)	hand_r (417.6;-16.9;161.4)	R -	L -
284.1714	Willie_BP_C_2147480730	actor (470.4;1.5;81.8)	pelvis (468.2;1.5;112.0)	head (468.3;1.4;172.1)	hand_r (419.1;-18.2;154.0)	R -	L -
284.2857	Willie_BP_C_2147480730	actor (470.4;1.5;80.3)	pelvis (468.6;1.4;97.4)	head (468.2;1.4;157.6)	hand_r (420.1;-17.9;142.4)	R ModularWeaponBP_Axe2H_C_2147480681	L -
