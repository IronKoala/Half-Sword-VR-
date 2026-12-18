# stamina-cost replay round (Dec 14): flat and VR on the SAME weapon motion. Rounds 1-3 compared a flat mouse waggle (weapon
# turning 700-900 deg/s) with the VR rig's arm_move 28 flurry (hand sweeps, weapon turning 13-151 deg/s): different motions, so
# the mace's torque cost could not match. Stage A reruns the flat2 waggle/sweep cases with the stamina trace's pose line;
# tools/replay/weapon_to_ctl.py turns each into a track; stage B plays that weapon path through the VR hold (hsvr.weapon_replay)
# and records the same stamina figures. Tracks: weapon_to_ctl.py <log> <out> --lead 0.5 --tail 1 (the replay starts at 5.45, so
# the flat path starts at 5.95 as it did in flat). Run with -BaseIni his ini.
import gen
KNIGHT = gen.KNIGHT
TRACKS = "C:/Users/matth/Documents/Codex/HSVR-Private/stamina-cost-dec14/tracks"
cells = [("med", "mace1h"), ("med", "arming"), ("min", "arming"), ("giga", "arming")]
patterns = ["waggle", "sweep"]

def vr_case(size, weapon, pattern):
    v = gen.SIZES[size]
    s = ["0.5:hsvr.wait room_ready = 1 6 0 room revealed", "0.6:hsvr.fake_head_drop 0", "0.6:hsvr.fake_look 0", "0.8:hsvr.player_immortal",
         f"1.1:hsvr.pawn_set Muscle Rate {v}", f"1.1:hsvr.passport_set Weight {v}", f"1.1:hsvr.passport_set Height {v}",
         "1.2:hsvr.player_event Set Character Height", "1.3:hsvr.pawn_call Event Gain Muscle", "1.5:hsvr.pawn_call Event Clear Sheathed Weapon Slots",
         "1.7:hsvr.arm_move 1", "2.0:hsvr.squeeze 1 1",
         f"2.2:hsvr.give_weapon passport {KNIGHT} {gen.WEAPONS[weapon]}", "3.5:hsvr.wait held_r = 1 3 0 weapon in the right hand",
         "3.8:hsvr.pawn_set Temperature 0", "3.9:hsvr.burn_watch",
         f"5.45:hsvr.weapon_replay {TRACKS}/{size}_{weapon}_{pattern}.csv 0.4",
         "5.8:hsvr.pawn_set Stamina 100", "5.85:hsvr.mark", "5.9:hsvr.arm_trace 0.05", "5.95:hsvr.stamina_trace 0.001"]
    s += gen.rec(10.0, pattern) + ["10.05:hsvr.stamina_trace 0", "10.1:hsvr.weapon_replay off", "10.2:hsvr.expect held_r = 1 still holding", "10.5:quit"]
    s.sort(key=lambda l: float(l.split(":")[0]))
    name = f"replay_{size}_{weapon}_{pattern}"
    open(f"steps-{name}.txt", "w").write(f"# stamina-cost replay: VR plays the flat {pattern}'s weapon path; {size}, {weapon}; see gen_replay.py\n" + "\n".join(s) + "\n")
    return name

flat = [f"flat2_{z}_{w}_{p}" for z, w in cells for p in patterns]
vr = [vr_case(z, w, p) for z, w in cells for p in patterns]
open("list-replay-a.txt", "w").write("# replay stage A: flat waggle/sweep with weapon poses traced (new build). 1 run; then weapon_to_ctl.py per case.\n" +
                                     "\n".join(f"a__{n}|steps-{n}.txt|test_room_foes=0" for n in flat) + "\n")
VAR = {"his": "", "r3a": ";pose_stamina_arm_cap=0;pose_stamina_scale=1;pose_stamina_gate=10"}
out = ["# replay stage B: VR on the flat weapon paths; his ini as is ('his') and the plain flat formula ('r3a': cap off, scale 1, gate 10). 2 runs."]
for r in (1, 2):
    for k, o in VAR.items():
        out += [f"r{r}{k}__{n}|steps-{n}.txt|test_room_foes=0{o}" for n in vr]
open("list-replay-b.txt", "w").write("\n".join(out) + "\n")
print(len(flat), "flat,", len(out) - 1, "vr cases")
