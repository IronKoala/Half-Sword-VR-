# Flat-game low-stamina / condition penalties: decode for 885fjl (2026-12-10)

Read-only. Nothing in the game folder was touched; no game was run.

- **Listings:** `extracted-2026-12-10\listing` (the 12-10 Willie_BP). `CPA @n` = `Control_Physical_Animation_Str.txt`, `UG @n` = `ExecuteUbergraph_Willie_BP.txt`. Offsets are the listing's own.
- **ABP:** only Willie_BP was re-extracted on 12-10. The ABP_Willie facts in section 2d come from the 11-17 extract (`tools\abp_listing.txt`, `tools\agraph.py`), so they may be stale.
- **Folding:** expressions were folded with `tools\fold.py` (saved in this folder). It inlines the latest assignment of each local before its use.
- **Notation:** MRC(v, a..b → c..d) = MapRangeClamped. `SelectFloat(A, B, c)` returns **A when c is true**.

---------------------------------------------------------------------------------------------------

## 1. What Matthew said (playtest 2026-12-10 05:50, verbatim from transcript-full.txt)

Times are recording time.

**Stamina**
- [02:24] "I'm swinging the sword like a mad man and it's not burning any stamina as far as I can"
- [10:11] "I'm doing a stress test on the stamina vignette."
- [15:47] "Also I'm not draining any stamina, I'm sitting here swinging it like crazy and there's unlimited" / [15:52] "Good stamina is what it feels like."
- [22:44] "Oh, I finally just expended my stamina."
- [22:54] "Okay, I think I've just I think my stamina is at zero at the moment"
- [23:02] "Vignette it's pretty good. It's nice and uh" / [23:09] "Yeah, I like the vignette" / [23:13] "For the stamina its settings are good"
- [23:18] "However" / [23:20] "There appears to be no form of punishment for having low stamina." / [23:25] "We'll need to work on that." / [23:27] "That needs to go on the to-do."
- [26:30] "One-handed it feels good. Two-handed it feels too slow and sluggish." / [26:36] "I can barely swing it. Wait for my stamina to come back just in case it is" / [26:42] "is punishing me for having low stamina"
- [29:01] "Gigachad's already out of stamina." / [29:15] "He's out of stamina already, that's insane." / [29:17] "That's way too quick."
- [31:42] "He blows out of stamina already, that's crazy." / [31:58] "He's really out of stamina, that's insane."
- [32:04] "Can I spawn water?" ... [32:53] "I press that button, and it spawns a water jug, if I can drink it." / [32:57] "reset my stamina, do it."
- [34:30] "oh my god he's out of stamina already how the heck does the giga chad really have less" / [34:35] "stamina than minimum sized willy than pipsqueak willy"

**Cold, heat and "flat"**
- [36:49] "Okay, now I'm gonna go into the dark, creepy corner and take my shirt off, take my pants" / [37:00] "off, and go into the dark, creepy corner and see if I get cold."
- [37:04] "I'm getting cold. I can see it." / [37:09] "Yup, I can see it. I am cold." / [37:11] "The vignette is working correctly."
- [37:16] "Although I doubt" / [37:18] "there's any punishment for being cold like there is in flat screen."
- [37:23] "We'll need to work on the punishment for" / [37:26] "stamina and cold or hot." / [37:30] "We'll need to inspect that and verify that and whatever."

**Health and consciousness**
- [38:00] "I'm just gonna let this dude beat me up, beat me up."
- [38:15] "Oh, I see some red vignette." / [38:18] "Now I see some black vignette."
- [38:30] "I think, I think I'd see a damage indicator for my left arm, I can't quite tell, I can't" / [38:46] "quite tell."
- [38:49] "It doesn't appear that I can be knocked unconscious though, because you just wailed on me for" / [38:55] "a while and nothing."
- 52:51 / 53:27 (all-notes): saw the left-arm-gone limb indicator; "bleeding profusely... I can see the extreme blood thing... like I'm supposed to"

There are no transcript lines about pain, exhaustion, shivers or heat beyond these.

---------------------------------------------------------------------------------------------------

## 2. Decode

### 2a. Arm muscle strength (CPA)

**Two layers.** The final drive is the per-bone value times the component multiplier.

**Layer 1: per-bone PA settings** (`ApplyPhysicalAnimationSettings`; profile constants `Orientation Strength`, `Angular Strength`, `Max Angular Force`, `Max Linear Force`)

All seven arm bones have the same shape. Example: `PA Strength LA R` (CPA @11954, applied to lowerarm_r at @13171):
```
CPA @11954  PA Strength LA R =
   Arm R Tonus · Upper Body Tonus · R Arm Extra Tonus · Orientation Strength
   · MRC(Fallen Rate, 0..1 → 1 .. MRC(Aim Swing Speed, 0..75 → 1..2))      (@11289 / @11362)
   · 1.0
   · Mass Scale (Set in BP) / Mesh.GetMassScale(upperarm_r)
   · SelectFloat(0, 1, Arm R Dislocated)                                   (@11435: 0 when dislocated)
```
- **AngularVelocityStrength:** the same product with `Angular Strength` in place of `Orientation Strength`.
- **MaxAngularForce / MaxLinearForce:** `Max Angular Force · massRatio` and `Max Linear Force · massRatio`. Tonus is not in them.
- **Position / Velocity strength:** 0.

**Per bone group.** Instance variables read inside each block were checked with awk:

| Bone (Apply @) | Tonus terms | Dislocated ×0 | Mass-ratio bone |
|---|---|---|---|
| clavicle_r (@11263) | Arm R Tonus · Upper Body Tonus · R Arm Extra Tonus | **no** (constant 1.0 at @10055) | clavicle_r |
| lowerarm_r (@13171) | same | Arm R Dislocated | **upperarm_r** (game quirk) |
| upperarm_r (@15079) | same | Arm R Dislocated | upperarm_r |
| hand_r (@60690) | same | Arm R Dislocated | hand_r |
| clavicle_l (@16800) | Arm L Tonus · Upper Body Tonus · L Arm Extra Tonus | no | clavicle_l |
| hand_l (@18708), lowerarm_l (@20616), upperarm_l (@22524) | same | Arm L Dislocated | own bone |

- **Stamina does not appear in any per-bone value.**
- It is a pure product: Arm Tonus × Upper Body Tonus × Arm Extra Tonus. There is no min.

**Layer 2: component multiplier** (`SetStrengthMultiplyer`, CPA @2545–@2576). It scales **every** PA bone, arms included.

```
CPA @1425  Physics Animation Base Strength Multiplier (call it PAB) =
   FInterpTo(PAB, target, dt, 10), where
   target = FClamp( MRC(All Body Tonus, 100..0 → 1..0)                    (@1003)
                    · MRC(Stamina, 100..0 → 1..0.5)                       (@396)
                    · 1.0
                    · (Fallen AND Being Grabbed ? MRC(Aim Swing Speed, 0..75 → 0.25..0.75) : 1)   (@948)
                    · (1 − Free Fall Rate)                                (@350)
                    · (Skeletron ? 4 : 1),                                (@28)
                    min = (Health ≤ 0 ? 0 : twitch floor), max = 1 )
   twitch floor = max( MRC(Health, Random(1..0.1)..0.001 → 0..0.5),
                       clamp(Pain · MRC(Consciousness, 0..10 → 0..Fallen Rate·0.05),
                             MRC(Consciousness Cap, −100..0 → 0..Pain Shock Interp·0.5), 1) )

CPA @2489  PA Base Strength Multiplier =
   ( PAB + MRC(All Body Tonus, 25..0 → 1..0)                              (@2058)
           · MRC(Stamina, 100..0 → 1..0.5)                                (@2131)
           · (Fallen ? MRC(Crawl Rate, 0..1 → MRC(Get Up Rate, 0..0.5 → Free Fall Rate..1) .. 1) : 1) )
   · (Is Zombie? AND NOT Upper Body Spawned ? Fallen Rate·10 + 1 : 1)
   · (Kicking R OR Kicking L ? MRC(Upper Tilt Upright, 15 .. MRC(Consciousness, 100..0 → 90..30) → 1..0) : 1)
CPA @2545  SetStrengthMultiplyer(PA Base Strength Multiplier)
```

So the component multiplier is:
- **Fresh, standing:** 1 + 1 = **2**.
- **Stamina 0:** 0.5 + 0.5 = **1**. Stamina acts twice, and both halves scale with MRC(Stamina → 1..0.5).
- **All Body Tonus:** the PAB half falls linearly with it from 100; the added half only below 25.
- **Upright-tilt limit:** applies only while kicking. Older notes said "always", which is wrong; SelectFloat picks the tilt term only when Kicking.

**Final arm drive, per arm bone** (orientation; angular velocity is the same with Angular Strength):
```
drive = Orientation Strength · Arm Tonus · Upper Body Tonus · Arm Extra Tonus · fallenSwingBoost · massRatio · (dislocated ? 0 : 1)
        × PA Base Strength Multiplier   [2 fresh → 1 at Stamina 0; also cut by All Body Tonus, free fall, being grabbed while fallen]
```

**Muscle Rate is not in the arm PA.**

### 2b. Arm R/L Tonus (UG @361091 R, @362344 L; tick)

```
target0 = FClamp( FClamp(Arm_R Health, 10, 100)·0.01
                  · (Fallen ? MRC(Head Health + Consciousness, 0..10 → 0 .. MRC(Drunk, 0..5 → 1..0.1)) : 1)
                  · MRC(Lawnmower Rate New, 0..1 → 1..0)
                  · MRC(Drunk, 0..3 → 1..0.25)
                  · (Is Zombie? AND NOT Combat Stance ? Fallen Rate : 1),
                  0, MRC(Exhaustion, 0..1 → 1..0.25) )                    ← Exhaustion cap (UG @361145)
UG @361091  Arm R Tonus = (Arm R Tonus > target0)
                ? target0                                                  (instant drop)
                : FInterpTo(Arm R Tonus, target0 · !(Arm R Broken OR Arm R Dislocated), dt, 1)
```

- **Left arm (@362344) has two game quirks:**
  1. Its ×0 uses only `Arm L Broken`, not Dislocated.
  2. The "instant drop" test compares against the FInterpTo result rather than target0, so L falls only at interp speed 1.
- **Not inputs:** Pain, Stamina directly, Consciousness (except while Fallen), temperature, shivers.
- **Stamina reaches tonus only through Exhaustion.**

**Upper Body Tonus** (UG @359800; it is in every arm bone):
```
FClamp( (Head Health + Body Upper Health + Body Lower Health + All Body Tonus)·0.0025
        · (Fallen ? MRC(Head Health+Consciousness, 0..10 → 0..MRC(Drunk 0..5→1..0.1)) : 1)
        · (Is Zombie? AND !Combat Stance ? MRC(Aim Swing Speed, 0..75 → 0.5..1) : 1)
        · (Rest ? MRC(Upper Tilt Upright, 30..90 → 0.1..1) : 1),
        0, MRC(Exhaustion, 0..1 → 1..0.5) )  × (Back Broken ? 0.5 : 1) on the rise; instant drop, FInterpTo speed 1 up
```

