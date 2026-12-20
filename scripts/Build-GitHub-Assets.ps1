# Region Capture - builds all GitHub release assets from this repository.
# Copyright (C) 2026 ninniku4410
# SPDX-License-Identifier: GPL-2.0-or-later
#
# Usage (after scripts\Build-Windows.ps1 has produced the DLL):
#   powershell -NoProfile -ExecutionPolicy Bypass -File scripts\Build-GitHub-Assets.ps1
#
# Output in .\publish:
#   Region_Capture_Manual_v1.0.1.zip   (DLL, 15 locales, docs, LICENSE, source ZIP)
#   Region_Capture_Setup_v1.0.1.exe    (Inno Setup, same payload as the manual ZIP)
#   Region_Capture_Source_v1.0.1.zip   (complete corresponding source)
#   SHA256SUMS.txt
#
# This script never compiles the plugin and never changes an OBS installation.
# The same DLL, locale files and source ZIP go into all three assets.
param(
    [string] $DllPath = '',
    [string] $IsccPath = '',
    [switch] $SkipInstaller
)
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

$root = Split-Path -Parent $PSScriptRoot
if (!$DllPath) { $DllPath = Join-Path $root 'build\Release\obs-region-capture.dll' }
$version = '1.0.1'
$publish = Join-Path $root 'publish'
$payload = Join-Path $root 'payload'
$stage = Join-Path $payload 'obs-region-capture'
$work = Join-Path $env:TEMP ('region-capture-assets-' + [guid]::NewGuid().ToString('N'))

# Working files that must never be published (editor/tool backups, OS files).
$excludedNames = @('*.bak', '*.orig', '*.rej', '*.tmp', '*~', 'Thumbs.db', 'desktop.ini', '.DS_Store')

