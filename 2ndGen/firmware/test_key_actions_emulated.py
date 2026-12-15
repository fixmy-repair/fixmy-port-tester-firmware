"""Compare button action flags and page requests with stock callbacks."""

import shutil
import struct
import subprocess
import unittest
from pathlib import Path

from build_probe import BUILD, read_elf
from emulate_probe import ProbeEmulator, STOCK_UI

HERE = Path(__file__).resolve().parent
TARGET_ACTIONS = 0x20013000
STOCK_TASK = 0x1FFF84B8
CALLBACKS = (0xEAE0, 0xEB78, 0xEC20)


class KeyActionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "key-actions.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding",
            "-fno-builtin", "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "key_actions.c"), "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.stock = ProbeEmulator()
        self.target = ProbeEmulator()
        self.target.uc.mem_write(self.base, self.code)

    def test_all_stock_button_event_actions(self) -> None:
        for key in range(3):
            for event in range(4):
                with self.subTest(key=key, event=event):
                    self.stock.uc.mem_write(STOCK_TASK, bytes(6))
                    self.target.call(self.symbols["gen2_key_actions_init"],
                                     r0=TARGET_ACTIONS)
                    # The generic probe emulator stubs only the first key
                    # callback; let the real stock callback run for this test.
                    old_hook = STOCK_UI.pop(CALLBACKS[key], None)
                    try:
                        observed = self.stock.call(CALLBACKS[key], r0=event,
                                                   max_instructions=300000)
                    finally:
                        if old_hook is not None:
                            STOCK_UI[CALLBACKS[key]] = old_hook
                    self.target.call(self.symbols["gen2_key_action"],
                                     r0=TARGET_ACTIONS, r1=key, r2=event)
                    target = bytes(self.target.uc.mem_read(TARGET_ACTIONS, 8))
                    self.assertEqual(target[:6],
                                     self.stock.uc.mem_read(STOCK_TASK, 6))
                    pages = [row[1] for row in observed
                             if row[0] == "show_page"]
                    modes = [row[1] for row in observed if row[0] == "mode"]
                    self.assertEqual(target[6], pages[-1] if pages else 0xff)
                    self.assertEqual(target[7], modes[-1] if modes else 0xff)


if __name__ == "__main__":
    unittest.main()
