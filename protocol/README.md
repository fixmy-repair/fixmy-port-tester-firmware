# Recovered serial frame

The bundled `mAi.exe` routine at `0x4A0B30` builds host frames. The firmware
routine at `0x1D094` reads the same field offsets, and `0x102EC` computes the
same payload XOR. The [codec](frame.py) implements only that proven framing.

| Offset | Size | Meaning | Evidence |
| --- | ---: | --- | --- |
| 0 | 1 | Frame marker `0xDA` in both directions | Host builder `0x4A1F40`; firmware responses `0x1D194`, `0x1D268` |
| 1 | 2 | Little-endian payload length | Host builder `0x4A0B30`; firmware parser `0x1D094` |
| 3 | 1 | Model | Firmware dispatcher `0x1248C` |
| 4 | 1 | Command | Firmware dispatcher `0x1248C` |
| 5 | 1 | Command argument 0, used as a flash block index for command 3 | Firmware dispatcher `0x1248C` |
| 6 | 1 | Command argument 1; exact use unresolved | Header read at firmware `0x1D094` |
| 7 | 1 | XOR of all payload bytes | Both encoder and parser |
| 8 | `length` | Payload | Both encoder and parser |

The desktop `0x4A23E0` routine sends model 4, command 8 with a four-byte
little-endian file size. For this repository's 180,424-byte image, its frame
is `da 04 00 04 08 00 00 0a c8 c0 02 00`.

The updater's `0x4A4630` path calls `0x4A23A0` to send a one-byte command 2
for the selected model. For model 4, the packet is
`da 01 00 04 02 00 00 00 00`. The application dispatcher at `0x1248C`
handles model 4/command 2 by writing a boot flag (flash helper `0x12928`
with value `0x11`), then calling `0x143A4` with address 0. That routine
disables active peripherals and branches through the bootloader vector table.
This is a state-changing command. On 2026-12-11 it was sent twice to the
connected device. Neither attempt produced a reply or an observed USB
reconnect. A later ping returned `UY`, which the host updater recognizes as
boot mode; the same COM18 port and information query work in both modes.
[`build_enter_boot_frame()`](transfer.py) constructs the command.
The replacement image installed during the first trial omitted this handler,
so a later stock-restore attempt remained in `OY` application mode and sent no
firmware blocks. The current offline source handles command 2 by checking the
boot vectors, saving ID 1 = `0x11`, and requesting a system reset. That path
has passed compiled-emulator checks but has not been installed or verified
against the live bootloader.

The updater routine at `0x4AA290` sends model 4, command 3 with a slice of
at most 1,024 bytes. Header offset 5 holds the zero-based block index,
truncated to one byte. The final block uses the remaining image length. This
image has 177 blocks, with 200 bytes in block 176. The
[transfer packet builder](transfer.py) reproduces these commands in memory.

The firmware's `0x1D194` response has the same header. It echoes model and
command, places the block index in offset 5 and `1` in offset 6, and sends
one payload byte: ASCII `Y` on successful flash verification or `N` on
failure. The size command also receives `Y` with index 0. The last block
handler in this application image calls a restart routine after replying,
even if verification failed. The desktop updater switches into a separate
bootloader before transfer, so its active flash handler may differ; that
bootloader is absent from the supplied `.bin`.

The application's own command-3 handler computes flash address
`block_index * 1024`, beginning at address 0. Sending the block stream there
could erase the bootloader. The live transfer was gated on the bootloader's
`UY` mode response and produced a working application USB identity; the exact
bootloader flash-write implementation has still not been read back.

The experimental [`flash_direct.py`](flash_direct.py) can send the observed
boot-entry, size, and block frames without the desktop updater. Its dry run
validates the image; `--write` requires a Tail identity reply, a `UY` boot-mode
ping, and a `Y` acknowledgement for the size and each data frame. It stops on
an unexpected or rejected reply. This is a live writer, not a flash readback
or restore tool. On 2026-12-11, the connected bootloader accepted the
183,164-byte prototype and acknowledged all 179 blocks. It then restarted the
replacement application, which returned `OY`, `YCS`/`Y10.0`, version
`0101043`, and the same chip ID as before the flash. The live preflash
identity was `Qianli`/`Q10.0`, consistent with a branded bootloader or
application variant. The physical display and measurement paths have not
yet been checked.

The [information query](query_info.py) sent the updater's model 1, command 4
request to the connected unit on 2026-12-10 and decoded its 92-byte reply.
The device emitted a text diagnostic before the binary frame. That live
response confirmed `Qianli`, `Tail`, `Q10.0`, and version `0101043`.

The application dispatcher also handles model 1, command 1 by returning the
two-byte payload `OY` with the original argument 0 echoed and argument 1 set
to zero. The reconstructed source now generates this reply. The original
handler additionally changes two RAM variables whose full purpose remains
unresolved. The live bootloader returned `UY` to the same ping before the
transfer, and the rebuilt application returned `OY` after it.

The [monitor capture](capture_monitor.py) sends model 4, command 5 with payload
zero to enable RAM-only telemetry, then sends payload one in a `finally` block
to disable it. Firmware `0x17AFC` emits eight-byte readings only while the
Supply Monitor screen is active. A six-second attempt while the current screen
was unknown yielded no frames. With the screen active, the device emitted 60
zero-valued frames in six seconds. After a USB load was connected, it emitted
61 frames in six seconds. A representative payload was
`00 00 06 cc 00 00 13 54`, which decodes to `0.1740 A` and `4.948 V`.
No update or flash command was sent.
The [USB smoke test](smoke_test_usb.py) combines the identity query, RAM-only
ping, and optional temporary monitor telemetry. It auto-detects the `2E88:4603`
CDC port and can compare a trial boot with a saved version and chip-ID hash.
Its optional expected voltage and current arguments compare median telemetry
against readings on the tester's screen, so a trial cannot pass the monitor
check merely by sending zero-valued frames.
On 2026-12-11, the original connected device passed the identity check and
its baseline was saved privately at `backups/live-identity-baseline.json`.
The eight-byte sample payload contains a big-endian unsigned current value
scaled by 10,000 followed by a big-endian unsigned bus-voltage value scaled by
1,000, as assembled at firmware `0x17AFC`.

The application dispatcher at `0x1248C` has no flash-read command: its only
model 4 commands are boot entry (`2`), flash block write (`3`), telemetry
toggle (`5`), and file size (`8`). The recovered host update path constructs
boot entry, size, and write-block frames; none of those functions request a
flash readback. This does not establish whether the missing bootloader has an
undocumented read command. The bootloader's readback and retry behavior
still need recovery. The packet builders have no firmware
write I/O and cannot flash a device by themselves.
