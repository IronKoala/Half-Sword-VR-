# 27ijkn round 1 evidence: "blade passes through foes / foes ignore my swings"

Source: Dec 10 05:50 playtest, C:\Users\matth\Documents\Codex\HalfSwordDecomp\private\playtest-2026-12-10-0550\
(all-notes.md, transcript-full.txt, markers.md, findings.md, markers\pass1-*/pass2-*, mod\HalfSwordVR.log 118 MB / 486,415 lines).
Build during that playtest: dll 52D61EFF (f3c99cc) = yj6swx NO-STICK stabbing (every stuck thrust "let out at once").
Build installed NOW (10 Dec ~15:55Z): dll 078F45C8 (891f9e73), ini F5D0634F = installed-ini.txt. It already has stick-in stabbing
back (stab_wound_hold=1 etc., from yj6swx 582a9ee) - those keys are absent from playtest-ini.txt (the ini he played with).
Times: recording t = log t + 14.14 s.

## Every place he says it (read the transcript twice, plus all-notes/markers/findings)
Direct "goes through / ignores my swings" complaints: only TWO, both one fight, same foe Willie_BP_C_2147448227 (pavise + ModularWeapon), his weapon the Baurnwehr long knife (BP_Weapon_Reforged_Baurnwehr_D, 0.83 kg) in the right hand, ice-pick flipped at 2719.5:
1. m05, rec 45:12-45:30 - foe ignores his swings, doesn't keep shield up.
2. m06, rec 45:36-45:46 - "sword ... going through him", "knife just kept going through him".
Related "bounces off / doesn't pierce / stabbing is trash" (the no-stick complaint), 7 more moments: rec 03:10, 13:45-14:22, 19:15, 29:36-30:12, 54:43-54:55 ("I should have had him"), 60:00, 79:16-79:45 ("I didn't get him ... fix the thrusting"). Low-relevance: 73:27-73:51 skeleton "That did not work" (unclear what).
Nowhere does he say a hit did NO damage. He says the opposite at 14:06: "it deals damage to him but it doesn't actually pierce".
Not this topic: 38:49 "doesn't appear that I can be knocked unconscious" (foes hitting HIM), 27:20 bo-staff foe "not really fighting me".

## What the log shows (summary; the marker passes agree)
- Damage DID land in m05/m06: the foe's health 100 (2692) -> 89.5 (2703) -> 80.3 (2706) -> 49.1 (2720) -> 41.0 (2724) -> 28.6 (2728, m06 press) -> 10.6 (2735) -> 2.1 (2736).
- m06 "goes through": [2722.253] "Stab: right cut goes through: ... Baurnwehr ... let out of hand_r after 0.09 s, hand 12 cm past it" (cut_through_tick) and each stuck thrust released at once: [2706.815] spine_05, [2735.079] spine_04, [2738.440] upperarm_l, [2740.261] spine_04 "stuck ... by a thrust (hit): let out at once (stuck in body now 0)" (release_thrust_stick, no-stick yj6swx).
- m05 shield: the mod's Parry cue fires but "his parry rate R 0.00 L 0.00-0.05"; AiSee shows the player "AV (0,0,0) AV0 (0,0,0) ASS 0 ... combat 0" with tip up to 2061 cm/s - the game's own swing cues never reach the AI, and nothing drives the L (shield) guard. Pavise blocked only 2 swings (2694.355, 2696.389 "Hit buzz: Shield_Pavise_Heavy_C_2147448124 hit our ... Baurnwehr").
- Most Stab contacts in every window are "soft 1" (e.g. m06 window: 215 of 227; m05 114/126; stab moments 3,4,6,7,8: all of them). Zero-impulse contacts are few (m06 11/227).
- Whole log: 74 "let out at once", 64 "goes through", 247 "Temporary Disable Damage", 2 "Collision Hit"; no "lodge", "ghost", "no_collide", "IgnoreActor" (grep-whole-log.txt).

