# 197de15 smoke test (2876f20 + o8841z 16eac67 + y9gdi5 fb5a347)

dll 197de15: SHA1 1C1B92D4, CRC 41DB1A09. Copy H, master ini; checked again after: 0DAFF6F9.
Ini keys the merge removes from the code: injury_two_legs_fall and injury_back_broken_falls. Neither is in his ini.

run-1 (list-r8 once, 05:34-05:39Z): 4 of 5 pass. sm_grip_heavy_l, sm_two_hand_heavy_l, heavy_fingers and bash_light_r pass;
bash_heavy_r FAIL 12/17.
run-2-bash-x3 (bash_heavy_r three times, 05:51-05:54Z): FAIL 13/17, pass 16/16, pass 16/16.

Both bash_heavy_r fails have the same cause, and it is in the test steps, not the pavise. The case places the foe 80 cm in front of
the BODY twice (steps 3.2 and 4.5 s), and then walks with the stick along the VIEW. The body starts 73 deg off the view and swings
round to it at about 25.2-25.4 s game time. In both failing launches the script ran about 1 s early (16 s instead of 17 s), so the
second foe_front (25.19 s) landed before the swing. The foe was then 73 deg off the walking line: the player walked 10 m past him
(foe_dist 1026 / 1074, WAIT TIMEOUT "walked up to him"), and the three pushes hit only air (0 Body hits).
In every passing launch the second placement came after the swing.

During those air pushes the locked heavy pavise swung 78-82 cm / 163-168 deg off his arm's drive (locked 1.00, pull at its
5919 N cap), and came back afterwards (mount_off_r 0.10 at the end of the second fail). That is a fast full arm swing (arm_move 16)
with nothing to stop the shield. No earlier round pushed into empty air, so I can't tell whether fc3360d does the same.