### 2c. All Body Tonus (UG @282645) and Consciousness (UG @313521)

```
H   = FClamp(MRC(Health, 25..0 → 100..0), 0, Is Zombie? ? 50 : 100)
Q   = Is Zombie? ? (Health > 0 ? 50 : 0) : max(H, Pain·10)      [FClamp(H, Pain·10, H); Pain props it up]
cap = Asleep ? min(Q, 1) : Q
All Body Tonus = FInterpTo(ABT,
        (Neck Snapped OR Headless) ? 0 : FClamp(MRC(Consciousness, 0..50 → 0..100), 0, cap),
        dt, Initial Wake Up State ? 0.1 : 1.5)
```
Also: ABT = 0 at UG @37080, the knockout/reset path.

```
Consciousness = FClamp( FClamp( FInterpTo(Cons,
                   Asleep ? 0 : MRC(Pain, 5..10 → 1..0.5) · MRC(Health, 25..0 → 100..0)
                              · MRC(Bleeding, 0..50 → 1..0.5) · MRC(Strangle Rate, 0..1 → 1..0.5),
                   dt, Initial Wake Up State ? 0.1 : 1), 0, Consciousness Cap),
                 0, Wake Up Rate·100 )                (zombies: 100)
Pain Shock = Pain ≥ 7.5                              (UG @287904)
```
- Consciousness falls only when Health < 25 (×1 above), pain > 5 (to ×0.5), bleeding or strangling. Hits also cut `Consciousness Cap` and `Wake Up Rate` elsewhere; those are not decoded here.
- **Live check** (deep `state.txt`, his 05:51 run): at t ≈ 3330 s, Consciousness 10.2, All Body Tonus 11.1, PA Base Strength Multiplier 0.55. So he was nearly knocked out at least once, about 55:44 recording time. That run was later than his 38:49 "can't be knocked unconscious" (t ≈ 2315: Consciousness 75.9, ABT 99.8).

### 2d. Shivers and Temperature

```
UG @287432  Temperature = FInterpTo(Temperature,
                DED ? 0 : Heat Retention Overall·MRC(Wetness, 0..1 → 1 .. (Wetness Initialized ? 0 : 1))
                          + In Light Meter (Pre Armor)
                          + Wetness·(Wetness Initialized ? −1 : 0)
                          + MRC(Health, 100..0 → 0..−1)
                          + Fat Rate·0.25 + Nutrients Due·0.1,
                dt, MRC(Heat Retention Overall, 0..1 → 1..0.01)·MRC(Wetness, 0..1 → 0.5..2))
              + Stamina Burn·0.1·dt                                         ← effort heats you
UG @287698  Shivers = FInterpTo(Shivers, MRC(Temperature, 1 .. MRC(Alcohol In Blood, 0..10 → −1..−10) → 0..1), dt, 0.05)
UG @265197 / @265224  Temperature = 0, Shivers = 0   (reset path)
```

**Every reader of Shivers.** UG and CPA have none; the only UG reference is its own write. The 12-10 Willie_BP and the 11-17 extract both list Shivers only in Willie_BP and ABP_Willie.

All readers are in **ABP_Willie** (11-17 listing), and **all are animation only**:
1. `TwoWayBlend_68.Alpha = Shivers·0.5` (ABP @959).
   - Whole-body blend toward **Anim_Shivers** (up to 50 %).
   - It sits at the top of the AnimGraph, just under the ModifyBone chain.
2. `ApplyMeshSpaceAdditive_5.Alpha = MRC(Shivers, 0.1..1 → 0..0.5)` (ABP @36892).
   - Looping **Anim_Additive_Shivers** additive on the whole body.
3. `BlendListByBool_121` (SM 'SM Unarmed Right') and `BlendListByBool_106` (SM 'SM Unarmed Left`): bool = `Shivers > 0.1` (ABP @96439, @83656).
   - When true, the **unarmed, non-guarding** arm pose becomes **Anim_Cold** (arms hugging the body).

**What this means.** In flat, being cold shakes the whole animation target that the PA motors chase, and the empty, idle arms fold into the cold pose. So the arms, aim and hands do shake, but only through the animation target. There is no physics, slip, aim or strength term.

In VR the mod drives the arms itself, so none of this reaches the player's arms. The torso and legs still follow the ABP; mod pose overrides permitting, that is inferred.

**Every reader of Temperature** (UG; also UI_HUD for the Cold/Hot vignettes):

| Where | Effect |
|---|---|
| UG @287634 | Shivers (above) |
| UG @316553 | **Stamina Burn ×MRC(Temperature, 0..−2 → 1..2)**: cold doubles every stamina burn |
| UG @319003 | **Stamina regen ×MRC(Temperature, 0.5..10 → 1..0.25)**: hot cuts regen to a quarter |
| UG @304424 | Body Liquid drain from effort ×MRC(Temperature, 0..10 → 1..10). Body Liquid then scales regen ×MRC(Body Liquid, 0..1 → 0.25..1) |
| UG @305273 | Wetness (sweat) gain from effort ×MRC(T, 0..2 → 0.1..1), plus a passive sweat term ×MRC(T, 1..10 → 0..0.1) |
| UG @310902 | Rest Rate ×MRC(\|1 − Temperature\|, 0..3 → 1..0.1): resting recovers less when not at 1 |
| UG @320243 | Wetness drying speed ×MRC(T, −1..10 → 0.1..5) |

**Live** (his 05:51 run, `state-low-stamina-samples.txt`): hard swinging pushed **Temperature to 6–9.8**, for example t = 1524 s, T 9.84, Stamina 0. That cuts regen to about ×0.27–0.4.

This is very likely part of "giga runs out of stamina so fast":
- Burn heats him (+0.1·Stamina Burn per second).
- The heat then slashes regen.
- Giga's burn is larger, so he heats faster.

**inferred:** not separately measured per size.

### 2e. Weapon grip slip (UG @322378–@327581, right; left mirrored after)

- **Gate (@322378):** `!DressUp AND !Invulnerable`, then `IsValid(PhysicsConstraint R Hand)` (@322422).
  - **Nothing gates it to non-player.** It runs for the player.
- **Torn-off hand (@322432):** `Hand R Torn Off` → `Break R Constraint`.
- **Force (@322512):** `F = VSize(OutLinearForce)` of `PhysicsConstraint R Hand.GetConstraintForce`. Linear only; the angular part is ignored.

**Threshold** (folded at @324563):
```
T0 = Arm R Tonus · All Body Tonus
     · (Mordhau Grip ? (L Hand In Offhand Attached ? MRC(Hands Rigidity (Gauntlets), 0.666..1 → 3..4) : 1) : 5)
     · (Consciousness·0.01 · MRC(Pain, 5..10 → 1..2))           (@323513; pain RAISES grip)
     · (R Reverse Grip Switching ? 0.1 : 1)
     · MRC(Lawnmower Rate, 0..1 → 1..0.5)                       (@323202)
     · max(MapRangeUnclamped(Muscle Rate, 0..1 → 1..1.5), 0.5)  (@323036, FClamp min 0.5)
     · (Is Zombie? ? (R_GripType_Current == 0 ? 1 : 4) : 1)
T  = max(T0, Grabbed R ? 0 : Arm_R Health)                      (@323634)
```

**Slip condition** (@324563):
```
slip = ( F > T + (R_GripType_Current ∈ {6,7} ? 500 : 0)
         AND !R Hand Block Drop AND (R Hand Soft Not Attached OR !R Two Handed Grip)
         AND !R Weapon Sheathing AND !Weapon UnSheathing R
         AND (!(R_GripType_Current == 17 AND R Hand Active) OR DED) )
       OR Hand R Torn Off
```

**Timing.** It is a rate, not a counter:
- **While slipping (@326003):** `Grab R Release Rate = clamp(rate + dt·MRC(T, 500..0 → 0..10), 0, 1)`.
  - T here has no shield +500.
  - With T ≥ 500 it never rises.
  - Time to let go under steady overload = 1/(10·(1 − T/500)) s, e.g. T 250 → 0.2 s.
- **Otherwise (@327581):** `rate = clamp(rate − dt, 0, 1)`.

**When the rate reaches 1** (@326068):
1. **Mordhau self-cut (@326269):** Mordhau and F > MRC(gauntlet, 0..1 → 100..1000) → `Get Damage(hand_r, raw = MRC(gauntlet, 0.666..1 → 1..0)·F, Cut 75)` (@326578).
2. **Weapon grip ≠ 0 (@326815)**, not yet seated: `R Hand Soft Not Attached AND !R Hand Grip Slide` (@326896).
   - If the off hand is attached, soft and not rotated: `Break R Constraint(false)`, then re-grip (@326996).
   - Otherwise drop it: `Set Up Right Hand Weapon(None…)` (@327115).
   - **A seated weapon is never forced out.**
3. **Grip 0 (a grab):** `Release Grab R` (@327436).

**Fresh numbers:**
- **Normal grip:** T ≈ 1·100·5·1·1·1·max(MRU(MR)) ≈ 500–750, so it never slips.
- **Slips start:** only when the product (Arm Tonus × ABT/100 × Cons/100 × pain boost × muscle) falls below about 0.67–1.0 for a normal grip.
- **Stamina:** enters only through Arm Tonus' Exhaustion cap (down to 0.25 → T ≈ 125–190, slip time about 0.13 s).

### 2f. Two-hand off-hand rules (UG)

**Release the off hand** (@461472; evaluated when `L Hand In Offhand Attached`):
```
release = L Hand In Offhand Attached AND (
     !R Two Handed Grip
  OR (Arm_L Health < 10 AND Arm L Tonus < 0.25)
  OR !( (Upper Tilt Right ≥ −45 AND Upper Tilt Front ≥ −75) OR Distance To Ground Left ≥ MRC(Root Linear Constraint Power, 1..0 → 30..60) )
  OR (Fallen AND R_GripType_Alternative != 16)
  OR Health ≤ 5                                   (@460625)
  OR Grab L Target Found OR Reloading
  OR (R Reverse Grip Switching AND !Mordhau Grip)
  OR Swapping weapons OR Block L OffHand Grab
  OR Consciousness ≤ 10 )
```

**Then:**
- `R_GripType_Current = Weapon R."Grip L Hand Default"` if Weapon R is valid (@461531).
- **If `Pain Shock`** (Pain ≥ 7.5) → `Event Block L OffHand Grab` (@461581).
  - That sets `Block L OffHand Grab = true` (UG @754099).
  - It clears after `RetriggerableDelay(MRC(Pain, 0..10 → 0.5..2) s)` (UG @750066 → @190013).
- Then `Break L Constraint` (@461606).

**Re-grip search:**
```
UG @469190  L Offhand Searching Grip = !(same release list, without the attached term and without Swapping weapons)
                                       AND !L Hand In Offhand Attached AND L_GripType_Current == 0 AND R Two Handed Grip
UG @469614  search proceeds only if L Offhand Searching Grip AND (!Fallen OR R_GripType_Alternative == 16)
            AND !Pain Shock AND !Grab L Target Found AND !Grabbed L AND !Reloading
```

So:
- Health ≤ 5 or Consciousness ≤ 10 drops the off hand and blocks re-grip.
- Pain ≥ 7.5 blocks re-grip, and its release adds a 0.5–2 s block.
- A wrecked left arm (health < 10 **and** tonus < 0.25) drops it too.

### 2g. Exhaustion (UG @319363) and every reader

```
Exhaustion = FClamp(Exhaustion + dt·MRC(Stamina, 2..1 → −1..0.1), 0, Is Zombie? ? 0 : 1)
```
- It grows only while Stamina < 2, by up to 0.1 per second at Stamina ≤ 1, so it takes 10 s at zero to reach 1.
- It recovers at 1 per second once Stamina ≥ 2.

**Readers** (all in UG; there are none in CPA or the other listings):

| Where | Effect |
|---|---|
| @361145 (R), L same | Arm Tonus cap MRC(Exhaustion, 0..1 → 1..0.25) |
| @358944 / @359854 | Upper Body Tonus cap MRC(Exhaustion, 0..1 → 1..0.5) |
| @631516 → @632061 | Aim speed cap while LMB/RMB held: `MRC(Stamina, 100..0 → 175 .. MRC(Exhaustion, 0..1 → 100..75)) · dt · (Player ? 1 : 4)` |

### 2h. Other flat stamina penalties found on the way (UG `[Stamina]` readers)

| Where | Effect |
|---|---|
| CPA @396, @2131 | PA multiplier ×(1..0.5) twice, so 2 → 1 (2a) |
| @319143 | Exhaustion (2g) |
| @631589 | Aim speed cap 175 → 100..75 (2g) |
| @513798, @515612 | Thrust reach speed ×MRC(Stamina, 100..0 → 20..10) |
| @524619, @526996 | Walk speed ×MRC(Stamina, 100..0 → 125..100) |
| @571122, @573490, @576079, @575581 | Dodge: vector ×MRC(Stamina → 1..0.5); rate scaled toward 0; burn ×MRC(Stamina → 1..0.666); needs Stamina ≥ 5 |
| @433250 → @434612 | Get Up Rate ×Stamina·0.01: you can't stand up at 0 stamina |
| @228231 / @620284 | Slow-mo (Arrow Time) starts only if Stamina > 0.5 AND Consciousness > 50, and ends when Stamina ≤ 0.5 OR Consciousness ≤ 50 |
| @309821 → Rest Rate | Rest recovery ×MRC(Stamina, 100..0 → 1..2) |
| @336349 | Breathing voice volume MRC(Stamina, 75..0 → 0..2) |
| @628358 | Weapon Skill (Temp) gain ×Stamina·0.01 |
| @101683 | Give-up / de-escalate check (Stamina ≤ 0.75 counts as hurt, with no weapon and no combat stance) |

---------------------------------------------------------------------------------------------------

## 3. His Dec 10 05:51–07:16 log (HalfSwordVR.log, 117 MB)

- **`Strength:` lines:** 1033 of them. They log Stamina, Stamina Burn, Muscle Rate and rest values every 10 s.
  - The mod log has **no Exhaustion / Arm R Tonus values** after load. The one line, at 67.652, reads "Arm R Tonus 1.000, Consciousness 100, Stamina 100.0 (tonus, consciousness, stamina -1 = not found…)".
  - So I took the tonus values from the deep log `logs\deep-2026-12-10_05-51-40\state.txt`. It is a delta log, so "?" means unchanged.

**Samples while low** (all are in `state-low-stamina-samples.txt`):
```
[ 1359.960] Strength: training: Muscle Rate 0.5424, ... | Stamina Burn 171.736 (Swing R 259.980, Swing L 0.856, Lower Body 0.000), Stamina 0.0, ...
[ 1369.962] ... Stamina Burn 43.975 (Swing R 65.675, ...), Stamina 11.1
[ 1520.052] ... Stamina Burn 7.741 (Swing R 9.154, Swing L 0.006, Lower Body 2.602), Stamina 0.4
[ 1355.241] Stamina: right hand (flat arm, two hands): bar 0.0, burn 158.79 = joint 213 + 6109 (read; 141 N, 40.4 N m) ... game's swing burn 19.44 a second, Stamina Burn 13.16, Aim Swing Speed 15
state 1358.0  Stamina 0.025  Exhaustion 0.344  Arm R/L Tonus 0.742  Upper Body Tonus 0.828  PA Base 1.0001 (PAB 0.500)  Temperature 8.68
state 1362.2  Stamina 0.010  Exhaustion 0.765  Arm R/L Tonus 0.426  Upper Body Tonus 0.618  PA Base 1.0001  Temperature 6.59
state 1370.3  Stamina 3.32   Arm Tonus 0.992 (recovered)          PA Base 1.0415  Temperature 3.89
state 1528.0  Stamina 0.368  Exhaustion 0.528  Arm R/L Tonus 0.604  Upper Body Tonus 0.736  PA Base 1.0037  Temperature 6.70
state 1524.0  Stamina 0.006  Exhaustion 0.127  Arm Tonus 0.905                PA Base 1.0001  Temperature 9.84
```

**So the game's own penalties fired on the flat body** (PA multiplier halved, arm tonus down to about 0.43, upper body about 0.62). He felt nothing because:
- the VR arm drive doesn't read those values (except the mod's own small `stamina` term in `Strength:`);
- the Shivers/cold effects are animation-only on arms the mod overrides.

