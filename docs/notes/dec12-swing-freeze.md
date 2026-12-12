# Dec 12 swing freeze: tracking-jump filter dt check

Matthew's Dec 12 2026 08:33 playtest (installed dll 0B4119A8): hard swings froze mid-air for about 1.5 s
("stuck mid-swing", "hitch midair"). Suspect: the controller tracking-jump filter (`mod/HalfSwordVR/src/ctl_jump_filter.hpp`)
measured each step against the predicted-XrTime gap, which sat at the 5 ms floor on reads that were really one
game tick (14-25 ms) apart, so a fast but real hand move looked like a 4000-8000 cm/s tracking jump.

Fix on this branch (d0af7d7): the step allowance uses the LONGER of the predicted-XrTime gap and the real
steady-clock time between reads (still floored at 5 ms, capped at 100 ms). The "tracking jumped" log line now
prints both (predicted and real ms).

Data: the session's mod log (log time t) and its 10 bug-marker replays. Replay column `t` is the same clock as the
log (each replay's rows span the same seconds as its `#log` lines), so no offset is needed. Replay `dt` = that
game tick's interval. The controllers are read once per game tick, so the game tick is the real time between reads.

## (a)+(b) Every filter event in the session, and the new rule

Real tick: from the replay row where the hold bit (valid & 64) turns on, when a replay covers the moment;
otherwise the `dt` of the nearest "Hold: right point held ... dt" line (logged every ~0.5 s).

| log t (s) | hand | event | step cm | filter dt ms | real tick ms (source) | new allowance 3000*real+5 cm | passes new rule | how the hold ended |
|---|---|---|---|---|---|---|---|---|
| 81.254 | R | jump | 23.7 | 5.0 | 14.5 (replay 08-34-35) | 48.5 | yes | 1.50 s, timeout, live 49.1 cm off |
| 529.924 | R | jump | 20.9 | 5.0 | 16.8 (Hold line +0.01 s) | 55.4 | yes | 1.50 s, timeout, live 65.2 cm off |
| 682.219 | R | jump | 20.1 | 5.0 | 21.1 (replay 08-44-40) | 68.3 | yes | 1.51 s, timeout, live 44.2 cm off |
| 686.260 | R | jump | 20.3 | 5.0 | 20.5 (replay 08-44-40) | 66.5 | yes | 1.53 s, timeout, live 78.2 cm off |
| 698.242 | R | jump | 20.7 | 5.0 | 21.4 (Hold line +0.24 s) | 69.2 | yes | 1.51 s, timeout, live 57.1 cm off |
| 706.207 | R | jump | 22.8 | 5.0 | 19.7 (replay 08-44-58) | 64.1 | yes | 1.53 s, timeout, live 65.8 cm off |
| 709.506 | R | jump | 23.5 | 5.0 | 24.0 (replay 08-44-58) | 77.0 | yes | 1.53 s, timeout, live 77.0 cm off |
| 712.867 | R | jump | 61.5 | 11.3 | 24.7 (replay 08-44-58) | 79.1 | yes | 1.51 s, timeout, live 83.8 cm off |
| 719.020 | R | jump | 40.3 | 5.0 | 24.3 (Hold line -0.04 s) | 77.9 | yes | 0.17 s, jumped back then calm, live 124.1 cm off |
| 719.090 | R | jumped again | 30.0 | 5.0 | 24.3 (Hold line -0.11 s) | 77.9 | yes | (same hold) |
| 720.468 | R | jump | 34.3 | 5.0 | 23.7 (Hold line +0.06 s) | 76.1 | yes | 1.51 s, timeout, live 85.7 cm off |
| 723.403 | R | jump | 27.9 | 5.0 | 22.0 (Hold line +0.18 s) | 71.0 | yes | 1.50 s, timeout, live 85.0 cm off |
| 725.685 | R | jump | 21.6 | 5.0 | 24.6 (Hold line -0.04 s) | 78.8 | yes | 0.15 s, jumped back then calm, live 106.6 cm off |
| 725.728 | R | jumped again | 23.8 | 5.0 | 24.6 (Hold line -0.08 s) | 78.8 | yes | (same hold) |
| 728.208 | R | jump | 25.6 | 5.0 | 22.8 (Hold line +0.01 s) | 73.4 | yes | 1.51 s, timeout, live 57.9 cm off |
| 804.240 | R | jump | 22.4 | 5.0 | 25.2 (Hold line +0.22 s) | 80.6 | yes | 1.53 s, timeout, live 82.8 cm off |
| 931.172 | L | jump | 23.6 | 5.0 | 16.6 (Hold line +0.11 s) | 54.8 | yes | 1.53 s, timeout, live 45.2 cm off |
| 931.172 | R | jump | 34.4 | 5.0 | 16.6 (Hold line +0.11 s) | 54.8 | yes | 1.53 s, timeout, live 56.4 cm off |
| 1020.869 | R | jump | 24.9 | 5.0 | 15.8 (Hold line +0.24 s) | 52.4 | yes | 1.51 s, timeout, live 126.7 cm off |
| 1106.441 | R | jump | 22.5 | 5.0 | 14.3 (replay 08-51-39) | 47.9 | yes | 1.50 s, timeout, live 80.2 cm off |
| 1540.692 | R | jump | 22.4 | 5.0 | 13.2 (Hold line -0.09 s) | 44.6 | yes | 1.51 s, timeout, live 94.8 cm off |
| 1558.859 | R | jump | 53.9 | 13.0 | 26.0 (replay 08-59-12) | 83.0 | yes | 1.51 s, timeout, live 75.9 cm off |
| 1614.572 | R | jump | 20.8 | 5.0 | 20.4 (Hold line -0.01 s) | 66.2 | yes | 1.51 s, timeout, live 69.1 cm off |
| 1621.940 | R | jump | 31.4 | 5.0 | 15.0 (Hold line +0.20 s) | 50.0 | yes | 1.50 s, timeout, live 56.6 cm off |
| 1755.837 | R | jump | 21.5 | 5.0 | 19.1 (Hold line -0.18 s) | 62.3 | yes | 1.51 s, timeout, live 62.4 cm off |
| 1960.134 | R | jump | 27.5 | 5.0 | 19.0 (Hold line -0.18 s) | 62.0 | yes | 1.50 s, timeout, live 84.7 cm off |
| 2511.083 | R | jump | 37.0 | 5.0 | no tick reading near (nearest Hold line 49.6 s earlier) | 47.6 at a 14.2 ms tick | yes unless the tick was under 10.7 ms | 1.51 s, timeout, live 11.3 cm off |

- 27 step events (25 holds started, 2 "jumped again"); 25 of the 27 used the 5.0 ms floor as dt. The other two
  (11.3 and 13.0 ms predicted) were still about half the real tick (24.7 and 26.0 ms).
- Every one of the 7 events a replay covers had a real tick of 14.3-24.7 ms, 3-5x the dt the filter used.
- Every step (20.1-61.5 cm) fits the new allowance (44.6-83.0 cm). With the fix none of these 25 holds would have started.
- 23 of 25 holds ran to the 1.5 s cap ("held the longest allowed") with the live pose 44-127 cm away: the hand was
  really somewhere else, i.e. a real swing frozen for 1.5 s. Only 2 ended by "jumped back" (and they were
  also real motion: 40/30 cm and 22/24 cm steps in single ~24 ms ticks).
- Real tick intervals in the session: replays p50 14.4 ms, p99 26.8 ms (min 7.4 ms); Hold lines p50 14.7, p99 31.5, max 33.3 ms.

## (c) Speed headroom (replay ticks, outside held/eased stretches)

Per-tick controller speed relative to the head, step / replay dt, both ticks position-valid, skipping any tick
within 2 of a held one (bit 64). 10 replays.

| hand | ticks | p50 cm/s | p99 cm/s | p99.9 cm/s | max cm/s | ticks over 3000*dt+5 |
|---|---|---|---|---|---|---|
| left | 9406 | 32 | 514 | 1208 | 1751 (24.3 cm in 13.9 ms) | 0 |
| right | 8695 | 51 | 1022 | 1848 | 2634 (22.7 cm in 8.6 ms) | 0 |

The fastest real tick seen is 2634 cm/s before slack; with the 5 cm slack a tick of that length allows 3000*0.0086+5 =
30.8 cm against 22.7 moved. Note the replays only hold the poses that were NOT held, and the fastest parts of these
swings are exactly what the old filter froze, so the true peak is likely a bit higher than 2634. The 5 cm slack adds
333-670 cm/s of headroom at 7.5-15 ms ticks. If a future log shows a hold whose live pose ends far away with a real
tick near 10 ms, raise input_jump_cms first.

## (d) The Dec 10 m13 jump is still caught; replay sweep

`tools/ctl_jump_test` built with MSVC (`cl /std:c++17 /O2 /EHsc /I mod/HalfSwordVR/src main.cpp`). The test feeds the
row time as both clocks, so its dt is the real tick.

m13 (`make_track.py docs/notes/m13-tracking.md`):

```
3634.6357 live step 125.0 HELD STARTED
3635.1897 live step 101.0 HELD JUMPED_BACK
3635.2175 live step  59.4 HELD JUMPED_BACK
3635.2594 live step   6.6 EASE ENDED_CALM
worst output step 24.6 cm, held ticks 45
```

Same as before the change: caught on the first tick, held 0.62 s, released after the jump back.

`run_all.py` over every replay of the Dec 10 playtests (03:22, 03:39, 05:50: 30 files incl. 3 from Dec 9 evening)
and Dec 12 08:33 (10 files), both hands: the only events are the 4 m13 lines above (replay-2026-12-10_06-51-36, right).
0 events in all 10 Dec 12 replays. (The test's "worst output step" is a world step: the large ones in 06-35-38 (144-183 cm) and
06-47-42 (755-818 cm) come with head steps of 167 and 809 cm in one tick, i.e. the whole player moved; head-relative
they are not jumps.) The Dec 12 replays record the filter's
output, so their held stretches are frozen; this sweep shows only that the live ticks would not start new holds.

## Smoke test and install (12-12)

- Built from 1ab6021e (code = d0af7d7): main.dll SHA1 A9C2BC5953A364D0B620151DCE2EEC796AAD8476.
- Smoke test on a test copy (offscreen; other test games were running, so every case ran SLOW at 2-38 fps):
  walk_sword 1/1 pass (sword stayed in hand); swing_cmp_bastard and swing_cmp_axe: held_r and no-runaway-spin pass,
  lag_r over 20 cm (65.6 at 3.5 fps, 20.06 at 38 fps), the 4 chain checks fail as expected for weapons with no chain.
  No crash, no filter events (the pretend headset does not read controllers, so the filter itself is not exercised here).
- INSTALLED 2026-12-12 16:07Z over 104E216E, Half Sword and SteamVR closed. Backup folder
  backup-2026-12-12T160730Z-install-64s83t-1ab6021e (dll 104E216E, ini CDE209DC, GameProgress E14DEC49, Settings 40DD6EF5).
  His ini not edited; it has the defaults input_jump_filter=1, input_jump_cms=3000, input_jump_slack_cm=5,
  input_jump_calm_ticks=3, input_jump_hold_max_s=1.5, input_jump_ease_s=0.1.
