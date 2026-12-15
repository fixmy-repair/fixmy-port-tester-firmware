"""Check that the standalone app scaffold boots at 0x5000 and stays in bounds."""

import shutil
import struct
import subprocess
import unittest
from pathlib import Path

from build_probe import BUILD
from emulate_probe import (
    ProbeEmulator, UC_ARM_REG_PC, UC_ARM_REG_SP, UC_HOOK_CODE,
)

HERE = Path(__file__).resolve().parent
STUB = """
#include <stdint.h>
volatile uint32_t initialized = 0x12345678u;
volatile uint32_t uninitialized;
void gen2_main(void) { uninitialized = initialized; }
void TIMER4_IRQHandler(void) { }
void USART3_IRQHandler(void) { }
void TIMERA_IRQHandler(void) { }
"""


def symbols(path: Path) -> dict[str, int]:
    output = subprocess.check_output(["arm-none-eabi-nm", str(path)],
                                     text=True)
    return {parts[2]: int(parts[0], 16) for line in output.splitlines()
            if len(parts := line.split()) == 3}


class AppLayoutTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        if any(shutil.which(name) is None for name in (
                "arm-none-eabi-gcc", "arm-none-eabi-objcopy",
                "arm-none-eabi-nm")):
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        stub = BUILD / "app-layout-stub.c"
        stub.write_text(STUB, encoding="ascii")
        cls.elf = BUILD / "app-layout-smoke.elf"
        cls.binary = BUILD / "app-layout-smoke.bin"
        cls.base_command = [
            "arm-none-eabi-gcc", "-mcpu=cortex-m4", "-mthumb",
            "-mfpu=fpv4-sp-d16", "-mfloat-abi=hard", "-Os",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding",
            "-fno-builtin", "-nostdlib",
            "-Wl,--no-undefined", "-T", str(HERE / "app.ld"),
            str(HERE / "app_startup.S"), str(stub),
            str(HERE / "board_gpio.c"), str(HERE / "scan_gpio.c"),
            str(HERE / "scan_model.c"),
            str(HERE / "lcd_spi_startup.c"),
            str(HERE / "lcd_transport.c"), str(HERE / "lcd_init.c"),
            str(HERE / "lcd_draw.c"), str(HERE / "lcd_text.c"),
            str(HERE / "lcd_hardware.c"), str(HERE / "hdmi_page.c"),
            str(HERE / "hdmi_pin_map.c"),
            str(HERE / "type_c_page.c"),
            str(HERE / "lightning_page.c"),
            "-lgcc",
        ]
        linked = subprocess.run(cls.base_command + ["-o", str(cls.elf)],
                                capture_output=True, text=True)
        if linked.returncode:
            raise RuntimeError(linked.stderr)
        subprocess.run(["arm-none-eabi-objcopy", "-O", "binary",
                        str(cls.elf), str(cls.binary)], check=True)
        cls.syms = symbols(cls.elf)

    def test_vectors_and_reset_initialization(self) -> None:
        image = self.binary.read_bytes()
        self.assertLess(len(image), 0x23000)
        self.assertEqual(self.syms["app_vectors"], 0x5000)
        words = struct.unpack_from("<23I", image)
        self.assertEqual(words[0], 0x2001c3f0)
        for index, name in ((1, "Reset_Handler"),
                            (16, "TIMER4_IRQHandler"),
                            (17, "USART3_IRQHandler"),
                            (22, "TIMERA_IRQHandler")):
            self.assertEqual(words[index], self.syms[name] | 1)
        self.assertGreaterEqual(self.syms["__data_load"], 0x5000)
        self.assertLess(self.syms["__data_load"], 0x28000)

        emulator = ProbeEmulator()
        emulator.uc.mem_write(0x5000, image)
        emulator.uc.mem_map(0x40050000, 0x10000)
        emulator.uc.mem_write(0xe000ed88, struct.pack("<I", 0))
        bss_start, bss_end = (self.syms[key] for key in (
            "__bss_start", "__bss_end"))
        emulator.uc.mem_write(bss_start, b"\xa5" * (bss_end - bss_start))
        reached_main = []

        def stop_at_main(uc, address, size, user_data) -> None:
            if address == self.syms["gen2_main"]:
                reached_main.append(True)
                uc.emu_stop()

        emulator.uc.hook_add(UC_HOOK_CODE, stop_at_main)
        emulator.uc.reg_write(UC_ARM_REG_SP, 0)
        emulator.uc.emu_start(self.syms["Reset_Handler"] | 1, 0,
                              count=10000)
        self.assertEqual(reached_main, [True])
        self.assertEqual(int.from_bytes(emulator.uc.mem_read(
            0xe000ed08, 4), "little"), 0x5000)
        self.assertEqual(int.from_bytes(emulator.uc.mem_read(
            0xe000ed88, 4), "little") & 0x00f00000, 0x00f00000)
        self.assertEqual(int.from_bytes(emulator.uc.mem_read(
            0x40050800, 4), "little"), 0x1100)
        self.assertEqual(int.from_bytes(emulator.uc.mem_read(
            0x40050804, 4), "little"), 0x76)
        self.assertEqual(int.from_bytes(emulator.uc.mem_read(
            0x4005080c, 4), "little"), 0x76)
        self.assertEqual(int.from_bytes(emulator.uc.mem_read(
            self.syms["initialized"], 4), "little"), 0x12345678)
        self.assertEqual(bytes(emulator.uc.mem_read(bss_start,
                                                   bss_end - bss_start)),
                         bytes(bss_end - bss_start))

    def test_linker_rejects_staging_overlap(self) -> None:
        filler = BUILD / "app-layout-overflow.c"
        filler.write_text(
            "__attribute__((used, section(\".text.filler\"))) "
            "const unsigned char filler[0x23000] = {1};\n",
            encoding="ascii")
        result = subprocess.run(self.base_command + [str(filler), "-o",
                                str(BUILD / "app-layout-overflow.elf")],
                                capture_output=True, text=True)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("overflowed", result.stderr)


if __name__ == "__main__":
    unittest.main()
