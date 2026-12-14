# fyu1tc round 20: bone name read per call; hold force and both Spawn Bone bodies - INSTALLED

Built commit **f76546f3**, main.dll SHA1 617F3CC71B21261E3E8D5E5AEABE560794135E74, CRC32 BCA308EE.

**Install:**
- Before: 5DBB7D19 (as expected).
- His ini is unchanged (1786E51D).
- Half Sword was not running.
- Backup: HSVR-Private\backup-2026-12-12T081046Z-install-fyu1tc-f76546f3. It holds main.dll 5DBB7D19, HalfSwordVR.ini 1786E51D and GameProgress.sav 40C95474.

**Gate:**
- All 9 cases passed, at 69.5-72 fps.
- Min pelvis_abs_z: 23.5 / 17.3 (VR thigh), 23.3 (flat thigh), 28.5 (ko).
- The copy simulates in every cut case.
- Bone names are read.

## Answers

**Bone names are read now.** Each call logs `bone <name>` and `IsSimulatingPhysics(<name>) = 0/1`. It answers **0 only for bones already hidden on his mesh**, as flat would; everything else is 1.
- VR thigh_l cut: 0 for calf_l, foot_l.
- VR arm cut: 0 for hand_l.
- VR calf cut and foot-then-calf: 0 for foot_r.

**Does the VR copy now hang like flat? Thigh and calf: yes. Forearm and foot: no.** The end that differs is **his** Spawn Bone body.

| | flat | VR |
|---|---|---|
| his Spawn Bone body simulating at the cut | **1** (arm: lowerarm_l sim 1) | **0** (arm/foot stay 0 the whole time; thigh/calf turn 1 within 0.5 s, when he falls into ragdoll) |
| his body mass / collision / hidden | 0.61 kg (lowerarm), 3, 0 | same: 0.61, 3, 0 |
| where his body is vs the copy at t+0 | same place | same place (the copy is spawned on his body) |
| hold force after the cut | arm: lin 14-15, ang 26-70, **changing** every sample | arm: lin 731-813, ang 1970-8068 at 0.5 s, then **frozen at that exact value** |
| copy distance from stump | arm 21-23 cm | arm 100-107 cm at 0.5 s, 141-170 cm after |

Reading this:
- With his end kinematic (simulating 0, posed in the air), the hold sees a huge force in its first ticks: lin 731-962 against 14-15 in flat.
- After that the force reading never changes again. The same frozen number shows in flat_thigh exactly when flat's hold reports `broken 1` (lin 759 ang 3364, frozen from 26.5 s on).
- So in VR the hold has stopped acting even though `broken` reads 0. My inference, not proven: the constraint broke or was disabled in physics without the component's broken flag being set.
- Where his body turns to simulating (thigh/calf, he goes to the floor), the copy stays at the stump: thigh 8-9 cm until about 1.5 s; calf 28-33 cm all through.
- Where his body stays kinematic (forearm while standing, foot while standing), the copy falls off.
- Mass, collision, hidden and position are the same at both ends in flat and VR. **Only "simulating" differs, along with the force spike that follows.**

## "Cut:" lines, verbatim (one VR thigh, one VR arm)

