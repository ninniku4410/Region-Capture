param(
    [Parameter(Mandatory = $true)]
    [string] $LibobsDir,
    [ValidateSet('Release','Debug','RelWithDebInfo')]
    [string] $Configuration = 'Release'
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

cmake -S $root -B (Join-Path $root 'build') -G 'Visual Studio 17 2022' -A x64 "-Dlibobs_DIR=$LibobsDir" "-DCMAKE_PREFIX_PATH=$prefixPath"
if ($LASTEXITCODE -ne 0) { throw 'CMake configure failed' }
cmake --build (Join-Path $root 'build') --config $Configuration
if ($LASTEXITCODE -ne 0) { throw 'Build failed' }
$dll = Join-Path $root "build\$Configuration\obs-region-capture.dll"
if (!(Test-Path $dll)) { throw "DLL が見つかりません: $dll" }
Write-Host "Build completed: $dll" -ForegroundColor Green
