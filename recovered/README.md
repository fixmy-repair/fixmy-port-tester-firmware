# Tail-YCS firmware recovery

This directory contains **decompiled C pseudocode** recovered from
[`resources/Tail-YCS.bin`](../resources/Tail-YCS.bin). It is the closest
source-level representation recovered from this image so far, not the original
buildable source project.

## Recovered files

- [`Tail-YCS.decompiled.c`](Tail-YCS.decompiled.c): pseudocode for 565 functions.
- [`functions.tsv`](functions.tsv): 567 discovered function addresses and export status.
- The TMRA1 callback at `0x1CC40` was missed by that function export. Its
  Thumb instructions were traced separately to recover the inactivity timer;
  see [shutdown timer evidence](../hardware/shutdown-timer.md).
- [`undecompiled.s`](undecompiled.s): Thumb assembly for the two functions Ghidra
  could not decompile (`0x112ac` and `0x15258`).
- [`decompress_init.py`](decompress_init.py): reconstructs the reset routine's
  compressed SRAM initializer. It writes the exact 1,192-byte
  [`initialized_ram.bin`](initialized_ram.bin) and the two 34-entry
  [`state_dispatch.tsv`](state_dispatch.tsv) tables. The first four drawn
  states are splash, Type-C, Lightning, and Supply Monitor; state 4 begins
  Settings. The stored ID for index 25 is 24 in both tables, while dispatch
  indexes the arrays directly. This is an original image anomaly.
- [`type_c_pin_labels.tsv`](type_c_pin_labels.tsv): 24 ordered pin labels and
  their original flash string addresses, recovered through the compressed SRAM
  pointer table at `0x1FFF8288`. Run [`verify_pin_labels.py`](verify_pin_labels.py)
  to compare the ordered labels with the buildable renderer.
- [`MarkVectors.py`](MarkVectors.py), [`RenameFunctions.py`](RenameFunctions.py),
  [`ApplyVendorNames.py`](ApplyVendorNames.py), and
  [`ExportDecompiled.py`](ExportDecompiled.py): Ghidra analysis and export
  scripts. [`recover.ps1`](recover.ps1) reruns them with Ghidra 11.0.3 and Java 17.
- [`vendor_symbol_map.tsv`](vendor_symbol_map.tsv): 75 HDSC driver function
  names matched by the firmware's embedded source file and exact
  `DDL_ASSERT` line numbers against HDSC 3.2.0 source. Six more match the
  source within two lines and by behavior. [`map_vendor_functions.py`](map_vendor_functions.py)
  regenerates the map.

## Image facts

| Fact | Evidence |
| --- | --- |
| Size | 180,424 bytes, read directly from the image |
| SHA-256 | `0901d3b9d4e3b1c183e06f95b6c55267b4867f0a1583114b585e64f3842c39a0` |
| Load address | `0xE000`, derived by mapping vector targets to valid Thumb code; the reset vector then points to `0xE38C` and interrupt vectors point to a uniform stub bank starting at `0x14718` |
| Initial stack pointer | `0x1FFFE438`, the first vector table word |
| Code | Thumb instructions with floating point operations; embedded paths name `hc32_ll_driver` sources |
| Initialized RAM | Reset descriptor at `0x39DBC`: compressed source `0x39DF8`, destination `0x1FFF8000`, length `0x4A8`, decompressor entry `0xE304` |

The 34 state entries group as splash (0), Type-C (1), Lightning (2), Supply
Monitor (3), Settings (4–8), Display settings (9–12), shutdown choices
(13–17), rotation choices (18–21), default home choices (22–26), language
(27–29), About (30), and factory reset (31–33). The photographed menu tree
matches those groups. Handler `0x186BC` returns from Settings to the saved
default home state; the exact behavior of all four home choices remains to be
verified on the device.

The board photographs identify the MCU as `HC32F460KETA`. An official
device header and the matching HDSC 3.2.0 low level driver source are now in
[`firmware/vendor`](../firmware/vendor). The board's full GPIO and debug
pinout, original linker script, and compiler options remain unknown.
The image has no original C comments, macros,
file boundaries, or local variable names. Ghidra names such as `DAT_...` and
`FUN_...` are synthetic. The descriptive function names in `RenameFunctions.py`
are **inferences** from call sites and embedded strings.

## Identified application functions

| Address | Inferred role | Basis |
| --- | --- | --- |
| `0x1D744` | `app_main_loop` | Initializes subsystems and repeatedly polls input, updates state, and draws the UI |
| `0x1CC40` | TMRA1 underflow callback | Interrupt sign-in pointer at `0x1CF38`; disassembly increments inactivity ticks and compares them with shutdown minutes × 3,000 |
| `0x15194` | `handle_usb_frame` | Calls checksum validation, then the command dispatcher |
| `0x1D094` | `check_packet_bcc` | Compares a calculated check byte with a received byte; contains `bcc error` strings |
| `0x1248C` | `dispatch_firmware_command` | Handles command fields, reports received file size, and calls flash write helpers |
| `0x18D00` | `draw_splash_screen` | Draws the product title and tagline |
| `0x197A4` | `draw_settings_menu` | Draws Display, Language, Reset, and About options |
| `0x19FF4` | `draw_language_menu` | Draws Language set and English strings |
| `0x1A6A4` | `draw_factory_reset_dialog` | Draws Factory Reset, Confirm, and Cancel strings |
| `0x1B2A0` | `draw_default_home_menu` | Draws home mode choices |
| `0x1BD0C` | `draw_display_settings_menu` | Draws screen rotation, shutdown time, and default home choices |
| `0x1E16C` | `init_cdc_interface` | Refers to the USB CDC Interface descriptor |

## Limits

Decompiled output is not known to compile or match the firmware's behavior.
Data types and control flow can be wrong, especially around indirect calls,
interrupts, floating point code, and switch tables. The two failed functions
report `Low-level Error: Overlapping input varnodes`; their assembly is retained.
The decompiled file itself remains static analysis. Separately, the recovered
serial information command was verified against the connected device; the
full firmware has not been rebuilt or installed. The local REA CLI could not
launch under the available Node 24.4.1, so these files do not claim REA
Evidence IDs.
