# Turn now scales the whole cap (12ec4b85), Dec 13

- tools/ini/turn-shares-dec13.txt: made by turn_shares.py from the base-5FC64812 ladder logs (his ini 4EB895BF, 3 runs). share = median (cap - carry)/cap, carry = min(weight about the grip, his full), from the one-hand Hold lines between hsvr.two_reset and the lag read. Two-hand Hold lines log no cap/carry breakdown, so the migration uses the kind's one-hand share for _turn_two.
- Ini chain (inis not committed, they are his): 4EB895BF + 51 missing pose_kind_* defaults (dagger kind, every kind's turn_two) -> migrate_turn_whole_cap.py (migrate-4EB895BF.log, SHA1 5981C6BA) -> apply_kind_notes.py notes-dec13.txt --gain lag=2.5,trail=3 --turn-kinds mace1h,mace2h,axe1h,axe2h,sword2h,polearm (apply-tuned-dec13-w.log) = tuned-dec13-w.ini 05E1829D.
- dll 12ec4b85: SHA1 CCA9A270.
