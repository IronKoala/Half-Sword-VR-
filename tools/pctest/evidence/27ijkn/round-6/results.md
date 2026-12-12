# 27ijkn round 6: test of 02d632c (not installed)

## Set-up
- **The change under test:** a stuck blade is also freed when the hand stays more than stab_yank_cm off its grip, and not deeper, for stab_drag_free_s. That key is not in the ini, so the code default of 0.3 s applies. The yank line now names the kind before the release.
- **Dll r6 (22446dd0):** the branch tip plus the round-4 test-only changes.
- **Copy E:** his installed stab_* values, with the cut_* lines removed and no stab_drag_free_s line. Copy E's own ini was put back afterwards.
- **Foe:** one live foe, tier 0.
- **Runs:** the same 9 cases as round 5, each in its own launch. All passed their expects, at min fps 68.8-71.7.
- **Tables:** per-stick tables are in `tables.md` (`py -3 -I vr_sticks.py r6/*.log.gz`). "HELD OFF" marks a release by the new rule.

## Rounds 4 / 5 / 6

| | round 4 (f1153ba) | round 5 (08a42e0) | **round 6 (02d632c)** |
|---|---|---|---|
| Cut sticks (vr_cut ×3) | 10, lasting 0.00-1.12 s; keep test or dismember | 5, lasting 0.01-0.08 s; 4 yank, 1 keep test | **4, lasting 0.01-0.18 s**: 2 yank ("pulled"), 1 keep test, 1 game RAJB when the head cut killed him. **None freed by "held off".** |
| Thrust?=1 sticks | 6, lasting 0.06-0.83 s, yank | 11, lasting 0.01-0.83 s; 10 yank, 1 keep test | **7, lasting 0.34-1.01 s**: 5 yank, 2 keep test (0.99 and 1.01 s, hand 3-4 cm from the grip, not pulling) |
| Thrust?=0 sticks from thrusts | 12, lasting 0.00-4.86 s, keep test only | 15, lasting 0.00-1.55 s; 10 yank, 5 keep test | **21, lasting 0.01-1.76 s**: 10 yank "pulled", **6 "held off"**, 5 keep test |
| Longest while the hand pulled | 4.86 s | ~0.9 s (upper arm, limb came along) | **~0.7 s** (see below) |
| Most the foe came toward you while stuck | 18 cm | 10 cm | **13 cm** (then 28 cm more in the 0.3 s after the release; see below) |
| Yank on a stick's first tick | - | none | **none** |

## PASS rules
- **No "cut goes through":** PASS (0 lines).
- **No yank on a stick's first tick:** PASS.
- **The kind matches the stuck tick's Thrust? flag:** PASS on all 23 yank lines. The 5 labelled "thrust" are all on Thrust?=1 sticks, and the 18 labelled "cut" are all on Thrust?=0 sticks. The round-5 label bug is fixed.
- **The upper-arm case type (hand far off, his limb coming along) is freed within ~0.35 s by "held off":** PASS.
  - "Held off" fired 6 times, every time after 0.30-0.31 s off the grip.
  - The clearest case is low35_2 spine_05: the hand was 40 cm off, and the blade was let out after 0.31 s.
  - The round-5 failure type (40 cm off for 0.9 s) did not come back.
- **Cut sticks not cut short by "held off":** PASS.
  - No cut stick was freed by "held off", and all 6 "held off" releases were on thrust-made Thrust?=0 sticks.
  - Cut durations, 0.01-0.18 s, are like round 5's 0.01-0.08 s. The 0.18 s one was a "pulled" yank (28 cm pulled).
  - Three "held off" sticks measure 0.29 s, but their own timer reads 0.30-0.31 s. My stick time starts at the first logged stuck tick, one tick after the joint forms, so these are not a release under 0.3 s.
- **No stick held > 0.8 s while the hand is pulling:** PASS. Five sticks lasted over 0.8 s:

| stick | lasted | the hand | verdict |
|---|---|---|---|
| c20_1 neck_02 (Thrust? 0) | 1.26 s | lag 4-10 cm, not pulling; keep test (the test moved him at the end) | OK |
| low35_2 spine_04 (Thrust? 0) | 0.88 s | 13-14 cm off for the last 0.31 s, then "held off" | OK |
| low20_2 / low35_1 upperarm_r (Thrust? 1) | 0.99 / 1.01 s | lag 3-4 cm (thrust held still); keep test | OK |
| low35_2 lowerarm_r (Thrust? 0) | 1.76 s | lag ~6 cm for 1.0 s (hand still), then the next draw-back with a 20-29 cm lag for **~0.7 s** before a "pulled" yank. "Held off" did not fire because the lag was partly deeper (-6 out along). | OK, but the closest to the limit |

- **Foe pelvis toward you while stuck < 20 cm:** PASS, with a note.
  - low20_2 upperarm_r (Thrust? 1, 0.79 s, yanked): he was already down (pelvis z 22) and came **13 cm** closer while the blade was in. After the yank he went on sliding about 28 cm toward you over the next 0.3 s.
  - The hold had set a downed body moving, and it carried on after the release. The table's 41 cm includes that slide.
  - Other large moves went sideways or away: 34 cm on a 0.04 s clavicle stick, and 25 cm with 31 cm down on a 0.63 s spine stick, where he fell.

## In short
02d632c does what round 6 asked:
- the limb-follows case is freed after 0.30-0.31 s;
- cuts are not shortened;
- the kind label is right;
- nothing drags him toward you by 20 cm or more while stuck.

One thing to watch: a downed foe can keep sliding 20-30 cm after the release, from momentum the hold gave him in the 0.8 s before.
