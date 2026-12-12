# Run explicitly in an elevated PowerShell. No security settings changed.
$ErrorActionPreference = 'Stop'
$name = 'CorsairDeviceControlService'
$svc = Get-Service -Name $name -ErrorAction SilentlyContinue
if (!$svc) { Write-Host 'Corsair Device Control Service not installed.'; exit 0 }
$backup = Join-Path $env:ProgramData 'OCRLab-Corsair-Service-Backup.json'
if (!(Test-Path $backup)) {
    $reg = Get-ItemProperty "HKLM:\SYSTEM\CurrentControlSet\Services\$name"
    @{ Start = [int]$reg.Start; DelayedAutoStart = $reg.DelayedAutoStart; WasRunning = ($svc.Status -eq 'Running') } | ConvertTo-Json | Set-Content $backup
}
Set-Service -Name $name -StartupType Disabled
if ((Get-Service $name).Status -ne 'Stopped') { Stop-Service -Name $name -ErrorAction Stop }
Get-Service $name | Format-Table Name, Status, StartType
Write-Host "Backup: $backup. Corsair device features may stop working."
