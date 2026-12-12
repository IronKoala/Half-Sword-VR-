#!/usr/bin/env python3
"""Run the tracking-jump filter over every replay-*.csv in a folder, both hands; print each file's filter events.
Usage: py run_all.py <ctl_jump_test exe> <replays folder>"""
import glob
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
exe, folder = sys.argv[1], sys.argv[2]
here = os.path.dirname(os.path.abspath(__file__))
for path in sorted(glob.glob(os.path.join(folder, "replay-*.csv"))):
    for side in ("l", "r"):
        track = subprocess.run([sys.executable, os.path.join(here, "from_replay.py"), path, side], capture_output=True, text=True).stdout
        out = subprocess.run([exe], input=track, capture_output=True, text=True).stdout.splitlines()
        events = [l for l in out if any(k in l for k in ("STARTED", "JUMPED_BACK", "ENDED_"))]
        print("%s %s: %d events; %s" % (os.path.basename(path), side, len(events), out[-1] if out else "no output"))
        for l in events:
            print("    " + l)
