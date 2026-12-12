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
