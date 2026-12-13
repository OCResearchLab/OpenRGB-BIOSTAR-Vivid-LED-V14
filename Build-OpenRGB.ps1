param(
    [string]$SourceDirectory = (Join-Path $PSScriptRoot 'upstream'),
    [string]$QtBin = 'C:\Qt\6.8.3\msvc2022_64\bin',
    [switch]$FromSourceArchive
)
$ErrorActionPreference = 'Stop'
function Run-Native([string]$Exe, [string[]]$Arguments) {
    & $Exe @Arguments
    if ($LASTEXITCODE -ne 0) { throw "$Exe failed ($LASTEXITCODE)" }
}
$SourceDirectory = [IO.Path]::GetFullPath($SourceDirectory)
if ($FromSourceArchive -and !(Test-Path (Join-Path $SourceDirectory 'OpenRGB.pro'))) { throw 'Extract the full source archive first.' }
if (!(Test-Path (Join-Path $SourceDirectory 'OpenRGB.pro'))) {
    if (Test-Path $SourceDirectory) { throw 'Source directory exists but OpenRGB.pro is missing.' }
    Run-Native 'git' @('clone','--branch','release_1.1','--recurse-submodules','https://github.com/CalcProgrammer1/OpenRGB.git',$SourceDirectory)
}
if (!(Test-Path "$QtBin\qmake.exe")) { throw 'Qt 6.8.3 MSVC 2022 x64 is required; set -QtBin.' }
if (!(Get-Command cl.exe -ErrorAction SilentlyContinue) -or !(Get-Command nmake.exe -ErrorAction SilentlyContinue)) { throw 'Run from x64 Native Tools Command Prompt for VS 2022 (start PowerShell inside it).' }
$env:PATH = "$QtBin;$env:PATH"
$dest = Join-Path $SourceDirectory 'Controllers\BiostarVividLEDController'
New-Item -ItemType Directory -Force $dest | Out-Null
if (!$FromSourceArchive) { Copy-Item "$PSScriptRoot\Controllers\BiostarVividLEDController\*" $dest -Force }
Push-Location $SourceDirectory
try {
    $expected = '8e16de27858cf2be6af54a33ce003df74cb9fd3e'
    if ($FromSourceArchive) {
        $manifest = Get-Content (Join-Path $PSScriptRoot 'SOURCE-MANIFEST.json') -Raw | ConvertFrom-Json
        if ($manifest.UpstreamCommit -ne $expected) { throw 'Unexpected source archive base.' }
        $commit = $manifest.UpstreamCommit
    } else {
        $commit = & git rev-parse HEAD
        if ($LASTEXITCODE -ne 0 -or $commit -ne $expected) { throw 'Unexpected upstream commit.' }
        $overlayCommit = & git -C $PSScriptRoot rev-parse HEAD
        if ($LASTEXITCODE -ne 0) { throw 'Cannot identify overlay commit.' }
        & (Join-Path $PSScriptRoot 'Package-Source.ps1') -SourceDirectory $SourceDirectory -UpstreamCommit $commit -OverlayCommit $overlayCommit
    }
    Run-Native "$QtBin\qmake.exe" @('OpenRGB.pro','CONFIG-=debug_and_release','CONFIG+=release')
    $jom = Get-Command jom.exe -ErrorAction SilentlyContinue
    if ($jom) { Run-Native $jom.Source @() } else { Run-Native 'nmake.exe' @() }
    $exe = Join-Path $SourceDirectory 'release\OpenRGB.exe'
    if (!(Test-Path $exe)) { throw 'OpenRGB.exe missing after build.' }
    Run-Native "$QtBin\windeployqt.exe" @('--no-patchqt','--no-quick-import','--no-translations','--no-system-d3d-compiler','--no-system-dxc-compiler','--no-compiler-runtime','--no-opengl-sw','--no-network',$exe)
    foreach ($dll in @('Qt6Core5Compat.dll','Qt6OpenGL.dll')) { Copy-Item "$QtBin\$dll" release/ -Force }
    foreach ($file in @('OpenRGB.exe','PawnIOLib.dll','SmbusPIIX4.bin','Qt6Core.dll','platforms\qwindows.dll')) { if (!(Test-Path "release\$file")) { throw "Missing runtime: $file" } }
    $out = Join-Path $PSScriptRoot 'dist'
    $runtime = Join-Path $out 'OpenRGB-BIOSTAR'
    if (Test-Path $runtime) { throw 'dist/OpenRGB-BIOSTAR already exists. Move it before building again.' }
    New-Item -ItemType Directory -Force $runtime | Out-Null
    Copy-Item 'release\*' $runtime -Recurse
    Copy-Item "$PSScriptRoot\START-BIOSTAR.cmd" $runtime
    Copy-Item "$PSScriptRoot\TEST-WINDOWS.md" $runtime
    Copy-Item "$PSScriptRoot\SMOOTH-FPS.txt" $runtime
    foreach ($file in @('INSTALL-AUTOSTART.ps1','REMOVE-AUTOSTART.ps1','OCRLab-Startup.ps1','INSTALL-WINDOWS.md','README.md','Build-OpenRGB.ps1')) { Copy-Item (Join-Path $PSScriptRoot $file) $runtime }
    Copy-Item "$PSScriptRoot\docs" $runtime -Recurse
    Copy-Item "$PSScriptRoot\LICENSES" $runtime -Recurse
    Copy-Item "$PSScriptRoot\Controllers" $runtime -Recurse
    Copy-Item "$PSScriptRoot\images" $runtime -Recurse
    foreach ($dll in @('dxcompiler.dll','dxil.dll')) { if (Get-ChildItem $runtime -Recurse -File -Filter $dll) { throw "Unexpected DXC runtime: $dll" } }
    foreach ($license in @('Qt-6.8.3-LGPL-3.0-only.txt','Qt-6.8.3-GPL-3.0-only.txt','MbedTLS-3.2.1-Apache-2.0.txt','libusb-1.0.27-LGPL-2.1.txt','PawnIO-Modules-0.2.11-LGPL-2.1.txt','hidapi-hotplug-0.15.0-LICENSE-bsd.txt')) { if (!(Test-Path (Join-Path $runtime "LICENSES\$license"))) { throw "Missing license: $license" } }
    foreach ($file in @('LICENSE','NOTICE.md','THIRD-PARTY-NOTICES.md','BUILDING.md','CHANGELOG.md','Package-Source.ps1','Compatibility-Report.ps1','SECURITY.md')) { Copy-Item (Join-Path $PSScriptRoot $file) $runtime }
    Copy-Item "$PSScriptRoot\DISABLE-CORSAIR.ps1" $runtime
    Copy-Item "$PSScriptRoot\RESTORE-CORSAIR.ps1" $runtime
    Copy-Item "$PSScriptRoot\Controllers" (Join-Path $runtime 'OCRLab-source') -Recurse
    foreach ($license in @('LICENSE','LICENSE.txt','COPYING')) { if (Test-Path $license) { Copy-Item $license $runtime } }
    @("Upstream: https://github.com/CalcProgrammer1/OpenRGB/tree/$commit", "Tag: release_1.1", 'OCRLab BIOSTAR v1.0: private release candidate; redistribution review pending.') | Set-Content (Join-Path $runtime 'BUILD-INFO.txt')
    Get-FileHash (Join-Path $runtime 'OpenRGB.exe') -Algorithm SHA256 | Format-List | Out-String | Set-Content (Join-Path $runtime 'SHA256.txt')
    $binaryZip = Join-Path $out 'OpenRGB-BIOSTAR-v1.0-Windows-x64.zip'
    if (Test-Path $binaryZip) { throw 'Binary archive already exists.' }
    Compress-Archive -Path $runtime -DestinationPath $binaryZip
    Get-ChildItem $out -Filter '*.zip' | Sort-Object Name | ForEach-Object {
        "$((Get-FileHash $_.FullName -Algorithm SHA256).Hash.ToLowerInvariant())  $($_.Name)"
    } | Set-Content (Join-Path $out 'SHA256SUMS.txt') -Encoding ascii
    Write-Host "Build complete: $runtime"
} finally { Pop-Location }
