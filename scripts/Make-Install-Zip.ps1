# Manual installation bundle including the corresponding source (GPL redistribution).
param(
    [string] $DllPath = (Join-Path (Split-Path -Parent $PSScriptRoot) 'build\Release\obs-region-capture.dll'),
    [string] $OutputZip = (Join-Path (Split-Path -Parent $PSScriptRoot) 'Region_Capture_Manual_v1.0.0.zip')
)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
if (!(Test-Path -LiteralPath $DllPath -PathType Leaf)) { throw "DLL not found: $DllPath" }
$locales = @(Get-ChildItem -Path (Join-Path $root 'data\locale\*.ini') -File)
if ($locales.Count -ne 15) { throw "Expected 15 locale INI files, found $($locales.Count)" }
$staging = Join-Path $env:TEMP ('region-capture-pack-' + [guid]::NewGuid().ToString('N'))
try {
    $base = Join-Path $staging 'obs-region-capture'
    $sourceRoot = Join-Path $staging 'region-capture'
    $bin = Join-Path $base 'bin\64bit'
    $localeDest = Join-Path $base 'data\locale'
    $sourceDest = Join-Path $base 'source'
    New-Item -ItemType Directory -Force -Path $bin,$localeDest,$sourceDest,$sourceRoot | Out-Null
    Copy-Item -LiteralPath $DllPath -Destination (Join-Path $bin 'obs-region-capture.dll')
    Copy-Item -LiteralPath $locales.FullName -Destination $localeDest
    foreach ($name in @('CMakeLists.txt','LICENSE','README.md','SUPPORT.md','CHANGELOG.md','SECURITY.md','TEST_PLAN_JA.md')) {
        Copy-Item -LiteralPath (Join-Path $root $name) -Destination $sourceRoot
    }
    foreach ($folder in @('src','data','docs','scripts')) {
        Copy-Item -LiteralPath (Join-Path $root $folder) -Destination $sourceRoot -Recurse
    }
    $sourceZip = Join-Path $sourceDest 'Region_Capture_Source_v1.0.0.zip'
    Compress-Archive -LiteralPath $sourceRoot -DestinationPath $sourceZip -CompressionLevel Optimal
    foreach ($name in @('LICENSE','README.md','SUPPORT.md','CHANGELOG.md','SECURITY.md')) {
        Copy-Item -LiteralPath (Join-Path $root $name) -Destination $base
    }
    Copy-Item -LiteralPath (Join-Path $root 'docs') -Destination (Join-Path $base 'docs') -Recurse
    if (Test-Path -LiteralPath $OutputZip) { Remove-Item -LiteralPath $OutputZip -Force }
    Compress-Archive -LiteralPath $base -DestinationPath $OutputZip -CompressionLevel Optimal
    Write-Host "Manual ZIP generated: $OutputZip" -ForegroundColor Green
    Write-Host 'Contains the DLL, 15 locales, documentation, GPL license, and complete corresponding source.'
} finally {
    if (Test-Path -LiteralPath $staging) { Remove-Item -LiteralPath $staging -Recurse -Force }
}
