# c6c8qm round 1: stuck swords hammering doors

Matthew's Dec 13 evening playtest (6:24-7:12 PM CT): at the Abyss cellar doors a sword that caught on the door's lock or handle
ended up flapping around 1-2.5 m from his hand, beating on the door, the walls and the floor, and twice he lost the sword
("It cost me my sword"). This round reads the mod's own log of that session and runs the new stuck-rearm rig.

Sources: the mod log of that session (log time = recording time + 71.67 s) and its per-frame flight log (hold lag, hold force,
held item's grip point, controller, feet, every frame).

## What the log shows (10 lodges in log t 2423.5-2465 and 2674.5-2696.5)

"Lag" = how far the held point was from the controller (flight log `r_lag_cm`, every frame); "grip over feet" = height of the
sword's grip above his lower foot (flight log).

| # | lodged (log t) | in | game let it go | stop back ("Stuck: ... out") | lag in the stuck tick -> next frame | afterwards |
|---|---|---|---|---|---|---|
| 1 | 2424.145 | door C_4 lock (no body) | 2424.170 | 2424.564, item 34.5 cm off | 14.7 -> 163.4 cm | back to 35 cm in 0.4 s |
| 2 | 2425.175 | a zombie's collarbone (real flesh) | 2425.280 | 2425.285, 18.1 cm | 30 -> 18 cm | normal |
| 3 | 2426.735 | the floor (no body) | 2426.761 | never | 27.7 -> 124.2 cm | 125-152 cm off, grip 29-35 cm UNDER the floor for 4.1 s, then dropped (sword lost) |
| 4 | 2447.929 | door C_4 handle (no body) | 2447.950 | never | 20.0 -> 132.1 cm | 183-242 cm off for 3.5 s |
| 5 | 2451.726 (stop still off from #4) | the floor (no body) | 2451.749 | never | 106 -> 153 cm | 123-203 cm off, grip 20-38 cm under the floor for 8 s, then dropped ("cost me my sword") |
| 6 | 2675.782 | door C_6 lock | 2675.809 | 2675.976, 36.1 cm | 7.1 -> 124.5 cm | back in 0.17 s |
| 7 | 2680.143 | door C_6 lock | 2680.171 | 2683.810, 38.5 cm | 34.8 -> 123.3 cm | 254 cm at 2680.56, 127-207 cm for 3 s; two door hits (impulse 820, 1177) |
| 8 | 2685.338 | door C_6 lock | 2685.365 | 2685.671, 30.4 cm | 33.1 -> 221.5 cm | back in 0.3 s |
| 9 | 2686.976 | door C_6 lock | 2687.003 | 2692.282, 39.7 cm | 18.5 -> 217.6 cm | 186-209 cm off for 2 s, still 102 cm at 2691.8 |
| 10 | 2695.033 | door C_6 lock | 2695.059 | 2695.754, 40.0 cm | 6.3 -> 173.4 cm | 236 cm, then four door hits (impulse 277-1000) |

### What threw the sword out

Not the hold's spring after the game let go. In every lock/handle/floor lodge the jump happens in the single physics step in
which the game's stuck joint exists, before the game's own "Release Constraint" call. The log proves the order: the mod's
"drawn hand not put on its item: the skeleton's hand is N cm from the grip" line is printed between the stuck tick and the
release (2424.153 175.6 cm, 2426.743 132.2, 2447.938 152.2, 2675.786 136.4, 2680.147 95.1, 2685.343 185.3, 2695.038 184.5),
and the release lines still carry the stale lag of the stuck tick. All of these lodges are the game's joint with "hitting body 0,
distance 0.0": pinned to nothing (door lock or handle, floor), not to a foe. In that one step the sword moves 1.0-2.2 m, mostly
down (grip from 110-128 cm above his feet to 15-38 cm); twice it went through the floor, with floor hits of impulse
15000-51000 in that same step.

No mod velocity set, no yank and no drawn-hand ride in those steps: the drawn hand is explicitly not put on the item, there
are no yank lines, and the "weapon N cm behind ... velocity set" lines are the hold's once-a-second far-behind report, starting
0.5 s later with small speeds. After the release only the soft stuck spring (221-501 N/m) acts; from under the floor it never
brings the sword back.

### Verdict on the hypothesis

- "The stop stayed off after release because the item was over 40 cm out": **confirmed**. all 9 lock/handle/floor lodges were
  let go with the item 123-222 cm out (first frame after); three never got a "back" line before he dropped the sword, two took 3.6 and 5.3 s.
- "Then it hung 0.8-2.2 m out hammering": **confirmed, with a correction**: 1.0-2.5 m out, and the distance is made inside the
  game's one-step stuck joint (while the mod's stop is already off), not by drift after the release. Re-arming the stop at
  release (this branch) shortens the time out; it does not stop the jump itself. Keeping the stop on for lodges with no body
  (door, wall, floor; the game frees those within ~25 ms anyway) would stop the jump: suggested for round 2.

## Rig: stuck-rearm (branch tip 7fef19f0, dll SHA1 f2a615fa)

`tools/pctest/cases/stuck-rearm/list.txt`, run twice on one test copy (6 cases a run: 3 with the old behaviour,
`pose_stuck_rearm_cm_s=0`, 3 with the new default). Every case passed its steps (2/2) at 70-72 fps. Cuts into the passive
test-room foe; the thrusts never lodged in either run.

### sum_rearm.py (let-gos with the item more than 40 cm off)

| run | case | lodges | let-gos | past 40 cm | re-lodged while out | worst at let-go / most off / s to back inside |
|---|---|---|---|---|---|---|
| 1 | old_cut_1 | 2 | 2 | 0 | 0 | - |
| 1 | old_cut_2 | 5 | 5 | 2 | 0 | 64 / 64.2 cm / 0.07 s |
| 1 | new_cut_1 | 3 | 3 | 1 | 0 | 43 / 46.0 cm / 0.03 s |
| 1 | new_cut_2 | 3 | 3 | 0 | 0 | - |
| 2 | old_cut_1 | 1 | 1 | 0 | 0 | - |
| 2 | old_cut_2 | 3 | 3 | 0 | 0 | - |
| 2 | new_cut_1 | 4 | 4 | 1 | 0 | 59 / 60.3 cm / 0.07 s |
| 2 | new_cut_2 | 2 | 2 | 2 | 0 | 56 / 56.1 cm / 0.07 s |

No case had the item out for more than 1 s. All 4 new let-gos past 40 cm were back inside within 0.03-0.07 s, none lodged
again while out.

### sum_wound.py (the game's stuck joint force per stuck tick)

| run | launch | stuck ticks | F median | F p90 | F max | F over 150 | in bone |
|---|---|---|---|---|---|---|---|
| 1 | old | 71 | 43 | 71 | 95 | 0 | 0 |
| 1 | new | 23 | 35 | 89 | 108 | 0 | 0 |
| 2 | old | 38 | 41 | 80 | 97 | 0 | 0 |
| 2 | new | 72 | 56 | 107 | 142 | 0 | 0 |

Run 2's higher new numbers all come from one lodge (new_cut_1, log 36.32-36.60): it started with the stop fully on and the
item 0.5 cm off, then the hand pulled away while the game held the blade (lag 0.5 -> 56.8 cm) and F rose to 107-142 with the
lag. The change only acts after the game lets a blade go, and it cannot touch a lodge that starts 0.5 cm off, so this is
lodge-to-lodge spread (how far the arm pulls during a lodge), not the change. Old run 1 had the same kind of lodge (64 cm
let-go). No tick in either build reached 150 or locked in bone.

### "Stuck:" lines, one old and one new case

Old (run 1, old_cut_2), every line:

```
[   55.458] Stuck: ModularWeaponBP_C_2147479837 is lodged in a body: his arm holds it with flat's own spring (gain 1.00) until it is out (pose_stuck_flat)
[   55.458] Stuck: ModularWeaponBP_C_2147479837 lodged: its hold's 40 cm stretch stop is off while the game holds it (item 11.9 cm off)
[   55.902] Stuck: ModularWeaponBP_C_2147479837 let go: its hold's stretch stop stays off until it is back inside 40 cm (item 64.2 cm off)
[   55.971] Stuck: ModularWeaponBP_C_2147479837 out: its hold's stretch stop is back (item 38.8 cm off; 0.07 s after the game let it go, at most 64.2 cm off meanwhile)
[   56.583] Stuck: ModularWeaponBP_C_2147479837 is lodged in a body: his arm holds it with flat's own spring (gain 1.00) until it is out (pose_stuck_flat)
[   56.583] Stuck: ModularWeaponBP_C_2147479837 lodged: its hold's 40 cm stretch stop is off while the game holds it (item 44.5 cm off)
[   56.596] Stuck: ModularWeaponBP_C_2147479837 let go: its hold's stretch stop stays off until it is back inside 40 cm (item 44.3 cm off)
[   56.735] Stuck: ModularWeaponBP_C_2147479837 out: its hold's stretch stop is back (item 39.7 cm off; 0.14 s after the game let it go, at most 50.6 cm off meanwhile)
[   58.194] Stuck: ModularWeaponBP_C_2147479837 is lodged in a body: his arm holds it with flat's own spring (gain 1.00) until it is out (pose_stuck_flat)
[   58.194] Stuck: ModularWeaponBP_C_2147479837 lodged: its hold's 40 cm stretch stop is off while the game holds it (item 21.9 cm off)
[   58.235] Stuck: ModularWeaponBP_C_2147479837 let go: its hold's stretch stop stays off until it is back inside 40 cm (item 26.3 cm off)
[   58.236] Stuck: ModularWeaponBP_C_2147479837 out: its hold's stretch stop is back (item 26.3 cm off; 0.00 s after the game let it go, at most 26.3 cm off meanwhile)
[   61.319] Stuck: ModularWeaponBP_C_2147479837 is lodged in a body: his arm holds it with flat's own spring (gain 1.00) until it is out (pose_stuck_flat)
[   61.319] Stuck: ModularWeaponBP_C_2147479837 lodged: its hold's 40 cm stretch stop is off while the game holds it (item 7.8 cm off)
[   61.458] Stuck: ModularWeaponBP_C_2147479837 let go: its hold's stretch stop stays off until it is back inside 40 cm (item 26.5 cm off)
[   61.458] Stuck: ModularWeaponBP_C_2147479837 out: its hold's stretch stop is back (item 26.5 cm off; 0.00 s after the game let it go, at most 26.5 cm off meanwhile)
[   62.360] Stuck: ModularWeaponBP_C_2147479837 is lodged in a body: his arm holds it with flat's own spring (gain 1.00) until it is out (pose_stuck_flat)
[   62.360] Stuck: ModularWeaponBP_C_2147479837 lodged: its hold's 40 cm stretch stop is off while the game holds it (item 7.6 cm off)
[   62.499] Stuck: ModularWeaponBP_C_2147479837 let go: its hold's stretch stop stays off until it is back inside 40 cm (item 28.8 cm off)
[   62.499] Stuck: ModularWeaponBP_C_2147479837 out: its hold's stretch stop is back (item 28.8 cm off; 0.00 s after the game let it go, at most 28.8 cm off meanwhile)
```

New (run 2, new_cut_1), every line:

```
[   30.168] Stuck: ModularWeaponBP_C_2147481376 is lodged in a body: his arm holds it with flat's own spring (gain 1.00) until it is out (pose_stuck_flat)
[   30.168] Stuck: ModularWeaponBP_C_2147481376 lodged: its hold's 40 cm stretch stop is off while the game holds it (item 29.1 cm off)
[   30.182] Stuck: ModularWeaponBP_C_2147481376 let go: its hold's stretch stop is back (item 31.4 cm off)
[   34.099] Stuck: ModularWeaponBP_C_2147481376 is lodged in a body: his arm holds it with flat's own spring (gain 1.00) until it is out (pose_stuck_flat)
[   34.099] Stuck: ModularWeaponBP_C_2147481376 lodged: its hold's 40 cm stretch stop is off while the game holds it (item 5.4 cm off)
[   34.252] Stuck: ModularWeaponBP_C_2147481376 let go: its hold's stretch stop is back (item 28.6 cm off)
[   35.113] Stuck: ModularWeaponBP_C_2147481376 is lodged in a body: his arm holds it with flat's own spring (gain 1.00) until it is out (pose_stuck_flat)
[   35.113] Stuck: ModularWeaponBP_C_2147481376 lodged: its hold's 40 cm stretch stop is off while the game holds it (item 5.6 cm off)
[   35.224] Stuck: ModularWeaponBP_C_2147481376 let go: its hold's stretch stop is back (item 22.8 cm off)
[   36.322] Stuck: ModularWeaponBP_C_2147481376 is lodged in a body: his arm holds it with flat's own spring (gain 1.00) until it is out (pose_stuck_flat)
[   36.322] Stuck: ModularWeaponBP_C_2147481376 lodged: its hold's 40 cm stretch stop is off while the game holds it (item 0.5 cm off)
[   36.599] Stuck: ModularWeaponBP_C_2147481376 let go: its hold's stretch stop is back at 60.1 cm (item 59.1 cm off), closing to 40 cm at 300 cm/s
[   36.668] Stuck: ModularWeaponBP_C_2147481376 out: back inside its hold's 40 cm stretch stop (item 46.2 cm off; 0.07 s after the game let it go, at most 60.3 cm off meanwhile)
```

### Verdict

**Passes.** With the change the stop comes back in the same tick the game lets go, and any item past 40 cm is pulled back
inside within 0.07 s with no new lodge on the way; the stuck joint's force is unchanged in kind (no tick over 150 in either
build). Limits: the test room's foe only throws the blade 46-64 cm out, far short of the 1.2-2.2 m door jumps, and the jump
itself happens inside the game's one-tick stuck joint, before the let-go, so this change shortens how long a door-stuck sword
hangs out; it does not stop the jump. Keeping the stop on for lodges in no body (doors, walls, floor) would, and is the
suggested round 2.
