# r3 notes

Run: private\sweep-k7qk7k-reg-2026-12-11T092804Z (run-parallel, copies A+B, only 1 game allowed throughout: recent keyboard/mouse). 132/132 cases, no run errors, no crash.
117 pass (4 of them LEAK), 15 fail in the fresh run. No measures missing from the installed dll in this list.
Known before this sweep (memory, not checked here): crossbow xforearm_l fails since 11-23 (d1858a9 note); xbow_l flaky (right helper hand stops off the crossbow).
Biggest group: two-hand ctl_* line/offset over limits (two_line_max 13-14 cm static on longsword/bastard/warstaff vs < 6), and held_spin over 120-150 deg/s after spin/park cases. xbow_r/xbow_l: no bolt taken from the quiver (bolt_l/bolt_r 0, quiver stays 20).
