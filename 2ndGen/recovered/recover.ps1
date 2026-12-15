param(
    [string] $GhidraHome = 'C:\Users\Justin Davis\Desktop\Clean Desktop\Decompiled Reverse Engineering\ghidra_11.1.2_PUBLIC'
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$stock = Join-Path $root '升级固件\USBFIX_V0.4.6.bin'
$build = Join-Path $root 'build'
$payload = Join-Path $build 'USBFIX_V0.4.6-payload.bin'
$headless = Join-Path $GhidraHome 'support\analyzeHeadless.bat'
$project = Join-Path $build 'ghidra'
$expectedHash = 'EA1465B623BE5E1831F4957B96B317403850B6A27D6F250D7E91C597137E64E7'

if (-not (Test-Path -LiteralPath $headless)) { throw "Ghidra not found: $headless" }
if ((Get-FileHash -Algorithm SHA256 -LiteralPath $stock).Hash -ne $expectedHash) {
    throw 'The supplied BIN differs from the analyzed stock image'
}
New-Item -ItemType Directory -Force -Path $build, $project | Out-Null
$bytes = [System.IO.File]::ReadAllBytes($stock)
$image = New-Object byte[] ($bytes.Length - 16)
[Array]::Copy($bytes, $image, $image.Length)
[System.IO.File]::WriteAllBytes($payload, $image)

& $headless $project USBFIXv046 `
    -import $payload `
    -loader BinaryLoader `
    -loader-baseAddr 0x5000 `
    -processor 'ARM:LE:32:Cortex' `
    -scriptPath $PSScriptRoot `
    -preScript MarkVectors.py `
    -postScript RenameFunctions.py `
    -postScript ExportDecompiled.py (Join-Path $root 'recovered') `
    -analysisTimeoutPerFile 300 `
    -max-cpu 4 `
    -overwrite

if ($LASTEXITCODE -ne 0) { throw "Ghidra failed: $LASTEXITCODE" }
