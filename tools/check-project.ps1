[CmdletBinding()]
param()

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path -Parent $PSScriptRoot

try {
    $requiredFiles = @(
        'VERSION', 'AGENTS.md', 'CODEX_Arbeitsanleitung.md', 'README.md',
        'Roadmap.md', 'timeline.md', '.gitignore', 'CMakeLists.txt',
        'CMakePresets.json', 'buildspec.json', 'THIRD_PARTY.md',
        'docs/ARBEITSWEISE.md', 'docs/ENTSCHEIDUNGEN.md',
        'docs/INSTALLATION.md', 'docs/BENUTZUNG.md', 'docs/BUILD.md',
        'docs/ARCHITEKTUR.md', 'docs/PRUEFPLAN.md',
        'src/core/README.md', 'src/obs/README.md',
        'src/platform/windows/README.md', 'src/ui/README.md',
        'cmake/README.md', 'data/README.md', 'tests/README.md', 'tools/README.md',
        'src/core/keycue.hpp', 'src/core/keycue.cpp', 'src/obs/module.cpp', 'src/obs/source.cpp',
        'src/platform/windows/input.hpp', 'src/platform/windows/input.cpp',
        'tests/core-tests.cpp', 'tests/windows-input-tests.cpp',
        'src/storage/catalog.cpp', 'src/obs/runtime.cpp', 'src/ui/catalog-dock.cpp',
        'src/ui/window-picker.cpp', 'tests/catalog-tests.cpp', 'tests/ui-tests.cpp',
        'tools/package-plugin.ps1', 'tools/restore-plugin.ps1',
        'tools/test-installation.ps1', 'tools/test-linux-core.ps1',
        'tools/linux-environment-probe.py', 'docs/LINUX.md',
        'src/ui/overlay-renderer.hpp', 'src/ui/overlay-renderer.cpp',
        'tests/overlay-renderer-tests.cpp', 'tests/branding-tests.cpp',
        'src/ui/branding.hpp', 'src/ui/branding.cpp', 'src/ui/keycue_branding.qrc',
        'images/keycue-logo.png', 'images/keycue-banner.png', 'images/README.md',
        '.github/workflows/windows-release.yml', 'docs/RELEASES.md',
        'tools/prepare-release.ps1', 'tools/verify-release.ps1', 'tools/test-release.ps1'
    )
    foreach ($relativePath in $requiredFiles) {
        if (-not (Test-Path -LiteralPath (Join-Path $repoRoot $relativePath) -PathType Leaf)) {
            throw "Missing required file: $relativePath"
        }
    }

    $version = (Get-Content -Raw -Encoding UTF8 -LiteralPath (Join-Path $repoRoot 'VERSION')).Trim()
    if ($version -notmatch '^(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)$') {
        throw 'VERSION must contain exactly one MAJOR.MINOR.PATCH version.'
    }
    foreach ($document in @('README.md', 'Roadmap.md', 'docs/PRUEFPLAN.md')) {
        $content = Get-Content -Raw -Encoding UTF8 -LiteralPath (Join-Path $repoRoot $document)
        if ($content -notmatch ('(?<![0-9.])' + [regex]::Escape($version) + '(?![0-9]|\.[0-9])')) {
            throw "Current version $version missing in $document"
        }
    }
    $timeline = Get-Content -Raw -Encoding UTF8 -LiteralPath (Join-Path $repoRoot 'timeline.md')
    $entries = [regex]::Matches($timeline, '(?m)^## ([0-9]+\.[0-9]+\.[0-9]+) ')
    if ($entries.Count -eq 0 -or $entries[0].Groups[1].Value -ne $version) {
        throw 'The first timeline entry must match VERSION.'
    }
    for ($index = 1; $index -lt $entries.Count; $index++) {
        if ([version]$entries[$index].Groups[1].Value -ge [version]$entries[$index - 1].Groups[1].Value) {
            throw 'Timeline versions must be unique and ordered newest first.'
        }
    }

    $buildspec = Get-Content -Raw -Encoding UTF8 -LiteralPath (Join-Path $repoRoot 'buildspec.json') | ConvertFrom-Json
    if ($buildspec.name -ne 'obs-keycue' -or $buildspec.PSObject.Properties['version']) {
        throw 'Buildspec must identify obs-keycue and must not duplicate VERSION.'
    }
    $null = Get-Content -Raw -Encoding UTF8 -LiteralPath (Join-Path $repoRoot 'CMakePresets.json') | ConvertFrom-Json

    $markdownFiles = Get-ChildItem -LiteralPath $repoRoot -Filter '*.md' -File
    foreach ($folder in @('docs', 'src', 'cmake', 'data', 'tests', 'tools', 'images')) {
        $markdownFiles += Get-ChildItem -LiteralPath (Join-Path $repoRoot $folder) -Filter '*.md' -Recurse -File
    }
    $linkCount = 0
    foreach ($file in $markdownFiles) {
        $content = Get-Content -Raw -Encoding UTF8 -LiteralPath $file.FullName
        foreach ($link in [regex]::Matches($content, '\]\(([^\s)]+)\)')) {
            $target = $link.Groups[1].Value
            if ($target -match '^[a-zA-Z][a-zA-Z0-9+.-]*:' -or $target.StartsWith('#')) {
                continue
            }
            $target = [uri]::UnescapeDataString(($target -split '#', 2)[0])
            if (-not (Test-Path -LiteralPath (Join-Path $file.DirectoryName $target))) {
                throw "Broken file link in $($file.Name): $target"
            }
            $linkCount++
        }
    }

    $scriptFiles = Get-ChildItem -LiteralPath $PSScriptRoot -Filter '*.ps1' -Recurse -File
    foreach ($scriptFile in $scriptFiles) {
        $tokens = $null
        $parseErrors = $null
        $null = [System.Management.Automation.Language.Parser]::ParseFile(
            $scriptFile.FullName, [ref]$tokens, [ref]$parseErrors)
        if ($parseErrors.Count -gt 0) {
            throw "PowerShell syntax error in $($scriptFile.Name): $($parseErrors[0].Message)"
        }
    }

    Write-Output "PASS: project structure, version $version, timeline order, $linkCount local file links and PowerShell syntax."
    Write-Output 'Not performed: CMake build, plugin installation, input tests or OBS recording.'
    exit 0
} catch {
    [Console]::Error.WriteLine($_.Exception.Message)
    exit 1
}
