# Stamina, round 6 (Dec 14): analysis only (no test games, no install)

Inputs: round 4's flat logs (r4a), round 5's VR logs (r5his, r5r3a), compare_replay.py at the pghcej tip (cc45acf4, with
--inertia), and the game's own blueprint listing. Private notes with the listing lines: HSVR-Private\stamina-cost-dec14\r6\.

## 1. Where flat giga's cost comes from: the LEFT hand

Mean / p90 over the traced stretch of every trace variable (flat, r4a; variables that are 0 everywhere are left out: Shoulders
Swing, R Thrust Alpha, Times Pressed R, Walk Shoulder Swing, R/L Fisting Rate, Thrust R/L, Dodge, 2H rates, Liver Pain, R_Thrusting;
R Down = 1 everywhere):

| variable | giga waggle | giga sweep | med arming waggle | med arming sweep | min arming waggle | min arming sweep | med mace waggle | med mace sweep |
|---|---|---|---|---|---|---|---|---|
| Stamina Burn | **77 / 114** | **38 / 79** | 30 / 71 | 13 / 39 | 20 / 46 | 9 / 32 | 60 / 132 | 21 / 57 |
| Stamina Burn Swing R | 15 / 38 | 3.4 / 1.7 | 27 / 66 | 11 / 39 | 23 / 54 | 11 / 44 | 78 / 180 | 23 / 59 |
| **Stamina Burn Swing L** | **102 / 143** | **53 / 109** | 18 / 50 | 8.2 / 22 | 6.4 / 18 | 2.9 / 11 | 13 / 38 | 8.0 / 25 |
| R Hand Stamina Burn Rate | 3.4 / 14 | 2.1 / 11 | 15 / 30 | 9.7 / 26 | 16 / 32 | 8.7 / 27 | 26 / 55 | 27 / 48 |
| **L Hand Stamina Burn Rate** | **109 / 141** | **110 / 133** | 21 / 56 | 21 / 52 | 7.2 / 20 | 7.0 / 24 | 16 / 46 | 20 / 50 |
| jointL lin (raw) | **1060 / 1250** | **1020 / 1110** | 95 / 192 | 79 / 159 | 58 / 110 | 44 / 98 | 74 / 165 | 80 / 161 |
| jointL ang (raw) | **26300 / 34100** | **26400 / 32100** | 2230 / 5430 | 2120 / 5010 | 948 / 1890 | 943 / 2330 | 1690 / 4480 | 2130 / 4830 |
| jointR lin (raw) | 136 / 283 | 91 / 208 | 108 / 167 | 68 / 162 | 135 / 166 | 60 / 126 | 80 / 150 | 125 / 262 |
| jointR ang (raw) | 1580 / 3540 | 1150 / 2440 | 1600 / 2890 | 1160 / 2490 | 1630 / 3010 | 1130 / 2550 | 2610 / 5420 | 2630 / 4590 |
| Lawnmower Rate | 0.45 / 1.0 | 0.03 / 0.14 | 0.08 / 0.19 | 0.02 / 0.09 | 0.06 / 0.17 | 0.02 / 0.09 | 0.28 / 0.85 | 0.02 / 0.09 |
| Stamina Burn Lower Body | 0.33 / 0.53 | 0.36 / 0.57 | 0.30 / 0.52 | 0.26 / 0.43 | 0.29 / 0.45 | 0.29 / 0.46 | 0.27 / 0.42 | 0.28 / 0.48 |
| Aim Swing Speed | 65 / 75 | 43 / 75 | 63 / 75 | 41 / 75 | 62 / 75 | 41 / 75 | 65 / 75 | 41 / 75 |
| Swing Velocity proxy | 68 / 75 | 52 / 75 | 66 / 75 | 50 / 75 | 65 / 75 | 50 / 75 | 67 / 75 | 51 / 75 |
| Swing Direction SlowDown (Inertia) | 0.68 / 0.98 | 0.84 / 1 | 0.70 / 0.98 | 0.85 / 1 | 0.71 / 0.99 | 0.85 / 1 | 0.69 / 0.98 | 0.85 / 1 |
| Swing Direction Change Rate | 0.39 / 1.39 | 0.19 / 0.59 | 0.38 / 1.35 | 0.18 / 0.57 | 0.37 / 1.32 | 0.18 / 0.57 | 0.38 / 1.39 | 0.18 / 0.58 |
| Muscle Rate | 2 | 2 | 0 | 0 | -1 | -1 | 0 | 0 |
| Fat Rate | 0.0004 | 0.0005 | 0.0006 | 0.0006 | 0.0006 | 0.0007 | 0.0006 | 0.0006 |
| Stamina (bar) | 29 / 100 | 60 / 100 | 70 / 100 | 99 / 100 | 95 / 100 | 100 / 100 | 43 / 100 | 90 / 100 |

