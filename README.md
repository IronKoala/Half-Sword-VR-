# Half Sword VR

A native VR mod for Half Sword (Unreal Engine 5.4), written from scratch as a UE4SS C++ mod. It renders the game in stereo through OpenXR (SteamVR) and puts your real head and hands in control of Willie's physics body. Single-player only. Work in progress: there is no release package or installer yet, so you build it yourself (see below).

## Features

**View and startup**
- Native stereo rendering through OpenXR and Direct3D 12, head tracked, with the game's menus on a panel you point at and click.
- VR or flat is chosen at launch: start SteamVR first and the game starts in VR; without SteamVR it plays as the normal flat game with the mod switched off.
- Willie's own head is hidden from your view; your own wounds and bones on arms and legs stay visible.
- Helmet view options (full helmet render, invisible, or a clear window) and raising a visor by hand.

**Body and movement**
- Willie's body follows you: his spine bends and his body turns to stay under the headset, leaning, crouching, and feet that step and plant on the floor.
- Stick walking through the game's own movement (weight, stamina and leg injuries still slow you), smooth or snap turning.
- VR controls: arm-swing sprint (or left stick click), crouch toggle, kick, jump, slow motion and surrender.

**Hands and weapons**
- Physics hold: one physics joint per hand, the weapon's own weight and your strength make it lag and sag, and a two-handed hold shares the weapon's weight between both hands.
- Hold the trigger to slide your hand along a haft (longswords, spears, polearms); one-handed swords and daggers keep a fixed grip; flip a dagger or short blade to reverse grip.
- Fingers wrap the grip, held weapons collide with your own body (not the holding arm), and hits buzz the controller.
- Holsters and sheathing: draw from hips, belt and back; sheathing is two-handed and slides into the scabbard; knives hang on the hip.
- Shields and pavise: strap to the forearm or hang on the back, take and swap by hand.
- Crossbow with two fixed hand poses.
- The game's own weapon wheel in front of you: point a hand at a slot and squeeze to take that item, or let go of a held item over a free slot to put it away.

**Combat and the world**
- Swing whoosh by blade speed, stabs and cuts, punches and elbows, grabbing bodies and scenery.
- Enemies see your blade: a pointed blade reads as a threatening stance, and foes parry and guard against blades coming at them.
- Disarm enemies, put armour on and take it off by hand (your own or a downed foe's).
- Eat and drink by bringing food or a bottle to your mouth.

**Your body's state**
- You take damage and limb injuries like Willie does (a bad leg slows you), stamina drains by the game's own formula, and VR fighting trains strength.

**Settings and tools**
- One `HalfSwordVR.ini` with every setting explained, grouped into numbered sections, reloaded live while the game runs (`docs/settings.md`).
- Supports Steam Frame (native layout), Valve Index, Oculus Touch and Vive controllers.
- Test room, a bug-marker button that saves a replay of the last seconds, and an unattended test runner (`docs/test-room.md`, `docs/replay.md`, `docs/pctest.md`).

## Default controls

Steam Frame names first; the Touch/Index button is in brackets where it differs.

| Action | Control |
| --- | --- |
| Grab / hold | Grip |
| Slide hand along a haft | Hold trigger |
| Walk / turn | Left stick / right stick |
| Sprint | Swing your arms, or click the left stick while walking |
| Crouch (toggle) | Right stick down |
| Jump | Right stick up |
| Kick | Right stick click |
| Slow motion | Tap right A |
| Weapon wheel | Left D-pad Down (left X) |
| Flip grip | Left D-pad Up (tap left Y) |
| Bug marker | Hold left D-pad Left (hold left Y; left B on Index) |
| Surrender (the game's G: hold to give up, or to continue after a win; press twice to bite) | Left D-pad Right (Steam Frame only) |
| Game menu | View (left menu) |

Every control can be changed in the ini (section 8, "Crouch, kick, jump, slow motion").

## What's in the repo

| Path | What it is |
| --- | --- |
| `mod/HalfSwordVR` | The mod (UE4SS C++ mod) and `HalfSwordVR.default.ini`, the settings file with its defaults. |
| `deps/RE-UE4SS` | UE4SS source, pinned to the exact commit the mod is built and run against (e3ba1016). |
| `tools/xrtest` | A standalone headset test (grid in the headset, logs head pose) to check SteamVR + OpenXR + D3D12 on a PC. |
| `tools/pctest` | Unattended test runner and test cases. |
| `tools/replay` | Scripts that read bug-marker replays. |
| `tools/ini` | Keeps the ini layout organised. |
| `docs` | Settings layout, test room, replays, test runner, per-phase notes. |

## Building from source (Windows)

### What you need

- Windows 10/11 x64.
- Visual Studio 2022 (17.13 or newer) or its Build Tools, with the "Desktop development with C++" workload (MSVC 14.43 or newer). UE4SS needs C++23.
- CMake 3.24 or newer.
- Git.
- The Rust toolchain (`rustup`, stable, 1.73 or newer). UE4SS builds part of itself in Rust.
- A GitHub account linked to an Epic Games account. UE4SS pulls Unreal Engine headers from a private Epic-gated repository; without the link the submodule step fails.

### Steps

1. Clone the repo and its submodules (the `insteadOf` rewrites UE4SS's SSH submodule URLs to HTTPS):

   ```
   git clone https://github.com/IronKoala/Half-Sword-VR-.git
   cd Half-Sword-VR-
   git -c url."https://github.com/".insteadOf="git@github.com:" submodule update --init --recursive
   ```

2. Configure (first time only):

   ```
   cmake -S mod -B build-mod -G "Visual Studio 17 2022" -A x64
   ```

3. Build the mod (this also builds UE4SS):

   ```
   cmake --build build-mod --config Game__Shipping__Win64 --target HalfSwordVR
   ```

   The mod is `build-mod\HalfSwordVR\Game__Shipping__Win64\main.dll`.

4. UE4SS in the game must be this same pinned build, because a C++ mod only loads into the UE4SS it was built against. If the game doesn't have it yet, build UE4SS and its loader:

   ```
   cmake --build build-mod --config Game__Shipping__Win64 --target UE4SS proxy
   ```

   They land in `build-mod\Game__Shipping__Win64\bin\` (`UE4SS.dll` and `dwmapi.dll`). Copy `dwmapi.dll` into `Half Sword\HalfswordUE5\Binaries\Win64\` and `UE4SS.dll` into `Half Sword\HalfswordUE5\Binaries\Win64\ue4ss\`, with a `ue4ss\Mods\` folder next to it, following the UE4SS installation guide (https://docs.ue4ss.com/dev/installation-guide.html).

5. Put the mod in the game (with the game closed):

   ```
   Half Sword\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\
       dlls\main.dll          <- from step 3
       enabled.txt            <- an empty file
       HalfSwordVR.ini        <- a copy of mod\HalfSwordVR\HalfSwordVR.default.ini
   ```

   If `HalfSwordVR.ini` is missing the mod writes one, and it adds any new settings to an existing one at their defaults. Delete the `HalfSwordVR` folder to uninstall.

6. Start SteamVR, then the game. The mod logs to `Mods\HalfSwordVR\HalfSwordVR.log`.

### Optional: headset test

```
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

Run `build\tools\xrtest\Release\xrtest.exe` with SteamVR running: a dark grid should stay put as you turn your head (left eye red, right eye blue). Esc quits; the result is in `xrtest.log` next to the exe. The OpenXR SDK is downloaded during the first configure.

## License

Our own code only. No game files, Unreal Engine source or UEVR code are included.