These are the gaps the 885fjl thread fills.

---------------------------------------------------------------------------------------------------

## Appendix: raw bytecode (verbatim from extracted-2026-12-10\listing)

Format: `offset: statement` with child expressions indented. Locals are named CallFunc_*; follow them upward.

### A1. CPA @0–@1443: Physics Animation Base Strength Multiplier (first half of the whole-body multiplier)

```
0: EX_PushExecutionFlow 60714
5: EX_Let
14:   EX_LocalVariable [NewLocalVar_9]
23:   EX_FloatConst 2.0
28: EX_Let
37:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_1]
46:   EX_CallMath SelectFloat
55:     EX_DoubleConst 4.0
64:     EX_DoubleConst 1.0
73:     EX_InstanceVariable [Skeletron]
83: EX_Let
92:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_5]
101:   EX_CallMath MapRangeClamped
110:     EX_InstanceVariable [Aim Swing Speed]
119:     EX_DoubleConst +0
128:     EX_DoubleConst 75.0
137:     EX_DoubleConst 0.25
146:     EX_DoubleConst 0.75
156: EX_Let
165:   EX_LocalVariable [CallFunc_GetWorldDeltaSeconds_ReturnValue]
174:   EX_CallMath GetWorldDeltaSeconds
183:     EX_Self
185: EX_Let
194:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_88]
203:   EX_CallMath Multiply_DoubleDouble
212:     EX_InstanceVariable [Fallen Rate]
221:     EX_DoubleConst 0.05
231: EX_Let
240:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_30]
249:   EX_CallMath MapRangeClamped
258:     EX_InstanceVariable [Consciousness]
267:     EX_DoubleConst +0
276:     EX_DoubleConst 10.0
285:     EX_DoubleConst +0
294:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_88]
304: EX_Let
313:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_89]
322:   EX_CallMath Multiply_DoubleDouble
331:     EX_InstanceVariable [Pain]
340:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_30]
350: EX_Let
359:   EX_LocalVariable [CallFunc_Subtract_DoubleDouble_ReturnValue_2]
368:   EX_CallMath Subtract_DoubleDouble
377:     EX_DoubleConst 1.0
386:     EX_InstanceVariable [Free Fall Rate]
396: EX_Let
405:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_31]
414:   EX_CallMath MapRangeClamped
423:     EX_InstanceVariable [Stamina]
432:     EX_DoubleConst 100.0
441:     EX_DoubleConst +0
450:     EX_DoubleConst 1.0
459:     EX_DoubleConst 0.5
469: EX_Let
478:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_95]
487:   EX_CallMath Multiply_DoubleDouble
496:     EX_InstanceVariable [Pain Shock Interp]
505:     EX_DoubleConst 0.5
515: EX_Let
524:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_34]
533:   EX_CallMath MapRangeClamped
542:     EX_InstanceVariable [Consciousness Cap]
551:     EX_DoubleConst -100.0
560:     EX_DoubleConst +0
569:     EX_DoubleConst +0
578:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_95]
588: EX_Let
597:   EX_LocalVariable [CallFunc_FClamp_ReturnValue_4]
606:   EX_CallMath FClamp
615:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_89]
624:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_34]
633:     EX_DoubleConst 1.0
643: EX_Let
652:   EX_LocalVariable [CallFunc_RandomFloatInRange_ReturnValue]
661:   EX_CallMath RandomFloatInRange
670:     EX_DoubleConst 1.0
679:     EX_DoubleConst 0.1
689: EX_LetBool
690:   EX_LocalVariable [CallFunc_LessEqual_DoubleDouble_ReturnValue]
699:   EX_CallMath LessEqual_DoubleDouble
708:     EX_InstanceVariable [Health]
717:     EX_DoubleConst +0
727: EX_Let
736:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_35]
745:   EX_CallMath MapRangeClamped
754:     EX_InstanceVariable [Health]
763:     EX_LocalVariable [CallFunc_RandomFloatInRange_ReturnValue]
772:     EX_DoubleConst 0.001
781:     EX_DoubleConst +0
790:     EX_DoubleConst 0.5
800: EX_Let
809:   EX_LocalVariable [CallFunc_FClamp_ReturnValue_5]
818:   EX_CallMath FClamp
827:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_35]
836:     EX_LocalVariable [CallFunc_FClamp_ReturnValue_4]
845:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_35]
855: EX_Let
864:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_23]
873:   EX_CallMath SelectFloat
882:     EX_DoubleConst +0
891:     EX_LocalVariable [CallFunc_FClamp_ReturnValue_5]
900:     EX_LocalVariable [CallFunc_LessEqual_DoubleDouble_ReturnValue]
910: EX_LetBool
911:   EX_LocalVariable [CallFunc_BooleanAND_ReturnValue_2]
920:   EX_CallMath BooleanAND
929:     EX_InstanceVariable [Fallen]
938:     EX_InstanceVariable [Being Grabbed]
948: EX_Let
957:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_24]
966:   EX_CallMath SelectFloat
975:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_5]
984:     EX_DoubleConst 1.0
993:     EX_LocalVariable [CallFunc_BooleanAND_ReturnValue_2]
1003: EX_Let
1012:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_36]
1021:   EX_CallMath MapRangeClamped
1030:     EX_InstanceVariable [All Body Tonus]
1039:     EX_DoubleConst 100.0
1048:     EX_DoubleConst +0
1057:     EX_DoubleConst 1.0
1066:     EX_DoubleConst +0
1076: EX_Let
1085:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_119]
1094:   EX_CallMath Multiply_DoubleDouble
1103:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_36]
1112:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_31]
1122: EX_Let
1131:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_120]
1140:   EX_CallMath Multiply_DoubleDouble
1149:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_119]
1158:     EX_DoubleConst 1.0
1168: EX_Let
1177:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_121]
1186:   EX_CallMath Multiply_DoubleDouble
1195:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_120]
1204:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_24]
1214: EX_Let
1223:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_122]
1232:   EX_CallMath Multiply_DoubleDouble
1241:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_121]
1250:     EX_LocalVariable [CallFunc_Subtract_DoubleDouble_ReturnValue_2]
1260: EX_Let
1269:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_123]
1278:   EX_CallMath Multiply_DoubleDouble
1287:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_122]
1296:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_1]
1306: EX_Let
1315:   EX_LocalVariable [CallFunc_FClamp_ReturnValue_6]
1324:   EX_CallMath FClamp
1333:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_123]
1342:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_23]
1351:     EX_DoubleConst 1.0
1361: EX_Let
1370:   EX_LocalVariable [CallFunc_FInterpTo_ReturnValue]
1379:   EX_CallMath FInterpTo
1388:     EX_InstanceVariable [Physics Animation Base Strength Multiplier]
1397:     EX_LocalVariable [CallFunc_FClamp_ReturnValue_6]
1406:     EX_LocalVariable [CallFunc_GetWorldDeltaSeconds_ReturnValue]
1415:     EX_DoubleConst 10.0
1425: EX_Let
1434:   EX_InstanceVariable [Physics Animation Base Strength Multiplier]
1443:   EX_LocalVariable [CallFunc_FInterpTo_ReturnValue]
```

