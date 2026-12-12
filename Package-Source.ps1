param(
    [Parameter(Mandatory)][string]$SourceDirectory,
    [Parameter(Mandatory)][string]$UpstreamCommit,
    [Parameter(Mandatory)][string]$OverlayCommit
)
$ErrorActionPreference = 'Stop'
# Capture before qmake/build outputs exist. Only tracked upstream and overlay files.
$out = Join-Path $PSScriptRoot 'dist'
New-Item -ItemType Directory -Force $out | Out-Null
$zip = Join-Path $out 'OpenRGB-BIOSTAR-v1.0-RC2-FullSource.zip'
if (Test-Path $zip) { throw 'Source archive already exists.' }
$tmp = Join-Path ([IO.Path]::GetTempPath()) ('OCRLab-source-' + [guid]::NewGuid())
$root = Join-Path $tmp 'OpenRGB-BIOSTAR-Source'
$src = Join-Path $root 'upstream'
New-Item -ItemType Directory -Force $src | Out-Null
try {
    & git -C $SourceDirectory archive --format=zip --output="$tmp\upstream.zip" $UpstreamCommit
    if ($LASTEXITCODE -ne 0) { throw 'Upstream archive failed.' }
    Expand-Archive "$tmp\upstream.zip" $src
    $submodules = @(& git -C $SourceDirectory submodule status --recursive)
    if ($LASTEXITCODE -ne 0) { throw 'Submodule query failed.' }
    if ($submodules.Count -gt 0) { throw 'Submodules detected; source exporter must explicitly include their pinned trees.' }
    & git -C $PSScriptRoot archive --format=zip --output="$tmp\overlay.zip" $OverlayCommit
    if ($LASTEXITCODE -ne 0) { throw 'Overlay archive failed.' }
    Expand-Archive "$tmp\overlay.zip" $root
    $dest = Join-Path $src 'Controllers\BiostarVividLEDController'
    New-Item -ItemType Directory -Force $dest | Out-Null
    Copy-Item "$root\Controllers\BiostarVividLEDController\*" $dest -Force
    # Ensure archived overlay matches source used by compiler.
    foreach ($file in Get-ChildItem $dest -File) {
        $actual = Join-Path (Join-Path $SourceDirectory 'Controllers\BiostarVividLEDController') $file.Name
        if ((Get-FileHash $file.FullName).Hash -ne (Get-FileHash $actual).Hash) { throw "Source mismatch: $($file.Name)" }
    }
    @{
        UpstreamCommit = $UpstreamCommit
        OverlayCommit = $OverlayCommit
        Qt = '6.8.3'
        Toolchain = 'MSVC 2022 x64'
        DependencySourceReview = 'Pending: upstream includes prebuilt libraries and modules; this is not yet a complete compliance source bundle.'
    } | ConvertTo-Json | Set-Content "$root\SOURCE-MANIFEST.json" -Encoding utf8
    # tar.exe zip preserves dotfiles, unlike Compress-Archive.
    & tar.exe -a -c -f $zip -C $tmp 'OpenRGB-BIOSTAR-Source'
    if ($LASTEXITCODE -ne 0) { throw 'Source zip failed.' }
} finally { Remove-Item -LiteralPath $tmp -Recurse -Force }
