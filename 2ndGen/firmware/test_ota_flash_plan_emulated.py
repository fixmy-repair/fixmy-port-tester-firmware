"""Check bounded Gen 2 flash requests with emulated erase/write callbacks."""

import shutil
import struct
import subprocess
import sys
import unittest
from pathlib import Path

from build_probe import BUILD, read_elf
from emulate_probe import (
    ProbeEmulator, UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
    UC_ARM_REG_R1, UC_ARM_REG_R2, UC_HOOK_CODE,
)

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "protocol"))
from ota_plan import F0, F1, F2, F3, F4, F5, packet_plan  # noqa: E402
from ota_protocol import STOCK_IMAGE, staged_image_crc16  # noqa: E402
WRITER = 0x20010000
OPS = 0x20013000
DATA = 0x20014000
ERASE_CALLBACK = 0x21000
WRITE_CALLBACK = 0x21010


class OtaFlashPlanTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "ota-flash-plan.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding", "-fno-builtin",
            "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "ota_flash_plan.c"),
            str(HERE / "ota_model.c"), str(HERE / "ota_session.c"),
            "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.emulator = ProbeEmulator()
        self.emulator.uc.mem_map(0x40000, 0x40000)
        self.emulator.uc.mem_write(self.base, self.code)
        self.emulator.uc.mem_write(
            OPS, struct.pack("<III", ERASE_CALLBACK | 1,
                             WRITE_CALLBACK | 1, 0))
        self.erases = []
        self.writes = []
        self.fail_write = False
        self.emulator.uc.hook_add(UC_HOOK_CODE, self._callback)

    def _callback(self, uc, address, size, user_data) -> None:
        if address == ERASE_CALLBACK:
            sector = uc.reg_read(UC_ARM_REG_R0)
            self.erases.append(sector)
            uc.mem_write(sector, bytes((0xFF,)) * 0x2000)
        elif address == WRITE_CALLBACK:
            target = uc.reg_read(UC_ARM_REG_R0)
            source = uc.reg_read(UC_ARM_REG_R1)
            length = uc.reg_read(UC_ARM_REG_R2)
            self.writes.append((target, length))
            if self.fail_write:
                uc.reg_write(UC_ARM_REG_R0, 0)
                uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
                return
            self.assertEqual(target % 4, 0)
            self.assertEqual(length % 4, 0)
            uc.mem_write(target, bytes(uc.mem_read(source, length)))
        else:
            return
        uc.reg_write(UC_ARM_REG_R0, 1)
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def call(self, name: str, **registers) -> int:
        self.emulator.call(self.symbols[name], **registers)
        return self.emulator.uc.reg_read(UC_ARM_REG_R0)

    def test_erase_and_unaligned_sector_boundary_stay_in_staging(self) -> None:
        self.assertEqual(self.call("ota_erase_stage", r0=OPS), 1)
        self.assertEqual(self.erases,
                         [0x28000 + i * 0x2000 for i in range(18)])
        self.call("ota_stage_start", r0=WRITER)
        payload = bytes(range(256)) * 32 + b"Z"
        for offset in range(0, len(payload), 200):
            chunk = payload[offset:offset + 200]
            self.emulator.uc.mem_write(DATA, chunk)
            self.assertEqual(self.call("ota_stage_append", r0=WRITER,
                                       r1=DATA, r2=len(chunk), r3=OPS), 1)
        self.assertEqual(self.call("ota_stage_finish", r0=WRITER,
                                   r1=len(payload), r2=OPS), 1)
        self.assertEqual(self.writes, [(0x28000, 0x2000), (0x2A000, 4)])
        self.assertEqual(bytes(self.emulator.uc.mem_read(0x28000,
                                                       len(payload))), payload)
        self.assertEqual(bytes(self.emulator.uc.mem_read(
            0x28000 + len(payload), 3)), b"\xff" * 3)
        self.assertTrue(all(0x28000 <= address < 0x4C000
                            for address, _ in self.writes))

    def test_failed_program_aborts_writer(self) -> None:
        self.call("ota_stage_start", r0=WRITER)
        self.fail_write = True
        self.emulator.uc.mem_write(DATA, bytes((0xA5,)) * 0x2000)
        self.assertEqual(self.call("ota_stage_append", r0=WRITER,
                                   r1=DATA, r2=0x2000, r3=OPS,
                                   max_instructions=2_000_000), 0)
        self.assertEqual(self.emulator.uc.mem_read(WRITER + 10, 1)[0], 0)
        self.assertEqual(self.call("ota_stage_finish", r0=WRITER,
                                   r1=0x2000, r2=OPS), 0)

    def test_boot_record_write_has_fixed_address_and_length(self) -> None:
        record_address = DATA
        record = bytes.fromhex("5a e5 9d 64 03 01 00 00")
        self.emulator.uc.mem_write(record_address, record)
        self.assertEqual(self.call("ota_write_boot_record",
                                   r0=record_address, r1=OPS), 1)
        self.assertEqual(self.writes, [(0x7F000, 8)])
        self.assertEqual(bytes(self.emulator.uc.mem_read(0x7F000, 8)), record)

    def test_complete_stock_image_update_pipeline_offline(self) -> None:
        image = STOCK_IMAGE.read_bytes()
        payload = image[:-16]
        session = 0x20016000
        decision = 0x20016020
        frame_address = 0x20017000
        record_address = 0x20018000
        check_address = 0x20018020
        self.emulator.uc.mem_write(session, bytes(16))
        for frame in packet_plan(image):
            command = frame[1]
            self.emulator.uc.mem_write(frame_address, frame)
            self.call("ota_session_plan", r0=session, r1=frame_address,
                      r2=decision)
            offset, length, action, status = struct.unpack(
                "<IHBB", self.emulator.uc.mem_read(decision, 8))
            hardware_ok = 1
            staged_sum = 0
            if command == F0:
                self.assertEqual(action, 1)
                hardware_ok = self.call("ota_erase_stage", r0=OPS)
                self.call("ota_stage_start", r0=WRITER)
            elif command == F1:
                self.assertEqual((action, status), (0, 0x80))
            elif command == F2:
                self.assertEqual((action, status), (0, 0x82))
            elif command in (F3, F4):
                self.assertEqual(action, 2 if command == F3 else 3)
                self.assertEqual(offset + 0x28000,
                                 0x28000 + struct.unpack("<I",
                                     self.emulator.uc.mem_read(WRITER + 4, 4))[0])
                self.emulator.uc.mem_write(DATA, frame[4:4 + length])
                hardware_ok = self.call("ota_stage_append", r0=WRITER,
                                        r1=DATA, r2=length, r3=OPS)
                if command == F4 and hardware_ok:
                    hardware_ok = self.call("ota_stage_finish", r0=WRITER,
                                            r1=len(payload), r2=OPS)
                    if hardware_ok:
                        staged_sum = self.call(
                            "ota_byte_sum", r0=0x28000, r1=len(payload),
                            max_instructions=2_000_000)
            elif command == F5:
                self.assertEqual(action, 4)
                self.emulator.uc.mem_write(check_address, struct.pack(
                    "<III", len(payload), len(payload), sum(payload)))
                hardware_ok = self.call(
                    "ota_prepare_boot_record", r0=record_address,
                    r1=0x28000, r2=check_address,
                    max_instructions=2_000_000)
                if hardware_ok:
                    hardware_ok = self.call("ota_write_boot_record",
                                            r0=record_address, r1=OPS)
            actual_status = self.call("ota_session_complete", r0=session,
                                      r1=decision, r2=hardware_ok,
                                      r3=staged_sum) & 0xFF
            self.assertEqual(actual_status,
                             0x82 if command == F2 else 0x80,
                             hex(command))
        self.assertEqual(bytes(self.emulator.uc.mem_read(0x28000,
                                                       len(payload))), payload)
        expected_record = (b"\x5a" + struct.pack(
            "<HI", staged_image_crc16(payload), len(payload)) + b"\x00")
        self.assertEqual(bytes(self.emulator.uc.mem_read(0x7F000, 8)),
                         expected_record)
        self.assertEqual(self.erases,
                         [0x28000 + i * 0x2000 for i in range(18)])
        self.assertTrue(all(0x28000 <= address < 0x4C000 or
                            (address, length) == (0x7F000, 8)
                            for address, length in self.writes))


if __name__ == "__main__":
    unittest.main()
