# xutl10 round 1: neck-grab list-dec10 x4 (2026-12-11 12:02-12:13Z)

- dll: branch claude/project-thread-xutl10 = 5b70a8c (tkext1), built in C:\dev\hsvr-xutl10:
  `cmake -S mod -B build-mod -G "Visual Studio 17 2022" -A x64` then
  `cmake --build build-mod --config Game__Shipping__Win64 --target HalfSwordVR` (deps\RE-UE4SS = junction to C:\dev\Half-Sword-VR-\deps\RE-UE4SS).
  SHA1 ED1BD115 (same source as the installed 6EA8A7EE; MSVC builds are not byte-identical).
- Test copy C:\HSTest\X made from his live install (mod ini 4B7E11B9 = his live one).
- 4 runs: `run-suite.ps1 -Copy C:\HSTest\X -List tools\pctest\cases\neck-grab\list-dec10.txt -NoConfirm`, one shared launch each (all 5 cases per launch).
  Full results + full logs: HSVR-Private\xutl10-r1\run1..run4.
- `<case>-<n>.log`: lines from the first "hsvr.foe_bone_at_hand" Script line to the case end, filtered to
  Script, WAIT, expect, EXPECT, Case:, Body grab, Grab, grab, Joints, neck, Neck, Fist, latch, Squeeze, squeeze,
  Hand Block, Release, wrap, Pose: wrists, Pose: actor, Shove, Pinned item, Trap, trap, Capsule, stretched, Turn.
- results.csv: every case and run, result, min fps, failed checks. SLOW = game below 65 fps (runner does not count it).
- squeeze-summary.txt: per run, freeze -> unfreeze pelvis, player drift, hands vs targets, the mod's pick and the bone the game latched.
- ../neck_refpose.txt: ref-pose local rotations of spine_05 / neck_01 / neck_02 / head and the along-bone axis.
