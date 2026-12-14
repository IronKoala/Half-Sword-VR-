# Droop check, Dec 13 evening playtest

- Tracks: tools/pctest/cases/weight/droop-dec13-min.csv (log 808.7-816.0, min Willie, 2H axe one hand, arm out) and droop-dec13-med.csv (log 1487.3-1493.4, medium Willie, 2H axe one hand). Cut with tools/replay/deep_track.py, which picks the stillest 6-8 s of the right controller.
- Cases: gen_droop.py, cells min/med x axe2h, mace2h (maul), pollaxe, mace1h, one hand. 2 runs each, SLOW (<65 fps) runs rerun.
- dll: fc946193 (cg7trt merged with zmojs0 843c2e4), SHA1 F9D3866A. Base = his live ini 90F8E106; new = tuned-dec13-eve.ini C4B02C97.
- table.txt: droop = one_turn_r_slow, the median degrees the weapon sits off the controller while the hand moves under 1 m/s.

## Result
Droop is unchanged by the new ini (within run noise; min pollaxe and med mace1h scatter between runs on both inis). Example, medium 2H axe:
- Hold lines: turn cap 11.3 -> 7.9 N m.
- Torque actually carried on the hold: 4.7 -> 4.0 N m.
- So the cap never binds on a still hold. The sag comes from the turn stiffness (21.2 N m/rad, the same on both inis): 4.7/21.2 rad.
- The cap's "weight about the grip" term (12.0) is about 2.5x the static torque. To droop by the cap, turn would need to be about x0.35-0.4. Or the turn stiffness (trail) would have to drop. With --turn-kinds, trail notes go to the cap, so the stiffness never moves.
