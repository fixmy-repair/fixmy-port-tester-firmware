# Byte-identical control build

`build.ps1` wraps the original firmware bytes in an ELF image at flash address
`0xE000` and extracts a `.bin`. The script verifies that its output has the same
SHA-256 as `resources/Tail-YCS.bin`.

This is a control for the build and flashing workflow. It **does not** recreate
the firmware logic as source code, and its `.bin` should behave like the supplied
vendor image only if the device model and bootloader are compatible. The
decompiled source remains in `recovered/`.
