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

`next-trial-unverified.bin` is the newer 186,996-byte application build,
SHA256 `ff54e31860183f42119c645dd32b287f30bf53ab32bb8ef7decf2d2c7f1f9f60`.
It adds the USB boot-entry handler, one-contact scan trigger, explicit
press-to-retest, and HDMI colors based on Type-C voltage cutoffs. It passes the offline
build and targeted compiled-emulator checks. It has **not** been installed or
tested on hardware. Its USB boot-entry path writes preference ID 1 in the
bootloader region before resetting; verify a complete flash backup and
restore path before any device trial.
