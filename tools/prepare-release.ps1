[CmdletBinding()]
param(
    [string]$Tag,
    [switch]$ValidateOnly
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path -Parent $PSScriptRoot
$version = (Get-Content -Raw -Encoding UTF8 -LiteralPath (Join-Path $repoRoot 'VERSION')).Trim()
if ($version -notmatch '^(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)$') {
    throw 'VERSION must contain exactly one canonical MAJOR.MINOR.PATCH version.'
}
$expectedTag = "v$version"
if ($Tag -and $Tag -cne $expectedTag) { throw "Tag must match VERSION exactly: $expectedTag" }
$commit = & git -C $repoRoot rev-parse --verify HEAD
if ($LASTEXITCODE -ne 0 -or $commit -notmatch '^[0-9a-f]{40}$') { throw 'Cannot determine source commit.' }
if ($Tag) {
    $tagCommit = & git -C $repoRoot rev-parse --verify "refs/tags/$Tag^{commit}"
    if ($LASTEXITCODE -ne 0 -or $tagCommit -ne $commit) { throw 'Release tag must exist and point to HEAD.' }
}
$timeline = Get-Content -Raw -Encoding UTF8 -LiteralPath (Join-Path $repoRoot 'timeline.md')
$sections = [regex]::Matches($timeline, '(?ms)^## (?<version>[0-9]+\.[0-9]+\.[0-9]+) [^\r\n]*\r?\n(?<body>.*?)(?=^## |\z)')
$matching = @($sections | Where-Object { $_.Groups['version'].Value -eq $version })
if ($matching.Count -ne 1 -or $sections[0].Groups['version'].Value -ne $version -or
    [string]::IsNullOrWhiteSpace($matching[0].Groups['body'].Value)) {
    throw 'Timeline must start with exactly one nonempty section for VERSION.'
}
$info = [ordered]@{
    version = $version
    tag = $expectedTag
    commit = $commit
    prerelease = ($version.Split('.')[0] -eq '0')
}
if ($ValidateOnly) { return [pscustomobject]$info }

$dirty = & git -C $repoRoot status --porcelain --untracked-files=normal
if ($LASTEXITCODE -ne 0 -or $dirty) { throw 'Prepare releases from a clean, committed checkout.' }
$releaseRoot = Join-Path $repoRoot 'release'
$archive = Join-Path $releaseRoot "obs-keycue-$version-windows-x64.zip"
$build = & (Join-Path $PSScriptRoot 'verify-release.ps1') -Archive $archive -Version $version -Commit $commit
$notice = if ($info.prerelease) {
    'Windows-x64-Vorabversion. Die physische Tastatur-/Layoutmatrix und der erweiterte OBS-Plugin-Mix sind noch nicht vollständig abgenommen. Keine stabile 1.0- oder Linux-Freigabe.'
} else {
    'Windows x64. Unterstützten Umfang und bekannte Einschränkungen vor der Installation in der beiliegenden Dokumentation prüfen.'
}
$notes = @"
# KeyCue OBS $version

$notice

Download: **obs-keycue-$version-windows-x64.zip** und die zugehörige **.zip.sha256**.
Das ZIP enthält Plugin, Ressourcen und deutsche Installations-/Benutzungsanleitung.
OBS vor einem Update beenden; Katalog sowie Profile/Szenensammlungen sichern.

Build: Windows x64, OBS-SDK $($build.obs_sdk), Qt $($build.qt), $($build.configuration).
Quellstand: ``$commit``. Testdiagnose ausgeschaltet.
Automatisierte Buildprüfungen ersetzen keine reale OBS-/Tastaturabnahme.

$($matching[0].Groups['body'].Value.Trim())
"@
$notes | Set-Content -Encoding UTF8 -LiteralPath (Join-Path $releaseRoot 'release-notes.md')
$info | ConvertTo-Json | Set-Content -Encoding UTF8 -LiteralPath (Join-Path $releaseRoot 'release-info.json')
Write-Output "Prepared $expectedTag from $commit; draft only, prerelease=$($info.prerelease)."
