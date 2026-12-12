HALF SWORD VR  (version {VERSION})
==================================

A native VR mod for Half Sword. Your head and hands drive Willie's physics body: hold weapons
with your real hands, swing, stab, grab, sheathe, strap on shields, put armour on and off.
Single-player only. Work in progress: expect bugs.

Built for Half Sword build {GAME_BUILD} (Steam). Another game build may not load or may crash;
if Half Sword updates, wait for a matching mod update.

WHAT YOU NEED
- Half Sword on Steam (Windows 10/11, 64-bit).
- A PC VR headset that runs through SteamVR (OpenXR runtime set to SteamVR).
  Tested on Steam Frame; Valve Index, Oculus/Meta Touch and Vive controllers are supported.

WHAT IS IN THIS ZIP
  HalfswordUE5\Binaries\Win64\dwmapi.dll                       UE4SS loader (mod framework)
  HalfswordUE5\Binaries\Win64\ue4ss\UE4SS.dll                  UE4SS {UE4SS_VERSION}
  HalfswordUE5\Binaries\Win64\ue4ss\UE4SS-settings.ini         UE4SS settings (console off)
  HalfswordUE5\Binaries\Win64\ue4ss\LICENSE                    UE4SS licence (MIT)
  HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\          the VR mod
      dlls\main.dll, enabled.txt, HalfSwordVR.ini (all settings, each explained)

INSTALL
1. Close Half Sword.
2. Find the game folder: in Steam, right-click Half Sword > Manage > Browse local files.
   (Usually C:\Program Files (x86)\Steam\steamapps\common\Half Sword)
3. Extract this zip into that folder, so the HalfswordUE5 folder in the zip merges with the
   game's HalfswordUE5 folder. Say yes if Windows asks to merge folders.
   If you already have UE4SS installed for other mods, see "ALREADY USING UE4SS" below.
4. Start SteamVR, then start Half Sword. The game opens in the headset.
   Without SteamVR running, the game starts as the normal flat game with the mod switched off.

UNINSTALL
1. Close Half Sword.
2. In HalfswordUE5\Binaries\Win64\ delete:
     dwmapi.dll
     the ue4ss folder
   (If you use UE4SS for other mods, delete only ue4ss\Mods\HalfSwordVR instead.)
Your Half Sword save is not touched by installing or uninstalling.

ALREADY USING UE4SS
This mod is a C++ mod and only loads into the exact UE4SS build in this zip ({UE4SS_VERSION}).
If you have a different UE4SS, replace dwmapi.dll and ue4ss\UE4SS.dll with the ones in this zip
(back up yours first), and copy ue4ss\Mods\HalfSwordVR into your Mods folder. Your other mods'
folders stay as they are.

DEFAULT CONTROLS (Steam Frame names; Touch/Index button in brackets)
  Grab / hold ............... Grip
  Slide hand along a haft ... Hold trigger
  Walk / turn ............... Left stick / right stick
  Sprint .................... Swing your arms, or click the left stick while walking
  Crouch (toggle) ........... Right stick down
  Jump ...................... Right stick up
  Kick ...................... Right stick click
  Slow motion ............... Tap right A
  Weapon wheel .............. Left D-pad Down (left X)
  Flip grip ................. Left D-pad Up (tap left Y)
  Bug marker ................ Hold left D-pad Left (hold left Y; left B on Index)
  Game menu ................. View (left menu)
Every control can be changed in HalfSwordVR.ini (section "Crouch, kick, jump, slow motion").

SETTINGS
HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\HalfSwordVR.ini holds every setting with a
note on what it does. The mod re-reads it about once a second, so you can change values while
playing. Delete the file to get the defaults back (the mod writes a fresh one).

REPORTING A BUG
Hold the bug-marker button right after something goes wrong: both controllers buzz three times
and the 10 seconds before and 5 seconds after are saved to Mods\HalfSwordVR\replays\.
Send that replay file and Mods\HalfSwordVR\HalfSwordVR.log (the log of the current or last run)
with your report.

CREDITS
- UE4SS (Unreal Engine 4/5 Scripting System), MIT licence: https://github.com/UE4SS-RE/RE-UE4SS
- Half Sword by Half Sword Games. This mod is unofficial and contains no game files.
