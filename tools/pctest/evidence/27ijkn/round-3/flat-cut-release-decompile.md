# What can call `Release All Jammed Bones` in a flat side cut or after the Thrust key is released

Source: `C:\Users\matth\Documents\Codex\HalfSwordDecomp\decompiled\functions\...` (Kismet bytecode).
Short names: **WB** = Willie_BP, **MW** = ModularWeaponBP, **CWS** = Constraint_Weapon_Stuck_BP, **RAJB** = `Release All Jammed Bones`.

- `@N` is an offset in that asset's `ExecuteUbergraph_*`, unless a function is named.
- I re-sorted each ubergraph by offset.
- I also built a control-flow graph from the sorted listing and searched it both ways:
  - forward from every input-event entry;
  - backward from every RAJB site.
- Edges in that graph: jump, jump-if-not plus its fall-through, push, fall-through after `PopExecutionFlowIfNot`, and latent `SkipOffsetConst`.
- The listing's own block "Successors" are not complete: they leave out the fall-through after `PopExecutionFlowIfNot`. That is why the round-2 report could not find the entries for the `Impaled By` loops.
- Every WB offset cited here is below 774856 (the reliable part of the WB listing), except the Break-limb stubs in 2.5, which are marked.
- Key bindings come from `extracted\HalfswordUE5\Config\DefaultInput.ini`:
  - `Right Guard Axis` = **LeftMouseButton** / Gamepad_RightTrigger
  - `Left Guard Axis` = **RightMouseButton** / Gamepad_LeftTrigger
  - `Thrust` action = **LeftAlt**
  - `Thrust Gamepad` = Gamepad_RightThumbstick

## Summary

