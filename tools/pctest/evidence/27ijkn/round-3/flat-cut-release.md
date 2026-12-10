# 27ijkn round 3 A: what frees a blade stuck by a plain flat cut

The run: `flat_stuck` (tools/pctest/cases/stuck-flat/steps-flat_stuck.txt). Settings:
- foe tier 0, not woken; Knight sword; stab_log=1;
- copy E, 3 launches;
- test dll r3c (sha1 7f07c2e0). This is the branch tip, the installed l2n5iz 92c192b, plus test-only logging.
Logs: `flat-r3c/flat_stuck_t0_{1,2,3}.log.gz`. The decompile is in `flat-cut-release-decompile.md`.

## Answer

**The harness's own held mouse button is what calls Release All Jammed Bones (RAJB).** No side cut does it, and neither does the game's physics.

1. `hsvr.input Right_Guard_Axis 1 <s>` holds LMB by calling `InpAxisEvt_Right Guard Axis` every tick. The engine also calls the same event every tick, with 0, because the real LMB is up.
2. The game's double-tap counter therefore sees a fresh press **every second frame**.
   - Logged: `Times Pressed R` goes 0 → 1 → 2 every ~28 ms.
   - **`Thrust R` is called every ~28 ms for as long as the harness "holds" LMB.** That is about 20 calls in each 0.6 s window before a release.
3. `Thrust R` restarts a 0.1 s RetriggerableDelay. When the delay runs out, the game runs `RAJB` on Weapon R if it is stuck (UG @131552 → @131812).
4. So the harness "cut" is really a thrust-key spam. Each time the injected presses stop or skip a beat, RAJB fires 0.1 s after the last `Thrust R`.
5. Measured gap from the last `Thrust R` to RAJB: 0.099, 0.100, 0.088 s. One RAJB came 0.18 s after the last one; that delay is not explained.

A real player holding LMB gives one rising edge, so `Thrust R` is never called. **On a real flat cut this RAJB chain does not happen.** The round-2 flat numbers (cuts freed in 0.05-0.25 s) are partly this artefact.

## Every flat stick in the 3 launches (16 logged, plus 1 made and freed within one tick)

| launch | bone | lasted s | freed by |
|---|---|---|---|
| 1 | hand_r | 0.06 | joint's own keep test (GGAGA, no RAJB) |
| 1 | lowerarm_r | 0.28 | joint keep test |
| 1 | upperarm_r | 0.01 | joint keep test |
| 1 | upperarm_r | 0.03 | joint keep test |
| 1 | upperarm_r | 0.23 | **RAJB, from the stuck joint's dismember chain**: `Call Dismember` at -0.097 s, then Delay 0.1, then RAJB (CWS @18334) |
| 2 | pelvis | 0.42 | joint keep test |
| 2 | pelvis | 0.03 | joint keep test |
| 2 | lowerarm_r | 0.08 | joint keep test |
| 2 | (one-tick stick) | <0.02 | **RAJB 0.100 s after the last harness `Thrust R`** |
| 2 | lowerarm_r | 0.15 | joint keep test |
| 2 | None | 0.35 | joint keep test (the case's Thrust key release was 0.45 s earlier; no RAJB) |
| 2 | None | 0.01 | joint keep test |
| 2 | lowerarm_r | 0.57 | **RAJB 0.18 s after the last harness `Thrust R`** |
| 3 | clavicle_l | 0.01 | joint keep test |
| 3 | pelvis | 0.03 | joint keep test |
| 3 | pelvis | 0.03 | joint keep test |
| 3 | spine_02 | 0.75 | **RAJB 0.088 s after the last harness `Thrust R`** |

How the sticks ended:
- **13 of 17 ended through the stuck joint's own keep test**, with no RAJB. The joint drops when the Base→Tip trace stops hitting the body, which is the round-2 rule.
- **3 ended through the harness thrust-spam RAJB.**
- **1 ended through the dismember chain.**
- The joint force was 0 on every tick, as in round 2.

The caller hooks saw nothing else:
- no `Event Reverse Grip`, `AI  Unstuck Jammed Weapons`, Sheath Start or Assign Weapon Slot;
- no `Thrust L`.

## What this means for VR

- A real flat side cut keeps its blade until the joint's own trace loses the body: 0.01-0.42 s here. The cut moves on and the Base→Tip line leaves the wound.
- A real flat player who wants it out sooner presses the thrust button twice, or swings again. That double-tap runs RAJB 0.1 s later.
- So flat has no "drag the body" case on cuts. The blade either slides out within a few frames or, on a severed limb, is released 0.1 s after the dismember.

## Method notes

- **First try (dll r3b): failed.** It logged `ExecuteUbergraph_Willie_BP`'s EntryPoint from the hook's frame, and the values matched none of the 374 event entries. The UE4SS hook sees the frame before the parameters are filled. The values are kept in round-3/flat-r3b/ only as a record.
- **r3c:** hooks every RAJB caller from the decompile by name and records them in a ring:
  - Willie_BP: Thrust R/L, Event Reverse Grip, AI Unstuck, R/L Hand Sheath Start, Assign R/L Weapon Slot, and both Thrust key events;
  - Constraint_Weapon_Stuck_BP: Call Dismember, Dismemberment Check, Event Destroy Self. `Dismember Function Initiate` was not found as a UFunction.
  - The ring also records each change of `Times Pressed R/L`, and is dumped at each RAJB / GGAGA / Release Constraint.
- Code: `ug_named_hook` / `ug_sample` / `ug_dump` in dllmain.cpp. They are test-only and run only with stab_log=1 on the flat game.
- **Test harness fix to consider:** `hsvr.input` for axis events should replace the engine's own value, not take turns with it, or `Right_Guard_Axis` should be driven by a real key press. Until then, flat "cuts" in the harness are thrust spam.
