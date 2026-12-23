param([int]$Runs = 5, [int]$Seconds = 112, [string]$RexAdapter = '1')
$ErrorActionPreference = 'Stop'
. F:\Crackdown\tools\machine-lock.ps1
. F:\Crackdown\scratch\ports-handler\run-slots.ps1
$build = 'F:\Mirrorsedge\MirrorsEdgeRewrite\out\build'
$logs = Join-Path $build 'logs'
$out = 'F:\Crackdown\scratch\ports-handler\me-radeon-ab'
New-Item -ItemType Directory -Force $out | Out-Null
$runsFile = Join-Path $out 'runs.txt'
$log = Join-Path $out 'ab.log'
function Write-Step([string]$m) { "$(Get-Date -Format s) $m" | Tee-Object -FilePath $log -Append }
$common = @('--any360_input_replay=F:\Mirrorsedge\routes\route2.a360input', '--any360_input_record_from=0',
            '--any360_cpu_affinity=0xF000', '--mirrorsedge_frame_rate=0')
$variants = [ordered]@{
    rexglue = @('--any360_gpu=false', '--any360_sys_groups=input,xam,files', '--vsync=false', "--d3d12_adapter=$RexAdapter")
    any360  = @('--any360_gpu_device=Radeon', '--any360_gpu_vblank_hz=1000', '--vsync=false')
}
Write-Step "exe $(Get-Item (Join-Path $build 'mirrorsedge.exe') | ForEach-Object LastWriteTime); $Runs a variant, $Seconds s, mask 0xF000, lot R"
for ($i = 1; $i -le $Runs; $i++) {
    foreach ($v in $variants.Keys) {
        while (-not ($slot = Enter-RunSlot -Title "mirrorsedge radeon ab $v $i")) { Start-Sleep 20 }
        try {
            Invoke-WithMachineLock -Name "ports-handler: mirrorsedge radeon ab $v $i" -Lot R -ScriptBlock {
                $before = @(Get-ChildItem $logs -Filter 'mirrorsedge_*.log' | ForEach-Object Name)
                $a = $common + $variants[$v]
                $p = Start-Process -FilePath (Join-Path $build 'mirrorsedge.exe') -ArgumentList $a -WorkingDirectory $build -WindowStyle Minimized -PassThru
                $t0 = Get-Date
                while (((Get-Date) - $t0).TotalSeconds -lt $Seconds -and -not $p.HasExited) { Start-Sleep -Milliseconds 500 }
                $exited = $p.HasExited
                $mb = ''
                if (-not $exited) { $mb = [math]::Round((Get-Process -Id $p.Id).PrivateMemorySize64 / 1MB); Stop-Process -Id $p.Id -Force }
                Start-Sleep -Seconds 2
                $new = Get-ChildItem $logs -Filter 'mirrorsedge_*.log' | Where-Object { $before -notcontains $_.Name } | Sort-Object LastWriteTime | Select-Object -Last 1
                "=== $v ($($new.Name))" | Out-File $runsFile -Append -Encoding utf8
                $dev = @(Select-String -Path $new.FullName -Pattern 'adapter|Vulkan device' | Select-Object -First 3 | ForEach-Object Line)
                $mask = (Select-String -Path $new.FullName -Pattern 'allowed \(mask' | Select-Object -Last 1).Line
                Write-Step "$v $i log=$($new.Name) exited=$exited private=${mb}MB"
                Write-Step "$v $i device: $($dev -join ' | ')"
                Write-Step "$v $i mask: $(if ($mask -match 'mask 0x[0-9A-Fa-f]+') { $Matches[0] } else { 'not found' })"
                if ($v -eq 'rexglue' -and $i -eq 1 -and -not ($dev -match 'AMD|Radeon')) {
                    Write-Step 'STOP: ReXGlue is not on the Radeon'
                    throw 'rexglue not on Radeon'
                }
            }
        } finally { Exit-RunSlot $slot }
    }
}
Write-Step 'done'