### A2. CPA @1452–@2586: PA Base Strength Multiplier and SetStrengthMultiplyer (whole-body multiplier)

```
1452: EX_PushExecutionFlow 2587
1457: EX_PopExecutionFlowIfNot
1458:   EX_True
1459: EX_LetBool
1460:   EX_LocalVariable [CallFunc_Not_PreBool_ReturnValue]
1469:   EX_CallMath Not_PreBool
1478:     EX_InstanceVariable [Upper Body Spawned]
1488: EX_Let
1497:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue]
1506:   EX_CallMath Multiply_DoubleDouble
1515:     EX_InstanceVariable [Fallen Rate]
1524:     EX_DoubleConst 10.0
1534: EX_LetBool
1535:   EX_LocalVariable [CallFunc_BooleanAND_ReturnValue]
1544:   EX_CallMath BooleanAND
1553:     EX_InstanceVariable [Is Zombie?]
1562:     EX_LocalVariable [CallFunc_Not_PreBool_ReturnValue]
1572: EX_Let
1581:   EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue]
1590:   EX_CallMath Add_DoubleDouble
1599:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue]
1608:     EX_DoubleConst 1.0
1618: EX_Let
1627:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_2]
1636:   EX_CallMath SelectFloat
1645:     EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue]
1654:     EX_DoubleConst 1.0
1663:     EX_LocalVariable [CallFunc_BooleanAND_ReturnValue]
1673: EX_Let
1682:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_14]
1691:   EX_CallMath MapRangeClamped
1700:     EX_InstanceVariable [Get Up Rate]
1709:     EX_DoubleConst +0
1718:     EX_DoubleConst 0.5
1727:     EX_InstanceVariable [Free Fall Rate]
1736:     EX_DoubleConst 1.0
1746: EX_Let
1755:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_15]
1764:   EX_CallMath MapRangeClamped
1773:     EX_InstanceVariable [Crawl Rate]
1782:     EX_DoubleConst +0
1791:     EX_DoubleConst 1.0
1800:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_14]
1809:     EX_DoubleConst 1.0
1819: EX_LetBool
1820:   EX_LocalVariable [CallFunc_BooleanOR_ReturnValue_2]
1829:   EX_CallMath BooleanOR
1838:     EX_InstanceVariable [Kicking  R]
1847:     EX_InstanceVariable [Kicking  L]
1857: EX_Let
1866:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_22]
1875:   EX_CallMath MapRangeClamped
1884:     EX_InstanceVariable [Consciousness]
1893:     EX_DoubleConst 100.0
1902:     EX_DoubleConst +0
1911:     EX_DoubleConst 90.0
1920:     EX_DoubleConst 30.0
1930: EX_Let
1939:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_23]
1948:   EX_CallMath MapRangeClamped
1957:     EX_InstanceVariable [Upper Tilt Upright]
1966:     EX_DoubleConst 15.0
1975:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_22]
1984:     EX_DoubleConst 1.0
1993:     EX_DoubleConst +0
2003: EX_Let
2012:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_17]
2021:   EX_CallMath SelectFloat
2030:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_23]
2039:     EX_DoubleConst 1.0
2048:     EX_LocalVariable [CallFunc_BooleanOR_ReturnValue_2]
2058: EX_Let
2067:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_28]
2076:   EX_CallMath MapRangeClamped
2085:     EX_InstanceVariable [All Body Tonus]
2094:     EX_DoubleConst 25.0
2103:     EX_DoubleConst +0
2112:     EX_DoubleConst 1.0
2121:     EX_DoubleConst +0
2131: EX_Let
2140:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_29]
2149:   EX_CallMath MapRangeClamped
2158:     EX_InstanceVariable [Stamina]
2167:     EX_DoubleConst 100.0
2176:     EX_DoubleConst +0
2185:     EX_DoubleConst 1.0
2194:     EX_DoubleConst 0.5
2204: EX_Let
2213:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_20]
2222:   EX_CallMath SelectFloat
2231:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_15]
2240:     EX_DoubleConst 1.0
2249:     EX_InstanceVariable [Fallen]
2259: EX_Let
2268:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_82]
2277:   EX_CallMath Multiply_DoubleDouble
2286:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_28]
2295:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_29]
2305: EX_Let
2314:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_83]
2323:   EX_CallMath Multiply_DoubleDouble
2332:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_82]
2341:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_20]
2351: EX_Let
2360:   EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_3]
2369:   EX_CallMath Add_DoubleDouble
2378:     EX_InstanceVariable [Physics Animation Base Strength Multiplier]
2387:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_83]
2397: EX_Let
2406:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_85]
2415:   EX_CallMath Multiply_DoubleDouble
2424:     EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_3]
2433:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_2]
2443: EX_Let
2452:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_86]
2461:   EX_CallMath Multiply_DoubleDouble
2470:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_85]
2479:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_17]
2489: EX_Let
2498:   EX_InstanceVariable [PA Base Strength Multiplier]
2507:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_86]
2516: EX_Let
2525:   EX_LocalVariable [CallFunc_SetStrengthMultiplyer_InStrengthMultiplyer_ImplicitCast]
2534:   EX_PrimitiveCast
2536:     EX_InstanceVariable [PA Base Strength Multiplier]
2545: EX_Context
2546:   EX_LocalVariable [Physical Animation Ref]
2567:   EX_FinalFunction SetStrengthMultiplyer
2576:     EX_LocalVariable [CallFunc_SetStrengthMultiplyer_InStrengthMultiplyer_ImplicitCast]
2586: EX_PopExecutionFlow
```

### A3. CPA @9566–@11286: clavicle_r per-bone strength (no dislocation term)

```
9566: EX_PushExecutionFlow 58806
9571: EX_PushExecutionFlow 11287
9576: EX_PushExecutionFlow 13195
9581: EX_PopExecutionFlowIfNot
9582:   EX_True
9583: EX_Let
9592:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_8]
9601:   EX_CallMath MapRangeClamped
9610:     EX_InstanceVariable [Aim Swing Speed]
9619:     EX_DoubleConst +0
9628:     EX_DoubleConst 75.0
9637:     EX_DoubleConst 1.0
9646:     EX_DoubleConst 2.0
9656: EX_Let
9665:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_9]
9674:   EX_CallMath MapRangeClamped
9683:     EX_InstanceVariable [Fallen Rate]
9692:     EX_DoubleConst +0
9701:     EX_DoubleConst 1.0
9710:     EX_DoubleConst 1.0
9719:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_8]
9729: EX_Let
9738:   EX_LocalVariable [CallFunc_GetMassScale_ReturnValue_17]
9747:   EX_Context
9748:     EX_InstanceVariable [Mesh]
9769:     EX_VirtualFunction GetMassScale
9782:       EX_NameConst clavicle_r
9796: EX_Let
9805:   EX_LocalVariable [CallFunc_Divide_DoubleDouble_B_ImplicitCast_17]
9814:   EX_PrimitiveCast
9816:     EX_LocalVariable [CallFunc_GetMassScale_ReturnValue_17]
9825: EX_Let
9834:   EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_17]
9843:   EX_CallMath Divide_DoubleDouble
9852:     EX_InstanceVariable [Mass Scale (Set in BP)]
9861:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_B_ImplicitCast_17]
9871: EX_Let
9880:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_200]
9889:   EX_CallMath Multiply_DoubleDouble
9898:     EX_InstanceVariable [Arm R Tonus]
9907:     EX_InstanceVariable [Upper Body Tonus]
9917: EX_Let
9926:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_201]
9935:   EX_CallMath Multiply_DoubleDouble
9944:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_200]
9953:     EX_InstanceVariable [R Arm Extra Tonus]
9963: EX_Let
9972:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_202]
9981:   EX_CallMath Multiply_DoubleDouble
9990:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_201]
9999:     EX_InstanceVariable [Orientation Strength]
10009: EX_Let
10018:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_204]
10027:   EX_CallMath Multiply_DoubleDouble
10036:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_202]
10045:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_9]
10055: EX_Let
10064:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_206]
10073:   EX_CallMath Multiply_DoubleDouble
10082:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_204]
10091:     EX_DoubleConst 1.0
10101: EX_Let
10110:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_219]
10119:   EX_CallMath Multiply_DoubleDouble
10128:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_206]
10137:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_17]
10147: EX_Let
10156:   EX_InstanceVariable [PA Strength Clav R]
10165:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_219]
10174: EX_Let
10183:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_8]
10192:   EX_CallMath MapRangeClamped
10201:     EX_InstanceVariable [Aim Swing Speed]
10210:     EX_DoubleConst +0
10219:     EX_DoubleConst 75.0
10228:     EX_DoubleConst 1.0
10237:     EX_DoubleConst 2.0
10247: EX_Let
10256:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_9]
10265:   EX_CallMath MapRangeClamped
10274:     EX_InstanceVariable [Fallen Rate]
10283:     EX_DoubleConst +0
10292:     EX_DoubleConst 1.0
10301:     EX_DoubleConst 1.0
10310:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_8]
10320: EX_Let
10329:   EX_LocalVariable [CallFunc_GetMassScale_ReturnValue_17]
10338:   EX_Context
10339:     EX_InstanceVariable [Mesh]
10360:     EX_VirtualFunction GetMassScale
10373:       EX_NameConst clavicle_r
10387: EX_Let
10396:   EX_LocalVariable [CallFunc_Divide_DoubleDouble_B_ImplicitCast_17]
10405:   EX_PrimitiveCast
10407:     EX_LocalVariable [CallFunc_GetMassScale_ReturnValue_17]
10416: EX_Let
10425:   EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_17]
10434:   EX_CallMath Divide_DoubleDouble
10443:     EX_InstanceVariable [Mass Scale (Set in BP)]
10452:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_B_ImplicitCast_17]
10462: EX_Let
10471:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_A_ImplicitCast_34]
10480:   EX_PrimitiveCast
10482:     EX_InstanceVariable [Max Angular Force]
10491: EX_Let
10500:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_117]
10509:   EX_CallMath Multiply_DoubleDouble
10518:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_A_ImplicitCast_34]
10527:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_17]
10537: EX_Let
10546:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_A_ImplicitCast_35]
10555:   EX_PrimitiveCast
10557:     EX_InstanceVariable [Max Linear Force]
10566: EX_Let
10575:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_118]
10584:   EX_CallMath Multiply_DoubleDouble
10593:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_A_ImplicitCast_35]
10602:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_17]
10612: EX_Let
10621:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_200]
10630:   EX_CallMath Multiply_DoubleDouble
10639:     EX_InstanceVariable [Arm R Tonus]
10648:     EX_InstanceVariable [Upper Body Tonus]
10658: EX_Let
10667:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_201]
10676:   EX_CallMath Multiply_DoubleDouble
10685:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_200]
10694:     EX_InstanceVariable [R Arm Extra Tonus]
10704: EX_Let
10713:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_203]
10722:   EX_CallMath Multiply_DoubleDouble
10731:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_201]
10740:     EX_InstanceVariable [Angular Strength]
10750: EX_Let
10759:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_205]
10768:   EX_CallMath Multiply_DoubleDouble
10777:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_203]
10786:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_9]
10796: EX_Let
10805:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_207]
10814:   EX_CallMath Multiply_DoubleDouble
10823:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_205]
10832:     EX_DoubleConst 1.0
10842: EX_Let
10851:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_214]
10860:   EX_CallMath Multiply_DoubleDouble
10869:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_207]
10878:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_17]
10888: EX_LetBool
10889:   EX_StructMemberContext [bIsLocalSimulation]
10898:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_20]
10907:   EX_False
10908: EX_Let
10917:   EX_LocalVariable [K2Node_MakeStruct_OrientationStrength_ImplicitCast_9]
10926:   EX_PrimitiveCast
10928:     EX_InstanceVariable [PA Strength Clav R]
10937: EX_Let
10946:   EX_StructMemberContext [OrientationStrength]
10955:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_20]
10964:   EX_LocalVariable [K2Node_MakeStruct_OrientationStrength_ImplicitCast_9]
10973: EX_Let
10982:   EX_LocalVariable [K2Node_MakeStruct_AngularVelocityStrength_ImplicitCast_20]
10991:   EX_PrimitiveCast
10993:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_214]
11002: EX_Let
11011:   EX_StructMemberContext [AngularVelocityStrength]
11020:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_20]
11029:   EX_LocalVariable [K2Node_MakeStruct_AngularVelocityStrength_ImplicitCast_20]
11038: EX_Let
11047:   EX_StructMemberContext [PositionStrength]
11056:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_20]
11065:   EX_FloatConst +0
11070: EX_Let
11079:   EX_StructMemberContext [VelocityStrength]
11088:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_20]
11097:   EX_FloatConst +0
11102: EX_Let
11111:   EX_LocalVariable [K2Node_MakeStruct_MaxLinearForce_ImplicitCast_21]
11120:   EX_PrimitiveCast
11122:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_118]
11131: EX_Let
11140:   EX_StructMemberContext [MaxLinearForce]
11149:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_20]
11158:   EX_LocalVariable [K2Node_MakeStruct_MaxLinearForce_ImplicitCast_21]
11167: EX_Let
11176:   EX_LocalVariable [K2Node_MakeStruct_MaxAngularForce_ImplicitCast_21]
11185:   EX_PrimitiveCast
11187:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_117]
11196: EX_Let
11205:   EX_StructMemberContext [MaxAngularForce]
11214:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_20]
11223:   EX_LocalVariable [K2Node_MakeStruct_MaxAngularForce_ImplicitCast_21]
11232: EX_Context
11233:   EX_LocalVariable [Physical Animation Ref]
11254:   EX_FinalFunction ApplyPhysicalAnimationSettings
11263:     EX_NameConst clavicle_r
11276:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_20]
11286: EX_PopExecutionFlow
```

