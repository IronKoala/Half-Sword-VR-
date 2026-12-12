# r1 notes (installed main.dll 35CF4F75 = ttgwhd 51ea16d6, his ini 4B7E11B9, test copies C:\HSTest\sweep\A and B made from his live install)

Runs (HSVR-Private): sweep-k7qk7k-main-2026-12-11T074354Z (run-parallel, 2 slots allowed only at the start, then 1),
sweep-k7qk7k-main-rest-2026-12-11T085534Z (the 24 cases the first run never reached), sweep-k7qk7k-main-rest2-2026-12-11T091050Z
(run-suite -Fresh on copy A: the 4 neck-grab cases each in a launch of their own + 6 cases lost to the crashes).

## CRASH in the installed dll (reproduced 2 of 2)

The test room opened again right after a neck-grab case (foe held by the head with both hands) -> EXCEPTION_ACCESS_VIOLATION
on the game thread in the first pose tick of the new Willie:
  grab_load_kg dllmain.cpp:23471/23472 (`Call m(g.comp, "GetMass")` on g_wrap[side].comp = the old level's freed foe mesh)
  <- grab_load_lag :23513 <- pose_arm :3798 <- pose_body :5725 <- tick :46327.
- 07:45:55Z copy A, after neck-grab__one_hand_wrench, opening the room for neck-grab__quick_weak (read 0xffffffffffffffff).
- 08:56Z copy A, after neck-grab__quick_weak, opening the room for neck-grab__quick_strong (read 0x1e31d1258).
Dumps: private\sweep-k7qk7k-main-2026-12-11T074354Z\crash-A-0745Z and crash-A-0856Z (pdb private\main.pdb.ttgwhd-51ea16d).
g_wrap has no on_freed hook (it is only refreshed in wrap_tick, which runs after the pose here). In play: a level change while
a hand still holds a body (round end / restart / map change while grabbing a foe) should crash the same way.
Each crash also made run-parallel drop that copy and NOT requeue the rest of its chunk (runner gap; the rest runs above cover them).

## Runner/rig notes
- copy B 08:55Z "RUN ERROR: the mod did not start case stamina-aim__w0_min": the mod never logged the hsvr.case line within 20 s,
  no crash (game quit normally). Case re-run in rest2: pass.
- "could not read" expects = measures the installed dll does not have (mount_l/mount_r/item_l/item_r, thrust_sticks_r/thrust_kept_r):
  rig artefacts, listed per case in failures.md. no-stick__stab_frozen_1 fails ONLY on those.
- No "unknown command" lines appeared in any case log.

## His save's armour (s0)
No helmet: the mod logs "Helmet: ..." only when one is worn, and no case log has it. `worn` reads 2 with a bevor put on by the
bevor cases (foe-aim__wk_armet_1 expects worn >= 11 after putting an armet on and reads 2). So r2 runs on copy A's own save.
