# Run explicitly as administrator on the intended interactive account.
$ErrorActionPreference = 'Stop'
$id = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = New-Object Security.Principal.WindowsPrincipal($id)
if (!$principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) { throw 'Administrator rights required.' }
$dir = (Resolve-Path $PSScriptRoot).Path
# Restrict elevated startup to standard Program Files directories. Refuse reparse points and broad writable ACLs.
$pf = [IO.Path]::GetFullPath($env:ProgramFiles).TrimEnd('\') + '\'
if (!$dir.StartsWith($pf, [StringComparison]::OrdinalIgnoreCase)) { throw 'Install under Program Files first.' }
$trusted = @('S-1-5-18','S-1-5-32-544','S-1-5-80-956008885-3418522649-1831038044-1853292631-2271478464')
$mask = [int64]0x000D0156
$items = @(Get-Item -LiteralPath $dir) + @(Get-ChildItem -LiteralPath $dir -Recurse -Force)
foreach ($item in $items) {
    if ($item.Attributes -band [IO.FileAttributes]::ReparsePoint) { throw "Reparse point not allowed: $($item.FullName)" }
    $acl = Get-Acl -LiteralPath $item.FullName
    foreach ($rule in $acl.Access) {
        if ($rule.AccessControlType -ne 'Allow') { continue }
        $sid = $rule.IdentityReference.Translate([Security.Principal.SecurityIdentifier]).Value
        if ($sid -notin $trusted -and ([int64]$rule.FileSystemRights -band $mask)) { throw "Review writable ACL: $($item.FullName) / $sid" }
    }
}
foreach ($file in @('OpenRGB.exe','OCRLab-Startup.ps1')) {
    if (!(Test-Path -LiteralPath (Join-Path $dir $file) -PathType Leaf)) { throw "Missing $file" }
}
$startup = [Environment]::GetFolderPath('Startup')
Remove-Item -LiteralPath (Join-Path $startup 'OpenRGB.lnk') -ErrorAction SilentlyContinue
$script = Join-Path $dir 'OCRLab-Startup.ps1'
$action = New-ScheduledTaskAction -Execute "$env:SystemRoot\System32\WindowsPowerShell\v1.0\powershell.exe" -Argument ('-NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File "' + $script + '"') -WorkingDirectory $dir
$trigger = New-ScheduledTaskTrigger -AtLogOn -User $id.Name
$trigger.Delay = 'PT15S'
$p = New-ScheduledTaskPrincipal -UserId $id.Name -LogonType Interactive -RunLevel Highest
$settings = New-ScheduledTaskSettingsSet -ExecutionTimeLimit ([TimeSpan]::Zero) -MultipleInstances IgnoreNew
Register-ScheduledTask -TaskName 'OCRLab OpenRGB' -Action $action -Trigger $trigger -Principal $p -Settings $settings -Force
Write-Host 'Task registered. Disable built-in Start at Login. Test with Start-ScheduledTask -TaskName "OCRLab OpenRGB".'
