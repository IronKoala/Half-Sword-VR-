# puhxap r2: Neck Health per swing, flat vs VR

Build: tip 5786195b, dll SHA1 25AA597942BF90492E1CEE9EC718C7F4A14F340C (incremental, -m:4). Test copy C:\HSTest\puhxap,
offscreen, `tools\pctest\cases\neck-blow\list.txt`, run twice (02:12Z and 02:17Z, only the WL1/WL2 ladder running alongside).
Nothing installed.

Files: `results-run1/2.csv`, `run1/2.txt`, `runN-<case>.log` (lines with Weapon blow|Case:|EXPECT|expect|Snap|snapped|Neck|neck),
`run2-vr_45-grind-34.9-35.2.log` (the one swing that took Neck Health: per-contact Weapon blow + hold lines), `summary.txt`.

Run 1 flat_45 was SLOW (38 fps, not counted). Run 2 flat_45 put only 1 contact on him (Head), so it says nothing about the neck.

## Recorded expects per case
| run | case | blows | of them grip/guard/pommel | swing_contacts_max | swing_neck_contacts_max | swing_neck_drop_max | foe_neck_health | foe_neck_snapped | foe_health end |
|---|---|---|---|---|---|---|---|---|---|
| 1 | flat_70 | 180 | 152 | 46 | 0 | 0 | 100 | 0 | 4.4 |
| 1 | flat_45 (SLOW) | 85 | 79 | 37 | 0 | 0 | 100 | 0 | 67.7 |
| 1 | vr_70 | 72 | 62 | 20 | 0 | 0 | 100 | 0 | 100.0 |
| 1 | vr_45 | 132 | 89 | 34 | 2 | 0 | 100 | 0 | 83.4 |
| 2 | flat_70 | 65 | 46 | 37 | 0 | 0 | 100 | 0 | 76.3 |
| 2 | flat_45 | 1 | 0 | 1 | 0 | 0 | 100 | 0 | 74.8 |
| 2 | vr_70 | 46 | 38 | 8 | 0 | 0 | 100 | 0 | 72.6 |
| 2 | vr_45 | 187 | 186 | 70 | 40 | **13.27** | 100 | 0 | 63.7 |

(foe_neck_health is read at the end, after his health reset between swings, so it reads 100.)

## Contacts by bone and part
- **Flat (both runs, 331 contacts in all): 0 contacts on neck_01/neck_02.** Flat side cuts land on spine_03/05, hands, lower and upper
  arms, pelvis, thighs. At most 2-4 contacts per frame, so flat never put the weapon on his neck in these cases.
- **VR 70 cm: 0 neck contacts** in either run (Guard mostly, on head/hands).
- **VR 45 cm run 1:** 4 neck contacts (Pommel 2, Guard 2) at 304-1083 cm/s, Neck Health unchanged.
- **VR 45 cm run 2:** 77 neck contacts (Pommel 50, Grip 25, Guard 2), up to 7 contacts per frame (blow_batch_max 7).

## The swing that took Neck Health (run 2 vr_45, log 34.95-35.17)
One swing, 0.165 s, **51 contacts, 28 on neck bones, Neck Health 100 -> 86.73, no snap.** The pommel sat against his neck and
ground along it: every ~14 ms tick 3-6 contacts alternating **neck_01 / neck_02 / spine_05** (Guard on Head between them),
at only **113-465 cm/s**. After the first ~15 neck contacts each further neck contact took **0.3-1.6 Neck Health**
(e.g. 96.02 -> 94.63 on neck_01 at 368 cm/s, 94.63 -> 93.39 on neck_02 at 337 cm/s, 92.31 -> 90.74 at 443 cm/s).
The mod's per-contact impulse reads 0 on these (contacts while already touching).
A second VR swing (37.0-37.7) put 69 contacts / 40 on the neck over 0.43 s with no Neck Health change.

What pushes the pommel into him: the hold, not the swing. Same window (`run2-vr_45-grind-34.9-35.2.log`):
the weapon stops on him while the controller keeps going, so the hand's target moves at 340-534 cm/s while the hand
is stopped ("hand's sphere moving 0 cm/s"). The trail grows **18 -> 44 cm** in 75 ms, the hold pulls **155-292 N** and turns at its
**18 N m cap** (HoldSpike joint reads 228-1230 N, 29-53 N m, x1.6-2.9 the turn cap). "pose_contact_flat" was on (flat's
spring while touching), and still the drive held the grip pressed into his neck for the whole 0.165 s.
No log line gives how far the pommel went INTO him (no depth/penetration line exists for blunt parts); the trail and the
"out from him" numbers (3.5 -> 6.3 cm out, then -2.2 cm, i.e. past his surface) are the nearest.

## Flat vs VR
| | flat | VR |
|---|---|---|
| neck contacts per swing | 0 (no flat swing touched his neck) | 0-2 at 70 cm; up to 28-40 at 45 cm |
| contacts per swing (max) | 37-46 | 8-20 at 70 cm; 34-70 at 45 cm |
| contacts per frame (max) | 2-4 | 2-3; 7 in the grind |
| swing duration on him | short hits (0-0.1 s per contact burst) | 0.165-0.43 s of continuous contact at 45 cm |
| Neck Health per swing | 0 | up to 13.3 |
| Neck Health per neck contact | n/a | 0-1.6 (grinding, 113-465 cm/s) |

So a like-for-like flat number at the same velocity cannot be read from these cases: flat side cuts never reached his
neck. What the VR cases do show is the mechanism from r1 at a smaller scale: in VR the held grip stays pressed on the neck and
the game counts every alternating-bone contact, tick after tick. In the playtest the same grind ran at 450-1100 cm/s with
impulses of 1000-3000 and took ~77 per swing; here at 113-465 cm/s it took 13.