- **The full RAJB caller list is short.**
  - MW never calls RAJB itself.
  - CWS calls it once: @18334, 0.1 s after the stuck limb is dismembered.
  - WB calls it at:
    - @131812: Thrust R
    - @129948: Thrust L
    - @132178: Event Reverse Grip
    - @757131 / @757251: AI Unstuck
    - five `Impaled By` loops, on the victim, Skeletron only
    - `Assign R/L Weapon Slot` @181, from Sheath Start
  - **`GGAGA` has one caller:** CWS @19739, the cleanup that runs on every release.
  - No other asset in `decompiled\` calls either one.
- **Mouse movement cannot reach RAJB.** A forward search from `InpAxisEvt_Turn Right _ Left Mouse` (769318) and `Look Up _ Down Mouse` (769106) reaches no RAJB site, no `Thrust R/L` call and no `Event Reverse Grip` call.
- **The Thrust key (LeftAlt) cannot reach RAJB either, on press or on release.**
  - Released = @240223; Pressed = @240615.
  - Neither path calls anything. Their only latent actions are the 0.2 s `Alt Thrust Key Down (temp)` timers (134888/134921), and those call nothing either.
  - Thrust **release** does one relevant thing: it sets `Alt Key Down (cont) = False` in both the Classic and non-Classic branches. That **unblocks** LMB press counting (next bullet).
- **The only player chain that a plain LMB side cut can start is the "double-tap = thrust" counter on `Right Guard Axis`.** All three steps must happen:
  1. Each rising edge (axis goes from < 0.5 to ≥ 0.5, DoOnce gate) runs `Alt Thrusting = Alt Key Down (cont)`. Then, if `NOR(Alt Thrusting, Thrust Alt Gamepad)`, it does `Times Pressed R++`.
  2. `Times Pressed R` is reset 0.5 s after the **last** counted edge (RetriggerableDelay).
  3. On the edge where the count reaches ≥ 2, the game calls **`Thrust R`**. That starts `RetriggerableDelay 0.1`, then **RAJB if `Weapon R.Stuck Constraints Array` is not empty at that moment**.
  - So a blade that sticks *during* those 0.1 s is pulled out right away. That fits the "freed after 0.09 s" case.
- **What follows for the flat test:** for this chain to fire with LMB "held", the game must have seen **at least 2 rising edges of `Right Guard Axis` within 0.5 s**, with LeftAlt not held at those edges.
  - A truly constant axis value ≥ 0.5 gives one edge only.
  - My guess, **not verified**: the harness's axis injection and the engine's own per-frame `InpAxisEvt_Right Guard Axis` call (value 0 when LMB is not physically down) take turns. Each 0→1 step would then count as a press.
  - This also explains the release case. While LeftAlt is held the count is blocked. After release the next two edges call `Thrust R`, and 0.1 s later RAJB runs: about 0.1 s plus 2-4 frames, which matches the measured ~0.16 s.
- **Another candidate that needs no input at all:** CWS dismemberment.
  - CWS tick → `Dismemberment Check` → `Call Dismember` (45062) → `Dismember Function Initiate` → `Delay 0.1` → `My Weapon.RAJB` (@18334).
  - A side cut that sticks and then severs the stuck limb releases about 0.1 s later. This **does not** show up in an `ExecuteUbergraph_Willie_BP` log. It shows up as `ExecuteUbergraph_Constraint_Weapon_Stuck_BP` EntryPoint **18312**.
- **The other WB paths are unlikely in this test, but log them anyway:**
  - `Event Reverse Grip` from tick needs `R Alt Grip && R Reverse Grip Vertical && R_GripType_Alternative == 15`.
  - The RMB release + Mordhau path.
  - The victim-side `Impaled By` loops are reached only from the Skeletron dislocation events.
- **Entry offsets to log (WB):**

  | Entry | Event |
  |---|---|
  | 758875 | LMB axis, every frame |
  | 768308 | Thrust R stub, called nested from 758875 |
  | **131552** | latent resume, then RAJB R |
  | 758789 | RMB axis |
  | 764537 | Thrust L |
  | **129688** | latent resume, then RAJB L |
  | **749507** | Event Reverse Grip, then RAJB R in the same call or via 134833 → **132145** |
  | 757276 | AI Unstuck |
  | 759372 / 759357 | Sheath Start |
  | 697387 / 698957 / 700527 / 702177 / 703404 | Dislocate (victim) |

  Full table in section 4.

---

## 1. Every call to RAJB and GGAGA

grep of `decompiled\` (functions, bytecode, json, names) for `Release All Jammed Bones|GGAGA`. Only MW, CWS and WB contain them. `decompiled-abyss` and `decompiled-traps` have none.

### 1.1 Definitions (MW)

```
Release All Jammed Bones.txt:  9: EX_IntConst 79500          (stub → UG 79500)
79500: EX_Jump 77149
77149: Let Temp_int_Loop_Counter_Variable_11 = 0 ; 77172: EX_Jump 76593   (for each [Stuck Constraints Array])
76938:     EX_LocalVirtualFunction Release Constraint             (on each valid CWS)
77049:     EX_FinalFunction ... KismetArrayLibrary->Array_Clear    ([Stuck Constraints Array])
77068: EX_LocalVirtualFunction Temporary Disable Damage

