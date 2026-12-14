# fyu1tc round 30: is it the breakable call itself? + engine source (no install)

Built commit **f551f6ce**, main.dll SHA1 E549B473A67FBAD00A819F4044617BD02711EDE8 (test only).
- Installed stays 0B4119A8.
- All 4 cases passed at 71.5-71.6 fps. Half Sword was not running.

## Answer: not the call, the threshold

The mod made the hold breakable at t+0.06 (logged t+0.062-0.063; the engine call shows at t+0.068-0.069). The game's own call follows at t+0.221.

- **Huge threshold (10^12) at t+0.06: nothing happens.** The force keeps changing normally:
  - forearm 60-96
  - foot 286-302
- **But in both huge cases the hold still freezes at the game's own call at t+0.221**, with the game's threshold:
  - forearm frozen at 927 from t+0.229
  - foot frozen at 929 from t+0.230
- **The game's threshold (150000) at t+0.06: the forearm hold freezes on the very next tick**, at t+0.077, frozen at 713. That is 0.15 s earlier than usual, exactly following the earlier call.
- **Flat with the huge early call:** never freezes (15-23 all along). The forearm stays 21-23 cm from the stump.

So making the hold breakable does not by itself stop it: with an unreachable threshold nothing happens. What stops it is the VR hold going over the game's threshold as soon as breaking is allowed. From the engine source, the jump-and-freeze is the hold **breaking** in the physics; `broken` reads 0 on the game side for the reason given in (d).

| case | early threshold | force freezes | force just before | frozen at | broken (game side) | copy distance every ~0.5 s (cm) |
|---|---|---|---|---|---|---|
| r30_flat_arm_early_huge | 1000000000000 | never | - | - | 00000 | 21, 23, 23, 23, 23 |
| r30_vr_arm_early_game | 150000 | t+0.077 | lin 62 ang 262 | lin 713 ang 7376 | 00000 | 24, 95, 195, 197, 190 |
| r30_vr_arm_early_huge | 1000000000000 | t+0.229 | lin 96 ang 526 | lin 927 ang 643 | 00000 | 24, 112, 149, 146, 149 |
| r30_vr_foot_early_huge | 1000000000000 | t+0.230 | lin 291 ang 1583 | lin 929 ang 276 | 000000000 | 37, 46, 47, 47, 47, 47, 47, 47, 47 |

The breakable calls in r30_vr_arm_early_huge (verbatim):
```
[   23.899] [t13560] Cut call t+0.068: SetLinearBreakable on NODE_AddPhysicsConstraintComponent-61 from ProcessEvent (C++ or the mod) @-1 bLinearBreakable=1 
[   23.899] [t13560] Cut hold t+0.062: NODE_AddPhysicsConstraintComponent-61 made linear-breakable at 1000000000000 by the mod (test)
[   24.052] [t13560] Cut call t+0.221: SetLinearBreakable on NODE_AddPhysicsConstraintComponent-61 from ProcessEvent (C++ or the mod) @-1 bLinearBreakable=1 
```

## Engine source answers (Unreal Engine 5.4.4 physics source on this PC; plain words, file and function names only)

Paths are under Engine\Source. Some files are missing from the partial copy on this PC: the kinematic target header, the particle handle header, the single-particle proxy source and the skeletal mesh component header. Points that depend on them are marked as inferred.

**(a) How Chaos moves a kinematic body**
- In Runtime\Experimental\Chaos\Private\Chaos\PBDRigidsEvolutionGBF.cpp, `AdvanceOneTimeStepImpl` runs `Integrate` and then `ApplyKinematicTargets`.
- `Integrate` (gravity and moving by velocity) only touches **dynamic** bodies. A kinematic body never falls, never moves by its own stored speed, and counts as infinitely heavy in joints, so a joint cannot move it.
- `ApplyKinematicTargets` handles the target modes:
  - **None:** nothing happens. The stored speed is kept but unused.
  - **Reset:** speed is set to 0, then the mode becomes None.
  - **Position:** the body is moved to the target, and its speed is set to (target - where it was) / step time. After the last substep the mode becomes Reset, so the next step zeroes the speed unless a new target comes.
  - **Velocity:** the body moves by its speed. Nothing in the engine code on this PC creates this mode.
- `SetParticleTransform` and `OnParticleMoved` (a teleport inside Chaos) clear neither the speed nor the target.
- On the engine side (Runtime\PhysicsCore\Private\ChaosEngineInterface.cpp):
  - `SetGlobalPose_AssumesLocked` on a kinematic body sets the place, zeroes the speed, and sets a target.
  - `SetKinematicTarget_AssumesLocked` makes a Position target and never sets a speed.
  - `SetIsKinematic_AssumesLocked` zeroes the speed when a body becomes kinematic.