### A4. CPA @11287–@13194: arm bone with dislocation term (PA Strength LA R, applied to lowerarm_r; mass ratio read from upperarm_r)

upperarm_r (@13195–@15102), hand_r (@58806–@60713) and the left-arm blocks (@15103–@22547) are the same shape with their own bone names and variables (`PA Strength UA R`, `PA Strength Hand R`, `PA Srength Clav L`, `PA Strength Hand L`, `PA Strength LA L`, `PA Strength UA L`, `Arm L Tonus`, `L Arm Extra Tonus`, `Arm L Dislocated`).

```
11287: EX_PopExecutionFlowIfNot
11288:   EX_True
11289: EX_Let
11298:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_8]
11307:   EX_CallMath MapRangeClamped
11316:     EX_InstanceVariable [Aim Swing Speed]
11325:     EX_DoubleConst +0
11334:     EX_DoubleConst 75.0
11343:     EX_DoubleConst 1.0
11352:     EX_DoubleConst 2.0
11362: EX_Let
11371:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_9]
11380:   EX_CallMath MapRangeClamped
11389:     EX_InstanceVariable [Fallen Rate]
11398:     EX_DoubleConst +0
11407:     EX_DoubleConst 1.0
11416:     EX_DoubleConst 1.0
11425:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_8]
11435: EX_Let
11444:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_15]
11453:   EX_CallMath SelectFloat
11462:     EX_DoubleConst +0
11471:     EX_DoubleConst 1.0
11480:     EX_InstanceVariable [Arm R Dislocated]
11490: EX_Let
11499:   EX_LocalVariable [CallFunc_GetMassScale_ReturnValue_16]
11508:   EX_Context
11509:     EX_InstanceVariable [Mesh]
11530:     EX_VirtualFunction GetMassScale
11543:       EX_NameConst upperarm_r
11557: EX_Let
11566:   EX_LocalVariable [CallFunc_Divide_DoubleDouble_B_ImplicitCast_16]
11575:   EX_PrimitiveCast
11577:     EX_LocalVariable [CallFunc_GetMassScale_ReturnValue_16]
11586: EX_Let
11595:   EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_16]
11604:   EX_CallMath Divide_DoubleDouble
11613:     EX_InstanceVariable [Mass Scale (Set in BP)]
11622:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_B_ImplicitCast_16]
11632: EX_Let
11641:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_200]
11650:   EX_CallMath Multiply_DoubleDouble
11659:     EX_InstanceVariable [Arm R Tonus]
11668:     EX_InstanceVariable [Upper Body Tonus]
11678: EX_Let
11687:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_201]
11696:   EX_CallMath Multiply_DoubleDouble
11705:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_200]
11714:     EX_InstanceVariable [R Arm Extra Tonus]
11724: EX_Let
11733:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_202]
11742:   EX_CallMath Multiply_DoubleDouble
11751:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_201]
11760:     EX_InstanceVariable [Orientation Strength]
11770: EX_Let
11779:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_204]
11788:   EX_CallMath Multiply_DoubleDouble
11797:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_202]
11806:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_9]
11816: EX_Let
11825:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_206]
11834:   EX_CallMath Multiply_DoubleDouble
11843:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_204]
11852:     EX_DoubleConst 1.0
11862: EX_Let
11871:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_216]
11880:   EX_CallMath Multiply_DoubleDouble
11889:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_206]
11898:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_16]
11908: EX_Let
11917:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_218]
11926:   EX_CallMath Multiply_DoubleDouble
11935:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_216]
11944:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_15]
11954: EX_Let
11963:   EX_InstanceVariable [PA Strength LA R]
11972:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_218]
11981: EX_Let
11990:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_8]
11999:   EX_CallMath MapRangeClamped
12008:     EX_InstanceVariable [Aim Swing Speed]
12017:     EX_DoubleConst +0
12026:     EX_DoubleConst 75.0
12035:     EX_DoubleConst 1.0
12044:     EX_DoubleConst 2.0
12054: EX_Let
12063:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_9]
12072:   EX_CallMath MapRangeClamped
12081:     EX_InstanceVariable [Fallen Rate]
12090:     EX_DoubleConst +0
12099:     EX_DoubleConst 1.0
12108:     EX_DoubleConst 1.0
12117:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_8]
12127: EX_Let
12136:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_14]
12145:   EX_CallMath SelectFloat
12154:     EX_DoubleConst +0
12163:     EX_DoubleConst 1.0
12172:     EX_InstanceVariable [Arm R Dislocated]
12182: EX_Let
12191:   EX_LocalVariable [CallFunc_GetMassScale_ReturnValue_16]
12200:   EX_Context
12201:     EX_InstanceVariable [Mesh]
12222:     EX_VirtualFunction GetMassScale
12235:       EX_NameConst upperarm_r
12249: EX_Let
12258:   EX_LocalVariable [CallFunc_Divide_DoubleDouble_B_ImplicitCast_16]
12267:   EX_PrimitiveCast
12269:     EX_LocalVariable [CallFunc_GetMassScale_ReturnValue_16]
12278: EX_Let
12287:   EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_16]
12296:   EX_CallMath Divide_DoubleDouble
12305:     EX_InstanceVariable [Mass Scale (Set in BP)]
12314:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_B_ImplicitCast_16]
12324: EX_Let
12333:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_A_ImplicitCast_16]
12342:   EX_PrimitiveCast
12344:     EX_InstanceVariable [Max Angular Force]
12353: EX_Let
12362:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_68]
12371:   EX_CallMath Multiply_DoubleDouble
12380:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_A_ImplicitCast_16]
12389:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_16]
12399: EX_Let
12408:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_A_ImplicitCast_17]
12417:   EX_PrimitiveCast
12419:     EX_InstanceVariable [Max Linear Force]
12428: EX_Let
12437:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_69]
12446:   EX_CallMath Multiply_DoubleDouble
12455:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_A_ImplicitCast_17]
12464:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_16]
12474: EX_Let
12483:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_200]
12492:   EX_CallMath Multiply_DoubleDouble
12501:     EX_InstanceVariable [Arm R Tonus]
12510:     EX_InstanceVariable [Upper Body Tonus]
12520: EX_Let
12529:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_201]
12538:   EX_CallMath Multiply_DoubleDouble
12547:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_200]
12556:     EX_InstanceVariable [R Arm Extra Tonus]
12566: EX_Let
12575:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_203]
12584:   EX_CallMath Multiply_DoubleDouble
12593:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_201]
12602:     EX_InstanceVariable [Angular Strength]
12612: EX_Let
12621:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_205]
12630:   EX_CallMath Multiply_DoubleDouble
12639:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_203]
12648:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_9]
12658: EX_Let
12667:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_207]
12676:   EX_CallMath Multiply_DoubleDouble
12685:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_205]
12694:     EX_DoubleConst 1.0
12704: EX_Let
12713:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_212]
12722:   EX_CallMath Multiply_DoubleDouble
12731:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_207]
12740:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_16]
12750: EX_Let
12759:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_213]
12768:   EX_CallMath Multiply_DoubleDouble
12777:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_212]
12786:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_14]
12796: EX_LetBool
12797:   EX_StructMemberContext [bIsLocalSimulation]
12806:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_19]
12815:   EX_False
12816: EX_Let
12825:   EX_LocalVariable [K2Node_MakeStruct_OrientationStrength_ImplicitCast_11]
12834:   EX_PrimitiveCast
12836:     EX_InstanceVariable [PA Strength LA R]
12845: EX_Let
12854:   EX_StructMemberContext [OrientationStrength]
12863:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_19]
12872:   EX_LocalVariable [K2Node_MakeStruct_OrientationStrength_ImplicitCast_11]
12881: EX_Let
12890:   EX_LocalVariable [K2Node_MakeStruct_AngularVelocityStrength_ImplicitCast_19]
12899:   EX_PrimitiveCast
12901:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_213]
12910: EX_Let
12919:   EX_StructMemberContext [AngularVelocityStrength]
12928:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_19]
12937:   EX_LocalVariable [K2Node_MakeStruct_AngularVelocityStrength_ImplicitCast_19]
12946: EX_Let
12955:   EX_StructMemberContext [PositionStrength]
12964:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_19]
12973:   EX_FloatConst +0
12978: EX_Let
12987:   EX_StructMemberContext [VelocityStrength]
12996:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_19]
13005:   EX_FloatConst +0
13010: EX_Let
13019:   EX_LocalVariable [K2Node_MakeStruct_MaxLinearForce_ImplicitCast_10]
13028:   EX_PrimitiveCast
13030:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_69]
13039: EX_Let
13048:   EX_StructMemberContext [MaxLinearForce]
13057:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_19]
13066:   EX_LocalVariable [K2Node_MakeStruct_MaxLinearForce_ImplicitCast_10]
13075: EX_Let
13084:   EX_LocalVariable [K2Node_MakeStruct_MaxAngularForce_ImplicitCast_10]
13093:   EX_PrimitiveCast
13095:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_68]
13104: EX_Let
13113:   EX_StructMemberContext [MaxAngularForce]
13122:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_19]
13131:   EX_LocalVariable [K2Node_MakeStruct_MaxAngularForce_ImplicitCast_10]
13140: EX_Context
13141:   EX_LocalVariable [Physical Animation Ref]
13162:   EX_FinalFunction ApplyPhysicalAnimationSettings
13171:     EX_NameConst lowerarm_r
13184:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_19]
13194: EX_PopExecutionFlow
```

