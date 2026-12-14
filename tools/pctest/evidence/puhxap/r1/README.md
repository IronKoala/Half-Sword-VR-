# puhxap r1: what snapped his neck in the Dec 13 evening playtest

Read-only round (no game launched). Playtest 2026-12-13 18:24 CT, dll 7FF5EB84, rec s = log t - 71.67.

## Sources (on the PC, private folder, not in the repo)
- Mod log: `HSVR-Private\playtest-2026-12-13-1824\mod\HalfSwordVR.log` (73 MB)
- Deep trace (foe variables every ~0.11 s, BP events): `...\mod\deep-2026-12-13_18-25-08\state.txt`, `events.txt`
- Replays: `...\mod\replays\replay-2026-12-13_18-43-29.csv` (marker 5, mark_t 1196.70), `replay-2026-12-13_18-43-54.csv` (marker 6)
- The replay CSVs hold only the player side (head, controllers, hands, items, the player's own `consciousness`,
  the player's `bone_neck_01_*` / `bone_neck_02_*` transforms). No foe health / neck column, so the foe side
  comes from the deep trace `state.txt` (columns `Neck Health`, `Neck Snapped`, `Health`, `Consciousness`,
  `Strangle Rate`, `Choke To Death Rate`, `Neck Dislocation State`, `Neck Strain`, `Being Grabbed`).

## Files here
- `log-1040-1240.txt`: every mod log line in log t 1040-1240 naming one of the 8 foes that died there, or
  Joints/neck/snap/throat/strangle/choke (3735 lines).
- `contacts-per-tick.txt`: the same, compacted: per physics tick, how many weapon contacts the mod logged on the
  foe (`bone/impulse`), plus the Body hit (health change) lines.
- `foe-neck-state-1040-1240.txt`: the foe neck variables from the deep trace (only samples where they changed).

## The rec 17:34 snap = Willie_BP_C_2147470021, two blows
Weapon: his one-handed sword `ModularWeaponBP_C_2147471860` (1.72 kg) in the right hand, ice-pick flipped.
The mod logs the contact part as BaseMesh; the game credits the hits to `.Grip` (butt / grip end).

**Blow 1, log 1121.55-1121.64 (rec 16:49.9):** the butt lands on neck_01 at 4.5 then 11.1 m/s
(controller 554-649 cm/s, wind-up x1.00). In 90 ms the mod logged ~25 weapon contacts on him, 5-10 per tick,
impulses 117-3273, bones alternating **neck_01 / spine_05 / clavicle_r / neck_02** within the same tick:

    1121.608 n=5: neck_01/419 neck_01/416 neck_01/407 neck_01/1174 spine_05/1137
    1121.609 n=1: neck_01/2623
    1121.611 n=2: spine_05/1376 neck_01/3273
    1121.638 n=2: clavicle_r/284 neck_01/2352
    1121.639 n=3: spine_05/1 clavicle_r/656 neck_01/1416
    1121.640 n=4: clavicle_r/513 neck_01/416 clavicle_r/229 neck_01/117
    1121.641 n=2: neck_02/388 clavicle_r/124

Deep trace: **Neck Health 97.95 -> 20.90 between 1121.598 and 1121.727** (one sample, one swing),
Health 97.98 -> 75.45, Pain Neck 2 -> 545, Neck Dislocation State 0.002 -> 0.078. Neck Strain stayed 0.
Neck Health then regenerated slowly (20.9 -> 23.6 by 1125.5).

**Blow 2, log 1125.485-1125.571 (rec 17:33.8, "I just snapped his neck"):** butt to the Head at 6.2 m/s
(Consciousness 43 -> 0), then neck_01 contacts 584/656, then a tick of 6 neck_01 contacts (258-500),
then neck_01 389/566/1284, neck_02 715, neck_01 1714, neck_02 1113 at 7.7 m/s. Deep trace at 1125.622:
**Neck Health 23.6 -> 0, Neck Snapped 1, Health 69.1 -> 0** (log 1125.592 "health 69.1 -> 0.0", the game credits
the last toucher, a hoe on the floor). Death Timeline starts 1125.59.

So: blow 1 took Neck Health from ~98 to ~21 in one swing (under the game's 25 snap gate); blow 2, 4 s later,
was big enough near neck_01 to pass the game's snap test. His "didn't work" tries at rec 18:00/18:07 were
other foes not yet under 25.

## Was a hand on the Willie?
No. No Grab / Body grab / throat / strangle line for any of these foes in 1110-1126, 1190-1195, 1213-1218;
the left hand held the sword's blade (two-hand ice pick), never a Willie. Deep trace: Being Grabbed 0,
Grabbed By Willie None, Strangle Rate 0 before death (it rises only after death, the corpse's own ramp).

## Any mod neck snap?
None. 0 `Joints:` lines in log t 1040-1240 (the mod's joint break logs every neck it snaps or drains).
Neck Strain was 0 on every foe in every sample 1040-1240 (both the mod's joint break and the game's own
dislocation raise it before they lower Neck Health).

## Every neck death in 1040-1240 (same pattern: one swing of many alternating-bone contacts, then a snap)
| foe | Neck Health drop | snap | what |
|---|---|---|---|
| 2147472283 | 100 -> 0 in one sample at 1051.63, Neck Snapped 1 | 1051.605 health 99.5 -> 0 | butt on neck_01, 16 neck_01 contacts in 60 ms, up to 1532 |
| 2147470021 | 97.95 -> 20.90 at 1121.6-1121.73 | 1125.59, 23.6 -> 0 | above (rec 17:34) |
| 2147469438 | 100 -> 0.05 at 1158.4, **no Neck Snapped** | died 1167.6 | Head/neck_02 contacts at 1158.26-1158.40; health 91.6 -> 64.8 |
| 2147471016 | 19.5 -> 0 at 1187.75 (no Neck Snapped in trace) | 1187.6-1187.75 health 100 -> 0 | helmet then Head blows at 10.9 m/s |
| 2147468981 (marker 5) | 87.0 -> 0 in one sample, Neck Snapped 1 at 1194.57 | 1194.528 health 13.8 -> 0 | neck_01 4199, neck_02 1653, Head 4046, neck_01 6029 at 1194.41-1194.50 |
| 2147468072 (marker 6) | 90.6 -> 22.3 at 1214.49-1214.50 | 1217.81, 22.3+ -> 0, Neck Snapped 1 | 1214.49-1214.50: neck_01 2680/3987/3150/3836 with Head/spine_05/neck_02 between; snap blow 1217.76 neck_01 673/434/330 |

Markers 5/6 "59.8 -> 0.0 credited to Grip": these are game neck snaps (Neck Snapped 1, Neck Health 0), not a
mod rule; the credit goes to whatever touched last.

The rule numbers (how much one contact takes off Neck Health, which contacts count) are in the private
notes on the PC, not here.
