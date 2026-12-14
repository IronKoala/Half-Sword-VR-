# c6c8qm round 2: keep the stretch stop on for lodges in no body

Round 1 showed that at the Abyss doors the sword was thrown 1.0-2.2 m in the one physics step in which the game's stuck joint
held it to a door lock, a handle or the floor, while the mod's 40 cm stretch stop was already off. This round's build (branch
tip 5a436ff5, dll SHA1 a92b5c31) keeps the stop on when the game lodges a blade in no body (`pose_stuck_world_stop=1`, the
default; 0 = as before). Lodges in a body (a Willie) are as before: stop off while the game holds the blade, back at once when
it lets go.

## 1. When the game marks a lodge as "in a body"

The mod treats a lodge as "in no body" only when the weapon's "Stuck In Body" is false AND every stuck joint's "Hitting Body"
is 0.

- **Stuck In Body** (on the weapon) is set by the game at the moment it creates the stuck joint, in the same step that adds
  the joint to the weapon's list of stuck joints: true when the thing hit is a character's body mesh, false otherwise. It is
  cleared only when the game lets the blade go. So for any lodge in a Willie it is already true on the first tick the mod can see
  the lodge. There is no tick where a body lodge reads as "world".
- **Hitting Body** (on the stuck joint) is only worked out by the joint's own per-tick blade check, and only for flesh
  targets. It is false until that check has run once (the joint's first tick or two), and never true for doors, floors, walls
  or props. On its own it would mislabel the first tick of a body lodge, but "Stuck In Body" already covers that tick.

From the Dec 13 evening log:

```
[ 2425.153] Stab: release: ModularWeaponBP_C_2147448102.Temporary Disable Damage from (ProcessEvent) @-1; stuck in body 1, stuck joints 1; hold lag 27.1 cm, force 87 N
[ 2425.176] Stab: stuck tick: joint Constraint_Weapon_Stuck_BP_C_2147444766 hitting body 1, activate 1, distance 54.5, force lin 0 + ang 0 vs keep limit 167336 (bone mass 1.67); hold lag 30.4 cm, ...
```

(lodge #2, the zombie's collarbone: "stuck in body 1" when the game made the joint, 22 ms before the hold's first look at it)

```
[ 2424.124] Stab: release: ModularWeaponBP_C_2147448102.Temporary Disable Damage from (ProcessEvent) @-1; stuck in body 0, stuck joints 1; hold lag 12.7 cm, force 4 N
[ 2424.145] Stab: stuck tick: joint Constraint_Weapon_Stuck_BP_C_2147444784 hitting body 0, activate 1, distance 0.0, force lin 0 + ang 0 vs keep limit 0 (bone mass 0.00); hold lag 14.7 cm, ...
[ 2424.170] Stab: release: Constraint_Weapon_Stuck_BP_C_2147444784.Release Constraint from (ProcessEvent) @-1; joint: hitting body 0, activate 1, through 0, is meat 0, distance 0.0, ...
```

(lodge #1, door C_4's lock: no body, not flesh)

Other things that will also count as "no body", so the stop stays on there too: a foe's **weapon or shield** (a Dec 12 rig
log has a sword lodged in a foe's flail: "stuck in body 0, stuck joints 1"), and armour if a piece is its own part. None of
these are wounds (the game deals no inside-the-wound damage to them), so keeping the stop on cannot feed a wound.

## 2. Foe lodges unchanged (stuck-rearm list, one run, test copy, 6/6 cases passed)

| case | lodges | let-gos | past 40 cm | re-lodged while out | worst / most off / s back inside |
|---|---|---|---|---|---|
| old_cut_1 | 3 | 3 | 0 | 0 | - |
| old_cut_2 | 2 | 2 | 0 | 0 | - |
| new_cut_1 | 3 | 3 | 0 | 0 | - |
| new_cut_2 | 4 | 4 | 1 | 0 | 46 / 46.2 cm / 0.03 s |
| old/new_thrust | 0 | 0 | 0 | 0 | - |

- "lodged in no body" printed **0 times** in all foe cases; the new cases printed "stop is off while the game holds it" for all
  7 of their lodges, as before.
- The game's stuck joint force, new launch: 60 ticks, median 35, p90 76, max 88, none over 150, none locked in bone. Round 1's
  new launches were median 35/56, p90 89/107, max 108/142. Not higher.

## 3. World-lodge rig: no world lodge could be made in the test room

Tried, with no foe in the room:

- **Floor stabs** (6 cases, 3 stabs each: tip pitched 85 deg down, hand dropped from +10 to -95 cm beside his right foot): the
  tip hits the floor (impulse up to ~1300) but the game never lodged it. No stuck joint in any case.
- **Thrusts into the door-fist door** (the same door model as the Abyss door C_4, spawned ahead, unlocked; five thrusts a
  case at 300, 450 and 800 cm/s): the tip hit the door's leaf (impulse 700-1500) every thrust, never lodged.

So the "no world lodge ever reads over ~45 cm" check could not be run in the rig. The case files are kept
(`steps-floor_stab.txt`, `steps-door_thrust.txt`, `list-world.txt`, `list-world-door.txt`) for when one is found.
What is known: for the 9 door/floor lodges of Dec 13 the new rule would have kept the stop on from the hold's first look
at the lodge, the tick before the 1.0-2.2 m jump. Whether the stop holds the sword through the game's world-pinned joint
(rather than, say, the joint winning and the stop stretching) can only be seen in real play at the doors.

## Verdict

- Body lodges: **unchanged** (0 "no body" readings, stop off as before, stuck force not higher).
- World lodges: the rule is correct by the game's own flags, but **not reproduced** in the test room. A playtest at the
  Abyss doors is the test.
