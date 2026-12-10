# Stuck blade in the flat game: what keeps it in, what lets it out

Source: `C:\Users\matth\Documents\Codex\HalfSwordDecomp\decompiled\functions\...` (Kismet bytecode).
`@N` means an offset inside that asset's `ExecuteUbergraph_*` unless a function name is given.
Short names used below: **CWS** = `Constraint_Weapon_Stuck_BP`, **MW** = `ModularWeaponBP`, **WB** = `Willie_BP`.
I re-sorted each ubergraph by offset to read it (the listing's blocks are out of order). The quotes keep the listing's own `offset: EX_...` lines.
All WB offsets cited here are below 774856, where internals-map.md says the WB listing stays reliable.

## Summary

- **Two different keep rules, chosen by the `Meat` tag** on the hit component (`Is Meat`, set at CWS @1050). Bodies use the meat rule. Wood and other things use the non-meat rule.
- **Meat (bodies), checked every tick at @25501-@26093.** The joint is kept while both of these hold:
  - `(Hitting Body OR NOT Activate Constraint OR Dismemberment In Progress)`
  - `|GetConstraintForce(Constraint).Linear| + |...Angular| < 100000 × (Activate Constraint ? Bone Mass : 1)`

  If either fails, the tick jumps to the release body (@26093 → 35354 → @35356 `Jump 20169`). The force is read from CWS's own `Constraint` component, which it adds from template `NODE_AddPhysicsConstraintComponent-2`.
- **`Hitting Body` comes from a sphere trace each tick, not from an overlap** (@35471-@37601). The trace is `Component 2 (Body).K2_SphereTraceComponent`, run from the blade `Base` (moved toward the Tip by `50 − bladeLen` on thrusts) to the `Tip`. Radius is 3 cm, or 15 cm with `Spikes (temp)`.
  - It counts only if the first hit bone is the stuck bone, a bone in `Ignore Bone Array`, or the weapon is ammo/spikes.
  - If it hits a different bone, the joint is moved to that bone (Renew, @40685-@40987) and kept.
  - If it misses everything, `Hitting Body` stays false, so the **next** tick releases. The decision uses the previous tick's trace.
- **Non-meat (wood, props), @35361-@35456.** The game calls `Release Constraint` when `|AngularForce| == 0` **and** `NewVar_14`. `NewVar_14` is set 0.2 s after spawn, at the same time the break thresholds are set (@3335).
  - In practice this means: release once the physics joint has broken. A broken joint reads zero force. The break threshold is `clamp(|StartImpact|·MRC(Density,1000..1e6 → 3500..EdgeSharp), 0, 2.5e6)` (@2771-@3315).
- **What a constant "force 0" does under VR:**
  - Meat: the force part of the keep test always passes, so **pulling can never tear a blade out of a body**. Only the trace (blade no longer in the body), dismemberment, the thrust key, or the stuck limb being cut off can free it.
  - Meat: "locks in bone" (`|F| > 150`, @30044) never happens, and the ongoing internal damage that scales with F is 0.
  - Non-meat: the joint is released about 0.2 s after it is made.
- **How the flat player frees a stuck blade:** pressing **Thrust** again (`Thrust R/L` event, WB @768308/@764537, then a 0.1 s RetriggerableDelay). If the weapon's `Stuck Constraints Array` is not empty, the game calls `Weapon.Release All Jammed Bones` (WB @131812 R, @129948 L).
  - Switching the right hand to vertical reverse grip also releases it (WB @132178).
  - **Letting go of the grip, dropping or picking up the weapon never releases it.** No grab, drop or pickup path calls any release function.
- **Other things that free a blade:**
  - The stuck limb is dismembered: CWS @24427 waits 0.1 s, then calls `My Weapon.Release All Jammed Bones` (@18334).
  - The victim loses limbs: WB loops over the victim's `Impaled By` array and releases each weapon (@245866, @259696, @270326, @279537, @280686, reached from the dismember code at e.g. @698952/@702172).
  - The `AI  Unstuck Jammed Weapons` event (WB @757276; no blueprint caller was found).
  - The body component becomes invalid: @25467 → @42639 `Clear Stuck Bone` + `K2_DestroyActor`.
- **Collision while stuck:**
  - The constraint pair has no collision (`SetDisableCollision(IsMeat OR IsAmmo)`, @1130).
  - CollisionDisabler `DisableCollision_SkeletalVsSingleBody(Willie.Mesh, Ignore Bone Array, weapon)` covers the *neighbouring* bones within 10 cm of the entry point (@5782, @6927).
  - The weapon ignores channel 18 = `Guts` (@15601).
- **Collision on release:** all of that is undone right away, with no grace period: `EnableCollision_SkeletalVsSingleBody(Mesh, Rigid Bones, weapon)` @19941, Guts back to Block @20683, and `SetDisableCollision(false)` + `BreakConstraint` @19612-@19667.
  - Only `Release All Jammed Bones` adds a grace period: `Temporary Disable Damage` = `Temp Disable Damage` true for 0.2 s (RetriggerableDelay, MW @77083 → @93). During it, hits do no damage and cannot re-stick.
  - The joint's own trace/force release does **not** call it.
- **`GGAGA` (MW @79495 → @79479)** runs on every release. It sets `Stuck In Body = false`. If `Last Parent` is valid, it also adds a default PhysicsConstraint between `BaseMesh` and `Last Parent.Mesh` for 2 frames, then breaks and destroys it (@2861-@3157 → @2558 → @2453). What that is for is unclear (see section 3).

---

## 1. Constraint_Weapon_Stuck_BP: the keep/release rule

### 1.1 Entry points (event stub → ubergraph offset)

| Event | UG offset |
|---|---|
| ReceiveBeginPlay | 25305 (Delay 0 → @724) |
| ReceiveTick | 25360 |
| Release Constraint | 42704 (`Jump 35354` → `Jump 20169`) |
| Event Destroy Self | 45068 (`Jump 196`) |
| ReceiveDestroyed | 45073 (`Jump 20145`) |
| Event Lock and Unlock Constraint | 45067 (`EX_PopExecutionFlow`, an **empty** event) |
| Renew Costrained Bone | 44740 |
| Call Dismember | 45062 (`Jump 22412`) |
| Check Dismember 2 | 42699 (`Jump 21912`) |
| Box BeginOverlap / EndOverlap | 42773 / 44943 (dismemberment markers only, see 1.6) |

Tick rate: every frame. The CDO has `PrimaryActorTick.bCanEverTick = true` (json line ~8277). I found no TickInterval override or SetTickInterval call.

### 1.2 Tick guard and the force read (@25360-@25551)

```
25370: EX_CallMath ...IsValid  [Constraint]        25389: EX_PopExecutionFlowIfNot   (no constraint → nothing)
25409: EX_CallMath ...IsValid  [My Weapon]         25428: EX_PopExecutionFlowIfNot
25448: EX_CallMath ...IsValid  [Component 2 (Body)]
25467: EX_JumpIfNot 42639                           (body gone → Clear Stuck Bone + DestroyActor)
25481: EX_PushExecutionFlow 41002   25486: ...41477   25491: ...42304   25496: ...35471
25501: EX_Context
25502:     EX_InstanceVariable [Constraint]
25523:     EX_FinalFunction import /Script/Engine->PhysicsConstraintComponent->GetConstraintForce
25532:         EX_LocalVariable [CallFunc_GetConstraintForce_OutLinearForce_1]
25541:         EX_LocalVariable [CallFunc_GetConstraintForce_OutAngularForce_1]
25551: EX_JumpIfNot 35361
25556:     EX_InstanceVariable [Is Meat]                (non-meat → @35361 rule)
```

`Constraint` is CWS's own PhysicsConstraintComponent. It is created at @828-@874 with `AddComponent(NODE_AddPhysicsConstraintComponent-2)` and connected at @1490-@1548: `SetConstrainedComponents(Component 2 (Body), Dismember Bone Name, Component 1 (Weapon), Bone Name 1)`. MW passes `Component 1 = BaseMesh` and `Bone Name 1 = Grip` (MW @45490-@45580).

### 1.3 Meat keep test (@25565-@26093), quoted

```
25575: Not_PreBool([Activate Constraint])                              → notAct
25604: BooleanOR([Hitting Body], notAct)                               → OR_1
25642: BooleanOR(OR_1, [Dismemberment In Progress])                    → OR_4
25688: VSize(OutAngularForce_1)  25725: VSize(OutLinearForce_1)
25762: Add_DoubleDouble(|lin|, |ang|)                                  → Fsum
25808: PrimitiveCast [Bone Mass]
25837: SelectFloat(A=BoneMass, B=1, bPickA=[Activate Constraint])
25892: Multiply_DoubleDouble(100000, select)                           → limit
25930: Less_DoubleDouble(Fsum, limit)
25968: BooleanAND(OR_4, Less)
26006: BooleanOR(AND, False)
26036: Not_PreBool([Is Meat]);   26065: BooleanOR(prev, notMeat)
26093: EX_JumpIfNot 35354        → 35354: PopExecutionFlowIfNot(True); 35356: EX_Jump 20169  (= release)
```

So the joint is **kept** when `(HittingBody || !ActivateConstraint || DismembermentInProgress) && (|Flin|+|Fang| < 100000·(Activate ? BoneMass : 1))`. Otherwise it is **released** through the same body that the `Release Constraint` event uses.

Where the inputs are set:
- `Bone Mass`: `GetBoneMass(Dismember Bone Name, true)` on the body skeletal mesh, @522-@600. `Bone Health = BoneMass·1000` (@684).
- `Activate Constraint`:
  - `true` at @386. This runs after `Delay(0)` (@1586, SkipOffset 386), so about one frame after setup.
  - `false` at @40799, when the joint moves to a neighbouring bone (Renew).
- `Hitting Body`: see 1.4. It is set false at the start of each trace (@35481), true on a valid hit (@37590), and true on Renew (@40788).
- `Dismemberment In Progress`: false at @19022 (0.1 s after dismember) and in other dismember code (@23627, not traced).
- Units: GetConstraintForce returns engine units (Chaos linear ≈ kg·cm/s²). I did not check the exact scaling. A 2-5 kg limb bone gives a limit of 2e5-5e5.

### 1.4 The in-body sphere trace that sets `Hitting Body` (@35471-@40987)

This runs as the last sequence pin of each tick (pushed at @25496), **after** the keep test above. Its result is used on the next tick.

```
35471: EX_PopExecutionFlowIfNot [Is Meat]
35481: LetBool [Hitting Body] = False      35492: LetBool [Through] = False
35525: Array_Clear [Overlapping Bones]
35544: EX_PushExecutionFlow 37852
35589/35639: K2_GetComponentLocation([Tip]) / ([Base])
35667: GetDirectionUnitVector(Tip, Base)      (direction Base→Tip)
35713: Vector_Distance(Base, Tip)             (blade length)
35759: SelectFloat(50, 0, [Thrust?])
35814: MapRangeClamped(len, 0, 50, sel, 0)    (thrust: 50−len for len<50, else 0; cut: 0)
35970: Add_VectorVector(Base, dir·shift)      → TraceStart
36016: SelectFloat(15, 3, [Spikes (temp)])    → radius
36092: EX_Context [Component 2 (Body)]
36114:   K2_SphereTraceComponent(TraceStart, Tip, radius, bTraceComplex=False, bShowTrace=False, bPersistentShowTrace=False, ...)
36190: EX_PopExecutionFlowIfNot ReturnValue   (miss → pop to 37852)
36391: EqualEqual_NameName(HitBoneName, [Dismember Bone Name])
36451: Array_Contains([Ignore Bone Array], HitBoneName)
36489/36527/36565: OR ... OR [Is Ammo] OR [Spikes (temp)]
36593: PopExecutionFlowIfNot  → else 36784: [Distance] = hit.Distance; 36992: [In Location]; 37200: [In Norm]; 37408: [Hit Bone Name]; 37435: [Hit Result Pos]
37510-37566: (HitBone == DismemberBone) OR Is Ammo OR Spikes
37576: EX_JumpIfNot 37602
37590: LetBool [Hitting Body] = True      37601: PopExecutionFlow
37602-37832: (other bone) Array_AddUnique [Overlapping Bones], HitBoneName
```

- `Tip` and `Base` are the weapon's own `Closest Tip` and `Base` scene components (MW @45821-@45852, @46275-@46306). The trace therefore runs along the real blade.
- The trace tests **only the victim's body component** (a component trace, no channel or object types).
- When `Hitting Body` is true (@37852), a second, reverse trace runs: `K2_SphereTraceComponent(Tip → Base+dir·shift, radius 5)` @38320-@38414. It sets `Through`, `Out Location/Norm` and `Depth`, which feed the exit wound and the drive strength, not the keep test.
- When `Hitting Body` is false (@40685):

```
40725: Array_Length([Overlapping Bones])   40754: Greater_IntInt(len, 0)   40778: PopExecutionFlowIfNot
40788: [Hitting Body] = True   40799: [Activate Constraint] = False
40832: Array_Get([Overlapping Bones], 0) → 40865: [Dismember Bone Name]
40892: [Initial Impact Point] = [In Location]
40941: Constraint.SetConstrainedComponents(Component 1, Bone Name 1, Component 2, Dismember Bone Name)
40987: Renew Costrained Bone
```

  So if the blade is still in the body but in a different bone, the joint moves to that bone. If the trace missed completely, nothing happens now and the next tick's keep test releases the joint (Activate is true and Hitting Body is false).

### 1.5 Non-meat rule (@35361-@35456)

```
35379: VSize(OutAngularForce_1)
35408: EqualEqual_DoubleDouble(|ang|, 0)
35436: EX_PopExecutionFlowIfNot (|ang| == 0)
35446: EX_PopExecutionFlowIfNot [NewVar_14]
35456: EX_LocalVirtualFunction Release Constraint
```

`NewVar_14` is set only on the non-meat setup branch (`@1149 JumpIfNot 1470` on Is Meat; @1480 pushes 1641). That branch runs:
1. Angular swing1/swing2/twist → Locked 0 (@1641-@1752).
2. Linear limits (@2021-@2644).
3. `Delay 0.2` (@2716).
4. `SetAngularBreakable(True, T)` @3033 and `SetLinearBreakable(True, T)` @3315, with `T = FClamp(|Start Weapon Impact|·MapRangeClamped(Material Density,1000,1000000,3500,Edge Sharpness), 0, 2500000)` (@2771-@2972).
5. `NewVar_14 = True` @3335.

So for non-meat the joint is released when its angular force reads exactly 0 after 0.2 s, which is what a joint broken by its threshold reads. **Meat joints get no break threshold in this graph.** (Template -2 does carry `LinearPlasticityThreshold 100`, `AngularPlasticityThreshold 1`; see internals-map.)

### 1.6 Other force and overlap uses (they do not decide release)

- `@29842` (meat tick): second `GetConstraintForce` → `[Out Linear Force]`. At @29902-@30120: `!Stuck In Bone && Draw Cut < 0.5 && |OutLinearForce| > 150` → DoOnce → `Stuck In Bone = True` and tighter limits (@30192-@30284). Internals-map also cites the head-hit damage here.
- `@31510`, `@33625`, `@34837`: `Out Linear Force` scales the internal-wound `Get Damage` raw value. Zero force means zero ongoing wound damage.
- `@29750`: `SetLinearPlasticity` from relative velocity at the point (`GetPhysicsLinearVelocityAtPoint`).
- `Box` overlap events (@42773 / @44943) fill `Overlapped Markers` with Dismemberment-marker components for the dismember check. They do **not** set `Hitting Body`.
- Setup trace @5782: `SphereTraceMultiForObjects(Initial Impact Point → +Z 1, radius 10, ObjectTypes [7,9,3,0])`.
  - Assuming the standard ObjectTypeQuery order and the project's DefaultEngine.ini, those are BodyCollision, Guts, PhysicsBody, WorldStatic. This mapping is inferred.
  - It collects hit bones of this body that are `!= Dismember Bone Name` into `Ignore Bone Array` (@6355-@6767).

### 1.7 Every path that ends in release, destroy or cleanup

| Path | Trigger | Offsets |
|---|---|---|
| A. Meat keep test fails | force ≥ limit, or (Activate && !HittingBody && !Dismembering) | @26093 → 35354 → @35356 `Jump 20169` |
| B. `Release Constraint` event (non-meat zero force @35456, or MW `Release All Jammed Bones` @76938) | | @42704 → 35354 → 20169 |
| C. Body component invalid | | @25467 → @42639: `My Weapon.Clear Stuck Bone(Dismember Bone Name)` @42661, `K2_DestroyActor` @42684 |
| D. `Event Destroy Self` | called only at @19043, 0.1 s after dismember, if `Self Destruct Called` | @45068 → 196 DoOnce → `K2_DestroyActor` @346 |
| E. `ReceiveDestroyed` | any destroy (C, D, F) | @45073 → 20145 → DoOnce → 19077 cleanup |
| F. Dismember | `Call Dismember` → … → `Dismember Function Initiate` @24249; `Delay 0.1` @24427 → @18312 | `My Weapon.Release All Jammed Bones` @18334 (which re-enters B) |

**Release body (@20169, a DoOnce):** a Sequence whose pins run in this order:

1. @20271: `Array_RemoveItem(My Weapon.Stuck Constraints Array, self)`; @20345: `My Weapon.Jammed Tip = None`.
2. @21912: exit-point (`Out Scene`/`MidPoint`) wound bookkeeping (not traced in detail).
3. @21256: pull-out sound if `Out Sound`. `Stab_Out_Cue` for meat, `Pulling_Out_Sword_Gravel_Cue` otherwise. Volume `FClamp(|Impulse|·(DrawCut·10+1)·0.0025, Thrust?0.1:DrawCut+0.1, 1)`.
4. @20145: DoOnce, then **cleanup @19077**:
   - @19164-@19568: every `Activated DM Sphere Collisions` → `SetCollisionEnabled(0 NoCollision)` @19482.
   - @19754: `Hit Actor` cast to Willie →
     - `Event Block Bone Dislocation(False)` @19890
     - `Event Check Bone Dislocation Status` @19927
     - `CollisionDisabler.EnableCollision_SkeletalVsSingleBody(Willie.Mesh, Willie.Rigid Bones, Component 1 (Weapon))` @19941
     - `Array_RemoveItem(Willie.Impaled By, My Weapon)` @20054
   - @19717: `My Weapon.GGAGA` @19739.
   - @19573: `Constraint.SetDisableCollision(False)` @19634; `Constraint.BreakConstraint` @19667.
5. @20724: if meat, `GI Settings.Blood Rate > 0.1`, `NewVar_11`, and not `Zombie`: spawn `Blood_BP_P4` with `Blood_Weapon_Trailing` on the weapon (@21021-@21225).
6. @20683: `Component 1 (Weapon).SetCollisionResponseToChannel(18 /*Guts*/, 2 /*Block*/)` @20705.
7. @20552: if `Is Ammo`: `BaseMesh.SetCollisionResponseToAllChannels(2 Block)` @20606, `SetCollisionObjectType(14 /*Weapon*/)` @20666.
8. @20510: `Constraint.SetDisableCollision([Is Ammo])` @20532.
9. @20379: destroy `Meat Sound_0`, then `Delay 0` @20455 → @70:
   - `Constraint.K2_DestroyComponent` @135
   - `Self Destruct Called = True` @146
   - if `!Dismemberment In Progress` @186 → DoOnce → `K2_DestroyActor` @346
   - Otherwise it waits for @19033 → `Event Destroy Self`.

Timers in CWS:
- `Delay 0` (@25305, @1586, @20455)
- `Delay 0.2` (@2716 non-meat break thresholds; @5605 meat setup)
- `Delay 1` (@3347 → `NewVar_12 = True`; also 1 s → sliding limits per internals-map)
- `Delay 0.1` (@18967, @24427, @24482 dismember)
- Others at @12218, @13050, @13105, @13749 (dismember-marker spheres, not traced)

---

## 2. Callers of Release Constraint / Release All Jammed Bones / GGAGA / Clear Stuck Bone

I searched every `functions\*` listing for the calls (`grep -rn "Function (Release Constraint|Release All Jammed Bones|GGAGA|Clear Stuck Bone|Event Destroy Self|Temporary Disable Damage)$"`).

### 2.1 Release Constraint (CWS event)
- CWS @35456: non-meat rule, `|ang| == 0 && NewVar_14` (1.5).
- MW @76938, inside `Release All Jammed Bones` (below).
- No other callers.

### 2.2 Release All Jammed Bones (MW stub → UG 79500 → `Jump 77149`)

```
77149: Temp_int_Loop_Counter_Variable_11 = 0 ; 77172: Jump 76593   (for each in [Stuck Constraints Array] @76665/@76790)
76847: PopExecutionFlowIfNot IsValid(item)
76938: EX_LocalVirtualFunction Release Constraint
77049: Array_Clear [Stuck Constraints Array]
77068: EX_LocalVirtualFunction Temporary Disable Damage
```

Callers:

| Caller | Offset | Condition / meaning |
|---|---|---|
| CWS | @18334 | 0.1 s after `Dismember Function Initiate` (stuck limb cut off) |
| WB `Assign R Weapon Slot` / `Assign L Weapon Slot` | @181 (both) | when `L Sheath Slot Concrete == 11 && R Sheath Slot Concrete == 11` (@5-@105), on `Weapon R` / `Weapon L`. Slot value 11 is not decoded (unsure). |
| WB **Thrust R** | @131812 | See below |
| WB **Thrust L** | @129948 | Same as Thrust R, left side: `Thrust L` stub → @764537 → `L_Thrusting = True` @764521 → `L_Thrusting_Extend = False` @764505 → `RetriggerableDelay 0.1` @764450 (SkipOffset 129688) → same test on `Weapon L` @129688-@129846 → release @129948, `L_Thrusting_End = True` |
| WB reverse grip | @132178 | `R Reverse Grip Vertical = True` @132145, then `Weapon R.Release All Jammed Bones`. Reached by `Delay 0` @134833 (SkipOffset 132145) after the R reverse-grip switch (`PhysicsConstraint R Hand` swing limits 180, `Timeline_14.PlayFromStart`). |
| WB victim `Impaled By` loops | @245866, @259696, @270326, @279537, @280686 | `for each W in self.Impaled By → W.Release All Jammed Bones`. Started from the limb-dismember code (e.g. @698942: `Impaled By` length > 0 → @698952 `Jump 255385` → loop @245623; @702172 → @271470 → loop @270083). Those blocks handle `upperarm_l/clavicle_l` and `calf_l/thigh_l` sockets. So: when the victim loses a limb, every weapon stuck anywhere in the victim is released. The exact event for each of the 5 loops was not traced one by one. |
| WB `AI  Unstuck Jammed Weapons` | @757131 (Weapon R), @757251 (Weapon L) | Stub @757276. **No blueprint caller found** in the decompiled set (probably a behaviour-tree task or native code; unsure). |

The Thrust R path in detail:

```
768308: Jump 767964   ("Thrust R" stub)
767964: [R_Thrusting] = True ; 767975: [R_Thrusting_Extend] = False
767986: RetriggerableDelay 0.1  (SkipOffset 131552)
131562: IsValid([Weapon R]) ; 131635: Array_Length([Weapon R].[Stuck Constraints Array]) ; 131686: == 0
131710: EX_JumpIfNot 131790
   (not stuck) 131724: [R_Thrusting_Extend] = True ; RetriggerableDelay 0.25 → 131530
   (stuck)     131790: [Weapon R].Release All Jammed Bones ; 131826: [R_Thrusting End] = True ; RetriggerableDelay 0.25 → 118841
```

`Thrust R` is called at WB @714704, on an RMB press when `Times Pressed R >= 2` (@714670; `Times Pressed R++` @714572), i.e. the double-press thrust. So in flat, **starting a new thrust while the blade is stuck pulls it out after 0.1 s.**

**Not found:** no call to any release function from `Release Grab L/R` (@759362/@759367), `Pick Up Left/Right Event`, `Event Just Dropped` (MW @77253: only `Just Dropped = True`, 10 s RetriggerableDelay, then `Delay 2`), or death. **A dropped or let-go weapon stays stuck.** It is released only by the joint's own rule (trace/force), dismemberment, or the events above.

### 2.3 GGAGA (MW stub → UG 79495 → `Jump 79479`)
- Only caller: the CWS cleanup @19739 (reached from every release/destroy, path 4 in 1.7).

```
79479: [Stuck In Body] = False ; 79490: Jump 79435
79445: IsValid([Last Parent]) ; 79464: PopExecutionFlowIfNot ; 79474: Jump 2861
2970: AddComponent(NODE_AddPhysicsConstraintComponent-4)   (template export SerialSize 24 = class defaults, no overrides)
3027: SetConstrainedComponents([BaseMesh], None, [Last Parent].[Mesh], None)
3103: Delay 0 (→2558) ; 2558: Delay 0 (→2453)
2514: BreakConstraint ; 2546: K2_DestroyComponent
```

`Stuck In Body` is written only at MW @47534 (True) and @79480 (False). It is **never read** by any blueprint in the set; the VR mod reads it.

### 2.4 Clear Stuck Bone (MW stub → UG 79625)
- Only caller: CWS @42661 (body invalid, path C).

```
79657: Array_RemoveItem([Stuck Bones], Bone) ; 79685: Jump 79517
79557: Array_Length([Stuck Bones]) == 0 → 79620: Jump 79505 → 79506: [Jammed Tip] = None
```

`Stuck Bones` is never added to anywhere in MW (only @79566 and @79666 touch it), so this always clears `Jammed Tip`.

### 2.5 Temporary Disable Damage (MW stub → UG 77083)
- Callers: MW @47985 (right after a stick is created) and MW @77068 (end of `Release All Jammed Bones`). Nothing else.

```
77084: [Temp Disable Damage] = True
77094: RetriggerableDelay 0.2   (SkipOffset 93)
93:    [Temp Disable Damage] = False
```

Effects (MW):
- @62558: `PopExecutionFlowIfNot(!Temp Disable Damage)` gates the whole hit/damage handler (`Collision Hit` custom event).
- @43000: `!Temp Disable Damage` is one of the stick conditions.

So for 0.2 s: no hit damage and no new stick.

---

## 3. Collision with the victim while stuck and after release

There is no `IgnoreComponentWhenMoving` or `IgnoreActorWhenMoving` anywhere in CWS or MW (grep: 0 hits). Channel numbers below are `ECollisionChannel`, named from `extracted-configs\HalfswordUE5\Config\DefaultEngine.ini`:
- 14 = GameTraceChannel1 "Weapon"
- 18 = GameTraceChannel5 "Guts"
- 29 = GameTraceChannel16 "WeaponThreat"

### While stuck (set up by CWS)

- **Constraint pair:** `Constraint.SetDisableCollision(Is Meat OR Is Ammo)` @1108-@1139. This turns off collision between the weapon `Grip` body and the stuck bone, through the constraint.
- **Neighbour bones:** `CollisionDisabler.DisableCollision_SkeletalVsSingleBody(Willie.Mesh, Ignore Bone Array, Component 1 (Weapon), -1)` @6927.
  - `Ignore Bone Array` = bones of this body within a radius-10 sphere at the entry point, other than the stuck bone (@5782-@6767).
  - Runs on the meat setup (@3414 → @4353 → `Delay 0.2` @5605 → @5660) and again on Renew (@44740 → `EnableCollision_SkeletalVsSingleBody(Mesh, Rigid Bones, weapon)` @44820, `Array_Clear(Ignore Bone Array)` @44923, then `Push 5660`).
- **Guts channel:** `Component 1 (Weapon).SetCollisionResponseToChannel(18 Guts, 0 Ignore)` @15601-@15638 (meat setup).
- **Ammo only:** `My Weapon.BaseMesh.SetCollisionResponseToAllChannels(0 Ignore)` @15148, `SetCollisionObjectType(29)` @15208 (gated by `My Weapon.Is Ammo` @15072).
- **Weapon side, after any stick (MW @48954-@49538):** `SetCollisionResponseToChannel(29 WeaponThreat, Ignore)` on every StaticMeshComponent child of `BaseMesh` and on `BaseMesh`. I found nothing that sets channel 29 back to Block in MW. This concerns the threat-detector boxes, not the victim's body.
- **Victim side, MW at stick time:** `Willie.Event Block Bone Dislocation` @44910, `Event Check Bone Dislocation Status` @44947, and `Array_AddUnique(Willie.Impaled By, self)` @45001-@45032.
- No `SetCollisionEnabled` is applied to the weapon or the body. The `SetCollisionEnabled` calls in CWS are on its own `Box` (@11502 QueryOnly) and on dismember-marker spheres (@13658, @16995, @19482).

### On release (all in the same frame, no delay)

All of these are at 1.7 steps 4 and 6-8:
- `EnableCollision_SkeletalVsSingleBody(Willie.Mesh, Willie.Rigid Bones, weapon)` @19941. This re-enables the full `Rigid Bones` list, not just `Ignore Bone Array`.
- `Constraint.SetDisableCollision(False)` @19634, then `BreakConstraint` @19667.
- Guts back to Block @20705.
- For ammo: Block all + ObjectType Weapon (@20606/@20666).
- Dislocation unblocked @19890, and the weapon is removed from `Impaled By` @20054.

The **only grace period** is `Temporary Disable Damage` (0.2 s, damage and re-stick only, no collision change). It applies only on the `Release All Jammed Bones` paths (thrust, reverse grip, dismember, limb loss, AI unstuck, weapon-slot assign). The joint's own release (trace miss or force) has **no** grace period: the next blade-body contact can deal damage and can stick again at once, because `Jammed Tip` was cleared @20345 and the stuck array emptied @20303.

### GGAGA's temporary constraint
- `NODE_AddPhysicsConstraintComponent-4` serializes 24 bytes, i.e. engine defaults.
- I believe the UE defaults are linear X/Y/Z Locked, angular Free, `bDisableCollision = false`. I did not verify this against this engine build.
- If that is right, for about 2 frames after every release the weapon's root body is linearly pinned to the wielder's (`Last Parent`) root body at the current offset. Then it is broken and destroyed (@2453-@2546).
- The purpose is not stated anywhere. A guess: it kills the weapon's relative velocity or wakes the bodies. **Unsure.**

### Rubber band (MW)

`Being Rubber Banded` is set on `Weapon R` by WB @460107 (False) and @460277 (True) in the hand-soft-detach logic (`R/L Hand Soft Not Attached`, @459903-@459979). MW reads it in three places:
- @42321: `!Being Rubber Banded` is a stick condition, so a rubber-banded weapon cannot stick.
- @38582/@40692 and @63158: OR'd with `High Collision Threshold` in the hit-impulse gating.
- `Set Weapon Damping Drop` sets it False (@1115).

No rubber-band path releases an existing stick.

### Jammed tip (MW)
- Set at stick: `Jammed Tip = Closest Tip` (@47515-@47524).
- Stick condition @42525-@42606: if `Jammed Tip` is valid, a new stick is allowed only with the **same** tip (`Closest Tip == Jammed Tip`).
- Cleared at release (CWS @20345) and by `Clear Stuck Bone` (@79506).

---

## 4. How the stuck joint is created (brief)

Conditions are at MW @42283-@44750, ending at `44750: EX_PopExecutionFlowIfNot`. The full formula is in internals-map.md "Weapon stuck / parry". Offsets seen:

- @42292 `!Just Picked Up`, @42321 `!Being Rubber Banded`, @42350 `Current Game Mode Enum != 4`, @42381 `Piercing`.
- @42505 `IsValid(Closest Tip)`; @42544-@42606 Jammed Tip same-tip rule; @42657 `ComponentHasTag(Hit Comp, "Solid")` must be false.
- @42719 `Is Held`, @42761 `Other Actor.GetOwner`, @42837 `!= Last Parent` (not your own body).
- @42790 `Cutting Rate >= 85` (surface 4 case), @43000 `!Temp Disable Damage`, @43051/@43135 no `Trap` tags.
- Hit Surface: @43409 == 4, @43440 == 8, @43509 == 5, @43578 == 1, @43647 == 0 (fired ammo).
- @44134-@44172 `Stuck Constraints Array` length `<= 0` (no existing stick), @44206 `Cutting Rate >= 10`.
- @44243-@44512: `CuttingRate·|Normal Impulse|·(fired ammo ? 10 : 1)·(Sliding 2 ? MRC(CuttingRate·DrawCutRate,0,100,1,10) : 1) >= 10000`.
- @44340: `Hit Comp` tag `Soft` is the alternative to the surface rules.

Spawn:
- `BeginDeferredActorSpawnFromClass(Constraint_Weapon_Stuck_BP_C)` @45466, at the impact point with `Closest Tip` rotation.
- Properties set @45490-@47208:
  - `Component 1 (Weapon) = BaseMesh`, `Bone Name 1 = Grip`
  - `Component 2 (Body) = Hit Comp`, `Dismember Bone Name` = hit bone
  - `Tip = Closest Tip`, `Base = Base`
  - `Thrust? = Stab?`, `My Weapon = self`, `Hit Actor = Other Actor`
  - `Start Weapon Impact`, `Initial Impact Point = Impact Point`
  - Edge Alignment/Direction, `Initiail Norm`, Dismember Cut Level
  - Edge/Tip Sharpness, Material Density
  - Hit Box Collision, BoxCollision, Weapon Hit Module
  - `False Egde`, Box Extent, `Spikes (temp)`, `Draw Cut = Draw Cut Rate`
- `FinishSpawningActor` @47349.

After spawn:
- `Array_AddUnique(Stuck Constraints Array, actor)` @47428.
- `Jammed Tip = Closest Tip` @47515.
- `Stuck In Body = True` @47534.
- `Temporary Disable Damage()` @47985.
- Channel-29 ignore loop @48954-@49538.

Fired ammo only (@49539 `Is Ammo && Being Fired`): the weapon is teleported into the target along its up vector (`K2_SetWorldLocation` @49907), line-traced (@50268), and a second `Constraint_Weapon_Stuck_BP` is spawned at @50733 with the same core properties. It is added to `Stuck Constraints Array` @53186.

CWS setup on BeginPlay (@25305 `Delay 0` → @724):
- Add the constraint component (@838).
- `Is Ammo` / `Thrust?` / `Is Meat` (@897-@1051).
- `SetDisableCollision` (@1130).
- Branch on meat (@1149):
  - **Meat:** dismember/marker setup, Guts ignore, then `Delay 0.2` → Ignore Bone Array + CollisionDisabler.
  - **Non-meat:** locked angular limits, linear limits, `Delay 0.2` → break thresholds + `NewVar_14`.
- Both branches: `SetConstrainedComponents` @1512, `Constraint Strength = Material Density` @1568, `Delay 0` → `Activate Constraint = True`.

---

## Notes on the VR mod's reading (dllmain.cpp ~26727-26789)

- The mod's comment "kept while … force < 100000 × bone mass **and the box still overlaps the body**" is half right.
  - The force half is right, with one caveat: the limit is plain 100000, not 100000 × bone mass, until `Activate Constraint` is true, and again after a Renew sets it false.
  - The "box overlap" half is wrong. The flag is `Hitting Body`, set by the per-tick `K2_SphereTraceComponent` along Base→Tip against the body (1.4). It is also OR'd with `!Activate Constraint` and `Dismemberment In Progress`.
- The mod's re-done trace (start shift `50 − len` for thrusts when `len < 50`, radius 3/15, kept if the first bone equals `Dismember Bone Name`) matches @35667-@36165 and @37462-@37590. It leaves out the `Ignore Bone Array` / `Is Ammo` / `Spikes` alternatives and the move-to-another-bone (Renew) step.
- In the game the keep test reads the **previous** tick's `Hitting Body`, because the trace runs after the test in the same tick.
