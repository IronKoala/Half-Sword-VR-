param(
  [Parameter(Mandatory = $true)][string]$List,     # the full case list (weight-ladder list-base.txt)
  [Parameter(Mandatory = $true)][string]$Dll,
  [Parameter(Mandatory = $true)][string]$Copy,     # one own test copy
  [Parameter(Mandatory = $true)][string]$BaseIni,
  [Parameter(Mandatory = $true)][string]$Root,     # results root; every chunk is a folder in it
  [int]$Chunk = 8,                                 # cases per launch
  [int]$QuietSeconds = 60,                         # no compiler for this long before a chunk starts
  [int]$OtherGames = 1,                            # this many other Half Swords may run (one other game left cases at ~70 fps; three fell to 5-60)
  [string]$Mine = "",                              # wildcard of own test copies whose games are not "busy" (two own drivers side by side), e.g. C:\HalfSword\VR\tests\WL*
  [string]$GameArgs = ""                           # run-suite.ps1 -GameArgs: more arguments on the game's command line (experiments)
)
# Runs a ladder on a busy PC (Dec 13: other sessions' builds pushed most cases below 65 fps = SLOW, not counted).
# Before each chunk it waits until no cl.exe / link.exe has run for QuietSeconds, then runs the cases that have no
# counted (non-SLOW) result yet anywhere under Root. Ends when every case has one. SLOW case folders are then moved
# to <Root>-slow so table.py (with or without --fast) only reads counted runs.
$ErrorActionPreference = "Continue"
$here = Split-Path $MyInvocation.MyCommand.Path -Parent
New-Item -ItemType Directory -Force $Root | Out-Null
$header = (Get-Content $List | Where-Object { $_.StartsWith("#") } | Select-Object -First 1)
$all = @(Get-Content $List | Where-Object { $_.Trim() -and -not $_.Trim().StartsWith("#") })
function Get-Counted {
  $ok = @{}
  foreach ($f in Get-ChildItem $Root -Recurse -Filter run.txt -ErrorAction SilentlyContinue) {
    foreach ($l in Get-Content $f.FullName) {
      if ($l -match '^(\S+__\S+)\s+(shared|alone)\s+(\S+)') { if ($matches[3] -ne "SLOW" -and $matches[3] -ne "ERROR") { $ok[$matches[1]] = $true } }
    }
  }
  $ok
}
# busy = a compiler, or any Half Sword (his, or another thread's test copy: three test games at once also fell to 6-60 fps)
function Busy { [bool](Get-Process cl, link -ErrorAction SilentlyContinue) -or (@(Get-Process HalfswordUE5* -ErrorAction SilentlyContinue | Where-Object { -not ($Mine -and $_.Path -like "$Mine\*") }).Count -gt $OtherGames) }
$tag = Split-Path $Root -Leaf
$listDir = Split-Path (Resolve-Path $List) -Parent   # steps files are found next to the list
$n = @(Get-ChildItem $Root -Directory -Filter "chunk*" -ErrorAction SilentlyContinue).Count
$tries = @{}
while ($true) {
  $ok = Get-Counted
  $left = @($all | Where-Object { -not $ok[($_ -split '\|')[0].Trim()] })
  # a case that came back SLOW 6 times is left out, so the run ends
  $left = @($left | Where-Object { ($tries[($_ -split '\|')[0].Trim()] -as [int]) -lt 6 })
  Write-Host ("{0:HH:mm:ss}Z counted {1}/{2}, left {3}" -f (Get-Date).ToUniversalTime(), $ok.Count, $all.Count, $left.Count)
  if (-not $left) { break }
  $q = 0
  while ($q -lt $QuietSeconds) { if (Busy) { $q = 0 } else { $q += 5 }; Start-Sleep 5 }
  $n++
  $part = @($left | Select-Object -First $Chunk)
  foreach ($p in $part) { $k = ($p -split '\|')[0].Trim(); $tries[$k] = ($tries[$k] -as [int]) + 1 }
  $cl = Join-Path $listDir "chunk-$tag-$n.txt"   # git-ignored scratch (removed at the end)
  Set-Content $cl (@($header) + $part) -Encoding ascii
  Write-Host ("chunk {0}: {1}" -f $n, (($part | ForEach-Object { ($_ -split '\|')[0] }) -join ", "))
  $extra = @(); if ($GameArgs) { $extra = @("-GameArgs:$GameArgs") }   # one token: -File drops an empty value and reads a value starting with - as a parameter
  & powershell -NoProfile -File "$here\run-suite.ps1" -List $cl -Dll $Dll -Copy $Copy -BaseIni $BaseIni -Out "$Root\chunk$n" -NoConfirm @extra *>&1 |
    Where-Object { "$_" -match '__|ERROR|PENDING|done' } | ForEach-Object { Write-Host "  $_" }
  Copy-Item $cl "$Root\chunk$n\list.txt" -Force -ErrorAction SilentlyContinue; Remove-Item $cl -ErrorAction SilentlyContinue
  if (Test-Path "$Root\STOP") { Write-Host "STOP file: ending"; break }
}
# move SLOW case folders out of Root
$slowRoot = "$Root-slow"
foreach ($f in Get-ChildItem $Root -Recurse -Filter run.txt) {
  foreach ($l in Get-Content $f.FullName) {
    if ($l -match '^(\S+__\S+)\s+(shared|alone)\s+SLOW') {
      $d = Join-Path $f.DirectoryName $matches[1]
      if (Test-Path $d) { $to = Join-Path $slowRoot ($f.Directory.Name); New-Item -ItemType Directory -Force $to | Out-Null; Move-Item $d $to -Force }
    }
  }
}
Write-Host "quiet ladder done"
