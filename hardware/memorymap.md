# Firmware memory layout

The supplied `Tail-YCS.bin` is an **application image**, not a full flash dump.
All numbers below are evidence for reconstruction; they are not a flashing
recipe.

| Region or address | Value | Evidence |
| --- | ---: | --- |
| HC32F460KETA flash | `0x00000000`–`0x0007FFFF` (512 KiB) | HDSC device pack 1.0.11 |
| Original image load | `0x0000E000` | Vector targets in `Tail-YCS.bin` |
| Original image size | `0x0002C0C8` (180,424 bytes) | File size |
| Original image end | `0x0003A0C8` (exclusive) | Base + size |
| Pre-application flash absent from image | `0x00000000`–`0x0000DFFF` | App base and jump through vector at address 0 |
| Vector table | `0x0000E000`, 160 four-byte entries | 16 core vectors plus 144 IRQ slots; code begins at `0xE280` |
| Initial stack pointer | `0x1FFFE438` | First vector word |
| Reset routine | `0x0000E38C` | Second vector word (`0xE38D`, Thumb bit set) |
| HC32F460KETA SRAM | `0x1FFF8000`–`0x20026FFF` (188 KiB) | HDSC device pack 1.0.11 |

The reset routine at `0xE38C` enables SRAM and FPU access, calls HDSC
`SystemInit` at `0x1C8F0`, then enters the original C runtime at `0xE280`.
The matching HDSC `SystemInit` source sets `SCB->VTOR = VECT_TAB_OFFSET`.
The reconstructed build compiles it with `VECT_TAB_OFFSET=0xE000`.
An offline linkage prototype now places its 160-word vector table at
`0xE000`–`0xE27F` and uses the original `0x1FFFE438` stack pointer. Its
current binary is not a functional replacement.
The compiled reset path has been run offline through app entry: it copies
`.data`, clears BSS, enables FPU access, sets `VTOR` to `0xE000`, and links
the USB and timer IRQ slots to their handlers. This does not test the
bootloader's jump or the board peripherals.

The updater sends model 4/command 2 to set a boot flag and transfer control
through the vector table at address 0. Since that bootloader is missing from
the supplied image, its storage format, recovery path, and flash protections
are not yet known. The original application stack pointer is well below the
physical end of SRAM; using the full 188 KiB for a replacement app would need
separate validation.
