# USB CDC reconstruction notes

The supplied image is a Cortex-M4 application at flash address `0xE000`.
Addresses below refer to that loaded image. These observations come from
`recovered/Tail-YCS.decompiled.c` and `resources/Tail-YCS.bin`; the vendor
implementation comes from the official HC32F460 DDL 3.2.0 package recorded in
`firmware/vendor/README.md`.

| Original address | Role | Evidence |
| --- | --- | --- |
| `0x1D744` | Application startup and main loop | Calls USB initialization and then polls the receive parser. |
| `0x10490` | Main clock setup | Matches HDSC DDL 3.2.0 `BSP_CLK_Init`: 200 MHz PLL, PH0/PH1 crystal, bus dividers, memory wait cycles. |
| `0x1D96E` | Tail USB board initialization | PA11/PA12 analog USB data, PA9 USB VBUS function 10, USBFS clock gate. |
| `0x1D9C4` | USB interrupt registration | USBFS global source `0x113`, NVIC IRQ 30, priority 15. |
| `0x1E128` | Vendor `usb_dev_init` | Same initialization sequence as DDL 3.2.0 device core. |
| `0x1DEF8` | CDC OUT callback | Moves received bytes into the application's ring queue and rearms endpoint `0x01`. |
| `0x1031C` | Application receive parser | Scans `0xDA` marker, two-byte payload length, five header bytes, and payload; rejects lengths over `0x500`. |
| `0x15194` | Frame handler | Validates XOR check byte and calls the command dispatcher. |
| `0x1248C` | Command dispatcher | Implements information query and firmware update commands. |
| `0x1F1FC` | CDC transmit producer | Appends bytes to a 2048-byte TX ring. |
| `0x1D844` | CDC transmit service | Sends at most 63 bytes on endpoint `0x82` from the TX ring. |

The original CDC OUT ring is 924 bytes, smaller than the accepted maximum
frame of 1288 bytes (`0x500` payload plus eight-byte header). The replacement
uses a 2048-byte ring to hold at least one full frame. Its compiled ring and
parser pass an offline maximum-frame and malformed-frame recovery check at
`firmware/test_usb_receive.py`; USB timing on the board remains untested.
Original `0x1031C` repeatedly removes queued bytes until the queue is empty,
dispatching complete frames inside that loop. The replacement's receive loop
drains its queue in the same main-loop pass.
The compiled transmit callbacks pass an offline 100-byte reply check at
`firmware/test_usb_transmit.py`: the vendor CDC service emits 63 bytes on
endpoint `0x82`, then its IN-complete callback emits the remaining 37 bytes.
The test also reproduces the callback leaving its read pointer at `2048`
after a packet ends exactly at the ring boundary. The replacement producer
normalizes that temporary value to zero when checking free space, so it
cannot overwrite a queued response before the next USB service tick. These
checks cover the queue and packet split, not enumeration or electrical
behavior on the device.

## Application command coverage

| Model / command | Original behavior at `0x1248C` | Reconstruction status |
| --- | --- | --- |
| 1 / 1 | Replies `OY`, clears the mode-switch tick counter, and adds 50 to a second RAM counter | Reply and mode counter reset implemented; second counter's consumer remains unidentified |
| 1 / 4 | Replies with 92-byte identity | Implemented; offline build and live original reply checked |
| 4 / 2 | Writes boot flag and jumps to address-zero vector | Pure callback handler reconstructed offline; not connected to trial app |
| 4 / 3 | Erases/programs a flash block and replies `Y`/`N` | Pure callback handler reconstructed offline; no device flash backend |
| 4 / 5 | Enables or disables monitor telemetry in RAM | Implemented; live original frames decoded |
| 4 / 8 | Records file size and acknowledges update | Pure callback handler reconstructed offline; not connected to trial app |

