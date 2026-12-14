# Dec 13 evening notes: ladder, eve2 vs his live ini

- dll fc946193 (cg7trt + zmojs0 843c2e4), SHA1 F9D3866A, the same for both sides.
- Base: his live ini 90F8E106.
- New: tuned-dec13-eve2.ini 591F9AFF, made by apply_kind_notes.py live notes-dec13-evening.txt (6d938895) --gain lag=2.5,trail=3 --turn-kinds mace1h,mace2h,axe1h,axe2h,sword2h,polearm. The 5 droop asks go on trail stiffness (apply-tuned-dec13-eve2.txt).
- 35 cells x 3 runs. Base ran on WL1. eve2 ran on WL2, with the run-3 tail on WL1 (eve2/wl1); a cell with n 4 got one extra run where the two met. SLOW (<65 fps) runs were rerun and not counted.
- min_pollaxe_2h is skipped on both sides: the second hand never takes it.
- tuned-dec13-eve.ini C4B02C97 (the turn-cap droop) was superseded after results/droop showed it does not droop; its ladder was stopped.
- table.txt: eve2 vs base. Spec checks: eve2 32/6, base 28/10 (spec-base.txt).
