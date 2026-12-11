# 27ijkn round 2: what FLAT does with a stuck blade

Files in this folder:
- decompile.md (A): the keep/release rule with offsets.
- force-count.txt (B): the Dec 10 VR log.
- flat-stuck.txt (C): every Stab / Player hit / step line of the flat runs, plus `Stab: flat foe` lines, which give the foe's pelvis and its distance every 0.1 s.
- run*.log: the whole mod log of each run.

## Headline
1. **GetConstraintForce reads 0 in FLAT too, not only in VR.**
   - The Dec 10 VR log has 574 stuck ticks, all `force lin 0 + ang 0` (B).
   - The flat runs have 327 stuck ticks (29 + 26 + 272), also all 0. That includes the meat sticks in his body (keep limits 101631-607416) and a 1.75 s stick while walking back.
   - So the "never feels the pull" premise is **wrong as stated**. The game's own pull-out rule (|lin| + |ang| < 100000 x bone mass) never fires in flat either, at least as the mod reads it: `GetComponentByClass(PhysicsConstraintComponent)` on the stuck actor, then `GetConstraintForce`. decompile.md says the game reads the same thing, the CWS `Constraint` component.
   - Either the engine never reports force for this joint (projection / soft limits), or both read the wrong component. I did not prove which.
2. **In flat, a body stick ends in one of four ways** (decompile.md has the code paths):
   - **Release All Jammed Bones about 0.16 s after the Thrust key comes up.** Run 3 shows this twice: key up at 55.594, release at 55.757; key up at 57.496, release at 57.663. Each stick lasted about 0.5 s.
     - decompile.md says the release comes on the next Thrust *press* (`Thrust R/L` then a 0.1 s delay). What I saw follows the key *release*. Possibly the Thrust R event also fires at the end of the Alt thrust. Not traced.
   - **Release All Jammed Bones during plain mouse cuts** (no Thrust key): run 3 at 43.298 (Head, 0.09 s) and 45.006 (clavicle_r, 0.25 s).
   - **The joint's own sphere trace misses.** Run 4: Thrust held, stick in spine_02 at 33.206, walk back from 33.444. The joint's `Distance` grew 7 -> 28 -> 49 -> 82 cm and `hitting body` went 1 -> 0 at age 1.74 s. It was gone at 34.960 (1.75 s), with no Release All Jammed Bones.
   - **Very short sticks (0.01-0.07 s)**, by the same trace or Renew, on pelvis, thigh, spine_03/05 and hand_l.
3. **Drag test: the foe was NOT pulled toward the player.** Run 4, the 1.75 s stick in spine_02, with the player walking back (-x):
   - The foe's pelvis went (796,457,72) -> (803,452,56) -> (819,454,33) -> (838,470,16). He fell and slid about 40 cm **away**, while the distance grew 79 -> 126 -> 208 cm.
   - The player's pelvis dipped to z 46 at 34.22, a stumble, then he walked off.
   - The second held stick (hand_l, 43.64-44.66) came at the very end of the walk, so there was no drag window.
   - In the third walk there was no stick. The (respawned) foe then moved on his own about 170 cm while the player backed away. That is AI walking, not drag.
4. **Non-meat sticks (his pavise, tier 3) let go in 0.03-0.22 s**, all 3 of them, with `bone None, bone mass 0` and keep limit 0. This matches decompile.md's non-meat rule (`|ang| == 0` and NewVar_14 at 0.2 s).
5. **Every flat stick logged `thrust 0`** (the joint's `Thrust?`). Even the Thrust-key sticks were counted as cuts by the game. My scripted Thrust press may not make the game's real thrust motion, so this is not a full test of flat thrusting.

## Runs (test copy E, -Window offscreen; Knight-tier sword via the passport; foe 70 cm in front)
| run | dll | foe tier | what | sticks (bone, how long, what freed it) |
|---|---|---|---|---|
| 1 | 876ea232 (plain tip 48aef798) | 3 | as asked: woken foe, cuts, 6 thrusts, walk back | **No data.** Flat has no Stab log in the plain dll (stab_log needs the VR posed pawn). The woken foe's heavy pavise bashed the sword out of the hand at 72.5 (fists from 75.7). He then went down, and the next-fight menu paused the game (86.5). |
| 2 | 3d8d95f4 (tip + flat stuck log) | 3 | not woken, kept alive (Health/Consciousness 100) | 3 sticks, all in his **pavise** (non-meat): 0.17, 0.22 and 0.03 s, the joint's own Release Constraint. None in his body. |
| 3 | 3d8d95f4 | 0 | same | 8 sticks. Cuts: pelvis 0.07 s, Head 0.09 s (RAJB), clavicle_r 0.25 s (RAJB), thigh_l 0.05 s. Thrusts: 2 non-meat 0.02-0.05 s, upperarm_l 0.54 s (RAJB 0.16 s after key up), spine_05 0.52 s (same). The case then timed out (see Problems). |
| 4 | 3d8d95f4 | 0 | Thrust **held**, walk back 3 s, key up; three times | spine_02 **1.75 s** (trace miss at distance 82 cm, while walking back), hand_l 1.02 s, upperarm_r 0.93 s; plus short ones of 0.01-0.54 s. |

RAJB = Release All Jammed Bones (logged as `(ProcessEvent) @-1`: the hook can't see a blueprint caller for latent-delay resumes).

## What I changed (test only)
- **mod/HalfSwordVR/src/dllmain.cpp: `flat_stuck_log`**, called from `input_before_tick`. It runs only when `stab_log=1` and there is no VR posed pawn. Every tick a held weapon has a stuck joint, it logs:
  - the joint, its age, Hitting Body, Activate, Distance, force lin/ang against the keep limit, and Stuck In Body;
  - a line when the joint is made (with its bone, `thrust` and bone mass) and when it goes;
  - the first foe's pelvis and its distance from yours, every 0.1 s.
- **`stab_release_hook`** now falls back to the flat pawn when stab_log is on, so the release callers are logged in flat too.
- VR behaviour is unchanged.
- **New cases** in tools/pctest/cases/stuck-flat/:
  - `steps-flat_stuck.txt` (as asked, minus foe_wake, plus keep-alive) with list-flat_stuck.txt (tiers 3/0/1);
  - `steps-flat_stuck_hold.txt` with list-flat_stuck_hold.txt (Thrust held while walking back, tier 0).
- **The Thrust input** is `hsvr.pawn_call InpActEvt_Thrust_K2Node_InputActionEvent_0` (press) and `_1` (release). `hsvr.input` can't address it: it turns `_` into spaces and fires every match each tick (press, release and the gamepad pair together).

## Problems seen
- **Run 3 timed out after the walk back** (log ends 64.6 s). Its window was "in front 65.4 s" (the runner's focus line), and its process lingered after the runner gave up. The runner then left copy E unrestored ("RESTORE PENDING"), and I restored E's dll/ini/save/settings by hand from the run's master copies (hashes match).
- Three other test copies (I, K, P) were running at that time. Before run 4 I waited until only one other was left.
- Tier 1 (flat_stuck_t1) never ran because of that error.
- In run 1 a comment line holding "4-6: plus a mouse push" was read by the mod as a step ("31 s: plus a mouse push", sent to the console, harmless). I have removed all colons from the comments.
