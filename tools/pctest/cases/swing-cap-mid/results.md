# swing-cap-mid results (2026-12-12)

## Round 2: nearer point (the installed rule)
mid=1 now turns about whichever of the main grip and the hands' midpoint is nearer the centre. The unmerged build was FAD8EDBD
(suite-list-v2-2026-12-12T163245Z, 12 cases, all 65-72 fps).
- Normal grip, both hands on: mid=1 is 2.07-2.10 rad/s at 103 cm, the same as mid=0's 2.10. The SwingCap line says "inertia
  about the grip (nearer than the hands' midpoint) 5.244 kg m^2, centre 103 cm out".
- Butt grip: mid=1 is 1.76-1.78 rad/s at 116 cm ("hands' midpoint 6.29-6.37 kg m^2"). mid=0 is 1.27-1.30 at 142 cm.
- The fails are the rig's only (the left grab missed in 5 of 8 normal-grip runs; stamina before the flurry read 70-81).
- Merged with uuk4ud f99f919a: c1d3d47a + 5a011b4b. The w/v/r test reads now share one branch, because the merge pushed
  script_value past MSVC C1061. That dll is EA011568. Checked with merged_mid x2 (2.10, two hands held, spin 254-363) and
  merged_butt_mid (1.76, held). One butt run spun at 1422 deg/s; old-rule butt runs spun up to 961, so the rig does this. Two
  more butt runs at 10-12 fps did not slide (94 cm) and held.
- INSTALLED 2026-12-12 16:46Z: EA01156821AF453C30DC882A7AEC9E0FDB5E906A, CRC32 F91C0B38, over 81881312 (uuk4ud). Ini untouched.
  The dll, ini and save were backed up first (the private backup folder of 2026-12-12T164629Z).

## Round 1: midpoint always

Test build: branch claude/project-thread-3m2zu7 7d548cf4 (de05ad7d mid-point cap + the turn point's distance to the centre as
`swing_cap_r_l/r` and in the SwingCap line), main.dll SHA1 8D680C98E64C8D06FD013A91D250CA444A62C5CE. Test copy C:\HalfSword\VR\tests\pjl86y.
Min Willie (Muscle Rate -1), pollaxe (3.73 kg). Runs: HSVR-Private\suite-list-2026-12-12T161830Z (all 8 cases) and
suite-list-rerun-2026-12-12T162729Z (game-grip cases again). Other copies ran at the same time, so most cases are SLOW (25-68 fps);
the reads below are cap values from the mod's own maths, which fps does not change.

## Game grip, left hand 12 cm below the right (toward the butt)

| case | two hands | turn point to centre (cm) | cap turn (rad/s) | two_turn_mean | two_spin_max (deg/s) |
|---|---|---|---|---|---|
| old_r4 (mid=0) | yes | 102.7 (main grip) | 2.08-2.09 | 95 | 271 |
| mid_r1 (mid=1) | yes | 115.3 (midpoint) | 1.70-1.75 | 116 | - |
| mid_r2 (mid=1) | yes | 115.8 | 1.77 | 100 | - |
| mid_r3 (mid=1) | yes | 115.5 | 1.77-1.78 | 90 | 206 |
| old_r1/r2/r3, mid_r4 | no (rig's left grab missed) | 102.7 | 2.08-2.10 | - | - |

With the second hand nearer the butt than the main hand, the midpoint is FURTHER from the centre (103 -> 115 cm), so mid=1 LOWERS
the cap here by ~15% (2.09 -> 1.77 rad/s). The coordinator expected a modest rise. That only happens when the second hand is
toward the head.

## Butt grip: left above the right, then the haft pulled up through the right hand (right trigger held)

| case | after the slide: turn point to centre (cm) | cap turn (rad/s) | two hands after flurry | two_spin_max |
|---|---|---|---|---|
| butt_old_r1 (mid=0) | 116.4 (main grip; the slide went less far this run) | 1.76 -> 1.16-1.55 during flurry | yes | 961 |
| butt_old_r2 (mid=0) | 142.2 (main grip) | 1.25-1.30 | yes | 356 |
| butt_mid_r1 (mid=1) | 116.0 (midpoint) | 1.77 | yes | 497 |
| butt_mid_r2 (mid=1) | 115.4 (midpoint) | 1.77-1.78 | yes | 290 |

Like-for-like (r2, the same slide): mid=1 raises the cap from 1.30 to 1.78 rad/s (x1.37). The SwingCap lines say "inertia about
the hands' midpoint 6.277 kg m^2, centre 115 cm out" with mid=1, against "about the grip 8.851 kg m^2, centre 142 cm out" with
mid=0. The playtest's x1.55 (2.2 -> 3.4) needs the hands further apart than this rig gets them. (The playtest's 2.2 rad/s was at a
full stamina bar on a different body; these runs are min Willie.)

## Pass / fail
- No breakage: every case where both hands took it kept both through the flurry, with no wild spin. Mid spins were 206-497
  deg/s and old spins 271-961.
- The fails are the rig's, not the build's: the left hand's grab missed in 4 of 8 game-grip runs (the first case of a launch
  mostly), and "stamina > 90 before the flurry" read 70-81.
- Open question for Matthew: with the midpoint rule, holding a polearm with the second hand nearer the butt is now capped ~15%
  tighter than before. A "never below the main-grip cap" variant (turn about whichever point is nearer the centre) would keep the
  butt-grip gain and leave other holds as they were.
