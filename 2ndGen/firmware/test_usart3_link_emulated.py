"""Run the recovered USART3 receive/send path against a register-bus model."""

import shutil
import struct
import subprocess
import sys
import unittest
from pathlib import Path

from build_probe import BUILD, read_elf
from emulate_probe import (
    ProbeEmulator, UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
    UC_ARM_REG_R1, UC_HOOK_CODE,
)

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "protocol"))
from ota_protocol import packet  # noqa: E402

RUNTIME = 0x20010000
BUS = 0x20013000
LINK = 0x20013020
READ_CALLBACK = 0x21000
WRITE_CALLBACK = 0x21010
RESET_CALLBACK = 0x21020
USART3 = 0x40021000


class Usart3LinkTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "usart3-link.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding", "-fno-builtin",
            "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            *(str(HERE / name) for name in (
                "usart3_link.c", "ota_runtime.c", "ota_session.c",
                "ota_model.c", "ota_flash_plan.c")),
            "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.emulator = ProbeEmulator()
        self.emulator.uc.mem_write(self.base, self.code)
        self.emulator.uc.mem_write(
            BUS, struct.pack("<IIIII", READ_CALLBACK | 1,
                             WRITE_CALLBACK | 1, RESET_CALLBACK | 1, 0, 3))
        self.emulator.uc.mem_write(LINK, struct.pack("<II", RUNTIME, BUS))
        self.emulator.uc.hook_add(UC_HOOK_CODE, self._io)
        self.incoming = []
        self.sent = bytearray()
        self.reset_calls = 0
        self.force_timeout = False
        self.error = 0
        self.cr1 = 0
        self.call("ota_runtime_init", r0=RUNTIME, r1=0, r2=0,
                  max_instructions=250000)

    def _io(self, uc, address, size, user_data) -> None:
        if address not in (READ_CALLBACK, WRITE_CALLBACK, RESET_CALLBACK):
            return
        target = uc.reg_read(UC_ARM_REG_R0)
        if address == READ_CALLBACK:
            if target == USART3:
                value = ((0x20 if self.incoming else 0) |
                         (0 if self.force_timeout else 0x40) | self.error)
            elif target == USART3 + 4:
                value = ((self.incoming.pop(0) if self.incoming else 0) << 16)
            elif target == USART3 + 0x0c:
                value = self.cr1
            else:
                value = 0
            uc.reg_write(UC_ARM_REG_R0, value)
        elif address == WRITE_CALLBACK:
            value = uc.reg_read(UC_ARM_REG_R1)
            if target == USART3 + 4:
                self.sent.append(value & 0xff)
            elif target == USART3 + 0x0c:
                self.cr1 = value
                self.error = 0
        else:
            self.reset_calls += 1
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def call(self, name: str, **registers) -> int:
        self.emulator.call(self.symbols[name], **registers)
        value = self.emulator.uc.reg_read(UC_ARM_REG_R0)
        return value if value < 0x80000000 else value - 0x100000000

    def run_incoming(self, data: bytes) -> list[int]:
        self.incoming.extend(data)
        return [self.call("ota_usart3_service", r0=LINK)
                for _ in range(len(data))]

    def test_ping_is_echoed_after_complete_packet(self) -> None:
        request = packet(0xe1)
        self.assertEqual(self.run_incoming(request), [0] * 5 + [1])
        self.assertEqual(self.sent, request)
        self.assertEqual(self.cr1 & 0x88, 0x88)
        self.assertEqual(self.reset_calls, 0)

    def test_stock_rx_callback_byte_and_control_effect(self) -> None:
        stock = ProbeEmulator()
        stock.uc.mem_map(0x40000000, 0x60000)
        stock.uc.mem_write(USART3 + 4, struct.pack("<I", 0x5a0000))
        received = []

        def skip_parser(uc, address, size, user_data):
            if address == 0x10678:
                received.append(uc.reg_read(UC_ARM_REG_R0))
                uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

        stock.uc.hook_add(UC_HOOK_CODE, skip_parser)
        stock.call(0xd9d0)
        self.assertEqual(received, [0x5a])
        self.assertEqual(struct.unpack("<I",
            stock.uc.mem_read(USART3 + 0x0c, 4))[0] & 0x88, 0x88)

    def test_corrupt_packet_never_sends_ack(self) -> None:
        request = bytearray(packet(0xf0, 0x5a))
        request[-1] ^= 0x80
        self.assertEqual(self.run_incoming(request), [0] * 6)
        self.assertEqual(self.sent, b"")

    def test_receive_error_resets_partial_packet(self) -> None:
        self.run_incoming(packet(0xe1)[:3])
        self.error = 0x08
        self.incoming.append(0)
        self.assertEqual(self.call("ota_usart3_service", r0=LINK), -2)
        self.assertEqual(self.cr1 & 0x80000, 0x80000)
        self.incoming.clear()
        self.assertEqual(self.run_incoming(packet(0xe1))[-1], 1)

    def test_transmit_timeout_does_not_reset(self) -> None:
        self.force_timeout = True
        self.assertEqual(self.run_incoming(packet(0xe1))[-1], -1)
        self.assertEqual(self.reset_calls, 0)


if __name__ == "__main__":
    unittest.main()
