# 27ijkn round 5: test of 08a42e0 (not installed)

## Set-up
- **What changed:** the stab yank acts on every stick again. It now counts the hand's pull since the blade stuck, in the blade's frame. It releases when the pull is more than stab_yank_cm and is not mostly deeper.
- **Dll r5 (227dea09):** the branch tip plus the round-4 test-only changes: sideways offset on `arm_move`, `foe_front` moving only the nearest live foe, the `thrust` flag on the stuck tick line, and the VR caller ring.
- **Copy E:** his installed stab_* values (yank 10 cm, any way, 0 s), with the cut_* lines removed. Copy E's own ini was put back afterwards.
- **Foe:** tier 0, not woken. Every `foe_front` moved exactly one foe.
- **Launches:** 9 cases, each in its own launch (-Fresh):
  - cuts: vr_cut ×3;
  - thrusts: steps-vr_thrust_c20 / _c20_low20 / _c20_low35, ×2 each.
- **Results:** all 9 passed their expects. One was flagged SLOW (min 54 fps).
- **Tables:** per-stick tables are in `tables.md` (`py -3 -I vr_sticks.py r5/*.log.gz`). The foe-pelvis column works as in round 4: the largest flat move from the start of the stick to 0.3 s after, "closer to you" = the change in flat distance, and the window stops at a test teleport.

## Round 4 vs round 5

| | round 4 (f1153ba: cuts to the keep test, yank only on Thrust?=1) | round 5 (08a42e0: yank on every stick, pull counted since it stuck) |
|---|---|---|
| **Cut sticks** | 10, lasting 0.00-1.12 s. All freed by the keep test or dismember. One 1.12 s stick while the foe collapsed. | **5, lasting 0.01-0.08 s.** 4 freed by the yank (pulled 10-12 cm), 1 by the keep test. |
| Cut sticks: foe pelvis | 1-17 cm (36 cm on the collapse, away from you) | 1-14 cm |
| **Thrust?=1 sticks** | 6, lasting 0.06-0.83 s, all yanked | **11, lasting 0.01-0.83 s.** 10 yanked (pulled 10-13 cm), 1 freed by the keep test (0.82 s; the hand was not pulling) |
| **Thrust?=0 sticks made by thrusts** | 12, lasting 0.00-**4.86 s**, all left to the keep test. 6 lasted over 1 s. Pelvis moved 29-94 cm in 3 of them. | **15, lasting 0.00-1.55 s.** 10 yanked, 5 freed by the keep test. 3 lasted over 1 s (see below). |
| Most the foe came toward you on any stick | 18 cm | **10 cm** |
| Yank on a stick's first tick | (none; the yank was off for cuts) | **none.** The earliest yanks came on the 2nd tick (0.01 s) of a thrust being drawn back. |

## PASS rules
- **No "cut goes through":** PASS (0 lines).
- **No yank on a stick's first tick:** PASS. Every yank came after at least 2 stuck ticks. On cuts the earliest was after 0.04 s, with 10-12 cm pulled.
- **Foe pelvis toward you while stuck < 20 cm on every stick:** PASS. The most was 10 cm. Two larger moves went sideways or away from you:
  - 69 cm on a 0.03 s spine_03 stick, which was the thrust's own knock-back after release;
  - 29 cm with 19 cm down on a lowerarm_l stick (he fell).
- **Thrust?=0 sticks from thrusts freed like Thrust?=1 ones:** PASS on the whole. 10 of 15 were yanked with the same 10-12 cm pull. The other 5 went through the keep test in 0.00-0.68 s.
- **No stick held > 0.8 s while the hand is pulling:** **one borderline FAIL.** Four sticks lasted over 0.8 s:

| stick | lasted | what the hand did | verdict |
|---|---|---|---|
| c20_1 spine_04 (Thrust? 0) | 1.28 s | Pushed in for 0.55 s (lag 1-12 cm), then drew back with a 25-37 cm lag for **~0.7 s** before the yank. "pulled 25 cm, -12 out along it": the blade turned, so the pull counted as partly deeper. Pelvis 4 cm. | under 0.8 s of pulling, just; no drag |
| low35_1 upperarm_l (Thrust? 0) | 1.25 s | Lag 40 cm for **~0.9 s** (32.65-33.54 s). "Pulled since it stuck" only reached 10 cm at the end, **because his arm came along with the blade**. The pull is measured against the blade, and the blade moved with the limb. He also sank 32 cm (falling). Pelvis 10 cm, moving away. | **FAIL (0.9 s): a limb drag the new measure cannot see** |
| low35_2 lowerarm_l (Thrust? 0) | 1.55 s | Spanned two thrust cycles. It was drawn back for ~0.46 s (lag 33 cm), the next thrust pushed it in again, and it was yanked on the next draw-back. Pelvis 7 cm (14 down). | each pull under 0.8 s |
| low35_2 spine_03 (Thrust? 1) | 0.82 s | Lag a steady 22 cm while the thrust held, then shrinking. **Not pulling.** Freed by the keep test. | OK |

## Found while testing
1. **The yank line's "thrust|cut" label is always "cut".**
   - `stuck_is_thrust(h.weapon)` is read inside the log call, after `release_jammed` has already emptied the stuck joint array.
   - All 20 yanks here, the 10 on Thrust?=1 sticks included, say "cut". Read the label before the release.
2. **A blade stuck in a limb that follows the hand is never "pulled".**
   - The upper-arm case above: lag 40 cm for 0.9 s while the pull counted against the blade grew slowly.
   - The pelvis did not come, but his arm did.
   - A safety net would catch this: yank when the hold lag stays above ~30 cm for over 0.5 s, whatever the blade-frame pull.

## Files
- `r5/*.log.gz` (9 logs), `r5/results.csv`, `tables.md`, `vr_sticks.py`. The parser now also reads the new yank line and flags yanks that come on a stick's first tick.
