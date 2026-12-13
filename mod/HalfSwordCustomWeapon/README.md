# HalfSwordCustomWeapon

Adds weapons made with WeaponConverter (`tools/weapon_converter_app.py`) to Half Sword as **new weapons**, built while the game runs from model files, with no editor and no cooked asset. No game weapon is changed.

## How it works

- **Packs:** the converter's Install writes one folder per weapon, `weapons/<id>/`, with the model (`.obj`), its collision pieces (`_collision.obj`), its numbers (`.txt`), textures and `pack.txt` (title, free play, progression).
- **Carrier passports:** the game keeps every weapon as a passport (`Str_Passport_Weapon1`). A converted weapon is the passport of a game weapon of the same kind (arming, bastard or longsword by grip length, dagger, mace, great axe or spear), copied from the game's own free mode list, with a marker Name (`cw <hash>`, or `cw sword <hash>` for swords).
- **Free mode:** after GI_Settings `Set Up Free Mode Inventory` builds the inventory list, the packs marked for free play are appended.
- **Spawning:** after every ModularWeaponBP's BeginPlay, a weapon whose passport Name is a marker gets the converted model, its collision, mass, damage points, hand spots and display name.
- **Progression:** after GI_Settings `Renew Merchant`, packs marked for progression are offered from their rank (pack.txt `tier`, `price`).
- **Scabbards (swords):** pack.txt `scabbard=` `fit` (the shortest of the game's 8 scabbards that covers the blade; stretched if none is long enough), one of them by name (`SS25` `SS45` `AS60` `AS70` `LS75` `BS85` `BS100` `LS110`), `own` (`<model>_scabbard.obj` + `_scabbard_collision.obj` made by `tools/scabbard.py` at Install) or `none` (SheathSlot 1, belt).
- **Shields:** carried by the game's `Shield_Buckler` (fist grip), `Shield_Tagre` or `Shield_Pavise_Light` (forearm straps), pack.txt `carrier=shield_buckler|shield_targe|shield_pavise`. The model's collision, mass, hit box, damage points and visual go on that class's shield component (front +Y), its back on the game plate's back.
- **Flails:** carried by `ModularWeaponBP_Flail_A`. The converter (type Flail) lays staff, chain and head out straight; the staff goes on `Grip` (its top on the first joint), the chain on `Link 1`, the head on `Blade1` (`Head` keeps only a small connector), the second joint moves to the chain's end and both joints are re-initialised.
- **Crossbow:** carried by `BP_Weapon_Ranged_Weapon_Crossbow_Light` (a zero passport with that class: it is in neither free mode list). The model is the look only: the skeletal mesh is hidden and the model rides on `CM_Test_Stock`, framed by the crossbow itself (forward = the stock's Up, across = arm to arm, up = towards the bolt seat `Scene_0`); the physics cubes, joints, masses and bolt stay the game's, so it shoots as the game's crossbow (the string does not move on the model).
- **Saves:** the game saves the passport unchanged, so without this mod a saved converted weapon is simply the carrier weapon; reinstalling brings it back.

The log is `CustomWeapon.log` in this folder; settings are in `CustomWeapon.ini`.

- **Push daggers:** type Push in the converter; the crossbar is the grip and the blade points out of the fist (carried by the game's knife, no scabbard).
- **Tier:** pack.txt `tier=` 0 Beggar .. 8 Lord, chosen in the converter. Written into the weapon's passport (free play and the merchant); the merchant offers it from that rank. The game itself never uses a weapon's tier for handling.
- **Textures:** every converted weapon's textures load once, on the first level after the game starts (ini `preload_textures=1`; ~0.4 s per weapon at 4096), so a first spawn mid-fight doesn't hitch; they are reused by every later spawn. They are kept alive by the game instance's referenced-objects list (UE4SS's root-set flag alone does not stop UE 5.4's garbage collector). The converter's "Half-size textures" option installs them at half size (a quarter of the memory, faster loading).
- **Enemies:** weapons ticked "Enemies can carry it" (pack.txt `enemies=1`) can replace a foe's spawn weapon of the same kind (one-handed, two-handed or shield) and no lower tier; ini `enemy_chance` (default 0.3 per hand, 0 = off).

## Status

Played in the game: shields and the crossbow (2026-11-22), the push dagger (2026-12-07), swords, daggers and hafted weapons. Not yet played: the merchant (progression), converted flails, the Tier choice, half-size textures, preloading and enemies carrying converted weapons.

## Requirements

UE4SS 3.0.1 exactly (the dll is built against it). Not bundled: players who already run UE4SS keep theirs. The release ships no weapon models; users convert models they made or have permission to use.

## Install

1. Copy `dlls/main.dll` and `CustomWeapon.ini` to `Half Sword/HalfswordUE5/Binaries/Win64/ue4ss/Mods/HalfSwordCustomWeapon/`.
2. Add an empty `enabled.txt` in that folder, or add `HalfSwordCustomWeapon : 1` to `Mods/mods.txt`.
