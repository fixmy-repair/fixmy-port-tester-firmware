"""Compare standalone insertion edges with stock USBFIX_V0.4.6."""

import shutil
import struct
import subprocess
import unittest
from pathlib import Path

from build_probe import BUILD, read_elf
from emulate_probe import ProbeEmulator, UC_ARM_REG_R0

HERE = Path(__file__).resolve().parent
TARGET_STATE = 0x20013000
TARGET_TYPEC = 0x20013100
TARGET_LIGHTNING = 0x20013200
STOCK_TYPEC = 0x1FFF8200
STOCK_LIGHTNING = 0x1FFF811C
STOCK_PREVIOUS = 0x1FFF84C8  # lightning, Type-C


class PresenceTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "presence.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding",
            "-fno-builtin", "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "presence.c"), "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.stock = ProbeEmulator()
        self.target = ProbeEmulator()
        self.target.uc.mem_write(self.base, self.code)

    def put(self, previous_lightning: int, previous_typec: int,
            typec: list[float], lightning: list[float]) -> None:
        self.stock.uc.mem_write(STOCK_PREVIOUS,
                                bytes((previous_lightning, previous_typec)))
        self.target.uc.mem_write(TARGET_STATE,
                                 bytes((previous_lightning, previous_typec)))
        for i, value in enumerate(typec):
            self.stock.uc.mem_write(STOCK_TYPEC + 32 * i,
                                    struct.pack("<f", value))
        for i, value in enumerate(lightning):
            self.stock.uc.mem_write(STOCK_LIGHTNING + 32 * i,
                                    struct.pack("<f", value))
        self.target.uc.mem_write(TARGET_TYPEC,
                                 struct.pack("<20f", *typec))
        self.target.uc.mem_write(TARGET_LIGHTNING,
                                 struct.pack("<7f", *lightning))

    def test_presence_detectors_and_edges_match_stock(self) -> None:
        cases = (
            # previous Lightning, previous Type-C, low Type-C, low Lightning,
            # expected transition. -1 means every slot is above threshold.
            (0, 0, -1, -1, 0),
            (0, 0, 0, -1, 1),
            (0, 0, 19, -1, 1),
            (0, 1, -1, -1, 2),
            (0, 0, -1, 0, 3),
            (0, 0, -1, 6, 3),
            (1, 0, -1, -1, 4),
            (0, 0, 7, 3, 1),  # Type-C edge takes priority.
            (0, 1, 7, 3, 3),  # The deferred Lightning edge follows.
        )
        for prev_l, prev_c, low_c, low_l, expected in cases:
            with self.subTest(previous=(prev_l, prev_c),
                              low=(low_c, low_l)):
                typec = [3.3] * 20
                lightning = [3.3] * 7
                if low_c >= 0:
                    typec[low_c] = 0.8
                if low_l >= 0:
                    lightning[low_l] = 0.8
                self.put(prev_l, prev_c, typec, lightning)
                self.stock.call(0xea88)
                stock_c = self.stock.uc.reg_read(UC_ARM_REG_R0)
                self.target.call(self.symbols["gen2_typec_present"],
                                 r0=TARGET_TYPEC)
                self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0),
                                 stock_c)
                self.stock.call(0xea58)
                stock_l = self.stock.uc.reg_read(UC_ARM_REG_R0)
                self.target.call(self.symbols["gen2_lightning_present"],
                                 r0=TARGET_LIGHTNING)
                self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0),
                                 stock_l)
                events = self.stock.call(0x1096c, max_instructions=300000)
                self.target.call(self.symbols["gen2_presence_poll"],
                                 r0=TARGET_STATE, r1=TARGET_TYPEC,
                                 r2=TARGET_LIGHTNING)
                self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0),
                                 expected)
                self.assertEqual(self.target.uc.mem_read(TARGET_STATE, 2),
                                 self.stock.uc.mem_read(STOCK_PREVIOUS, 2))
                pages = [row[1] for row in events if row[0] == "show_page"]
                self.assertEqual(pages, [2] if expected in (1, 3) else [])
                if expected in (1, 3):
                    self.assertEqual(self.stock.uc.mem_read(0x1fff84b8, 1)[0],
                                     2 if expected == 1 else 1)


if __name__ == "__main__":
    unittest.main()
