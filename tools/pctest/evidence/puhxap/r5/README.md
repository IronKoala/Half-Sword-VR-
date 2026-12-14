# puhxap r5: two_hand_head_70 regression

## Step 1: what the failing runs show (read from the logs, before any bisect)

Sources: the c71wjh r8 passes (bf501897 = dll 7FF5EB84, copy C:\HSTest\I) and the on1c8x r2 regress runs
(5FF3ED57 and 346ad068/9fb3312, both on copy C:\HSTest\A). Columns from each case's HalfSwordVR.log, case begin to end:

- scale = the player's Character Scale / Mass Scale, muscle = his Muscle Rate (Strength lines)
- gripT, you_consc_pain = the player's grip T, Consciousness and Pain on the first "Body grab: left 0.33 s" line
- release_max = highest "release rate" on the Body grab lines; let_go = "hand let go after N s" (right, left)
- wrist / his_neck / Nm_cap = last-but-highest "your wrist turns ... neck_01" line: wrist deg, his neck deg since the hold, N m on head (cap)
- neck01 strain/health = max strain / min health on the "Joints: ... neck_01" lines after the mark (health 0 = snapped)
- foe_consc = the foe's consciousness on the victim part of the Body grab lines, first -> lowest
- foe_ai_lines = AiSee foe lines after the mark with parry/dodging/intent/threatened non-zero (the foe is frozen 2 and passive: none)
- putbacks = "Capsule: the game moved it sideways ... (put back)" lines (player_hold), and the biggest
- block_drop_off_s = first Body grab line (s after the grab) with the "block drop" gate at 0

| run | fails | failed | scale | muscle | gripT | you_consc_pain | release_max | let_go | wrist | his_neck | Nm_cap | neck01_strain/health | foe_consc | foe_ai_lines | putbacks | block_drop_off_s |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| neck-new/two_hand_head_70 | 0 |  | 0.9603/1.096 | 0.3845 | 588 | 99/0.0 | 0.00 | held | 70 | -25 | 82/146 | 1.00/0 | 96->0 | 0 | 44 (max 7.6 cm) | 0.56 |
| neckrest-new/two_hand_head_70_b | 0 |  | 0.9603/1.096 | 0.3845 | 709 | 64/283192688.0 | 0.99 | 5.85, 5.98 | 70 | 40 | 48/148 | 1.00/0 | 94->0 | 0 | 45 (max 5.9 cm) | 0.56 |
| thh70-5FF3ED57/thh70_a | 0 |  | 0.8750/0.750 | -1.0000 | 245 | 98/0.0 | 0.94 | 3.88, 3.92 | 70 | 46 | 36/61 | 1.00/0 | 97->0 | 0 | 44 (max 11.9 cm) | 0.56 |
| thh70-5FF3ED57/thh70_b-fresh | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 232 | 97/1.3 | 1.00 | 0.74, 0.79 | 30 | 7 | 35/59 | 0.00/100 | 93->93 | 0 | 56 (max 7.3 cm) | 0.56 |
| thh70-5FF3ED57/thh70_b | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 223 | 60/9.2 | 0.96 | 0.93, 0.94 | 28 | 8 | 30/43 | 0.00/100 | 94->94 | 0 | 56 (max 10.4 cm) | 0.56 |
| thh70-5FF3ED57/thh70_c-fresh | 2 | grab_head_r = 1 (is 0) - the right hand is on his head, not ; neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 244 | 98/0.7 | 0.99 | 0.69, 1.08 | - | - | - | 0.00/100 | 20->20 | 0 | 59 (max 0.7 cm) | 0.56 |
| thh70-5FF3ED57/thh70_c | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 245 | 98/0.2 | 0.99 | 0.69, 0.69 | 30 | 8 | 33/61 | 0.00/100 | 99->99 | 0 | 56 (max 5.0 cm) | 0.56 |
| thh70-5FF3ED57/thh70_d-fresh | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 242 | 97/1.8 | 0.96 | 0.73, 0.73 | 30 | -2 | 47/61 | 0.00/100 | 97->96 | 0 | 57 (max 6.5 cm) | 0.56 |
| thh70-5FF3ED57/thh70_d | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 244 | 97/1.1 | 1.00 | 0.71 | - | - | - | 0.00/100 | 97->94 | 0 | 57 (max 12.8 cm) | 0.56 |
| thh70-9fb3312/thh70_a-fresh | 0 |  | 0.8750/0.750 | -1.0000 | 244 | 98/1.6 | 0.70 | held | 70 | 39 | 47/61 | 1.00/0 | 96->0 | 0 | 44 (max 11.7 cm) | 0.56 |
| thh70-9fb3312/thh70_a | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 296 | 59/5814409.2 | 0.95 | 0.69, 0.69 | 30 | -1 | 46/63 | 0.00/100 | 96->96 | 0 | 56 (max 6.3 cm) | 0.56 |
| thh70-9fb3312/thh70_b-fresh | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 245 | 98/0.6 | 1.00 | 1.03, 1.09 | 30 | 2 | 41/61 | 0.06/100 | 86->86 | 0 | 57 (max 15.4 cm) | 0.56 |
| thh70-9fb3312/thh70_b | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 309 | 62/25.3 | 0.97 | 0.74, 0.72 | - | - | - | 0.00/100 | 20->20 | 0 | 60 (max 8.4 cm) | 0.56 |
| thh70-9fb3312/thh70_c-fresh | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 246 | 98/0.0 | 0.97 | 0.84, 0.88 | 30 | 2 | 42/61 | 0.00/100 | 96->96 | 0 | 57 (max 0.6 cm) | 0.55 |
| thh70-9fb3312/thh70_c | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 245 | 98/1.0 | 0.99 | 0.68, 0.69 | 30 | 15 | 23/59 | 0.00/100 | 76->76 | 0 | 57 (max 0.6 cm) | 0.56 |
| thh70-9fb3312/thh70_d-fresh | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 357 | 71/10.2 | 0.97 | 1.29, 1.60 | 70 | 42 | 48/48 | 1.00/0 | 96->13 | 0 | 56 (max 10.7 cm) | 0.56 |
| thh70-9fb3312/thh70_d | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 247 | 99/0.5 | 0.99 | 0.69, 0.69 | 30 | -3 | 49/61 | 0.00/100 | 99->99 | 0 | 56 (max 9.4 cm) | 0.56 |

