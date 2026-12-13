# OFXR-Bridge, shipped with the mod

[OFXR-Bridge](https://github.com/tig3rmast3r/OFXR-Bridge) 0.5.0 (v1301, GPL-3.0) makes frames between
the game's own frames on the PC. The mod's OpenXR loader loads it from this folder as an API layer
(`xr_bundled_layers=1`), so nothing is installed for other games and no tray program runs.

This folder in the repository holds only the layer manifest and its settings file
(`ofxr_bridge.ini`, the project's own defaults, with no `control_event` line so the layer runs on its own,
always on). The binaries come from the official signed release zip
`OFXR-BRIDGE-0.5.0-v1301-signed.zip` (SHA-256 DBB039C530355439D992A4664706CB4689FB389C680FE8EEF11F0CBAA4129BC1),
folder `ofxr\`, copied in at install time:

- XR_APILAYER_XRFrameBridge_diagnostic.dll (the layer)
- ofxr_amd_fidelityfx_framegeneration_dx12.dll, nvngx_dlssg.dll, nvngx.dll_dlssg.dll, nvngx.dll_dlssnr.dll

Settings: edit `ofxr_bridge.ini` here. OFXR's licence, notices and source: its repository and the
`LICENSE`/`licenses` files of the release.
