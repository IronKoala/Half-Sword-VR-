# fyu1tc round 39: do cut-off parts ever drop off in flat, and does VR match? (installed build, no install)

Matthew asked: "But don't the limbs fall off sometimes?"

**Yes. In flat, a leg cut at the thigh always drops off within about a second, and VR now does exactly the same.**
- In both modes, a cut-off forearm, lower leg or foot stays hanging from the stump for the whole test.
- In both modes, a cut-off thigh (the whole leg) tears away 0.7-1.0 s after the cut and lands on the floor.
- No part drops in VR that stays in flat, and none stays in VR that drops in flat.

## Build and conditions

- Installed dll: **1DC620CA**, the usa0lp build 988019f installed at 18:15Z. It contains this thread's fixes (0841bdb8), so I tested that installed dll as it is.
- Nothing was built and nothing was installed.
- Frame order: pose_post_physics=0, as in Matthew's ini (the test copies otherwise carry 1).
- Load: no other test game was running (00:22Z).
- Half Sword was not running. All 24 runs passed their checks at 69.2-71.7 fps.

## Per part and mode (3 runs each)

The test watches 4.6 s after the cut, so the last distance is at about 4.6 s, not 5 s.

"Peak hold force" is the mod's own read-out of the hold. Its scale is not the game's threshold scale: a thigh hold tears at about 700-780 on this scale.

| part | mode | result | when | peak hold force (lin / ang) | copy from the stump at 0.5 / 2 / ~4.6 s (cm) |
|---|---|---|---|---|---|
| forearm | flat | held 3/3 | - | 77-78 / 315-321 | 23 / 23 / 23 (all three) |
| forearm | VR | held 3/3 | - | 178-230 / 685-3517 | 17-23 / 21-24 / 22-23 |
| calf | flat | held 3/3 | - | 1366-1427 / 5938-6730, only in the first tick (t+0.007), before the hold can break | 34 / 29 / 29-33 |
| calf | VR | held 3/3 | - | 644-703 / 3259-3848, at t+0.20 | 34 / 29 / 29-30 |
| foot | flat | held 3/3 | - | 30-31 / 232-242 | 34 / 34 / 31-35 |
| foot | VR | held 3/3 | - | 19-25 / 175-306 | 39 / 39 / 39 |
| thigh | flat | **dropped 3/3** | t+0.70, 0.99, 1.02 | tore at 703-732 | 8 / 43-67 / 31-56 (on the floor) |
| thigh | VR | **dropped 3/3** | t+0.84, 0.85, 0.87 | tore at 758-784 | 8 / 44-55 / 14-28 (on the floor) |

The calf and foot cuts are on the right leg, and the forearm and thigh cuts are on the left side.

When a thigh drops (he goes down from the leg cut in both modes, and the leg tears as it is stopped near the floor), the hold's force jumps once and then stays frozen at that value: the joint has given way. In 2 of the 6 runs the game also sets its own "broken" flag. Two examples (verbatim):