### r20_vr_thigh_1
```
[    9.006] [t35172] Cut: his Dismember Function Delayed sees his posed mesh as simulating (the cut-off part keeps its bodies, as in flat)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone pelvis
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(pelvis) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone spine_02
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(spine_02) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone spine_03
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(spine_03) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone spine_04
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(spine_04) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone spine_05
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(spine_05) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone neck_01
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(neck_01) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone neck_02
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(neck_02) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone Head
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(Head) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone clavicle_l
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(clavicle_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone upperarm_l
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(upperarm_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone lowerarm_l
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(lowerarm_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone hand_l
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(hand_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone clavicle_r
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(clavicle_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone upperarm_r
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(upperarm_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone lowerarm_r
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(lowerarm_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone hand_r
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(hand_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone thigh_r
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(thigh_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone calf_r
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(calf_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone foot_r
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(foot_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone thigh_l
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(thigh_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone calf_l
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(calf_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone foot_l
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(foot_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone pelvis
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(pelvis) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone spine_02
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(spine_02) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone spine_03
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(spine_03) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone spine_04
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(spine_04) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone spine_05
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(spine_05) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone neck_01
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(neck_01) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone neck_02
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(neck_02) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone Head
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(Head) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone clavicle_l
[   25.896] [t35172] Cut: his mesh answers IsSimulatingPhysics(clavicle_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.896] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone upperarm_l
[   25.897] [t35172] Cut: his mesh answers IsSimulatingPhysics(upperarm_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.897] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone lowerarm_l
[   25.897] [t35172] Cut: his mesh answers IsSimulatingPhysics(lowerarm_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.897] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone hand_l
[   25.897] [t35172] Cut: his mesh answers IsSimulatingPhysics(hand_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.897] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone clavicle_r
[   25.897] [t35172] Cut: his mesh answers IsSimulatingPhysics(clavicle_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.897] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone upperarm_r
[   25.897] [t35172] Cut: his mesh answers IsSimulatingPhysics(upperarm_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.897] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone lowerarm_r
[   25.897] [t35172] Cut: his mesh answers IsSimulatingPhysics(lowerarm_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.897] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone hand_r
[   25.897] [t35172] Cut: his mesh answers IsSimulatingPhysics(hand_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.897] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone thigh_r
[   25.897] [t35172] Cut: his mesh answers IsSimulatingPhysics(thigh_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.897] [t35172] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone calf_r
[   25.897] [t35172] Cut: his mesh answers IsSimulatingPhysics(calf_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.897] [t35172] Cut: his mesh answers IsSimulatingPhysics(foot_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.897] [t35172] Cut: his mesh answers IsSimulatingPhysics(thigh_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   25.897] [t35172] Cut: his mesh answers IsSimulatingPhysics(calf_l) = 0 as flat's simulating mesh would (Dismember Function Delayed)
[   25.897] [t35172] Cut: his mesh answers IsSimulatingPhysics(foot_l) = 0 as flat's simulating mesh would (Dismember Function Delayed)
```

### r20_vr_arm_cut_1
```
[    8.085] [t09644] Cut: his Dismember Function Delayed sees his posed mesh as simulating (the cut-off part keeps its bodies, as in flat)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone pelvis
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(pelvis) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone spine_02
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(spine_02) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone spine_03
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(spine_03) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone spine_04
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(spine_04) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone spine_05
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(spine_05) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone neck_01
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(neck_01) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone neck_02
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(neck_02) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone Head
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(Head) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone clavicle_l
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(clavicle_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone upperarm_l
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(upperarm_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone lowerarm_l
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(lowerarm_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone hand_l
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(hand_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone clavicle_r
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(clavicle_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone upperarm_r
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(upperarm_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone lowerarm_r
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(lowerarm_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone hand_r
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(hand_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone thigh_r
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(thigh_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone calf_r
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(calf_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone foot_r
[   24.477] [t09644] Cut: his mesh answers IsSimulatingPhysics(foot_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.477] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone thigh_l
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(thigh_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone calf_l
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(calf_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone foot_l
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(foot_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone pelvis
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(pelvis) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone spine_02
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(spine_02) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone spine_03
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(spine_03) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone spine_04
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(spine_04) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone spine_05
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(spine_05) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone neck_01
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(neck_01) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone neck_02
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(neck_02) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone Head
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(Head) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone clavicle_l
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(clavicle_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone upperarm_l
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(upperarm_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone lowerarm_l
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(lowerarm_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone hand_l
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(hand_l) = 0 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone clavicle_r
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(clavicle_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone upperarm_r
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(upperarm_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone lowerarm_r
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(lowerarm_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone hand_r
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(hand_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone thigh_r
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(thigh_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: IsSimulatingPhysics on his mesh from IsSimulatingPhysics, first op 0xff, bone calf_r
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(calf_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(foot_r) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(thigh_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(calf_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
[   24.478] [t09644] Cut: his mesh answers IsSimulatingPhysics(foot_l) = 1 as flat's simulating mesh would (Dismember Function Delayed)
```

## Per case: every Cut watch (about 0.5 s apart, from the cut)

