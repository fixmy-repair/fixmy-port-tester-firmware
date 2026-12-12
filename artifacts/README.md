# Hardware trial firmware build

`prototype-unverified.bin` is the offline-linked HC32F460 application image
starting at flash address `0xE000`. It contains the Type-C, HDMI, Lightning,
Supply Monitor, and Settings prototype. It is 183,164 bytes, SHA256
`57a0a9eeac7fdda7d38933d3bd6cdbf3a5354b5a5959a4da490177f6306ea04b`.

The image passes the repository's static image verifier and emulator checks.
It was installed on one Tail Plug on 2026-12-11; all 179 blocks were
acknowledged, and the new application passed USB identity and ping checks.
The user subsequently observed working pages, rotary navigation, and test
presentation on that device; measurement accuracy remains unverified. Its USB
loop does not support the YCS updater's boot-entry command, and the original
bootloader has not been backed up. See [firmware status](../firmware/README.md#ycs-usb-updater-status)
and [hardware recovery plan](../hardware/debug-and-recovery.md).

`next-trial-unverified.bin` is the newer 187,380-byte application build,
SHA256 `971155af7a87d7ad55f7e3b0aefb2dd5ea06b1bab8f85d244fc07a039d8cf3c7`.
It adds the USB boot-entry handler and a confirmed Settings → Update Mode
action, one-contact scan trigger, press-to-retest, HDMI colors based on Type-C
cutoffs, retained readings after unplug and page changes, and an experimental
faster scan profile. The offline build and targeted emulator checks pass. It
has **not** been installed or tested on hardware. Boot entry requires a working
bootloader below `0xE000`; the supplied BIN does not contain that bootloader.
Both USB and Settings boot entry write preference ID 1 = `0x11` before reset.
