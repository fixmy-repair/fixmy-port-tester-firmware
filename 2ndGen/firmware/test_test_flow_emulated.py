"""Compare stock task-5 manual test and result transitions with Thumb source."""

import shutil
import subprocess
import unittest
from pathlib import Path

from build_probe import BUILD, read_elf
from emulate_probe import (
    ProbeEmulator, UC_ARM_REG_LR, UC_ARM_REG_PC, UC_HOOK_CODE,
)

HERE = Path(__file__).resolve().parent
TARGET_ACTIONS, TARGET_OUTPUT = 0x20013000, 0x20013100
STOCK_TASK = 0x1FFF84B8
STOCK_LIGHTNING_ACTIVE = 0x1FFF8119
STOCK_TYPEC_ACTIVE = 0x1FFF81FD
STOCK_RESULT_VISIBLE = 0x1FFF84B4


class TestFlowTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "test-flow.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding",
            "-fno-builtin", "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "test_flow.c"), "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.stock = ProbeEmulator()
        self.target = ProbeEmulator()
        self.target.uc.mem_write(self.base, self.code)
        self.hardware_events = []
        self.stock.uc.hook_add(UC_HOOK_CODE, self._stock_external)

    def _stock_external(self, uc, address, size, user_data) -> None:
        if address in (0xF8D8, 0xF93C):
            self.hardware_events.append("lightning" if address == 0xF8D8
                                        else "typec")
        elif address == 0xF750:
            self.hardware_events.append("shutdown")
        if address in (0xF818, 0xE490, 0xE4AC, 0x1096C, 0x10B58,
                       0x11308, 0xA2D4, 0xE8C0, 0xF8D8, 0xF93C, 0xF750):
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def test_stock_test_and_result_transitions(self) -> None:
        # state, flags[1:6], active L/C, visible, expected resulting state
        cases = (
            (0, (0, 0, 0, 0, 0), 1, 1, 1, 0),
            (0, (1, 0, 0, 0, 0), 1, 1, 1, 2),
            (0, (0, 1, 0, 0, 0), 1, 1, 1, 1),
            (0, (1, 1, 0, 0, 0), 1, 1, 1, 2),
            (1, (0, 0, 0, 0, 0), 1, 1, 1, 1),
            (1, (0, 0, 0, 0, 0), 0, 1, 1, 3),
            (2, (0, 0, 0, 0, 0), 1, 1, 1, 2),
            (2, (0, 0, 0, 0, 0), 1, 0, 1, 4),
            (3, (0, 0, 0, 1, 0), 1, 1, 1, 3),
            (3, (0, 0, 0, 1, 0), 1, 1, 0, 3),
            (4, (0, 0, 1, 0, 0), 1, 1, 1, 4),
            (4, (0, 0, 1, 0, 0), 1, 1, 0, 4),
            (3, (1, 0, 0, 0, 0), 1, 1, 1, 2),
            (4, (0, 1, 0, 0, 0), 1, 1, 1, 1),
            (4, (0, 0, 0, 0, 1), 1, 1, 1, 4),
        )
        for state, flags, active_l, active_c, visible, expected in cases:
            with self.subTest(state=state, flags=flags,
                              active=(active_l, active_c), visible=visible):
                task = bytes((state, *flags))
                self.stock.uc.mem_write(STOCK_TASK, task)
                self.stock.uc.mem_write(STOCK_LIGHTNING_ACTIVE,
                                        bytes((active_l,)))
                self.stock.uc.mem_write(STOCK_TYPEC_ACTIVE,
                                        bytes((active_c,)))
                self.stock.uc.mem_write(STOCK_RESULT_VISIBLE,
                                        bytes((visible,)))
                self.target.uc.mem_write(TARGET_ACTIONS, task + b"\xff\xff")
                self.hardware_events.clear()
                stock_events = self.stock.call(0xFD68,
                                              max_instructions=300000)
                self.target.call(self.symbols["gen2_test_flow_poll"],
                                 r0=TARGET_ACTIONS, r1=active_l, r2=active_c,
                                 r3=visible, stack_args=(TARGET_OUTPUT,))
                self.assertEqual(self.stock.uc.mem_read(STOCK_TASK, 6),
                                 self.target.uc.mem_read(TARGET_ACTIONS, 6))
                self.assertEqual(self.target.uc.mem_read(TARGET_ACTIONS, 1)[0],
                                 expected)
                out = bytes(self.target.uc.mem_read(TARGET_OUTPUT, 5))
                self.assertEqual(out[0], int("lightning" in
                                             self.hardware_events))
                self.assertEqual(out[1], int("typec" in
                                             self.hardware_events))
                self.assertEqual(out[4], int("shutdown" in
                                             self.hardware_events))
                pages = [row[1] for row in stock_events
                         if row[0] == "show_page"]
                modes = [row[1] for row in stock_events if row[0] == "mode"]
                self.assertEqual(out[2], pages[-1] if pages else 0xff)
                self.assertEqual(out[3], modes[-1] if modes else 0xff)


if __name__ == "__main__":
    unittest.main()
