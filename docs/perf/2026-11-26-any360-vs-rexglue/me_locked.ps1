# Takes the machine lock (waiting while another session holds it), runs me_batch.ps1, releases the lock.
param([string[]]$Runs, [string]$Out)
$s = Split-Path $MyInvocation.MyCommand.Path
$lock = 'F:\Crackdown\any360-machine.lock'
while ($true) {
    try { $f = [IO.File]::Open($lock, 'CreateNew'); $f.Close(); break } catch { Start-Sleep -Seconds 30 }
}
Set-Content $lock "Mirror's Edge (refresh session local_f8c6a873) $(Get-Date -Format s)" -Encoding utf8
try { & "$s\me_batch.ps1" -Runs $Runs -Out $Out }
finally { if ((Get-Content $lock -Raw) -like "Mirror's Edge*") { Remove-Item $lock } }
'lock released' | Add-Content -Path $Out -Encoding utf8
