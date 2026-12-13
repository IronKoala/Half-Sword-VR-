"""Builds the FirstPersonView download zip.

    python make_release.py --dll <built main.dll> --ue4ss-dir <folder holding dwmapi.dll and ue4ss\\UE4SS.dll> --out <folder>

The zip holds a Win64 folder to copy into Half Sword\\HalfswordUE5\\Binaries\\Win64: dwmapi.dll, ue4ss\\UE4SS.dll,
ue4ss\\UE4SS-settings.ini, ue4ss\\LICENSE (if present) and ue4ss\\Mods\\FirstPersonView (main.dll, ini, enabled.txt),
plus README.txt at the top. Nothing else is allowed in.
"""
import argparse
import hashlib
import os
import zipfile

VERSION = "0.1.0"
HERE = os.path.dirname(os.path.abspath(__file__))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dll", required=True)
    ap.add_argument("--ue4ss-dir", required=True)
    ap.add_argument("--out", required=True)
    a = ap.parse_args()
    u = a.ue4ss_dir
    files = [
        (os.path.join(HERE, "README.txt"), "README.txt"),
        (os.path.join(u, "dwmapi.dll"), "Win64/dwmapi.dll"),
        (os.path.join(u, "ue4ss", "UE4SS.dll"), "Win64/ue4ss/UE4SS.dll"),
        (os.path.join(u, "ue4ss", "UE4SS-settings.ini"), "Win64/ue4ss/UE4SS-settings.ini"),
        (a.dll, "Win64/ue4ss/Mods/FirstPersonView/dlls/main.dll"),
        (os.path.join(HERE, "FirstPersonView.ini"), "Win64/ue4ss/Mods/FirstPersonView/FirstPersonView.ini"),
        (os.path.join(HERE, "enabled.txt"), "Win64/ue4ss/Mods/FirstPersonView/enabled.txt"),
    ]
    lic = os.path.join(u, "ue4ss", "LICENSE")
    if os.path.exists(lic):
        files.append((lic, "Win64/ue4ss/LICENSE"))
    for src, _ in files:
        if not os.path.isfile(src):
            raise SystemExit(f"missing: {src}")
    os.makedirs(a.out, exist_ok=True)
    out = os.path.join(a.out, f"FirstPersonView-{VERSION}.zip")
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as z:
        for src, arc in files:
            z.write(src, arc)
    data = open(out, "rb").read()
    print(f"{out}  {len(data)} bytes  SHA1 {hashlib.sha1(data).hexdigest().upper()}")
    for src, arc in files:
        print(f"  {arc}  {hashlib.sha1(open(src, 'rb').read()).hexdigest().upper()[:8]}")


if __name__ == "__main__":
    main()
