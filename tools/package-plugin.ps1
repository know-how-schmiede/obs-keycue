[CmdletBinding()]
param([string]$PackageRoot)
Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path -Parent $PSScriptRoot
if (-not $PackageRoot) { $PackageRoot = Join-Path $repoRoot 'dist/obs-keycue' }
$version = (Get-Content -Raw -Encoding UTF8 -LiteralPath (Join-Path $repoRoot 'VERSION')).Trim()
$build = Get-Content -Raw -Encoding UTF8 -LiteralPath (Join-Path $PackageRoot 'build-info.json') | ConvertFrom-Json
if ($build.version -ne $version -or $build.test_diagnostics) { throw 'Build a normal package matching VERSION first.' }
if ((Get-Item -LiteralPath (Join-Path $PackageRoot 'obs-keycue.dll')).VersionInfo.ProductVersion.Trim() -ne $version) { throw 'DLL version mismatch.' }
$archive = Join-Path $repoRoot "release/obs-keycue-$version-windows-x64.zip"
if (Test-Path -LiteralPath $archive) { throw 'Archive already exists; preserve it or choose a new version.' }
$stage = Join-Path $repoRoot ('release/staging-' + [guid]::NewGuid().ToString('N'))
$null = New-Item -ItemType Directory -Force -Path $stage
Copy-Item -LiteralPath $PackageRoot -Destination (Join-Path $stage 'obs-keycue') -Recurse
$null = New-Item -ItemType Directory -Path (Join-Path $stage 'docs')
$null = New-Item -ItemType Directory -Path (Join-Path $stage 'tools')
foreach ($name in Get-ChildItem -LiteralPath (Join-Path $repoRoot 'docs') -Filter '*.md' -File | Select-Object -ExpandProperty Name) {
    Copy-Item -LiteralPath (Join-Path $repoRoot "docs/$name") -Destination (Join-Path $stage 'docs')
}
foreach ($name in @('install-plugin.ps1','restore-plugin.ps1')) {
    Copy-Item -LiteralPath (Join-Path $repoRoot "tools/$name") -Destination (Join-Path $stage 'tools')
}
Copy-Item -LiteralPath (Join-Path $repoRoot 'README.md') -Destination $stage
Copy-Item -LiteralPath (Join-Path $repoRoot 'images') -Destination (Join-Path $stage 'images') -Recurse
Copy-Item -LiteralPath (Join-Path $repoRoot 'THIRD_PARTY.md') -Destination $stage
Copy-Item -LiteralPath (Join-Path $repoRoot 'timeline.md') -Destination $stage
Copy-Item -LiteralPath (Join-Path $repoRoot 'CODEX_Arbeitsanleitung.md') -Destination $stage
Copy-Item -LiteralPath (Join-Path $repoRoot 'Roadmap.md') -Destination $stage
Copy-Item -LiteralPath (Join-Path $repoRoot 'docs/ENTSCHEIDUNGEN.md') -Destination (Join-Path $stage 'docs')
$manifest = @()
foreach ($file in Get-ChildItem -LiteralPath $stage -Recurse -File) {
    $manifest += [ordered]@{file = $file.FullName.Substring($stage.Length + 1).Replace('\','/'); sha256 = (Get-FileHash -LiteralPath $file.FullName).Hash}
}
$manifest | ConvertTo-Json -Depth 4 | Set-Content -Encoding UTF8 -LiteralPath (Join-Path $stage 'SHA256SUMS.json')
Compress-Archive -Path (Join-Path $stage '*') -DestinationPath $archive -CompressionLevel Optimal
$checksum = (Get-FileHash -LiteralPath $archive).Hash.ToLowerInvariant() + '  ' + (Split-Path -Leaf $archive) + "`n"
[IO.File]::WriteAllText(($archive + '.sha256'), $checksum, [Text.Encoding]::ASCII)
Write-Output "Package: $archive"
Write-Output "Staging: $stage"
