param(
  [string]$Private = "C:\Users\matth\Documents\Codex\HalfSwordDecomp\private",
  [double]$KeepGB = 20,          # runner results folders in $Private add up to at most this (0 = no cap)
  [int]$KeepNewest = 10,         # the newest this many results folders always stay
  [double]$KeepHours = 48,       # a results folder written in the last this many hours always stays (running or just read)
  [double]$PlayLogsGB = 10,      # private\play-logs (copies of his play logs) at most this (0 = no cap)
  [int]$PlayLogsNewest = 10,     # the newest this many play-log copies always stay
  [string]$Skip = ""             # a folder never to touch (the run that is starting)
)
# Caps what the test runner leaves behind (Matthew 2026-12-08: "We should put a cap on how much old logs we
# retain"; private\ had grown to 61 GB of old run folders and C: hit 0 bytes free).
# Only runner results folders are touched: top-level folders of $Private holding run.txt or results.csv
# (run-suite.ps1 / run-parallel.ps1 output). Install backups (backup-*), playtest copies, builds and
# everything else in $Private are never looked at. Oldest (by newest file inside) go first.
$ErrorActionPreference = "Stop"
if (-not (Test-Path $Private)) { return }
$now = Get-Date

function Folder-Info($d) {
  $files = @(Get-ChildItem $d.FullName -Recurse -File -Force -ErrorAction SilentlyContinue)
  $bytes = [long]0
  $newest = $d.LastWriteTime
  foreach ($f in $files) { $bytes += $f.Length; if ($f.LastWriteTime -gt $newest) { $newest = $f.LastWriteTime } }
  [pscustomobject]@{ Path = $d.FullName; Name = $d.Name; Bytes = $bytes; Newest = $newest }
}

$runs = @()
foreach ($d in @(Get-ChildItem $Private -Directory -Force -ErrorAction SilentlyContinue)) {
  if ($d.Attributes -band [IO.FileAttributes]::ReparsePoint) { continue }
  if ($Skip -and ($d.FullName.TrimEnd('\') -ieq $Skip.TrimEnd('\'))) { continue }
  if (-not ((Test-Path (Join-Path $d.FullName "run.txt")) -or (Test-Path (Join-Path $d.FullName "results.csv")))) { continue }
  $runs += Folder-Info $d
}
$runs = @($runs | Sort-Object Newest)
$total = [long](($runs | Measure-Object Bytes -Sum).Sum)
$cap = [long]($KeepGB * 1e9)
$deleted = 0; $freed = [long]0
for ($i = 0; $i -lt $runs.Count; $i++) {
  $r = $runs[$i]
  if ($KeepGB -le 0 -or $total -le $cap) { break }
  if ($i -ge $runs.Count - $KeepNewest) { break }
  if (($now - $r.Newest).TotalHours -lt $KeepHours) { continue }
  try { Remove-Item -LiteralPath $r.Path -Recurse -Force } catch { Write-Host "prune-runs: could not delete $($r.Name): $_"; continue }
  $total -= $r.Bytes; $freed += $r.Bytes; $deleted++
}
Write-Host ("prune-runs: results folders: deleted {0} ({1:N2} GB), kept {2} ({3:N2} GB)" -f $deleted, ($freed / 1e9), ($runs.Count - $deleted), ($total / 1e9))

$pl = Join-Path $Private "play-logs"
if ($PlayLogsGB -gt 0 -and (Test-Path $pl)) {
  $logs = @(Get-ChildItem $pl -File -Filter "HalfSwordVR-*.log" -ErrorAction SilentlyContinue | Sort-Object Name)
  $total = [long](($logs | Measure-Object Length -Sum).Sum)
  $cap = [long]($PlayLogsGB * 1e9)
  $deleted = 0
  for ($i = 0; $i -lt $logs.Count - $PlayLogsNewest -and $total -gt $cap; $i++) {
    try { Remove-Item -LiteralPath $logs[$i].FullName -Force } catch { continue }
    $total -= $logs[$i].Length; $deleted++
  }
  Write-Host ("prune-runs: play-logs: deleted {0}, kept {1} ({2:N2} GB)" -f $deleted, ($logs.Count - $deleted), ($total / 1e9))
}
