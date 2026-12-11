# b96ejq: swing cap per weapon kind (8131efa), 2026-12-11

Build 8131efa, main.dll SHA1 3F70D69BBFAD9148B9A8D3E8B66812DF4CA7251B, CRC32 B256B7FE. Suite `cases/swing-cap/list-kind.txt`
on test copy C:\HSTest\E (offscreen, focus 0.0 s every launch). All 6 cases pass 6/0. The two min cases ran below 65 fps
(39-40 fps, so they count as SLOW). Their cap numbers still read fine.

| case | Kind line | SwingCap (case weapon) | top hand / tip cm/s |
|---|---|---|---|
| min_mace1h | none | cap 829 cm/s, 12.2 rad/s (MR -1.00, stamina 100, kind x1.00, x0.71) | 1099 / 1276 |
| min_mace1h_k05 | `swing cap x0.50` | cap 415 cm/s, 6.1 rad/s (MR -1.00, stamina 100, kind x0.50, x0.36) | 715 / 564 |
| min_arming_k05mace | none | cap 852 cm/s, 18.6 rad/s (MR -1.00, stamina 100, kind x1.00, x0.71) | 1081 / 1083 |
| med_mace1h | none | cap 931 cm/s, 13.7 rad/s (MR 0.00, stamina 100, kind x1.00, x0.80) | 1150 / 1217 |
| med_mace1h_kmed05 | `swing cap x0.59` | cap 551 cm/s, 8.1 rad/s (MR 0.00, stamina 99, kind x0.59, x0.47) | 834 / 817 |
| max_arming_k05 | none | no SwingCap lines for the giga Willie (uncapped) | 1803 / 2228 |

Every case's first SwingCap line (3.40 kg weapon, MR 1.00, cap 744 cm/s) comes from the room before the case's Willie is
set up. It is the same in every case and is left out above.

- With k05 the min mace cap is exactly half of the default: 829 -> 415 cm/s, 12.2 -> 6.1 rad/s.
- The medium Willie gets x0.59, not x0.50. Its body size sits slightly below `pose_kind_med_at`, so the log-space blend
  toward `_small` (1.0) gives 0.5^~0.76. This is what the code is meant to do.
- Side effect: with a kind cap below 1, the stamina "swing cap" give-back is (1/cap)^pose_stamina_cap_power. So x0.5 makes
  the mace's swing burn x8 (stamina `swing cap 15.63` vs 1.95 at x1.00). min_mace1h_k05 right-hand burn was 176-200 vs 21-37.

Installed 2026-12-11 14:25 UTC over 0235478C. Backup:
`ue4ss\Mods\HalfSwordVR\private\backup-2026-12-11T142555Z-install-b96ejq-8131efa` (dll, ini, GameProgress.sav, Settings.sav).

## Round 2: 09e864a, speed only (Matthew picked "Speed only, stamina as today")

Build 09e864a, main.dll SHA1 341DF95533476A13BEB9E27F42C0550920D65E9E, CRC32 9B7D750D. Ran `list-kind-stamina.txt`
(min_mace1h + min_mace1h_k05) on C:\HSTest\E, offscreen, focus 0.0 s. Both cases pass 6/0. They count as SLOW (26 / 15 fps
while another copy was running).

| case | Kind / SwingCap | stamina "x swing cap" | right-hand burn | top hand / tip cm/s |
|---|---|---|---|---|
| min_mace1h | kind x1.00, cap 829 cm/s, 12.2 rad/s | 1.95 | 6-19 per line, peak 156 | 1147 / 1439 |
| min_mace1h_k05 | `swing cap x0.50`, cap 415 cm/s, 6.1 rad/s | 1.95 (was 15.63 in 8131efa) | 6-33 per line, peak 67 | 721 / 721 |

The kind cap now only slows the swing. Stamina uses the same factor as with no kind cap.
Installed 2026-12-11 14:33 UTC over 3F70D69B. Backup: `private\backup-2026-12-11T143311Z-install-b96ejq-09e864a`.
