[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)][string]$Archive,
    [Parameter(Mandatory = $true)][string]$Version,
    [Parameter(Mandatory = $true)][string]$Commit
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem
$Archive = (Resolve-Path -LiteralPath $Archive).Path
$checksum = (Get-Content -Raw -LiteralPath ($Archive + '.sha256')).Trim()
$expectedName = "obs-keycue-$Version-windows-x64.zip"
if ((Split-Path -Leaf $Archive) -cne $expectedName -or
    $checksum -notmatch ('^([0-9a-fA-F]{64})  ' + [regex]::Escape($expectedName) + '$')) {
    throw 'Invalid release filename or checksum format.'
}
$expectedHash = $Matches[1]
if ((Get-FileHash -LiteralPath $Archive -Algorithm SHA256).Hash -ne $expectedHash) {
    throw 'Release archive SHA256 mismatch.'
}
$zip = [IO.Compression.ZipFile]::OpenRead($Archive)
try {
    $entries = @{}
    foreach ($entry in $zip.Entries) {
        $name = $entry.FullName.Replace('\', '/')
        if ($name -match '(^/|:|(^|/)\.\.?(/|$)|(^|/)\.local(/|$))' -or $entries.ContainsKey($name)) {
            throw "Unsafe or duplicate archive path: $name"
        }
        if ($name.EndsWith('/')) { continue }
        $entries[$name] = $entry
    }
    function ReadEntry([string]$Name) {
        if (-not $entries.ContainsKey($Name)) { throw "Missing release file: $Name" }
        $reader = [IO.StreamReader]::new($entries[$Name].Open())
        try { return $reader.ReadToEnd() } finally { $reader.Dispose() }
    }
    $manifest = ConvertFrom-Json -InputObject (ReadEntry 'SHA256SUMS.json')
    $seen = @{}
    foreach ($item in $manifest) {
        $name = $item.file.Replace('\', '/')
        if ($name -eq 'SHA256SUMS.json' -or $seen.ContainsKey($name) -or
            -not $entries.ContainsKey($name) -or $item.sha256 -notmatch '^[0-9a-fA-F]{64}$') {
            throw "Invalid release manifest entry: $name"
        }
        $seen[$name] = $true
        $stream = $entries[$name].Open()
        $hasher = [Security.Cryptography.SHA256]::Create()
        try { $hash = [BitConverter]::ToString($hasher.ComputeHash($stream)).Replace('-', '') }
        finally { $stream.Dispose(); $hasher.Dispose() }
        if ($hash -ne $item.sha256) { throw "Release manifest hash mismatch: $name" }
    }
    if ($seen.Count -ne $entries.Count - 1) { throw 'Archive contains files missing from the manifest.' }
    foreach ($required in @('obs-keycue/obs-keycue.dll', 'obs-keycue/data/locale/de-DE.ini',
        'obs-keycue/data/locale/en-US.ini', 'obs-keycue/LICENSE', 'obs-keycue/THIRD_PARTY.md',
        'README.md', 'docs/INSTALLATION.md', 'docs/BENUTZUNG.md',
        'tools/install-plugin.ps1', 'tools/restore-plugin.ps1',
        'images/keycue-logo.png', 'images/keycue-banner.png')) {
        if (-not $entries.ContainsKey($required)) { throw "Missing release file: $required" }
    }
    if ((ReadEntry 'obs-keycue/VERSION').Trim() -cne $Version) { throw 'Packaged VERSION mismatch.' }
    $build = ReadEntry 'obs-keycue/build-info.json' | ConvertFrom-Json
    if ($build.version -cne $Version -or $build.source_commit_at_configure -cne $Commit -or
        $build.test_diagnostics -isnot [bool] -or $build.test_diagnostics -or
        $build.platform -ne 'windows-x64' -or $build.configuration -ne 'RelWithDebInfo') {
        throw 'Release build metadata mismatch or diagnostic build.'
    }
    return $build
} finally { $zip.Dispose() }
