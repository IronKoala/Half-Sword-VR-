# 57ijhu r10: ride v3 diagnostic (cc77356, TEST dll only, SHA1 C07C1832)

Copy H, master ini 0DAFF6F9 (checked again after), list-r10 -Fresh -Window offscreen. His game and SteamVR were closed.
- run a (07:0xZ): no throw. mount_off_r at the checks: light 5.8 / 5.1 / 3.7 / 4.9 / 20.6, heavy 23.4 / 19.9 / 8.8 / 7.7 / 1.8.
  bash_heavy_r was SLOW (45 fps).
- run b: bash_light_r threw it. mount_off_r 8.2 / 4.2 / 4.0 / 6.9 / **115.4** (third push). bash_heavy_r no throw,
  but it failed the final mount_off_r < 8 check (16.3).

`run-b/bash_light_r-window.txt`: every Pavise / ride check / goes with / Fist / Contact / Body hit / Stab / Script / EXPECT / WAIT line from
1.0 s before to 0.5 s after the first mount_off_r over 100 cm (33.887 s). `run-b/bash_light_r-window-all.txt`: every line in that window, unfiltered.

What the window shows (the ride check lines run every 0.1 s):
- Up to 33.738 s: target 0.0 cm off the drawn socket, last input 0.4 cm off the drawn hand, t 0.00.
- 33.808 s: "goes with" 9.7 cm, before any contact.
- 33.850 s: target **96.1 cm** off the drawn socket, last input 94.3 cm off the drawn hand, **this input 33.8 cm from last**, t 1.00, ok 1.
  That is still before the first contact (33.863 s, Stab impulse 5150 on thigh_l).
- 33.961 / 34.073 s: target 169.9 / 171.7 cm off, while each input moved only 0.4 / 3.4 cm from the last.
- 34.183 / 34.295 s: 113.7 / 49.5 cm, coming back. 34.251 s: "on the right forearm 88.0 cm, 18.5 deg"; the drive shows locked 0.00.
|c| stays 0.4 cm and c turn 0 deg throughout. The 1.7 m is the target's distance from the drawn socket, not c.
