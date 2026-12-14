# OFXR-Bridge, shipped with the mod

[OFXR-Bridge](https://github.com/tig3rmast3r/OFXR-Bridge) 0.5.0 (v1301, GPL-3.0) makes frames between
the game's own frames on the PC. The mod's OpenXR loader loads it from this folder as an API layer
(`xr_bundled_layers=1`), so nothing is installed for other games and no tray program runs.

Two layers load from here, in manifest name order (outermost first): `XR_APILAYER_OFXRBridge.json` (frame
generation) and `XR_APILAYER_OFXRBridge_foveated.json` (OFXR's companion foveated DLSS layer: sharp DLSS where
you look, cheaper DLSS outside, following the headset's eye tracking through `XR_EXT_eye_gaze_interaction`).
Foveated DLSS only works while the game itself runs DLSS; with TSR it does nothing. The mod switches the game to
DLSS in VR (`vr_dlss=1` in HalfSwordVR.ini). Hybrid frame generation also needs it: without the game's DLSS
motion vectors it falls back to optical flow alone, which ghosts around anything that moves (Dec 13 playtest).

Settings live in two places:

- `ofxr_bridge.ini`: read by the layer from its own folder (logging, overlay, which frame generation family).
  No `control_event` line, so the layer runs on its own, always on.
- `profile\Profiles\HalfSwordUE5-Win64-Shipping.exe.ini`: OFXR's per-game profile (frame generation mode,
  multiplier, foveated rendering, everything its F10 menu changes). `layer_env.txt` makes the mod set
  `OFXR_BRIDGE_PROFILE_DIR` to `profile\` before the layers load, so OFXR keeps it here instead of
  `%LOCALAPPDATA%\ofxr-bridge`. Keys left out keep OFXR's defaults. The shipped file turns on Dynamic
  (eye-tracked) foveated DLSS with a 32% box, foveated frame generation work, the Auto multiplier (1X while the
  game keeps the headset's rate, 2X only when it can't) and Hybrid's optical flow at half resolution. An install
  copies it when it is not there yet; otherwise it adds only the keys the file lacks, so changes made in the F10
  menu are kept.
- Diagnostics: the profile has `diagnostics=1` (OFXR copies it into `ofxr_bridge.ini`'s `logging_enabled` at start, so
  that key alone gets switched off again), so each run leaves an `ofxr-bridge-flight-*.log` here
  (32 MB cap); the mod deletes all but the newest 10 at start-up.

The binaries come from the official signed release zip
`OFXR-BRIDGE-0.5.0-v1301-signed.zip` (SHA-256 DBB039C530355439D992A4664706CB4689FB389C680FE8EEF11F0CBAA4129BC1),
folder `ofxr\`, copied in at install time:

- XR_APILAYER_XRFrameBridge_diagnostic.dll (the layer)
- XR_APILAYER_OFXR_foveated.dll (the foveated layer)
- ofxr_amd_fidelityfx_framegeneration_dx12.dll, nvngx_dlssg.dll, nvngx.dll_dlssg.dll, nvngx.dll_dlssnr.dll

OFXR's licence, notices and source: its repository and the
`LICENSE`/`licenses` files of the release.
