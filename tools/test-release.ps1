[CmdletBinding()]
param()

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem
$repoRoot = Split-Path -Parent $PSScriptRoot
$fixture = Join-Path $repoRoot ('.local/release-tests/' + [guid]::NewGuid().ToString('N'))
$null = New-Item -ItemType Directory -Force -Path (Join-Path $fixture 'tools')
foreach ($script in @('prepare-release.ps1', 'verify-release.ps1')) {
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot $script) -Destination (Join-Path $fixture 'tools')
}
$checks = 0
function Check([bool]$Condition, [string]$Message) {
    if (-not $Condition) { throw $Message }
    $script:checks++
}
function ExpectFailure([scriptblock]$Action, [string]$Expected) {
    $failed = $false
    try { $null = & $Action } catch {
        if ($_.Exception.Message -notmatch $Expected) { throw }
        $failed = $true
    }
    Check $failed "Expected rejection: $Expected"
}
function Put([string]$Relative, [string]$Value) {
    $path = Join-Path $fixture $Relative
    $null = New-Item -ItemType Directory -Force -Path (Split-Path -Parent $path)
    [IO.File]::WriteAllText($path, $Value, [Text.UTF8Encoding]::new($false))
}
Put '.gitignore' "release/`nstage/`n"
Put 'VERSION' "0.8.0`n"
$timeline = "# Timeline`n`n## 0.8.0 - test`n`nCurrent fixture notes.`n`n## 0.7.0 - old`n`nOLDER_SECTION_SENTINEL`n"
Put 'timeline.md' $timeline
& git -C $fixture init --quiet
if ($LASTEXITCODE -ne 0) { throw 'Fixture git init failed.' }
& git -C $fixture config core.autocrlf false
if ($LASTEXITCODE -ne 0) { throw 'Fixture Git configuration failed.' }
& git -C $fixture add .
if ($LASTEXITCODE -ne 0) { throw 'Fixture git add failed.' }
& git -C $fixture -c user.name=KeyCueTests -c user.email=tests@example.invalid commit --quiet -m fixture
if ($LASTEXITCODE -ne 0) { throw 'Fixture git commit failed.' }
$commit = & git -C $fixture rev-parse HEAD
# Set identity per command without changing the user's Git configuration.
& git -C $fixture -c user.name=KeyCueTests -c user.email=tests@example.invalid tag -a v0.8.0 -m fixture
if ($LASTEXITCODE -ne 0) { throw 'Fixture git tag failed.' }
$prepare = Join-Path $fixture 'tools/prepare-release.ps1'
$verify = Join-Path $fixture 'tools/verify-release.ps1'
$info = & $prepare -Tag v0.8.0 -ValidateOnly
Check ($info.version -eq '0.8.0' -and $info.prerelease -and $info.commit -eq $commit) 'Version/tag metadata differs'
Check (-not (Test-Path -LiteralPath (Join-Path $fixture 'release'))) 'Validation created output'
ExpectFailure { & $prepare -Tag v0.7.0 -ValidateOnly } 'Tag must match VERSION'
ExpectFailure { & $prepare -Tag 'v0.8.0;echo bad' -ValidateOnly } 'Tag must match VERSION'

