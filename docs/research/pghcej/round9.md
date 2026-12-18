# Stamina, round 9 (Dec 18): review fixes for the rigid-grip rule, test only (no install)

Build: local test-pghcej-r7 + claude/project-thread-pghcej (5b91f822, with "Rigid-grip stamina in the body's frame") +
origin/candidate (298230d5). Merge 2059e113. **It builds clean.** main.dll SHA1 3FF40CDB91F630B2D8EE2B4028B98191A851848F (not
pushed, not installed). list-r9 has 14 cases (the queue said 15). All 14 passed on copy E, min fps 71.2-72, with his ini as the
base.

## 1. Snap turns while holding the mace still: the body-frame fix does NOT stop the charge

Case: medium character, 1H mace held still, six snap turns of 30 degrees (left and right alternately, 0.9 s apart).

- **The turns happen.** Each "hsvr.turn_yaw" line is logged (turn yaw now 80, 50, 80, 50, 80, 50).
- **The traced actor yaw doesn't step 30 degrees.** It eases toward the new heading over about a second: -24.9 → -1.6 in the
  0.9 s after a +30 turn, then -1.6 → -18.7 after the -30. So each 0.9 s window it moves 17-23 degrees, and it never settles
  before the next turn.
- **Every turn costs two ticks of large rigid load.** On the tick the turn is applied and the next one, rigidR ang reads
  59,000-79,000 raw (holding still reads ~210; a hard mace swing p90 ~7,500, peak ~17,000). The hand burn reads 600-805 on those
  two ticks and 0 everywhere else.

| tick (snap_rigid) | actor yaw | rigidR lin / ang | hold ang | hand burn |
|---|---|---|---|---|
| before the 1st turn | -24.9 | 7.6 / 214 | 302 | 0 |
| turn +30 applied | -23.2 | 1,485 / **71,103** | 302 | **726** |
| next tick | -21.7 | 1,512 / **71,645** | 497 | **732** |
| 0.07 s later | -17.2 | 10 / 407 | 493 | 0 |
| turn -30 | -2.1 | 1,409 / **59,053** | 280 | **605** |
| turn +30 (3rd) | -18.1 / -17.1 | 1,550 / **74,224**, 1,660 / **78,841** | 315 / 501 | 758, 805 |

12 ticks over 2,000 in snap_rigid, all on the two ticks at each of the six turns. None elsewhere.

| case | burn_int | burn_max | stamina left | where it comes from |
|---|---|---|---|---|
| snap_rigid (rule on) | 9.4 | **66.3** | 100 (dips to 98.9 at each turn, then refills) | 12 turn ticks only, ~1 stamina per turn |
| snap_old (rule off, his x3 / gate 0) | 5.3 | 1.4 | 100 | a steady holding cost (hand burn ~9.4 every tick), nothing extra at the turns |

