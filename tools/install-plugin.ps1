[CmdletBinding(SupportsShouldProcess = $true)]
param(
    [string]$PackageRoot,
    [string]$Destination,
    [switch]$Apply
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path -Parent $PSScriptRoot
if (-not $PackageRoot) {
    $PackageRoot = Join-Path $repoRoot 'obs-keycue'
    if (-not (Test-Path -LiteralPath $PackageRoot)) { $PackageRoot = Join-Path $repoRoot 'dist/obs-keycue' }
}
if (-not $Destination) {
    if (-not (Test-Path -LiteralPath (Join-Path $repoRoot '.local/config.json'))) {
        throw 'Specify -Destination with the complete obs-keycue plugin folder. See docs/INSTALLATION.md.'
    }
    $config = Get-Content -Raw -Encoding UTF8 -LiteralPath (Join-Path $repoRoot '.local/config.json') | ConvertFrom-Json
    $Destination = $config.pluginDirectory
}
$PackageRoot = [System.IO.Path]::GetFullPath($PackageRoot).TrimEnd('\', '/')
$Destination = [System.IO.Path]::GetFullPath($Destination).TrimEnd('\', '/')
if ((Split-Path -Leaf $Destination) -ne 'obs-keycue' -or $Destination -eq $PackageRoot) {
    throw 'Destination must be a separate obs-keycue plugin directory.'
}
if ($Destination.StartsWith($PackageRoot + '\', [System.StringComparison]::OrdinalIgnoreCase) -or
    $PackageRoot.StartsWith($Destination + '\', [System.StringComparison]::OrdinalIgnoreCase)) {
    throw 'Package and destination directories must not overlap.'
}
$versionFile = Join-Path $PackageRoot 'VERSION'
$dllFile = Join-Path $PackageRoot 'obs-keycue.dll'
foreach ($required in @($versionFile, $dllFile, (Join-Path $PackageRoot 'data/locale/de-DE.ini'))) {
    if (-not (Test-Path -LiteralPath $required -PathType Leaf)) { throw "Incomplete package: $required" }
}
$version = (Get-Content -Raw -Encoding UTF8 -LiteralPath $versionFile).Trim()
if ($version -notmatch '^\d+\.\d+\.\d+$') { throw 'Invalid package VERSION.' }
$binaryVersion = (Get-Item -LiteralPath $dllFile).VersionInfo.ProductVersion
if ($binaryVersion.Trim() -ne $version) { throw "Binary/package version mismatch: $binaryVersion / $version" }
$buildFile = Join-Path $PackageRoot 'build-info.json'
if (Test-Path -LiteralPath $buildFile) {
    $build = Get-Content -Raw -Encoding UTF8 -LiteralPath $buildFile | ConvertFrom-Json
    if ($build.version -ne $version) { throw 'Build metadata/version mismatch.' }
    if ($build.test_diagnostics -and -not $Destination.StartsWith((Join-Path $repoRoot '.local') + '\', [System.StringComparison]::OrdinalIgnoreCase)) {
        throw 'Diagnostic builds are limited to the local test installation.'
    }
}
$files = @(Get-ChildItem -LiteralPath $PackageRoot -Recurse -File)
foreach ($file in $files) {
    if (($file.Attributes -band [System.IO.FileAttributes]::ReparsePoint) -ne 0) {
        throw "Package contains a reparse point: $($file.FullName)"
    }
}
foreach ($directory in @(Get-Item -LiteralPath $PackageRoot) + @(Get-ChildItem -LiteralPath $PackageRoot -Recurse -Directory)) {
    if (($directory.Attributes -band [System.IO.FileAttributes]::ReparsePoint) -ne 0) { throw 'Package crosses a reparse point.' }
}
$ancestor = $Destination
while ($ancestor) {
    if (Test-Path -LiteralPath $ancestor) {
        if (((Get-Item -LiteralPath $ancestor -Force).Attributes -band [System.IO.FileAttributes]::ReparsePoint) -ne 0) {
            throw "Destination crosses a reparse point: $ancestor"
        }
    }
    $ancestor = Split-Path -Parent $ancestor
}
foreach ($file in $files) {
    $relative = $file.FullName.Substring($PackageRoot.Length + 1)
    $ancestor = Join-Path $Destination $relative
    while ($ancestor -and $ancestor.StartsWith($Destination, [StringComparison]::OrdinalIgnoreCase)) {
        if ((Test-Path -LiteralPath $ancestor) -and
            (((Get-Item -LiteralPath $ancestor -Force).Attributes -band [IO.FileAttributes]::ReparsePoint) -ne 0)) {
            throw "Target file crosses a reparse point: $ancestor"
        }
        $ancestor = Split-Path -Parent $ancestor
    }
}
Write-Output "Source:      $PackageRoot"
Write-Output "Destination: $Destination"
Write-Output "Version:     $version"
Write-Output "Files:       $($files.Count)"
if (-not $Apply) {
    Write-Output 'Preview only. No target files or directories changed. Use -Apply to install.'
    exit 0
}
$loadedAtTarget = @()
foreach ($obsProcess in @(Get-Process -Name obs64 -ErrorAction SilentlyContinue)) {
    foreach ($module in $obsProcess.Modules) {
        if ($module.FileName.StartsWith($Destination + [System.IO.Path]::DirectorySeparatorChar, [System.StringComparison]::OrdinalIgnoreCase)) {
            $loadedAtTarget += $obsProcess.Id
        }
    }
}
if ($loadedAtTarget.Count -gt 0) { throw "OBS still has this plugin loaded (PID: $($loadedAtTarget -join ', ')). Close that instance first." }
if (-not $PSCmdlet.ShouldProcess($Destination, "Install KeyCue OBS $version")) { exit 0 }
$stamp = (Get-Date -Format 'yyyyMMdd-HHmmss') + '-' + [guid]::NewGuid().ToString('N').Substring(0, 8)
$backupRoot = Join-Path $repoRoot ".local/install-backups/$stamp"
$null = New-Item -ItemType Directory -Force -Path $backupRoot
$receipt = @()
foreach ($file in $files) {
    $relative = $file.FullName.Substring($PackageRoot.Length + 1)
    $target = [System.IO.Path]::GetFullPath((Join-Path $Destination $relative))
    if (-not $target.StartsWith($Destination + [System.IO.Path]::DirectorySeparatorChar, [System.StringComparison]::OrdinalIgnoreCase)) {
        throw 'Package target escapes the plugin directory.'
    }
    $existed = Test-Path -LiteralPath $target -PathType Leaf
    $previousHash = $null
    if ($existed) {
        $previousHash = (Get-FileHash -LiteralPath $target).Hash
        $backup = Join-Path $backupRoot $relative
        $null = New-Item -ItemType Directory -Force -Path (Split-Path -Parent $backup)
        Copy-Item -LiteralPath $target -Destination $backup
    }
    $null = New-Item -ItemType Directory -Force -Path (Split-Path -Parent $target)
    Copy-Item -LiteralPath $file.FullName -Destination $target -Force
    if ((Get-FileHash -LiteralPath $file.FullName).Hash -ne (Get-FileHash -LiteralPath $target).Hash) {
        throw "Copy verification failed: $relative"
    }
    $receipt += [ordered]@{file = $relative; replaced = $existed; previous_sha256 = $previousHash; sha256 = (Get-FileHash -LiteralPath $target).Hash}
}
$record = [ordered]@{receipt_schema = 1; version = $version; destination = $Destination; installedAt = (Get-Date).ToString('o'); files = $receipt}
$record | ConvertTo-Json -Depth 6 | Set-Content -Encoding UTF8 -LiteralPath (Join-Path $backupRoot 'receipt.json')
Write-Output "Installed and verified $version. Previous files/receipt: $backupRoot"
Write-Output 'Unrelated target files were preserved.'