### A5. CPA @58806–@60713: hand_r

```
58806: EX_PopExecutionFlowIfNot
58807:   EX_True
58808: EX_Let
58817:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_8]
58826:   EX_CallMath MapRangeClamped
58835:     EX_InstanceVariable [Aim Swing Speed]
58844:     EX_DoubleConst +0
58853:     EX_DoubleConst 75.0
58862:     EX_DoubleConst 1.0
58871:     EX_DoubleConst 2.0
58881: EX_Let
58890:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_9]
58899:   EX_CallMath MapRangeClamped
58908:     EX_InstanceVariable [Fallen Rate]
58917:     EX_DoubleConst +0
58926:     EX_DoubleConst 1.0
58935:     EX_DoubleConst 1.0
58944:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_8]
58954: EX_Let
58963:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_15]
58972:   EX_CallMath SelectFloat
58981:     EX_DoubleConst +0
58990:     EX_DoubleConst 1.0
58999:     EX_InstanceVariable [Arm R Dislocated]
59009: EX_Let
59018:   EX_LocalVariable [CallFunc_GetMassScale_ReturnValue_15]
59027:   EX_Context
59028:     EX_InstanceVariable [Mesh]
59049:     EX_VirtualFunction GetMassScale
59062:       EX_NameConst hand_r
59076: EX_Let
59085:   EX_LocalVariable [CallFunc_Divide_DoubleDouble_B_ImplicitCast_15]
59094:   EX_PrimitiveCast
59096:     EX_LocalVariable [CallFunc_GetMassScale_ReturnValue_15]
59105: EX_Let
59114:   EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_15]
59123:   EX_CallMath Divide_DoubleDouble
59132:     EX_InstanceVariable [Mass Scale (Set in BP)]
59141:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_B_ImplicitCast_15]
59151: EX_Let
59160:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_200]
59169:   EX_CallMath Multiply_DoubleDouble
59178:     EX_InstanceVariable [Arm R Tonus]
59187:     EX_InstanceVariable [Upper Body Tonus]
59197: EX_Let
59206:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_201]
59215:   EX_CallMath Multiply_DoubleDouble
59224:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_200]
59233:     EX_InstanceVariable [R Arm Extra Tonus]
59243: EX_Let
59252:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_202]
59261:   EX_CallMath Multiply_DoubleDouble
59270:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_201]
59279:     EX_InstanceVariable [Orientation Strength]
59289: EX_Let
59298:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_204]
59307:   EX_CallMath Multiply_DoubleDouble
59316:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_202]
59325:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_9]
59335: EX_Let
59344:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_206]
59353:   EX_CallMath Multiply_DoubleDouble
59362:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_204]
59371:     EX_DoubleConst 1.0
59381: EX_Let
59390:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_208]
59399:   EX_CallMath Multiply_DoubleDouble
59408:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_206]
59417:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_15]
59427: EX_Let
59436:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_210]
59445:   EX_CallMath Multiply_DoubleDouble
59454:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_208]
59463:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_15]
59473: EX_Let
59482:   EX_InstanceVariable [PA Strength Hand R]
59491:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_210]
59500: EX_Let
59509:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_8]
59518:   EX_CallMath MapRangeClamped
59527:     EX_InstanceVariable [Aim Swing Speed]
59536:     EX_DoubleConst +0
59545:     EX_DoubleConst 75.0
59554:     EX_DoubleConst 1.0
59563:     EX_DoubleConst 2.0
59573: EX_Let
59582:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_9]
59591:   EX_CallMath MapRangeClamped
59600:     EX_InstanceVariable [Fallen Rate]
59609:     EX_DoubleConst +0
59618:     EX_DoubleConst 1.0
59627:     EX_DoubleConst 1.0
59636:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_8]
59646: EX_Let
59655:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_14]
59664:   EX_CallMath SelectFloat
59673:     EX_DoubleConst +0
59682:     EX_DoubleConst 1.0
59691:     EX_InstanceVariable [Arm R Dislocated]
59701: EX_Let
59710:   EX_LocalVariable [CallFunc_GetMassScale_ReturnValue_15]
59719:   EX_Context
59720:     EX_InstanceVariable [Mesh]
59741:     EX_VirtualFunction GetMassScale
59754:       EX_NameConst hand_r
59768: EX_Let
59777:   EX_LocalVariable [CallFunc_Divide_DoubleDouble_B_ImplicitCast_15]
59786:   EX_PrimitiveCast
59788:     EX_LocalVariable [CallFunc_GetMassScale_ReturnValue_15]
59797: EX_Let
59806:   EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_15]
59815:   EX_CallMath Divide_DoubleDouble
59824:     EX_InstanceVariable [Mass Scale (Set in BP)]
59833:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_B_ImplicitCast_15]
59843: EX_Let
59852:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_A_ImplicitCast_14]
59861:   EX_PrimitiveCast
59863:     EX_InstanceVariable [Max Angular Force]
59872: EX_Let
59881:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_66]
59890:   EX_CallMath Multiply_DoubleDouble
59899:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_A_ImplicitCast_14]
59908:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_15]
59918: EX_Let
59927:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_A_ImplicitCast_15]
59936:   EX_PrimitiveCast
59938:     EX_InstanceVariable [Max Linear Force]
59947: EX_Let
59956:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_67]
59965:   EX_CallMath Multiply_DoubleDouble
59974:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_A_ImplicitCast_15]
59983:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_15]
59993: EX_Let
60002:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_200]
60011:   EX_CallMath Multiply_DoubleDouble
60020:     EX_InstanceVariable [Arm R Tonus]
60029:     EX_InstanceVariable [Upper Body Tonus]
60039: EX_Let
60048:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_201]
60057:   EX_CallMath Multiply_DoubleDouble
60066:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_200]
60075:     EX_InstanceVariable [R Arm Extra Tonus]
60085: EX_Let
60094:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_203]
60103:   EX_CallMath Multiply_DoubleDouble
60112:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_201]
60121:     EX_InstanceVariable [Angular Strength]
60131: EX_Let
60140:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_205]
60149:   EX_CallMath Multiply_DoubleDouble
60158:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_203]
60167:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_9]
60177: EX_Let
60186:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_207]
60195:   EX_CallMath Multiply_DoubleDouble
60204:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_205]
60213:     EX_DoubleConst 1.0
60223: EX_Let
60232:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_209]
60241:   EX_CallMath Multiply_DoubleDouble
60250:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_207]
60259:     EX_LocalVariable [CallFunc_Divide_DoubleDouble_ReturnValue_15]
60269: EX_Let
60278:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_211]
60287:   EX_CallMath Multiply_DoubleDouble
60296:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_209]
60305:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_14]
60315: EX_LetBool
60316:   EX_StructMemberContext [bIsLocalSimulation]
60325:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_18]
60334:   EX_False
60335: EX_Let
60344:   EX_LocalVariable [K2Node_MakeStruct_OrientationStrength_ImplicitCast_12]
60353:   EX_PrimitiveCast
60355:     EX_InstanceVariable [PA Strength Hand R]
60364: EX_Let
60373:   EX_StructMemberContext [OrientationStrength]
60382:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_18]
60391:   EX_LocalVariable [K2Node_MakeStruct_OrientationStrength_ImplicitCast_12]
60400: EX_Let
60409:   EX_LocalVariable [K2Node_MakeStruct_AngularVelocityStrength_ImplicitCast_18]
60418:   EX_PrimitiveCast
60420:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_211]
60429: EX_Let
60438:   EX_StructMemberContext [AngularVelocityStrength]
60447:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_18]
60456:   EX_LocalVariable [K2Node_MakeStruct_AngularVelocityStrength_ImplicitCast_18]
60465: EX_Let
60474:   EX_StructMemberContext [PositionStrength]
60483:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_18]
60492:   EX_FloatConst +0
60497: EX_Let
60506:   EX_StructMemberContext [VelocityStrength]
60515:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_18]
60524:   EX_FloatConst +0
60529: EX_Let
60538:   EX_LocalVariable [K2Node_MakeStruct_MaxLinearForce_ImplicitCast_9]
60547:   EX_PrimitiveCast
60549:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_67]
60558: EX_Let
60567:   EX_StructMemberContext [MaxLinearForce]
60576:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_18]
60585:   EX_LocalVariable [K2Node_MakeStruct_MaxLinearForce_ImplicitCast_9]
60594: EX_Let
60603:   EX_LocalVariable [K2Node_MakeStruct_MaxAngularForce_ImplicitCast_9]
60612:   EX_PrimitiveCast
60614:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_66]
60623: EX_Let
60632:   EX_StructMemberContext [MaxAngularForce]
60641:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_18]
60650:   EX_LocalVariable [K2Node_MakeStruct_MaxAngularForce_ImplicitCast_9]
60659: EX_Context
60660:   EX_LocalVariable [Physical Animation Ref]
60681:   EX_FinalFunction ApplyPhysicalAnimationSettings
60690:     EX_NameConst hand_r
60703:     EX_LocalVariable [K2Node_MakeStruct_PhysicalAnimationData_18]
60713: EX_PopExecutionFlow
```

