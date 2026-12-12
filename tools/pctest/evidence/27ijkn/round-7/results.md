# 27ijkn round 7: does flat slide a downed foe after a stuck blade lets go? (not installed)

## Answer
**Neither flat nor VR slides a lying foe toward you after a stuck blade lets go.** The round-6 "slide" was not the stuck foe at all.

In round 6 (low20_2, 32.54 s), the blade was in **Willie_BP_C_2147481154**, who was standing with his pelvis at z 87. Every "Stab: … hit" and "Hit buzz" line for that stick names this foe.

My round-6 pelvis log followed **Willie_BP_C_2147482107**, the first live Willie in the list. He was another, older foe who was already out of the fight: `foe_front` logged "left where it is (out of the fight)". He lay on the floor at z 16-22, hitting himself 192 times ("Body hit … by Willie_BP_C_2147482107.CharacterMesh0 / Box1", health dropping about 0.1 a tick).

That bystander was already moving at about 55 cm/s while the blade was in the other foe. He sped up to about 110 cm/s on his own. The blade, the hold and the yank had nothing to do with it.

The round-7 test dll fixes the log: it follows the foe nearest you. For all 15 VR sticks I checked that this is the foe named in the stick's hit lines.

## Set-up
- **Test dll r7 (dff5e1c0):** the branch tip 2bba582 plus the earlier test-only changes, and these round-7 changes, all test-only:
  - The foe-pelvis log follows the **nearest** foe. Every 0.05 s while stuck and for 0.5 s after, it logs his pelvis velocity and the stuck bone's velocity (`GetPhysicsLinearVelocity`), with the toward-you part and the upward part.
  - A "release" line on the tick the blade lets go. In VR it also gives the hold lag, the hold force and the controller speed.
  - `hsvr.foe_call <fn>`: calls one of the nearest foe's functions, once.
  - `hsvr.expect/wait foe_pelvis_z`.
- **Laying him down.** A probe (`r7/r7_fallprobe.log.gz`) tried each way. Consciousness 0 and the game's `Fall` event leave him standing (pelvis z 81-84 for 6 s). **`Fall Asleep Event` lays him down** (z 16 after 3 s). Asleep alone, he got up again within about 2 s of the first hit, so the cases also set Consciousness 0 every 0.5 s.
- **Each cycle:**
  - the foe is put in front with Health 100;
  - `Fall Asleep Event`;
  - wait until his pelvis is under 35 cm, held for 1 s;
  - then the thrust.
- **Flat** (input_mode keyboard, Knight sword), 4 launches:
  - mouse down or up 1 s to aim low;
  - the Thrust key pressed and released once with `pawn_call`, never Right_Guard_Axis;
  - then 1 s walking backward, plus the mouse the other way in the "walkmouse" cases.
- **VR:** the round-6 low20 rig (arm_move 10, 300 cm/s, 20 cm to his left) with the hand 70-80 cm low and the head 40-50 cm down. 5 launches.
- Copy E: his stab_* values, no cut_* lines; E's ini was put back afterwards. All launches passed their expects; one VR launch was SLOW (65 fps). One earlier batch, where he got back up, is left out.
- Tables: `tables.md` (`py -3 -I r7_slide.py r7/*.log.gz`). Logs: `r7/`.
- **How "toward you" is measured:** along the flat line from his pelvis to yours at the stick's start.
  - "While in" = the most his pelvis moved toward you while the blade was in.
  - "After" = from the release to 0.5 s later (stopped at a teleport).

## Flat vs VR (sticks with the foe lying, pelvis under 40 cm)

| | flat (5 lying of 10 sticks) | VR (6 lying of 15 sticks) |
|---|---|---|
| lasted | 0.01, 0.12, 0.61, 1.39, **2.43** s | 0.01-0.23 s |
| freed by | the joint's own keep test ×4, dismember ×1 (head) | mod yank ("pulled") ×5, keep test ×1 |
| your move while it was in | 0-20 cm (walking backward) | 0 (the rig stands still) |
| foe toward you while it was in | **0-3 cm** | **0-2 cm** |
| foe toward you 0.5 s after release | **-2 to +1 cm** | **-9 to -1 cm** (he rolls back away) |
| pelvis velocity toward you at release | -4 to +20 cm/s | -60 to -5 cm/s |
| stuck bone velocity toward you at release | -57 to +46 cm/s | -97 to +3 cm/s |
| hold at release (VR) | - | lag 10-40 cm, force 29-146 N |

Every stick, the ones where he was half up included:
- Flat: at most **5 cm** toward you while stuck, and **-22 to +1 cm** after.
- VR: at most **9 cm** toward you while stuck, and **-25 to +10 cm** after.
- The one VR +9/+10 cm was a thigh stick while he was getting up (pelvis z 77, velocity 123 cm/s toward you as he rose). He was not sliding on the floor.

## Why he doesn't slide (and why round 6 looked like it)
- **The VR hold never pulls hard enough on a lying foe to set him moving:**
  - The 08a42e0/02d632c yank lets go after 0.01-0.23 s, once the hand is 10 cm out since the stick.
  - Over that time the hold's 30-150 N pull moves the pelvis 0-2 cm.
  - At release his pelvis is moving away from you (-5 to -60 cm/s), and the stuck limb mostly is too: the blade's push in, then the draw-back, rolls him a little.
  - Nothing is left to carry him toward you after the release.
- **Flat holds longer (up to 2.43 s) but doesn't drag either:**
  - The flat arm is a weak drive. Walking back 6 cm with the blade in his upper arm (2.43 s) moved his pelvis 3 cm; 16 cm with it in his head (1.39 s) moved it 2 cm.
  - The joint's own keep test lets go once the blade comes out of the body.
- **The round-6 28 cm** was a different foe lying on the floor, sliding under his own self-collision while the blade was in someone else.

So there is nothing to fix for the slide. The pelvis tracking (nearest foe) should stay in the test dll for later rounds.