# ZIP entries must use '/' as the folder separator (ZIP specification).
# Windows PowerShell 5.1's Compress-Archive writes '\', which other systems
# extract as flat file names, so the archives are written with .NET directly.
Add-Type -AssemblyName System.IO.Compression
Add-Type -AssemblyName System.IO.Compression.FileSystem
function New-ZipFromFolder([string] $Folder, [string] $ZipPath) {
    # Take both the base and the file list from the same resolved item so the
    # relative entry names are correct even if TEMP is a short (8.3) path.
    $folderItem = Get-Item -LiteralPath $Folder
    $base = $folderItem.Parent.FullName
    $stream = [System.IO.File]::Open($ZipPath, [System.IO.FileMode]::CreateNew)
    try {
        $archive = New-Object System.IO.Compression.ZipArchive($stream, [System.IO.Compression.ZipArchiveMode]::Create)
        try {
            foreach ($file in @(Get-ChildItem -LiteralPath $folderItem.FullName -Recurse -File -Force | Sort-Object FullName)) {
                if (-not $file.FullName.StartsWith($base, [System.StringComparison]::OrdinalIgnoreCase)) {
                    throw "Unexpected path while zipping: $($file.FullName)"
                }
                $entry = $file.FullName.Substring($base.Length).TrimStart('\', '/').Replace('\', '/')
                [void][System.IO.Compression.ZipFileExtensions]::CreateEntryFromFile(
                    $archive, $file.FullName, $entry, [System.IO.Compression.CompressionLevel]::Optimal)
            }
        } finally { $archive.Dispose() }
    } finally { $stream.Dispose() }
}

# ---- Pre-flight checks: stop before anything is written. ----
if (!(Test-Path -LiteralPath $DllPath -PathType Leaf)) { throw "DLL not found: $DllPath (run scripts\Build-Windows.ps1 first)" }
if ((Get-Item -LiteralPath $DllPath).Length -lt 4096) { throw 'DLL is unexpectedly small. Check the build.' }

# Built from two halves so that this check does not match its own source.
$placeholder = 'YOUR' + '_NAME'
$placeholderFiles = @('README.md', 'installer.iss', 'src\region-source.cpp', 'src\selector.cpp',
                      'src\selector.h', 'src\canvas-fit.h', 'src\canvas-fit-test.cpp',
                      'src\properties-preview.cpp', 'src\properties-preview.h',
                      'src\properties-dialog.cpp', 'src\properties-dialog.h',
                      'scripts\Build-GitHub-Assets.ps1')
foreach ($rel in $placeholderFiles) {
    $path = Join-Path $root $rel
    if (!(Test-Path -LiteralPath $path -PathType Leaf)) { throw "Missing repository file: $rel" }
    if (Select-String -LiteralPath $path -SimpleMatch $placeholder -Quiet) {
        throw "Copyright placeholder $placeholder is still present in $rel. Replace it with your name or handle."
    }
}
foreach ($doc in @(Get-ChildItem -LiteralPath (Join-Path $root 'docs') -Filter '*.md' -File)) {
    if (Select-String -LiteralPath $doc.FullName -SimpleMatch $placeholder -Quiet) {
        throw "Copyright placeholder $placeholder is still present in docs\$($doc.Name)."
    }
}
if (!(Test-Path -LiteralPath (Join-Path $root 'LICENSE') -PathType Leaf)) { throw 'LICENSE is missing.' }

$localeFiles = @(Get-ChildItem -LiteralPath (Join-Path $root 'data\locale') -Filter '*.ini' -File)
if ($localeFiles.Count -ne 15) { throw "Expected exactly 15 locale files; found $($localeFiles.Count)." }
$referenceKeys = $null
foreach ($file in $localeFiles) {
    $keys = @(Get-Content -LiteralPath $file.FullName -Encoding UTF8 |
              Where-Object { $_ -match '^[A-Za-z0-9_.]+=' } |
              ForEach-Object { ($_ -split '=', 2)[0] } | Sort-Object)
    if ($null -eq $referenceKeys) { $referenceKeys = $keys; continue }
    if (Compare-Object $referenceKeys $keys) { throw "Locale keys differ in $($file.Name)." }
}
$docsFiles = @(Get-ChildItem -LiteralPath (Join-Path $root 'docs') -Filter '*.md' -File)
if ($docsFiles.Count -ne 14) { throw "Expected exactly 14 translated README files; found $($docsFiles.Count)." }

if (Get-Process 'obs64' -ErrorAction SilentlyContinue) {
    Write-Warning 'OBS appears to be running. Close OBS before testing the generated installer.'
}

# A failed rerun must never leave assets from an older build behind.
if (Test-Path -LiteralPath $publish) { Remove-Item -LiteralPath $publish -Recurse -Force }
if (Test-Path -LiteralPath $payload) { Remove-Item -LiteralPath $payload -Recurse -Force }
New-Item -ItemType Directory -Force -Path $publish, $work | Out-Null

try {
    # ---- 1. Source ZIP: everything needed to rebuild and repackage. ----
    $sourceRoot = Join-Path $work 'region-capture'
    New-Item -ItemType Directory -Force -Path $sourceRoot | Out-Null
    foreach ($name in @('CMakeLists.txt', 'LICENSE', 'README.md', 'SUPPORT.md', 'CHANGELOG.md', 'SECURITY.md',
                        'TEST_PLAN_JA.md', 'RELEASE_NOTES_v1.0.1.md', 'installer.iss', '.gitignore')) {
        Copy-Item -LiteralPath (Join-Path $root $name) -Destination $sourceRoot
    }
    foreach ($folder in @('src', 'data', 'docs', 'scripts', '.github')) {
        Copy-Item -LiteralPath (Join-Path $root $folder) -Destination $sourceRoot -Recurse
    }
    $stray = @(Get-ChildItem -LiteralPath $sourceRoot -Recurse -File -Force |
               Where-Object { $name = $_.Name; @($excludedNames | Where-Object { $name -like $_ }).Count -gt 0 })
    foreach ($file in $stray) {
        Write-Warning "Not published (working file): $($file.FullName.Substring($sourceRoot.Length + 1))"
        Remove-Item -LiteralPath $file.FullName -Force
    }
    $sourceZip = Join-Path $publish "Region_Capture_Source_v$version.zip"
    New-ZipFromFolder $sourceRoot $sourceZip

    # ---- 2. Payload shared by the manual ZIP and the installer. ----
    New-Item -ItemType Directory -Force -Path (Join-Path $stage 'bin\64bit'), (Join-Path $stage 'data\locale'),
        (Join-Path $stage 'source'), (Join-Path $stage 'docs') | Out-Null
    Copy-Item -LiteralPath $DllPath -Destination (Join-Path $stage 'bin\64bit\obs-region-capture.dll')
    Copy-Item -LiteralPath $localeFiles.FullName -Destination (Join-Path $stage 'data\locale')
    Copy-Item -LiteralPath $sourceZip -Destination (Join-Path $stage 'source')
    foreach ($name in @('LICENSE', 'README.md', 'SUPPORT.md', 'CHANGELOG.md', 'SECURITY.md')) {
        Copy-Item -LiteralPath (Join-Path $root $name) -Destination $stage
    }
    Copy-Item -Path (Join-Path $root 'docs\*.md') -Destination (Join-Path $stage 'docs')

    $dllHash = (Get-FileHash -LiteralPath $DllPath -Algorithm SHA256).Hash.ToLowerInvariant()
    $stagedHash = (Get-FileHash -LiteralPath (Join-Path $stage 'bin\64bit\obs-region-capture.dll') -Algorithm SHA256).Hash.ToLowerInvariant()
    if ($dllHash -ne $stagedHash) { throw 'Staged DLL differs from the built DLL.' }

    # ---- 3. Manual ZIP. ----
    New-ZipFromFolder $stage (Join-Path $publish "Region_Capture_Manual_v$version.zip")

    # ---- 4. Installer. ----
    if (!$SkipInstaller) {
        $locations = @()
        if ($IsccPath) { $locations += $IsccPath }
        $locations += @(
            (Join-Path $env:LOCALAPPDATA 'Programs\Inno Setup 7\ISCC.exe'),
            (Join-Path $env:LOCALAPPDATA 'Inno Setup 7\ISCC.exe'),
            (Join-Path $env:LOCALAPPDATA 'Programs\Inno Setup 6\ISCC.exe'),
            (Join-Path $env:LOCALAPPDATA 'Inno Setup 6\ISCC.exe'),
            (Join-Path $env:ProgramFiles 'Inno Setup 7\ISCC.exe'),
            (Join-Path ${env:ProgramFiles(x86)} 'Inno Setup 7\ISCC.exe'),
            (Join-Path $env:ProgramFiles 'Inno Setup 6\ISCC.exe'),
            (Join-Path ${env:ProgramFiles(x86)} 'Inno Setup 6\ISCC.exe')
        )
        foreach ($key in @('HKCU:\Software\Microsoft\Windows\CurrentVersion\Uninstall\*',
                           'HKLM:\Software\Microsoft\Windows\CurrentVersion\Uninstall\*',
                           'HKLM:\Software\WOW6432Node\Microsoft\Windows\CurrentVersion\Uninstall\*')) {
            foreach ($entry in @(Get-ItemProperty -Path $key -ErrorAction SilentlyContinue)) {
                if ($null -eq $entry) { continue }
                $nameProperty = $entry.PSObject.Properties['DisplayName']
                $pathProperty = $entry.PSObject.Properties['InstallLocation']
                if ($null -eq $nameProperty -or $null -eq $pathProperty) { continue }
                if ([string]$nameProperty.Value -like 'Inno Setup*' -and
                    -not [string]::IsNullOrWhiteSpace([string]$pathProperty.Value)) {
                    $locations += (Join-Path ([string]$pathProperty.Value) 'ISCC.exe')
                }
            }
        }
        $compiler = $locations | Where-Object { $_ -and (Test-Path -LiteralPath $_ -PathType Leaf) } | Select-Object -First 1
        if (!$compiler) {
            $found = Get-Command 'ISCC.exe' -ErrorAction SilentlyContinue
            if ($found) { $compiler = $found.Source }
        }
        if (!$compiler) { throw 'ISCC.exe not found. Use -IsccPath "C:\path\to\ISCC.exe", or install Inno Setup.' }
        Write-Host "Using Inno Setup compiler: $compiler"
        Push-Location $root
        try {
            & $compiler (Join-Path $root 'installer.iss')
            if ($LASTEXITCODE -ne 0) { throw "Inno Setup compilation failed: $LASTEXITCODE" }
        } finally { Pop-Location }
        if (!(Test-Path -LiteralPath (Join-Path $publish "Region_Capture_Setup_v$version.exe") -PathType Leaf)) {
            throw 'Inno Setup returned success, but the installer EXE is missing.'
        }
    }

    # ---- 5. Checksums. ----
    $outputs = @(Get-ChildItem -LiteralPath $publish -File | Where-Object { $_.Extension -in @('.zip', '.exe') } | Sort-Object Name)
    $hashLines = foreach ($out in $outputs) {
        "$((Get-FileHash -LiteralPath $out.FullName -Algorithm SHA256).Hash.ToLowerInvariant())  $($out.Name)"
    }
    Set-Content -LiteralPath (Join-Path $publish 'SHA256SUMS.txt') -Value $hashLines -Encoding ASCII

    Write-Host ''
    Write-Host 'GitHub assets created at:' -ForegroundColor Green
    Write-Host $publish
    $outputs | ForEach-Object { Write-Host "  $($_.Name)" }
    Write-Host '  SHA256SUMS.txt'
    Write-Host ''
    Write-Host "Plugin DLL SHA256 (compare with the installed DLL): $dllHash" -ForegroundColor Yellow
    Write-Warning 'Before publishing, run the clean install / overwrite / uninstall tests in TEST_PLAN_JA.md.'
} finally {
    # Never let a later run reuse a stale staged DLL or source tree.
    if (Test-Path -LiteralPath $payload) { Remove-Item -LiteralPath $payload -Recurse -Force }
    if (Test-Path -LiteralPath $work) { Remove-Item -LiteralPath $work -Recurse -Force }
}