**(b) When a skeletal mesh's kinematic bodies get the anim pose**
- The function is `USkeletalMeshComponent::UpdateKinematicBonesToAnim` (Runtime\Engine\Private\PhysicsEngine\PhysAnim.cpp).
- It is called from three places:
  - `PostAnimEvaluation` (Private\Components\SkeletalMeshComponent.cpp), without teleport.
  - `OnUpdateTransform` (Private\SkeletalMeshComponentPhysics.cpp), with the move's teleport flag.
  - The deferred path `FPhysScene_Chaos::UpdateKinematicsOnDeferredSkelMeshes`, called from `OnStartFrame`.
- **A move of the mesh to the place it already is does nothing:** `UPrimitiveComponent::MoveComponentImpl` returns early when nothing changes, so it never reaches `OnUpdateTransform`.
- It only updates bodies that are not simulating, and does not skip bodies whose pose is unchanged.
  - Without teleport it gives each body a Position target, through `FPhysScene_Chaos::SetKinematicTarget_AssumesLocked`.
  - With teleport it uses `SetGlobalPose_AssumesLocked`.
- The deferred path is used when the mesh has deferred kinematic update or physics-only collision, and the console setting for deferred updates is 1 (its default). That path always places the bodies directly and sets no target and no speed.
- `KinematicBonesUpdateType` = skip-all-bones stops it except for teleports. The default only skips simulating bones. `PhysicsTransformUpdateMode` does not affect the bone push.

**(c) What GetPhysicsLinearVelocity returns for a kinematic body**
- It goes `UPrimitiveComponent::GetPhysicsLinearVelocity` to `FBodyInstance::GetUnrealWorldVelocity_AssumesLocked` to `FChaosEngineInterface::GetLinearVelocity_AssumesLocked`, and returns the game-side copy of the speed.
- Physics results are copied back to the game side for kinematic bodies only if "update kinematic from simulation" is on (default off; Runtime\Experimental\Chaos\Private\PBDRigidsSolver.cpp `BufferPhysicsResults`). `FPhysScene_Chaos::OnSyncBodies` also skips kinematic bodies.
- Inferred: for a truly kinematic body it should read the last speed set on the game side, normally 0.

**(d) SetLinearBreakable down to the Chaos joint, the break test, and IsBroken**
- The chain is `UPhysicsConstraintComponent::SetLinearBreakable`, `FConstraintInstance::SetLinearBreakable`, `UpdateBreakable_AssumesLocked`, `FChaosEngineInterface::SetBreakForces_AssumesLocked`, `FJointConstraint::SetLinearBreakForce`. That marks the joint's settings changed, and the physics side copies them in (`FJointConstraintPhysicsProxy::PushStateOnPhysicsThread`, `FPBDJointConstraints::SetConstraintSettings`).
- It does **not** re-create, re-enable, wake or reset the joint. It only gives it a break threshold.
- The break test is `GetJointShouldBreak` (Runtime\Experimental\Chaos\Private\Chaos\Joint\PBDJointContainerSolver.cpp). It runs after each position iteration, and only while the joint is unbroken and at least one body is dynamic. It compares the joint's accumulated position correction, as a force (divided by step time squared, substep time), with the threshold.
  - With one body kinematic (infinitely heavy), all of the correction goes to the cut-off part. So the force is set by how far the kinematic end gets from the part in a step.
- The value `GetConstraintForce` reports is that correction divided by step time once (`ScatterOutputImpl`, `BufferPhysicsResults`). That is an impulse, not a force, so it is not in the same units as the threshold: it is smaller by one step time.
- When the joint breaks, `BreakConstraint` disables it and marks it broken and "breaking". It leaves the solver and its impulse is never written again. The physics side keeps sending that last value every frame, **which is the freeze we see**.
- `FChaosEngineInterface::IsBroken` reads the broken flag on the game side. That flag is only copied over when "breaking" is set in the result the game reads, and "breaking" is cleared on the physics side as soon as it is sent. The game side only reads the latest result (`PullPhysicsStateForEachDirtyProxy_External`, Public\Chaos\PhysicsSolverBaseImpl.h). Inferred: if more than one physics step runs per game frame, the game side can miss it, and IsBroken stays false while the joint is broken.

**What this says about the fake speed (inferred):** a truly kinematic body cannot drift from its target in a step, and cannot pick up a downward speed. What rounds 23-29 measured (drift 2-15 cm per step, mostly down, put back by the pose, speed coming back every step) is what a body does when it is **dynamic on the physics side**: gravity plus pulls from joints such as the cut hold, then placed back without its speed being cleared. The game-side flag reads "sim 0", but the physics side may disagree. Next check: whether his bodies' physics-side state is really kinematic, and whether something turns them back to simulating (physical animation, blend weight, or the game's own calls).

## results
```
r30_vr_arm_early_huge                    shared  pass      pass 2 fail 0   10 s spawn 923 927 fps 71.5
r30_vr_arm_early_game                    shared  pass      pass 2 fail 0   10 s spawn 722 442 fps 71.5
r30_flat_arm_early_huge                  shared  pass      pass 1 fail 0   10 s spawn 1010 708 fps 71.6
r30_vr_foot_early_huge                   shared  pass      pass 1 fail 0   12 s spawn 722 442 fps 71.5
```
