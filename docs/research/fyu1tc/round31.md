# fyu1tc round 31: are his posed bodies simulating on the physics side? (no install)

Built commit **b8fb0ef1**, main.dll SHA1 314E0CB6D8381ADD40E26347B17F94B959527C3D (test only).
- Installed stays 0B4119A8.
- All 5 cases passed at 71.5-71.8 fps. Half Sword was not running.

## Answer: yes, they were acting as simulating bodies

**Telling every body each frame that it does not simulate (`hsvr.posed_reassert 1`) removes the drift and the fake speed completely.**
- The "kinematic again" probe fires every frame (109 of 109).
- The pelvis and forearm no longer move at all between "after his tick" and "pose start": 0.00 cm in every frame, against 2.4 cm and 12 cm in the control (rounds 26-29).
- The reported speed reads 0 even at "pose start", that is after the physics step and before anything else touches it. In round 28, zeroing the speed brought back about +100 cm/s by that point.
- In the engine source, a call that switches a body to kinematic only has an effect if the body was dynamic or asleep on the game side's own copy of the physics state. Going kinematic also zeroes its speed. So his bodies were in a simulating state there, even though the simulate flag the game reads said "no".

**Gravity off (`hsvr.posed_no_gravity`) roughly halves the pelvis sink, and the pelvis speed nearly vanishes:**
- Pelvis sink 0.9-1.0 cm per frame instead of 2.4.
- Pelvis speed at pose start about -3 to -11 cm/s instead of -96. Reported 26-29 instead of 96-99.
- Gravity has no effect on a truly kinematic body, so this also shows they were being simulated.
- The forearm still drifts 7-10.5 cm and reports 346-528. Something other than gravity, likely joint or drive pulls, moves it.

