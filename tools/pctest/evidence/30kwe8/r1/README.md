# 30kwe8 round 1 evidence

Source session: Matthew's Dec 13 playtest, game launched 2026-12-13 18:23:27 local (CT); log t 0 = that time.
Mod build in that session: dll 7FF5EB84 (built Dec 13 2026 16:00:45).

Mapping: rec time (OBS recording 2026-12-13 18-24-39.mp4) = log t - 72.0 s.
So the queue's door window log t 2509.4-2515.4 = rec 40:37-40:43 (log 2495-2525 = rec 40:23-40:53).

## Files

| file | lines | from |
|---|---|---|
| log-2495-2525.txt | 4236 | HalfSwordVR.log (73,101,520 bytes, the session's whole mod log): every line with t 2495.0-2525.0, verbatim (no continuation lines exist in the log; every line has a t stamp) |
| log-fist-session.txt | 5414 | same log, every line containing `Fist`, `fist` or `slap` (grep -E 'Fist\|fist\|slap') |
| log-hand-stop-session.txt | 6322 | same log, every line containing `stopped by the world` or `Blocker:` |
| replay-2026-12-13_19-05-29.csv | 3647 | Mods\HalfSwordVR\replays\replay-2026-12-13_19-05-29.csv (1,603,697 bytes), whole file. mark_t 2516.66, 10 s before / 5 s after = log t 2506.66-2521.66. The only replay covering any of 2495-2525 (the one before, 19-04-22, ends ~2455; the one after, 19-06-20, starts ~2558). |

check_private.py: passes. It tripped on 22 tokens in log-hand-stop-session.txt of the form `@NNN` (a contact range of three digits after an at-sign); in those 22 only, the `@` was replaced with `[x]` (so `c3 [x]122-133 cm`). Nothing else was changed. The same lines in log-2495-2525.txt did not trip (its `@` tokens are not 3-digit).
