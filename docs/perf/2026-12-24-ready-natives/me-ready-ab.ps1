# Mirror's Edge A/B of the ready natives on one exe (out\build-ready-ab, Any360 0.1.1204): "before" skips the natives
# bound in bind-ready-natives, "after" skips only strchr (dropped: no call on route2). Both arms carry a non-empty skip,
# so both take the same selecting route. Uncapped, route2, minimized, alternating before/after, killed at -Seconds;
# compare the same window (bench_window.py --start 40 --end 100) in both arms. Every 10 s the five busiest processes
# (CPU time over the last 10 s) go to procs.txt. Then one profiled launch per arm (not counted in the A/B):
# --any360_profile_seconds=40 after 40 s, profile.txt / profile.csv copied to profile-<arm>.*.
param([int]$Runs = 5, [int]$Seconds = 112, [ValidateSet('G', 'R')][string]$Lot = 'G', [switch]$NoProfile, [int]$MaxReplace = 3)
$ErrorActionPreference = 'Stop'
. F:\Crackdown\tools\machine-lock.ps1
. F:\Crackdown\scratch\ports-handler\run-slots.ps1
$build = 'F:\Mirrorsedge\MirrorsEdgeRewrite\out\build-ready-ab'
$logs = Join-Path $build 'logs'
New-Item -ItemType Directory -Force $logs | Out-Null
$out = 'F:\Crackdown\scratch\bind-ready-me\bench2'
New-Item -ItemType Directory -Force $out | Out-Null
$runsFile = Join-Path $out 'runs.txt'
$profRuns = Join-Path $out 'profile-runs.txt'
$disturbedFile = Join-Path $out 'disturbed.txt'
$procs = Join-Path $out 'procs.txt'
$log = Join-Path $out 'ab.log'
function Write-Step([string]$m) { "$(Get-Date -Format s) $m" | Tee-Object -FilePath $log -Append }
$mask = if ($Lot -eq 'G') { '0x0F00' } else { '0xF000' }
$device = if ($Lot -eq 'G') { 'NVIDIA' } else { 'Radeon' }
$common = @('--any360_input_replay=F:\Mirrorsedge\routes\route2.a360input', '--any360_input_record_from=0',
            "--any360_cpu_affinity=$mask", "--any360_gpu_device=$device", '--mirrorsedge_frame_rate=0',
            '--vsync=false', '--any360_gpu_vblank_hz=1000', '--any360_xdk_unchecked=true')
$new = 'D3D blend,D3D render state,D3D state field,D3D texture size,pow,XAudio mix,XAudio I3DL2 reverb,strchr,' +
       'floor,ceil,unsigned 64-bit to double,_wcsicmp,character class,strtol,wcschr,wcsstr,asin / acos,exp'
