# Drive-limit fix (Dec 14): fix + live ini vs fix + v3 ini

## Setup
- Fix dll: DA674D40, built from 3cf4ca79 (drive fix 0c4542d2 plus 3vx4g3). Both sides run on it.
- Base: the dec13-v3 round's base side (952EDF00, dll a10333d5, his live ini 90F8E106). It was not rerun.
- fix-live: fix dll + live ini 90F8E106, on WL1.
- fix-v3: fix dll + tuned-dec13-v3.ini 46EFED29, on WL2.
- Each side ran the droop cells x2 and 35 cells x3. SLOW runs (below 65 fps) were rerun and not counted.
- No crashes. min_pollaxe_2h fails 1 check on every side, the base included, so it is pre-existing.

## Files
- table-fix-live-vs-base.txt, table-fix-v3-vs-base.txt, table-fix-v3-vs-fix-live.txt: the ladder tables.
- droop-fix-*-vs-base.txt: droop, the median degrees off the controller in a still hold.
- turn-read-{base,fix-live,fix-v3}.txt: the turn drive in the swing window, with HoldSpike.

## Spec checks (follow order)

| side | pass / fail |
|---|---|
| base | 29 / 9 |
| fix-live | 26 / 12 |
| fix-v3 | 29 / 9 |

## What the fix does
- HoldSpike peaks drop sharply. The max joint/cap ratio per run goes from x14-21 to x4.5-13.2, mostly x5-9.
- The median ratio barely moves (about x2.8-3.5).
- Trail rises nearly everywhere with the live ini alone, at the same settings. Examples:
  - med axe1h: 12.3 -> 18.6 deg (+51%)
  - med mace1h: +77%
  - min arming: +63%
  - giga bastard 2h: +78%
- Lag barely changes. Droop rises somewhat: med axe2h 5.8 -> 6.9, med pollaxe 7.8 -> 15.7.

## Pick: fix + live ini 90F8E106, unchanged
The rule was: take v3 only if (1) it lands closer to most of his Dec 13 evening asks, (2) its spec count is no worse, and (3) it overshoots no ask by more than 2x where fix-live doesn't.

1. **Closer to the asks:** v3 is closer on 11 of 20 measurable asks; fix-live on 9.
2. **Spec count:** v3 29 against 26, so no worse.
3. **Overshoot:** v3 fails this test twice:
   - med mace2h trail: asked +25%, v3 gives +93% (3.7x). fix-live gives +29%.
   - med mace2h droop: asked +130%, v3 gives +291% (2.2x). fix-live gives +5%.

The v3 notes were made on the overdriven hold. The fix alone now moves trail as much as, or more than, he asked.

**Installed:** a7243a8d (this branch: the drive fix plus 3vx4g3, on1c8x, ppsaag and 30kwe8). dll 847DF933, CRC 859667B0. The ini is kept.