GGAGA.txt:  9: EX_IntConst 79495
79495: EX_Jump 79479
79479: EX_LetBool [Stuck In Body] = EX_False ; 79490: EX_Jump 79435   (then the 2-frame Last Parent constraint, see round-2 §2.3)
```

MW has **no** internal caller of either one.

### 1.2 Call sites

| # | Asset | Offset | Call | Reached from (entry) |
|---|---|---|---|---|
| 1 | CWS | @19739 | `My Weapon.GGAGA` | the release cleanup @19077. Reached from `ReceiveTick` 25360 (keep test fails @26093), from `Release Constraint` 42704, and from `ReceiveDestroyed` 45073 |
| 2 | CWS | @18334 | `My Weapon.Release All Jammed Bones` | `Call Dismember` 45062 → … → `Delay 0.1` @24427 → **latent 18312** |
| 3 | WB | @131812 | `Weapon R.RAJB` | `Thrust R` 768308 → `RetriggerableDelay 0.1` → **latent 131552** |
| 4 | WB | @129948 | `Weapon L.RAJB` | `Thrust L` 764537 → `RetriggerableDelay 0.1` → **latent 129688** |
| 5 | WB | @132178 | `Weapon R.RAJB` | `Event Reverse Grip` 749507 (direct via 239752 → 132156, or via `Delay 0` ×2 → **latent 132145**) |
| 6 | WB | @757131 | `Weapon R.RAJB` | `AI  Unstuck Jammed Weapons` 757276 |
| 7 | WB | @757251 | `Weapon L.RAJB` | `AI  Unstuck Jammed Weapons` 757276 |
| 8 | WB | @245866 | `ImpaledBy[i].RAJB` | `Event Dislocate Arm L` 697387 |
| 9 | WB | @259696 | `ImpaledBy[i].RAJB` | `Event Dislocate Leg R` 702177 |
| 10 | WB | @270326 | `ImpaledBy[i].RAJB` | `Event Dislocate Leg L` 700527 |
| 11 | WB | @279537 | `ImpaledBy[i].RAJB` | `Event Dislocate Arm R` 698957 |
| 12 | WB | @280686 | `ImpaledBy[i].RAJB` | `Event DIslocate Neck` 703404 |
| 13 | WB fn `Assign R Weapon Slot` | @181 | `Weapon R.RAJB` | called at WB @102713 ← `R Hand Sheath Start` 759372 |
| 14 | WB fn `Assign L Weapon Slot` | @181 | `Weapon L.RAJB` | called at WB @101893 ← `L Hand Sheath Start` 759357 |

Indirect callers from other assets:
- `AI_BP` calls the AI pawn's `Thrust R` (AI_BP UG @48897), `Thrust L` (@48754) and `Event Reverse Grip` (@163037).
- Those calls release the **AI's own** weapons through rows 3-5.
- If your log hooks RAJB on every MW, filter by owner.

---

## 2. Each WB chain, walked back to its entry

### 2.1 Thrust R (@131812): LMB double-tap

**Entry: `InpAxisEvt_Right Guard Axis_K2Node_InputAxisEvent_6`, UG 758875.** It runs every frame with the summed axis value.

```
758875: EX_Let  [CallFunc_GreaterEqual_DoubleDouble_A_ImplicitCast_5] = EX_PrimitiveCast 4 ([K2Node_InputAxisEvent_AxisValue_8])
758914:     GreaterEqual_DoubleDouble(.., 0.5)
758942: EX_JumpIfNot 718192            (< 0.5 → release-edge path)
758956: EX_Jump 714038                 (≥ 0.5 → press-edge path)
```

Press edge (a DoOnce: `Temp_bool_IsClosed_Variable_36`, initialised by `Has_Been_Initd_35`):

```
714038: EX_PushExecutionFlow 714074
714043: EX_JumpIfNot 714058   [Temp_bool_Has_Been_Initd_Variable_35]  (first time: 714058 set Initd, Jump 714024 → Pop)
714074: EX_JumpIfNot 714089   [Temp_bool_IsClosed_Variable_36]
714088: EX_PopExecutionFlow                                         (already closed → nothing this frame)
714089: EX_LetBool [Temp_bool_IsClosed_Variable_36] = EX_True
714100: EX_PushExecutionFlow 716253                                 (re-opens the release-edge DoOnce _37)
714105: EX_JumpIfNot 714443   [Dropping R]   (714148 IsValid(Weapon R) → Set Up Right Hand Weapon; not relevant)
714443: EX_LetBool [R Down] = True
714454: EX_LetBool [Last Pressed RMB] = True
714465: EX_LetBool [R Hand Active] = True
714476: EX_LetBool [Alt Thrusting] = [Alt Key Down (cont)]
714495: EX_LetBool [Alt Thrust Classic Pending] = False
714516: BooleanNOR([Alt Thrusting], [Thrust Alt Gamepad])
714544: EX_PopExecutionFlowIfNot (NOR)                              (LeftAlt held → press is NOT counted)
714572: Add_IntInt([Times Pressed R], 1) → 714623: [Times Pressed R] = ..
714650: EX_PushExecutionFlow 714753
714655: EX_PushExecutionFlow 716138                                 (the two timers below)
714670: GreaterEqual_IntInt([Times Pressed R], 2)
714694: EX_PopExecutionFlowIfNot
714704: EX_LocalVirtualFunction Thrust R
714718: EX_Let [Times Pressed R] = 0
714741: EX_LetBool [R Hand Toggle] = False
```

Timers pushed at 714655 (they run after the above):

```
716143: RetriggerableDelay 0.2  SkipOffset 130301   (single-press handling: Times Pressed R == 1 && R Down → aim/crossbow/alt-grip bits; no RAJB reachable)
716198: RetriggerableDelay 0.5  SkipOffset 118750
118750: EX_Let [Times Pressed R] = 0                 (count reset 0.5 s after the LAST counted press)
```

Release edge (DoOnce `_37`). It re-arms the press DoOnce:

```
718192: EX_PushExecutionFlow 718228 ... 718228: EX_JumpIfNot 718243 [IsClosed_37] ; 718243: IsClosed_37 = True
718254: EX_PushExecutionFlow 718691 ; 718259: EX_PushExecutionFlow 718162
718264: EX_LocalVirtualFunction Weapon Skill Up
718278: [R Down] = False
718318: PopExecutionFlowIfNot(!Thrust Alt Gamepad) ; 718333: [R_Thrusting] = False ; 718344: RetriggerableDelay 0.2 → 130250
718162: EX_LetBool [Temp_bool_IsClosed_Variable_36] = EX_False     (press edge can fire again)
```

The `Thrust R` event:

```
Thrust R stub → 768308: EX_Jump 767964
767964: EX_LetBool [R_Thrusting] = True
767975: EX_LetBool [R_Thrusting_Extend] = False
767986: RetriggerableDelay 0.1   SkipOffset 131552   (IntConst 247328470)
131552: IsValid([Weapon R])           131581: EX_JumpIfNot 131724
131635: Array_Length([Weapon R].[Stuck Constraints Array]) ; 131686: EqualEqual_IntInt(len, 0)
131710: EX_JumpIfNot 131790
   not stuck: 131724: [R_Thrusting_Extend] = True ; 131735: RetriggerableDelay 0.25 → 131530 ([R_Thrusting End] = True if Extend)
   stuck:     131790: EX_Context [Weapon R]
              131812:     EX_LocalVirtualFunction Release All Jammed Bones
              131826: [R_Thrusting End] = True ; 131837: RetriggerableDelay 0.25 → 118841 ([R_Thrusting]=False, [R_Thrusting End]=False)
