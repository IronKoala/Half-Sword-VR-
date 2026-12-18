# Safe installs: one checked batch per playtest

From 2026-12-14 (Matthew: "Might as well do all 6"). Before this, every thread installed its own fix the moment its own new
cases passed: about 12 builds went into his game in 9 hours, each checked only on its own cases, and things that used to work
broke without anyone seeing it. Now fixes collect on one branch and go into his game together, once, after a regression run,
an independent review and with a change list. Every install can be undone in one command.

The rules that stay: back up before every install (the scripts do it), one installer at a time (a lock file), never touch his
files while his Half Sword is open, install without asking him, and the installed commit becomes `main`.

## The six practices

1. **One install per batch.** Threads merge finished fixes into the `candidate` branch instead of installing. The batch goes
   into his game once, before he plays.
2. **Release gate.** The candidate passes `tools/pctest/cases/release-gate/list.txt` (about 20 minutes on one test copy, his
   ini) before it is installed. A thread still runs only its own fix's cases while developing (Nov 23 rule); the gate runs
   once per batch.
3. **Independent review.** Before the install, a reviewer that has not seen the threads' reasoning reads the whole batch diff
   for bugs.
4. **Last good + rollback.** Every install keeps an exact copy of what went in. After he says a build played well it is marked
   last-good, and `tools\install\rollback.ps1` puts it back (dll and his ini of then) in one command.
5. **Untestable behaviour ships switched off.** If the rig can't test a new behaviour, it ships behind an ini key that is off
   by default, until a playtest shows it works.
6. **Change list.** Each install comes with a short list: what changed, which settings moved, what is switched off, what to
   watch for while he plays.

## For a thread: finishing a fix

1. Develop on your own branch, started from `origin/main` (= what he plays). Test with your fix's own cases.
2. If the rig can't test the new behaviour (it needs his hands, a level the rig can't reach, a feel judgement), put it behind
   an ini key whose default is OFF in `config.hpp` and `HalfSwordVR.default.ini`. Code that is only reached when the key is
   on is fine to ship.
3. Weight or hold changes also run the full weight ladder on his ini first (weight-ladder rule, Dec 13).
4. Merge your branch into `candidate` (create it from `origin/main` if it does not exist):

   ```
   git fetch origin main candidate
   git checkout -B candidate origin/candidate        # or: git checkout -B candidate origin/main  (first fix of a batch)
   git merge --no-ff origin/claude/project-thread-<id> -m "Merge claude/project-thread-<id> into candidate" \
     -m "Watch: <what he will notice, and where; one line per thing>" \
     -m "Switch: <key>=1 <what it turns on>   (only if step 2 applied)"
   git push origin candidate
   ```

   On a conflict: merge `origin/candidate` into your own branch, resolve it there, run your cases again, then merge into
   `candidate`. If the push is rejected (someone merged first), fetch and repeat; never force-push `candidate`.
   The `Watch:` and `Switch:` lines are read by `changelist.py`; without a `Watch:` line he gets no hint what to look for.
5. Tell the coordinator "ready in candidate: <one line>, Watch: ..., Switch: ...". **Do not install.** Your PR stays open
   against `main`; it shows as merged once the batch lands on `main`.

## For the installer: putting a batch in

The coordinator names one thread as the installer for a batch (one at a time). Do it before he plays, never while his Half
Sword is open.

1. **Build** the candidate tip on the PC (incremental build folder; `-m:4` at most if his game could be open).
2. **Gate** on one test copy, from a checkout of the candidate tip:

   ```
   powershell -NoProfile -ExecutionPolicy Bypass -File tools\pctest\run-suite.ps1 -Copy C:\HSTest\<X> `
     -List tools\pctest\cases\release-gate\list.txt -Dll <build>\main.dll `
     -BaseIni "C:\Games\Steam\steamapps\common\Half Sword\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR\HalfSwordVR.ini" `
     -Out C:\Users\matth\Documents\Codex\HSVR-Private\gate-<sha8>
   py -I tools\pctest\cases\release-gate\gate.py C:\Users\matth\Documents\Codex\HSVR-Private\gate-<sha8>
   ```

   If the batch also changes his ini (`--ini-after` below), give `-BaseIni` the NEW ini, so the gate checks what he will play.

   - `PASS` (exit 0): go on.
   - `CHANGED` (exit 2): a weight-ladder cell moved past the noise band. Go on only if the batch holds a weight/hold change
     that meant to move it (and ran the full ladder); say so in the change list. Otherwise treat it as FAIL.
   - `FAIL` (exit 1): run the failing case once on the installed build (`main`'s dll). Passes there = the batch broke it:
     find the merge that did (run the case on the candidate without it), `git revert -m 1 <merge>` on `candidate`, push, tell
     that thread, re-run the gate. Fails there too = the case went bad on the installed build: move it to the EXCLUDED block
     of the list with the reason, and say so.
   - `RERUN` (exit 3): only SLOW runs (starved game); run again.
   - A `LEAK` note (failed sharing a launch, passed alone) is not a block, but tell the thread whose case it is.
3. **Review**: start a fresh reviewer (a subagent) and give it only `git diff origin/main...origin/candidate` (plus the files it
   asks for), not the threads' messages or reasoning. Ask it for correctness bugs: crashes, null/unchecked game pointers, state
   not reset on level change, ini keys read but not registered, defaults that differ between `config.hpp` and
   `HalfSwordVR.default.ini`, new behaviour on by default that the rig can't test, and anything that changes game objects'
   own physics (vanilla by default). It writes `review.md` whose first line is `# Review: OK` or `# Review: BLOCK`, then the
   findings. Also run `python3 tools/check_private.py` on the candidate. BLOCK: revert that merge or have the thread fix it,
   then gate again.
