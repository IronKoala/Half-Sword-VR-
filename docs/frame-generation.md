# Frame generation and spacewarp in the headset

The mod talks to SteamVR through OpenXR with its own small loader (`mod/HalfSwordVR/src/xr_loader.cpp`).
Until December 2026 that loader went straight to the runtime and skipped OpenXR **API layers**, so
tools that add frames between the game's own (they install themselves as an implicit OpenXR API
layer) never saw Half Sword VR. The loader now loads API layers the way the standard OpenXR loader
does:

- Implicit layers from `HKLM` then `HKCU` `SOFTWARE\Khronos\OpenXR\1\ApiLayers\Implicit` (a DWORD of
  0 = enabled), minus any whose `disable_environment` variable is set or whose `enable_environment`
  variable is not set.
- Then explicit layers named in `XR_ENABLE_API_LAYERS` (`;` between names), found in the folders of
  `XR_API_LAYER_PATH` or the registry's `Explicit` list.
- The first layer is outermost (closest to the mod). `XR_RUNTIME_JSON` overrides the active runtime.
- If creating the instance through the layers fails, the mod logs it and starts without layers.

Settings (section 1, Startup): `xr_api_layers=1` (0 = talk to SteamVR directly) and
`xr_api_layers_skip=` (comma list of layer names to leave out). The log lists each layer
(`OpenXR: API layer ...`) and the runtime's extensions at startup.

## Frame generation with OFXR-Bridge

[OFXR-Bridge](https://github.com/tig3rmast3r/OFXR-Bridge) (GPL-3.0, separate program, not part of
this mod) is an implicit API layer that generates frames between the game's frames on the PC
(optical flow on NVIDIA or FidelityFX, 2x to 4x, automatic pacing) and supports SteamVR. With it
enabled in its tray before the game starts, the log shows `OpenXR: instance created through 1 API
layer(s), outermost first: XR_APILAYER_OFXRBridge`. Turn off SteamVR's own motion smoothing for
the game while it runs.

## OFXR-Bridge comes with the mod (`xr_bundled_layers=1`)

Matthew's call (Dec 12): frame generation ships with the mod, like other VR mods that bundle
OFXR-Bridge, nothing extra to install. The loader loads every layer manifest in
`Mods\HalfSwordVR\xr_layers\<folder>\*.json` after the implicit ones, from that folder only (no
registry entry, so no other game sees it). A layer of the same name installed on the PC wins.
`mod/HalfSwordVR/xr_layers/ofxr/` holds the manifest and `ofxr_bridge.ini`; the dlls come from the
official signed release at install time (see its README). While OFXR is loaded the mod does not ask
SteamVR for frame synthesis (OFXR asks for the runtime's own smoothing to be off).

Folders and manifests load in name order with case ignored (within a folder the first manifest is the
outer layer). A folder's `layer_env.txt` (`NAME=VALUE`, `%LAYER_DIR%` = the folder) is applied to the
game process before its layers load, unless the variable is already set. The OFXR folder uses it to set
`OFXR_BRIDGE_PROFILE_DIR`, so OFXR's per-game profile (the settings its F10 menu changes: mode,
multiplier, foveated rendering) lives in `xr_layers\ofxr\profile\` instead of `%LOCALAPPDATA%`.

## Eye-tracked foveated DLSS (OFXR's companion layer)

`XR_APILAYER_OFXRBridge_foveated.json` loads OFXR's `XR_APILAYER_OFXR_foveated.dll` inside the main OFXR
layer. It asks SteamVR for `XR_EXT_eye_gaze_interaction` when offered and follows the gaze (Dynamic mode,
holds the centre without gaze). It works on the game's own DLSS Super Resolution call: OFXR catches the
game's DLSS evaluation and runs it as a sharp centre box plus a cheaper rest. So it needs DLSS picked in
the game's graphics menu (it does nothing with TSR). The game's DLSS was checked to run for both eyes
through the mod (pctest `cases/dlss-vr`). The shipped profile sets `foveated_enabled=1`,
`foveated_mode=1`, a 32% box and `foveated_synthesis=1`; change them in OFXR's F10 menu or that file.

## Depth with every frame (built in, `xr_depth=1`)

The engine asks the stereo target manager for the eyes' depth texture every frame it draws the eyes
(`AllocateDepthTexture`). The mod hands it a texture of its own (32-bit float depth + 8-bit stencil,
made ready for depth writes, far-depth clear), wrapped as an engine texture through the engine's RHI
(`src/engine_rhi.cpp`; it finds the RHI object by a byte pattern and checks its function table, and
leaves depth to the engine when anything does not match). The engine then draws its scene depth there.

At each Present the presenter copies each eye's part of that depth into an OpenXR depth swapchain
(a full-screen triangle writing `SV_Depth`) and attaches it to the eye's projection view
(`XR_KHR_composition_layer_depth`): reversed depth, 0 = infinitely far, 1 = the near plane, so
`nearZ` = FLT_MAX and `farZ` = the near plane in metres. The engine's depth is at its render size
(before upscaling), so each eye reads its rectangle times `r.ScreenPercentage / 100`. The depth is
only read: after the frame the engine leaves it readable by shaders and keeps it as next frame's
depth history. A one-time CPU read 300 frames in logs where depth was drawn (`Depth probe:`), to
check those rectangles.

SteamVR uses the depth for its own reprojection; the mod's own spacewarp (next) needs it to move
near and far things by their real distance. `xr_depth=0` turns it off. `dev_fake_depth=1` (tests)
makes the pretend headset ask for depth the way a headset does: `tools/pctest/cases/xr-depth`.

## SteamVR frame synthesis (`xr_frame_synthesis=1`)

SteamVR's documentation for Steam Frame titles asks for depth and motion vectors with each frame:
depth alone allows depth-assisted reprojection (`XR_KHR_composition_layer_depth`), depth + motion
allows its frame synthesis (`XR_EXT_frame_synthesis`, the cross-vendor successor of
`XR_FB_space_warp`): the runtime makes the frames the game doesn't. SteamVR 2.19.7's runtime
contains that extension; whether it offers it for a given headset shows in the log line
`OpenXR: depth with each frame on; frame synthesis (SteamVR's spacewarp) ...`.

When it is offered and on, each projection view carries an `XrFrameSynthesisInfoEXT` with the
eye's depth (as above) and a motion vector image of the size the runtime asks for. Step 1 sends
**no object motion** (all zero) and an identity `appSpaceDeltaPose`, so head movement and depth
are used, while moving foes and weapons and the game moving the view (walking) are not carried
forward yet; those are the next steps (motion from the engine's velocity, the view's own movement
per frame). `xr_frame_synthesis_relaxed=1` asks SteamVR to let the game run at a lower rate while
it fills in frames. If the runtime refuses a frame carrying synthesis or depth, the mod logs it and
stops sending that for the session; pictures keep going.

## Self-test

`tools/xr_layer_test` builds a stand-in runtime and three stand-in layers and checks the chain order,
the skip list and the off switch (no headset or SteamVR needed):

```
cmake -S . -B build-tools -G "Visual Studio 17 2022" -A x64
cmake --build build-tools --config Release --target xr_layer_test
build-tools\tools\xr_layer_test\Release\xr_layer_test.exe build-tools\tools\xr_layer_test\Release
```

`xr_layer_test.exe --real` loads the installed runtime and layers like the mod does, lists the
layers and the runtime's extensions, and makes and closes an instance (only while SteamVR is already
running).
