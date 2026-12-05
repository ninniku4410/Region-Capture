param(
    [Parameter(Mandatory = $true)][string] $DllPath
)
$ErrorActionPreference = 'Stop'
if (!(Test-Path -LiteralPath $DllPath -PathType Leaf)) { throw "DLL not found: $DllPath" }
if (Get-Process obs64 -ErrorAction SilentlyContinue) { throw 'Please close OBS Studio first.' }
$root = Split-Path -Parent $PSScriptRoot
$sourceLocales = Join-Path $root 'data\locale'
if (!(Test-Path -LiteralPath (Join-Path $sourceLocales 'en-US.ini'))) { throw 'Locale files missing.' }
if ((Get-ChildItem -Path (Join-Path $sourceLocales '*.ini') -File).Count -ne 15) { throw 'Expected exactly 15 locale INI files.' }
$base = Join-Path $env:ProgramData 'obs-studio\plugins\obs-region-capture'
$dest = Join-Path $base 'bin\64bit'
$localeDest = Join-Path $base 'data\locale'
New-Item -ItemType Directory -Force -Path $dest,$localeDest | Out-Null
Copy-Item -LiteralPath $DllPath -Destination (Join-Path $dest 'obs-region-capture.dll') -Force
Copy-Item -Path (Join-Path $sourceLocales '*.ini') -Destination $localeDest -Force
Write-Host "Region Capture installed to: $base" -ForegroundColor Green
Write-Host 'Restart OBS Studio to load the plug-in and selected UI language.'
