# SPDX-License-Identifier: GPL-2.0-or-later
# Read-only Windows inventory; no SMBus access, no elevation, no serial numbers.
param([string]$OutputPath = (Join-Path (Get-Location) 'BIOSTAR-Compatibility.json'))
$ErrorActionPreference = 'Stop'
$board = Get-CimInstance Win32_BaseBoard | Select-Object -First 1 Manufacturer,Product,Version
$bios = Get-CimInstance Win32_BIOS | Select-Object -First 1 SMBIOSBIOSVersion
$os = Get-CimInstance Win32_OperatingSystem | Select-Object Caption,Version,BuildNumber
$model = ([string]$board.Product).Trim().ToUpperInvariant()
$vendor = ([string]$board.Manufacturer).Trim()
$candidates = @('A620MH AURORA','B650MP-E PRO','B650MXC PRO','B650MT-E PRO')
$devices = @(Get-CimInstance Win32_PnPEntity | Where-Object { $_.PNPDeviceID -match '^PCI\\VEN_1022&DEV_790B&SUBSYS_([0-9A-F]{8})' } | ForEach-Object {
    $id = [regex]::Match($_.PNPDeviceID,'^PCI\\VEN_1022&DEV_790B&SUBSYS_([0-9A-F]{8})','IgnoreCase').Groups[1].Value.ToUpperInvariant()
    [ordered]@{ Vendor='1022'; Device='790B'; SubsystemVendor=$id.Substring(4,4); SubsystemDevice=$id.Substring(0,4); ConfigManagerErrorCode=$_.ConfigManagerErrorCode }
})
$svc = Get-Service PawnIO -ErrorAction SilentlyContinue
$status = 'Not a known candidate'
if ($vendor -in @('BIOSTAR','BIOSTAR Group')) {
    if ($model -eq 'A620MP-E PRO') {
        $status = 'Verified model; exact PCI match not found'
        if (@($devices | Where-Object { $_.SubsystemVendor -eq '1565' -and $_.SubsystemDevice -eq '370D' }).Count -gt 0) { $status = 'Verified model and PCI identity; runtime detection still required' }
    } elseif ($model -in $candidates) {
        $status = 'Experimental model; matching PCI identity not found'
        if (@($devices | Where-Object { $_.SubsystemVendor -eq '1565' }).Count -gt 0) { $status = 'Experimental model and candidate PCI identity; MCU not tested' }
    }
}
$report = [ordered]@{
    SchemaVersion=1
    Board=$board
    BIOS=$bios
    Windows=$os
    SMBusCandidates=$devices
    PawnIOStatus= $(if ($svc) { [string]$svc.Status } else { 'Not installed' })
    Classification=$status
    MCURead='Not performed'
    HardwareWrites=0
}
$report | ConvertTo-Json -Depth 6 | Set-Content -LiteralPath $OutputPath -Encoding UTF8
Write-Host $status
Write-Host 'Report saved. Review before sharing. No SMBus transactions performed.'
