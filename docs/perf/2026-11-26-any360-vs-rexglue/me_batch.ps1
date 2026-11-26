# Waits until no mirrorsedge.exe runs (another session's launches), then runs the given launch list.
# Each entry: tag|extra args separated by ';'|shots (comma list or empty). Retries an entry that found the game busy.
param([string[]]$Runs, [string]$Out)
$s = Split-Path $MyInvocation.MyCommand.Path
foreach ($r in $Runs) {
    $tag, $extra, $shots = $r.Split('|')
    $extraArgs = @($extra.Split(';') | Where-Object { $_ } | ForEach-Object { $_.Replace('{s}', $s) })
    $shotList = @($shots.Split(',') | Where-Object { $_ } | ForEach-Object { [int]$_ })
    for ($try = 0; $try -lt 240; $try++) {
        while (Get-Process mirrorsedge -ErrorAction SilentlyContinue) { Start-Sleep -Seconds 5 }
        $o = & "$s\me_run.ps1" -Tag $tag -Extra $extraArgs -ShotsAt $shotList -ShotDir "$s\shots" -Seconds 112
        if ($o -match '^BUSY') { continue }
        $o | Add-Content -Path $Out -Encoding utf8
        break
    }
}
'BATCH DONE' | Add-Content -Path $Out -Encoding utf8
