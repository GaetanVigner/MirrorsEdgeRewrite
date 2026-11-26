# One minimized Mirror's Edge launch on cores 0-7: route2 replay, optional screenshots, killed after -Seconds.
# Prints "=== <tag> (<log>)". Caller holds the machine lock.
param([string]$Tag, [string[]]$Extra = @(), [int]$Seconds = 112, [int[]]$ShotsAt = @(), [string]$ShotDir = '')
$ErrorActionPreference = 'Stop'
$build = 'F:\Mirrorsedge\MirrorsEdgeRewrite\out\build'
$logs = Join-Path $build 'logs'
if (Get-Process mirrorsedge -ErrorAction SilentlyContinue) { Write-Output "BUSY: a mirrorsedge process is running"; exit 2 }
$before = @(Get-ChildItem $logs -Filter 'mirrorsedge_*.log' | ForEach-Object Name)
$args = @('--any360_input_replay=F:\Mirrorsedge\routes\route2.a360input', '--any360_gpu_device=NVIDIA') + $Extra
if (-not ($Extra -match 'record_from')) { $args += '--any360_input_record_from=0' }
if ($ShotsAt.Count) { $shot = Join-Path $ShotDir "$Tag.png"; $args += "--any360_gpu_screenshot=$shot" }
$p = Start-Process -FilePath (Join-Path $build 'mirrorsedge.exe') -ArgumentList $args -WorkingDirectory $build -WindowStyle Minimized -PassThru
Start-Sleep -Milliseconds 500
try { $p.ProcessorAffinity = [IntPtr]0xFF } catch {}
$t0 = Get-Date
foreach ($s in ($ShotsAt | Sort-Object)) {
    while (((Get-Date) - $t0).TotalSeconds -lt $s) { if ($p.HasExited) { break }; Start-Sleep -Milliseconds 250 }
    if ($p.HasExited) { break }
    $name = Join-Path $ShotDir "$Tag-$s.png"
    # the screenshot path is fixed per launch: rename after each shot
    New-Item -ItemType File "$shot.go" -Force | Out-Null
    Start-Sleep -Seconds 3
    if (Test-Path $shot) { Move-Item $shot $name -Force }
}
while (((Get-Date) - $t0).TotalSeconds -lt $Seconds -and -not $p.HasExited) { Start-Sleep -Milliseconds 500 }
$exited = $p.HasExited
$code = if ($exited) { $p.ExitCode } else { '' }
if (-not $exited) {
    $peak = [math]::Round((Get-Process -Id $p.Id).PrivateMemorySize64 / 1MB)
    Stop-Process -Id $p.Id -Force
}
Start-Sleep -Seconds 2
$new = Get-ChildItem $logs -Filter 'mirrorsedge_*.log' | Where-Object { $before -notcontains $_.Name } | Sort-Object LastWriteTime | Select-Object -Last 1
Write-Output ("=== $Tag ($($new.Name))")
if ($exited) { Write-Output "EXITED early, code $code" } else { Write-Output "private at kill: $peak MB" }
