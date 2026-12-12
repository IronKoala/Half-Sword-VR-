# xutl10 round 2: axis fix 94c5745 (2026-12-11 12:26-12:41Z)

- dll built from 94c5745 in C:\dev\hsvr-xutl10 (same cmake commands as round 1), SHA1 FDEE3CFD8396BA18F724B34FFA0634646A63A2A1.
  Built and run only while no other test game or compiler was running.
- list-dec10 x3 on copy C:\HSTest\X (one shared launch each, -NoConfirm): `<case>-1..3.log`.
- `tools/pctest/cases/neck-grab/list-xutl10-sanity.txt` once: head-grab cases from list.txt..list5.txt not in list-dec10, the ground-neck
  wrench cases and the arm-injury cases: `<case>-sanity.log`.
- Logs: same filter as r1, plus every "Joints:" line from the case start (the "along-bone axis in its own frame" lines come before the grab).
  Full logs: HSVR-Private\xutl10-r2\run1..3, sanity.
- results.csv: result, min fps, failed checks. neck-summary.txt: per run, neck chain twist (neck_01+neck_02+Head), strain/state, wrench N m, latched bones.
