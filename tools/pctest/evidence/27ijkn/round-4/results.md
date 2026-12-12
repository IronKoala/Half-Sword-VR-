# 27ijkn round 4: test of the fix f1153ba (not installed)

## Set-up
- **The fix under test (f1153ba):** cut_follow_through is removed, and the stab yank now frees only sticks whose game joint says Thrust? = 1. A lodged cut is left to the game's own keep test.
- **Dll:** the branch tip plus test-only changes. All of them run only under stab_log or in test commands:
  - r4 (0f0e7c0e): the `Stab: stuck tick` line now ends with `; thrust <Thrust?>`. `hsvr.arm_move 10/22` takes a 5th number, a sideways hand offset in cm. `hsvr.foe_front` leaves a downed foe where it lies.
  - r4b (91c22960): the r3c caller ring is also dumped before every Release All Jammed Bones (RAJB) in VR.
  - r4c (2ba9502e): `hsvr.foe_front` moves only the nearest live foe. In r4, `vr_cut_2` had a second live foe, and both were put on one spot.
- **Copy E, his installed ini:** stab_yank_cm 10, stab_yank_any_way 1, stab_yank_s 0, with the 3 `cut_*` lines removed. The log says nothing about cut_* keys; the only "cut_release" text is the perf name `player_cut_release_tick`. Copy E's own ini was put back afterwards.
- **Foe:** tier 0, not woken, test_room_foes=1.
- **Runs:** 13 cases in 4 suite runs. All passed their expects. Two r4b cases were flagged SLOW (min fps 63 and 46; other test games were running).
- Per-stick tables: `tables.md`, made by `py -3 -I vr_sticks.py <log.gz>`.
- **"Foe pelvis moved"** in the tables:
  - It is the largest flat move of that foe's pelvis from the start of the stick to 0.3 s after it.
  - "closer to you" is the change in his flat distance from your pelvis.
  - It stops at the first `hsvr.foe_front` teleport made by the test.

## 1. Cuts (steps-vr_cut.txt: 2 × 8 side cuts at ~440 and ~330 cm/s; 5 runs in all)

| run | bone | lasted s | freed by | foe pelvis moved |
|---|---|---|---|---|
| r4 vr_cut_1 | Head | 0.03 | joint keep test | 1 cm |
| r4 vr_cut_1 | Head | 0.04 | joint keep test | 17 cm |
| r4 vr_cut_1 | Head | 0.38 | joint keep test | 15 cm |
| r4 vr_cut_2 ⚠ two live foes moved | Head | **1.12** | joint keep test | **36 cm, and 54 cm down, 24 cm *away* from you** (he collapsed while the cuts went on) |
| r4 vr_cut_2 ⚠ | Head | 0.60 | joint keep test | 5 cm |
| r4c vr_cut_1 | Head | 0.00 | joint keep test | 9 cm |
| r4c vr_cut_1 | Head | 0.47 | joint keep test | 4 cm |
| r4c vr_cut_2 | Head | 0.02 | joint keep test | 4 cm |
| r4c vr_cut_2 | hand_r | 0.12 | joint keep test | 6 cm |
| r4c vr_cut_3 | Head | 0.14 | **dismember**: `Call Dismember` 0.085 s before, then Delay 0.1, then RAJB. The foe died (health 97.9 → 0) | 6 cm |

PASS rules from the queue:
- **No "cut goes through" line:** PASS (0 in all runs).
- **Every cut stick freed by the keep test or dismember:** PASS (10 of 10).
- **No stick longer than 0.6 s:** **FAIL once**, at 1.12 s in r4 vr_cut_2 (plus one at exactly 0.60 s).
  - In that stick the foe sank 54 cm in 1.1 s, falling or collapsing, and the side cuts went on through the wound. The Base→Tip trace kept hitting him until he was down.
  - It was in the run where two live foes had been put on one spot. That cannot be ruled out as the cause, but it is not proven either.
  - The three r4c runs (one foe each) and r4 vr_cut_1 had nothing over 0.47 s.
- **Pelvis move while stuck < 20 cm:** PASS, except the same 1.12 s stick (36 cm). That movement was his fall *away* from you (54 cm down, 24 cm further away), not a drag toward you.
  - On the other 9 sticks the pelvis moved 1-17 cm. These are head cuts, so most of that is the hit itself: the head and torso take the blow while the blade is in for 0.0-0.47 s.

## 2. Thrusts (rig aim fixed)

**The aim.** `hsvr.arm_move 10 <speed> <pitch> <height> <sideways cm>` is new. The hand went 20 cm to his left (`-20`), onto the foe's centre line:
- At height -5 the thrusts went into his neck.
- At -20 and -35 they went into spine_02-05.
- At -30 cm sideways (c30) they went past his left clavicle.

