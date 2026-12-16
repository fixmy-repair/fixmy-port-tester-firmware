#!/usr/bin/env bash
# Linux mirror of build.ps1 + link_prototype.ps1 (default prototype target).
# Reproduces the Windows build on arm-none-eabi-gcc; -Werror is relaxed to
# warnings because the vendor host compiler is GCC 10 while newer GCC emits
# additional diagnostics for the HDSC DDL (code generation is unaffected).
# Usage: ./build_linux.sh   (from anywhere; paths are script-relative)
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
out="$root/../build/firmware"
CC="${ARM_NONE_EABI_GCC:-arm-none-eabi-gcc}"
OBJCOPY="${ARM_NONE_EABI_OBJCOPY:-arm-none-eabi-objcopy}"
OBJDUMP="${ARM_NONE_EABI_OBJDUMP:-arm-none-eabi-objdump}"
mkdir -p "$out"
rm -f "$out"/*.o "$out"/prototype.elf "$out"/prototype.bin

INCS=(
  -I"$root/include"
  -I"$root/vendor/HDSC/Device/Include"
  -I"$root/vendor/CMSIS/Core/Include"
  -I"$root/vendor/HDSC/hc32_ddl_soc"
  -I"$root/vendor/HDSC/hc32_ll_driver/inc"
  -I"$root/vendor/HDSC/usb_device_lib"
  -I"$root/vendor/HDSC/usb_device_lib/device_core"
  -I"$root/vendor/HDSC/usb_device_lib/device_class/single_cdc"
  -I"$root/reference/hc32_usb_dev_cdc"
)
CFLAGS=(
  -std=c11 -Wall -Wextra -Wno-error -Wno-unused-parameter -Os
  -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
  -ffreestanding -ffunction-sections -fdata-sections
  -DHC32F460 -DYCS_ALLOW_PREF_FLASH_WRITES=0 -DYCS_FAST_SCAN_TIMING=1
)

sources=()
for f in "$root"/src/*.c; do
  case "$(basename "$f")" in usb_probe_main.c) continue ;; esac
  sources+=("$f")
done
sources+=("$root/vendor/HDSC/Device/Source/system_hc32f460.c"
          "$root/vendor/HDSC/hc32_ll_driver/src/hc32_ll.c")
for m in adc aos clk dma efm fcg gpio i2c interrupts ots pwc spi sram tmra usb utility; do
  sources+=("$root/vendor/HDSC/hc32_ll_driver/src/hc32_ll_$m.c")
done
for f in "$root"/vendor/HDSC/usb_device_lib/device_core/*.c \
         "$root/vendor/HDSC/usb_device_lib/device_class/single_cdc/usb_dev_cdc_class.c" \
         "$root/reference/hc32_usb_dev_cdc/usb_dev_desc.c" \
         "$root/reference/hc32_usb_dev_cdc/usb_dev_user.c"; do
  sources+=("$f")
done

for f in "${sources[@]}"; do
  name="$(basename "${f%.c}")"
  extra=()
  case "$name" in
    # build.ps1 compiles these two TUs with their own define sets.
    hc32_ll) extra=(-DUSE_DDL_DRIVER) ;;
    system_hc32f460) extra=(-DVECT_TAB_OFFSET=0xE000) ;;
  esac
  echo "CC $name"
  "$CC" "${CFLAGS[@]}" "${extra[@]}" "${INCS[@]}" -c "$f" -o "$out/$name.o"
done
echo "AS startup"
"$CC" -c -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard \
  "$root/src/startup.S" -o "$out/startup.o"

echo "LINK prototype"
"$CC" -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard \
  -nostdlib -Wl,--gc-sections -Wl,-Map="$out/prototype.map" \
  -T "$root/linker.ld" "$out"/*.o -lgcc -o "$out/prototype.elf"
"$OBJCOPY" -O binary "$out/prototype.elf" "$out/prototype.bin"
python3 "$root/verify_image.py" "$out/prototype.elf" "$out/prototype.bin" \
  --objdump "$OBJDUMP"
ls -la "$out/prototype.elf" "$out/prototype.bin"
