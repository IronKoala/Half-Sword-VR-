# Dec 18 refit: medium and giga Willie back to today's trail

Matthew's choice ("b", 12-18 15:49Z): retune medium and large Willie back to today's trail before installing the honest hold.
"Today" = `results/dec14-drive-fix/fix-live` (the installed hold); "dec18 B" = `results/dec18-ladder-r3/B` (honest hold, dec14-refit ini-r3).
Min Willie is not touched: every ini here is checked to give the same min values (size 0.14) as dec14-refit ini-r3.

Copies C:\HSTest\WL1 + WL2 in parallel (-OtherGames 0), saves restored after each run. Nothing installed.

## Rounds (cells > 15% off today on trail or lag, of the 24 med/giga cells)

| round | dll | what changed | off |
|---|---|---|---|
| dec18 B | 4e1a98b7 | - | 22 |
| r1 | 6eb2a3f2 (57c0fe58) | trail/lag stiffness (wrong lever: saturation.py read 0% at cap) | ~22 |
| r2 | 6eb2a3f2 | turn / turn_two from hold_ratio.py's true torque | 22 |
| r3 | 6eb2a3f2 | measured response g per cell; many turns pinned at the x4 ceiling | 15 |
| r4 | 76b4b966 (191b5ca8, turn ceiling 10) | turn past 4 + turn stiffness x (trail/today)^2 | 9 |
| r5 | 76b4b966 | 5 cells, overshoot pulled back | 4 + 4 left |
| **final** (full ladder, 3 runs) | 76b4b966 | r5 + giga mace2h turn interpolated (3.24) | **5** |

Left alone on purpose (no trail response to turn r1-r3): giga axe2h_2h (final 1.17), giga pollaxe_2h (1.18),
med pollaxe_1h (1.34, wrist-edge bound, true/cap 0.84), giga knife (1.17, stiffness-set, 5.6 vs 4.8 deg).
The fifth: med mace2h_1h 0.73 (lighter than today, 14.0 vs 19.3 deg); it did not track turn at n 1-2 (turn 10 -> 15.6, 7.1 -> 14.0).

## Final ladder (ini-final, dll 76b4b966, 35 cells x3 + droop x2, 16:47-17:25Z)

- Spec checks 26 pass / 10 fail (today 26/12, dec18 B 20/16). Fails: `table-final-vs-today.txt`.
- Min cells held: all within 15% of dec18 B (worst min axe2h_1h trail -10%); min droops +1-2% vs dec18 B.
- Droop vs today: min mace/pollaxe droop more (honest hold, matches flat per the Dec 18 ladder); med pollaxe_1h 31.5 vs 15.7 deg.
- Only fail run: min_axe2h_2h 1 of 19 expects x3 (same as before).
- `saturation-final.txt`: med 1H cells now stiffness-set (true/cap p50 0.15-0.45); giga mace / pollaxe still at the turn cap.

## Files

- `notes-r*.txt`, `notes-final.txt`: the apply_kind_notes.py notes per round (med before giga, `--at min=0.14,giga=0.77`).
- `ini-r*.ini`, `ini-final.ini`; `ini-final-vs-live-90F8E106.diff`: pose_kind_* lines vs Matthew's live ini (only pose_kind lines differ).
- `round-r*-vs-today.txt`, `final-vs-today-lag-trail.txt`: lag/trail per cell vs today.
- `table-final-vs-today.txt`, `table-final-vs-dec18B.txt`, `droop-final-vs-*.txt`, `hold-ratio-final.txt`, `saturation-final.txt`.
- `run-*.txt`: runner output. Logs stay on the PC (results folders r1-r5, ladder).

saturation.py now reads the true turn torque (3 x joint reading / cap, as hold_ratio.py) for torque@cap, plus a true/cap column.