Steps: steps-vr_thrust_c20 / _c30 / _c20_low20 / _c20_low35, and steps-stuck_pull_c20 / stuck_pull_fast_c20 (the xy9eao cases with the offset). The two stuck_pull cases made no stick.

### 2a. Sticks the game marked Thrust? = 1: 6 of them, all freed by the yank (PASS)

| run | bone | lasted s | freed by | foe pelvis moved |
|---|---|---|---|---|
| r4 vr_thrust_c20 | neck_02 | 0.34 | yank (hand 15 cm from grip) | 3 cm |
| r4b low20_1 | spine_05 | 0.69 | yank (11 cm) | 3 cm (12 down) |
| r4b low35_1 | spine_02 | 0.53 | yank (11 cm) | **20 cm, 18 cm closer to you** (22 down) |
| r4b low35_2 | spine_03 | 0.83 | yank (11 cm) | 11 cm, 11 closer |
| r4b low35_2 | spine_03 | 0.06 | yank (10 cm) | 15 cm, 14 closer |
| r4b low35_2 | spine_05 | 0.20 | yank (48 cm) | 6 cm (11 down) |

- The yank still frees every thrust stick.
- Drag toward you was at most 18 cm. One stick sat right at the 20 cm limit, during the 0.4 s hold and the draw-back of the thrust cycle.
- These sticks last 0.06-0.83 s because the rig's hand holds the thrust 0.4 s before it draws back. The yank fires as soon as the hand is 10 cm out.

### 2b. Sticks made by a thrusting motion that the game marked Thrust? = 0: 12, now left to the keep test (**the problem**)

| run | bone | lasted s | freed by | foe pelvis moved |
|---|---|---|---|---|
| r4 c20 | neck_01 | **1.70** | keep test | 16 cm |
| r4 c20 | neck_01 | 0.30 | RAJB when the foe died: `hsvr.foe_front` had put him into a table, which took his health to 0 | 0 cm |
| r4 c20 | upperarm_l | 0.54 | keep test | 1 cm |
| r4 c30 | clavicle_l | 0.02 | keep test | 0 cm |
| r4b low20_1 | upperarm_l | 0.58 | keep test | 3 cm |
| r4b low20_2 | spine_04 | **3.42** | keep test | 11 cm, 10 closer (only 0.68 s measured; then the test moved him) |
| r4b low20_2 | spine_03 | **4.86** | keep test | **94 cm, away from you** (he was thrown back while down; the test moved him 2.19 s in) |
| r4b low35_1 | spine_04 | **1.23** | keep test | 14 cm, 15 closer |
| r4b low35_1 | lowerarm_r | 0.25 | keep test | 8 cm |
| r4b low35_1 | upperarm_l | **1.14** | keep test | **35 cm** |
| r4b low35_2 | spine_05 | **2.29** | keep test | **29 cm, 16 closer** (40 down) |
| r4b low35_2 | (none) | 0.00 | keep test | 0 cm |

**What 2b shows:**
- Two thirds of the sticks a thrust makes (12 of 18) come out of the game as Thrust? = 0. They are mostly oblique hits. In the stab log a Thrust? = 1 stick had tip align 1.00 / stab 1, and the Thrust? = 0 ones that were logged had tip align 0.00-0.29.
- With the yank now limited to Thrust? = 1, these sticks hold until the trace loses the body:
  - 6 of 12 lasted over 1 s (1.14-4.86 s);
  - 3 moved his pelvis 29-94 cm;
  - in 2 he came 15-16 cm toward you.
- **That is the old "blade stays in and drags the body" behaviour, now on oblique thrusts.**
- **Suggestion:** decide thrust vs cut on our side at stick time, not from the game's Thrust? flag. Use the blade's direction vs. its velocity into the wound (the stab log's "tip align" / "points into him"), or the hand's motion along the blade. A blade going in point-first is a thrust for the yank, whatever Thrust? says. Another option: keep the yank for any stick older than ~0.6 s.

## 3. Other observations
- `foe_front` now moves one foe. r4c logged "left where it is (out of the fight)" once, after a respawn.
- r4 vr_thrust_c20 and r4c vr_cut_3 both lost the foe because of the rig, not the fix: he was teleported into or near scenery (StaticMeshActor hits took his health to 0) or decapitated, and the game's death and dismember RAJB then freed the blade.
- Test-only changes in mod/HalfSwordVR/src/dllmain.cpp:
  - `g_fake_thrust_side` and `foe_front` choosing one foe;
  - the `thrust` field in `stuck tick`;
  - the VR caller-ring dump.
