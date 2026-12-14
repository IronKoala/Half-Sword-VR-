# c1: crash-fix check on installed 6EA8A7EE

run-suite -Copy C:\HSTest\sweep\A -List cases\neck-grab\list-dec10.txt -NoConfirm, shared launches, twice (private\sweep-k7qk7k-c1-run1-2026-12-11T130507Z, run2-...T130725Z).
No crash dump in either run (copy A Crashes holds only the two 35CF4F75 dumps from 07:45Z and 08:56Z). Each run reopened the room 4 times after head grabs; the mod logged "Freed: ... body grab: its object was freed by the game; dropped" at each reopen that had a grab (freed-run*.txt).
Results: one_hand_wrench and quick_strong pass both runs; two_hand_head_70, two_hand_head, quick_weak fail (neck snap / head grab latch, as on 52D61EFF and 35CF4F75); run 2 two_hand_head_70 SLOW (63.9 fps).
