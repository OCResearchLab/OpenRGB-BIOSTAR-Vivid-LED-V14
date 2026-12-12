# Run as administrator. Does not remove profiles or other applications.
$ErrorActionPreference = 'Stop'
if (Get-ScheduledTask -TaskName 'OCRLab OpenRGB' -TaskPath '\' -ErrorAction SilentlyContinue) {
    Unregister-ScheduledTask -TaskName 'OCRLab OpenRGB' -TaskPath '\' -Confirm:$false
}
Write-Host 'OCRLab startup task removed. No global policy or service changes.'