Per-window counts (Stab contact lines / "let out" / "goes through" / Temporary Disable Damage):
| # | rec | weapon | stab contacts | let out | goes through | TDD |
|---|---|---|---|---|---|---|
| 1 m05 | 45:12 | Baurnwehr | 126 | 2 | 1 | 5 |
| 2 m06 | 45:36 | Baurnwehr | 227 | 5 | 2 | 6 |
| 3 | 03:10 | ModularWeaponBP | 308 | 9 | 2 | 10 |
| 4 | 13:45 | ModularWeaponBP | 246 | 8 | 1 | 11 |
| 5 | 19:15 | ModularWeaponBP | 150 | 1 | 0 | 3 |
| 6 | 29:36 | ModularWeaponBP | 125 | 4 | 1 | 6 |
| 7 | 54:43 | ModularWeaponBP | 105 | 5 | 2 | 6 |
| 8 | 60:00 | ModularWeaponBP | 205 | 3 | 3 | 6 |
| 9 | 73:27 | ModularWeaponBP | 14 | 0 | 0 | 2 |
| 10 | 79:16 | ModularWeaponBP | 132 | 1 | 1 | 5 |

## Files
- log-N.txt: mod log from 20 s before his first words to 10 s after his last. Filtered (header of each file says so): dropped only per-frame lines Helmet, Lamp, Capsule, View, Fingers shown/left/right, Controller left/right, Vignette values, Holster jitter, Window, Panel, and "Body hit ... last hit impulse 0 ... by StaticMeshActor/Landscape/BP_" (foe touching scenery). Every Stab/Hold/Grip/Pose/Parry/AiSee/Threat/Hit buzz/Contact/Body hit-by-weapon line is kept. All under 2 MB.
- replay-1.txt / replay-2.txt: `python tools/replay/replay.py` on the m05 / m06 marker CSVs (only markers on this topic). The CSVs are gzipped (replay-2026-12-10_06-36-00.csv.gz = m05, replay-2026-12-10_06-36-27.csv.gz = m06) because raw they are 2.4-2.6 MB.
- grep-whole-log.txt: whole-log grep of the 15 asked patterns + "goes through", "Temporary Disable Damage", "health": count, line-type breakdown, 50 examples each (first 10 + 40 spread over the session).
- installed-ini.txt: the ini installed now (sha1 F5D0634F). playtest-ini.txt: the ini he played with (sha1 63354394).
- The deep log for this session (2.2 GB, creatures/state per tick) is still on the PC at ...\Mods\HalfSwordVR\logs\deep-2026-12-10_05-51-40\ if a later round needs it.

# Moments (verbatim transcript +-30 s)

## Moment 1
- Recording 45:12.0-45:30.0  =  log t 2697.9-2715.9  (log = rec - 14.14 s)
- Marker: m05 (log 2701.180, replay-2026-12-10_06-36-00.csv)
- His words: "This guy does not seem to care that I keep swinging my sword at him. He's not keeping his shield up to block my sword."
- Log excerpt: log-1.txt (log t 2677.9 to 2725.9)
- Transcript, verbatim, rec 44:42.0-46:00.0 (transcript-full.txt, Whisper no-VAD; time = start of each segment):
```
[44:48] Why won't the dark and vignette go away, I left a bug marker
[44:55] Next fight. Please go away this time. It's not going away! Oh, it went away. It went away. For some reason.
[45:12] So, this guy... I just left a bug marker. This guy does not seem to care that I keep swinging my sword at him.
[45:25] He's not keeping his shield up to block my sword.
[45:36] Why is my sword just going through him?
[45:41] I left a bug marker. My knife just kept going through him.
[45:46] Oh God stabbing feels so bad
```

## Moment 2
- Recording 45:36.0-45:46.0  =  log t 2721.9-2731.9  (log = rec - 14.14 s)
- Marker: m06 (log 2728.082, replay-2026-12-10_06-36-27.csv)
- His words: "Why is my sword just going through him? ... My knife just kept going through him. Oh God stabbing feels so bad"
- Log excerpt: log-2.txt (log t 2701.9 to 2741.9)
- Transcript, verbatim, rec 45:06.0-46:16.0 (transcript-full.txt, Whisper no-VAD; time = start of each segment):
```
[45:12] So, this guy... I just left a bug marker. This guy does not seem to care that I keep swinging my sword at him.
[45:25] He's not keeping his shield up to block my sword.
[45:36] Why is my sword just going through him?
[45:41] I left a bug marker. My knife just kept going through him.
[45:46] Oh God stabbing feels so bad
[46:08] Also, I'm using the longer of this pay this of this I don't know how to pronounce it
[46:16] And when I grip it the the fingers are terrible
```

