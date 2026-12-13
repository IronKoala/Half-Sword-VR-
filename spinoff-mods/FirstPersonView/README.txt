FirstPersonView 0.1.0 - a first-person view mod for Half Sword (flat screen)
=============================================================================

What it does
------------
- Steady view: in first person the game's camera rides Willie's head, so it bounces and wobbles
  with every step. This mod steadies the view. Willie's body, head and physics are unchanged.
  The view turns only where your mouse aims. When you fall, are knocked out or die, the view goes
  back to the game's own.
- Invisible helmets (optional): the helmet you wear isn't drawn in your own first-person view.
  Everyone else still sees it, your shadow still has it, and it still protects you.
- Visor key: press H to raise or lower the visor of a sallet or armet. A raised visor no longer
  guards your face.

Requirements
------------
- Half Sword (Steam).
- UE4SS. It is included in this download (version 3.0.1 beta, build e3ba1016). The mod is a C++
  mod, so it needs exactly this UE4SS build.

Install
-------
1. Open your Half Sword folder: in Steam, right-click Half Sword > Manage > Browse local files.
2. Go into  HalfswordUE5\Binaries\Win64
3. Copy everything inside this zip's "Win64" folder into that Win64 folder. Allow it to
   merge folders. You should end up with:
     Win64\dwmapi.dll
     Win64\ue4ss\UE4SS.dll
     Win64\ue4ss\UE4SS-settings.ini
     Win64\ue4ss\Mods\FirstPersonView\dlls\main.dll
     Win64\ue4ss\Mods\FirstPersonView\FirstPersonView.ini
     Win64\ue4ss\Mods\FirstPersonView\enabled.txt
   If you already have UE4SS from another mod, keep your own UE4SS-settings.ini (say "skip"
   for that file), but this mod needs the UE4SS.dll from this zip.
4. If the file Win64\ue4ss\Mods\mods.txt exists, add this line to it (above "Keybinds : 1" if
   that line is there):
     FirstPersonView : 1
5. Start the game and switch to first person in the game's settings.

Settings
--------
Open Win64\ue4ss\Mods\FirstPersonView\FirstPersonView.ini in Notepad. Every setting has a note.
Changes take effect while the game runs, except the keys, which need a restart.
- hide_helmet=1 hides helmets and visors, and hide_helmet=2 hides everything on the head.
- hide_helmet_key=  sets a key that switches between those while you play.
- visor_key=H. Don't use a key the game already uses (the ini lists them).
- steady_view=0 turns the steady view off.

Uninstall
---------
Delete the folder Win64\ue4ss\Mods\FirstPersonView and its line in mods.txt. To remove UE4SS
too (only if no other mod uses it), delete Win64\dwmapi.dll and the Win64\ue4ss folder.

Problems
--------
The mod writes Win64\ue4ss\Mods\FirstPersonView\FirstPersonView.log. Please include it in any
bug report.
