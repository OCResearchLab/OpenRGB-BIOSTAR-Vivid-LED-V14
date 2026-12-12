# Run explicitly in an elevated PowerShell.
$ErrorActionPreference = 'Stop'
$name = 'CorsairDeviceControlService'
$backup = Join-Path $env:ProgramData 'OCRLab-Corsair-Service-Backup.json'
if (!(Test-Path $backup)) { throw 'No saved original service configuration; no change made.' }
$b = Get-Content $backup -Raw | ConvertFrom-Json
switch ([int]$b.Start) {
    2 { if ($b.DelayedAutoStart -eq 1) { sc.exe config $name start= delayed-auto } else { sc.exe config $name start= auto } }
    3 { sc.exe config $name start= demand }
    4 { sc.exe config $name start= disabled }
    default { throw 'Unexpected original service startup type; no change made.' }
}
if ($LASTEXITCODE -ne 0) { throw 'Service restore failed.' }
if ($b.WasRunning -and $b.Start -ne 4) { Start-Service $name }
Remove-Item $backup
Get-Service $name | Format-Table Name, Status, StartType