### What it says

1. Every failure is the same thing: **both hands let go 0.7-1.3 s after the grab**, before the wrench gets past 30 deg
   (wrist 30, his neck within +-15 deg, neck_01 strain 0, health 100). Both hands were on his Head in every run except
   thh70_c-fresh (grab_head_r missed once).
2. The let-go starts when the "block drop" gate turns 0 at 0.56 s on every run (pass or fail). From then on, on copy A
   the "release rate" climbs 0.28 -> 0.5 -> 0.75 -> ~1 and the hands open (~0.4 s later). On the c71wjh pass (two_hand_head_70)
   release rate stays 0.00 the whole wrench; in two_hand_head_70_b it reaches 0.99 only after the snap (let go at 5.9 s).
3. The player is a different body: c71wjh ran on copy I, a Willie of scale 0.96 / mass 1.10 / Muscle Rate 0.38, grip T 588-709.
   Every on1c8x run ran on copy A, scale 0.875 / mass 0.75 / Muscle Rate -1.0 (the weakest), grip T ~245 (223-357).
   The two passes on copy A (thh70_a on 5FF3ED57, thh70_a-fresh on 9fb3312) are the ones where the neck went before the
   release finished (let go at 3.9 s / held).
4. Not the foe: foe consciousness 93-99 at the wrench (same as the passes), no foe AI action lines (frozen, passive),
   player_hold put-backs 44-60 a case at up to 7-15 cm on both pass and fail.
5. Some failing runs start the grab with the player's own consciousness at 58-71 and pain 7-25 (shared launches after an
   earlier case); the fresh-launch failures have 97-99, so that is not the cause.

So the c71wjh -> 5FF3ED57 comparison is not like for like: it changed the copy (save: player size and strength) as well as the dll.
The bisect below therefore runs on ONE copy, and also runs bf501897 (the c71wjh tip) on it as the control, and the
latest (968ce3b7) with copy I's save, to split "code" from "weak Willie save".

## Step 2: control before bisecting (copy C:\HSTest\puhxap, 2026-12-14 ~06:30Z)

The two ends of the bisect range, each on copy I's save (29C8A837: scale 0.96, mass 1.10, Muscle Rate 0.38) and on copy A's
save (40C95474: scale 0.875, mass 0.75, Muscle Rate -1.0), two_hand_head_70 alone, 4 fresh launches each, same base ini
(HSVR-Private HalfSwordVR.ini.on1c8x-base), list tools/pctest/cases/neck-grab/list-puhxap-r5.txt:

| dll | copy I save | copy A save |
|---|---|---|
| 7FF5EB84 (c71wjh bf501897, the passing build) | 4/4 pass (one SLOW at 51 fps, but passed) | 1/4 pass |
| 5FF3ED57 (3vx4g3 968ce3b7, installed, "failing") | 4/4 pass | 0/4 pass |

Per run (same columns as step 1):