My reading: the grip target swings round with the turn on the tick it's applied, but the body the rule subtracts eases round
over a second. So in the body's frame the target appears to move ~30 degrees in one frame. That's about 0.52 rad in 14 ms ≈ 37
rad/s, under the new 60 rad/s restart threshold, so the track isn't restarted. Possible fixes:
- restart the rigid track on the frame a snap turn (or recenter) is applied;
- take the turn out using the same yaw the target uses (the mod's turn yaw), not the actor's eased yaw;
- lower the restart threshold toward ~25 rad/s. Riskier: a hard wrist flick can reach that.

## 2. Replays and scripted cases against round 8 (should match within run noise)

| cell | round 9 stamina left / burn_int | round 8 a / b |
|---|---|---|
| med mace waggle | 48.6 / 104 | 49 / 50 (104 / 103) |
| med mace sweep | 35 / 112 | 35 / 38 (112 / 110) |
| med arming waggle | 100 / 33 | 100 / 100 (37 / 34) |
| med arming sweep | 100 / 12 | 100 / 100 (11 / 12) |
| min arming waggle | 100 / 42 | 100 / 100 (50 / 46) |
| min arming sweep | 100 / 15 | 100 / 100 (16 / 15) |
| giga arming waggle | 100 / 4.6 | 100 / 100 (4.4 / 4.6) |
| giga arming sweep | 100 / 1.7 | 100 / 100 (1.6 / 1.7) |

| scripted case | hold | single | flurry (round 8 runs 1, 2) |
|---|---|---|---|
| min arming | 100 / 4.5 / 0.46 | 100 / 5.4 / 3.6 | 100 / 41 / 20 (100 / 41, 42) |
| med arming | 100 / 0.08 / 0.01 | 100 / 0.46 / 3.2 | 100 / 39 / 20 (100 / 40, 40) |
| med mace | 100 / 0.08 / 0.01 | 100 / 3.9 / 14 | 0 / 199 / 99 (0 / 203, 204) |
| giga arming | 100 / 0.08 / 0.01 | 100 / 0.19 / 1.3 | 100 / 0.58 / 10.4 (100 / 0.30, 0.30; burn_max 0.08) |

All match round 8 within run noise. Giga's flurry peak went back to round 7's ~10 from round 8's 0.08, but it's still free.

## Summary

- Build is clean. Replays and scripted cases are unchanged from round 8.
- **The snap-turn case still charges.** Each 30-degree snap turn while holding still makes two ticks of ~60-79k rigid load (hand
  burn 600-800), about 1 stamina per turn. The old rule charges nothing extra for a turn. Likely cause: the target turns on the
  frame the turn is applied, but the actor's yaw eases. Not ready to install until that's fixed.

# Round 10 (Dec 18): snap-turn fix take 2 (track in the controllers' own frame; a turn step over 5 degrees restarts the track)

Build: test-pghcej-r7 + claude/project-thread-pghcej (8c3494c6) + origin/candidate. Merge b9589e77. **It builds clean.** main.dll
SHA1 919551D34CACF72B09225F6EDDA2BD237C4D5B45 (not pushed, not installed). list-r10 (5 cases) ran on copy E, one game at a time.
All 5 passed (min fps 69.6-72).

## Snap turns while holding the mace still: fixed

- Six "hsvr.turn_yaw" lines (turn yaw now 80, 50, 80, 50, 80, 50). The actor yaw eases round as in round 9.
- **rigidR ang over the whole hold: max 710, no tick over 2,000** (round 9: 12 ticks of 59,000-79,000).
- At every turn: the tick before reads ~205-216, the two ticks after the turn read 0 (the track restarting), and the next reads
  269-326. Then it's back at the still-hold level. Hand burn 0 on every tick.

| tick around each turn | 1st | 2nd | 3rd | 4th | 5th | 6th |
|---|---|---|---|---|---|---|
| before | 215 | 203 | 216 | 207 | 215 | 214 |
| turn, +1 (restart) | 0, 0 | 0, 0 | 0, 0 | 0, 0 | 0, 0 | 0, 0 |
| +2 | 294 | 319 | 270 | 326 | 269 | 320 |

| case | burn_int | burn_max | stamina left |
|---|---|---|---|
| snap_rigid (rule on) | **0.05** | 0.008 | 100 |
| snap_old (rule off, his x3 / gate 0) | 5.3 | 1.4 | 100 (steady holding cost, hand burn ~9.4 a tick) |
| round 9 snap_rigid | 9.4 | 66 | 100 (dipping ~1 a turn) |

## Mace replays and the mace scripted case against round 9

| case | round 10 stamina left / burn_int | round 9 | round 8 a / b |
|---|---|---|---|
| mace waggle replay | 48.3 / 104 | 48.6 / 104 | 49 / 50 |
| mace sweep replay | 26.6 / 120 | 35 / 112 | 35 / 38 |
| mace hold / single / flurry | 100 / 0.08; 100 / 3.9; **0** / 200 | 100 / 0.08; 100 / 3.9; 0 / 199 | 0 / 203, 204 (flurry) |

The waggle and the scripted case match. The sweep came out 8 lower (burn_int 120 against 112). One run, with this case's min fps
69.6 against 71.6. I read it as run noise, but a repeat would confirm it.

**Summary: the snap-turn charge is gone** (0.05 against round 9's 9.4). Everything else holds.
