"""Exercise the exact failed Gen 2 image's PLL decision offline.

The recorded updater SHA is verified by reproduce_failed_image.py before
this test loads its application bytes. No serial device is opened.
"""

import struct
import subprocess
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "firmware"))
from emulate_probe import (  # noqa: E402
    Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB,
    UC_ARM_REG_LR, UC_ARM_REG_PC,
    UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_SP,
)
from test_app_layout_emulated import symbols  # noqa: E402


HERE = Path(__file__).resolve().parent
BUILD = HERE.parent / "build"
BUS = 0x20013000
CALLBACKS = tuple(range(0x21000, 0x21060, 0x10))
RETURN = 0x30000
CMU_STATUS = 0x4005403c
CMU_CKSWR = 0x40054026


class FirstFlashClockTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        subprocess.run([sys.executable,
                        str(HERE / "reproduce_failed_image.py")],
                       check=True, capture_output=True, text=True)
        cls.payload = (BUILD / "first-flash-failed-app.bin").read_bytes()
        cls.clock_entry = symbols(BUILD / "first-flash-failed.elf")[
            "gen2_clock_prepare"]

    def invoke_clock(self, status: int) -> tuple[int, int]:
        uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
        uc.mem_map(0, 0x40000)
        uc.mem_write(0x5000, self.payload)
        uc.mem_map(0x1fff8000, 0x30000)
        uc.mem_write(BUS, struct.pack(
            "<7I", *(address | 1 for address in CALLBACKS), 0))
        uc.reg_write(UC_ARM_REG_SP, 0x2001c3f0)
        uc.reg_write(UC_ARM_REG_LR, RETURN | 1)
        uc.reg_write(UC_ARM_REG_R0, BUS)
        uc.reg_write(UC_ARM_REG_R1, 4)  # bounded PLL wait
        registers = {CMU_STATUS: status}
        returned = []

        def service(emu, address, size, user_data):
            if address == RETURN:
                returned.append(True)
                emu.emu_stop()
                return
            if address not in CALLBACKS:
                return
            index = CALLBACKS.index(address)
            target = emu.reg_read(UC_ARM_REG_R0)
            width = (8, 8, 16, 16, 32, 32)[index]
            mask = (1 << width) - 1
            if index % 2 == 0:
                emu.reg_write(UC_ARM_REG_R0,
                              registers.get(target, 0) & mask)
            else:
                registers[target] = emu.reg_read(UC_ARM_REG_R1) & mask
            emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))

        uc.hook_add(UC_HOOK_CODE, service)
        uc.emu_start(self.clock_entry | 1, 0, count=300000)
        self.assertEqual(returned, [True])
        return uc.reg_read(UC_ARM_REG_R0), registers.get(CMU_CKSWR, 0) & 7

    def test_transmitted_image_mistakes_bit_six_for_pll_ready(self) -> None:
        self.assertEqual(self.invoke_clock(0x28), (0, 0))
        self.assertEqual(self.invoke_clock(0x48), (1, 5))


if __name__ == "__main__":
    unittest.main()
