# fyu1tc round 33: what switches his posed bodies back to simulating every frame? (research only)

No build, no test run and no install this round. Installed stays 0B4119A8. Sources read:
- the Unreal Engine 5.4.4 source copy on this PC (partial; the missing files are listed at the end);
- the private notes on the game's own C++ module, which already exist on this PC.

Nothing from the game's code is copied here.

## Short answer

None of the engine's per-frame character systems switches a posed body to simulating. What does fit every observation is this:
- Once a body's physics-side copy is simulating ("dynamic"), the engine copies that state back to the game side every frame.
- Any later write to the same group of body settings sends the game side's (now "dynamic") state back to the physics side again.

So the state keeps itself alive. Round 31's every-frame re-mark breaks the loop each frame; round 32's one-time re-mark only breaks it for one frame. **This is a suspect from reading, not proven.** The test below would settle it.

## 1. Every place that makes a body dynamic (engine source; file and function names only, paths under Engine\Source)

| Where | What it does | Per frame for him? | Why / gate |
|---|---|---|---|
| `FChaosEngineInterface::SetIsKinematic_AssumesLocked` (Runtime\PhysicsCore\Private\ChaosEngineInterface.cpp), called from `FBodyInstance::SetInstanceSimulatePhysics` / `UpdateInstanceSimulatePhysics` and body creation (Runtime\Engine\Private\PhysicsEngine\BodyInstance.cpp) | kinematic to dynamic when asked to simulate | **No** | Only on a simulate-on request or body creation, and both read the body's simulate flag, which reads "no" for him. The force watch saw no simulate call on his mesh per frame. |
| Low-level add-force helpers (`AddForce`, `AddForceAtPosition` in the Chaos state helpers in ChaosEngineInterface.cpp) | set the body dynamic **with no check** | **Maybe** | The usual `FBodyInstance::AddForce` / `AddForceAtPosition` / `AddTorque` check first and skip posed bodies. Only engine or native code calling the low-level helper directly would bypass that. None was found in the engine. |
| `AddRadialForce`, `AddTorque` helpers, impulse and velocity helpers | add force or set speed | No | Radial force and torque skip posed bodies; impulse and velocity do not change the state. |
| `WakeUp_AssumesLocked` (ChaosEngineInterface.cpp) | writes "dynamic" | **Maybe (as a re-push)** | Only acts if the game side already says dynamic or asleep. It cannot wake a posed body. But it re-sends "dynamic" if the game side's copy has gone stale-dynamic. |
| `FBodyInstance::UpdatePhysicsFilterData` (collision settings change) | wakes every body | Maybe | Same gate as WakeUp. Runs whenever collision settings change on the mesh. |
| CharacterMovement push, impact, downward and repulsion forces (Runtime\Engine\Private\Components\CharacterMovementComponent.cpp) | push other bodies | No | Only touch *other* components that already simulate. They never change state. |
| Physical animation component (Runtime\Engine\Private\PhysicsEngine\PhysicalAnimationComponent.cpp) | the game's muscles | No | Its target bodies are made kinematic, and its tick only moves those targets. Its wake-all call has the same gate as WakeUp. |
| Physics handle component | grab handle | No | Sets its own helper body kinematic and only wakes the grabbed body (gated). |
| Physics constraint components and joint solvers | joints | No | Read whether a body is dynamic; never set it. |
| Skeletal mesh pose update (`UpdateKinematicBonesToAnim`, the deferred kinematic path in `FPhysScene_Chaos`) | puts bodies on the pose | No | Sets targets or places bodies only. But on a body that is already dynamic, a kinematic target just places it (`SetParticleKinematicTarget` to `SetParticleTransform` in PBDRigidsEvolutionGBF.cpp) and keeps its speed. That is exactly round 27's "sinks, then is put back". |
| Skeletal mesh body re-creation (`InitArticulated`, `SetPhysicsAsset`, `RecreatePhysicsState`, `ResetAllBodiesSimulatePhysics`) | rebuilds bodies | No | Nothing per frame. A rebuild uses the simulate flag or the physics asset's type, and a "Simulated" asset body would show its flag as on. |
| Physics side: `FPBDRigidsSolver::SetParticleDynamicMisc` (Runtime\Experimental\Chaos\Private\PBDRigidsSolver.cpp) | applies the game side's whole "misc" block, **including the state** | **Maybe (suspect 1)** | Runs whenever any field of that block is changed on the game side: damping, max speeds, depenetration, sleep threshold or type, collision group, disabled, gravity, CCD flags, or the state itself. It always sends whatever state the game side holds at that moment. I read this line myself. |
| Physics side: `FPBDRigidsEvolutionGBF::OnParticleMoved` | asleep to dynamic on a move | No | Only from asleep. |
| Physics side: replication, island wake, rewind/resim | asleep to dynamic, or restore an older state | Unlikely | Asleep only; rewind needs physics prediction or rewind capture on. |
| Animation rigid-body node (Runtime\AnimGraphRuntime) | its own simulation | No | Separate particles, not the scene's. |
| Results pulled back to the game side (`PullFromPhysicsState`, `BufferPhysicsResults`) | copies the physics state back | **Yes, every frame (inferred)** | Every changed body is pulled after each physics step. The function body is not on this PC, but from its callers it copies the physics-side state into the game-side copy. Round 31 showed that the game side's copy was dynamic or asleep every frame (the re-mark had an effect). |

