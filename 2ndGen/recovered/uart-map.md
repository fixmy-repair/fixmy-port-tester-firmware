# Second-generation updater UART and reset map

These addresses come from the supplied `USBFIX_V0.4.6.bin`, linked at
`0x5000`, and the HC32F460 register header already in this repository. This
is application code; the resident bootloader's UART entry remains unread.

| Stock location | Observation |
| --- | --- |
| `0x10158` | Task 0 enables USART3 peripheral clock bit `0x04000000`, sets PB12 function `0x20` and PB13 function `0x21`, and requests 1,000,000 baud. |
| `0x10234` literal | Interrupt callback pointer `0xD9D1`. |
| `0xD9D0` callback | Extracts bits 16–23 from USART3's data register, passes the byte to parser `0x10678`, then sets `CR1` bits `0x88` (transmit enable and transmit-empty interrupt). The reconstructed receive path now matches this side effect. |
| `0x10158` interrupt setup | Assigns source `0x121` (289, `USART3_RI`) to interrupt slot 1, then enables receive, transmit, and receive interrupt. |
| `0x101CE` priority path | For nonnegative IRQ slot 1, loads the `0xE000E400` NVIC priority base. The neighboring `0x101BE` system-handler path uses `0xE000ED18` only for negative exception numbers. |
| `0xD578` / `0xD1FC` USART setup | Initializes `BRR` at base `+0x08`, `CR1` at `+0x0C`, and clears `CR2` at `+0x10`. After task-0 setup with 84 MHz PCLK1, stock reads `BRR=0x09F3`, `CR1=0xA000802C`, and `CR2=0`. The first standalone build wrote the control word to `+0x10` and used `BRR=0x0974`; both have been corrected in source but not flashed. |
| `0xF874` | Sends each packet byte through USART3 at `0x40021000`, waiting for the transmission-complete flag after each byte. |
| `0x109xx` F5 handler | Sends the ACK, then writes `0x05FA0004` with preserved priority grouping to `SCB->AIRCR` at `0xE000ED0C` to reset. |

The GPIO register locations and function numbers are consistent with the
local HC32F460 GPIO map: PB12 and PB13 use function selectors at
`0x40053C72` and `0x40053C76`. `USART3` is at `0x40021000`, its receive
interrupt source is 289, and its peripheral clock gate is FCG1 bit 26.
The `0xD9D0` callback was found by disassembling the function pointer in
the task initializer; it is absent from the initial Ghidra function list.

`../firmware/usart3_link.c` reconstructs the byte-receive, six-byte ACK,
transmission-complete wait, receive-error handling, and post-ACK reset path.
`../firmware/usart3_startup.c` configures the clock gate, PB12/PB13 function
selectors, 8x-oversampled 1 Mbaud UART registers, and interrupt source 289
on IRQ1. Its baud divider takes the already-configured PCLK1 frequency as an
argument; the stock library computes PCLK1 from `SystemCoreClock` and the
CMU divider, then applies the USART prescaler. The standalone app installs
its IRQ1 vector at reset and enables that IRQ only after the OTA runtime is
ready. Thumb-emulated tests check the register writes for
48, 50, and 84 MHz PCLK1 against execution of the stock task-0 initializer
and reject an invalid clock before any writes. The
second-generation clock tree and peripheral behavior remain unverified on
hardware. The [clock trace](clock-map.md) derives an expected 84 MHz PCLK1
from the stock PLL and bus-divider setup.

The stock task-0 initializer configures PB12 and PB13 in separate GPIO unlock
cycles. Each pin receives its selected function, then a second write clears
PFS bit 8 before GPIO is locked. A seeded trace gives PB12 `0xFFE0 → 0xFEE0`
and PB13 `0xFFE1 → 0xFEE1`. The first standalone image used one unlock cycle
and omitted the second write, potentially leaving bit 8 set after the
bootloader. The replacement now matches all nine ordered clock-gate/GPIO
writes against stock Thumb execution. Whether this caused the failed board
boot or absent UART reply is unknown.

The stock task-0 trace has 66 MMIO writes from clock gate through receive
interrupt enable. Its USART sequence starts with `CR1=0x801B0000` to clear
error conditions, clears `CR2`/`CR3`, initializes `BRR=0xFFFF`, steps through
field writes, then writes the derived baud value. It routes source 289,
writes IRQ1 priority as a single byte, clears pending IRQ1, enables IRQ1,
and writes `CR1` receive/transmit bits in three stages. The standalone
initializer now matches the entire ordered trace, including byte, halfword,
and word widths, with nonzero seeded GPIO and priority registers. The
application keeps IRQ1 disabled until its handler and OTA runtime are ready.
The full trace is an emulator comparison; the board has not run this build.
