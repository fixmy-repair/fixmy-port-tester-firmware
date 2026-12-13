param([switch]$AllowPrefFlashWrites, [switch]$StockScanTiming)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $MyInvocation.MyCommand.Path
$output = Join-Path $root '..\build\firmware'
$compiler = 'C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin\arm-none-eabi-gcc.exe'
$prefFlashDefine = if ($AllowPrefFlashWrites) { '-DYCS_ALLOW_PREF_FLASH_WRITES=1' } else { '-DYCS_ALLOW_PREF_FLASH_WRITES=0' }
$scanTimingDefine = if ($StockScanTiming) { '-DYCS_FAST_SCAN_TIMING=0' } else { '-DYCS_FAST_SCAN_TIMING=1' }
if (-not (Test-Path -LiteralPath $compiler)) { throw "Compiler not found: $compiler" }
New-Item -ItemType Directory -Force -Path $output | Out-Null
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections `
    -I (Join-Path $root 'include') `
    -I (Join-Path $root 'vendor\HDSC\Device\Include') `
    -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
    -c (Join-Path $root 'src\ycs_frame.c') `
    -o (Join-Path $output 'ycs_frame.o')
if ($LASTEXITCODE -ne 0) { throw "Frame module compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -fno-builtin-memset -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections `
    -c (Join-Path $root 'src\ycs_mem.c') `
    -o (Join-Path $output 'ycs_mem.o')
if ($LASTEXITCODE -ne 0) { throw "Freestanding memory module compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections `
    -I (Join-Path $root 'include') `
    -c (Join-Path $root 'src\ycs_stream.c') `
    -o (Join-Path $output 'ycs_stream.o')
if ($LASTEXITCODE -ne 0) { throw "Stream parser compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections `
    -I (Join-Path $root 'include') `
    -c (Join-Path $root 'src\ycs_command.c') `
    -o (Join-Path $output 'ycs_command.o')
if ($LASTEXITCODE -ne 0) { throw "Command module compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections `
    -I (Join-Path $root 'include') `
    -c (Join-Path $root 'src\ycs_update_protocol.c') `
    -o (Join-Path $output 'ycs_update_protocol.o')
if ($LASTEXITCODE -ne 0) { throw "Isolated update protocol compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
    -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
    -c (Join-Path $root 'src\ycs_device_id.c') `
    -o (Join-Path $output 'ycs_device_id.o')
if ($LASTEXITCODE -ne 0) { throw "Device ID module compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
    -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
    -c (Join-Path $root 'src\ycs_clock.c') `
    -o (Join-Path $output 'ycs_clock.o')
if ($LASTEXITCODE -ne 0) { throw "Clock module compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
    -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
    -c (Join-Path $root 'src\ycs_signal_select.c') `
    -o (Join-Path $output 'ycs_signal_select.o')
if ($LASTEXITCODE -ne 0) { throw "Signal selector compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
    -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
    -c (Join-Path $root 'src\ycs_adc.c') `
    -o (Join-Path $output 'ycs_adc.o')
if ($LASTEXITCODE -ne 0) { throw "ADC module compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
    -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
    -c (Join-Path $root 'src\ycs_buttons.c') `
    -o (Join-Path $output 'ycs_buttons.o')
if ($LASTEXITCODE -ne 0) { throw "Button module compilation failed: $LASTEXITCODE" }
foreach ($name in @('ycs_power', 'ycs_timer')) {
    & $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
        -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
        -I (Join-Path $root 'include') `
        -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
        -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
        -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
        -c (Join-Path $root "src\$name.c") `
        -o (Join-Path $output "$name.o")
    if ($LASTEXITCODE -ne 0) { throw "$name compilation failed: $LASTEXITCODE" }
}
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
    -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
    -c (Join-Path $root 'src\ycs_lcd.c') `
    -o (Join-Path $output 'ycs_lcd.o')
if ($LASTEXITCODE -ne 0) { throw "LCD module compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -c (Join-Path $root 'src\ycs_settings.c') `
    -o (Join-Path $output 'ycs_settings.o')
if ($LASTEXITCODE -ne 0) { throw "Settings menu compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 $prefFlashDefine `
    -I (Join-Path $root 'include') `
    -c (Join-Path $root 'src\ycs_prefs.c') `
    -o (Join-Path $output 'ycs_prefs.o')
if ($LASTEXITCODE -ne 0) { throw "Preference reader compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections `
    -I (Join-Path $root 'include') `
    -c (Join-Path $root 'src\ycs_prefs_log.c') `
    -o (Join-Path $output 'ycs_prefs_log.o')
if ($LASTEXITCODE -ne 0) { throw "Preference log planner compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections `
    -I (Join-Path $root 'include') `
    -c (Join-Path $root 'src\ycs_prefs_store.c') `
    -o (Join-Path $output 'ycs_prefs_store.o')
if ($LASTEXITCODE -ne 0) { throw "Preference store compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 $prefFlashDefine `
    -I (Join-Path $root 'include') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
    -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
    -c (Join-Path $root 'src\ycs_prefs_flash.c') `
    -o (Join-Path $output 'ycs_prefs_flash.o')
if ($LASTEXITCODE -ne 0) { throw "Preference flash adapter compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -c (Join-Path $root 'src\ycs_monitor.c') `
    -o (Join-Path $output 'ycs_monitor.o')
if ($LASTEXITCODE -ne 0) { throw "Supply monitor compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -c (Join-Path $root 'src\ycs_usb_monitor.c') `
    -o (Join-Path $output 'ycs_usb_monitor.o')
if ($LASTEXITCODE -ne 0) { throw "USB monitor compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -c (Join-Path $root 'src\ycs_connectors.c') `
    -o (Join-Path $output 'ycs_connectors.o')
if ($LASTEXITCODE -ne 0) { throw "Connector screen compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -c (Join-Path $root 'src\ycs_hdmi.c') `
    -o (Join-Path $output 'ycs_hdmi.o')
if ($LASTEXITCODE -ne 0) { throw "HDMI page compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 $scanTimingDefine `
    -I (Join-Path $root 'include') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
    -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
    -c (Join-Path $root 'src\ycs_connector_scan.c') `
    -o (Join-Path $output 'ycs_connector_scan.o')
if ($LASTEXITCODE -ne 0) { throw "Connector scan compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
    -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
    -c (Join-Path $root 'src\ycs_temperature.c') `
    -o (Join-Path $output 'ycs_temperature.o')
if ($LASTEXITCODE -ne 0) { throw "Temperature module compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
    -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
    -c (Join-Path $root 'src\ycs_battery.c') `
    -o (Join-Path $output 'ycs_battery.o')
if ($LASTEXITCODE -ne 0) { throw "Battery module compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -c (Join-Path $root 'src\ycs_menu.c') `
    -o (Join-Path $output 'ycs_menu.o')
if ($LASTEXITCODE -ne 0) { throw "Menu module compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
    -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
    -c (Join-Path $root 'src\ycs_lcd_bus.c') `
    -o (Join-Path $output 'ycs_lcd_bus.o')
if ($LASTEXITCODE -ne 0) { throw "LCD bus module compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
    -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
    -c (Join-Path $root 'src\ycs_i2c_bus.c') `
    -o (Join-Path $output 'ycs_i2c_bus.o')
if ($LASTEXITCODE -ne 0) { throw "I2C bus module compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
    -I (Join-Path $root 'include') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
    -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
    -c (Join-Path $root 'src\ycs_power_monitor.c') `
    -o (Join-Path $output 'ycs_power_monitor.o')
if ($LASTEXITCODE -ne 0) { throw "Power monitor compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DVECT_TAB_OFFSET=0xE000 `
    -I (Join-Path $root 'vendor\HDSC\Device\Include') `
    -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
    -c (Join-Path $root 'vendor\HDSC\Device\Source\system_hc32f460.c') `
    -o (Join-Path $output 'system_hc32f460.o')
if ($LASTEXITCODE -ne 0) { throw "HDSC system module compilation failed: $LASTEXITCODE" }
& $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
    -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 -DUSE_DDL_DRIVER `
    -I (Join-Path $root 'include') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
    -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
    -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
    -c (Join-Path $root 'vendor\HDSC\hc32_ll_driver\src\hc32_ll.c') `
    -o (Join-Path $output 'hc32_ll.o')
if ($LASTEXITCODE -ne 0) { throw "HDSC core module compilation failed: $LASTEXITCODE" }
$modules = @('adc','aos','clk','dma','efm','fcg','gpio','i2c','interrupts',
             'ots','pwc','spi','sram','tmra','usb','utility')
foreach ($module in $modules) {
    & $compiler -std=c11 -Wall -Wextra -Werror -Os -mcpu=cortex-m4 -mthumb `
        -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
        -I (Join-Path $root 'include') `
        -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
        -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
        -I (Join-Path $root 'vendor\HDSC\usb_device_lib') `
        -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
        -c (Join-Path $root "vendor\HDSC\hc32_ll_driver\src\hc32_ll_$module.c") `
        -o (Join-Path $output "hc32_ll_$module.o")
    if ($LASTEXITCODE -ne 0) { throw "HDSC $module module compilation failed: $LASTEXITCODE" }
}
$usbCore = Join-Path $root 'vendor\HDSC\usb_device_lib\device_core'
$usbClass = Join-Path $root 'vendor\HDSC\usb_device_lib\device_class\single_cdc'
$usbReference = Join-Path $root 'reference\hc32_usb_dev_cdc'
$usbSources = @((Join-Path $root 'src\ycs_usb_bsp.c'),
                (Join-Path $root 'src\ycs_usb_app.c'))
$usbSources += @(Get-ChildItem -LiteralPath $usbCore -Filter '*.c' | ForEach-Object FullName)
$usbSources += Join-Path $usbClass 'usb_dev_cdc_class.c'
$usbSources += Join-Path $usbReference 'usb_dev_desc.c'
$usbSources += Join-Path $usbReference 'usb_dev_user.c'
foreach ($source in $usbSources) {
    $name = [IO.Path]::GetFileNameWithoutExtension($source)
    & $compiler -std=c11 -Wall -Wextra -Werror -Wno-unused-parameter -Os -mcpu=cortex-m4 -mthumb `
        -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -ffunction-sections -fdata-sections -DHC32F460 `
        -I (Join-Path $root 'include') `
        -I (Join-Path $root 'vendor\HDSC\hc32_ddl_soc') `
        -I (Join-Path $root 'vendor\HDSC\hc32_ll_driver\inc') `
        -I (Join-Path $root 'vendor\CMSIS\Core\Include') `
        -I (Join-Path $root 'vendor\HDSC\usb_device_lib') `
        -I $usbCore -I $usbClass -I $usbReference `
        -c $source -o (Join-Path $output "$name.o")
    if ($LASTEXITCODE -ne 0) { throw "USB source $name compilation failed: $LASTEXITCODE" }
}
Write-Output "Built reconstructed modules, system, $($modules.Count) HDSC drivers, and $($usbSources.Count) USB middleware/example objects in $output"