| run | fails | failed | scale | muscle | gripT | you_consc_pain | release_max | let_go | wrist | his_neck | Nm_cap | neck01_strain/health | foe_consc | foe_ai_lines | putbacks | block_drop_off_s |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 5FF3ED57-copyA/thh70_a-fresh | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 241 | 91/5.3 | 0.99 | 0.69, 0.71 | - | - | - | 0.00/100 | 88->88 | 0 | 56 (max 9.9 cm) | 0.56 |
| 5FF3ED57-copyA/thh70_b-fresh | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 208 | 83/3.8 | 0.99 | 0.68, 0.71 | - | - | - | 0.00/100 | 59->59 | 0 | 57 (max 11.6 cm) | 0.56 |
| 5FF3ED57-copyA/thh70_c-fresh | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 246 | 98/1.7 | 0.96 | 0.17, 0.86, 1.37 | 30 | 25 | 8/61 | 0.07/100 | 59->57 | 0 | 57 (max 13.0 cm) | 0.56 |
| 5FF3ED57-copyA/thh70_d-fresh | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 284 | 57/151.3 | 0.98 | 0.69, 0.69 | 30 | -4 | 51/62 | 0.00/100 | 86->86 | 0 | 56 (max 12.2 cm) | 0.56 |
| 5FF3ED57-copyI/thh70_a-fresh | 0 |  | 0.9603/1.096 | 0.3845 | 586 | 98/1.0 | 0.13 | held | 70 | 47 | 34/145 | 1.00/0 | 77->0 | 0 | 45 (max 16.3 cm) | 0.56 |
| 5FF3ED57-copyI/thh70_b-fresh | 0 |  | 0.9603/1.096 | 0.3845 | 587 | 98/0.0 | 0.89 | 1.64 | 70 | 47 | 34/146 | 1.00/0 | 96->0 | 0 | 45 (max 8.9 cm) | 0.56 |
| 5FF3ED57-copyI/thh70_c-fresh | 0 |  | 0.9603/1.096 | 0.3845 | 675 | 66/8.6 | 0.00 | held | 70 | 43 | 40/123 | 1.00/0 | 96->0 | 0 | 45 (max 8.9 cm) | 0.55 |
| 5FF3ED57-copyI/thh70_d-fresh | 0 |  | 0.9603/1.096 | 0.3845 | 1141 | 96/175.5 | 0.73 | held | 70 | 31 | 59/188 | 1.00/0 | 96->0 | 0 | 45 (max 6.6 cm) | 0.56 |
| 7FF5EB84-copyA/thh70_a-fresh | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 246 | 98/0.0 | 0.98 | 0.96, 1.04 | 30 | 14 | 24/61 | 0.00/100 | 97->97 | 0 | 57 (max 0.6 cm) | 0.56 |
| 7FF5EB84-copyA/thh70_b-fresh | 0 |  | 0.8750/0.750 | -1.0000 | 246 | 98/0.8 | 0.98 | 3.35, 4.37 | 70 | 35 | 59/88 | 1.00/0 | 96->0 | 0 | 46 (max 12.3 cm) | 0.56 |
| 7FF5EB84-copyA/thh70_c-fresh | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 247 | 99/0.0 | 0.98 | 0.97, 1.08 | 30 | 3 | 40/61 | 0.04/100 | 97->97 | 0 | 56 (max 0.6 cm) | 0.56 |
| 7FF5EB84-copyA/thh70_d-fresh | 1 | neck_snaps = 1 (is 0) after 3.00 s - a 70 deg two-handed wre | 0.8750/0.750 | -1.0000 | 477 | 95/12.4 | 0.97 | 0.85, 0.92 | 30 | 2 | 42/92 | 0.00/100 | 96->96 | 0 | 56 (max 10.8 cm) | 0.56 |
| 7FF5EB84-copyI/thh70_a-fresh | 0 |  | 0.9603/1.096 | 0.3845 | 588 | 99/0.4 | 0.00 | held | 30 | 3 | 41/146 | 0.00/0 | 23->0 | 0 | 47 (max 2.8 cm) | 0.56 |
| 7FF5EB84-copyI/thh70_b-fresh | 0 |  | 0.9603/1.096 | 0.3845 | 584 | 98/0.0 | 0.00 | held | 70 | 53 | 25/145 | 1.00/0 | 98->0 | 0 | 45 (max 0.0 cm) | 0.56 |
| 7FF5EB84-copyI/thh70_c-fresh | 0 |  | 0.9603/1.096 | 0.3845 | 560 | 98/1.1 | 0.00 | held | 70 | 53 | 26/143 | 1.00/0 | 96->0 | 0 | 44 (max 11.4 cm) | 0.56 |
| 7FF5EB84-copyI/thh70_d-fresh | 0 |  | 0.9603/1.096 | 0.3845 | 585 | 98/0.0 | 0.00 | held | 70 | 46 | 36/145 | 1.00/0 | 96->0 | 0 | 45 (max 8.4 cm) | 0.56 |

**There is no code regression.** The c71wjh build fails the same way on the weak-Willie save (hands let go 0.85-1.1 s
after the grab, grip T ~246, release rate ~0.98), and the latest build passes 4/4 on the stronger save (grip T 586-1141,
release rate 0-0.89, neck_01 health 0 every run). The c71wjh passes were on copy I and the on1c8x failures on copy A, so
the save changed with the dll. The bisect (step 2 of the round) was not run: both ends behave the same on the same save.

What actually fails: on the weakest/smallest Willie (Muscle Rate -1, mass 0.75) a two-handed head grab of an awake foe
is let go ~0.4 s after the "block drop" gate opens (0.56 s), before the 70 deg wrench gets past 30 deg.
Filtered logs per run: <dll>-<save>/thh70_*.log (Case/EXPECT/WAIT/Strength/Body grab/let go/wrist/neck Joints lines).
