[CmdletBinding()]
param([string]$Zig)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path -Parent $PSScriptRoot
if (-not $Zig) {
    $command = Get-Command zig -ErrorAction SilentlyContinue
    if ($command) { $Zig = $command.Source }
}
if (-not $Zig) {
    $packageRoot = Join-Path $env:LOCALAPPDATA 'Microsoft\WinGet\Packages'
    $package = Get-ChildItem -LiteralPath $packageRoot -Filter 'zig.zig_*' -Directory |
        Select-Object -First 1
    if ($package) {
        $binary = Get-ChildItem -LiteralPath $package.FullName -Recurse -Filter zig.exe -File |
            Select-Object -First 1
        if ($binary) { $Zig = $binary.FullName }
    }
}
if (-not $Zig -or -not (Test-Path -LiteralPath $Zig -PathType Leaf)) {
    throw 'Portable Zig C++ compiler not found. Pass -Zig with its executable path.'
}
$buildDirectory = Join-Path $repoRoot 'build_core'
$null = New-Item -ItemType Directory -Force -Path $buildDirectory
$env:ZIG_GLOBAL_CACHE_DIR = Join-Path $buildDirectory 'zig-cache'
$testExe = Join-Path $buildDirectory 'keycue-core-tests.exe'
Push-Location $repoRoot
try {
    & $Zig c++ -std=c++17 -Wall -Wextra -Werror -O0 -g -Isrc `
        tests/core-tests.cpp src/core/keycue.cpp -o $testExe
    if ($LASTEXITCODE -ne 0) { throw "Core compilation failed ($LASTEXITCODE)." }
    & $testExe
    if ($LASTEXITCODE -ne 0) { throw "Core tests failed ($LASTEXITCODE)." }
    $adapterTestExe = Join-Path $buildDirectory 'keycue-windows-input-tests.exe'
    & $Zig c++ -std=c++17 -Wall -Wextra -Werror -O0 -g -Isrc `
        tests/windows-input-tests.cpp src/platform/windows/input.cpp -luser32 -o $adapterTestExe
    if ($LASTEXITCODE -ne 0) { throw "Adapter compilation failed ($LASTEXITCODE)." }
    & $adapterTestExe
    if ($LASTEXITCODE -ne 0) { throw "Adapter tests failed ($LASTEXITCODE)." }
} finally {
    Pop-Location
}
