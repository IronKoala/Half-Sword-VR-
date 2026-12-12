# 27ijkn round 3 B: VR stick times on the installed build

## Set-up
- Rig: medium Willie, Knight sword, foe tier 0 not woken, stab_log=1, copy E.
- Ini: **his installed ini** (F5D0634F: stab_yank_cm=10, stab_yank_s=0, stab_yank_any_way=1, cut_release_cm=10, cut_release_after_s=0.03). Copy E's own ini was put back afterwards (stab_yank_cm=35).
- Dll: the branch tip (= installed l2n5iz 92c192b) plus test-only logging. The r3d/r3e runs also log the foe pelvis every 0.05 s while a blade is stuck, plus 0.3 s after.
- Each set was run twice: as is, and with cut_follow_through=0.
- Per-stick tables: `vr-sticks-tables.md`, made by `py -3 -I vr_sticks.py <log.gz>...`.
- Logs: `vr-r3b/` (first run, no pelvis line), `vr-r3d/` (rerun with pelvis line), `vr-r3e/` (lower thrusts).
- All 18 cases pass their expects at 68-72 fps.

## Side by side

| | sticks | how long they lasted | what freed them | hold lag at stick → release | foe pelvis moved while stuck |
|---|---|---|---|---|---|
| **VR cuts, as is** (2 runs × 16 cuts, ~330-440 cm/s) | 4 | 0.00, 0.00, 0.10, 0.12 s | 2 × yank ("pulls … out of the wound") on the first stuck tick; 1 × "cut goes through" (cut_follow_through, 0.11 s); 1 × the joint's own keep test | 10→10, 42→42, 8→6, 5→2 cm | 5 cm (the one stick with the pelvis line) |
| **VR cuts, cut_follow_through=0** (2 × 16 cuts) | 6 | 0.00, 0.00, 0.00, 0.02, 0.03, 0.19 s | 4 × yank on the first 1-2 ticks; 2 × the joint's keep test | 10→10, 10→10, 20→20, 6→8, 38→41, 5→45 cm | 1, 2, 4, 6, 16 cm |
| **VR thrusts** (stuck_pull, stuck_pull_fast, vr_thrust ×5 at -5, -25 and -40 cm; ~28 thrusts) | **0** | - | - | - | - |
| Flat cuts, round 2 | | 0.05-0.25 s | | | |
| Flat thrusts, round 2 | | ~0.5 s | | | |
| Flat cuts, round 3 (17 sticks; see flat-cut-release.md) | 17 | keep test: 0.01-0.42 s (median 0.03). Harness thrust-spam RAJB: 0.23-0.75 s | 13 × joint keep test; 3 × harness RAJB; 1 × dismember chain | (no hold) | |

## What this says

1. **On his installed ini, a VR cut that sticks comes out on its first or second tick (≤ 0.03 s), almost always by the yank.**
   - On a cut the hand is already ≥10 cm out along the wound when the joint forms (hold lag at stick 6-42 cm).
   - stab_yank_cm=10 with stab_yank_s=0 therefore fires before anything else can.
   - That is shorter than any flat cut stick (flat median 0.03 s, up to 0.42 s).
2. **cut_follow_through barely matters with that ini.**
   - It freed 1 stick of 4 when on (0.11 s).
   - With it off, the yank or the joint's own trace freed them all just as fast. The longest was 0.19 s, while the hand ran to 45 cm.
3. **Drag is small:** the foe pelvis moved 1-16 cm. The 16 cm happened on a head cut that the joint itself let go after 0.02 s, so that movement is mostly the hit itself.
   - No stick in these runs dragged the body the way the 05:50 playtest describes.
4. **Thrusts never stuck in this rig. That is a rig problem, not a result.**
   - `foe_front tip` puts the foe on his stick heading, but the right hand's thrust line runs about 15-20 cm to the foe's left.
   - At -5 cm the tip glances off clavicle_l/upperarm_l: "points into him" 0.1-0.5, the tip 5-18 cm from the impact.
   - At -25 and -40 cm it goes into the hanging left arm (upperarm_l/lowerarm_l): piercing 1 on about half the hits, but stuck 0 every time.
   - So I have **no VR thrust stick times this round**. The round-2 playtest numbers (574 stuck ticks, all force 0) stay the reference for VR thrusts.
   - To get them, the rig needs a sideways aim: foe_front with a lateral offset, or the hand moved to the centre line.
5. The r3d `vr_cut` (as is) got only 6 hits out of 16 cuts. A second foe was in the room and foe_front moved both, so that run says little. The other three cut runs had 68-116 hits.

## Flat vs VR, in one line

Flat cuts hold 0.01-0.42 s and are let go by the joint's own trace. On his ini, VR cuts are pulled out by the yank within 0.03 s, before flat's own release can act. There were no VR thrust sticks to compare with flat's ~0.5 s.
