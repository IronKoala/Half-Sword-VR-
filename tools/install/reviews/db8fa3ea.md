# Review: OK

Batch origin/main 6bfa8542 -> candidate db8fa3ea, reviewed in four independent parts (each by a fresh reviewer given only that diff and the source tree):

- 6bfa8542..298230d5: OK, 3 should-fix (sent to their threads; fixed in the next parts): tools/install/reviews/298230d5.md
- 298230d5..6a8c4c76: OK, 1 should-fix (snap-turn spike may leave one tick): tools/install/reviews/6a8c4c76.md
- 6a8c4c76..b5080054: OK, notes only: tools/install/reviews/b5080054.md
- b5080054..db8fa3ea: OK, notes only (below)

---

## Part 4: b5080054..db8fa3ea

No block or should-fix findings. The change is small: the per-kind turn clamp goes from 4 to 10, the solver-inertia rejection log is re-armed after a good read, and two comments are updated. None of it touches array dimensions, the parser, or the defaults.

## Findings

- note: mod/HalfSwordVR/src/dllmain.cpp:26392. The `FlatArm::turn_kind` field comment still says "(pose_kind_*_turn_*, 0.01-4)". The clamp at dllmain.cpp:26634 is now 0.01-10, and the default ini (HalfSwordVR.default.ini:1655) now says 0.01-10. Only the comment is stale; behaviour is unaffected.
- note: mod/HalfSwordVR/src/dllmain.cpp:26591 (this predates the change). The `flat_kind_tuning` header says "turn x the turn's strength cap (never above 1 ...)". That has been wrong since the Dec 14 change that allowed values above 1, and it is wronger now with a cap of 10.
- note: mod/HalfSwordVR/src/dllmain.cpp:26645 (this predates the change). The "Kind:" log prints the unclamped `t`. An ini value above 10 (for example 15) logs "turn x15.00" while x10 is applied. With the cap now at 10 this is unlikely to matter, but the log can mislead during tuning.
- note: mod/HalfSwordVR/src/dllmain.cpp:25723. Resetting `told_bad = false` after a good read is correct: it logs once per change from good to bad. If the read keeps switching between good and bad, it can log at most one rejection line and one "turns with the solver's inertia" line every 0.5 s per cache entry (g_solver_ii[4]). That rate is bounded, so it can't flood the log in a harmful way.
- note: config.hpp:703-705. The new comment says both joint ends go to centre of mass under `pose_free_joint_at_com`. The code matches: dllmain.cpp:8690/8697 and 40859/40866 call `free_joint_at_com` and `free_joint_frame2_at_com` under the same key. The key is registered at config.cpp:594 and its default is true.

## What I checked

I checked the whole diff against the db8fa3ea tree, including:
- every use of `turn_kind`: the clamp at :26634, `rot_max` at :26796 and its use as `InForceLimit` at :26046, and the grip-flip cap at :27989-27997. A larger multiplier stays finite and positive, so it cannot cause a NaN or a division by zero.
- the `pose_kind[9][24]` array (config.hpp:849, unchanged) against the parser loops in config.cpp:652-674 (k 1..8, v 0..23, names[9][24]) and the indices v[0..23] in `flat_kind_tuning`. All are in bounds.
- that the ini range text matches the clamp.
- the logic of the `told_bad` reset.
