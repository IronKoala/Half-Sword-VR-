# Put a known build back into his game in one step (safe installs, docs/safe-installs.md step 4). Run on the PC.
#
#   powershell -NoProfile -ExecutionPolicy Bypass -File tools\install\rollback.ps1                  # back to last-good (dll + his ini of then)
#   ... rollback.ps1 -To 6bfa8542                    # back to the newest install/adopt of that commit
#   ... rollback.ps1 -To <HSVR-Private\installs\<folder>>   # that folder's installed\ files
#   ... rollback.ps1 -To <HSVR-Private\backup-...-install-...>  # an old-style backup folder: the state BEFORE that install
#   ... rollback.ps1 -KeepIni                        # put back the dll only, keep his ini as it is now
#   ... rollback.ps1 -List                           # show the ledger and last-good, change nothing
#
# The ini is restored by default because a build and the ini it was played with belong together (the weight tuning lives in
# the ini). What is live now is backed up first into installs\<UTC>-rollback-<sha8>\before, so a rollback can be undone with
# another rollback. main is NOT moved back (no force pushes): the next batch fixes forward on candidate.
param(
  [string]$To = "last-good",
  [switch]$KeepIni,
  [switch]$List
)
. (Join-Path (Split-Path $MyInvocation.MyCommand.Path -Parent) "common.ps1")

if ($List) {
  Read-Ledger | Format-Table utc, action, sha, branch, dll_sha1, ini_sha1, note -AutoSize | Out-String -Width 300 | Write-Host
  Write-Host ("last-good: " + $(if (Test-Path $LastGood) { Get-Content $LastGood -Raw } else { "(none marked yet: tools\install\mark-good.ps1)" }))
  Write-Host "live now: dll $(Get-Sha1 $LiveDll) ini $(Get-Sha1 $LiveIni)"
  return
}

# ---- what to restore ----------------------------------------------------------------------------------------------------
$src = ""; $sha = ""
if ($To -eq "last-good") {
  if (-not (Test-Path $LastGood)) { throw "no last-good marked yet (tools\install\mark-good.ps1 after he says a build played well)" }
  $lg = (Get-Content $LastGood -Raw).Trim()   # "<sha> <folder>"
  $sha, $f = $lg -split " ", 2
  $src = "$f\installed"
} elseif (Test-Path $To) {
  $f = (Resolve-Path $To).Path
  if (Test-Path "$f\installed\main.dll") { $src = "$f\installed" }
  elseif (Test-Path "$f\main.dll") { $src = $f }   # old-style backup-...-install-... folder = the build before that install
  else { throw "$f holds no main.dll (nor installed\main.dll)" }
  $row = Read-Ledger | Where-Object { $_.folder -eq $f } | Select-Object -Last 1
  $sha = $(if ($row) { $row.sha } else { "unknown" })
} elseif ($To -match "^[0-9a-f]{7,40}$") {
  $row = Read-Ledger | Where-Object { $_.sha.StartsWith($To) -and ($_.action -in "install", "adopt") } | Select-Object -Last 1
  if (-not $row) { throw "no install of $To in $Ledger (for builds from before this tool, give the backup folder made by the NEXT install)" }
  $sha = $row.sha; $src = "$($row.folder)\installed"
} else { throw "-To: last-good, a commit sha, or a folder" }

$dll = "$src\main.dll"
$ini = $(if ($KeepIni) { "" } else { "$src\HalfSwordVR.ini" })
if (-not (Test-Path $dll)) { throw "$dll missing" }
if ($ini -and -not (Test-Path $ini)) { Write-Warning "$ini missing: keeping his ini"; $ini = "" }
$pdb = $(if (Test-Path "$src\main.pdb") { "$src\main.pdb" } else { "" })

Assert-HisGameClosed
$short = $(if ($sha.Length -ge 8) { $sha.Substring(0, 8) } else { $sha })
Enter-InstallLock "rollback to $short"
try {
  $folder = "$Installs\$(UtcStamp)-rollback-$short"
  New-Item -ItemType Directory -Force $folder | Out-Null
  Backup-Live $folder
  Set-Live $dll $pdb $ini
  Snapshot-Live $folder
  Add-Ledger "rollback" $sha "" $folder ("from $src" + $(if ($KeepIni) { "; ini kept" } else { "; ini restored" }))
  Write-Host "ROLLED BACK to $sha from ${src}: dll $(Get-Sha1 $LiveDll) ini $(Get-Sha1 $LiveIni)$(if ($KeepIni) { ' (his ini kept)' })"
  Write-Host "undo: rollback.ps1 -To `"$folder\before`""
} finally { Exit-InstallLock }
