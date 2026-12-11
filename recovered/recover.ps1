param(
    [Parameter(Mandatory = $true)]
    [string] $GhidraHome,
    [string] $ProjectDirectory = (Join-Path $env:TEMP 'TailYCS-ghidra-project')
)

$ErrorActionPreference = 'Stop'
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$firmware = Join-Path (Split-Path -Parent $here) 'resources\Tail-YCS.bin'
$headless = Join-Path $GhidraHome 'support\analyzeHeadless.bat'
$expectedHash = '0901D3B9D4E3B1C183E06F95B6C55267B4867F0A1583114B585E64F3842C39A0'

if (-not (Test-Path -LiteralPath $headless)) {
    throw "Ghidra headless analyzer not found: $headless"
}
if ((Get-FileHash -Algorithm SHA256 -LiteralPath $firmware).Hash -ne $expectedHash) {
    throw 'The firmware hash differs from the image used for this recovery.'
}

New-Item -ItemType Directory -Force -Path $ProjectDirectory | Out-Null

& $headless $ProjectDirectory 'TailYCS' `
    -import $firmware `
    -loader BinaryLoader `
    -loader-baseAddr 0xe000 `
    -processor 'ARM:LE:32:Cortex' `
    -scriptPath $here `
    -preScript MarkVectors.py `
    -postScript RenameFunctions.py `
    -postScript ApplyVendorNames.py (Join-Path $here 'vendor_symbol_map.tsv') `
    -postScript ExportDecompiled.py $here `
    -analysisTimeoutPerFile 300 `
    -max-cpu 4 `
    -overwrite

if ($LASTEXITCODE -ne 0) {
    throw "Ghidra failed with exit code $LASTEXITCODE"
}
