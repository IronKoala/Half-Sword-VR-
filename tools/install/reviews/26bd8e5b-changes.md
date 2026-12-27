# Install change list: 255cbc1a -> 26bd8e5b

1 commits from 1 thread(s).

## What changed

**direct on candidate**
- Live in-game weapon tuning editor (26bd8e5b)

## Settings

Mod defaults in code (apply when his ini has no line for the key):
- `tuner_distance_m` new = `0.6`
- `tuner_input` new = `1`
- `tuner_left_m` new = `0.22`
- `tuner_open_hold_s` new = `0.6`
- `tuner_width_m` new = `0.40`

Default ini (new installs / missing keys):
- `tuner_distance_m` new = `0.6`
- `tuner_input` new = `1`
- `tuner_left_m` new = `0.22`
- `tuner_open_hold_s` new = `0.6`
- `tuner_width_m` new = `0.4`

His ini: not compared (no --ini-before/--ini-after given).

## Off by default (the rig can't test these yet)

- none

## What to watch while you play

- Hold both stick clicks about half a second: the tuning panel should open ahead and to your left. If it doesn't show, or the game hitches when it opens, say so (the headset layer could not be tested on the rig).
- While it is open the sticks don't move you: close it the same way.

## Checks

- Release gate: RERUN (C:\HalfSword\VR\private\gate-26bd8e5b-3\gate.md)
- Independent Review: OK (tools/install/reviews/26bd8e5b.md)

## Gate note

Three gate runs on this dll (private\gate-26bd8e5b, -2, -3). Every case passed its checks in runs 1 and 3. foe_vr_hits ran only SLOW in the
full gate (61 fps, checks 3/0 passed). Run alone it passed at 71.8 fps (private\foe-26bd8e5b). Run 2 had one grab_chest10 miss
(grab_close_r 4.2 vs < 4). Run 3x on each dll it read 1.9/0/1.2 installed and 2.0/5.7/1.1 here, a flaky check, and the grab code is untouched.
The ladder cells match the installed dll e7cea09b on the same copy and ini (private\ladder4-*). The CHANGED cells are the Dec 18 refit, which is already installed.
