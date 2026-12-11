# Debug connection and recovery plan

The board photo shows a four-pad header labeled `GND`, `CLK`, `DIO`, and
`3.3V`. The [manufacturer's HC32F460 datasheet](https://oss-nc-beijing-2.cecloudcs.com/doc-ds/DS_HC32F460%E7%B3%BB%E5%88%97%E6%95%B0%E6%8D%AE%E6%89%8B%E5%86%8C_Rev1.5.pdf)
identifies PA14 as `JTCK_SWCLK` and PA13 as `JTMS_SWDIO`. The pad labels are
therefore consistent with SWD ground, SWCLK, SWDIO, and a voltage reference;
their actual routing has not been measured. Confirm the voltage and continuity
with a meter before connecting a probe. Keep the Tail Plug powered through its
normal USB input. If using a four-wire probe, its voltage-reference input
should sense 3.3 V and should not feed power into the board.

[pyOCD lists `hc32f460xe` as a built-in target](https://pyocd.io/docs/builtin-targets.html),
which matches the HC32F460KETA marking and 512 KiB flash variant. A
CMSIS-DAP debug adapter with exposed SWDIO, SWCLK, GND, and VTref pins is a
plausible path to a full flash backup. The exact adapter and connection have
not yet been tested on this board.
The [Raspberry Pi Debug Probe](https://www.raspberrypi.com/products/debug-probe/)
is a concrete three-wire CMSIS-DAP option for 3.3 V SWD; pyOCD supports
[CMSIS-DAP probes](https://pyocd.io/docs/debug_probes.html). On its `D` port,
the [official cable colors](https://www.raspberrypi.com/documentation/microcontrollers/debug-probe.html)
are orange `SC` (SWCLK), yellow `SD` (SWDIO), and black GND. After checking
the board's labeled pads with a meter, connect orange to `CLK`, yellow to
`DIO`, and black to `GND`; leave the board's `3.3V` pad unconnected to this
probe. Power the Tail Plug through its normal USB input. The board pad routing
and this probe pairing remain untested until a physical connection is made.
The board has bare test pads rather than a matching socket, so temporary
leads or pogo contacts are needed between those pads and the probe cable.
An isolated pyOCD 0.47.0 environment is prepared at
`build/pyocd-venv/Scripts/pyocd.exe`; its local target list includes
`hc32f460xe`. `pyocd list --probes` currently reports no connected probe.
If the build directory is removed, recreate the tool with:

```powershell
python -m venv build/pyocd-venv
.\build\pyocd-venv\Scripts\python.exe -m pip install pyocd==0.47.0
```

Once the adapter is present:

1. Connect ground, SWCLK, and SWDIO to the matching labeled pads. Connect
   the `3.3V` pad only to a four-wire probe's VTref sense input; the Raspberry
   Pi Debug Probe uses its three-wire `D` port without that connection.
2. Use the isolated pyOCD environment and its `hc32f460xe` target. Disable automatic unlock:
   [pyOCD defaults `auto_unlock` to true](https://pyocd.io/docs/options.html),
   which can **mass erase a locked chip**. `--no-config` avoids inheriting a
   local config file, and disabled memory caching makes the two reads separate
   target reads. The backup script sets these options itself and uses direct
   MEM-AP reads. Stop if connection or reading fails; do not use `unlock`.
3. From the repository root, run the backup script. It opens two independent
   SWD sessions and saves two complete 512 KiB reads. It refuses to overwrite
   existing backup files:

   ```powershell
   .\build\pyocd-venv\Scripts\python.exe hardware\backup_flash_swd.py
   ```

   The script uses `auto_unlock=False`, ignores configuration files, supplies
   an empty user script, disables memory caching, and resumes the MCU on
   disconnect. It does not call pyOCD's flash erase or programming APIs.
   pyOCD Commander's `savemem` may initialize a flash algorithm for some
   regions, so this workflow does not use it.
4. The script validates both dumps and the exact live application match. You
   can repeat the validation and inspect saved preferences with:

   ```powershell
   python hardware/verify_flash_backup.py backups/flash-read-1.bin backups/flash-read-2.bin
   python hardware/inspect_preferences.py backups/flash-read-1.bin
   ```

   Preserve the bootloader bytes below `0xE000` and both full dump files.
5. Build the application and stage the sector-scoped trial and restore data
   from those validated backups:

   ```powershell
   powershell.exe -NoProfile -ExecutionPolicy Bypass -File firmware\link_prototype.ps1
   python hardware\stage_trial.py
   ```

   `build/trial/trial-app-sectors.bin` starts at `0xE000` and includes complete
   8 KiB sectors. `build/trial/restore-app-sectors.bin` contains the corresponding
   bytes from the original full backup. Staging clears the old application
   bytes beyond the shorter rebuilt image, through the end of the supplied
   binary at `0x3A0C8`. Bytes beyond that point in the last touched sector
   are preserved from the full backup. `build/trial/trial-manifest.json` records
   the sector range and SHA256 hashes. Staging also checks resolved branches
   against the rebuilt image and rejects disassembled code literal words that
   point into the cleared old application tail. Computed or indirect pointers
   are outside this static check. Staging does not access the device or
   write flash. Test the staged image only after a verified restore path is
   ready and the remaining peripheral risks are understood.
6. Run the install preflight, which revalidates both backups, the build, and
   every staged byte without connecting to the device:

   ```powershell
   .\build\pyocd-venv\Scripts\python.exe hardware\install_trial_swd.py
   ```

   Once the board wiring, backup, and restore path are verified, `--write`
   enables the controlled trial. The script first checks that the live 512 KiB
   flash exactly matches the backup, then uses pyOCD's
   [file programming API](https://pyocd.io/docs/api_examples.html) at base
   `0xE000` with sector erase selected. It reads all flash again and requires
   the expected SHA256 before reporting success. It leaves the CPU halted for
   an explicit power cycle:

   ```powershell
   .\build\pyocd-venv\Scripts\python.exe hardware\install_trial_swd.py --write
   ```

   If the trial needs to be reverted, `--mode restore --write` restores the
   saved preference sectors at `0xA000–0xDFFF` when changed, then the original
   app sectors, and verifies the original full-flash hash. It accepts a
   partially written trial in the staged app sectors and changed preferences,
   while requiring every bootloader and other flash byte outside these ranges
   to match the backup. It verifies a preference restore before touching the
   app sectors. A failed preflight or verification stops the script;
   inspect the live flash and saved backups before any further programming.
   Restore validates the staged sector images and both original full-flash
   backups independently of the current firmware build. Rebuilding or removing
   the trial ELF and BIN after installation therefore does not disable the
   prepared recovery path. Keep `build/trial` with the two backup files.
7. After a successful trial write, disconnect SWD and power-cycle the device.
   Confirm the splash, Type-C, Lightning, Supply Monitor, and Settings pages
   with the rotary control. The read-only USB check auto-detects the CDC port
   and compares the version and chip identifier with the original unit's
   saved baseline:

   ```powershell
   python -m protocol.smoke_test_usb --baseline backups/live-identity-baseline.json
   ```

   The smoke test also expects the application's `OY` ping response. It does
   not enter update mode.

   On Supply Monitor, connect a known USB load and run the optional telemetry
   check. Compare its voltage/current to the screen and to the original
   baseline photo (`4.951 V`, `0.172 A` with that load):

   ```powershell
   python -m protocol.smoke_test_usb --baseline backups/live-identity-baseline.json --monitor-seconds 6
   ```

   To make the telemetry comparison automatic, add the voltage and current
   currently shown on the tester's screen. For example, with the photographed
   `4.951 V` and `0.172 A` load:

   ```powershell
   python -m protocol.smoke_test_usb --baseline backups/live-identity-baseline.json --monitor-seconds 6 --expected-voltage 4.951 --expected-current 0.172
   ```

   The check compares median frame readings with those screen values, using
   default tolerances of 0.2 V and 0.03 A to allow small load changes.

   The trial still requires live checks of the display, buttons, connector
   scanning, battery behavior, and power control before it can be regarded as
   a working firmware recreation.

The device has not been connected through SWD, and no flash backup or
replacement firmware has been installed.
The supplied application's command dispatcher (`0x1248C`) has no flash-read
command, and the recovered desktop updater path only sends boot entry, size,
and write-block frames. USB has not provided a bootloader backup route.
The bundled `mAi.exe` and `LTUpdata/Updata.exe` contain no obvious raw HC32
bootloader vector pair (SRAM stack pointer followed by an odd reset address
below `0xE000`); no separate `.bin` or `.hex` bootloader file is shipped in
`resources`. This scan does not rule out compressed or generated code, but it
provides no recoverable copy of this unit's bootloader.

## Manufacturer UART ISP alternative

The [HC32F460 development-tools manual](https://oss-nc-beijing-2.cecloudcs.com/doc-um/UM_HC32F460%E7%B3%BB%E5%88%97%E7%9A%84MCU%E5%BC%80%E5%8F%91%E5%B7%A5%E5%85%B7%E7%94%A8%E6%88%B7%E6%89%8B%E5%86%8C_Rev2.0.pdf)
shows an online programmer connection from an external USB-to-TTL serial
adapter to the MCU's RX, TX, GND, and mode pin. Its offline programmer diagram
labels the programming signals `RX(SWCLK)` and `TX(SWDIO)`. The
[official XHSC ISP V2.24 package](https://oss-nc-beijing-2.cecloudcs.com/doc-xh/XHSC%20ISP%20V2.24.zip)
contains the *Cortex-M Online Programmer User Manual*, revision 2.13. It
explicitly supports HC32F460xExx and documents an **Upload** operation that
reads the target's whole flash to an Intel HEX file when no firmware file is
selected. This is a second possible backup route if read protection permits.
Once the programming pins and mode entry have been verified, use **Upload**
twice in separate read sessions, with no firmware file selected and with no
erase, programming, protection, or unlock option selected. Keep both original
HEX files, then validate them directly:

```powershell
python hardware/verify_flash_backup.py backups/isp-read-1.hex backups/isp-read-2.hex
python hardware/inspect_preferences.py backups/isp-read-1.hex
```

The validator requires explicit coverage of every flash byte, valid HEX
checksums, two identical reads, and an exact match to the supplied application.
It rejects sparse HEX exports instead of assuming omitted bytes are `0xFF`.

The existing board USB connection runs the Tail Plug application and does not
provide the external UART-to-programming-pin wiring shown by the manufacturer.
The visible four pads provide likely SWCLK/SWDIO/GND/3.3V access, but no
identified `PB11/MD` or reset pad. The datasheet states PB11/MD must be high
when reset is released for normal mode and maps it to pin 44 of the
HC32F460KETA LQFP64 package. It maps `NRST` to pin 7. Entering ISP requires a verified
mode-pin connection. Until the programming pads, mode pin, and reset method
have been traced, do not try the ISP path or send boot-entry commands through
the running application. An upload failure or read-protected device is not a
reason to erase or unlock the flash. No ISP or boot-mode command has been sent
to the device.
