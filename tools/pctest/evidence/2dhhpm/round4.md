# 2dhhpm round 4: rebuild on tk00rr 3a1adfcd + INSTALL

Build a53a399b (merge 3a72ae44 of installed tk00rr 3a1adfcd + room_moved leaves worn gear out), main.dll SHA1 F073E551A5A334714416874529A226651E8A4DEE, CRC32 29A2A4D7. Test copy C:\HSTest\G, -Window offscreen, 2026-12-11 15:30-15:35Z.

**PASS**: belt-drift list-r2 7/7, room_built 20/0; room_moved = 0 in all 30 checks; no LogPhysics/constraint warnings.

## belt-drift list-r2

```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
vr_1,shared,1,1,3,0,pass,18,722 1001,,72
vr_2,shared,1,2,3,0,pass,23,945 490,,72
vr_3,shared,1,3,3,0,pass,24,460 477,,71.3
noanc_1,shared,2,1,3,0,pass,18,923 927,,70.5
flat_1,shared,3,1,3,0,pass,18,923 927,,72
vr_nolook_1,shared,3,2,3,0,pass,24,433 708,,70.6
vr_nolook_2,shared,3,3,3,0,pass,23,945 490,,69.1
```

## room_built

```
case,run,launch,case_in_launch,passed,failed,result,seconds,spawn,replays,min_fps
room_built,shared,1,1,20,0,pass,11,722 442,,72
```

vr_nolook pelvis rot (unique): vr_nolook_1 rot (-0.000, 0.000, -0.989, 0.149) ; vr_nolook_2 rot (-0.000, 0.000, -0.198, 0.980) 

## INSTALLED 2026-12-11 15:35:10Z

- His game closed; installed dll was 6C77061688CDFF018285FB4A42387470CBA13990 (tk00rr 3a1adfcd) as expected.
- Backup: HSVR-Private\backup-2026-12-11T153510Z-install-2dhhpm-a53a399b (main.dll 6C770616, HalfSwordVR.ini, SaveGames with GameProgress.sav 40C95474, ROLLBACK.txt).
- New dll: SHA1 F073E551A5A334714416874529A226651E8A4DEE, CRC32 29A2A4D7. Ini not edited (still 56F56286).
