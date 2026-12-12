param(
    [string]$SourceDirectory = (Join-Path $PSScriptRoot 'upstream'),
    [string]$QtBin = 'C:\Qt\6.8.3\msvc2022_64\bin'
)
$ErrorActionPreference = 'Stop'
function Run-Native([string]$Exe, [string[]]$Arguments) {
    & $Exe @Arguments
    if ($LASTEXITCODE -ne 0) { throw "$Exe failed ($LASTEXITCODE)" }
}
$SourceDirectory = [IO.Path]::GetFullPath($SourceDirectory)
if (!(Test-Path (Join-Path $SourceDirectory 'OpenRGB.pro'))) {
    if (Test-Path $SourceDirectory) { throw 'Source directory exists but OpenRGB.pro is missing.' }
    Run-Native 'git' @('clone','--branch','release_1.1','--recurse-submodules','https://github.com/CalcProgrammer1/OpenRGB.git',$SourceDirectory)
}
if (!(Test-Path "$QtBin\qmake.exe")) { throw 'Qt 6.8.3 MSVC 2022 x64 is required; set -QtBin.' }
if (!(Get-Command cl.exe -ErrorAction SilentlyContinue) -or !(Get-Command nmake.exe -ErrorAction SilentlyContinue)) { throw 'Run from x64 Native Tools Command Prompt for VS 2022 (start PowerShell inside it).' }
$env:PATH = "$QtBin;$env:PATH"
$dest = Join-Path $SourceDirectory 'Controllers\BiostarVividLEDController'
New-Item -ItemType Directory -Force $dest | Out-Null
Copy-Item "$PSScriptRoot\Controllers\BiostarVividLEDController\*" $dest -Force
Push-Location $SourceDirectory
try {
    $tag = & git describe --tags --exact-match HEAD
    if ($LASTEXITCODE -ne 0 -or $tag -ne 'release_1.1') { throw 'Expected upstream release_1.1 checkout.' }
    $commit = & git rev-parse HEAD
    Run-Native "$QtBin\qmake.exe" @('OpenRGB.pro','CONFIG-=debug_and_release','CONFIG+=release')
    $jom = Get-Command jom.exe -ErrorAction SilentlyContinue
    if ($jom) { Run-Native $jom.Source @() } else { Run-Native 'nmake.exe' @() }
    $exe = Join-Path $SourceDirectory 'release\OpenRGB.exe'
    if (!(Test-Path $exe)) { throw 'OpenRGB.exe missing after build.' }
    Run-Native "$QtBin\windeployqt.exe" @('--no-patchqt','--no-quick-import','--no-translations','--no-system-d3d-compiler','--no-compiler-runtime','--no-opengl-sw','--no-network',$exe)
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
    Copy-Item "$PSScriptRoot\Controllers" $runtime -Recurse
    Copy-Item "$PSScriptRoot\DISABLE-CORSAIR.ps1" $runtime
    Copy-Item "$PSScriptRoot\RESTORE-CORSAIR.ps1" $runtime
    Copy-Item "$PSScriptRoot\Controllers" (Join-Path $runtime 'OCRLab-source') -Recurse
    foreach ($license in @('LICENSE','LICENSE.txt','COPYING')) { if (Test-Path $license) { Copy-Item $license $runtime } }
    @("Upstream: https://github.com/CalcProgrammer1/OpenRGB/tree/$commit", "Tag: release_1.1", 'OCRLab BIOSTAR v1.0 RC1: DEV-05 baseline; experimental model opt-in; source overlay included.') | Set-Content (Join-Path $runtime 'BUILD-INFO.txt')
    Get-FileHash (Join-Path $runtime 'OpenRGB.exe') -Algorithm SHA256 | Format-List | Out-String | Set-Content (Join-Path $runtime 'SHA256.txt')
    Write-Host "Build complete: $runtime"
} finally { Pop-Location }
