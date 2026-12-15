"""Exercise HC32 EFM callback boundaries and failure paths in Thumb emulation."""

import shutil
import struct
import subprocess
import unittest
from pathlib import Path

from build_probe import BUILD, read_elf
from emulate_probe import (
    ProbeEmulator, UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
    UC_ARM_REG_R1, UC_HOOK_CODE,
)

HERE = Path(__file__).resolve().parent
BUS = 0x20013000
DATA = 0x20014000
READ_CALLBACK = 0x21000
WRITE_CALLBACK = 0x21010
ENTER_CALLBACK = 0x21020
LEAVE_CALLBACK = 0x21030
EFM = 0x40010400


class EfmDriverTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "ota-efm-hc32.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding", "-fno-builtin",
            "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "ota_efm_hc32.c"), "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.emulator = ProbeEmulator()
        self.emulator.uc.mem_write(self.base, self.code)
        self.emulator.uc.mem_write(
            BUS, struct.pack("<IIIIII", READ_CALLBACK | 1,
                             WRITE_CALLBACK | 1, 0, 4,
                             ENTER_CALLBACK | 1, LEAVE_CALLBACK | 1))
        self.flash = {x: 0 for x in range(0x28000, 0x4c000, 4)}
        self.flash[0x7f000] = 0xffffffff
        self.flash[0x7f004] = 0xffffffff
        self.regs = {EFM + 0: 0, EFM + 4: 1,
                     EFM + 8: 0x10000, EFM + 12: 0,
                     EFM + 16: 0x100}
        self.writes = []
        self.bad_readback = False
        self.force_busy = False
        self.critical = []
        self.emulator.uc.hook_add(UC_HOOK_CODE, self._io)

    def _io(self, uc, address, size, user_data) -> None:
        if address not in (READ_CALLBACK, WRITE_CALLBACK,
                           ENTER_CALLBACK, LEAVE_CALLBACK):
            return
        if address == ENTER_CALLBACK:
            self.critical.append(("enter", 0))
            uc.reg_write(UC_ARM_REG_R0, 1)
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
            return
        if address == LEAVE_CALLBACK:
            self.critical.append(("leave", uc.reg_read(UC_ARM_REG_R0)))
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
            return
        target = uc.reg_read(UC_ARM_REG_R0)
        if address == READ_CALLBACK:
            if target in self.flash:
                value = self.flash[target]
                if self.bad_readback:
                    value ^= 1
            else:
                value = self.regs.get(target, 0)
                if target == EFM + 0x10 and self.force_busy:
                    value = 0
            uc.reg_write(UC_ARM_REG_R0, value)
        else:
            value = uc.reg_read(UC_ARM_REG_R1)
            self.writes.append((target, value))
            if target == EFM:
                if value == 0x3210:
                    self.regs[target] = 1
                elif value == 0:
                    self.regs[target] = 0
            elif target == EFM + 0x14:
                self.regs[EFM + 0x10] = 0x100
            elif target in self.flash:
                if (self.regs[EFM + 0x0c] & 0x70) == 0x40:
                    base = target & ~0x1fff
                    for addr in range(base, base + 0x2000, 4):
                        self.flash[addr] = 0xffffffff
                elif (self.regs[EFM + 0x0c] & 0x70) == 0x10:
                    self.flash[target] = value
            else:
                self.regs[target] = value
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def call(self, name: str, **registers) -> int:
        self.emulator.call(self.symbols[name], **registers)
        return self.emulator.uc.reg_read(UC_ARM_REG_R0)

    def test_sector_erase_and_word_write(self) -> None:
        self.assertEqual(self.call("ota_hc32_erase", r0=0x28000, r1=BUS), 1)
        self.assertEqual(self.flash[0x28000], 0xffffffff)
        self.assertEqual(self.flash[0x29ffc], 0xffffffff)
        self.emulator.uc.mem_write(DATA, bytes((0x5a, 0, 1, 2, 3, 4, 5, 0)))
        self.assertEqual(self.call("ota_hc32_write", r0=0x28000,
                                   r1=DATA, r2=8, r3=BUS), 1)
        self.assertEqual(self.flash[0x28000], 0x0201005a)
        self.assertEqual(self.regs[EFM], 0)
        self.assertEqual(self.regs[EFM + 8] & 0x10000, 0x10000)
        self.assertEqual(self.regs[EFM + 12] & 0x71, 0)
        self.assertEqual(self.critical,
                         [("enter", 0), ("leave", 1)] * 2)

    def test_forbidden_erase_and_program_addresses(self) -> None:
        self.emulator.uc.mem_write(DATA, bytes(8))
        for address in (0, 0x5000, 0x27fff, 0x4c000, 0x7f000):
            self.assertEqual(self.call("ota_hc32_erase", r0=address,
                                       r1=BUS), 0)
        for address, length in ((0x5000, 4), (0x4bffc, 8),
                                (0x7f004, 4), (0x7f000, 4),
                                (0x28001, 4)):
            self.assertEqual(self.call("ota_hc32_write", r0=address,
                                       r1=DATA, r2=length, r3=BUS), 0)
        self.assertEqual(self.writes, [])
        self.assertEqual(self.critical, [])

    def test_boot_record_only_with_valid_marker(self) -> None:
        self.emulator.uc.mem_write(DATA, bytes((0x5a, 1, 2, 3, 4, 5, 6, 0)))
        self.assertEqual(self.call("ota_hc32_write", r0=0x7f000,
                                   r1=DATA, r2=8, r3=BUS), 1)
        self.assertEqual(self.flash[0x7f000], 0x0302015a)
        self.emulator.uc.mem_write(DATA, bytes((0x5b, 1, 2, 3, 4, 5, 6, 0)))
        before = len(self.writes)
        self.assertEqual(self.call("ota_hc32_write", r0=0x7f000,
                                   r1=DATA, r2=8, r3=BUS), 0)
        self.assertEqual(len(self.writes), before)

    def test_ready_timeout_and_readback_mismatch_fail(self) -> None:
        self.emulator.uc.mem_write(DATA, bytes((1, 2, 3, 4)))
        self.force_busy = True
        self.assertEqual(self.call("ota_hc32_write", r0=0x28000,
                                   r1=DATA, r2=4, r3=BUS), 0)
        self.force_busy = False
        self.bad_readback = True
        self.assertEqual(self.call("ota_hc32_write", r0=0x28000,
                                   r1=DATA, r2=4, r3=BUS), 0)
        self.assertEqual(self.regs[EFM], 0)
        self.assertEqual(self.critical[-2:],
                         [("enter", 0), ("leave", 1)])


if __name__ == "__main__":
    unittest.main()