```

Conditions, all together:
1. A **rising edge** of `Right Guard Axis` across 0.5.
2. `Alt Key Down (cont)` false **and** `Thrust Alt Gamepad` false at that edge.
3. This is the **2nd or later counted edge within 0.5 s** of the previous counted edge.
4. 0.1 s later (restarted by any further `Thrust R` within that time), `Weapon R` is valid and has **any** stuck constraint.

Grip mode, the attack axis value beyond the 0.5 threshold, mouse axes, `Just Thrusted` and `Alt Thrusting` from the Thrust action **are not tested anywhere on this path**. `Just Thrusted` is written at @240789/@240899 and read only in tick @551647 (thrust-alpha code, no RAJB).

`Thrust R` has only **one** caller in WB: @714704. The other caller is `AI_BP` @48897, for AI pawns.

### 2.2 Thrust L (@129948): RMB double-tap

**Entry: `InpAxisEvt_Left Guard Axis_K2Node_InputAxisEvent_7`, UG 758789** (RMB).

- `≥ 0.5` → 758870 `Jump 718741`. This is the DoOnce `_38` press edge.
- 719156: `[L Down] = True`
- 719208: `[Alt Thrusting] = [Alt Key Down (cont)]`
- 719245: `Times Pressed L++`
- 719377-719439: `Times Pressed L >= 2 AND NOT [R Two Handed Grip]`
- 719449: `Thrust L`

This side has **no Alt-key gate**.

```
764537: EX_Jump 764521 ; 764521: [L_Thrusting] = True ; 764505: [L_Thrusting_Extend] = False
764450: RetriggerableDelay 0.1  SkipOffset 129688
129688: IsValid([Weapon L]) ; 129771: Array_Length([Weapon L].[Stuck Constraints Array]) ; 129822: == 0
129846: EX_JumpIfNot 129926
129926: EX_Context [Weapon L]  129948: EX_LocalVirtualFunction Release All Jammed Bones
```

### 2.3 Event Reverse Grip (@132178, Weapon R)

The event stub is `Event Reverse Grip`, UG **749507**. Its gates, in order:

```
749517: Not_PreBool([L Hand Active]) ; 749546: BooleanOR(that, [R Two Handed Grip]) ; 749574: EX_JumpIfNot 749803 (→ left-hand branch, no RAJB reachable)
749617: PopExecutionFlowIfNot(!Hand R Torn Off)
749637/749668/749699: ([R Weapon Reverse Grip Type] != 3) AND ([R_GripType_Default] != 0) ; 749727: PopExecutionFlowIfNot
749766: PopExecutionFlowIfNot(![R Reverse Grip Switching_0]) ; 749777/749788: Switching_0 = Switching = True
749798: EX_Jump 238511
238540: [R Hand Reverse Grip] = ![R Hand Reverse Grip]        (toggle)
238747: EX_JumpIfNot 239255   ((Reverse Grip Type == 1) AND (R_GripType_Current == 15) → Mordhau branch @238761, no RAJB)
239255: EX_JumpIfNot 239488   [Mordhau Grip]  (Mordhau → @239269, no RAJB)
239695: [R Reverse Grip Vertical] = R Hand Reverse Grip AND (Type==1 OR (Type==2 AND R_GripType_Current != 15))
239733: BooleanAND([R Reverse Grip Vertical], [2H Switched Hands (Temp)])
239752: EX_JumpIfNot 132156     → 132156: EX_Context [Weapon R] ; 132178: Release All Jammed Bones   (same frame)
   else: 239766: [R Reverse Grip Vertical] = False ; 239777: Polearm Hands Switch ;
         239791: Delay 0 SkipOffset 134833 → 134833: Delay 0 SkipOffset 132145 →
         132145: [R Reverse Grip Vertical] = True ; 132178: Release All Jammed Bones   (2 frames later)
