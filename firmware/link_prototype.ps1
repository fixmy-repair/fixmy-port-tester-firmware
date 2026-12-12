param([switch]$UsbProbe, [switch]$AllowPrefFlashWrites, [switch]$StockScanTiming)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $MyInvocation.MyCommand.Path
$output = Join-Path $root '..\build\firmware'
$compiler = 'C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin\arm-none-eabi-gcc.exe'
$objcopy = 'C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin\arm-none-eabi-objcopy.exe'
$objdump = 'C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin\arm-none-eabi-objdump.exe'
$prefFlashDefine = if ($AllowPrefFlashWrites) { '-DYCS_ALLOW_PREF_FLASH_WRITES=1' } else { '-DYCS_ALLOW_PREF_FLASH_WRITES=0' }

& (Join-Path $root 'build.ps1') -AllowPrefFlashWrites:$AllowPrefFlashWrites -StockScanTiming:$StockScanTiming
if ($LASTEXITCODE -ne 0) { throw "Module build failed: $LASTEXITCODE" }

& $compiler -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard `
    -c (Join-Path $root 'src\startup.S') -o (Join-Path $output 'startup.o')
if ($LASTEXITCODE -ne 0) { throw "Startup assembly failed: $LASTEXITCODE" }

$entryName = if ($UsbProbe) { 'usb_probe_main' } else { 'prototype_main' }
$artifactName = if ($UsbProbe) { 'usb_probe' } elseif ($AllowPrefFlashWrites) {
    'prototype_prefwrite'
} else { 'prototype' }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb $prefFlashDefine `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
    -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
    -I (Join-Path $root 'vendor\HDSC\usb_device_lib') `
    -I (Join-Path $root 'vendor\HDSC\usb_device_lib\device_core') `
    -I (Join-Path $root 'vendor\HDSC\usb_device_lib\device_class\single_cdc') `
    -I (Join-Path $root 'reference\hc32_usb_dev_cdc') `
    -c (Join-Path $root "src\$entryName.c") -o (Join-Path $output "$entryName.o")
if ($LASTEXITCODE -ne 0) { throw "$entryName compilation failed: $LASTEXITCODE" }

$otherEntry = if ($UsbProbe) { 'prototype_main.o' } else { 'usb_probe_main.o' }
$objects = Get-ChildItem -LiteralPath $output -Filter '*.o' | Where-Object Name -ne $otherEntry | ForEach-Object FullName
$elf = Join-Path $output "$artifactName.elf"
$map = Join-Path $output "$artifactName.map"
& $compiler -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard `
    -nostdlib '-Wl,--gc-sections' "-Wl,-Map=$map" `
    -T (Join-Path $root 'linker.ld') $objects -lgcc -o $elf
if ($LASTEXITCODE -ne 0) { throw "Prototype linkage failed: $LASTEXITCODE" }

& $objcopy -O binary $elf (Join-Path $output "$artifactName.bin")
if ($LASTEXITCODE -ne 0) { throw "Prototype binary extraction failed: $LASTEXITCODE" }
& python (Join-Path $root 'verify_image.py') $elf (Join-Path $output "$artifactName.bin") --objdump $objdump
if ($LASTEXITCODE -ne 0) { throw "Image preflight failed: $LASTEXITCODE" }
Write-Output "Linked offline-only $artifactName at $elf"
