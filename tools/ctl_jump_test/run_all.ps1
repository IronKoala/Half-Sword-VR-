# Runs the tracking-jump filter over every replay in a folder, both hands; prints each file's filter events.
# Usage: run_all.ps1 -Exe <ctl_jump_test.exe> -Dir <replays folder>
param([string]$Exe, [string]$Dir)
Get-ChildItem $Dir -Filter 'replay-*.csv' | Sort-Object Name | ForEach-Object {
    foreach ($s in 'l', 'r') {
        $track = python "$PSScriptRoot\from_replay.py" $_.FullName $s
        $out = $track | & $Exe
        $ev = $out | Select-String 'STARTED|JUMPED_BACK|ENDED_'
        $last = $out | Select-Object -Last 1
        "{0} {1}: {2} events; {3}" -f $_.Name, $s, $ev.Count, $last
        $ev | ForEach-Object { "    " + $_.Line }
    }
}