$variants = [ordered]@{
    before = @("`"--any360_xdk_skip=$new`"")
    after  = @('--any360_xdk_skip=strchr')
}

function Invoke-Launch([string]$v, [string]$tag, [string[]]$extra, [string]$file) {
    while (-not ($slot = Enter-RunSlot -Title "mirrorsedge ready-natives ab $v $tag")) { Start-Sleep 20 }
    try {
        Invoke-WithMachineLock -Name "mirrorsedge ready-natives ab $v $tag" -Lot $Lot -ScriptBlock {
            $before = @(Get-ChildItem $logs -Filter 'mirrorsedge_*.log' | ForEach-Object Name)
            $a = $common + $variants[$v] + $extra
            $p = Start-Process -FilePath (Join-Path $build 'mirrorsedge.exe') -ArgumentList $a -WorkingDirectory $build -WindowStyle Minimized -PassThru
            $t0 = Get-Date
            $prev = @{}; Get-Process | ForEach-Object { $prev[$_.Id] = $_.TotalProcessorTime.TotalSeconds }
            $next = 10
            while (((Get-Date) - $t0).TotalSeconds -lt $Seconds -and -not $p.HasExited) {
                Start-Sleep -Milliseconds 500
                $s = ((Get-Date) - $t0).TotalSeconds
                if ($s -ge $next) {
                    $next += 10
                    $cur = @{}; $rows = foreach ($q in Get-Process) {
                        $c = $q.TotalProcessorTime.TotalSeconds; $cur[$q.Id] = $c
                        $d = if ($prev.ContainsKey($q.Id)) { $c - $prev[$q.Id] } else { 0 }
                        [pscustomobject]@{ n = "$($q.ProcessName)($($q.Id))"; d = $d; id = $q.Id }
                    }
                    $prev = $cur
                    # CPU seconds outside the game over the last 10 s: more than 10 (one core) inside the compared
                    # window (samples at 50..100 s cover seconds 40..100) marks the launch DISTURBED.
                    $outside = ($rows | Where-Object { $_.id -ne $p.Id -and $_.id -ne 0 } | Measure-Object d -Sum).Sum
                    $mark = ''
                    if ($s -ge 49 -and $s -le 101 -and $outside -gt 10) { $script:disturbed = $true; $mark = ' DISTURBED' }
                    $top = ($rows | Sort-Object d -Descending | Select-Object -First 5 | ForEach-Object { '{0} {1:N1}s' -f $_.n, $_.d }) -join ', '
                    "$v $tag t=$([int]$s)s outside=$('{0:N1}' -f $outside)s${mark}: $top" | Out-File $procs -Append -Encoding utf8
                }
            }
            $exited = $p.HasExited
            $mb = ''
            if (-not $exited) { $mb = [math]::Round((Get-Process -Id $p.Id).PrivateMemorySize64 / 1MB); Stop-Process -Id $p.Id -Force }
            Start-Sleep -Seconds 2
            $newLog = Get-ChildItem $logs -Filter 'mirrorsedge_*.log' | Where-Object { $before -notcontains $_.Name } | Sort-Object LastWriteTime | Select-Object -Last 1
            if ($script:disturbed -and -not $extra.Count) { "=== $v ($($newLog.Name))" | Out-File $disturbedFile -Append -Encoding utf8 }
            else { "=== $v ($($newLog.Name))" | Out-File $file -Append -Encoding utf8 }
            $skip = (Select-String -Path $newLog.FullName -Pattern 'any360_xdk_skip' | Select-Object -First 1).Line
            $m = (Select-String -Path $newLog.FullName -Pattern 'allowed \(mask' | Select-Object -Last 1).Line
            Write-Step "$v $tag log=$($newLog.Name) exited=$exited private=${mb}MB$(if ($script:disturbed) { ' DISTURBED' })"
            Write-Step "$v $tag skip: $skip"
            Write-Step "$v $tag mask: $(if ($m -match 'mask 0x[0-9A-Fa-f]+') { $Matches[0] } else { 'not found' })"
            if ($extra.Count) {
                foreach ($f in 'profile.txt', 'profile.csv') {
                    $src = Join-Path $logs $f
                    if (Test-Path $src) { Move-Item -Force $src (Join-Path $out "profile-$v.$($f.Split('.')[1])") }
                    else { Write-Step "$v ${tag}: $f not written" }
                }
            }
        }
    } finally { Exit-RunSlot $slot }
}

Write-Step "exe $(Get-Item (Join-Path $build 'mirrorsedge.exe') | ForEach-Object LastWriteTime); $Runs a variant, $Seconds s, mask $mask, $device, lot $Lot"
# Alternate until each arm has $Runs undisturbed launches; a DISTURBED one goes to disturbed.txt and is replaced, at
# most $MaxReplace times an arm. An arm out of replacements ends the series (exit 2), it never loops.
$good = @{ before = 0; after = 0 }; $replaced = @{ before = 0; after = 0 }; $n = 0
while ($good.before -lt $Runs -or $good.after -lt $Runs) {
    foreach ($v in $variants.Keys) {
        if ($good[$v] -ge $Runs) { continue }
        $n++
        $script:disturbed = $false
        Invoke-Launch $v "$n" @() $runsFile
        if ($script:disturbed) {
            $replaced[$v]++
            Write-Step "$v launch $n DISTURBED: replacement $($replaced[$v]) of $MaxReplace"
            if ($replaced[$v] -gt $MaxReplace) { Write-Step "$v out of replacements: series stopped"; exit 2 }
        } else { $good[$v]++ }
    }
}
if (-not $NoProfile) {
    foreach ($v in $variants.Keys) { Invoke-Launch $v 'profile' @('--any360_profile_seconds=40', '--any360_profile_after=40') $profRuns }
}
Write-Step 'done'
