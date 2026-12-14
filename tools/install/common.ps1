# Shared by install.ps1, rollback.ps1, mark-good.ps1 (safe installs, docs/safe-installs.md). Dot-source it.
$ErrorActionPreference = "Stop"
$Priv     = "C:\Users\matth\Documents\Codex\HSVR-Private"
$Game     = "C:\Games\Steam\steamapps\common\Half Sword"
$ModDir   = "$Game\HalfswordUE5\Binaries\Win64\ue4ss\Mods\HalfSwordVR"
$LiveDll  = "$ModDir\dlls\main.dll"
$LivePdb  = "$ModDir\dlls\main.pdb"
$LiveIni  = "$ModDir\HalfSwordVR.ini"
$Saves    = "$env:LOCALAPPDATA\HalfswordUE5\Saved\SaveGames"
$Installs = "$Priv\installs"            # one folder per install / rollback, plus ledger.csv and last-good.txt
$Ledger   = "$Installs\ledger.csv"
$LastGood = "$Installs\last-good.txt"
$LockFile = "$Installs\install.lock"

function Get-Sha1([string]$f) { if (Test-Path $f) { (Get-FileHash $f -Algorithm SHA1).Hash.ToUpper() } else { "" } }
function UtcStamp { (Get-Date).ToUniversalTime().ToString("yyyyMMddTHHmmssZ") }

# His own Half Sword (not a test copy under C:\HSTest) or B&S open = hands off his files.
function Assert-HisGameClosed {
  $his = @(Get-CimInstance Win32_Process | Where-Object {
      ($_.Name -like "HalfswordUE5*" -and -not ($_.ExecutablePath -and $_.ExecutablePath -like "C:\HSTest\*")) -or $_.Name -like "BladeAndSorcery*" })
  if ($his) { throw "his game is running (pid $(($his | ForEach-Object ProcessId) -join ',')): nothing touched. Never install while he plays." }
}

# One installer at a time: a lock file with the holder's pid and what it is doing. A lock whose pid is gone is stale.
function Enter-InstallLock([string]$what) {
  New-Item -ItemType Directory -Force $Installs | Out-Null
  if (Test-Path $LockFile) {
    $l = Get-Content $LockFile -Raw
    if ($l -match "pid (\d+)" -and (Get-Process -Id ([int]$matches[1]) -ErrorAction SilentlyContinue)) { throw "another install/rollback holds the lock: $l" }
    Write-Host "stale lock removed: $l"
  }
  "pid $PID $what since $(UtcStamp)" | Set-Content $LockFile -Encoding ascii
}
function Exit-InstallLock { Remove-Item $LockFile -ErrorAction SilentlyContinue }

function Add-Ledger([string]$action, [string]$sha, [string]$branch, [string]$folder, [string]$note) {
  if (-not (Test-Path $Ledger)) { "utc,action,sha,branch,dll_sha1,ini_sha1,folder,note" | Set-Content $Ledger -Encoding ascii }
  $n = ($note -replace '[,\r\n]', ';')
  "$(UtcStamp),$action,$sha,$branch,$(Get-Sha1 $LiveDll),$(Get-Sha1 $LiveIni),$folder,$n" | Add-Content $Ledger -Encoding ascii
}
function Read-Ledger { if (Test-Path $Ledger) { @(Import-Csv $Ledger) } else { @() } }

# Back up what is live now (dll, pdb, ini, save, settings) into <folder>\before.
function Backup-Live([string]$folder) {
  $b = "$folder\before"
  New-Item -ItemType Directory -Force $b | Out-Null
  foreach ($f in @($LiveDll, $LivePdb, $LiveIni, "$Saves\GameProgress.sav", "$Saves\Settings.sav")) {
    if (Test-Path $f) { Copy-Item $f $b -Force }
  }
  foreach ($f in @($LiveDll, $LiveIni, "$Saves\GameProgress.sav")) {
    if ((Test-Path $f) -and (Get-Sha1 $f) -ne (Get-Sha1 "$b\$(Split-Path $f -Leaf)")) { throw "backup of $f did not verify" }
  }
  Write-Host "backed up live dll $(Get-Sha1 $LiveDll) ini $(Get-Sha1 $LiveIni) -> $b"
}

# Put a dll (+ pdb) and optionally an ini live, then check the live files are exactly them.
function Set-Live([string]$dll, [string]$pdb, [string]$ini) {
  Copy-Item $dll $LiveDll -Force
  if ($pdb -and (Test-Path $pdb)) { Copy-Item $pdb $LivePdb -Force }
  if ($ini) { Copy-Item $ini $LiveIni -Force }
  if ((Get-Sha1 $LiveDll) -ne (Get-Sha1 $dll)) { throw "live dll does not match $dll after the copy" }
  if ($ini -and (Get-Sha1 $LiveIni) -ne (Get-Sha1 $ini)) { throw "live ini does not match $ini after the copy" }
}

# Keep an exact copy of what is live now as <folder>\installed (what rollback restores).
function Snapshot-Live([string]$folder) {
  $s = "$folder\installed"
  New-Item -ItemType Directory -Force $s | Out-Null
  Copy-Item $LiveDll $s -Force
  if (Test-Path $LivePdb) { Copy-Item $LivePdb $s -Force }
  Copy-Item $LiveIni $s -Force
}
