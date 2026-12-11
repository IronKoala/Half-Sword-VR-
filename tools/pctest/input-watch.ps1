param([int]$Seconds = 180, [string]$Root = "C:\HSTest")
# Diagnostic: once a second, Windows' last-input age vs real/injected hook events, and test-game starts.
# Run while test games launch and nobody touches the PC: hook "real" must stay at none while Windows' age keeps resetting.
$ErrorActionPreference = "Stop"
Add-Type -Path (Join-Path (Split-Path $MyInvocation.MyCommand.Path -Parent) "HumanInput.cs")
[HsvrPc.HumanInput]::Start()
"hooks running: " + [HsvrPc.HumanInput]::Running
$seen = @{}; $prevWin = 1e9
for ($i = 0; $i -lt $Seconds; $i++) {
  $win = [HsvrPc.HumanInput]::SinceWindows()
  foreach ($p in @(Get-CimInstance Win32_Process | Where-Object { $_.Name -like "HalfswordUE5*" })) {
    if (-not $seen.ContainsKey($p.ProcessId)) { $seen[$p.ProcessId] = 1; (Get-Date).ToUniversalTime().ToString("HH:mm:ss.f") + "Z game start pid $($p.ProcessId) $($p.ExecutablePath)" }
  }
  if ($win -lt $prevWin - 0.5) { (Get-Date).ToUniversalTime().ToString("HH:mm:ss.f") + ("Z Windows last-input reset; hook real {0:N1}s ago ({1} events), injected {2:N1}s ago ({3} events)" -f [HsvrPc.HumanInput]::SinceReal(), [HsvrPc.HumanInput]::RealEvents, [HsvrPc.HumanInput]::SinceInjected(), [HsvrPc.HumanInput]::InjectedEvents) }
  $prevWin = $win
  Start-Sleep -Seconds 1
}
"done: real events $([HsvrPc.HumanInput]::RealEvents), injected $([HsvrPc.HumanInput]::InjectedEvents)"
