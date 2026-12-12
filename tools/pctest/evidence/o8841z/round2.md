# o8841z round 2: unknown-game-build warning

dll: built from b80175c (mod code; cases fixed in 9194031), Game__Shipping__Win64, SHA1 0B87EBE3D3272F5B46134A413E323BA820B7208C, CRC32 B06ACA59
Copy C:\HSTest\K. His install: Steam appid 2397300, buildid 26820056, exe SHA-256 726c10f7e0f894110d0ba8e289c6ba9d7ed8a2c2111c5e8e29c1a47004ba3826.

Run 1 (pctest-o8841z-r2): build_known, build_steam, build_extra_known passed their checks (two SLOW, fps < 65 from other test games); build_unknown and build_note_ends failed: the steps never turned the pretend head on (hsvr.fake_head_pose 1), so the note had no head to go in front of. Test-only fix 9194031.

Run 2 (pctest-o8841z-r2b), same dll:

| case | passed | failed | result | min fps |
|---|---|---|---|---|
| build_known | 4 | 0 | pass | 70.3 |
| build_steam | 3 | 0 | pass | 67.7 |
| build_unknown | 8 | 0 | pass | 71.8 |
| build_note_ends | 5 | 0 | pass | 72 |
| build_extra_known | 4 | 0 | pass | 70.6 |

## Game build: lines (run 2)

### build_known
```
Game build: exe C:\HSTest\K\game\HalfswordUE5\Binaries\Win64\HalfSwordUE5-Win64-Shipping.exe; game folder C:\HSTest\K\game; no Steam app manifest in C:\HSTest
Game build: exe SHA-256 726c10f7e0f894110d0ba8e289c6ba9d7ed8a2c2111c5e8e29c1a47004ba3826 (0.18 s)
Game build: exe 726c10f7e0f8 -> a build the mod was tested on (2 tested build fingerprint(s))
Game build: engine version "5.4.4-2980+++Halfsword+Main", build version "++Halfsword+Main-CL-2980"
```

### build_steam
```
Game build: exe C:\HSTest\K\game\HalfswordUE5\Binaries\Win64\HalfSwordUE5-Win64-Shipping.exe; game folder C:\Games\Steam\steamapps\common\Half Sword (dev_build_game_root); Steam manifest appmanifest_2397300.acf, Steam build id 26820056
Game build: Steam build 26820056 -> a build the mod was tested on (2 tested build fingerprint(s))
Game build: exe SHA-256 726c10f7e0f894110d0ba8e289c6ba9d7ed8a2c2111c5e8e29c1a47004ba3826 (0.12 s)
Game build: engine version "5.4.4-2980+++Halfsword+Main", build version "++Halfsword+Main-CL-2980"
```

### build_unknown
```
Game build: exe C:\HSTest\K\game\HalfswordUE5\Binaries\Win64\HalfSwordUE5-Win64-Shipping.exe; game folder C:\HSTest\K\game; no Steam app manifest in C:\HSTest
Game build: exe SHA-256 726c10f7e0f894110d0ba8e289c6ba9d7ed8a2c2111c5e8e29c1a47004ba3826 (0.16 s)
Game build: exe 726c10f7e0f8 -> NOT a build the mod was tested on: things may break (0 tested build fingerprint(s), built-in list ignored (dev_build_forget_builtin))
Game build: engine version "5.4.4-2980+++Halfsword+Main", build version "++Halfsword+Main-CL-2980"
Game build: note up 80 cm ahead, 24 deg under your view, for 600 s: exe 726c10f7e0f8, ++Halfsword+Main-CL-2980
```

### build_note_ends
```
Game build: exe C:\HSTest\K\game\HalfswordUE5\Binaries\Win64\HalfSwordUE5-Win64-Shipping.exe; game folder C:\HSTest\K\game; no Steam app manifest in C:\HSTest
Game build: exe SHA-256 726c10f7e0f894110d0ba8e289c6ba9d7ed8a2c2111c5e8e29c1a47004ba3826 (0.09 s)
Game build: exe 726c10f7e0f8 -> NOT a build the mod was tested on: things may break (0 tested build fingerprint(s), built-in list ignored (dev_build_forget_builtin))
Game build: engine version "5.4.4-2980+++Halfsword+Main", build version "++Halfsword+Main-CL-2980"
Game build: note up 80 cm ahead, 24 deg under your view, for 3 s: exe 726c10f7e0f8, ++Halfsword+Main-CL-2980
Game build: note removed (its time is up) after 3.0 s shown
```

### build_extra_known
```
Game build: exe C:\HSTest\K\game\HalfswordUE5\Binaries\Win64\HalfSwordUE5-Win64-Shipping.exe; game folder C:\HSTest\K\game; no Steam app manifest in C:\HSTest
Game build: exe SHA-256 726c10f7e0f894110d0ba8e289c6ba9d7ed8a2c2111c5e8e29c1a47004ba3826 (0.11 s)
Game build: exe 726c10f7e0f8 -> a build the mod was tested on (1 tested build fingerprint(s), built-in list ignored (dev_build_forget_builtin))
Game build: engine version "5.4.4-2980+++Halfsword+Main", build version "++Halfsword+Main-CL-2980"
```

## Round 3: NOT installed

2026-12-12 ~04:42Z: the installed Mods\HalfSwordVR\dlls\main.dll is SHA1 F26D6D9E10B03E1214AF81E42F9BAAC6B15785E6 (written 04:28Z, backup-2026-12-12T042820Z-install-fyu1tc-937734dd), not 4A9D8FB7. Thread fyu1tc installed after this branch was cut, so this dll would drop its change. Needs a merge with fyu1tc's commit, a rebuild, and an install over F26D6D9E. His install, ini and save untouched.
