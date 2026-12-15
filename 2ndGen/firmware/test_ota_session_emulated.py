"""Exercise transport-neutral updater decisions with the vendor packet plan."""

import ctypes
import shutil
import struct
import subprocess
import sys
import unittest
from pathlib import Path

from build_probe import BUILD, read_elf
from emulate_probe import ProbeEmulator, UC_ARM_REG_R0

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "protocol"))
from ota_plan import F0, F1, F2, F3, F4, F5, packet_plan  # noqa: E402
from ota_protocol import STOCK_IMAGE, packet  # noqa: E402


class Session(ctypes.Structure):
    _fields_ = [("image_size", ctypes.c_uint32),
                ("image_checksum", ctypes.c_uint32),
                ("staged_bytes", ctypes.c_uint32),
                ("active", ctypes.c_uint8),
                ("descriptor_valid", ctypes.c_uint8),
                ("final_verified", ctypes.c_uint8),
                ("next_frame", ctypes.c_uint8)]


class OtaSessionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "ota-session.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding", "-fno-builtin",
            "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "ota_model.c"), str(HERE / "ota_session.c"),
            "-o", str(elf),
        ], check=True)
        base, code, cls.symbols = read_elf(elf)
        cls.emulator = ProbeEmulator()
        cls.emulator.uc.mem_write(base, code)

    def setUp(self) -> None:
        self.session_address = 0x20010000
        self.frame_address = 0x20011000
        self.decision_address = 0x20012000
        self.emulator.uc.mem_write(self.session_address,
                                   bytes(ctypes.sizeof(Session)))

    def plan(self, frame: bytes) -> tuple[int, int, int, int]:
        emulator = self.emulator
        emulator.uc.mem_write(self.frame_address, frame)
        emulator.call(self.symbols["ota_session_plan"],
                      r0=self.session_address, r1=self.frame_address,
                      r2=self.decision_address)
        return struct.unpack("<IHBB", emulator.uc.mem_read(
            self.decision_address, 8))

    def complete(self, hardware_ok: int = 1, staged_sum: int = 0) -> int:
        emulator = self.emulator
        emulator.call(self.symbols["ota_session_complete"],
                      r0=self.session_address, r1=self.decision_address,
                      r2=hardware_ok, r3=staged_sum)
        return emulator.uc.reg_read(UC_ARM_REG_R0) & 0xFF

    def state(self) -> Session:
        data = bytes(self.emulator.uc.mem_read(
            self.session_address, ctypes.sizeof(Session)))
        return Session.from_buffer_copy(data)

    def test_full_stock_packet_plan_stages_and_commits(self) -> None:
        image = STOCK_IMAGE.read_bytes()
        payload = image[:-16]
        staged = bytearray()
        for frame in packet_plan(image):
            offset, length, action, status = self.plan(frame)
            command = frame[1]
            if command == F0:
                self.assertEqual(action, 1)
            elif command == F1:
                self.assertEqual((action, status), (0, 0x80))
            elif command == F2:
                self.assertEqual((action, status), (0, 0x82))
            elif command in (F3, F4):
                self.assertEqual(action, 2 if command == F3 else 3)
                self.assertEqual(offset, len(staged))
                self.assertEqual(length, frame[3])
                staged.extend(frame[4:4 + length])
            elif command == F5:
                self.assertEqual(action, 4)
                self.assertEqual(self.state().final_verified, 1)
            actual_sum = sum(staged) & 0xFFFFFFFF if command == F4 else 0
            expected_status = 0x82 if command == F2 else 0x80
            self.assertEqual(self.complete(staged_sum=actual_sum),
                             expected_status, hex(command))
        self.assertEqual(bytes(staged), payload)
        self.assertEqual(self.state().active, 0)

    def test_bad_final_sum_never_enables_boot_commit(self) -> None:
        data = bytes(range(256)) * 3
        descriptor = struct.pack("<BBBBIII", 21, 47, 0, 0,
                                 len(data), 0, sum(data) & 0xFFFFFFFF)
        self.assertEqual(self.plan(packet(F0, 0x5A))[2], 1)
        self.assertEqual(self.complete(), 0x80)
        self.assertEqual(self.plan(packet(F2, 0x5A, descriptor))[3], 0x82)
        for index, offset in enumerate((0, 200, 400)):
            chunk = data[offset:offset + 200]
            self.assertEqual(self.plan(packet(F3, index, chunk))[2], 2)
            self.assertEqual(self.complete(), 0x80)
        final = data[600:]
        self.assertEqual(self.plan(packet(F4, 0xA5, final))[2], 3)
        self.assertEqual(self.complete(staged_sum=(sum(data) + 1) & 0xFFFFFFFF),
                         0xE7)
        self.assertEqual(self.state().final_verified, 0)
        self.assertEqual(self.plan(packet(F5, 0xA5))[2:], (0, 0xE7))
        self.assertEqual(self.complete(), 0xE7)

    def test_failed_erase_invalidates_prior_ready_state(self) -> None:
        ready = Session(768, 123, 768, 1, 1, 1, 4)
        self.emulator.uc.mem_write(self.session_address, bytes(ready))
        self.assertEqual(self.plan(packet(F0, 0x5A))[2], 1)
        self.assertEqual(self.complete(hardware_ok=0), 0xE5)
        self.assertEqual(self.state().active, 0)
        self.assertEqual(self.state().final_verified, 0)

    def test_failed_stage_write_requires_a_fresh_erase(self) -> None:
        active = Session(768, 123, 200, 1, 1, 0, 1)
        self.emulator.uc.mem_write(self.session_address, bytes(active))
        self.assertEqual(self.plan(packet(F3, 1, b"bad"))[2], 2)
        self.assertEqual(self.complete(hardware_ok=0), 0xE5)
        self.assertEqual(self.state().active, 0)
        self.assertEqual(self.plan(packet(F5, 0xA5))[3], 0xEA)

    def test_immediate_statuses_match_stock_dispatcher(self) -> None:
        emulator = self.emulator
        stock_active = 0x20019DDC
        stock_next_frame = 0x1FFF8508
        descriptor = struct.pack("<BBBBIII", 21, 46, 0, 0,
                                 0x400, 0, 123)
        subprocess.run([sys.executable, str(HERE / "build_standalone.py")],
                       check=True, capture_output=True, text=True)
        candidate = (BUILD / "USBFIX-FixMY-gen2-v0.4.7-unverified.bin").read_bytes()

        def stock_status(frame: bytes, active: int) -> int:
            emulator.uc.mem_write(stock_active, bytes((active,)))
            emulator.uc.mem_write(stock_next_frame, b"\x00")
            emulator.uc.mem_write(self.frame_address, frame)
            events = emulator.call(0x1079C, r0=self.frame_address,
                                   execute_dispatch=True)
            sends = [event for event in events if event[0] == "uart_send"]
            self.assertEqual(len(sends), 1, (hex(frame[1]), events))
            return emulator.uc.mem_read(sends[0][1] + 2, 1)[0]

        cases = (
            (packet(F1), 0, 0xEA),
            (packet(F1), 1, 0x80),
            (packet(F1, 2), 1, 0xEB),
            (packet(F2, 0x5A, descriptor), 1, 0x82),
            (packet(F2, 0x5A, candidate[-16:]), 1, 0x82),
            (packet(F3, 2, b"a"), 1, 0xE3),
            (packet(F3, 0, bytes(248)), 1, 0xE4),
            (packet(F4, 0, b"a"), 1, 0xEB),
            (packet(F5, 0), 1, 0xEB),
        )
        for frame, active, expected in cases:
            state = Session(0x400, 123, 0, active, 1, 0, 0)
            emulator.uc.mem_write(self.session_address, bytes(state))
            model_status = self.plan(frame)[3]
            self.assertEqual(model_status, expected, hex(frame[1]))
            self.assertEqual(stock_status(frame, active), expected,
                             hex(frame[1]))


if __name__ == "__main__":
    unittest.main()
