[CmdletBinding()]
param([Parameter(Mandatory = $true)][string]$PreviousPackage)
Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path -Parent $PSScriptRoot
$testRoot = Join-Path $repoRoot ('.local/installation-tests/' + [guid]::NewGuid().ToString('N'))
$target = Join-Path $testRoot 'obs-keycue'
$package = Join-Path $repoRoot 'dist/obs-keycue'
$checks = 0
function Check([bool]$Condition, [string]$Message) {
    if (-not $Condition) { throw $Message }; $script:checks++
}
function InvokeProjectScript([string]$Name, [string[]]$Arguments, [bool]$ExpectedSuccess = $true) {
    $previousPreference = $ErrorActionPreference
    try {
        $ErrorActionPreference = 'Continue'
        $lines = & powershell -NoProfile -ExecutionPolicy RemoteSigned -File (Join-Path $PSScriptRoot $Name) @Arguments 2>&1
    } finally { $ErrorActionPreference = $previousPreference }
    if (($LASTEXITCODE -eq 0) -ne $ExpectedSuccess) { throw ($lines -join "`n") }
    return $lines
}
$null = InvokeProjectScript 'install-plugin.ps1' @('-PackageRoot',$package,'-Destination',$target)
Check (-not (Test-Path -LiteralPath $testRoot)) 'Preview created a directory'
$null = New-Item -ItemType Directory -Force -Path $testRoot
Copy-Item -LiteralPath $PreviousPackage -Destination $target -Recurse
Set-Content -Encoding UTF8 -LiteralPath (Join-Path $target 'unrelated.txt') -Value 'preserve'
$catalog = Join-Path $testRoot 'catalog.json'
Set-Content -Encoding UTF8 -LiteralPath $catalog -Value '{"example":"local catalog remains untouched"}'
$catalogHash = (Get-FileHash -LiteralPath $catalog).Hash
$oldHashes = @{}
foreach ($file in Get-ChildItem -LiteralPath $target -Recurse -File) { $oldHashes[$file.FullName.Substring($target.Length + 1)] = (Get-FileHash -LiteralPath $file.FullName).Hash }
$null = InvokeProjectScript 'install-plugin.ps1' @('-PackageRoot',$package,'-Destination',$target,'-Apply','-WhatIf')
foreach ($name in $oldHashes.Keys) { Check ((Get-FileHash -LiteralPath (Join-Path $target $name)).Hash -eq $oldHashes[$name]) 'WhatIf changed target' }
$before = @(Get-ChildItem -LiteralPath (Join-Path $repoRoot '.local/install-backups') -Directory | Select-Object -ExpandProperty FullName)
$null = InvokeProjectScript 'install-plugin.ps1' @('-PackageRoot',$package,'-Destination',$target,'-Apply')
$newBackups = @(Get-ChildItem -LiteralPath (Join-Path $repoRoot '.local/install-backups') -Directory | Where-Object { $_.FullName -notin $before })
Check ($newBackups.Count -eq 1) 'Expected one installation receipt'
$receipt = Join-Path $newBackups[0].FullName 'receipt.json'
foreach ($file in Get-ChildItem -LiteralPath $package -Recurse -File) {
    $name = $file.FullName.Substring($package.Length + 1)
    Check ((Get-FileHash -LiteralPath (Join-Path $target $name)).Hash -eq (Get-FileHash -LiteralPath $file.FullName).Hash) 'Installed hash mismatch'
}
$null = InvokeProjectScript 'restore-plugin.ps1' @('-Receipt',$receipt)
Check ((Get-Content -Raw -LiteralPath (Join-Path $target 'VERSION')).Trim() -eq (Get-Content -Raw -LiteralPath (Join-Path $package 'VERSION')).Trim()) 'Restore preview changed version'
$dll = Join-Path $target 'obs-keycue.dll'
$originalDll = [IO.File]::ReadAllBytes($dll)
[IO.File]::AppendAllText($dll,'changed')
$null = InvokeProjectScript 'restore-plugin.ps1' @('-Receipt',$receipt,'-Apply') $false
Check ((Get-Item -LiteralPath $dll).Length -gt $originalDll.Length) 'Modified file overwritten despite conflict'
[IO.File]::WriteAllBytes($dll,$originalDll)
$null = InvokeProjectScript 'restore-plugin.ps1' @('-Receipt',$receipt,'-Apply')
foreach ($name in $oldHashes.Keys) { Check ((Get-FileHash -LiteralPath (Join-Path $target $name)).Hash -eq $oldHashes[$name]) 'Restored bytes differ' }
Check ((Get-FileHash -LiteralPath $catalog).Hash -eq $catalogHash) 'Catalog changed'
if (-not (Test-Path -LiteralPath (Join-Path $PreviousPackage 'build-info.json'))) {
    Check (-not (Test-Path -LiteralPath (Join-Path $target 'build-info.json'))) 'Introduced build metadata not removed from target'
}
Write-Output "PASS: $checks installation/preview/rollback/conflict checks; owned test folder: $testRoot"