## Moment 3
- Recording 03:10.0-03:28.0  =  log t 175.9-193.9  (log = rec - 14.14 s)
- Marker: none
- His words: "I'm stabbing and it feels terrible ... we got to bring back the Saints and Sinners style stabbing"
- Log excerpt: log-3.txt (log t 155.9 to 203.9)
- Transcript, verbatim, rec 02:40.0-03:58.0 (transcript-full.txt, Whisper no-VAD; time = start of each segment):
```
[02:47] Oh
[03:03] Oh, oh, that's not good
[03:10] Oh, no, I'm stabbing and it feels terrible. Oh
[03:17] Oh, we got to bring back the the the the Saints in Center style stabbin. Oh
[03:23] No, we got to bring that back immediately
[03:28] Oh, I did not know how important that was
[03:44] On to the longsword
[03:47] You
[03:56] I'm one handing it and the I can swing this too fast as well
```

## Moment 4
- Recording 13:45.0-14:22.0  =  log t 810.9-847.9  (log = rec - 14.14 s)
- Marker: none
- His words: "I'm stabbing a willy right now with a sword, and it's awful ... it just bounces off of him like it deals damage to him but it doesn't actually pierce"
- Log excerpt: log-4.txt (log t 790.9 to 857.9)
- Transcript, verbatim, rec 13:15.0-14:52.0 (transcript-full.txt, Whisper no-VAD; time = start of each segment):
```
[13:17] overshoot no lag there shouldn't be any lag but there should be a little bit
[13:28] more trailing and a little bit more overshoot and the speed cap is too high
[13:33] too high
[13:36] Oh, that's right.
[13:45] Oh, that's terrible.
[13:57] I'm stabbing a willy right now with a sword, and it's awful.
[14:03] It's awful.
[14:06] so bad it just bounces off of him like it deals damage to him but it doesn't actually pierce
[14:15] well now we know how important that uh walking dead saints and sinner style stabbing was
[14:22] so that's good
[14:31] all right long sword one handing the long sword
[14:36] What if that black flicker is really annoying?
[14:45] I need to know what it is first before we cut it.
```

## Moment 5
- Recording 19:15.0-19:17.0  =  log t 1140.9-1142.9  (log = rec - 14.14 s)
- Marker: none
- His words: "Can I stab him / Oh my god, stabbing feels so bad now."
- Log excerpt: log-5.txt (log t 1120.9 to 1152.9)
- Transcript, verbatim, rec 18:45.0-19:47.0 (transcript-full.txt, Whisper no-VAD; time = start of each segment):
```
[18:46] I cannot.
[18:47] Also when I pull up the weapon wheel
[18:51] This is really annoying I pulled up the weapon wheel and now I can see this tall
[18:58] rectangle of illumination with my cursor just off to the right of the illumination
[19:04] Really annoying
[19:10] Okay, well that's enough of that bug
[19:15] Can I stab him
[19:17] Oh my god, stabbing feels so bad now.
[19:36] Moving on to the two-handed mace.
[19:38] We are going to one hand, two handed mace first.
[19:47] I kind of like the speed cap on it, but it would be nice if it was a little bit slower.
```

