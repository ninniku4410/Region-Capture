param(
    [Parameter(Mandatory = $true)]
    [string] $LibobsDir,
    [ValidateSet('Release','Debug','RelWithDebInfo')]
    [string] $Configuration = 'Release',
    [string] $Qt6Dir
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$libobsConfig = Join-Path $LibobsDir 'libobsConfig.cmake'
if (!(Test-Path $libobsConfig)) {
    throw "libobsConfig.cmake が見つかりません: $libobsConfig`nOBS公式プラグインテンプレートのSDKを用意し、-LibobsDir にそのフォルダを指定してください。"
}

# The OBS plugin template SDK keeps libobs's dependencies (w32-pthreads,
# SIMDe, ...) next to its cmake folder, e.g. obs-plugintemplate\.deps.
# Add that folder and its subfolders to the CMake search path.
$depsRoot = Split-Path -Parent $LibobsDir
$prefix = @($LibobsDir, $depsRoot) + @(Get-ChildItem -LiteralPath $depsRoot -Directory | Select-Object -ExpandProperty FullName)
if ($env:CMAKE_PREFIX_PATH) { $prefix += $env:CMAKE_PREFIX_PATH }
$prefixPath = ($prefix | Where-Object { $_ }) -join ';'

# OBS 32.0.4's official Qt SDK (buildspec.json, qt6: 2025-08-23).
# Prefer it over unrelated Qt installations if several SDKs exist.
if (!$Qt6Dir) {
    $preferredQt = Join-Path $depsRoot 'obs-deps-qt6-2025-08-23-x64\lib\cmake\Qt6'
    if (Test-Path -LiteralPath (Join-Path $preferredQt 'Qt6Config.cmake')) {
        $Qt6Dir = $preferredQt
    } else {
        $qtCandidates = @(Get-ChildItem -LiteralPath $depsRoot -Directory | ForEach-Object {
            $candidate = Join-Path $_.FullName 'lib\cmake\Qt6'
            if (Test-Path -LiteralPath (Join-Path $candidate 'Qt6Config.cmake')) { $candidate }
        })
        if ($qtCandidates.Count -eq 1) { $Qt6Dir = $qtCandidates[0] }
        if ($qtCandidates.Count -gt 1) {
            throw 'Multiple Qt SDKs found. Use -Qt6Dir with the Qt6Config.cmake folder matching your OBS SDK.'
        }
    }
}
$cmakeArgs = @('-S', $root, '-B', (Join-Path $root 'build'), '-G', 'Visual Studio 17 2022', '-A', 'x64', "-Dlibobs_DIR=$LibobsDir", "-DCMAKE_PREFIX_PATH=$prefixPath")
if ($Qt6Dir) {
    if (!(Test-Path -LiteralPath (Join-Path $Qt6Dir 'Qt6Config.cmake'))) {
        throw "Qt6Config.cmake not found in $Qt6Dir"
    }
    $cmakeArgs += "-DQt6_DIR=$Qt6Dir"
    Write-Host "Qt6 SDK: $Qt6Dir"
}
cmake @cmakeArgs
if ($LASTEXITCODE -ne 0) { throw 'CMake configure failed' }
cmake --build (Join-Path $root 'build') --config $Configuration
if ($LASTEXITCODE -ne 0) { throw 'Build failed' }
$dll = Join-Path $root "build\$Configuration\obs-region-capture.dll"
if (!(Test-Path $dll)) { throw "DLL が見つかりません: $dll" }
Write-Host "Build completed: $dll" -ForegroundColor Green
