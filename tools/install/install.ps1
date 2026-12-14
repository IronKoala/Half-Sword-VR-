# Batch install of the VR mod into his game (safe installs, docs/safe-installs.md). Run on the PC, from any checkout.
#
#   powershell -NoProfile -ExecutionPolicy Bypass -File tools\install\install.ps1 -Dll <candidate main.dll> -Sha <candidate sha> `
#     -Gate <gate run folder> -Review <review.md> -ChangeList <changes.md> [-Pdb <main.pdb>] [-Ini <new full ini>] `
#     [-Repo <checkout to push main from>]
#
#   -AdoptCurrent -Sha <sha> [-Branch b]   records what is live NOW as an installed build (no copy, no checks but the game being
#                                           closed): the starting point for rollback/last-good when this tool is first used.
#
# Refuses: while his Half Sword (or B&S) runs; while another install/rollback holds the lock; without a gate.md that says PASS
# or CHANGED; without a review whose first line says OK; without a change list. -SkipGate "<reason>" is for an emergency fix only
# and the reason goes into the ledger.
# Writes HSVR-Private\installs\<UTC>-<sha8>\{before\, installed\, changes.md, gate.md, review.md} and a ledger.csv row.
# His ini is kept as is unless -Ini is given (we only change his ini when he asked for it).
param(
  [string]$Dll = "",
  [Parameter(Mandatory = $true)][string]$Sha,
  [string]$Branch = "candidate",
  [string]$Pdb = "",
  [string]$Ini = "",
  [string]$Gate = "",
  [string]$Review = "",
  [string]$ChangeList = "",
  [string]$SkipGate = "",
  [string]$Repo = "",
  [switch]$AdoptCurrent
)
. (Join-Path (Split-Path $MyInvocation.MyCommand.Path -Parent) "common.ps1")
if ($Sha -notmatch "^[0-9a-f]{7,40}$") { throw "-Sha must be a commit sha" }
$short = $Sha.Substring(0, 8)
Assert-HisGameClosed

if ($AdoptCurrent) {
  Enter-InstallLock "adopt $short"
  try {
    $folder = "$Installs\$(UtcStamp)-$short-adopted"
    Snapshot-Live $folder
    Add-Ledger "adopt" $Sha $Branch $folder "live build recorded as $Sha (no copy)"
    Write-Host "recorded live dll $(Get-Sha1 $LiveDll) ini $(Get-Sha1 $LiveIni) as $Sha -> $folder"
  } finally { Exit-InstallLock }
  return
}

# ---- checks before anything is touched ---------------------------------------------------------------------------------
if (-not $Dll -or -not (Test-Path $Dll)) { throw "-Dll $Dll not found" }
if ($Ini -and -not (Test-Path $Ini)) { throw "-Ini $Ini not found" }
if (-not $SkipGate) {
  $gm = $(if ($Gate -and (Test-Path "$Gate\gate.md")) { "$Gate\gate.md" } elseif ($Gate -and (Test-Path $Gate) -and $Gate -like "*.md") { $Gate } else { "" })
  if (-not $gm) { throw "no gate.md (run the release gate: tools/pctest/cases/release-gate, then gate.py on its folder)" }
  $verdict = (Get-Content $gm -TotalCount 1)
  if ($verdict -notmatch "Release gate: (PASS|CHANGED)") { throw "gate says '$verdict': not installing" }
  $gateText = Get-Content $gm -Raw
  if ($gateText -match "dll sha1: ([0-9a-fA-F]{40})" -and $matches[1].ToUpper() -ne (Get-Sha1 $Dll)) {
    throw "the gate ran on dll $($matches[1]), not on $Dll ($(Get-Sha1 $Dll)): run the gate on THIS build"
  }
  if (-not $Review -or -not (Test-Path $Review)) { throw "no review file (independent review of the batch diff, docs/safe-installs.md step 3)" }
  $rv = Get-Content $Review -TotalCount 1
  if ($rv -notmatch "Review: OK") { throw "review says '$rv': not installing" }
}
if (-not $ChangeList -or -not (Test-Path $ChangeList)) { throw "no change list (tools/install/changelist.py --out <file>)" }

Enter-InstallLock "install $short"
try {
  $folder = "$Installs\$(UtcStamp)-$short"
  New-Item -ItemType Directory -Force $folder | Out-Null
  Backup-Live $folder
  Set-Live $Dll $Pdb $Ini
  Snapshot-Live $folder
  Copy-Item $ChangeList "$folder\changes.md"
  if ($gm) { Copy-Item $gm "$folder\gate.md" }
  if ($Review -and (Test-Path $Review)) { Copy-Item $Review "$folder\review.md" }
  $note = $(if ($SkipGate) { "GATE SKIPPED: $SkipGate" } else { (Get-Content $gm -TotalCount 1) -replace "^# ", "" })
  Add-Ledger "install" $Sha $Branch $folder $note
  Write-Host "INSTALLED $Sha ($Branch): dll $(Get-Sha1 $LiveDll) ini $(Get-Sha1 $LiveIni)$(if ($Ini) { ' (ini replaced)' } else { ' (his ini kept)' })"
  Write-Host "folder $folder"
} finally { Exit-InstallLock }

# Installs land on main (Matthew 2026-12-14): fast-forward only, never forced.
if ($Repo) {
  git -C $Repo fetch origin main
  git -C $Repo merge-base --is-ancestor origin/main $Sha
  if ($LASTEXITCODE -ne 0) { Write-Warning "origin/main is not an ancestor of ${Sha}: merge main into candidate and rebuild; main NOT moved" }
  else {
    git -C $Repo push origin "${Sha}:refs/heads/main"
    if ($LASTEXITCODE -ne 0) { Write-Warning "push of $Sha to main failed: do it by hand" } else { Write-Host "main -> $Sha" }
  }
}
