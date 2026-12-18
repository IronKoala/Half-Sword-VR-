# Mark the build in his game as "last good" after he says it played well (safe installs, docs/safe-installs.md step 4).
#
#   powershell -NoProfile -ExecutionPolicy Bypass -File tools\install\mark-good.ps1 [-Note "Dec 14 playtest: good"] [-Repo C:\HalfSword\VR\dev\<checkout>]
#
# Finds the ledger row (install / adopt / rollback) whose dll AND ini match what is live now, writes installs\last-good.txt
# ("<sha> <folder>"), which rollback.ps1 restores by default, and adds a "good" ledger row. With -Repo it also pushes an
# immutable git tag good-<UTC>-<sha8> on that commit (never moved, never forced: the newest good-* tag is the last good one).
# If his ini changed since that install (he tuned it), the live dll+ini are recorded as a new snapshot first, so last-good holds
# exactly what he played.
param(
  [string]$Note = "",
  [string]$Repo = ""
)
. (Join-Path (Split-Path $MyInvocation.MyCommand.Path -Parent) "common.ps1")
$dll, $ini = (Get-Sha1 $LiveDll), (Get-Sha1 $LiveIni)
$rows = @(Read-Ledger | Where-Object { $_.action -in "install", "adopt", "rollback" -and $_.dll_sha1 -eq $dll })
if (-not $rows) { throw "the live dll $dll was not put in by install.ps1/rollback.ps1 (no ledger row): run install.ps1 -AdoptCurrent -Sha <its commit> first" }
$row = $rows[-1]
$folder = $row.folder
if ($row.ini_sha1 -ne $ini) {
  # Same build, his ini moved on since: keep what he actually played.
  Assert-HisGameClosed
  Enter-InstallLock "mark-good snapshot"
  try {
    $folder = "$Installs\$(UtcStamp)-$($row.sha.Substring(0, 8))-good"
    Snapshot-Live $folder
    Add-Ledger "adopt" $row.sha $row.branch $folder "his ini changed since $($row.folder); live dll+ini recorded"
  } finally { Exit-InstallLock }
}
"$($row.sha) $folder" | Set-Content $LastGood -Encoding ascii
Add-Ledger "good" $row.sha $row.branch $folder $Note
Write-Host "last-good = $($row.sha) ($folder): dll $dll ini $ini"
if ($Repo) {
  $tag = "good-$(UtcStamp)-$($row.sha.Substring(0, 8))"
  git -C $Repo tag -a $tag $row.sha -m ("Played well (Matthew)" + $(if ($Note) { ": $Note" } else { "" }) + "`ndll SHA1 $dll`nini SHA1 $ini")
  git -C $Repo push origin "refs/tags/$tag"
  if ($LASTEXITCODE -ne 0) { Write-Warning "tag push failed; the tag exists in $Repo only" } else { Write-Host "tag $tag pushed" }
}