### A6. UG @344901–@345300: R/L Arm Extra Tonus

`R Arm Extra Tonus = (R_GripType_Current == 3) ? 2 + 2·R Thrust Alpha : 1` (L the same with L_GripType_Current / L Thrust Alpha). Grip 3 is the thrust/half-sword grip, so this only boosts the arm during a grip-3 thrust; it is 1 otherwise.

```
344901: EX_Let
344910:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_189]
344919:   EX_CallMath Multiply_DoubleDouble
344928:     EX_InstanceVariable [R Thrust Alpha]
344937:     EX_DoubleConst 2.0
344947: EX_Let
344956:   EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_53]
344965:   EX_CallMath Add_DoubleDouble
344974:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_189]
344983:     EX_DoubleConst 2.0
344993: EX_LetBool
344994:   EX_LocalVariable [CallFunc_EqualEqual_ByteByte_ReturnValue_40]
345003:   EX_CallMath EqualEqual_ByteByte
345012:     EX_InstanceVariable [R_GripType_Current]
345021:     EX_ByteConst 3
345024: EX_Let
345033:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_72]
345042:   EX_CallMath SelectFloat
345051:     EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_53]
345060:     EX_DoubleConst 1.0
345069:     EX_LocalVariable [CallFunc_EqualEqual_ByteByte_ReturnValue_40]
345079: EX_Let
345088:   EX_InstanceVariable [R Arm Extra Tonus]
345097:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_72]
345106: EX_LetBool
345107:   EX_LocalVariable [CallFunc_EqualEqual_ByteByte_ReturnValue_39]
345116:   EX_CallMath EqualEqual_ByteByte
345125:     EX_InstanceVariable [L_GripType_Current]
345134:     EX_ByteConst 3
345137: EX_Let
345146:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_188]
345155:   EX_CallMath Multiply_DoubleDouble
345164:     EX_InstanceVariable [L Thrust Alpha]
345173:     EX_DoubleConst 2.0
345183: EX_Let
345192:   EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_52]
345201:   EX_CallMath Add_DoubleDouble
345210:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_188]
345219:     EX_DoubleConst 2.0
345229: EX_Let
345238:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_71]
345247:   EX_CallMath SelectFloat
345256:     EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_52]
345265:     EX_DoubleConst 1.0
345274:     EX_LocalVariable [CallFunc_EqualEqual_ByteByte_ReturnValue_39]
345284: EX_Let
345293:   EX_InstanceVariable [L Arm Extra Tonus]
```

### A7. UG @358464–@359826: Upper Body Tonus (see 2b)

```
358464: EX_Let
358473:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_105]
358482:   EX_CallMath MapRangeClamped
358491:     EX_InstanceVariable [Upper Tilt Upright]
358500:     EX_DoubleConst 30.0
358509:     EX_DoubleConst 90.0
358518:     EX_DoubleConst 0.1
358527:     EX_DoubleConst 1.0
358537: EX_Let
358546:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_61]
358555:   EX_CallMath SelectFloat
358564:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_105]
358573:     EX_DoubleConst 1.0
358582:     EX_InstanceVariable [Rest]
358592: EX_Let
358601:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_110]
358610:   EX_CallMath MapRangeClamped
358619:     EX_InstanceVariable [Aim Swing Speed]
358628:     EX_DoubleConst +0
358637:     EX_DoubleConst 75.0
358646:     EX_DoubleConst 0.5
358655:     EX_DoubleConst 1.0
358665: EX_LetBool
358666:   EX_LocalVariable [CallFunc_Not_PreBool_ReturnValue_60]
358675:   EX_CallMath Not_PreBool
358684:     EX_InstanceVariable [Combat Stance]
358694: EX_LetBool
358695:   EX_LocalVariable [CallFunc_BooleanAND_ReturnValue_45]
358704:   EX_CallMath BooleanAND
358713:     EX_InstanceVariable [Is Zombie?]
358722:     EX_LocalVariable [CallFunc_Not_PreBool_ReturnValue_60]
358732: EX_Let
358741:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_64]
358750:   EX_CallMath SelectFloat
358759:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_110]
358768:     EX_DoubleConst 1.0
358777:     EX_LocalVariable [CallFunc_BooleanAND_ReturnValue_45]
358787: EX_LetBool
358788:   EX_LocalVariable [CallFunc_Not_PreBool_ReturnValue_65]
358797:   EX_CallMath Not_PreBool
358806:     EX_InstanceVariable [Back Broken]
358816: EX_Let
358825:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_67]
358834:   EX_CallMath SelectFloat
358843:     EX_DoubleConst 1.0
358852:     EX_DoubleConst 0.5
358861:     EX_LocalVariable [CallFunc_Not_PreBool_ReturnValue_65]
358871: EX_Let
358880:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_120]
358889:   EX_CallMath MapRangeClamped
358898:     EX_InstanceVariable [Drunk]
358907:     EX_DoubleConst +0
358916:     EX_DoubleConst 5.0
358925:     EX_DoubleConst 1.0
358934:     EX_DoubleConst 0.1
358944: EX_Let
358953:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_127]
358962:   EX_CallMath MapRangeClamped
358971:     EX_InstanceVariable [Exhaustion]
358980:     EX_DoubleConst +0
358989:     EX_DoubleConst 1.0
358998:     EX_DoubleConst 1.0
359007:     EX_DoubleConst 0.5
359017: EX_Let
359026:   EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_46]
359035:   EX_CallMath Add_DoubleDouble
359044:     EX_InstanceVariable [Head Health]
359053:     EX_InstanceVariable [Consciousness]
359063: EX_Let
359072:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_128]
359081:   EX_CallMath MapRangeClamped
359090:     EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_46]
359099:     EX_DoubleConst +0
359108:     EX_DoubleConst 10.0
359117:     EX_DoubleConst +0
359126:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_120]
359136: EX_Let
359145:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_68]
359154:   EX_CallMath SelectFloat
359163:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_128]
359172:     EX_DoubleConst 1.0
359181:     EX_InstanceVariable [Fallen]
359191: EX_Let
359200:   EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_47]
359209:   EX_CallMath Add_DoubleDouble
359218:     EX_InstanceVariable [Head Health]
359227:     EX_InstanceVariable [Body Upper Health]
359237: EX_Let
359246:   EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_48]
359255:   EX_CallMath Add_DoubleDouble
359264:     EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_47]
359273:     EX_InstanceVariable [Body Lower Health]
359283: EX_Let
359292:   EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_49]
359301:   EX_CallMath Add_DoubleDouble
359310:     EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_48]
359319:     EX_InstanceVariable [All Body Tonus]
359329: EX_Let
359338:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_161]
359347:   EX_CallMath Multiply_DoubleDouble
359356:     EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_49]
359365:     EX_DoubleConst 0.0025
359375: EX_Let
359384:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_163]
359393:   EX_CallMath Multiply_DoubleDouble
359402:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_161]
359411:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_68]
359421: EX_Let
359430:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_165]
359439:   EX_CallMath Multiply_DoubleDouble
359448:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_163]
359457:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_64]
359467: EX_Let
359476:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_167]
359485:   EX_CallMath Multiply_DoubleDouble
359494:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_165]
359503:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_61]
359513: EX_Let
359522:   EX_LocalVariable [CallFunc_FClamp_ReturnValue_33]
359531:   EX_CallMath FClamp
359540:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_167]
359549:     EX_DoubleConst +0
359558:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_127]
359568: EX_Let
359577:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_169]
359586:   EX_CallMath Multiply_DoubleDouble
359595:     EX_LocalVariable [CallFunc_FClamp_ReturnValue_33]
359604:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_67]
359614: EX_Let
359623:   EX_LocalVariable [CallFunc_GetWorldDeltaSeconds_ReturnValue_45]
359632:   EX_CallMath GetWorldDeltaSeconds
359641:     EX_Self
359643: EX_LetBool
359644:   EX_LocalVariable [CallFunc_Greater_DoubleDouble_ReturnValue_143]
359653:   EX_CallMath Greater_DoubleDouble
359662:     EX_InstanceVariable [Upper Body Tonus]
359671:     EX_LocalVariable [CallFunc_FClamp_ReturnValue_33]
359681: EX_Let
359690:   EX_LocalVariable [CallFunc_FInterpTo_ReturnValue_96]
359699:   EX_CallMath FInterpTo
359708:     EX_InstanceVariable [Upper Body Tonus]
359717:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_169]
359726:     EX_LocalVariable [CallFunc_GetWorldDeltaSeconds_ReturnValue_45]
359735:     EX_DoubleConst 1.0
359745: EX_Let
359754:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_325]
359763:   EX_CallMath SelectFloat
359772:     EX_LocalVariable [CallFunc_FClamp_ReturnValue_33]
359781:     EX_LocalVariable [CallFunc_FInterpTo_ReturnValue_96]
359790:     EX_LocalVariable [CallFunc_Greater_DoubleDouble_ReturnValue_143]
359800: EX_Let
359809:   EX_InstanceVariable [Upper Body Tonus]
359818:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_325]
```

### A8. UG @359827–@362360: Arm R Tonus and Arm L Tonus (see 2b)