| case | log time s | Spawn Bone | copy from stump cm | hold broken | hold force | his Spawn Bone body | copy Spawn Bone body |
|---|---|---|---|---|---|---|---|
| r20_flat_thigh | 25.0 | thigh_l | 8 | 0 | lin 0 ang 0 | thigh_l body at 458 472 54, mass 2.61, simulating 1, collision 3, hidden 0 | thigh_l body at 458 472 54, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_flat_thigh | 25.5 | thigh_l | 8 | 0 | lin 74 ang 1514 | thigh_l body at 468 468 51, mass 2.61, simulating 1, collision 3, hidden 0 | thigh_l body at 468 468 51, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_flat_thigh | 26.0 | thigh_l | 8 | 0 | lin 49 ang 280 | thigh_l body at 481 466 29, mass 2.61, simulating 1, collision 3, hidden 0 | thigh_l body at 481 466 29, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_flat_thigh | 26.5 | thigh_l | 9 | 1 | lin 759 ang 3364 | thigh_l body at 489 482 23, mass 2.61, simulating 1, collision 3, hidden 0 | thigh_l body at 492 482 23, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_flat_thigh | 27.0 | thigh_l | 46 | 1 | lin 759 ang 3364 | thigh_l body at 486 491 20, mass 9.18, simulating 1, collision 3, hidden 0 | thigh_l body at 513 491 12, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_flat_thigh | 27.5 | thigh_l | 34 | 1 | lin 759 ang 3364 | thigh_l body at 512 497 21, mass 9.18, simulating 1, collision 3, hidden 0 | thigh_l body at 516 492 7, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_flat_thigh | 28.1 | thigh_l | 29 | 1 | lin 759 ang 3364 | thigh_l body at 530 497 24, mass 9.18, simulating 1, collision 3, hidden 0 | thigh_l body at 513 498 7, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_flat_thigh | 28.6 | thigh_l | 29 | 1 | lin 759 ang 3364 | thigh_l body at 536 498 21, mass 9.18, simulating 1, collision 3, hidden 0 | thigh_l body at 513 498 7, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_flat_thigh | 29.1 | thigh_l | 26 | 1 | lin 759 ang 3364 | thigh_l body at 531 502 19, mass 9.18, simulating 1, collision 3, hidden 0 | thigh_l body at 513 498 7, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_flat_thigh | 29.6 | thigh_l | 26 | 1 | lin 759 ang 3364 | thigh_l body at 535 502 18, mass 9.18, simulating 1, collision 3, hidden 0 | thigh_l body at 513 498 7, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_foot_then_calf | 22.7 | foot_r | 37 | 0 | lin 0 ang 0 | foot_r body at 1002 707 14, mass 1.29, simulating 0, collision 3, hidden 0 | foot_r body at 1001 713 14, mass 3.06, simulating 1, collision 3, hidden 0 |
| r20_vr_foot_then_calf | 23.2 | foot_r | 57 | 0 | lin 962 ang 172 | foot_r body at 1002 707 14, mass 1.29, simulating 0, collision 3, hidden 0 | foot_r body at 1005 716 5, mass 3.06, simulating 1, collision 3, hidden 0 |
| r20_vr_foot_then_calf | 23.7 | foot_r | 57 | 0 | lin 962 ang 172 | foot_r body at 1002 707 14, mass 1.29, simulating 0, collision 3, hidden 0 | foot_r body at 1005 716 5, mass 3.06, simulating 1, collision 3, hidden 0 |
| r20_vr_foot_then_calf | 24.2 | foot_r | 57 | 0 | lin 962 ang 172 | foot_r body at 1002 707 14, mass 1.29, simulating 0, collision 3, hidden 0 | foot_r body at 1005 716 5, mass 3.06, simulating 1, collision 3, hidden 0 |
| r20_vr_foot_then_calf | 24.7 | foot_r | 57 | 0 | lin 962 ang 172 | foot_r body at 1002 707 14, mass 1.29, simulating 0, collision 3, hidden 0 | foot_r body at 1005 716 5, mass 3.06, simulating 1, collision 3, hidden 0 |
| r20_vr_foot_then_calf | 25.2 | foot_r | 57 | 0 | lin 962 ang 172 | foot_r body at 1002 707 14, mass 1.29, simulating 0, collision 3, hidden 0 | foot_r body at 1005 716 5, mass 3.06, simulating 1, collision 3, hidden 0 |
| r20_vr_foot_then_calf | 25.7 | calf_r | 38 | 0 | lin 962 ang 172 | calf_r body at 1009 700 37, mass 1.81, simulating 0, collision 3, hidden 0 | calf_r body at 1009 700 37, mass 5.97, simulating 1, collision 3, hidden 0 |
| r20_vr_foot_then_calf | 26.2 | calf_r | 9 | 0 | lin 962 ang 172 | calf_r body at 981 706 7, mass 1.81, simulating 1, collision 3, hidden 0 | calf_r body at 991 702 15, mass 5.97, simulating 1, collision 3, hidden 0 |
| r20_vr_foot_then_calf | 26.7 | calf_r | 15 | 0 | lin 962 ang 172 | calf_r body at 981 705 7, mass 1.81, simulating 1, collision 3, hidden 0 | calf_r body at 991 696 15, mass 5.97, simulating 1, collision 3, hidden 0 |
| r20_vr_foot_then_calf | 27.2 | calf_r | 24 | 0 | lin 962 ang 172 | calf_r body at 985 706 6, mass 1.81, simulating 1, collision 3, hidden 0 | calf_r body at 991 695 14, mass 5.97, simulating 1, collision 3, hidden 0 |
| r20_vr_foot_then_calf | 27.7 | calf_r | 18 | 0 | lin 962 ang 172 | calf_r body at 990 705 6, mass 5.97, simulating 1, collision 3, hidden 0 | calf_r body at 992 703 15, mass 5.97, simulating 1, collision 3, hidden 0 |
| r20_vr_foot_then_calf | 28.2 | calf_r | 20 | 0 | lin 962 ang 172 | calf_r body at 990 703 6, mass 5.97, simulating 1, collision 3, hidden 0 | calf_r body at 992 701 15, mass 5.97, simulating 1, collision 3, hidden 0 |
| r20_vr_foot_then_calf | 28.7 | calf_r | 21 | 0 | lin 962 ang 172 | calf_r body at 990 703 6, mass 5.97, simulating 1, collision 3, hidden 0 | calf_r body at 991 701 14, mass 5.97, simulating 1, collision 3, hidden 0 |
| r20_vr_foot_then_calf | 29.3 | calf_r | 24 | 0 | lin 962 ang 172 | calf_r body at 989 701 6, mass 5.97, simulating 1, collision 3, hidden 0 | calf_r body at 992 701 15, mass 5.97, simulating 1, collision 3, hidden 0 |
| r20_vr_foot_then_calf | 29.8 | calf_r | 25 | 0 | lin 962 ang 172 | calf_r body at 990 702 6, mass 5.97, simulating 1, collision 3, hidden 0 | calf_r body at 991 701 15, mass 5.97, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_1 | 25.9 | thigh_l | 9 | 0 | lin 0 ang 0 | thigh_l body at 945 499 77, mass 2.61, simulating 0, collision 3, hidden 0 | thigh_l body at 945 499 77, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_1 | 26.4 | thigh_l | 8 | 0 | lin 77 ang 1136 | thigh_l body at 928 502 54, mass 2.61, simulating 1, collision 3, hidden 0 | thigh_l body at 928 502 54, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_1 | 26.9 | thigh_l | 8 | 0 | lin 37 ang 349 | thigh_l body at 905 508 50, mass 2.61, simulating 1, collision 3, hidden 0 | thigh_l body at 905 508 50, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_1 | 27.4 | thigh_l | 8 | 0 | lin 710 ang 1692 | thigh_l body at 887 509 22, mass 2.61, simulating 1, collision 3, hidden 0 | thigh_l body at 886 510 23, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_1 | 27.9 | thigh_l | 25 | 0 | lin 710 ang 1692 | thigh_l body at 878 503 22, mass 9.18, simulating 1, collision 3, hidden 0 | thigh_l body at 865 502 13, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_1 | 28.4 | thigh_l | 31 | 0 | lin 710 ang 1692 | thigh_l body at 867 503 22, mass 9.18, simulating 1, collision 3, hidden 0 | thigh_l body at 861 501 7, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_1 | 28.9 | thigh_l | 45 | 0 | lin 710 ang 1692 | thigh_l body at 846 521 23, mass 9.18, simulating 1, collision 3, hidden 0 | thigh_l body at 864 496 7, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_1 | 29.5 | thigh_l | 59 | 0 | lin 710 ang 1692 | thigh_l body at 840 535 18, mass 9.18, simulating 1, collision 3, hidden 0 | thigh_l body at 864 495 7, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_1 | 30.0 | thigh_l | 60 | 0 | lin 710 ang 1692 | thigh_l body at 835 535 15, mass 9.18, simulating 1, collision 3, hidden 0 | thigh_l body at 864 495 7, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_1 | 30.5 | thigh_l | 60 | 0 | lin 710 ang 1692 | thigh_l body at 835 536 15, mass 9.18, simulating 1, collision 3, hidden 0 | thigh_l body at 864 495 7, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_2 | 56.1 | thigh_l | 9 | 0 | lin 0 ang 0 | thigh_l body at 464 484 77, mass 2.61, simulating 0, collision 3, hidden 0 | thigh_l body at 464 484 77, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_2 | 56.6 | thigh_l | 8 | 0 | lin 84 ang 1364 | thigh_l body at 456 496 56, mass 2.61, simulating 1, collision 3, hidden 0 | thigh_l body at 456 497 56, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_2 | 57.1 | thigh_l | 8 | 0 | lin 43 ang 271 | thigh_l body at 449 504 52, mass 2.61, simulating 1, collision 3, hidden 0 | thigh_l body at 449 504 52, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_2 | 57.6 | thigh_l | 8 | 0 | lin 63 ang 726 | thigh_l body at 441 512 35, mass 2.61, simulating 1, collision 3, hidden 0 | thigh_l body at 441 512 35, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_2 | 58.1 | thigh_l | 13 | 0 | lin 745 ang 4415 | thigh_l body at 433 516 22, mass 2.61, simulating 1, collision 3, hidden 0 | thigh_l body at 426 520 22, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_2 | 58.6 | thigh_l | 57 | 0 | lin 745 ang 4415 | thigh_l body at 434 511 21, mass 9.18, simulating 1, collision 3, hidden 0 | thigh_l body at 405 527 7, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_2 | 59.1 | thigh_l | 39 | 0 | lin 745 ang 4415 | thigh_l body at 419 515 22, mass 9.18, simulating 1, collision 3, hidden 0 | thigh_l body at 403 521 7, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_2 | 59.6 | thigh_l | 45 | 0 | lin 745 ang 4415 | thigh_l body at 423 544 22, mass 9.18, simulating 1, collision 3, hidden 0 | thigh_l body at 403 520 7, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_2 | 60.1 | thigh_l | 40 | 0 | lin 745 ang 4415 | thigh_l body at 410 554 14, mass 9.18, simulating 1, collision 3, hidden 0 | thigh_l body at 403 520 7, mass 9.18, simulating 1, collision 3, hidden 0 |
| r20_vr_thigh_2 | 60.6 | thigh_l | 43 | 0 | lin 745 ang 4415 | thigh_l body at 412 557 14, mass 9.18, simulating 1, collision 3, hidden 0 | thigh_l body at 403 520 7, mass 9.18, simulating 1, collision 3, hidden 0 |
| r6_vr_calf_cut_1 | 24.7 | calf_r | 38 | 0 | lin 0 ang 0 | calf_r body at 440 710 37, mass 1.81, simulating 0, collision 3, hidden 0 | calf_r body at 440 710 37, mass 5.97, simulating 1, collision 3, hidden 0 |
| r6_vr_calf_cut_1 | 25.3 | calf_r | 32 | 0 | lin 196 ang 642 | calf_r body at 440 707 25, mass 1.81, simulating 1, collision 3, hidden 0 | calf_r body at 441 707 25, mass 5.97, simulating 1, collision 3, hidden 0 |
| r6_vr_calf_cut_1 | 25.8 | calf_r | 33 | 0 | lin 46 ang 723 | calf_r body at 442 706 25, mass 1.81, simulating 1, collision 3, hidden 0 | calf_r body at 442 706 25, mass 5.97, simulating 1, collision 3, hidden 0 |
| r6_vr_calf_cut_1 | 26.3 | calf_r | 32 | 0 | lin 135 ang 801 | calf_r body at 441 702 23, mass 1.81, simulating 1, collision 3, hidden 0 | calf_r body at 441 702 23, mass 5.97, simulating 1, collision 3, hidden 0 |
| r6_vr_calf_cut_1 | 26.8 | calf_r | 29 | 0 | lin 143 ang 912 | calf_r body at 443 700 21, mass 1.81, simulating 1, collision 3, hidden 0 | calf_r body at 443 700 21, mass 5.97, simulating 1, collision 3, hidden 0 |
| r6_vr_calf_cut_1 | 27.3 | calf_r | 28 | 0 | lin 106 ang 1180 | calf_r body at 449 692 21, mass 1.81, simulating 1, collision 3, hidden 0 | calf_r body at 450 692 21, mass 5.97, simulating 1, collision 3, hidden 0 |
| r6_vr_calf_cut_1 | 27.8 | calf_r | 30 | 0 | lin 106 ang 901 | calf_r body at 449 689 21, mass 1.81, simulating 1, collision 3, hidden 0 | calf_r body at 449 689 21, mass 5.97, simulating 1, collision 3, hidden 0 |
| r6_vr_calf_cut_1 | 28.3 | calf_r | 31 | 0 | lin 58 ang 741 | calf_r body at 445 709 22, mass 1.81, simulating 1, collision 3, hidden 0 | calf_r body at 445 709 22, mass 5.97, simulating 1, collision 3, hidden 0 |
| r6_vr_calf_cut_1 | 28.8 | calf_r | 28 | 0 | lin 80 ang 581 | calf_r body at 447 697 20, mass 1.81, simulating 1, collision 3, hidden 0 | calf_r body at 448 697 19, mass 5.97, simulating 1, collision 3, hidden 0 |
| r6_vr_calf_cut_1 | 29.3 | calf_r | 30 | 0 | lin 53 ang 592 | calf_r body at 440 718 22, mass 1.81, simulating 1, collision 3, hidden 0 | calf_r body at 440 719 22, mass 5.97, simulating 1, collision 3, hidden 0 |
| r20_flat_arm_cut | 24.2 | lowerarm_l | 21 | 0 | lin 0 ang 0 | lowerarm_l body at 440 462 77, mass 0.61, simulating 1, collision 3, hidden 0 | lowerarm_l body at 440 462 77, mass 2.25, simulating 1, collision 3, hidden 0 |
| r20_flat_arm_cut | 24.7 | lowerarm_l | 23 | 0 | lin 14 ang 26 | lowerarm_l body at 463 464 79, mass 0.61, simulating 1, collision 3, hidden 0 | lowerarm_l body at 463 464 79, mass 2.25, simulating 1, collision 3, hidden 0 |
| r20_flat_arm_cut | 25.2 | lowerarm_l | 23 | 0 | lin 15 ang 61 | lowerarm_l body at 457 464 75, mass 0.61, simulating 1, collision 3, hidden 0 | lowerarm_l body at 457 464 75, mass 2.25, simulating 1, collision 3, hidden 0 |
| r20_flat_arm_cut | 25.7 | lowerarm_l | 23 | 0 | lin 14 ang 66 | lowerarm_l body at 456 462 74, mass 0.61, simulating 1, collision 3, hidden 0 | lowerarm_l body at 456 462 74, mass 2.25, simulating 1, collision 3, hidden 0 |
| r20_flat_arm_cut | 26.2 | lowerarm_l | 23 | 0 | lin 15 ang 70 | lowerarm_l body at 456 462 74, mass 0.61, simulating 1, collision 3, hidden 0 | lowerarm_l body at 456 463 74, mass 2.25, simulating 1, collision 3, hidden 0 |
| r20_vr_arm_cut_1 | 24.5 | lowerarm_l | 24 | 0 | lin 0 ang 0 | lowerarm_l body at 739 410 133, mass 0.61, simulating 0, collision 3, hidden 0 | lowerarm_l body at 739 410 133, mass 2.25, simulating 1, collision 3, hidden 0 |
| r20_vr_arm_cut_1 | 25.0 | lowerarm_l | 100 | 0 | lin 731 ang 1970 | lowerarm_l body at 728 424 96, mass 0.61, simulating 0, collision 3, hidden 0 | lowerarm_l body at 762 374 52, mass 2.25, simulating 1, collision 3, hidden 0 |
| r20_vr_arm_cut_1 | 25.5 | lowerarm_l | 165 | 0 | lin 731 ang 1970 | lowerarm_l body at 726 426 96, mass 0.61, simulating 0, collision 3, hidden 0 | lowerarm_l body at 779 330 4, mass 2.25, simulating 1, collision 3, hidden 0 |
| r20_vr_arm_cut_1 | 26.0 | lowerarm_l | 170 | 0 | lin 731 ang 1970 | lowerarm_l body at 738 441 94, mass 0.61, simulating 0, collision 3, hidden 0 | lowerarm_l body at 778 331 3, mass 2.25, simulating 1, collision 3, hidden 0 |
| r20_vr_arm_cut_1 | 26.5 | lowerarm_l | 170 | 0 | lin 731 ang 1970 | lowerarm_l body at 739 446 93, mass 0.61, simulating 0, collision 3, hidden 0 | lowerarm_l body at 778 331 3, mass 2.25, simulating 1, collision 3, hidden 0 |
| r20_vr_arm_cut_2 | 23.4 | lowerarm_l | 24 | 0 | lin 0 ang 0 | lowerarm_l body at 976 489 113, mass 0.61, simulating 0, collision 3, hidden 0 | lowerarm_l body at 976 489 113, mass 2.25, simulating 1, collision 3, hidden 0 |
| r20_vr_arm_cut_2 | 23.9 | lowerarm_l | 107 | 0 | lin 813 ang 8068 | lowerarm_l body at 956 482 96, mass 0.61, simulating 0, collision 3, hidden 0 | lowerarm_l body at 1003 483 44, mass 2.25, simulating 1, collision 3, hidden 0 |
| r20_vr_arm_cut_2 | 24.4 | lowerarm_l | 144 | 0 | lin 813 ang 8068 | lowerarm_l body at 957 481 94, mass 0.61, simulating 0, collision 3, hidden 0 | lowerarm_l body at 1030 487 3, mass 2.25, simulating 1, collision 3, hidden 0 |
| r20_vr_arm_cut_2 | 24.9 | lowerarm_l | 142 | 0 | lin 813 ang 8068 | lowerarm_l body at 960 483 93, mass 0.61, simulating 0, collision 3, hidden 0 | lowerarm_l body at 1029 487 3, mass 2.25, simulating 1, collision 3, hidden 0 |
| r20_vr_arm_cut_2 | 25.4 | lowerarm_l | 141 | 0 | lin 813 ang 8068 | lowerarm_l body at 960 488 93, mass 0.61, simulating 0, collision 3, hidden 0 | lowerarm_l body at 1029 487 3, mass 2.25, simulating 1, collision 3, hidden 0 |