## 2. The game's own C++ module (private notes; plain words)

The game's own C++ code is small. It covers:
- a fire effect component and actor,
- a lighting-quality helper,
- a procedural terrain generator,
- a Steam Workshop helper,
- blood and wound compute shaders,
- **one** physics-facing script function: it sets a mesh's "async physics step" value on the mesh's root body only, then refreshes that body's collision filtering (which also wakes it).

According to those notes:
- That function has no script caller in the game.
- Async physics is off in the game's settings, so it does nothing in practice.
- None of these classes touches weapons, damage, the player's body, constraints or physics handles.
- The engine's physics code and settings match stock 5.4.4 (every physics console setting and default checked; the joint-drive path compared).

So the game's own C++ is **not** the source, and its exposed functions do not include anything Willie calls each frame.

The mod also goes through the engine's script calls (the force watch sees those). Its only direct per-frame physics call is a wake on held items and scabbards. That is gated and does not target his mesh.

## 3. Best suspects and a test to tell them apart

1. **A self-sustaining state echo (most likely).**
   - Once the physics side has his bodies dynamic, the pull writes "dynamic" into the game-side copy every frame.
   - Any later write to the same settings block re-sends "dynamic" to the physics side: a wake, a collision-settings change, damping, gravity, and so on, including from engine code the script watch cannot see.
   - It fits round 32: re-marked once, the physics side is "kinematic" for one step, then a write that was already pending sends "dynamic" back.
   - How it started in the first place would still need finding. Candidates: the time the mod first turned his physics off, a ragdoll, or a get-up.
2. **A native simulate-on or unchecked add-force call**, possibly switched back before the flag is read. Nothing in the engine was found doing this per frame.
3. **Rewind/resim restoring an older dynamic state.** This would need physics prediction or rewind capture switched on.

**Test** (C++ in the mod, test only). For one body, for example his pelvis, log three things each frame:
- (a) the game-side state right after a one-time re-mark;
- (b) the game-side state at the start of the next frame, before animation;
- (c) the physics-side state, read from a physics-step callback before the step.

Optionally also log, filtered to his bodies, who calls the kinematic switch, the low-level add-force, the wake, and the physics side's misc-block apply.

How to read it:
- If (b) is dynamic with no game-side setter firing, the pull did it: suspect 1. Then look for the next misc-block write.
- If a setter fired, its caller is the answer: suspect 2.
- If (a) and (b) stay kinematic but (c) is dynamic, it happens on the physics side: suspect 3.

A cheaper split without new C++: put his bodies to sleep instead of re-marking them. A gated wake cannot revive a sleeping-then-kinematic body the same way, so the result separates a per-frame wake from a real simulate-on.

The practical fix does not need the cause. Round 31 showed that re-marking his bodies kinematic every frame (`SetAllBodiesSimulatePhysics` off) keeps them truly posed. With it, the cut-off foot hangs like flat.

Files missing from the source copy on this PC, so not read:
- the particle handle header;
- the rigid particle headers;
- the evolution source and header (the body of the state setter);
- the island manager;
- the single-particle proxy (the push and pull themselves);
- the dirty-flags header (the misc block);
- rewind data;
- the kinematic target header;
- the solver base source.
