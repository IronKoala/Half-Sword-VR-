# Dec 13 evening notes, v3 ini vs his live ini (Dec 14)

- dll a10333d5 (includes foe AI 459c1d cb0662d9), SHA1 952EDF00, on both sides.
- Base: his live ini 90F8E106.
- New: tuned-dec13-v3.ini 46EFED29, made by apply_kind_notes.py live notes-dec13-evening.txt --gain lag=2.5,trail=3 --at min=0.14,giga=0.77 (no --turn-kinds: trail and droop notes go on trail stiffness; --at holds the other Willies' spots). The apply log is apply-tuned-dec13-v3.txt.
- Each side ran the droop cells (list-droop, 2 runs) then 35 cells x 3 in one list. Base ran on WL1, new on WL2. SLOW (<65 fps) runs were rerun and not counted.
- droop-table.txt: gen_droop.py table. table.txt: table.py (droop case folders now left out, as they share cell names). spec-base.txt: the base side's spec checks.
- turn-read-v3.txt: turn_read.py on med_axe1h_1h, med_mace2h_1h and min_axe2h_2h, the turn drive in the swing window.