```
# r39_flat_thigh_2
[   24.371] [t51436] Cut hold t+0.662: force lin 14 ang 258, broken 0, thigh_l bodies his (955 495 30) 148 cm/s copy (955 495 30) 148 cm/s, 0.0 cm apart
[   24.385] [t51436] Cut hold t+0.677: force lin 23 ang 545, broken 0, thigh_l bodies his (955 495 28) 161 cm/s copy (955 495 28) 161 cm/s, 0.0 cm apart
[   24.399] [t51436] Cut hold t+0.690: force lin 14 ang 285, broken 0, thigh_l bodies his (955 495 26) 174 cm/s copy (955 495 26) 174 cm/s, 0.0 cm apart
[   24.412] [t51436] Cut hold t+0.704: force lin 703 ang 2016, broken 1, thigh_l bodies his (954 495 23) 126 cm/s copy (954 495 24) 18 cm/s, 0.4 cm apart
[   24.427] [t51436] Cut hold t+0.718: force lin 703 ang 2016, broken 1, thigh_l bodies his (954 495 23) 23 cm/s copy (954 495 24) 17 cm/s, 1.2 cm apart
[   24.441] [t51436] Cut hold t+0.732: force lin 703 ang 2016, broken 1, thigh_l bodies his (954 495 23) 19 cm/s copy (954 495 24) 10 cm/s, 1.3 cm apart
[   24.510] [t51436] Cut hold t+0.801: force lin 703 ang 2016, broken 1, thigh_l bodies his (953 493 23) 24 cm/s copy (954 496 24) 19 cm/s, 3.0 cm apart
[   24.524] [t51436] Cut hold t+0.816: force lin 703 ang 2016, broken 1, thigh_l bodies his (953 493 23) 23 cm/s copy (954 496 24) 21 cm/s, 3.5 cm apart
# r39_vr_thigh_3
[   24.633] [t31416] Cut hold t+0.811: force lin 17 ang 337, broken 0, thigh_l bodies his (441 666 28) 192 cm/s copy (441 666 28) 192 cm/s, 0.0 cm apart
[   24.647] [t31416] Cut hold t+0.825: force lin 20 ang 401, broken 0, thigh_l bodies his (441 665 26) 201 cm/s copy (441 665 26) 201 cm/s, 0.0 cm apart
[   24.662] [t31416] Cut hold t+0.840: force lin 766 ang 1813, broken 1, thigh_l bodies his (441 664 23) 167 cm/s copy (441 664 24) 64 cm/s, 0.3 cm apart
[   24.676] [t31416] Cut hold t+0.854: force lin 766 ang 1813, broken 1, thigh_l bodies his (441 664 23) 10 cm/s copy (441 664 24) 46 cm/s, 1.3 cm apart
[   24.689] [t31416] Cut hold t+0.867: force lin 766 ang 1813, broken 1, thigh_l bodies his (441 664 23) 8 cm/s copy (442 664 24) 46 cm/s, 1.5 cm apart
[   24.703] [t31416] Cut hold t+0.881: force lin 766 ang 1813, broken 1, thigh_l bodies his (441 664 23) 5 cm/s copy (442 663 24) 47 cm/s, 1.8 cm apart
[   24.717] [t31416] Cut hold t+0.895: force lin 766 ang 1813, broken 1, thigh_l bodies his (441 664 23) 8 cm/s copy (443 662 24) 50 cm/s, 2.2 cm apart
```

VR differs only in the small numbers:
- In VR his stump is posed, so the forearm and calf holds see a bigger first jolt (forearm 178-230 against 78).
- The foot copy rests 39 cm from the stump instead of 34.
- Neither changes what happens.

## How the game lets a cut-off part come away (from the private game notes)

1. **The hold.** When a blade cuts through, the game makes a cut-off copy of the part and joins it to his body at the cut with a locked joint that ignores collision.
   - It does this only if the blade passed through at least one of the body's cut markers. The joint is placed at the marker farthest from where the blade first hit.
   - If the blade touched no marker, there is no hold and the part falls at once.
   - Zombies never get a hold.
2. **The first 0.2 s.** For about 0.2 s after the cut finishes (one frame plus 0.2 s), the joint cannot break at all.
   - This is why the calf's jolt of 1366-1427 in the very first tick did not tear it off.
