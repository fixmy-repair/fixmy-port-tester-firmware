# Original preference storage

The application uses two 8 KiB flash sectors beginning at `0xA000` and
`0xC000`, below its `0xE000` application image. This is based on decompiled
`0x131BA` (find record), `0x128C0` (read), `0x12928` (write), and `0x13350`
(load menu preferences). The live sector bytes are not available yet.

Each sector begins with a four-byte status marker. Records start at offset 4
and contain four header bytes followed by a payload padded to a four-byte
boundary. Header byte 0 is `0xFF` for an active record and is changed to
`0xAC` when superseded. Byte 1 is the setting ID; byte 2 is the unpadded
payload length; byte 3 is an XOR check byte. The original reader selects the
first active matching ID from sector A, then sector C. It does not verify the
XOR check byte on read. The prototype's read-only parser follows that order
and requires length 1 for these menu settings.
`python recovered/compare_prefs_reader.py` now executes the shipped Thumb
reader at `0x128C0` and the rebuilt reader against the same synthetic flash
sectors. They agree for empty sectors, A-before-B priority, superseded records,
retired markers, a preceding different ID, and an incorrect XOR byte. The
original EFM byte-copy helper is intercepted; record walking and selection
run from the supplied image. These cases do not establish the live sector
contents or power-loss behavior.
The rebuilt reader also supports the seven-byte version record at ID 0.
`python recovered/compare_prefs_version.py` executes both the original reader
and its `0x1D318` version comparison against the rebuilt Thumb functions on
five synthetic sector states. Reads and decisions to replace stale `0101043`
records match. The comparison itself does not program flash.
The pure planner now encodes ID 0 as `FF 00 07 XOR` plus seven ASCII digits
and one padding byte, chooses a twelve-byte append slot, and reserves that
size during sector rollover. `python firmware/test_prefs_version_plan.py`
executes the compiled Thumb planner against empty, unchanged, stale, and
nearly full synthetic logs. `python firmware/test_prefs_version_store.py`
executes the compiled ID 0 store against simulated flash, including same and
stale versions, torn records, write failures, full-sector rollover, retries
after each rollover operation, and rejection of damaged markers and tails.
The EFM adapter supports twelve-byte records behind the same flash-write
build gate. The write-enabled offline trial invokes version migration at the
original post-splash point; the normal build omits it. The live preference
sectors and write behavior still need a full device backup and hardware
validation.

The active-sector marker is little-endian `55 55 AA AA` (`0xAAAA5555`);
`00 00 00 00` marks a retired sector and all `FF` is erased. The writer at
`0x12928` builds a one-byte record as `FF ID 01 XOR VALUE FF FF FF`, with
`XOR = 0xFF ^ ID ^ 1 ^ VALUE`. For example, shutdown value 5 (ID 6) is
`FF 06 01 FD 05 FF FF FF`. It compares the previous record's XOR byte with
the new one to skip unchanged writes, verifies a programmed record by reading
it back, then marks the old record's first byte `AC`. It allocates a new slot
before comparing against the old record.

The rollover routine at `0x127AC` copies only record IDs 0 through 3 into
the next sector. It erases the destination, programs those records, marks the
destination active, and marks the old sector obsolete. It does not copy menu
IDs 5 through 9. The reader at `0x128C0` searches sector A before sector B
without checking either sector marker, so a surviving active record in the
old sector can also mask its replacement until that sector is erased. These
are behaviors in the supplied binary; the live sector contents are still
unavailable. The replacement rollover now has a conservative recovery design
and simulated interruption tests; its live-sector assumptions and flash
operations still require verification before writes are enabled on the board.

[`ycs_prefs_log.c`](../firmware/src/ycs_prefs_log.c) encodes and plans a
one-byte append using supplied sector snapshots. It also prepares a compacted
log that retains the first complete active record for every ID, including the
version and unknown IDs, before appending the changed setting. It rejects
torn records, ambiguous markers, and retired-sector IDs missing from the
active source. The separate
[`ycs_prefs_store.c`](../firmware/src/ycs_prefs_store.c) commits that plan
through an injected word-program callback: it writes a new sector marker if
needed, programs and reads back the new record, then marks all older active
records for that ID obsolete. On retry it reuses a complete matching record
left by an interrupted retirement. Unlike the original checksum-only skip,
the planner checks the payload before treating a record as unchanged; a torn
header with an erased payload must be retried. The writer also moves a matching
value out of a sector marked retired instead of keeping a record that a later
rollover can erase. The Thumb code is checked offline by
`python firmware/test_prefs_log.py` using simulated flash against the record
above, unchanged writes, supersession, sector switching, full-log detection,
interrupted programs, including loss of power between header and payload
words, a matching value stranded in a retired sector, and unfamiliar or
partially programmed sector markers. An unknown marker is rejected before any
new program operation. The write-enabled adapter now copies and verifies the
retained records, appends the changed setting, retires the source marker, and
activates the destination. Its simulated tests cover both directions and
retries after failures at each rollover write step. The write-enabled reader
prefers the active marker and can read the retired source during a marker
transition. Two active logs and orphaned retired records still stop without
erasing flash.

After a complete backup is captured, run
`python hardware/inspect_preferences.py backups/flash-read-1.bin`. This
read-only inspector lists the two sector markers, active menu IDs and their
values under the original A-first search rule, the seven-byte version ID 0,
and whether it differs from this image's `0101043` version. It also reports
checksum anomalies, duplicate active IDs that mask newer B values, and IDs
that would be lost by erasing A.
It accepts the same complete raw or HEX image formats as the backup verifier.
The inspector is tested with synthetic active, retired, and overlapping
records; live sector contents have not been inspected.

[`ycs_prefs_flash.c`](../firmware/src/ycs_prefs_flash.c) contains the HDSC EFM
adapter, but the normal build compiles its writes out with
`YCS_ALLOW_PREF_FLASH_WRITES=0` except for the USB boot-entry flag ID 1.
`link_prototype.ps1 -AllowPrefFlashWrites`
builds the enabled branch as `build/firmware/prototype_prefwrite.elf` and
`.bin`, separate from the default `prototype` image, for offline
analysis; it has not been run on the device. The Settings menu now calls this gated API for
IDs 5–9 and Factory Reset in the recovered order. Current menu changes
therefore still live only in RAM.

| ID | Value | Meaning |
| ---: | ---: | --- |
| 0 | Seven ASCII digits | Firmware version; `0x1D318` zero-pads flash integer `101043` to `0101043` and updates this record when needed |
| 1 | `0x11` | Boot-entry flag written by model 4/command 2 before the original application restarts through the bootloader vectors |
| 5 | `0`, `1` | Simplified Chinese, English |
| 6 | `0`, `1`, `5`, `10` | Never, 1, 5, 10 minute shutdown choice |
| 7 | `1`, `3` | TailDetec, PowerDetec default home |
| 8 | `0`, `1`, `2` | 0°, 180°, Auto rotation |
| 9 | ASCII `Q` | Initialization marker; when absent, original code sets rotation to Auto and writes the marker |

The default prototype only **reads** this log. Its live sector layout and
current values need confirmation against a full flash backup before enabling
writes on the board. The SWD restore workflow can recover both preference
sectors from the validated full-flash backups if a write-enabled trial changes
them. It verifies the preference restore before restoring app sectors.