**Cut-off parts with reassert:**
- **Foot: fixed.** The copy stays 37-39 cm from the stump for the whole 4 s (flat 32-35, round 24's gate 45).
  - The hold force settles at lin 10 and stays there. It never jumps, `broken` stays 0, and the copy reads velocity 0, so it hangs still.
  - The game makes it breakable at t+0.22 and nothing happens.
- **Forearm: holds for about a second, then still breaks.**
  - 24 cm at the cut, 28 at 0.5 s, 26 at 1.0 s. The force is 9-14 through the game's breakable call at t+0.22 (no jump).
  - Then, between 1.0 and 1.5 s, the force jumps to lin 817 ang 9773 and freezes. The copy falls to 45 cm and then 125 cm at 2 s.
  - So the early break is gone, but something about a second in still overloads it. A swing of the arm, or one frame where his forearm body is not kinematic, are both possible; this round cannot tell.

**Cut-off forearm with gravity off:** the same as the control: 24, 108, then 140-146 cm, freezing at t+0.231 (757).

## Per case

| case | switch | pelvis drift after his tick to pose start, dz cm (range) | forearm drift cm (range) | speed at pose start | reported / moved: pelvis, forearm, hand, foot | copy distance every ~0.5 s (cm) | hold force before breakable | freezes |
|---|---|---|---|---|---|---|---|---|
| r31_vr_arm_nograv | hsvr.posed_no_gravity | -1 (-1.6..-0.8) | 7 (4.2..10.4) | pelvis vz -11.1 (-109..5), arm |v| 346.6 | 29/0 | 346/49 | 521/52 | 56/3 | 24,108,146,140,143 | lin 46 ang 222 | yes t+0.231, lin 757 ang 2292 |
| r31_vr_arm_reassert | hsvr.posed_reassert 1 | 0 (0..0) | 0 (0..0) | pelvis vz 0 (0..0), arm |v| 0 | 0/0 | 0/42 | 0/43 | 0/1 | 24,28,26,45,125 | lin 13 ang 100 | not at t+0.22; jumps to lin 817 ang 9773 between 1.0 and 1.5 s, then frozen |
| r31_vr_foot_reassert | hsvr.posed_reassert 1 | 0 (0..0) | 0 (0..0) | pelvis vz 0 (0..0), arm |v| 0 | 0/0 | 0/35 | 0/36 | 0/2 | 37,39,39,39,39,39,39,39,39 | lin 10 ang 29 | no (settles at lin 10 from t+0.065, never jumps) |
| r31_vr_trace_nograv | hsvr.posed_no_gravity | -0.9 (-1.9..-0.8) | 10.5 (7.9..15.2) | pelvis vz -2.5 (-135..7), arm |v| 527.5 | 26/1 | 528/57 | 534/84 | 60/7 |  |  | - |
| r31_vr_trace_reassert | hsvr.posed_reassert 1 | 0 (0..0) | 0 (0..0) | pelvis vz 0 (0..0), arm |v| 0 | 0/1 | 0/57 | 0/86 | 0/7 |  |  | - |

The hold watch lines for the forearm with reassert, around the late break (verbatim):
```
[   23.886] [t08068] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 960 483 140; his lowerarm_l at 968 474 119 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 968 474 119 (24 cm from the stump)
[   23.887] [t08068] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0, force lin 0 ang 0
[   24.394] [t08068] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 957 484 131; his lowerarm_l at 956 480 107 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 958 481 103 (28 cm from the stump)
[   24.395] [t08068] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0, force lin 12 ang 29
[   24.909] [t08068] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 957 482 129; his lowerarm_l at 958 485 105 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 956 482 103 (26 cm from the stump)
[   24.909] [t08068] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0, force lin 12 ang 75
[   25.422] [t08068] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 960 489 129; his lowerarm_l at 962 482 105 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 962 493 84 (45 cm from the stump)
[   25.422] [t08068] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0, force lin 817 ang 9773
[   25.922] [t08068] Cut watch: Spawn Bone lowerarm_l, stump joint upperarm_l at 954 502 128; his lowerarm_l at 951 498 105 (24 cm from the stump); cut-off copy NODE_AddSkeletalMeshComponent-39, its lowerarm_l at 944 513 4 (125 cm from the stump)
[   25.922] [t08068] Cut watch: hold constraint NODE_AddPhysicsConstraintComponent-61 broken 0, links NODE_AddSkeletalMeshComponent-39 and CharacterMesh0, force lin 817 ang 9773
```

## Engine source answers (same Unreal Engine 5.4.4 copy; file and function names only, paths under Engine\Source)

**Which paths can leave a body simulating in the physics scene while the game-side simulate flag reads false?**
- Only one engine function switches a skeletal mesh body between kinematic and dynamic: `FChaosEngineInterface::SetIsKinematic_AssumesLocked` (Runtime\PhysicsCore\Private\ChaosEngineInterface.cpp).
  - It is called when the body is created (`FInitBodiesHelperBase::CreateActor_AssumesLocked`) and from `FBodyInstance::UpdateInstanceSimulatePhysics` (Runtime\Engine\Private\PhysicsEngine\BodyInstance.cpp).
  - It looks at the game side's own copy of the physics state first. It allows only kinematic to dynamic, dynamic to kinematic, or asleep to kinematic; any other request does nothing. Going kinematic zeroes the speed.
- The setters do not skip when the flag already matches. `SetAllBodiesSimulatePhysics`, `SetAllBodiesBelowSimulatePhysics`, `SetBodySimulatePhysics` and `ResetAllBodiesSimulatePhysics` (Runtime\Engine\Private\SkeletalMeshComponentPhysics.cpp) go through `FBodyInstance::SetInstanceSimulatePhysics`, then `UpdateInstanceSimulatePhysics`, then `SetIsKinematic`, every time.
  - **Exception:** `USkeletalMeshComponent::SetSimulatePhysics` only touches bodies whose physics asset type is Default.
  - **Exception:** `SetPhysicsBlendWeight` only calls it when "weight above 0" differs from the current flag.
- At creation the two sides agree. The physics asset type (Default / Kinematic / Simulated) and the component's simulate flag decide both the flag and the physics state (`InstantiatePhysicsAssetBodies_Internal`, `GetSimulatingAndBlendWeight`).
- **Ways they can come apart:**
  - Writing the body's simulate flag directly. It is a reflected property, so a script or mod can write it, but that changes nothing in the physics.
  - The update skipping when the body has no physics handle yet.
  - **The low-level add-force calls** (`AddForce` and `AddForceAtPosition` in the Chaos state helpers in ChaosEngineInterface.cpp). They set the body to dynamic unconditionally. I checked this one myself.
    - The usual `FBodyInstance::AddForce` / `AddImpulse` check first and skip non-dynamic bodies (`IsBodyDynamic`).
    - Anything calling the physics interface's add-force directly, including the scene's add-force and the physics-thread version used by physics callbacks, can turn a posed body dynamic with no game-side trace. This is the strongest engine-level suspect; it is not proven to be what happens here.
- **Ruled out by reading:** these do not change the physics state.
  - The physical animation component. It makes its own kinematic target bodies plus drive joints, and wakes the bodies.
  - Constraint profiles.
  - Physics blend weight and blend-physics.
  - "Update kinematic from simulation".
- A posed body that is secretly dynamic still gets the anim pose: `UpdateKinematicBonesToAnim` sends every body whose flag reads "not simulating" to `SetKinematicTarget_AssumesLocked`. For a non-kinematic body that places it directly without clearing its speed (inferred from reading). Gravity and joints then act on it for one step. That matches "sinks, snaps back, speed re-made".

**Is there a game-side way to read one body's physics-side state?**
- `IsSimulatingPhysics(BoneName)` / `FBodyInstance::IsInstanceSimulatingPhysics` read only the game-side flag. So does `FBodyInstance::IsNonKinematic`.
- `RigidBodyIsAwake` / `IsAnyRigidBodyAwake` (reachable from scripts) report "not static and not asleep". A kinematic body also reads awake, so they cannot tell kinematic from dynamic.
- The real state is readable only from C++: `FChaosEngineInterface::IsKinematic` / `IsSleeping`, or the body's physics handle (game-side and physics-side views of its object state). No script-callable or reflected field reports it.
  - The mod could read it through the body's physics handle, or simply re-assert kinematic as the reassert switch does.

**Gravity:** `FBodyInstance::SetEnableGravity` skips when unchanged; otherwise it passes the setting to the physics side. Chaos applies gravity only to dynamic bodies in its integrate step, so turning it off matters only for a body that is secretly dynamic. That is what this round's no-gravity result shows.

Not on this PC (partial copy): the single-particle proxy header, the particle handle header, the per-particle gravity header and the solver's push/pull of the object state. So exactly how the game-side and physics-side copies of the state reconcile is not confirmed.

## results
```
r31_vr_trace_nograv                      shared  pass      pass 1 fail 0   11 s spawn 433 708 fps 71.5
r31_vr_trace_reassert                    shared  pass      pass 1 fail 0   11 s spawn 1010 708 fps 71.7
r31_vr_foot_reassert                     shared  pass      pass 1 fail 0   12 s spawn 1010 708 fps 71.7
r31_vr_arm_reassert                      shared  pass      pass 2 fail 0   10 s spawn 945 490 fps 71.8
r31_vr_arm_nograv                        shared  pass      pass 2 fail 0   10 s spawn 722 1001 fps 71.7
```