4. **Change list**:

   ```
   py -I tools\install\changelist.py --from origin/main --to origin/candidate --gate <gate folder> --review review.md --out changes.md
   ```

   Add `--ini-before <his ini> --ini-after <new ini>` only if the batch changes his ini (only when he asked for it).
5. **Install** (backs up first, refuses while his game runs, holds the lock, checks the gate ran on this exact dll, then fast-forwards `main`):

   ```
   powershell -NoProfile -ExecutionPolicy Bypass -File tools\install\install.ps1 -Dll <build>\main.dll -Pdb <build>\main.pdb `
     -Sha <candidate sha> -Gate <gate folder> -Review review.md -ChangeList changes.md -Repo <checkout>
   ```

   If the PC safety layer refuses, cite his standing install messages (memory: install-test-rules.md); never ask him.
6. Post `changes.md` to the coordinator, who gives it to him before he plays. After that `candidate` == `main`; the next batch
   starts from there.

## After he plays

- He says the build played well: `powershell -NoProfile -ExecutionPolicy Bypass -File tools\install\mark-good.ps1 -Note "<his words, short>" -Repo <checkout>`.
  It records the live dll and ini as last-good and pushes a `good-<UTC>-<sha8>` tag (tags are never moved; the newest one is
  the last good build).
- He says it's worse / something broke: `powershell -NoProfile -ExecutionPolicy Bypass -File tools\install\rollback.ps1` puts last-good back (dll and the
  ini he played it with; `-KeepIni` keeps his current ini). `-To <sha>` or `-To <folder>` picks another build; `-List`
  shows everything. `main` is not moved back; the fix goes forward through `candidate` and the gate.

## Where things are on the PC

- `HSVR-Private\installs\ledger.csv`: every install, adopt, rollback and good mark (UTC, commit, dll and ini SHA1, folder).
- `HSVR-Private\installs\<UTC>-<sha8>\`: `before\` (dll, pdb, ini, save, settings that were live), `installed\` (exactly what
  went in), `changes.md`, `gate.md`, `review.md`.
- `HSVR-Private\installs\last-good.txt`: `<sha> <folder>` of the last good build.
- Old-style `HSVR-Private\backup-<UTC>-install-<thread>-<sha>` folders hold the build BEFORE that install;
  `rollback.ps1 -To <that folder>` restores one.
- First use: `install.ps1 -AdoptCurrent -Sha <installed commit>` records what is live now so it can be marked good and rolled
  back to.

## Emergencies

A build that crashes or breaks the game for him: roll back first (`rollback.ps1`), then fix through `candidate`. If a
one-line hotfix truly can't wait for a gate run, `install.ps1 -SkipGate "<reason>"` still backs up, locks and writes the
ledger, and the reason is recorded; the gate runs on the next batch as usual.

## The release gate list

`tools/pctest/cases/release-gate/list.txt`: grab/hold, two-hand switch/reach/park, fists (walk, punch, kick, door), holster
(wheel, two-hand sheathe), strapped pavise (spawn, grip, two-hand, bash), body grabs/lift, disarm, stab/lodge into a foe,
walking/jump/stairs, foe fight basics, and four weight-ladder cells compared with `baseline.json`. Every case passed on the
installed build when it was added (`baseline.md`). Known-flaky and rig-broken cases are listed as EXCLUDED with the reason.
After a batch that meant to change weight/hold is installed, refresh the ladder baseline: run the gate on the installed build
and `gate.py <folder> --write-baseline`.
