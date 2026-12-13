# SPDX-License-Identifier: GPL-2.0-or-later
param([Parameter(Mandatory)][string]$QtBin,[string]$OutputDirectory = (Join-Path $PSScriptRoot 'dist'))
$ErrorActionPreference = 'Stop'
$root = Join-Path $OutputDirectory 'Qt-6.8.3-source-evidence'
New-Item -ItemType Directory -Force $root | Out-Null
$manifest = @()
foreach ($module in @('qtbase','qtsvg','qt5compat')) {
    $name = "$module-everywhere-src-6.8.3.tar.xz"
    $url = "https://download.qt.io/archive/qt/6.8/6.8.3/submodules/$name"
    $dest = Join-Path $root $name
    Invoke-WebRequest -Uri $url -OutFile $dest
    $checksum = (Invoke-WebRequest -Uri "$url.sha256" -UseBasicParsing).Content
    if ($checksum -is [byte[]]) { $checksum = [Text.Encoding]::UTF8.GetString($checksum) }
    $expected = [regex]::Match([string]$checksum,'(?i)\b[0-9a-f]{64}\b').Value
    $actual = (Get-FileHash $dest -Algorithm SHA256).Hash
    if (!$expected -or $actual -ne $expected) { throw "Qt archive checksum mismatch: $name" }
    $manifest += [pscustomobject]@{Module=$module;SourceURL=$url;SHA256=$actual}
}
$prefix = Split-Path (Resolve-Path $QtBin).Path -Parent
$sbom = Join-Path $prefix 'sbom'
if (Test-Path $sbom) { Copy-Item $sbom $root -Recurse }
else { Write-Warning 'Qt installer SBOM absent; review remains open.' }
$manifest | ConvertTo-Json | Set-Content (Join-Path $root 'SOURCE-HASHES.json') -Encoding utf8
Write-Host 'Qt source evidence collected; exact binary correspondence and notices still require review.'
