# xutl10 round 3: 6dcf6d5 + build fix 0678f4a (2026-12-11 12:45-12:58Z)

- 6dcf6d5 did not compile (now_seconds() unqualified in the follow-aid log); 0678f4a qualifies it as hsvr::now_seconds().
- dll SHA1 ABF7D00E505E491FB9866E72FE52536806A8BDDB; built and run only while no other test game or compiler ran.
- list-dec10 x2 on C:\HSTest\X (`<case>-1/2.log`), list-xutl10-sanity once (`<case>-sanity.log`). Full logs HSVR-Private\xutl10-r3.
- results.csv (min fps per run), neck-summary.txt (neck chain twist, strain/state, wrench N m, latched bones),
  miss-summary.txt (every run where a hand did not end on the head: follow lines in the 1.5 s before the squeeze, arm-stretch lines, squeeze Grab lines),
  neck_constraints.md (Willie's neck constraint limits/profiles/drives and what holds an awake head).
- Per-run filtered logs of r1-r3 are committed this time (force-added: .gitignore drops *.log).