```

So **every** non-Mordhau right-hand reverse-grip toggle releases the right weapon's sticks.

Who fires `Event Reverse Grip` (all callers in `decompiled\`):

- **WB @494905, from `ReceiveTick` 696092.** Path: 660378 → … → 427453 → 435858 → 489092 → 493002 → push 494784. The condition:
  ```
  494794: EqualEqual_ByteByte([R_GripType_Alternative], 15)
  494825: BooleanAND([R Alt Grip], [R Reverse Grip Vertical])
  494863: BooleanAND(.., ..==15) ; 494891: EX_JumpIfNot 494920 ; 494905: Event Reverse Grip
  ```
  `R Reverse Grip Vertical` is written only by this reverse-grip code (@132145, @239695, @239766). So this tick call only happens when the player is **already** in a vertical reverse grip.
- **WB @721096, from `Left Guard Axis` (RMB) going below 0.5.** Path: 758856 `JumpIfNot 720463`, then DoOnce `_39`. Conditions:
  - `!Thrust Alt Gamepad` @720599
  - `Times Pressed L == 1 && L_GripType_Current == 0 && R_GripType_Current != 0` (@720690-@720852)
  - `!(R_GripType_Alternative == 16 && L Hand In Offhand Attached)` @720964
  - `[Mordhau Grip]` true (721007 `JumpIfNot 721096` on `!Mordhau`)

  If Mordhau is false it goes to `Jump 231863` instead. That is an RMB single-tap.
- **`AI_BP` @163037** (AI only).

### 2.4 AI Unstuck (@757131 / @757251)

```
757276: EX_Jump 757266 ; 757266: EX_PushExecutionFlow 757190 ; 757271: EX_Jump 757146
757146: IsValid([Weapon R]) ; 757175: PopIfNot ; 757185: Jump 757109 ; 757109: [Weapon R] ; 757131: Release All Jammed Bones
757190: IsValid([Weapon L]) ; 757219: PopIfNot ; 757229: [Weapon L] ; 757251: Release All Jammed Bones
```

No blueprint in `decompiled\` calls `AI  Unstuck Jammed Weapons`. It may be called from native code or a BT asset that was not decompiled (unsure).

### 2.5 Victim `Impaled By` loops (rows 8-12)

Each loop is `for i in [Impaled By] → Array_Get → .Release All Jammed Bones`, for example:

```
245785: Array_Get([Impaled By], [Temp_int_Array_Index_Variable]) → 245844: Context(item) 245866: Release All Jammed Bones
```

They run **on the victim's** WB. The backward search reaches them only from:

| Event | Path |
|---|---|
| `Event Dislocate Arm L` 697387 | 697631 push 698849 → 698952 Jump 255385 → 255408 Jump 245623 |
| `Event Dislocate Arm R` 698957 | 699201 push 700419 → 700522 Jump 279271 |
| `Event Dislocate Leg L` 700527 | 700771 push 702069 → 702172 Jump 271470 → 271493 Jump 270083 |
| `Event Dislocate Leg R` 702177 | 702421 push 703296 → 703399 Jump 265114 → 265137 Jump 259453 |
| `Event DIslocate Neck` 703404 | 703648 push 705312 → … → 280600 |

Those events are called only at @242413/@242733/@242979/@243225/@243642. Each call sits right after `EX_PopExecutionFlowIfNot [Skeletron]`. Those blocks are entered from the Break-limb code at @779961-@781236, which is **above 774856**, where the listing is unreliable.

So for a normal (non-Skeletron) victim these loops should not run (fairly sure; the entry side was not re-checked).

### 2.6 Sheath Start → Assign Weapon Slot (rows 13-14)

- `R Hand Sheath Start` (759372) → `Jump 102088` → @102713 `Assign R Weapon Slot`.
- Inside the function (@5-@105), RAJB runs only when `L Sheath Slot Concrete == 11 && R Sheath Slot Concrete == 11`.
- L is the same: 759357 → 101268 → @101893.
- This happens only when sheathing.

### 2.7 CWS dismember (row 2)

```
45062: EX_Jump 22412                    ("Call Dismember" stub)
22412: EX_PushExecutionFlow 22448 ; 22448: EX_JumpIfNot 22463 [Temp_bool_IsClosed_Variable_3] ; 22463: IsClosed_3 = True   (DoOnce)
22474: EX_PushExecutionFlow 22710 … 24227: EX_Context [K2Node_DynamicCast_AsWillie_BP_3]
24249:     EX_LocalVirtualFunction Dismember Function Initiate
24427: EX_CallMath ... Delay  24437: EX_FloatConst 0.1  24455: EX_SkipOffsetConst 18312
18312: EX_Context [My Weapon]  18334: EX_LocalVirtualFunction Release All Jammed Bones
```

- `Call Dismember` is called only from the CWS function `Dismemberment Check` @2642.
- That function is called from CWS tick @35298 (meat tick path 29897 → 31012 → 32947 → 33012 → 35322 → 35349 → 34106) and from BeginPlay setup @12058.
- Its threshold uses Gore Rate, Dismember Cut Level and the count of overlapped dismember markers. I did not re-derive the formula.

---

## 3. The two questions

### 3.1 Plain LMB side cuts, attack held, no Thrust key, mouse X ±8

- **Mouse axes cannot do it.** A forward search from 769318 (Turn Mouse) and 769106 (Look Mouse) reaches no RAJB site, no `Thrust R/L` and no `Event Reverse Grip`.
- **`Right Guard Axis` (758875) reaches exactly one of them:** the `Thrust R` call @714704. That makes chain 2.1 the only WB chain the LMB can start.
  - It needs **≥ 2 counted rising edges of the axis within 0.5 s**.
  - After the 2nd edge, `Thrust R` runs at once, and RAJB runs 0.1 s later if the right weapon is stuck by then.
  - "Freed 0.09 s after sticking" fits this: the blade stuck inside the 0.1 s window.
  - "Freed 0.25 s after sticking" fits too: the stick formed before `Thrust R`.
- **If LMB really was held at a constant value ≥ 0.5, the game saw only one rising edge and chain 2.1 cannot fire.** So one of these must be true:
  - **(a) The axis crossed 0.5 more than once.** Check how the harness drives "Right Guard Axis":
    - Is the value injected while the engine also calls the event with the physical value 0?
    - Is it injected every other frame?
    - Does it drop to 0 between cuts?

    Logging 758875 together with `K2Node_InputAxisEvent_AxisValue_8` (or `Times Pressed R`) settles this.
  - **(b) It was the CWS dismember release (2.7).** It needs no input. It runs 0.1 s after `Call Dismember`. It does **not** appear in the WB ubergraph log; look for CWS EntryPoint 18312 and limb loss in the test.
  - **(c) Event Reverse Grip from tick.** Only possible if `R Reverse Grip Vertical` was already true, which is unlikely in a plain-grip test.
  - **(d) The victim is a Skeletron with a limb break.** Rows 8-12, on the victim's WB.

### 3.2 About 0.16 s after the Thrust key's RELEASED event (@240223)

The released path quoted in full. It does not call any function and starts no latent action:

```
240250: [BobnWeave] = False
240262: Not_PreBool([GI Settings].[Classic Alt Thrust Toggle]) ; 240312: EX_JumpIfNot 240503
-- non-classic --
240326: [Alt Key Down (cont)] = False ; 240337: Push 240491
240342: EX_JumpIfNot 240415 [Alt Thrust Key Down (temp)]
   tap (<0.2 s): 240356/240383 R/L Thrust Position Alpha = 0 ; 240410: Jump 240155
                 240155: [Alt Thrust Toggle (Old)] = !Old ; 240203: [Alt Thrusting] = [Alt Thrust Toggle (Old)]
   hold:         240415: PopIfNot [Alt Thrusting] ; 240425: [Alt Thrusting] = False ; alphas = 0
