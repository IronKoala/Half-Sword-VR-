# 57ijhu r11: ride v3 with the drive target kept within his arm's reach (b5739c9, TEST dll only) vs noride_

dll b5739c9: SHA1 6AC9FF04, CRC C5E7B16B. Not installed. Copy H, master ini 0DAFF6F9 (checked again after).
list-r11 -Fresh -Window offscreen twice: run a 07:29-07:37Z, run b 07:43-07:51Z. His game and SteamVR were closed.
Run b had 4 cases below 60 fps (bash_light_r 58.9, grip_twist_fist 54.3, sm_grip_heavy_l 59.8, sm_two_hand_heavy_l 55.6).
I re-ran those 4 cases at 08:01-08:05Z in run-slow/ (68-72 fps); all 4 passed.
Summaries are like r9's; each riding case adds "ride check: N lines, max target X cm off the drawn socket".
No mount_off reached 50 cm in any run, so there are no window files.

## Flags

- **Max ride-check target off the drawn socket (bash):** heavy 30.6 (a) / 38.4 (b); light 22.8 (a) / 17.8 (b) / 21.9 (slow).
  r10 reached 171.7. Grip and non-bash cases: 0.0-3.9.
- **mount_off over 30 cm:** riding: none (max 23.5). noride_bash_heavy_r run b: 33.2. The worst riding forearm line was
  34.7 cm / 90.8 deg (bash_heavy_r a, 32.11 s, mid-push); it was back within 8.1-18.4 cm at the next checks.
- **Free-air goes-with over 5 cm:** bash_heavy_r b: 2 (worst 6.8 cm / 16 deg). bash_light_r b: 1 (5.5 cm / 14 deg). None elsewhere.
- **Grip values:** sm_grip_heavy_l passes all 3 runs, with grip and held checks at 0.01-0.03 cm (one 0.99 at B3).
  heavy_fingers passes both runs: worst 0.3 / 1.3 cm, 0.0 / 1.6 deg. grip_twist_fist mount_off_l 0.00-0.02.
- **No pavise lost** (no "comes off" line) and held_r = 0 after every bash.
- **Fails:** bash_heavy_r a, final mount_off_r 9.42 (limit 8). noride_bash_heavy_r b, final 14.16.
  grip_twist_fist b mount_twist_l 81.9 at 54 fps; the 72 fps re-run passed.

## Foe: consciousness before -> after, foe_dist after three pushes (cm)

| case | run a | run b | slow |
|---|---|---|---|
| bash_heavy_r (ride) | 96 -> 13, 56 | 95 -> 64, 30 | |
| bash_light_r (ride) | 98 -> 80, 32 | 96 -> 69, 80 | 97 -> 53, 30 |
| noride_bash_heavy_r | 95 -> 59, 47 | 97 -> 17, 43 | |
| noride_bash_light_r | 99 -> 74, 240 | 96 -> 61, 85 | |
