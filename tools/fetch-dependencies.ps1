[CmdletBinding()]
param()

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path -Parent $PSScriptRoot
$dependencyRoot = Join-Path $repoRoot '.deps'
$null = New-Item -ItemType Directory -Force -Path $dependencyRoot
$spec = Get-Content -Raw -Encoding UTF8 -LiteralPath (Join-Path $repoRoot 'buildspec.json') | ConvertFrom-Json
foreach ($name in @('prebuilt', 'qt6', 'obs-studio')) {
    $dependency = $spec.dependencies.$name
    if ($name -eq 'obs-studio') {
        $file = "$($dependency.version).zip"
        $url = "$($dependency.baseUrl)/$file"
    } else {
        $prefix = if ($name -eq 'qt6') { 'windows-deps-qt6' } else { 'windows-deps' }
        $file = "$prefix-$($dependency.version)-x64.zip"
        $url = "$($dependency.baseUrl)/$($dependency.version)/$file"
    }
    $destination = Join-Path $dependencyRoot $file
    if (-not (Test-Path -LiteralPath $destination)) {
        Write-Output "Downloading $url"
        Invoke-WebRequest -UseBasicParsing -Uri $url -OutFile "$destination.tmp"
        if ((Get-FileHash -LiteralPath "$destination.tmp" -Algorithm SHA256).Hash -ne $dependency.hashes.'windows-x64') {
            throw "Dependency hash mismatch: $file. Temporary download retained for diagnosis; not used."
        }
        Move-Item -LiteralPath "$destination.tmp" -Destination $destination
    }
    if ((Get-FileHash -LiteralPath $destination -Algorithm SHA256).Hash -ne $dependency.hashes.'windows-x64') {
        throw "Cached dependency hash mismatch: $file"
    }
    Write-Output "Verified SHA256: $file"
}
