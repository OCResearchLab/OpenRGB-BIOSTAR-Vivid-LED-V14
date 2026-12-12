$ErrorActionPreference = 'Stop'
$dir = $PSScriptRoot
$log = Join-Path $env:LOCALAPPDATA 'OCRLab-OpenRGB-Startup.log'
Start-Transcript -Path $log -Force
try {
    $id = [Security.Principal.WindowsIdentity]::GetCurrent()
    $principal = New-Object Security.Principal.WindowsPrincipal($id)
    if (!$principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) { throw 'Administrator rights required.' }
    Start-Service PawnIO
    (Get-Service PawnIO).WaitForStatus('Running', [TimeSpan]::FromSeconds(15))
    $session = (Get-Process -Id $PID).SessionId
    $existing = @(Get-Process OpenRGB -ErrorAction SilentlyContinue | Where-Object { $_.SessionId -eq $session })
    foreach ($p in $existing) {
        if ($p.Path -ne (Join-Path $dir 'OpenRGB.exe')) { throw 'Another OpenRGB installation is running; close it manually.' }
        Stop-Process -Id $p.Id -Force
        Wait-Process -Id $p.Id -Timeout 10 -ErrorAction SilentlyContinue
    }
    Start-Sleep -Seconds 5
    $p = Start-Process -FilePath (Join-Path $dir 'OpenRGB.exe') -ArgumentList '--startminimized --noautoconnect --loglevel 6 --i2c-tools' -WorkingDirectory $dir -PassThru
    Write-Output "OpenRGB PID: $($p.Id)"
} finally { Stop-Transcript }