3. **The pull limit.** After that the joint breaks if it is pulled hard enough in a straight line. Twisting never breaks it.
   - The limit (the game's units, already multiplied by its factor of 1.5):
     - head, upper arms, forearms, thighs and calves: 150000;
     - hands and feet: 75000;
     - neck: 0, so a cut at the neck drops the head as soon as the 0.2 s is up;
     - upper body (a cut across the torso): 300000 if the cut-off upper body is already missing its head and exactly one arm; otherwise 0, so it drops after 0.2 s.
   - The thigh has the same limit as the calf, but the copy is the whole leg. In every thigh run, his stump and the copy fall together at 100-200 cm/s, and the joint tears when the heavy leg is stopped near the floor (0.7-1.0 s), so it always comes away. The lighter parts never come near the limit.
   - A forearm, lower leg, foot or hand hangs under the limit and stays on unless something pulls it harder, for example a hit, being stood on or a grab.
4. **Nothing else.** No timer, later hit or "destroy" step removes the copy or its joint. Healing and restoring a part does not either.
   - About 2 s after the cut, once the copy is more than 100 cm from the stump, collision between his body and the copy is switched back on. That does not release anything.
5. **Sever vs partial.** There is no separate partial-cut path for the hold. Where the joint sits depends on which markers the blade went through. Whether it is made at all depends on the blade having passed at least one marker.

## Conclusion

Flat drops a cut-off part in these cases:
- the whole leg cut at the thigh: within about 1 s;
- a head cut at the neck: after 0.2 s;
- an upper body, unless its head and exactly one arm are already gone: after 0.2 s;
- any part on a zombie, or a cut that touched no marker: at once;
- any other part pulled hard enough after the first 0.2 s.

Forearms, lower legs, feet and hands otherwise stay hanging. VR now does the same in every case tested here, with no VR-only drops and no VR-only holds. The earlier VR forearm drops (rounds 35-37) were caused by the mod, and round 38 fixed them.

## results (verbatim)

```
r39_flat_forearm_1                       shared  pass      pass 1 fail 0   16 s spawn 722 442 fps 71.4
r39_flat_forearm_2                       shared  pass      pass 1 fail 0   16 s spawn 460 477 fps 71.7
r39_flat_forearm_3                       shared  pass      pass 1 fail 0   16 s spawn 482 958 fps 71.3
r39_vr_forearm_1                         shared  pass      pass 1 fail 0   16 s spawn 460 477 fps 71.5
r39_vr_forearm_2                         shared  pass      pass 1 fail 0   16 s spawn 722 1001 fps 69.2
r39_vr_forearm_3                         shared  pass      pass 1 fail 0   17 s spawn 945 490 fps 71.4
r39_flat_calf_1                          shared  pass      pass 1 fail 0   16 s spawn 945 490 fps 71.6
r39_flat_calf_2                          shared  pass      pass 1 fail 0   16 s spawn 433 708 fps 71.6
r39_flat_calf_3                          shared  pass      pass 1 fail 0   16 s spawn 722 442 fps 71.5
r39_vr_calf_1                            shared  pass      pass 1 fail 0   16 s spawn 722 1001 fps 71.5
r39_vr_calf_2                            shared  pass      pass 1 fail 0   16 s spawn 1010 708 fps 71.5
r39_vr_calf_3                            shared  pass      pass 1 fail 0   16 s spawn 1010 708 fps 71.7
r39_flat_foot_1                          shared  pass      pass 1 fail 0   16 s spawn 722 1001 fps 71.5
r39_flat_foot_2                          shared  pass      pass 1 fail 0   16 s spawn 923 927 fps 71.5
r39_flat_foot_3                          shared  pass      pass 1 fail 0   16 s spawn 460 477 fps 71.5
r39_vr_foot_1                            shared  pass      pass 1 fail 0   16 s spawn 923 927 fps 71.4
r39_vr_foot_2                            shared  pass      pass 1 fail 0   16 s spawn 482 958 fps 71.4
r39_vr_foot_3                            shared  pass      pass 1 fail 0   16 s spawn 722 442 fps 71.5
r39_flat_thigh_1                         shared  pass      pass 1 fail 0   16 s spawn 433 708 fps 71.7
r39_flat_thigh_2                         shared  pass      pass 1 fail 0   16 s spawn 945 490 fps 71.5
r39_flat_thigh_3                         shared  pass      pass 1 fail 0   16 s spawn 1010 708 fps 71.4
r39_vr_thigh_1                           shared  pass      pass 1 fail 0   16 s spawn 945 490 fps 71.5
r39_vr_thigh_2                           shared  pass      pass 1 fail 0   16 s spawn 460 477 fps 71.5
r39_vr_thigh_3                           shared  pass      pass 1 fail 0   16 s spawn 433 708 fps 71.5
```