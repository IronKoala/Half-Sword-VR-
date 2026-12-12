#!/usr/bin/env python3
"""Builds the Half Sword VR release zip. Build output: never commit the zip or its staging folder.

  make_release.py --dll main.dll --ue4ss-dir <game>\\HalfswordUE5\\Binaries\\Win64 --version 0.1.0 --out <dir>

--ue4ss-dir is a Win64 folder holding the pinned UE4SS (dwmapi.dll, ue4ss\\UE4SS.dll,
ue4ss\\UE4SS-settings.ini, ue4ss\\LICENSE); only those four files are taken from it.
The ini is mod/HalfSwordVR/HalfSwordVR.default.ini with tools/release/release-overrides.ini applied
(never a player's own ini). Refuses a dll, ini or README that names another game, and anything beyond the\neight allowed files or that looks like a game package or the game's logic. README.txt here goes in the zip root. Prints every file, its size and
SHA1, and the zip's size.
"""
import argparse
import hashlib
import re
import zipfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[1]
DEFAULT_INI = REPO / "mod" / "HalfSwordVR" / "HalfSwordVR.default.ini"
WIN64 = "HalfswordUE5/Binaries/Win64/"
MOD = WIN64 + "ue4ss/Mods/HalfSwordVR/"
UE4SS_FILES = ["dwmapi.dll", "ue4ss/UE4SS.dll", "ue4ss/UE4SS-settings.ini", "ue4ss/LICENSE"]
# Matthew 2026-12-12: zero game code or game files ship. The zip holds exactly the files below,
# nothing else, and no file may be (or contain) an Unreal package, pak, mappings file or a the game's logic path.
ALLOWED = {"Half Sword VR - README.txt", WIN64 + "dwmapi.dll", WIN64 + "ue4ss/UE4SS.dll", WIN64 + "ue4ss/UE4SS-settings.ini",
           WIN64 + "ue4ss/LICENSE", MOD + "dlls/main.dll", MOD + "enabled.txt", MOD + "HalfSwordVR.ini"}
GAME_FILE_EXT = (".uasset", ".uexp", ".ubulk", ".umap", ".pak", ".utoc", ".ucas", ".usmap", ".sav", ".csv", ".json", ".txt.bak")
UE_PACKAGE_MAGIC = bytes.fromhex("C1832A9E")  # FPackageFileSummary tag, little-endian
PAK_MAGIC = bytes.fromhex("E1126F5A")
PRIVATE_MARKERS = re.compile(rb"HSVR-Private|\\private\\|/private/", re.I)
OTHER_GAMES = re.compile(r"blade\s*(&|and)\s*sorcery|\bB&S\b", re.I)


def read_pairs(text):
    pairs = {}
    for line in text.splitlines():
        s = line.strip()
        if s and s[0] not in ";#[" and "=" in s:
            k, _, v = s.partition("=")
            pairs[k.strip()] = v.strip()
    return pairs


def release_ini():
    raw = DEFAULT_INI.read_bytes().decode("utf-8")
    nl = "\r\n" if "\r\n" in raw else "\n"
    lines = raw.replace("\r\n", "\n").split("\n")
    over = read_pairs((HERE / "release-overrides.ini").read_text(encoding="utf-8"))
    for key, val in over.items():
        hits = [i for i, l in enumerate(lines) if l.startswith(key + "=")]
        if len(hits) != 1:
            raise SystemExit("override %s: %d lines in the default ini (need exactly 1)" % (key, len(hits)))
        lines[hits[0]] = "%s=%s" % (key, val)
    text = nl.join(lines)
    if OTHER_GAMES.search(text):
        raise SystemExit("the default ini names another game: " + OTHER_GAMES.search(text).group(0))
    return text.encode("utf-8"), over


def check_no_game_files(entries):
    names = [n for n, _ in entries]
    if set(names) != ALLOWED or len(names) != len(ALLOWED):
        raise SystemExit("zip contents differ from the allowed list: %s" % sorted(set(names) ^ ALLOWED))
    for name, data in entries:
        if name.lower().endswith(GAME_FILE_EXT):
            raise SystemExit("%s: a game file type" % name)
        if data[:4] == UE_PACKAGE_MAGIC or PAK_MAGIC in data[-256:]:
            raise SystemExit("%s: an Unreal package or pak" % name)
        hit = PRIVATE_MARKERS.search(data)
        if hit:
            raise SystemExit("%s: names the game's logic (%s)" % (name, hit.group(0).decode("latin-1")))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dll", required=True)
    ap.add_argument("--ue4ss-dir", required=True)
    ap.add_argument("--version", required=True)
    ap.add_argument("--game-build", default="CL-2980 (UE 5.4.4)")
    ap.add_argument("--ue4ss-version", default="3.0.1 beta, commit e3ba1016")
    ap.add_argument("--out", required=True)
    a = ap.parse_args()

    ini, over = release_ini()
    readme = (HERE / "README.txt").read_text(encoding="utf-8")
    readme = readme.replace("{VERSION}", a.version).replace("{GAME_BUILD}", a.game_build)
    readme = readme.replace("{UE4SS_VERSION}", a.ue4ss_version)
    if OTHER_GAMES.search(readme):
        raise SystemExit("README names another game")
    readme = readme.replace("\r\n", "\n").replace("\n", "\r\n").encode("utf-8")

    dll = Path(a.dll).read_bytes()
    hit = OTHER_GAMES.search(dll.decode("latin-1"))
    if hit:
        raise SystemExit("main.dll has a string naming another game: " + hit.group(0))

    src = Path(a.ue4ss_dir)
    entries = [("Half Sword VR - README.txt", readme)]
    for rel in UE4SS_FILES:
        entries.append((WIN64 + rel, (src / rel).read_bytes()))
    entries += [
        (MOD + "dlls/main.dll", dll),
        (MOD + "enabled.txt", b""),
        (MOD + "HalfSwordVR.ini", ini),
    ]

    check_no_game_files(entries)

    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    zpath = out / ("HalfSwordVR-%s.zip" % a.version)
    with zipfile.ZipFile(zpath, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for name, data in entries:
            info = zipfile.ZipInfo(name, date_time=(2026, 1, 1, 0, 0, 0))
            info.compress_type = zipfile.ZIP_DEFLATED
            info.external_attr = 0o644 << 16
            z.writestr(info, data)
    total = 0
    for name, data in entries:
        total += len(data)
        print("%10d  %s  %s" % (len(data), hashlib.sha1(data).hexdigest()[:8].upper(), name))
    print("ini overrides: " + ", ".join("%s=%s" % kv for kv in over.items()))
    print("unpacked %d bytes (%.2f MB); zip %s %d bytes (%.2f MB)" % (
        total, total / 1048576, zpath.name, zpath.stat().st_size, zpath.stat().st_size / 1048576))


if __name__ == "__main__":
    main()
