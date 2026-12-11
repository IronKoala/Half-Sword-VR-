# 57ijhu r1: two-hand swing line with a strapped pavise (Dec 11)

Build: claude/project-thread-57ijhu at 6adedbd7, Release (Game__Shipping__Win64), main.dll SHA1 `790ab4114872e60e7cad6673151e4b28c32bee91`
(kept as HalfSwordDecomp\private\main.dll.57ijhu-6adedbd). Nothing was installed.

Run: `run-suite.ps1 -List tools\pctest\cases\two-hand-pavise\list.txt -Fresh -Copy C:\HSTest\H` (one launch per case), 12:39-12:45Z.
Copy H's ini was set to the 93zx71 r1 master ini (0DAFF6F9, same as copy G had) so the run matches r1; saves already matched (29C8A837 / 69B9E228).
H's own ini before that is in C:\HSTest\H\backup-2026-12-11T1240Z-57ijhu\HalfSwordVR.ini (5DD7E9F2). No case was SLOW (min fps 68.9-72).

Weapon from the Tier Knight passport (all cases that use it): ModularWeaponBP_C, a **poleaxe**: Modular_PA_Head_Center_High_Tier_002 head,
axe + hammer-back sub-modules, Modular_PA_Guard_A, Modular_PA_Pommel_C, Modular_Weapon_Polearm_Haft_High_Tier_Avg haft;
3.73 kg, 148.7 cm, centre of mass 102.7 cm up the haft, main grip at 36.4 cm, second hand at ~66-68 cm (hands ~30 cm apart on the weapon).

## Results

| case | result | pass/fail | two_line_max static / slow / fast | mount_off_l (two hands, static, slow, fast) |
|---|---|---|---|---|
| nopav_knight (no pavise) | FAIL | 6/1 | 9.32 / 59.56 / **64.93** (<57) | - |
| sm_two_hand_heavy_l | FAIL | 19/3 | 1.90 / **72.25** (<61) / **70.64** (<57) | 2.66, 2.66, 3.12, **12.82** (<8) |
| sm_two_hand_light_l | FAIL | 15/4 | 0 / 0 / 0 (no two hands) | 4.30, **5.43** (<5), 1.97, 1.26 |
| two_hand_strapped | FAIL | 16/4 | 0 / 0 / 0 (no two hands) | 2.18, 2.16, 1.93, 1.58 |
| two_longsword (control) | pass | 24/0 | 13.46 / 7.74 / 11.11 (spread 2.49, rest 13.46) | - |

93zx71 r1/r1b on dll a41dd242 (copy G) for comparison: sm_two_hand_heavy_l 15.35 / 71.25 / 72.52, mount_off_l fast 8.16;
sm_two_hand_light_l 2.24 / 77.57 / 70.49; two_hand_strapped 15.18 / 75.99 (<68) / 69.05 (<72).

Light pavise and two_hand_strapped: the left hand did not take the poleaxe this time:
- light: `Two hands: left grip squeezed on ModularWeaponBP_C_2147481596 off its handles (nearest grip 11.1 cm away): not taken`
- strapped: `Two hands: left grip squeezed 23 cm from ModularWeaponBP_C_2147481585 (needs 10), not on it`
In r1 the same steps took it at 6.9 cm (light) and 5.4 cm (strapped). So their two_line_max 0 is "never two-handed", not a pass.

## Max "hands X cm apart for Y on the weapon"

| case | Two hands trail, slow / fast | "Two hands:" line max | main grip behind, slow / fast |
|---|---|---|---|
| nopav_knight | 59.0 / 59.1 for 31.6 | 58.9 | 18.8 / 25.7 cm |
| sm_two_hand_heavy_l | 59.2 / 58.9 for 31.2 | 58.9 | 21.8 / 28.8 cm |
| two_longsword | 32.7 / 34.6 for 11.7 | 33.9 | 12.5 / 14.4 cm |
| r1 sm_two_hand_heavy_l | 58.9 / 58.9 for 30.3 | 52.6 | 22.4 / 29.9 cm |
| r1 sm_two_hand_light_l | 59.2 / 58.9 for 31.1 | 58.7 | 34.6 / 28.6 cm |
| r1b two_hand_strapped | 59.2 / 58.9 for 29.2 | 59.0 | 21.3 / 28.4 cm |

## What it says

- Without any pavise the same poleaxe and steps already fail the fast bar (64.9 vs < 57) and only just pass slow (59.6 vs < 61).
  The bars were set from the longsword case (two_longsword: 7.7 / 11.1). Most of the line error is the weapon (3.7 kg, 1.5 m poleaxe, its
  main grip trailing the controller 19-26 cm), not the pavise.
- With the heavy pavise strapped the slow swing gets worse by ~13 cm (72.2 vs 59.6) and the fast by ~6 cm (70.6 vs 64.9);
  the pavise itself is pulled 12.8 cm off its forearm place in the fast swing (r1: 8.2).
- In every poleaxe case the hands reach ~59 cm apart for ~30 cm on the weapon in both swings, with or without the pavise.
  That ceiling is the same in all of them, so it looks like the two-hand hold's stretch limit, reached whatever is on the forearm.
- Light pavise / two_hand_strapped not taking the second hand is new in this run (11.1 / 23 cm from the grip; it needs 10).
  The light pavise sat 4.3 cm off its forearm place at that moment (r1: 0.9). The code from a41dd242 to 6adedbd does not touch
  two-hand grabbing (hand_at "laid", sprint click, crossbow quiver reach), so this is likely run-to-run spread in where the
  hand lands beside the light pavise. It ran once only.

## Files

- results.csv, run.txt, list.txt: the runner's own.
- expects-<case>.txt: every EXPECT line of this run.
- phase-summary-*.txt: per phase (static / slow / fast) maxima from the trail and Hold lines (phase.py).
- excerpts-r1-57ijhu/, excerpts-93zx71/: from the Tier Knight passport to the case's end: the passport, Two hands trail, Two hands,
  Pavise, Hold, Grip, contact/touching, Swing, EXPECT lines and the script steps, verbatim (excerpt.py).
