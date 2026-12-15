"""Run a complete second-generation update through the composed Thumb runtime."""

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
from ota_plan import packet_plan  # noqa: E402
from ota_protocol import (  # noqa: E402
    image_crc32, packet, parse_packets, staged_image_crc16,
)

RUNTIME = 0x20010000
OPS = 0x20013000
FRAME = 0x20014000
RESPONSE = 0x20015000
ERASE_CALLBACK = 0x21000
WRITE_CALLBACK = 0x21010


class OtaRuntimeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "ota-runtime.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding", "-fno-builtin",
            "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            *(str(HERE / name) for name in (
                "ota_runtime.c", "ota_session.c", "ota_model.c",
                "ota_flash_plan.c")),
            "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.emulator = ProbeEmulator()
        self.emulator.uc.mem_map(0x40000, 0x40000)
        self.emulator.uc.mem_write(self.base, self.code)
        self.emulator.uc.mem_write(OPS, struct.pack(
            "<III", ERASE_CALLBACK | 1, WRITE_CALLBACK | 1, 0))
        self.emulator.uc.hook_add(UC_HOOK_CODE, self._io)
        self.erases = []
        self.writes = []
        self.fail_write = False
        self.call("ota_runtime_init", r0=RUNTIME, r1=OPS, r2=0x28000,
                  max_instructions=250000)

    def _io(self, uc, address, size, user_data) -> None:
        if address not in (ERASE_CALLBACK, WRITE_CALLBACK):
            return
        target = uc.reg_read(UC_ARM_REG_R0)
        if address == ERASE_CALLBACK:
            self.erases.append(target)
            uc.mem_write(target, bytes((0xff,)) * 0x2000)
        else:
            if self.fail_write:
                uc.reg_write(UC_ARM_REG_R0, 0)
                uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
                return
            source = uc.reg_read(UC_ARM_REG_R1)
            length = uc.reg_read(UC_ARM_REG_R2)
            self.writes.append((target, length))
            uc.mem_write(target, bytes(uc.mem_read(source, length)))
        uc.reg_write(UC_ARM_REG_R0, 1)
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def call(self, name: str, **registers) -> int:
        self.emulator.call(self.symbols[name], **registers)
        return self.emulator.uc.reg_read(UC_ARM_REG_R0)

    def frame(self, request: bytes) -> bytes:
        self.emulator.uc.mem_write(FRAME, bytes(request))
        size = self.call("ota_runtime_frame", r0=RUNTIME, r1=FRAME,
                         r2=RESPONSE, max_instructions=2_000_000)
        return bytes(self.emulator.uc.mem_read(RESPONSE, size))

    def test_full_update_acks_and_commits_only_after_verified_final(self) -> None:
        payload = bytearray((i * 17) & 0xff for i in range(0x301))
        struct.pack_into("<II", payload, 0, 0x2001c3f0, 0x5009)
        descriptor = struct.pack("<BBBBIII", 21, 47, 0, 0,
                                 len(payload), image_crc32(payload),
                                 sum(payload) & 0xffffffff)
        requests = packet_plan(bytes(payload) + descriptor)
        for request in requests:
            response = self.frame(request)
            self.assertEqual(parse_packets(response),
                             [(request[1], 0x82 if request[1] == 0xf2
                               else 0x80, b"")])
        self.assertEqual(bytes(self.emulator.uc.mem_read(0x28000,
                                                        len(payload))), payload)
        self.assertEqual(self.erases,
                         [0x28000 + i * 0x2000 for i in range(18)])
        self.assertEqual(self.writes, [(0x28000, 0x304), (0x7f000, 8)])
        self.assertEqual(self.frame(packet(0xf1)), b"")

    def test_current_standalone_image_crosses_sectors_without_touching_boot(self) -> None:
        subprocess.run([sys.executable, str(HERE / "build_standalone.py")],
                       check=True, capture_output=True, text=True)
        image = (BUILD / "USBFIX-FixMY-gen2-v0.4.7-unverified.bin").read_bytes()
        payload = image[:-16]
        self.assertGreater(len(payload), 0x8000)
        self.emulator.uc.mem_write(0, b"\xa7" * 0x5000)
        for request in packet_plan(image):
            response = self.frame(request)
            self.assertEqual(parse_packets(response),
                             [(request[1], 0x82 if request[1] == 0xf2
                               else 0x80, b"")],
                             f"command=0x{request[1]:02x} frame={request[2]}")
        self.assertEqual(bytes(self.emulator.uc.mem_read(0, 0x5000)),
                         b"\xa7" * 0x5000)
        self.assertEqual(bytes(self.emulator.uc.mem_read(0x28000,
                                                        len(payload))), payload)
        self.assertEqual(self.erases,
                         [0x28000 + i * 0x2000 for i in range(18)])
        staged_sectors = (len(payload) + 0x1fff) // 0x2000
        self.assertEqual([address for address, _ in self.writes],
                         [0x28000 + i * 0x2000
                          for i in range(staged_sectors)] + [0x7f000])
        self.assertEqual(self.frame(packet(0xe1)), b"")

    def test_full_stock_image_stages_without_touching_boot(self) -> None:
        image = (HERE.parent / "升级固件" / "USBFIX_V0.4.6.bin").read_bytes()
        payload = image[:-16]
        self.assertGreater(len(payload), 0x10000)
        self.emulator.uc.mem_write(0, b"\xa7" * 0x5000)
        for request in packet_plan(image):
            response = self.frame(request)
            self.assertEqual(parse_packets(response),
                             [(request[1], 0x82 if request[1] == 0xf2
                               else 0x80, b"")],
                             f"command=0x{request[1]:02x} frame={request[2]}")
        self.assertEqual(bytes(self.emulator.uc.mem_read(0, 0x5000)),
                         b"\xa7" * 0x5000)
        self.assertEqual(bytes(self.emulator.uc.mem_read(0x28000,
                                                        len(payload))), payload)
        expected_record = (b"\x5a" +
                           struct.pack("<HI", staged_image_crc16(payload),
                                       len(payload)) + b"\x00")
        self.assertEqual(bytes(self.emulator.uc.mem_read(0x7f000, 8)),
                         expected_record)

    def test_corrupt_crc_does_not_erase(self) -> None:
        request = bytearray(packet(0xf0, 0x5a))
        request[-1] ^= 1
        self.assertEqual(self.frame(request), b"")
        self.assertEqual(self.erases, [])

    def test_e1_byte_feed_echoes_stock_ping(self) -> None:
        request = packet(0xe1)
        for byte in request[:-1]:
            self.assertEqual(self.call("ota_runtime_feed", r0=RUNTIME,
                                       r1=byte, r2=RESPONSE), 0)
        self.assertEqual(self.call("ota_runtime_feed", r0=RUNTIME,
                                   r1=request[-1], r2=RESPONSE), 6)
        self.assertEqual(bytes(self.emulator.uc.mem_read(RESPONSE, 6)),
                         request)

    def test_byte_feed_accepts_maximum_vendor_data_packets(self) -> None:
        payload = bytearray((i * 23) & 0xff for i in range(0x301))
        struct.pack_into("<II", payload, 0, 0x2001c3f0, 0x5009)
        descriptor = struct.pack("<BBBBIII", 21, 47, 0, 0,
                                 len(payload), image_crc32(payload),
                                 sum(payload) & 0xffffffff)
        for request in packet_plan(bytes(payload) + descriptor):
            for byte in request[:-1]:
                self.assertEqual(self.call("ota_runtime_feed", r0=RUNTIME,
                                           r1=byte, r2=RESPONSE), 0)
            self.assertEqual(self.call("ota_runtime_feed", r0=RUNTIME,
                                       r1=request[-1], r2=RESPONSE), 6)
            response = bytes(self.emulator.uc.mem_read(RESPONSE, 6))
            self.assertEqual(parse_packets(response),
                             [(request[1], 0x82 if request[1] == 0xf2
                               else 0x80, b"")])
        self.assertEqual(bytes(self.emulator.uc.mem_read(0x28000,
                                                        len(payload))), payload)

    def test_f0_byte_feed_erases_only_after_crc_arrives(self) -> None:
        request = packet(0xf0, 0x5a)
        for byte in request[:-1]:
            self.assertEqual(self.call("ota_runtime_feed", r0=RUNTIME,
                                       r1=byte, r2=RESPONSE), 0)
            self.assertEqual(self.erases, [])
        self.assertEqual(self.call("ota_runtime_feed", r0=RUNTIME,
                                   r1=request[-1], r2=RESPONSE), 6)
        self.assertEqual(parse_packets(bytes(self.emulator.uc.mem_read(
            RESPONSE, 6))), [(0xf0, 0x80, b"")])
        self.assertEqual(len(self.erases), 18)

    def test_failed_stage_write_cannot_commit(self) -> None:
        self.assertEqual(parse_packets(self.frame(packet(0xf0, 0x5a))),
                         [(0xf0, 0x80, b"")])
        payload = bytes((0x42,)) * 0x301
        descriptor = struct.pack("<BBBBIII", 21, 47, 0, 0,
                                 len(payload), image_crc32(payload),
                                 sum(payload))
        self.assertEqual(parse_packets(self.frame(packet(0xf2, 0x5a,
                                                     descriptor))),
                         [(0xf2, 0x82, b"")])
        for index, offset in enumerate((0, 200, 400)):
            self.assertEqual(parse_packets(self.frame(packet(
                0xf3, index, payload[offset:offset + 200]))),
                [(0xf3, 0x80, b"")])
        self.fail_write = True
        self.assertEqual(parse_packets(self.frame(packet(0xf4, 0xa5,
                                                     payload[600:]))),
                         [(0xf4, 0xe5, b"")])
        self.assertEqual(parse_packets(self.frame(packet(0xf5, 0xa5))),
                         [(0xf5, 0xea, b"")])
        self.assertEqual(self.writes, [])


if __name__ == "__main__":
    unittest.main()
