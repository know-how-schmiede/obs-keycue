[CmdletBinding()]
param(
    [string]$Type = 'GetVersion',
    [string]$RequestFile,
    [string]$OutputFile
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path -Parent $PSScriptRoot
$connection = Get-Content -Raw -Encoding UTF8 (Join-Path $repoRoot '.local/obs-test-connection.json') | ConvertFrom-Json
$client = New-Object System.Net.WebSockets.ClientWebSocket
$cancel = New-Object System.Threading.CancellationTokenSource
$cancel.CancelAfter(15000)

function Send-Json($Value) {
    $bytes = [System.Text.Encoding]::UTF8.GetBytes(($Value | ConvertTo-Json -Depth 20 -Compress))
    $segment = [System.ArraySegment[byte]]::new($bytes)
    $null = $client.SendAsync($segment, [System.Net.WebSockets.WebSocketMessageType]::Text, $true, $cancel.Token).GetAwaiter().GetResult()
}

function Receive-Json {
    $buffer = New-Object byte[] 65536
    $stream = New-Object System.IO.MemoryStream
    try {
        do {
            $result = $client.ReceiveAsync([System.ArraySegment[byte]]::new($buffer), $cancel.Token).GetAwaiter().GetResult()
            if ($result.MessageType -eq [System.Net.WebSockets.WebSocketMessageType]::Close) { throw 'OBS connection closed.' }
            $stream.Write($buffer, 0, $result.Count)
            if ($stream.Length -gt 16777216) { throw 'OBS response too large.' }
        } while (-not $result.EndOfMessage)
        return [System.Text.Encoding]::UTF8.GetString($stream.ToArray()) | ConvertFrom-Json
    } finally { $stream.Dispose() }
}

function Hash-Base64([string]$Value) {
    $sha = [System.Security.Cryptography.SHA256]::Create()
    try { return [Convert]::ToBase64String($sha.ComputeHash([System.Text.Encoding]::UTF8.GetBytes($Value))) }
    finally { $sha.Dispose() }
}

try {
    $null = $client.ConnectAsync([uri]("ws://127.0.0.1:" + $connection.port), $cancel.Token).GetAwaiter().GetResult()
    $hello = Receive-Json
    $identity = @{rpcVersion = 1; eventSubscriptions = 0}
    if ($hello.d.PSObject.Properties['authentication']) {
        $secret = Hash-Base64 ($connection.password + $hello.d.authentication.salt)
        $identity.authentication = Hash-Base64 ($secret + $hello.d.authentication.challenge)
    }
    Send-Json @{op = 1; d = $identity}
    $identified = Receive-Json
    if ($identified.op -ne 2) { throw 'OBS identification failed.' }
    $requestData = @{}
    if ($RequestFile) {
        $request = Get-Content -Raw -Encoding UTF8 -LiteralPath $RequestFile | ConvertFrom-Json
        $Type = $request.type
        $requestData = $request.data
    }
    $id = [guid]::NewGuid().ToString()
    Send-Json @{op = 6; d = @{requestType = $Type; requestId = $id; requestData = $requestData}}
    do { $response = Receive-Json } while ($response.op -ne 7 -or $response.d.requestId -ne $id)
    if (-not $response.d.requestStatus.result) {
        $reason = [string]$response.d.requestStatus.code
        if ($response.d.requestStatus.PSObject.Properties['comment']) { $reason += ': ' + $response.d.requestStatus.comment }
        throw "OBS request failed: $Type - $reason"
    }
    $resultData = @{}
    if ($response.d.PSObject.Properties['responseData']) { $resultData = $response.d.responseData }
    $json = $resultData | ConvertTo-Json -Depth 30 -Compress
    if ($OutputFile) { [System.IO.File]::WriteAllText([System.IO.Path]::GetFullPath($OutputFile), $json, [System.Text.UTF8Encoding]::new($false)) }
    else { Write-Output $json }
} finally {
    if ($client.State -eq [System.Net.WebSockets.WebSocketState]::Open) {
        try { $null = $client.CloseAsync([System.Net.WebSockets.WebSocketCloseStatus]::NormalClosure, '', $cancel.Token).GetAwaiter().GetResult() }
        catch { $client.Abort() }
    }
    $client.Dispose()
    $cancel.Dispose()
}
