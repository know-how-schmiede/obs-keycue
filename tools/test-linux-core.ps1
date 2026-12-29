[CmdletBinding()]
param([Parameter(Mandatory = $true)][string]$Distribution, [string]$Zig)
Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path -Parent $PSScriptRoot
if (-not $Zig) {
    $command = Get-Command zig -ErrorAction SilentlyContinue
    if ($command) { $Zig = $command.Source }
}
if (-not $Zig) {
    $package = Get-ChildItem -LiteralPath (Join-Path $env:LOCALAPPDATA 'Microsoft/WinGet/Packages') -Filter 'zig.zig_*' -Directory | Select-Object -First 1
    if ($package) { $Zig = Get-ChildItem -LiteralPath $package.FullName -Recurse -Filter zig.exe -File | Select-Object -First 1 -ExpandProperty FullName }
}
if (-not $Zig) { throw 'Existing Zig compiler required; supply -Zig.' }
$build = Join-Path $repoRoot 'build_linux'
$null = New-Item -ItemType Directory -Force -Path $build
$env:ZIG_GLOBAL_CACHE_DIR = Join-Path $build 'zig-cache'
$binary = Join-Path $build 'keycue-core-tests'
Push-Location $repoRoot
try {
    & $Zig c++ -target x86_64-linux-musl -std=c++17 -Wall -Wextra -Werror -O0 -Isrc tests/core-tests.cpp src/core/keycue.cpp -o $binary
    if ($LASTEXITCODE -ne 0) { throw 'Linux crossbuild failed.' }
    $linuxBinary = (& wsl --distribution $Distribution --exec wslpath -a $binary).Trim()
    if ($LASTEXITCODE -ne 0) { throw 'WSL binary path mapping failed.' }
    & wsl --distribution $Distribution --exec $linuxBinary
    if ($LASTEXITCODE -ne 0) { throw 'Linux core test execution failed.' }
    $linuxProbe = (& wsl --distribution $Distribution --exec wslpath -a (Join-Path $PSScriptRoot 'linux-environment-probe.py')).Trim()
    if ($LASTEXITCODE -ne 0) { throw 'WSL probe path mapping failed.' }
    & wsl --distribution $Distribution --exec python3 $linuxProbe
    if ($LASTEXITCODE -ne 0) { throw 'Linux capability probe failed.' }
} finally { Pop-Location }
