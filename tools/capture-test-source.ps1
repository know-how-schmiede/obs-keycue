[CmdletBinding()]
param(
    [string]$SourceName = 'KeyCue Machbarkeit',
    [ValidatePattern('^[a-zA-Z0-9_-]+$')][string]$Name = 'overlay'
)
Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path -Parent $PSScriptRoot
$artifactRoot = Join-Path $repoRoot '.local/integration'
$null = New-Item -ItemType Directory -Force -Path $artifactRoot
$requestPath = Join-Path $artifactRoot "$Name-request.json"
$responsePath = Join-Path $artifactRoot "$Name-response.json"
@{type = 'GetSourceScreenshot'; data = @{sourceName = $SourceName; imageFormat = 'png'}} |
    ConvertTo-Json -Depth 4 | Set-Content -Encoding UTF8 -LiteralPath $requestPath
& (Join-Path $PSScriptRoot 'obs-request.ps1') -RequestFile $requestPath -OutputFile $responsePath
$response = Get-Content -Raw -Encoding UTF8 -LiteralPath $responsePath | ConvertFrom-Json
$imagePath = Join-Path $artifactRoot "$Name.png"
[System.IO.File]::WriteAllBytes($imagePath, [Convert]::FromBase64String(($response.imageData -split ',', 2)[1]))
Add-Type -AssemblyName System.Drawing
$bitmap = [System.Drawing.Bitmap]::new($imagePath)
try {
    $nontransparent = 0
    for ($y = 0; $y -lt $bitmap.Height; $y += 4) {
        for ($x = 0; $x -lt $bitmap.Width; $x += 4) {
            if ($bitmap.GetPixel($x, $y).A -gt 0) { $nontransparent++ }
        }
    }
    $result = [ordered]@{name = $Name; source = $SourceName; width = $bitmap.Width;
        height = $bitmap.Height; nontransparentSamples = $nontransparent;
        capturedAt = (Get-Date).ToString('o'); image = $imagePath}
    $result | ConvertTo-Json | Set-Content -Encoding UTF8 -LiteralPath (Join-Path $artifactRoot "$Name-result.json")
    $result | ConvertTo-Json -Compress
} finally { $bitmap.Dispose() }