$build = [ordered]@{
    version = '0.8.0'; platform = 'windows-x64'; configuration = 'RelWithDebInfo'
    obs_sdk = '33.0.3'; qt = '6.11.1'; test_diagnostics = $false; source_commit_at_configure = $commit
}
foreach ($file in @('obs-keycue/obs-keycue.dll', 'obs-keycue/data/locale/de-DE.ini',
    'obs-keycue/data/locale/en-US.ini', 'obs-keycue/LICENSE', 'obs-keycue/THIRD_PARTY.md',
    'README.md', 'docs/INSTALLATION.md', 'docs/BENUTZUNG.md',
    'tools/install-plugin.ps1', 'tools/restore-plugin.ps1',
    'images/keycue-logo.png', 'images/keycue-banner.png')) {
    Put "stage/$file" 'test fixture, not a real plugin'
}
Put 'stage/obs-keycue/VERSION' '0.8.0'
Put 'stage/obs-keycue/build-info.json' ($build | ConvertTo-Json)
$stage = Join-Path $fixture 'stage'
$release = Join-Path $fixture 'release'
$archive = Join-Path $release 'obs-keycue-0.8.0-windows-x64.zip'
$null = New-Item -ItemType Directory -Path $release
function WriteChecksum {
    ((Get-FileHash -LiteralPath $archive).Hash.ToLowerInvariant() + '  ' + (Split-Path -Leaf $archive)) |
        Set-Content -Encoding ASCII -LiteralPath ($archive + '.sha256')
}
function WriteArchive([switch]$KeepManifest) {
    if (-not $KeepManifest) {
        $manifest = @()
        foreach ($file in Get-ChildItem -LiteralPath $stage -Recurse -File) {
            if ($file.Name -eq 'SHA256SUMS.json') { continue }
            $manifest += [ordered]@{
                file = $file.FullName.Substring($stage.Length + 1).Replace('\', '/')
                sha256 = (Get-FileHash -LiteralPath $file.FullName).Hash
            }
        }
        Put 'stage/SHA256SUMS.json' ($manifest | ConvertTo-Json)
    }
    if (Test-Path -LiteralPath $archive) { Remove-Item -LiteralPath $archive }
    [IO.Compression.ZipFile]::CreateFromDirectory($stage, $archive)
    WriteChecksum
}
WriteArchive
$verified = & $verify -Archive $archive -Version 0.8.0 -Commit $commit
Check ($verified.source_commit_at_configure -eq $commit) 'Valid fixture archive rejected'
$null = & $prepare -Tag v0.8.0
$notes = Get-Content -Raw -Encoding UTF8 -LiteralPath (Join-Path $release 'release-notes.md')
Check ($notes.Contains('Current fixture notes.') -and -not $notes.Contains('OLDER_SECTION_SENTINEL')) 'Notes include wrong timeline section'
Check ($notes.Contains('Vorabversion') -and $notes.Contains($commit)) 'Notes omit prerelease warning/source commit'
$saved = Get-Content -Raw -LiteralPath (Join-Path $release 'release-info.json') | ConvertFrom-Json
Check ($saved.prerelease -and $saved.tag -eq 'v0.8.0') 'Saved metadata differs'
ExpectFailure { & $verify -Archive $archive -Version 0.8.0 -Commit ('f' * 40) } 'metadata mismatch'

Set-Content -Encoding ASCII -LiteralPath ($archive + '.sha256') -Value (('0' * 64) + '  obs-keycue-0.8.0-windows-x64.zip')
ExpectFailure { & $verify -Archive $archive -Version 0.8.0 -Commit $commit } 'archive SHA256 mismatch'
WriteChecksum
Put 'stage/obs-keycue/LICENSE' 'changed bytes'
WriteArchive -KeepManifest
ExpectFailure { & $verify -Archive $archive -Version 0.8.0 -Commit $commit } 'manifest hash mismatch'
WriteArchive
Put 'stage/unlisted.txt' 'not in manifest'
WriteArchive -KeepManifest
ExpectFailure { & $verify -Archive $archive -Version 0.8.0 -Commit $commit } 'missing from the manifest'
Remove-Item -LiteralPath (Join-Path $stage 'unlisted.txt')
$build.test_diagnostics = $true
Put 'stage/obs-keycue/build-info.json' ($build | ConvertTo-Json)
WriteArchive
ExpectFailure { & $verify -Archive $archive -Version 0.8.0 -Commit $commit } 'diagnostic build'
$build.test_diagnostics = $false
Put 'stage/obs-keycue/build-info.json' ($build | ConvertTo-Json)
WriteArchive
foreach ($unsafeName in @('../outside.txt', '../outside/', '.local/catalog.json', 'readme.md')) {
    $zip = [IO.Compression.ZipFile]::Open($archive, [IO.Compression.ZipArchiveMode]::Update)
    try { $null = $zip.CreateEntry($unsafeName) } finally { $zip.Dispose() }
    WriteChecksum
    ExpectFailure { & $verify -Archive $archive -Version 0.8.0 -Commit $commit } 'Unsafe or duplicate'
    WriteArchive
}
Put 'uncommitted.txt' 'dirty fixture'
ExpectFailure { & $prepare -Tag v0.8.0 } 'clean, committed checkout'
Remove-Item -LiteralPath (Join-Path $fixture 'uncommitted.txt')
& git -C $fixture -c user.name=KeyCueTests -c user.email=tests@example.invalid commit --quiet --allow-empty -m next
if ($LASTEXITCODE -ne 0) { throw 'Fixture second commit failed.' }
ExpectFailure { & $prepare -Tag v0.8.0 -ValidateOnly } 'tag must exist and point to HEAD'
Put 'VERSION' '00.8.0'
ExpectFailure { & $prepare -ValidateOnly } 'canonical MAJOR.MINOR.PATCH'
Put 'VERSION' '0.8.0'
Put 'timeline.md' "# Timeline`n`n## 0.7.0 - test`nWrong version`n"
ExpectFailure { & $prepare -ValidateOnly } 'Timeline must start'
Put 'VERSION' '1.0.0'
Put 'timeline.md' "# Timeline`n`n## 1.0.0 - fixture only`nStable classification fixture`n"
$info = & $prepare -ValidateOnly
Check (-not $info.prerelease) 'Stable version classified as prerelease'
Write-Output "PASS: $checks release checks using isolated fixtures; no GitHub requests. Fixture: $fixture"
