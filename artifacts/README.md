# Unverified firmware build

`prototype-unverified.bin` is the offline-linked HC32F460 application image
starting at flash address `0xE000`. It contains the Type-C, HDMI, Lightning,
Supply Monitor, and Settings prototype. It is 183,164 bytes, SHA256
`57a0a9eeac7fdda7d38933d3bd6cdbf3a5354b5a5959a4da490177f6306ea04b`.

The image passes the repository's static image verifier and emulator checks.
It has not been installed on a Tail Plug. Its USB loop does not support the
YCS updater's boot-entry command, and the original bootloader has not been
backed up. See [firmware status](../firmware/README.md#ycs-usb-updater-status)
and [hardware recovery plan](../hardware/debug-and-recovery.md).