**The term is Stamina Burn Swing L: the EMPTY left hand.** On giga the game's left-hand joint carries 1000+ raw force and
26000+ raw torque the whole time (10-28x the other characters), with nothing in that hand. The game's left-hand burn rate comes
out ~110, and Swing L is 53-102 against Swing R's 3-15. Lower Body (0.3) and Dodge (0) play no part.

What feeds it (game listing, plain words):
- **L Hand Stamina Burn Rate** = (size of the left-hand joint's force + size of its torque, raw) × a grip factor × a muscle
  factor × a wrist-twist factor, zeroed below 10. With nothing in the hand the grip factor is 0.01 (with a weapon it's the
  gauntlets' rigidity, scaled by how hard the fist is clenched). The muscle factor maps Muscle Rate 0..3 onto 1..0.1 (giga's 2 →
  0.4). So giga: (~1060 + ~26300) × 0.01 × 0.4 ≈ 109. That matches.
- **Stamina Burn Swing L** = (L Hand Stamina Burn Rate + 0.2 × (left arm's armour weight + 5 if the right hand holds nothing)) ×
  a swing-speed factor (Aim Swing Speed 35..70 → 10..85) × 0.0125 × a "lawnmower" factor (1..500 on a second lawnmower variable,
  not in the trace) × a direction-change factor. The right side is built the same way from the right-hand joint.
- **Lawnmower Rate** climbs when Aim Swing Speed is high while the aim vector is short, and falls otherwise (giga waggle 0.45 mean,
  others 0.02-0.28).

Why giga's empty left hand pulls so hard isn't in these logs. It is the giga body's own left-arm joint (a heavy arm hanging on
its hand constraint, or a stance pose fighting it). The trace's jointL is that joint. In VR the mod drives the left arm itself,
so this cost doesn't arise there. **So flat giga's 0-left result is a left-arm cost, not a weapon cost**, and VR giga shouldn't be
tuned to it.

## 2. Physics check: which side's hold torque matches what the weapon's motion needs?

compare_replay.py --inertia (arming 0.0445, mace1h 0.1018 kg m²), 0.5-4.5 s. ang_nm = the joint's torque in N m; ia_nm = I × the
weapon's angular acceleration. The weapon's weight about the grip adds about 1.4 N m (arming: 1.56 kg × 9.81 × 0.093 m) or 7.0 N m
(mace: 1.68 × 9.81 × 0.428). "Need" below = ia_nm + that weight torque (an upper bound: the two don't always add in the same
direction).

| cell | flat ang_nm | flat ia_nm | flat need | flat / need | VR his ang_nm | VR his ia_nm | VR his need | his / need | VR r3a ang_nm / need |
|---|---|---|---|---|---|---|---|---|---|
| med mace waggle | 58.1 | 30.4 | 37.4 | **1.55** | 18.2 | 21.3 | 28.3 | **0.64** | 17.2 / 26.1 = 0.66 |
| med mace sweep | 59.6 | 25.3 | 32.3 | **1.85** | 16.9 | 16.0 | 23.0 | **0.73** | 16.6 / 26.2 = 0.63 |
| med arming waggle | 36.4 | 24.0 | 25.4 | 1.43 | 14.3 | 12.5 | 13.9 | 1.03 | 21.4 / 17.0 = 1.26 |
| med arming sweep | 26.3 | 12.7 | 14.1 | 1.87 | 13.2 | 9.3 | 10.7 | 1.23 | 13.9 / 10.4 = 1.34 |
| min arming waggle | 37.6 | 29.8 | 31.2 | 1.21 | 10.7 | 8.2 | 9.6 | 1.11 | 13.2 / 14.3 = 0.92 |
| min arming sweep | 25.8 | 13.2 | 14.6 | 1.77 | 11.5 | 7.5 | 8.9 | 1.29 | 11.2 / 9.7 = 1.15 |
| giga arming waggle | 34.5 | 22.2 | 23.6 | 1.46 | 24.9 | 16.5 | 17.9 | 1.39 | 24.8 / 17.6 = 1.41 |
| giga arming sweep | 25.6 | 13.2 | 14.6 | 1.75 | 31.0 | 14.4 | 15.8 | 1.96 | 31.3 / 16.3 = 1.92 |

p90s show the same: flat ang_nm p90 104-120 on the mace against ia_nm p90 57-60; VR 24-25 against 29-34.

- **Flat carries 1.2-1.9x what the weapon's motion needs** on every cell (2x on I × α alone). The extra is the reversal spikes
  of round 5. The flat joint is rigid (see 3), so each sharp reversal is one big impulse, beyond what the weapon's own
  inertia and weight ask for. That extra goes straight into the flat hand burn.
- **VR carries about what the motion needs on the arming swords** (1.0-1.3x; giga 1.4-2.0x). **On the mace it carries less
  (0.64-0.73x of the bound)**, though still about I × α alone (0.85-1.05x). The mace's weight torque (7 N m) is the part it
  comes short on. That fits the arm cap and the drive's turn cap holding the mace's hold torque at ~15-25 N m.
- So VR's hold torque is the physical one. Flat's hand-joint torque, which the game's burn reads, is inflated by its rigid
  joint, more so on the sweeps (1.75-1.87x) than the waggles (1.2-1.55x).

Weapon angular acceleration: VR reaches 0.28-0.76x flat's α (giga sweep 1.1x), so VR's weapon also reverses more gently. Part of
the ia_nm gap is motion, not joint.

## 3. How the flat game holds a weapon, and how the mod does

**Flat (the game's right-hand weapon set-up):**
- The weapon is first moved so its grip point (the weapon's "default right-hand grip" point) sits on the hand. Then a physics
  constraint is added from a template, attached to the character mesh at the weapon socket on the right hand (or the hammer or
  shield socket), and joins the weapon's root body (no bone) to the hand bone (or the forearm bone for some grips).
- All three angular axes are **locked** (no angular drive): the weapon can't turn in the hand at all. Linear: Y and Z locked;
  X is set "limited" to the distance between the weapon's origin and its placed location (0 when the grip is the weapon's
  default), so for a normal grip it's locked too. The template's linear drives have zero stiffness and damping, so they do
  nothing. Collision between the joined bodies is off, mass conditioning off. No projection setting, and no
  SetConstraintReferenceFrame/Position call: the frames come from the constraint's placement at the socket.
- So the flat joint is **rigid at the hand socket**, which is the weapon's grip point. Every torque the swing needs goes
  through it as a constraint impulse, including the instant reversal impulses.

**VR (the mod's hold joint):**
- Joins a small kinematic sphere (the controller's target) to the weapon's base body. It is placed at the point where the hand
  holds the weapon ("made_at", in the weapon's frame) with its X axis along the handle.
- All six axes **free**, moved by drives: three linear position+velocity drives and a SLERP orientation drive, with stiffness,
  damping and maximum force/torque from the flat-arm model (capped by the arm cap and the turn cap).
- So the VR joint is a **soft, capped spring** at the hand's point on the handle.

**Same point?** Both pivots sit at the hand's grip point on the handle: flat at the hand socket the weapon's grip point is placed
on, VR at made_at. Round 4 logged the replayed weapon sitting within ~2 cm of the grip (e.g. -1.8, -1.7, -0.3 cm). So both
GetConstraintForce torques are about (nearly) the same point on the weapon. The difference is the joint type: rigid against
driven and capped. It isn't where they are measured.

## What this means for the rework

1. Flat giga's large cost is its empty left arm, not the weapon. Drop "giga 100 / giga empties" as a weapon target.
2. The flat game's hand burn reads a rigid joint's impulses, which run 1.2-1.9x what the weapon's motion needs and come in
   spikes at reversals. The VR hold reads close to the physical need. To match flat cost, VR has to add the reversal part
   itself (from the weapon's angular acceleration / direction change), not scale its torque.
3. On the mace, VR's hold carries less than the weapon's weight plus motion need, so the cap is holding it back.
