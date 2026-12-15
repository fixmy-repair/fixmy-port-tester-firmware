# Second-generation application clock trace

This is an **offline inference** from `USBFIX_V0.4.6.bin`. The resident
bootloader and the actual clock on a powered tester have not been measured.

The application calls `FUN_0000c700` before `task0_init` configures USART3.
That routine configures the PLL and bus dividers, selects clock source 5,
then calls `FUN_0000c7b4` to update `SystemCoreClock`. The relevant stock
values and operations are:

| Location | Observation |
| --- | --- |
| `0xC700` | Calls `FUN_0000634c(0)`, clearing PLL source bit 7 and selecting the 8 MHz source used by the clock library. |
| `0xC700` | Passes PLL factors `2, 2, 2, 42, 1` to `FUN_00006198`. The library stores factors minus one in the PLL configuration register. |
| `0xC7B4` | Recomputes core frequency as `(42 × (8 MHz / 1)) / 2 = 168 MHz` for the selected PLL source. |
| `0xC700` | Passes bus divider bytes `0, 1, 0, 1, 2, 2, 1` to `FUN_000064e8`. Its `param[3]` becomes PCLK1 divider exponent 1 in `CMU->SCFGR`, giving `168 MHz / 2 = 84 MHz`. |
| `0xD940` | USART clock calculation divides `SystemCoreClock` by the PCLK1 and USART prescaler settings. The stock USART init sets its prescaler to zero, so USART3 receives 84 MHz. |
| `0xC514` | UART baud divider uses eight-times oversampling. Executing the stock initializer after the clock routine gives `BRR = 0x09F3` at 84 MHz PCLK1. It truncates the fractional ratio to 115 and retains bit 7 from the initial `0xFFFF` register value. The stock control word is `0xA000802C` at USART offset `+0x0C`. |

The reconstructed `../firmware/usart3_startup.c` takes PCLK1 as an input
rather than programming the clock tree. A stock-versus-replacement Thumb
comparison now checks the complete USART register state at 48, 50, and
84 MHz PCLK1, including `BRR = 0x09F3` at 84 MHz. This does not verify an actual UART waveform or
the clock after the bootloader transfers control to the app.

`inspect_clock.py` executes stock clock initialization at `0xC700` with
ready flags supplied by the emulator. Disassembly and direct execution of the
stock status helper at `0x6018` show that source 1 (XTAL) reads bit 3 of
`CMU_STATUS` (`0x4005403C`), while source 2 (PLL) reads bit 5. Bit 6 belongs
to source 3. The stock XTAL start helper at `0x668C` polls at most `0x1000`
times and continues on timeout; the later PLL check waits for bit 5. Tests
now seed only bits 3 and 5 (`0x28`) so an incorrect bit-6 check cannot pass
by accident. Its final register values include
`SCFGR = 0x00112210`, `PLLCFGR = 0x11102900`, source selector `5`, and flash
wait configuration `0x40`. The standalone `../firmware/clock_tree.c`
now reproduces the **ordered 46 MMIO writes**, not merely the final values.
The original standalone candidate omitted 13 intermediate writes: four
same-value peripheral-gate writes after divider setup, two intermediate
`CMU_CFG410` writes, an unchanged `PLLCFGR` write with its own unlock/lock,
and five separate PLL-factor writes in place of one combined write. The
trace test executes stock and replacement Thumb code against reset-like and
nonzero register seeds and checks every address, width, value, and order.
The replacement reproduces the XTAL helper's bounded polling and continuation.
It returns failure without selecting PLL if bit 5 does not report ready within
the caller's limit, whereas the stock PLL check waits without that limit. The
first flashed replacement checked bit 6 instead, so it could have stalled
before USART and display initialization even with a locked PLL. This is a
plausible explanation for the black screen, not a hardware-confirmed cause.
No physical clock frequency has been measured yet.