Flat thigh: the hold broke by itself at about 1.5 s (broken 1), and the copy then lay 26-46 cm away, as in round 17's flat_thigh_1. VR thighs: from about 2 s the copy lay 25-60 cm away, with broken 0 and the force frozen.

## Flat arm vs VR arm, Cut watch verbatim
### r20_flat_arm_cut
```
[   24.189] [t49448] Cut watch: copy simulating 1 at its lowerarm_l, velocity 0 cm/s, component at 452 480 -10
[   24.189] [t49448] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 447 467 108; his lowerarm_l at 439 464 89 (21 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 439 464 89 (21 cm from the stump)
[   24.190] [t49448] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0, force lin 0 ang 0
[   24.190] [t49448] Cut watch: his lowerarm_l body at 440 462 77, mass 0.61, simulating 1, collision 3, hidden 0
[   24.190] [t49448] Cut watch: copy lowerarm_l body at 440 462 77, mass 2.25, simulating 1, collision 3, hidden 0
[   24.699] [t49448] Cut watch: copy simulating 1 at its lowerarm_l, velocity 16 cm/s, component at 369 504 62
[   24.699] [t49448] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 450 465 107; his lowerarm_l at 455 461 87 (21 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 458 463 86 (23 cm from the stump)
[   24.699] [t49448] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0, force lin 14 ang 26
[   24.699] [t49448] Cut watch: his lowerarm_l body at 463 464 79, mass 0.61, simulating 1, collision 3, hidden 0
[   24.699] [t49448] Cut watch: copy lowerarm_l body at 463 464 79, mass 2.25, simulating 1, collision 3, hidden 0
[   25.213] [t49448] Cut watch: copy simulating 1 at its lowerarm_l, velocity 27 cm/s, component at 365 508 64
[   25.213] [t49448] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 448 466 105; his lowerarm_l at 451 462 85 (21 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 453 464 83 (23 cm from the stump)
[   25.214] [t49448] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0, force lin 15 ang 61
[   25.214] [t49448] Cut watch: his lowerarm_l body at 457 464 75, mass 0.61, simulating 1, collision 3, hidden 0
[   25.214] [t49448] Cut watch: copy lowerarm_l body at 457 464 75, mass 2.25, simulating 1, collision 3, hidden 0
[   25.726] [t49448] Cut watch: copy simulating 1 at its lowerarm_l, velocity 1 cm/s, component at 370 520 70
[   25.726] [t49448] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 448 463 104; his lowerarm_l at 449 462 84 (21 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 452 463 81 (23 cm from the stump)
[   25.726] [t49448] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0, force lin 14 ang 66
[   25.726] [t49448] Cut watch: his lowerarm_l body at 456 462 74, mass 0.61, simulating 1, collision 3, hidden 0
[   25.726] [t49448] Cut watch: copy lowerarm_l body at 456 462 74, mass 2.25, simulating 1, collision 3, hidden 0
[   26.072] [t49448] EXPECT PASS: arm_health_l <= 0.5 (is 0.1) - the game holds a cut-off arm at 0
[   26.227] [t49448] Cut watch: copy simulating 1 at its lowerarm_l, velocity 2 cm/s, component at 373 524 71
[   26.227] [t49448] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 448 463 104; his lowerarm_l at 449 462 83 (21 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 452 463 81 (23 cm from the stump)
[   26.227] [t49448] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0, force lin 15 ang 70
[   26.227] [t49448] Cut watch: his lowerarm_l body at 456 462 74, mass 0.61, simulating 1, collision 3, hidden 0
[   26.227] [t49448] Cut watch: copy lowerarm_l body at 456 463 74, mass 2.25, simulating 1, collision 3, hidden 0
```

