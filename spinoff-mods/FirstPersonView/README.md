# FirstPersonView (flat-screen Half Sword mod)

A small standalone UE4SS C++ mod for playing Half Sword in first person on a normal screen. It is not part
of the VR mod and does nothing while the VR mod shows the game in a headset.

- **Steady view.** In first person the game hangs the camera on Willie's head, so every bounce and wobble of
  his physics-driven head while he walks goes into your view. The mod steadies only the camera, right when
  the engine reads it: the view's place follows his head through a smooth, no-overshoot follow (height and
  sideways speeds in the ini, never more than `steady_max_cm` away), and by default it looks exactly where
  your mouse aims. When he is down (fallen, knocked out, dead) the view blends back to the game's own.
  His body, head, animation and physics are untouched, and the camera is put back where the game left it at
  the start of each frame, so nothing the game reads from it changes.
- **Invisible helmets** (`hide_helmet`): head wear is not drawn in your own first-person view. Others still
  see it, your shadow keeps it, and it still protects you.
- **Visor key** (`visor_key`, default H; V is the game's own change-camera key): raises and lowers the visor of a sallet or armet on its hinge. Its
  hit collision turns with it.

All settings are in `FirstPersonView.ini` with notes; the log is `FirstPersonView.log` in the mod folder.

## Install

Needs UE4SS in the game (the same build the VR mod uses).

1. Copy the `FirstPersonView` folder to `Half Sword\HalfswordUE5\Binaries\Win64\ue4ss\Mods\` (where the
   other UE4SS mods are), so it holds `dlls\main.dll`, `FirstPersonView.ini` and `enabled.txt`.
2. Turn on first person in the game's settings.

## Build

```
cmake -S spinoff-mods/FirstPersonView -B build-fpv -G "Visual Studio 17 2022" -A x64
cmake --build build-fpv --config Game__Shipping__Win64 --target FirstPersonView
```

The dll is `build-fpv\Game__Shipping__Win64\main.dll` (rename nothing: UE4SS loads `dlls\main.dll`).