The dispatcher has no other model/command branches in the supplied
application. The missing bootloader can have a different command set.
[`ycs_update_protocol.c`](../firmware/src/ycs_update_protocol.c) now models the
application's boot flag value, 1024-byte block addressing, 8 KiB sector erase
boundary, 50 ms delay, readback comparison, and last-block restart through
injected callbacks. `python firmware/test_update_protocol.py` executes its
compiled Thumb code with synthetic flash and compares 18 acknowledgement
frames with the original Thumb sender. No callback adapter is wired into the
trial firmware, so the model-4 flash commands remain inactive there.
`python recovered/compare_update_dispatch.py` additionally executes the
original `0x1248C` dispatcher with emulated flash. Seven file-size boundaries
(including 0, 1024, 1025, 8192, and 8193 bytes) produce the reconstructed
ceil(size/1024) count. Blocks 0, 1, 7, and 8 confirm the original erase,
program, 50 ms delay, readback, ACK, and final-block restart order. A corrupted
final-block readback still produces `N` and requests a restart. The source
module deliberately rejects malformed or missing payloads and a failed read
callback instead of reproducing the original's unchecked accesses.
The ping handler writes zero to `0x1FFF8528+0x14`; the Supply Monitor routine
at `0x13404` checks that counter for switching PC10–PC12. Its measurement
counter at `+0x20` is separate, so ping postpones a mode switch without
postponing a measurement. The prototype now follows both counters. The ping
also increments RAM address `0x1FFF8284` by 50, starting from 100 in the
initialized RAM image. That exact address appears as a literal only at
`0x126E4` in the ping dispatcher. This rules out another direct literal
reference but does not exclude an indirect or base-relative consumer; its
effect remains unknown.
An offline execution check, `recovered/compare_monitor_telemetry.py`, runs the
original `0x17AFC` telemetry formatter and the linked replacement sender with
the same float32 bus and current values. Their eight-byte payloads agree for
six samples, including the live `000006cc00001354` capture. The replacement's
frame header and XOR are also checked. This is a byte-level conversion check;
it does not exercise the USB hardware.

The image contains `XHSC`, `Device of CDC`, `CDC Config`, `CDC Interface`,
and `00000000050C` at addresses `0x1E1BC`, `0x1E1DC`, `0x1E0D4`, `0x1E184`,
and `0x1E248`. The descriptor is part of the compressed initialization stream
near `0x39E17`; decoding it places the 18-byte runtime device descriptor at
`0x1FFF801C`. Its VID is `0x2E88`, PID is `0x4603`, and the complete descriptor
matches the official CDC example and the linked prototype byte for byte.
`firmware/test_usb_descriptor.py` compares the linked device, language, and
75-byte CDC configuration descriptors with `recovered/initialized_ram.bin`.
The original configuration descriptor starts at runtime RAM `0x1FFF8408`.
Its endpoints are IN `0x82`, OUT `0x01`, and command IN `0x85`,
matching the original callback code. It is strong evidence for using the
vendor USB middleware, but the example's UART bridge is not the Tail protocol.

A read-only model 1, command 4 query on the connected unit returned a 92-byte
payload. The live unit reports `Qianli` at offset `0x00` and `Q10.0` at
`0x30`; the supplied `Tail-YCS.bin` instead contains `YCS` and `Y10.0`.
Both use `Tail` at `0x18` (24 bytes), `0101043` at `0x38` (8 bytes), and
`0x40` (`24`, four bytes). The final 24 bytes vary with the unit and should be
generated from its hardware identifiers, rather than copied from this capture.
Image `0x13140` reads the three 32-bit EFM unique-ID registers through the
vendor `EFM_GetUID` routine, then image `0x1353A` formats their bytes in
big-endian order as uppercase hexadecimal. This is implemented in
`firmware/src/ycs_device_id.c`.

The command dispatcher at `0x1248C` has a firmware block handler (model 4,
command 3) that erases/programs flash starting at address zero. The supplied
application starts at `0xE000` and does not include the lower bootloader
region. Sending a block stream to the application handler could erase the
bootloader. On 2026-12-11, the live `UY` boot-mode ping was confirmed before
sending the prototype image. The bootloader acknowledged all 179 blocks, and
the replacement application returned `OY` with the original chip ID. The
bootloader remains unbacked-up, and the display, controls, and measurements
still need physical validation.
