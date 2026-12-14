# puhxap r3: flat vs VR blows that reach his neck

Build: main.dll 25AA5979 (branch tip, mod/ at a548b0a7). Test copy C:\HSTest\puhxap, offscreen.
List `tools/pctest/cases/neck-blow/list-r3.txt`, run twice:
flat_neck_long33 / long36 / long37 (the flat 45/72 swing block repeated 3x, foe put 33/36/37 cm
in front, guard held + mouse down so the edge comes in at neck height) and vr_neck_45
(vr_45 with arm + stamina trace).

Results: run 1 all pass. Run 2 all pass, but long36 and long37 were flagged SLOW
(52.4 and 63.7 fps; the weight ladder was running on WL1/WL2 at the same time).

## Every swing that took Neck Health (both runs)

| run | case | t | neck contacts / all contacts | swing length | first neck contact | Neck Health |
|---|---|---|---|---|---|---|
| 1 | flat 33 | 34.79 | 1 / 5 | 0.45 s | 180 cm/s, impulse 0 | 100 -> 99.46 |
| 1 | flat 33 | 37.16 | 1 / 1 | one tick | 1238 cm/s, impulse 96 (neck_02) | 100 -> 94.39 |
| 1 | flat 33 | 40.29 | 1 / 12 | 0.13 s | blade (Head part) 191 cm/s, impulse 255, cut 82 | 100 -> **0** in that one contact |
| 1 | flat 33 | 42.21 | 2 / 6 | 0.06 s | guard 864 cm/s | 100 -> **0, snapped** |
| 1 | flat 37 | 55.07 | 1 / 3 | 0.013 s | blade 1357 cm/s, impulse 1810, cut 79 | 100 -> **0, snapped** |
| 2 | flat 37 | 60.78 | 1 / 9 | 0.16 s | blade 623 cm/s, impulse 831, cut 54 | 100 -> **7.5** |
| 1 | VR 45 | 35.32-35.48 | 19 / 38 | 0.18 s | pommel 204 cm/s, impulse 0 | 100 -> 78.6 (about 0.6-2.7 a contact) |
| 2 | VR 45 | 38.11-38.23 | 18 / 30 | 0.13 s | 374 cm/s, impulse 0 | 100 -> 89.0 (0-3 a contact) |
| 2 | VR 45 | 39.01 | 3 / 14 | 0.18 s | 322 cm/s, impulse 0 | 100 -> 96.1 |

Flat runs 1/2 of long36 and run 2 of long33: the blade never reached his neck (spawn luck).
VR 45 run 2 at 37.48-37.51: three pommel contacts on neck_01/02 at 277-694 cm/s, impulse 0, took nothing.

Across all contacts (any bone), contacts with impulse > 0: flat 33 run 1 49 of 133, flat 37 run 1 140 of 369, flat 37 run 2 86 of 158 (max 2271-6894).
VR 7 of 70 (run 1) and 17 of 119 (run 2).

## The weapon during the contact

**Flat (game hand joint, ArmTrace).**
- The game's hand is 43-92 cm and 60-170 deg off its target while the blade lands.
- The weapon spins at 765-1680 deg/s.
- It keeps going through him: the contacts after the neck hit are at 700-9300 cm/s (60.78), or 1997 cm/s on spine_05 (40.29).
- It does not bounce back. One or two neck contacts carry a cut of 54-82, and that one contact does it.

**VR (hold, HoldSpike / Hold lines).**
- The controller target keeps going, but the weapon stops on him:
  - trail grows 22 -> 44 cm (run 1) and up to 47.5 cm (run 2);
  - hold pull 222-759 N;
  - turn capped at 17.4 N m (the joint reads 27-62 N m, x1.5-x3.8 over the cap);
  - the item turns at 1-11 rad/s against a target of 0 rad/s.
- The body hand itself stays within 2-7 cm of its target.
- The weapon presses and grinds on him at 110-460 cm/s rather than passing through:
  - 18-19 neck contacts, each taking 0.4-3;
  - no contact over about 914 cm/s;
  - every VR neck contact in both runs was a non-blade part: run 1 32 Pommel; run 2 19 Guard, 8 Grip, 6 Pommel. None was the blade (Head part), and all were impulse 0 with cut 0.
- Run 2 at 38.244: the blade "stays in the wound" (stab stick) while it grinds.

## Read

- Flat snaps come from ONE fast cutting contact: blade at 600-1400 cm/s with real impulse, or a guard at 864 cm/s. The arm is far behind its target, so the game's arm drive is pulling at full strength and the blade passes through.
- In VR the same reach gives a slow grind: many contacts, each worth 1-3 Neck Health, the weapon held back by the turn cap with the trail growing, and every neck contact is the pommel, grip or guard, never the blade.
- So VR loses to flat at the moment of contact: the speed and cut of the first neck contact. It does not lose on the number of contacts.

Files:
- `results-run1/2.csv`
- `runN-neck-swings.txt`: every swing summary line that touched a neck, per case.
- Filtered logs of each window above: blows, ArmTrace, StaminaTrace, HoldSpike, Hold, Blocker.
