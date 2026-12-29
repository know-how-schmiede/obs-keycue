[CmdletBinding(SupportsShouldProcess = $true)]
param([Parameter(Mandatory = $true)][string]$Receipt, [switch]$Apply)
Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path -Parent $PSScriptRoot
$Receipt = [IO.Path]::GetFullPath($Receipt)
$backupRoot = Split-Path -Parent $Receipt
$record = Get-Content -Raw -Encoding UTF8 -LiteralPath $Receipt | ConvertFrom-Json
if ($record.receipt_schema -ne 1) { throw 'Unsupported installation receipt.' }
$destination = [IO.Path]::GetFullPath($record.destination).TrimEnd('\', '/')
if ((Split-Path -Leaf $destination) -ne 'obs-keycue') { throw 'Invalid plugin destination in receipt.' }
$operations = @()
foreach ($item in $record.files) {
    if ([IO.Path]::IsPathRooted($item.file)) { throw 'Absolute receipt path rejected.' }
    $target = [IO.Path]::GetFullPath((Join-Path $destination $item.file))
    $backup = [IO.Path]::GetFullPath((Join-Path $backupRoot $item.file))
    if (-not $target.StartsWith($destination + '\', [StringComparison]::OrdinalIgnoreCase) -or
        -not $backup.StartsWith($backupRoot + '\', [StringComparison]::OrdinalIgnoreCase)) { throw 'Receipt path escapes its folder.' }
    foreach ($path in @($target, $backup)) {
        $ancestor = $path
        while ($ancestor) {
            if ((Test-Path -LiteralPath $ancestor) -and
                (((Get-Item -LiteralPath $ancestor -Force).Attributes -band [IO.FileAttributes]::ReparsePoint) -ne 0)) { throw 'Reparse point rejected.' }
            $ancestor = Split-Path -Parent $ancestor
        }
    }
    if (-not (Test-Path -LiteralPath $target -PathType Leaf) -or (Get-FileHash -LiteralPath $target).Hash -ne $item.sha256) {
        throw "Installed file changed since this receipt; refusing to overwrite: $($item.file)"
    }
    if ($item.replaced -and (-not (Test-Path -LiteralPath $backup -PathType Leaf) -or
        (Get-FileHash -LiteralPath $backup).Hash -ne $item.previous_sha256)) { throw "Backup verification failed: $($item.file)" }
    $operations += [pscustomobject]@{item = $item; target = $target; backup = $backup}
}
Write-Output "Receipt:     $Receipt"
Write-Output "Destination: $destination"
Write-Output "Undo version: $($record.version); files: $($operations.Count)"
if (-not $Apply) { Write-Output 'Preview only. No target changed.'; exit 0 }
foreach ($process in @(Get-Process obs64 -ErrorAction SilentlyContinue)) {
    foreach ($module in $process.Modules) {
        if ($module.FileName.StartsWith($destination + '\', [StringComparison]::OrdinalIgnoreCase)) { throw "Close OBS PID $($process.Id) before restoring." }
    }
}
if (-not $PSCmdlet.ShouldProcess($destination, 'Restore previous KeyCue files')) { exit 0 }
$safetyRoot = [IO.Path]::GetFullPath((Join-Path $repoRoot ('.local/restore-backups/' + [guid]::NewGuid().ToString('N'))))
foreach ($operation in $operations) {
    $safety = [IO.Path]::GetFullPath((Join-Path $safetyRoot $operation.item.file))
    if (-not $safety.StartsWith($safetyRoot + '\', [StringComparison]::OrdinalIgnoreCase)) { throw 'Safety backup path escaped.' }
    $null = New-Item -ItemType Directory -Force -Path (Split-Path -Parent $safety)
    Copy-Item -LiteralPath $operation.target -Destination $safety
    if ($operation.item.replaced) {
        Copy-Item -LiteralPath $operation.backup -Destination $operation.target -Force
        if ((Get-FileHash -LiteralPath $operation.target).Hash -ne $operation.item.previous_sha256) { throw 'Restore hash mismatch.' }
    } else {
        # Move only the verified file introduced by this installation; retain it as a safety copy.
        Move-Item -LiteralPath $operation.target -Destination ($safety + '.introduced')
    }
}
Write-Output "Restored and verified. Safety copies: $safetyRoot"
Write-Output 'Unrelated files and OBS configuration/catalog were preserved.'