### r20_vr_arm_cut_1
```
[   24.482] [t09644] Cut watch: copy simulating 1 at its lowerarm_l, velocity 0 cm/s, component at 722 442 11
[   24.482] [t09644] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 726 426 140; his lowerarm_l at 730 405 128 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 730 405 128 (24 cm from the stump)
[   24.483] [t09644] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0, force lin 0 ang 0
[   24.483] [t09644] Cut watch: his lowerarm_l body at 739 410 133, mass 0.61, simulating 0, collision 3, hidden 0
[   24.483] [t09644] Cut watch: copy lowerarm_l body at 739 410 133, mass 2.25, simulating 1, collision 3, hidden 0
[   24.991] [t09644] Cut watch: copy simulating 1 at its lowerarm_l, velocity 429 cm/s, component at 704 478 45
[   24.991] [t09644] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 726 429 131; his lowerarm_l at 723 424 107 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 773 377 59 (100 cm from the stump)
[   24.992] [t09644] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0, force lin 731 ang 1970
[   24.992] [t09644] Cut watch: his lowerarm_l body at 728 424 96, mass 0.61, simulating 0, collision 3, hidden 0
[   24.992] [t09644] Cut watch: copy lowerarm_l body at 762 374 52, mass 2.25, simulating 1, collision 3, hidden 0
[   25.504] [t09644] Cut watch: copy simulating 1 at its lowerarm_l, velocity 1 cm/s, component at 820 258 94
[   25.504] [t09644] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 732 431 130; his lowerarm_l at 731 430 106 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 789 338 6 (165 cm from the stump)
[   25.505] [t09644] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0, force lin 731 ang 1970
[   25.505] [t09644] Cut watch: his lowerarm_l body at 726 426 96, mass 0.61, simulating 0, collision 3, hidden 0
[   25.505] [t09644] Cut watch: copy lowerarm_l body at 779 330 4, mass 2.25, simulating 1, collision 3, hidden 0
[   26.004] [t09644] Cut watch: copy simulating 1 at its lowerarm_l, velocity 0 cm/s, component at 818 320 121
[   26.004] [t09644] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 737 443 129; his lowerarm_l at 734 439 105 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 787 339 4 (170 cm from the stump)
[   26.005] [t09644] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0, force lin 731 ang 1970
[   26.005] [t09644] Cut watch: his lowerarm_l body at 738 441 94, mass 0.61, simulating 0, collision 3, hidden 0
[   26.005] [t09644] Cut watch: copy lowerarm_l body at 778 331 3, mass 2.25, simulating 1, collision 3, hidden 0
[   26.364] [t09644] EXPECT PASS: arm_health_l <= 0.5 (is 0.1) - the game holds a cut-off arm at 0
[   26.461] [t09644] EXPECT PASS: inj_arm_l = 2 (is 2) - a cut-off arm hangs
[   26.518] [t09644] Cut watch: copy simulating 1 at its lowerarm_l, velocity 0 cm/s, component at 819 320 121
[   26.518] [t09644] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 737 444 128; his lowerarm_l at 741 442 104 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 787 339 4 (170 cm from the stump)
[   26.519] [t09644] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0, force lin 731 ang 1970
[   26.519] [t09644] Cut watch: his lowerarm_l body at 739 446 93, mass 0.61, simulating 0, collision 3, hidden 0
[   26.519] [t09644] Cut watch: copy lowerarm_l body at 778 331 3, mass 2.25, simulating 1, collision 3, hidden 0
```

## results
```
r20_vr_thigh_1                           shared  pass      pass 488 fail 0   24 s spawn 945 490 fps 71.9
r20_vr_thigh_2                           shared  pass      pass 488 fail 0   30 s spawn 460 477 fps 72
r20_flat_thigh                           shared  pass      pass 488 fail 0   24 s spawn 460 477 fps 72
r20_vr_foot_then_calf                    shared  pass      pass 1 fail 0   14 s spawn 1010 708 fps 72
r6_vr_calf_cut_1                         shared  pass      pass 256 fail 0   52 s spawn 433 708 fps 69.5
r18_vr_ko_capsule                        shared  pass      pass 231 fail 0   18 s spawn 482 958 fps 72
r20_flat_arm_cut                         shared  pass      pass 1 fail 0   10 s spawn 460 477 fps 72
r20_vr_arm_cut_1                         shared  pass      pass 2 fail 0   10 s spawn 722 442 fps 72
r20_vr_arm_cut_2                         shared  pass      pass 2 fail 0    9 s spawn 945 490 fps 72
```
