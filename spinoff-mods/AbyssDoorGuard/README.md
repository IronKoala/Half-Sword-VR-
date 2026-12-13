# AbyssDoorGuard

A small standalone Half Sword mod (UE4SS Lua). In the Abyss dungeon, the boarded-up doors (the tear-down
barricades) can no longer be cut or stabbed apart. Slashes and stabs do no damage to them. Blunt hits from
maces, hammers, flails, pommels, hafts, the flat of a blade, fists, kicks, bodies and thrown things work
exactly as they do in the normal game. Pulling the planks off by hand also works as normal.

It doesn't depend on any other mod and doesn't change any game files.

## Which hits count as slash or stab

The mod uses the game's own rule for when a blade bites. Each weapon hit already works out how well the
edge or the point lined up with the hit, and how sharp that part of the weapon is. A hit counts as a cut
only when the part that hit is a blade or point (the game marks those as piercing) and the edge or point
lined up well enough to bite. That is the same test the game uses to decide whether a blade gets stuck. The
hit is a stab when the point did most of the work, and a slash when the edge did.

Everything else counts as blunt and is left alone. That includes mace flanges and flail spikes, because
the game doesn't mark them as piercing.

## What it does to a barricade

A barricade plank loses health in two ways: from the force of each hit, and from how hard something pulls
or pushes on the plank while it is held in place. It breaks when its health runs out. After a slash or stab, the mod:

- gives back the health that hit took;
- for half a second (and for as long as that blade stays stuck in the plank) doesn't let the push from
  that blade wear the plank down or snap it.

Any blunt hit during that time still counts in full.

## Install

You need UE4SS in the game (Half Sword\HalfswordUE5\Binaries\Win64\ue4ss\). If you already run another
UE4SS mod, you have it.

1. Copy the `AbyssDoorGuard` folder (with `Scripts\main.lua` and `enabled.txt` in it) into
   `Half Sword\HalfswordUE5\Binaries\Win64\ue4ss\Mods\`.
2. That's all if your UE4SS starts mods from `enabled.txt`. If your `Mods\mods.txt` lists mods, also add
   the line `AbyssDoorGuard : 1` to it.
3. Start the game. `ue4ss\UE4SS.log` shows `[AbyssDoorGuard] loaded`.

To turn it off, delete `enabled.txt`, or set `AbyssDoorGuard : 0` in `mods.txt`.

## Debug log

Set `Debug = true` at the top of `Scripts\main.lua`, or put an empty file named `debug.txt` in the
`AbyssDoorGuard` folder. You then get one line per barricade hit in `UE4SS.log`, for example:

    [AbyssDoorGuard] BP_TearDown_Barricade_Door_C_2 plank 1 slash (cutting rate 81): game -640.2 -> mod -0.0 (health 1000.0)
    [AbyssDoorGuard] BP_TearDown_Barricade_Door_C_2 plank 3 blunt: game -512.7 -> mod -512.7 (health 487.3)

The first number is what the game took. The second is what is left of that after the mod.
