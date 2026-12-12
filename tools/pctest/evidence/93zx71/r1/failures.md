# Pavise strap suite, round 1 (thread 93zx71, 2026-12-11)

dll: a41dd242 (built clean in C:\dev\hsvr-93zx71, SHA1 e952776843887779a9e834577cd367fff64f4b4e). Copy C:\HSTest\G,
`-Window offscreen`. List `tools/pctest/cases/pavise-strap/list.txt` (12 cases), shared launch, then the failures
confirmed in their own launches. Only one game was run at a time because another thread's test game (copy X, then copy B)
was already running. grip_twist_fist and two_hand_strapped were too slow in the shared launch (5.7 and 26.9 fps,
the first cases after the room loaded), so they were run again on their own (`list-slow.txt`, `-Fresh`, 70+ fps).
Full logs: `private\suite-93zx71-r1\`, `private\suite-93zx71-r1b\` on the PC.

## Result

| case | result | strap pick-up | fails |
|---|---|---|---|
| sm_grip_heavy_l | pass 19/19 | taken by the strap, passed, mounted | - |
| sm_unmount_light_l | pass 12/12 | taken, mounted | - |
| back_hang | pass 3/3 | taken | - |
| sm_grip_light_l | pass 16/16 | taken, mounted, handle grip | - |
| sm_grip_targe_l | pass 16/16 | taken, mounted, handle grip | - |
| sm_unmount_heavy_l | pass 15/15 | taken, passed, mounted | - |
| top_light_l | pass 24/24 | taken, mounted, top handle | - |
| remount_far_palm | FAIL 0/1 (fresh too) | taken | not mounted with the palm 20 cm off |
| sm_two_hand_light_l | FAIL 17/19 (fresh too) | taken, mounted | weapon off the hands line on swings |
| sm_two_hand_heavy_l | FAIL 19/22 (fresh too) | taken, passed, mounted | the same, + pavise 8.16 cm off on the fast swing |
| grip_twist_fist | FAIL 11/13 (fresh) | taken, mounted | fingers_tracked_l = 1 |
| two_hand_strapped | FAIL 19/20 (fresh) | taken | weapon off the hands line on the slow swing |

**Every strap check passes:** strap_r / strap_l = 1 in all 12 cases (sweep k7qk7k had 0 on every dll). hsvr.hand_at
brings the palm onto the strap of the pavise hung on his back: "palm 71.1 cm off it" -> "11.4" -> "0.4" -> "0.1"
within 3 s. The squeeze then takes the pavise off his back by the strap:

    32.728 Draw: the mod freed Shield_Pavise_Light_C_2147481713 from Weapon Slot Back (freed before the hand takes it): joint broken, ...
    32.729 Draw: right hand takes Shield_Pavise_Light_C_2147481713 off Weapon Slot Back (no scabbard: B&S holster grab, touched 0.0 cm away; hand on its lower strap at 50%)
    32.839 WAIT OK: strap_r = 1 (is 1) after 0.02 s - in the hand by the strap

The hand-to-hand pass and the mount onto the other forearm work too, for example (sm_grip_heavy_l):

    176.118 Pavise: right hand takes Shield_Pavise_Heavy_C_2147480079 by its long strap from the left hand (0.2 cm from it)
    184.730 Pavise: right hand let go of the long strap 6.0 cm from the left forearm: Shield_Pavise_Heavy_C_2147480079 mounted there, that hand free
    188.215 EXPECT PASS: mount_off_l >= 0 (is 2.71001) - B3: on the other forearm

None of the 5 failures is in the pick-up.

## remount_far_palm (fresh, launch 2)

The hand took the pavise by its strap, then hand_at brought the palm 20 cm out from the back of the left forearm
("palm 0.1 cm off it"). The let-go did not mount it. The shield was 25.5 cm from the forearm, so it was not lying on it:

    35.274 Test: hsvr.hand_at right hand to the other forearm's back: palm 0.4 cm off it
    37.256 Pavise: right hand let go of the strap 20.0 cm from the other forearm, 20.0 cm to its back; the shield 25.5 cm from that forearm (needs palm 15 cm or shield 4): not mounted
    37.256 Holster: right hand let go of Shield_Pavise_Light_C_2147481713 37 cm from Sheath_Slot_Shoulder_L (needs 22; palm 44, item 37, where your hand has it 37): dropped
    40.547 EXPECT FAIL: mount_off_l >= 0 (is -1) - laid on the forearm with the strap hand 20 cm off: mounted because the shield lies on the forearm (12-07: 4 let-goes "needs 15 cm")

The case expects "the shield lies on the forearm", but this placement holds it 25.5 cm away. The old hook's
`forearm <cm>` spot was the same: the middle of the other forearm plus the shield socket's +Y times cm (see
`../old-hook-patch.patch`, `ha.spot == "forearm"`). So the steps don't put the shield on the forearm, and the mod's
rule (palm 15 cm or shield 4 cm) refuses the mount. Either the case needs a placement that lays the shield on the
forearm with the palm 20 cm off, or the rule needs changing. The old hook also had `fore_strap <a> <b>`, which puts
the palm a cm from the forearm and b cm from the hung strap. That is probably what the 12-07 runs used.

## sm_two_hand_light_l / sm_two_hand_heavy_l / two_hand_strapped: two-hand swing line

The strap, pass and mount steps pass. The 2-hand sword is taken as the second hand, and the static check passes.
The slow and fast swings go past the limit on two_line_max, the sword's angle from the line between the hands (deg):

    sm_two_hand_light_l  EXPECT FAIL: two_line_max < 61 (is 77.5683) - slow swing: weapon on the hands line
    sm_two_hand_light_l  EXPECT FAIL: two_line_max < 57 (is 70.4947) - fast swing: weapon on the hands line
    sm_two_hand_heavy_l  EXPECT PASS: two_line_max < 44 (is 15.3504) - static: weapon on the hands line (no shield knocks)
    sm_two_hand_heavy_l  EXPECT FAIL: two_line_max < 61 (is 71.252) - slow swing: weapon on the hands line
    sm_two_hand_heavy_l  EXPECT FAIL: two_line_max < 57 (is 72.5247) - fast swing: weapon on the hands line
    sm_two_hand_heavy_l  EXPECT FAIL: mount_off_l < 8 (is 8.15757) - fast swing: pavise on its place
    two_hand_strapped    EXPECT FAIL: two_line_max < 68 (is 75.9925) - slow swing: weapon on the hands line (round 6: 44-62 on both dlls)

The hands come apart on the weapon during the swing, for example:

    63.215 Two hands trail: hands 58.9 cm apart for 30.3 on the weapon, weapon 121 deg/s, main grip 22.4 cm behind, pull 158 N, ...   (heavy)
    57.352 Two hands trail: hands 59.2 cm apart for 31.1 on the weapon, weapon 12 deg/s, main grip 34.6 cm behind, ...                (light)

The left hand is the second hand on the sword, with the pavise strapped on that forearm. This is two-hand hold
behaviour after the shield is already on, not the strap pick-up. two_hand_strapped's own note gives 44-62 deg in
round 6. Until now these steps never ran, so this is the first run of them on a recent dll.

## grip_twist_fist: fingers_tracked_l = 1

    49.401 Pavise: left hand closes on the top handle of Shield_Pavise_Light_C_2147481775 on its own forearm: was 3.0 cm from the palm, ...; it stays strapped on
    49.413 Wrap: left hand's fingers close on the top handle of Shield_Pavise_Light_C_2147481775 strapped on that forearm: a bar of 1.6 cm round its line (18.5 cm long), measured
    50.386 EXPECT PASS: mount_handle_l = 1 (is 1) - grip: fist on a handle, strapped on
    50.386 EXPECT FAIL: fingers_tracked_l = 0 (is 1) - grip: fingers show the grip round the handle, not your curls (Matthew 12-07: "bend unnaturally")
    50.386 EXPECT PASS: mount_twist_l < 4 (is 6.57514e-05) - grip: ...
    54.080 EXPECT FAIL: fingers_tracked_l = 0 (is 1) - fist: fingers round the handle

The handle grip, the twist and staying strapped all pass. fingers_tracked_l is 1 by design now. A gripped mount
handle that is wrapped (pose_wrap_mount_handle) sets `free = true` so the wrap poses the fingers round the handle
(dllmain.cpp around line 19190: "unless its handle is wrapped, measured ... then the wrap poses them"). The
measure no longer means "your curls drawn through the handle". The check looks stale: it should read the wrap
(the Wrap: lines show the fingers stopping on the 1.6 cm bar), not fingers_tracked_l.
