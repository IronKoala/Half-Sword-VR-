# 57ijhu r2: pavise two-hand cases with xbow_hand 0 keep + grab retry (Dec 11)

Steps at c7a56779 (no code change since 6adedbd), same dll as r1: main.dll SHA1 `790ab4114872e60e7cad6673151e4b28c32bee91`.
Copy H, same master ini as r1 (0DAFF6F9). List run twice with -Fresh (run-a 12:48Z, run-b 12:54Z). No case SLOW (min fps 66.8-72).
Nothing installed. Weapon in every case: the Tier Knight poleaxe (3.73 kg, 148.7 cm).

## Results

| case | run | pass/fail | two_line_max static / slow / fast | two_off_max | mount_off_l two hands / static / slow / fast | second hand took it |
|---|---|---|---|---|---|---|
| nopav_knight | a | 7/0 pass | 8.91 / 21.52 / 14.82 | - | - | yes, 3.7 cm (touched 2.2) |
| nopav_knight | b | 7/0 pass | 13.71 / 27.23 / 19.00 | - | - | yes, 2.9 cm (touched 1.2) |
| sm_two_hand_heavy_l | a | 20/2 FAIL | 2.02 / 15.34 / 12.82 | - | 2.69 / 2.68 / **6.74** (<6) / **20.95** (<8) | yes, 2.7 cm (touched 1.3) |
| sm_two_hand_heavy_l | b | 21/1 FAIL | 2.02 / 15.43 / 8.82 | - | 2.68 / 2.68 / **7.52** (<6) / 7.92 | yes, 2.6 cm (touched 1.2) |
| sm_two_hand_light_l | a | 19/0 pass | 21.52 / 21.13 / 23.47 | - | 0.88 / 0.97 / 1.53 / 3.41 | 1st squeeze missed (18 cm, needs 10); retry took it at 6.0 cm |
| sm_two_hand_light_l | b | 19/0 pass | 2.11 / 6.46 / 8.53 | - | 0.90 / 0.90 / 1.03 / 3.24 | yes, 6.0 cm (touched 3.8) |
| two_hand_strapped | a | 20/0 pass | 12.25 / 13.20 / 19.11 | - | 0.92 / 0.92 / 1.55 / 1.04 (beside_two 1) | yes, 6.7 cm (touched 4.7) |
| two_hand_strapped | b | 20/0 pass | 2.08 / 6.20 / 13.44 | - | 0.90 / 0.90 / 1.03 / 3.88 (beside_two 1) | yes, 5.4 cm (touched 3.1) |
| two_polehammer | a | 20/0 pass | 6.95 / spread 16.20 / 19.51 / 25.46 / rest 9.23 | 1.89 / 8.67 / 12.07 / 17.38 / 2.64 | - | yes, 2.3 cm |
| two_polehammer | b | 20/0 pass | 7.91 / spread 17.50 / 21.13 / 26.60 / rest 8.91 | 2.14 / 9.26 / 12.82 / 18.04 / 2.49 | - | yes, 2.0 cm |

## Hands apart / main grip behind (max in the swing; Two hands and Two hands trail lines)

| case | run | slow: hands apart for / grip behind | fast: hands apart for / grip behind |
|---|---|---|---|
| nopav_knight | a | 29.8 for 30.8 / 8.3 | 31.4 for 30.8 / 8.8 |
| nopav_knight | b | 29.0 for 30.6 / 0 (no trail line) | 30.3 for 30.6 / 15.8 |
| sm_two_hand_heavy_l | a | 30.2 for 31.5 / 11.6 | 31.8 for 31.5 / 24.7 |
| sm_two_hand_heavy_l | b | 30.5 for 31.4 / 11.5 | 31.9 for 31.4 / 24.7 |
| sm_two_hand_light_l | a | 30.7 for 29.4 / 35.5 | 33.3 for 29.4 / 11.8 |
| sm_two_hand_light_l | b | 30.3 for 31.3 / 11.5 | 31.9 for 31.3 / 22.5 |
| two_hand_strapped | a | 29.3 for 30.5 / 21.2 | 31.6 for 30.5 / 24.8 |
| two_hand_strapped | b | 30.3 for 31.5 / 9.5 | 31.9 for 31.5 / 31.1 |
| two_polehammer | a | 50.1 for 30.8 / 12.8 | 51.6 for 30.8 / 13.9 |
| two_polehammer | b | 50.0 for 30.8 / 13.1 | 51.3 for 30.8 / 14.3 |

(two_polehammer's ~50 cm comes from its own hand_spread 0 20 step.)

## What it says

- With the left controller kept rigid to the right, the line problem is gone: every two_line_max is far inside its bar
  (worst 27.2 on nopav_knight slow, limit 61). Hands now stay ~30-33 cm apart for a ~30 cm grip spread (r1: ~59).
  So r1's 59-72 cm line errors came from the test's two fake hands running separate paths, not from the pavise.
- The one remaining fail is the heavy pavise moving on its forearm: slow 6.74 / 7.52 (<6) both runs, fast 20.95 (<8) in run a,
  7.92 in run b. The drive lines (heavy-pavise-drive-slow-fast.txt) show it thrown 20.7 cm / 17 deg (a) and 17.2 cm / 10 deg (b)
  off its place about 0.3-1 s into the fast swing, then pulled back to 5.8-9.9 cm by the end. The light pavise stays within 3.9 cm.
  nopav_knight has no pavise, so no drive lines there to compare.
- The second hand took the weapon in all 10 runs. Only sm_two_hand_light_l run a needed the retry (first squeeze 18 cm off;
  context in run-a/light-first-grab-miss-context.txt).

## Files

run-a/, run-b/: results.csv, run.txt, summary.txt (phase2.py), expects-<case>.txt, excerpts/<case>.txt (excerpt.py from r1),
heavy-pavise-drive-slow-fast.txt (every Pavise line from the slow swing's start to the fast swing's end). No full logs.