240491: [Alt Thrust Key Down (temp)] = False
-- classic (Classic Alt Thrust Toggle == true) --
240503: [Alt Key Down (cont)] = False ; 240514: Push 240603
240519: EX_JumpIfNot 240026 [Alt Thrust Key Down (temp)]
   tap:  alphas = 0 ; 240587: [Alt Thrust Toggle (Old)] = False ; 240598: Jump 240102
         240131: [Alt Thrust Classic Pending] = !Pending ; 240006: [Alt Thrusting] = [Alt Thrust Classic Pending]
   hold: 240026: PopIfNot [Alt Thrusting] ; 240036: [Alt Thrusting] = False ; alphas = 0
240603: [Alt Thrust Key Down (temp)] = False
```

For comparison, the pressed path (@240615) requires `L Down OR R Down` (@240691). It then sets:
- `Alt Key Down (cont)`, `Alt Thrusting`, `Just Thrusted` and `Alt Thrust Key Down (temp)` all to True
- `RetriggerableDelay 0.2`: SkipOffset 134888 (non-classic) / 134921 (classic), which clears `temp`. Neither reaches RAJB.

So release itself cannot fire RAJB. What release changes is that `Alt Key Down (cont)` becomes **false**:
- At the next `Right Guard Axis` rising edge, @714476 copies that into `Alt Thrusting`, so the NOR gate @714544 lets presses be counted again.
- This is true in **both** branches. The classic toggle can leave `Alt Thrusting` true after a tap, but @714476 overwrites it on the next press.
- While LeftAlt was held, no LMB edge was counted.

So "RAJB about 0.16 s after release" fits this sequence (inferred, not observed):
1. The first two counted LMB edges come right after release.
2. `Thrust R` runs.
3. 0.1 s later RAJB runs (latent **131552**).

That predicts the WB log sequence 240223 → (758875 …) → **768308** → about 0.1 s → **131552** → RAJB.

The other possibility is again CWS 18312 (dismember), which does not depend on the Thrust key.

---

## 4. Entry offsets for the runtime `ExecuteUbergraph_Willie_BP(EntryPoint)` log

"Just before RAJB" means the EntryPoint of the ubergraph call whose stack contains the RAJB call.

| EntryPoint | Kind | What it is | Leads to RAJB? |
|---|---|---|---|
| 758875 | event stub | `InpAxisEvt_Right Guard Axis` (LMB/RT). Every frame | → `Thrust R` call @714704 on a counted 2nd edge |
| 768308 | event stub (nested inside 758875) | `Thrust R` | starts the 0.1 s delay |
| **131552** | latent resume (RetriggerableDelay 0.1 @767986) | Thrust R + 0.1 s | **RAJB @131812 (Weapon R)** if stuck |
| 131530 / 118841 | latent resume (0.25 s) | Thrust R follow-ups (not stuck / after release) | no |
| 130301 / 118750 | latent resume (0.2 / 0.5 s from the LMB press) | single-press handling / `Times Pressed R = 0` | no |
| 758789 | event stub | `InpAxisEvt_Left Guard Axis` (RMB/LT) | → `Thrust L` @719449, or `Event Reverse Grip` @721096 (RMB release, Mordhau) |
| 764537 | event stub (nested) | `Thrust L` | starts the 0.1 s delay |
| **129688** | latent resume (RetriggerableDelay 0.1 @764450) | Thrust L + 0.1 s | **RAJB @129948 (Weapon L)** |
| **749507** | event stub (nested in 696092 tick, 758789, or AI_BP) | `Event Reverse Grip` | **RAJB @132178 in the same call**, or two frames later via 134833 → **132145** |
| 134833 / **132145** | latent resume (Delay 0, Delay 0) | reverse grip with 2H switch + vertical | 132145 → **RAJB @132178** |
| 696092 | event stub | `ReceiveTick` | only via `Event Reverse Grip` (above) |
| 240223 / 240615 | event stub | `InpActEvt_Thrust` Released / Pressed (LeftAlt) | **no** (direct or latent) |
| 134888 / 134921 | latent resume | Thrust-press 0.2 s timers | no |
| 769318 / 769106 | event stub | Turn / Look Mouse | no |
| 757276 | event stub | `AI  Unstuck Jammed Weapons` | **RAJB @757131 / @757251** |
| 759372 / 759357 | event stub | `R / L Hand Sheath Start` | RAJB inside `Assign R/L Weapon Slot` @181 (if both sheath slots == 11) |
| 697387 / 698957 / 700527 / 702177 / 703404 | event stub (victim) | `Event Dislocate Arm L / Arm R / Leg L / Leg R / Neck` (Skeletron) | **RAJB on every `Impaled By` weapon** |

Not in the WB log:
- `ExecuteUbergraph_Constraint_Weapon_Stuck_BP` EntryPoint **18312**: dismember + 0.1 s → RAJB @18334. It is preceded about 0.1 s earlier by EntryPoint **45062** (`Call Dismember`, nested in CWS tick 25360).
- `ExecuteUbergraph_ModularWeaponBP` EntryPoint **79500** is RAJB itself, and **79495** is GGAGA.

How to read the log:
- A **Thrust R release** shows as 768308 (inside a 758875 call) and then, about 0.1 s later, an ubergraph call with EntryPoint 131552 whose RAJB lands at @131812.
- `RetriggerableDelay` restarts if `Thrust R` runs again within 0.1 s. Then only the last 131552 resumes.

---

## 5. Uncertainty

- The control-flow graph is built from the sorted listing. A path through `PopExecutionFlow` is modelled as returning to the matching `PushExecutionFlow` target. This is right for Sequence/DoOnce macros, but I did not check every pop.
- "Mouse axes and Thrust events reach no RAJB" is a forward search that does not follow calls into *other* events, except where listed. Those events only call:
  - Turn/Look: camera functions;
  - Thrust: none.

  I read the Thrust paths in full (quoted above).
- The "harness axis edges" explanation in 3.1(a)/3.2 is a guess about the harness, not something the decompile shows. The decompile only shows that ≥ 2 counted rising edges within 0.5 s are **required**.
- `Assign L Weapon Slot` @181 calls RAJB on `Weapon L` (checked: `159: EX_Context [Weapon L]`).
- The Skeletron gating of the `Impaled By` loops depends on code above 774856 (Break-limb stubs @779961-@781236).
- `Dismemberment Check` thresholds were not re-derived.