```
359827: EX_Let
359836:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_104]
359845:   EX_CallMath MapRangeClamped
359854:     EX_InstanceVariable [Exhaustion]
359863:     EX_DoubleConst +0
359872:     EX_DoubleConst 1.0
359881:     EX_DoubleConst 1.0
359890:     EX_DoubleConst 0.25
359900: EX_LetBool
359901:   EX_LocalVariable [CallFunc_Not_PreBool_ReturnValue_61]
359910:   EX_CallMath Not_PreBool
359919:     EX_InstanceVariable [Combat Stance]
359929: EX_LetBool
359930:   EX_LocalVariable [CallFunc_BooleanAND_ReturnValue_46]
359939:   EX_CallMath BooleanAND
359948:     EX_InstanceVariable [Is Zombie?]
359957:     EX_LocalVariable [CallFunc_Not_PreBool_ReturnValue_61]
359967: EX_Let
359976:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_65]
359985:   EX_CallMath SelectFloat
359994:     EX_InstanceVariable [Fallen Rate]
360003:     EX_DoubleConst 1.0
360012:     EX_LocalVariable [CallFunc_BooleanAND_ReturnValue_46]
360022: EX_Let
360031:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_117]
360040:   EX_CallMath MapRangeClamped
360049:     EX_InstanceVariable [Drunk]
360058:     EX_DoubleConst +0
360067:     EX_DoubleConst 3.0
360076:     EX_DoubleConst 1.0
360085:     EX_DoubleConst 0.25
360095: EX_Let
360104:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_120]
360113:   EX_CallMath MapRangeClamped
360122:     EX_InstanceVariable [Drunk]
360131:     EX_DoubleConst +0
360140:     EX_DoubleConst 5.0
360149:     EX_DoubleConst 1.0
360158:     EX_DoubleConst 0.1
360168: EX_Let
360177:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_122]
360186:   EX_CallMath MapRangeClamped
360195:     EX_InstanceVariable [Lawnmower Rate New]
360204:     EX_DoubleConst +0
360213:     EX_DoubleConst 1.0
360222:     EX_DoubleConst 1.0
360231:     EX_DoubleConst +0
360241: EX_LetBool
360242:   EX_LocalVariable [CallFunc_BooleanOR_ReturnValue_68]
360251:   EX_CallMath BooleanOR
360260:     EX_InstanceVariable [Arm R Broken]
360269:     EX_InstanceVariable [Arm R Dislocated]
360279: EX_LetBool
360280:   EX_LocalVariable [CallFunc_Not_PreBool_ReturnValue_69]
360289:   EX_CallMath Not_PreBool
360298:     EX_LocalVariable [CallFunc_BooleanOR_ReturnValue_68]
360308: EX_Let
360317:   EX_LocalVariable [CallFunc_Conv_BoolToDouble_ReturnValue_14]
360326:   EX_CallMath Conv_BoolToDouble
360335:     EX_LocalVariable [CallFunc_Not_PreBool_ReturnValue_69]
360345: EX_Let
360354:   EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_46]
360363:   EX_CallMath Add_DoubleDouble
360372:     EX_InstanceVariable [Head Health]
360381:     EX_InstanceVariable [Consciousness]
360391: EX_Let
360400:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_128]
360409:   EX_CallMath MapRangeClamped
360418:     EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_46]
360427:     EX_DoubleConst +0
360436:     EX_DoubleConst 10.0
360445:     EX_DoubleConst +0
360454:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_120]
360464: EX_Let
360473:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_68]
360482:   EX_CallMath SelectFloat
360491:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_128]
360500:     EX_DoubleConst 1.0
360509:     EX_InstanceVariable [Fallen]
360519: EX_Let
360528:   EX_LocalVariable [CallFunc_FClamp_ReturnValue_31]
360537:   EX_CallMath FClamp
360546:     EX_InstanceVariable [Arm_R Health]
360555:     EX_DoubleConst 10.0
360564:     EX_DoubleConst 100.0
360574: EX_Let
360583:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_159]
360592:   EX_CallMath Multiply_DoubleDouble
360601:     EX_LocalVariable [CallFunc_FClamp_ReturnValue_31]
360610:     EX_DoubleConst 0.01
360620: EX_Let
360629:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_160]
360638:   EX_CallMath Multiply_DoubleDouble
360647:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_159]
360656:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_68]
360666: EX_Let
360675:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_162]
360684:   EX_CallMath Multiply_DoubleDouble
360693:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_160]
360702:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_122]
360712: EX_Let
360721:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_164]
360730:   EX_CallMath Multiply_DoubleDouble
360739:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_162]
360748:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_117]
360758: EX_Let
360767:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_166]
360776:   EX_CallMath Multiply_DoubleDouble
360785:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_164]
360794:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_65]
360804: EX_Let
360813:   EX_LocalVariable [CallFunc_FClamp_ReturnValue_32]
360822:   EX_CallMath FClamp
360831:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_166]
360840:     EX_DoubleConst +0
360849:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_104]
360859: EX_Let
360868:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_168]
360877:   EX_CallMath Multiply_DoubleDouble
360886:     EX_LocalVariable [CallFunc_FClamp_ReturnValue_32]
360895:     EX_LocalVariable [CallFunc_Conv_BoolToDouble_ReturnValue_14]
360905: EX_Let
360914:   EX_LocalVariable [CallFunc_GetWorldDeltaSeconds_ReturnValue_44]
360923:   EX_CallMath GetWorldDeltaSeconds
360932:     EX_Self
360934: EX_LetBool
360935:   EX_LocalVariable [CallFunc_Greater_DoubleDouble_ReturnValue_144]
360944:   EX_CallMath Greater_DoubleDouble
360953:     EX_InstanceVariable [Arm R Tonus]
360962:     EX_LocalVariable [CallFunc_FClamp_ReturnValue_32]
360972: EX_Let
360981:   EX_LocalVariable [CallFunc_FInterpTo_ReturnValue_97]
360990:   EX_CallMath FInterpTo
360999:     EX_InstanceVariable [Arm R Tonus]
361008:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_168]
361017:     EX_LocalVariable [CallFunc_GetWorldDeltaSeconds_ReturnValue_44]
361026:     EX_DoubleConst 1.0
361036: EX_Let
361045:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_326]
361054:   EX_CallMath SelectFloat
361063:     EX_LocalVariable [CallFunc_FClamp_ReturnValue_32]
361072:     EX_LocalVariable [CallFunc_FInterpTo_ReturnValue_97]
361081:     EX_LocalVariable [CallFunc_Greater_DoubleDouble_ReturnValue_144]
361091: EX_Let
361100:   EX_InstanceVariable [Arm R Tonus]
361109:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_326]
361118: EX_Let
361127:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_103]
361136:   EX_CallMath MapRangeClamped
361145:     EX_InstanceVariable [Exhaustion]
361154:     EX_DoubleConst +0
361163:     EX_DoubleConst 1.0
361172:     EX_DoubleConst 1.0
361181:     EX_DoubleConst 0.25
361191: EX_LetBool
361192:   EX_LocalVariable [CallFunc_Not_PreBool_ReturnValue_62]
361201:   EX_CallMath Not_PreBool
361210:     EX_InstanceVariable [Combat Stance]
361220: EX_LetBool
361221:   EX_LocalVariable [CallFunc_BooleanAND_ReturnValue_47]
361230:   EX_CallMath BooleanAND
361239:     EX_InstanceVariable [Is Zombie?]
361248:     EX_LocalVariable [CallFunc_Not_PreBool_ReturnValue_62]
361258: EX_Let
361267:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_66]
361276:   EX_CallMath SelectFloat
361285:     EX_InstanceVariable [Fallen Rate]
361294:     EX_DoubleConst 1.0
361303:     EX_LocalVariable [CallFunc_BooleanAND_ReturnValue_47]
361313: EX_Let
361322:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_116]
361331:   EX_CallMath MapRangeClamped
361340:     EX_InstanceVariable [Drunk]
361349:     EX_DoubleConst +0
361358:     EX_DoubleConst 3.0
361367:     EX_DoubleConst 1.0
361376:     EX_DoubleConst 0.25
361386: EX_Let
361395:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_120]
361404:   EX_CallMath MapRangeClamped
361413:     EX_InstanceVariable [Drunk]
361422:     EX_DoubleConst +0
361431:     EX_DoubleConst 5.0
361440:     EX_DoubleConst 1.0
361449:     EX_DoubleConst 0.1
361459: EX_Let
361468:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_121]
361477:   EX_CallMath MapRangeClamped
361486:     EX_InstanceVariable [Lawnmower Rate New]
361495:     EX_DoubleConst +0
361504:     EX_DoubleConst 1.0
361513:     EX_DoubleConst 1.0
361522:     EX_DoubleConst +0
361532: EX_LetBool
361533:   EX_LocalVariable [CallFunc_Not_PreBool_ReturnValue_66]
361542:   EX_CallMath Not_PreBool
361551:     EX_InstanceVariable [Arm L Broken]
361561: EX_Let
361570:   EX_LocalVariable [CallFunc_Conv_BoolToDouble_ReturnValue_9]
361579:   EX_CallMath Conv_BoolToDouble
361588:     EX_LocalVariable [CallFunc_Not_PreBool_ReturnValue_66]
361598: EX_Let
361607:   EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_46]
361616:   EX_CallMath Add_DoubleDouble
361625:     EX_InstanceVariable [Head Health]
361634:     EX_InstanceVariable [Consciousness]
361644: EX_Let
361653:   EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_128]
361662:   EX_CallMath MapRangeClamped
361671:     EX_LocalVariable [CallFunc_Add_DoubleDouble_ReturnValue_46]
361680:     EX_DoubleConst +0
361689:     EX_DoubleConst 10.0
361698:     EX_DoubleConst +0
361707:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_120]
361717: EX_Let
361726:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_68]
361735:   EX_CallMath SelectFloat
361744:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_128]
361753:     EX_DoubleConst 1.0
361762:     EX_InstanceVariable [Fallen]
361772: EX_Let
361781:   EX_LocalVariable [CallFunc_FClamp_ReturnValue_34]
361790:   EX_CallMath FClamp
361799:     EX_InstanceVariable [Arm_L Health]
361808:     EX_DoubleConst 10.0
361817:     EX_DoubleConst 100.0
361827: EX_Let
361836:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_170]
361845:   EX_CallMath Multiply_DoubleDouble
361854:     EX_LocalVariable [CallFunc_FClamp_ReturnValue_34]
361863:     EX_DoubleConst 0.01
361873: EX_Let
361882:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_171]
361891:   EX_CallMath Multiply_DoubleDouble
361900:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_170]
361909:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_68]
361919: EX_Let
361928:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_172]
361937:   EX_CallMath Multiply_DoubleDouble
361946:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_171]
361955:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_121]
361965: EX_Let
361974:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_174]
361983:   EX_CallMath Multiply_DoubleDouble
361992:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_172]
362001:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_116]
362011: EX_Let
362020:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_176]
362029:   EX_CallMath Multiply_DoubleDouble
362038:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_174]
362047:     EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_66]
362057: EX_Let
362066:   EX_LocalVariable [CallFunc_FClamp_ReturnValue_36]
362075:   EX_CallMath FClamp
362084:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_176]
362093:     EX_DoubleConst +0
362102:     EX_LocalVariable [CallFunc_MapRangeClamped_ReturnValue_103]
362112: EX_Let
362121:   EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_179]
362130:   EX_CallMath Multiply_DoubleDouble
362139:     EX_LocalVariable [CallFunc_FClamp_ReturnValue_36]
362148:     EX_LocalVariable [CallFunc_Conv_BoolToDouble_ReturnValue_9]
362158: EX_Let
362167:   EX_LocalVariable [CallFunc_GetWorldDeltaSeconds_ReturnValue_43]
362176:   EX_CallMath GetWorldDeltaSeconds
362185:     EX_Self
362187: EX_Let
362196:   EX_LocalVariable [CallFunc_FInterpTo_ReturnValue_98]
362205:   EX_CallMath FInterpTo
362214:     EX_InstanceVariable [Arm L Tonus]
362223:     EX_LocalVariable [CallFunc_Multiply_DoubleDouble_ReturnValue_179]
362232:     EX_LocalVariable [CallFunc_GetWorldDeltaSeconds_ReturnValue_43]
362241:     EX_DoubleConst 1.0
362251: EX_LetBool
362252:   EX_LocalVariable [CallFunc_Greater_DoubleDouble_ReturnValue_145]
362261:   EX_CallMath Greater_DoubleDouble
362270:     EX_InstanceVariable [Arm L Tonus]
362279:     EX_LocalVariable [CallFunc_FInterpTo_ReturnValue_98]
362289: EX_Let
362298:   EX_LocalVariable [CallFunc_SelectFloat_ReturnValue_329]
362307:   EX_CallMath SelectFloat
362316:     EX_LocalVariable [CallFunc_FClamp_ReturnValue_36]
362325:     EX_LocalVariable [CallFunc_FInterpTo_ReturnValue_98]
362334:     EX_LocalVariable [CallFunc_Greater_DoubleDouble_ReturnValue_145]
362344: EX_Let
362353:   EX_InstanceVariable [Arm L Tonus]
```
