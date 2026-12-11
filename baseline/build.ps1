param(
    [string] $ToolchainDirectory = 'C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin'
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
$out = Join-Path $root 'build\baseline'
$as = Join-Path $ToolchainDirectory 'arm-none-eabi-as.exe'
$ld = Join-Path $ToolchainDirectory 'arm-none-eabi-ld.exe'
$objcopy = Join-Path $ToolchainDirectory 'arm-none-eabi-objcopy.exe'
$expectedHash = '0901D3B9D4E3B1C183E06F95B6C55267B4867F0A1583114B585E64F3842C39A0'

New-Item -ItemType Directory -Force -Path $out | Out-Null
Push-Location $root
try {
    & $as -mcpu=cortex-m4 -mthumb -o (Join-Path $out 'firmware.o') 'baseline\firmware.S'
    if ($LASTEXITCODE -ne 0) { throw 'Assembler failed' }
    & $ld -T 'baseline\linker.ld' -o (Join-Path $out 'baseline.elf') (Join-Path $out 'firmware.o')
    if ($LASTEXITCODE -ne 0) { throw 'Linker failed' }
    & $objcopy -O binary (Join-Path $out 'baseline.elf') (Join-Path $out 'baseline.bin')
    if ($LASTEXITCODE -ne 0) { throw 'Objcopy failed' }
} finally {
    Pop-Location
}

$actualHash = (Get-FileHash -Algorithm SHA256 -LiteralPath (Join-Path $out 'baseline.bin')).Hash
if ($actualHash -ne $expectedHash) {
    throw "Baseline differs from vendor image: $actualHash"
}
Write-Output "Byte-identical baseline built: $(Join-Path $out 'baseline.bin')"