## Moment 6
- Recording 29:36.0-30:12.0  =  log t 1761.9-1797.9  (log = rec - 14.14 s)
- Marker: none
- His words: giga: "the stabbing ... feels terrible now ... whatever we just got rid of we need to bring that back"
- Log excerpt: log-6.txt (log t 1741.9 to 1807.9)
- Transcript, verbatim, rec 29:06.0-30:42.0 (transcript-full.txt, Whisper no-VAD; time = start of each segment):
```
[29:06] That's crazy.
[29:08] One handing the longsword, the militia tier longsword.
[29:15] He's out of stamina already, that's insane.
[29:17] That's way too quick.
[29:19] What in the world?
[29:23] Gigachad has too much overshoot.
[29:30] you know what no he doesn't never mind no he doesn't it's fine
[29:36] the longsword feels good for GigaChad but the stabbing oh my goodness the
[29:42] stabbing we have yeah Wow it feels terrible now
[29:48] it's not whatever the stabbing was that we got rid of we got to bring it back oh
[29:54] Oh my god. I had no idea how important that was.
[30:02] I don't know if it was the Walking Dead Sinks and Sinner style stabbing
[30:04] or if it was Blade and Sorcery style stabbing. I don't know what it was
[30:07] but whatever we just got rid of
[30:12] we need to bring that back.
[30:18] We're going to go to do to do to a two hand mace
[30:26] We're going to one hand it
[30:40] A little more trail would be nice
[30:42] a little bit more lag would be nice
```

## Moment 7
- Recording 54:43.0-54:55.0  =  log t 3268.9-3280.9  (log = rec - 14.14 s)
- Marker: none
- His words: "Man we gotta bring that stabbing back / I should have had him but the stabbings trash"
- Log excerpt: log-7.txt (log t 3248.9 to 3290.9)
- Transcript, verbatim, rec 54:13.0-55:25.0 (transcript-full.txt, Whisper no-VAD; time = start of each segment):
```
[54:25] You
[54:43] Man we gotta bring that stabbing back
[54:55] I should have had him but the stabbings trash
[55:25] Okay, that was nice, he actually dodged.
```

## Moment 8
- Recording 60:00.0-60:09.0  =  log t 3585.9-3594.9  (log = rec - 14.14 s)
- Marker: none
- His words: "we got to bring the stabbing back ... whatever we changed we got to unchange it"
- Log excerpt: log-8.txt (log t 3565.9 to 3604.9)
- Transcript, verbatim, rec 59:30.0-60:39.0 (transcript-full.txt, Whisper no-VAD; time = start of each segment):
```
[59:47] AI
[59:58] Ah
[60:00] The we got to bring the stabbing back. Oh my god, whatever we changed we got to unchange it. It's so bad
[60:09] It is so bad
[60:17] You
```

## Moment 9
- Recording 73:27.0-73:51.0  =  log t 4392.9-4416.9  (log = rec - 14.14 s)
- Marker: none (LOW relevance)
- His words: skeleton: "Spooky scary skeleton. / That did not work. / That worked. / Gonna knock that block off." (unclear what did not work)
- Log excerpt: log-9.txt (log t 4372.9 to 4426.9)
- Transcript, verbatim, rec 72:57.0-74:21.0 (transcript-full.txt, Whisper no-VAD; time = start of each segment):
```
[73:02] Why does it keep playing the dudes are dead? It shouldn't be playing anymore
[73:07] That's so gross.
[73:19] Oh, a skeleton.
[73:27] Spooky scary skeleton.
[73:34] That did not work.
[73:50] That worked.
[73:51] Gonna knock that block off.
[73:54] Give me that sword, I wanna compare it.
[73:59] A whole lot of the same.
```

## Moment 10
- Recording 79:16.0-79:45.0  =  log t 4741.9-4770.9  (log = rec - 14.14 s)
- Marker: none
- His words: "Oh, I didn't get him. / Got him. ... huge oh my god we gotta fix the thrusting"
- Log excerpt: log-10.txt (log t 4721.9 to 4780.9)
- Transcript, verbatim, rec 78:46.0-80:15.0 (transcript-full.txt, Whisper no-VAD; time = start of each segment):
```
[78:53] Oh, no, we're going down.
[79:16] Oh, spooky scary skeleton.
[79:19] Oh, I didn't get him.
[79:27] Got him.
[79:29] Oh, boy.
[79:32] Oh, he's so big, he's so big, they're so big.
[79:45] huge oh my god we gotta fix the thrusting
[80:07] Oh my god, god, he's so big, what the heck, a catwalk is a shield, your AI's not prepared
```
