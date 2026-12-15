"""Compare application-side updater source with the stock Thumb routines."""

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
from ota_protocol import STOCK_IMAGE, crc16, packet, staged_image_crc16  # noqa: E402


class OtaModelTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "ota-model.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding", "-fno-builtin",
            "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "ota_model.c"), "-o", str(elf),
        ], check=True)
        base, code, cls.symbols = read_elf(elf)
        cls.emulator = ProbeEmulator()
        cls.emulator.uc.mem_write(base, code)

    def test_packet_crc_matches_stock_code(self) -> None:
        emulator = self.emulator
        body_address = 0x20010000
        for command, frame, data in (
            (0xE1, 0, b""), (0xF0, 0x5A, b""),
            (0xF2, 0x5A, bytes(range(16))),
            (0xF3, 7, bytes(range(200))),
        ):
            body = bytes((0xA5, command, frame, len(data))) + data
            emulator.uc.mem_write(body_address, body)
            emulator.call(0xE608, r0=body_address, r1=len(body),
                          r2=0xFF - command)
            stock = emulator.uc.reg_read(UC_ARM_REG_R0) & 0xFFFF
            emulator.call(self.symbols["ota_packet_crc16"],
                          r0=body_address, r1=len(body), r2=command)
            model = emulator.uc.reg_read(UC_ARM_REG_R0) & 0xFFFF
            self.assertEqual(model, stock, hex(command))
            self.assertEqual(model, crc16(body, command), hex(command))

    def test_uart_stream_acceptance_matches_stock_parser(self) -> None:
        class Rx(ctypes.Structure):
            _fields_ = [("used", ctypes.c_uint16),
                        ("frame", ctypes.c_uint8 * 261)]

        emulator = self.emulator
        rx_address = 0x20013000
        stock_active = 0x1FFF8504
        stock_count = 0x1FFF8505
        stock_buffer = 0x20019CCA
        frames = [
            packet(0xE1), packet(0xF0, 0x5A),
            packet(0xF2, 0x5A, bytes(range(16))),
            packet(0xF3, 7, bytes(range(200))),
            packet(0xF4, 0xA5, b"abcd"),
            packet(0xFA), packet(0xD0),
        ]
        bad = bytearray(packet(0xF1))
        bad[-1] ^= 1
        frames.append(bytes(bad))
        for frame in frames:
            emulator.uc.mem_write(stock_active, b"\x00")
            emulator.uc.mem_write(stock_count, b"\x00")
            emulator.uc.mem_write(rx_address, bytes(ctypes.sizeof(Rx)))
            events = []
            status = 0
            for byte in b"\x00\x53" + frame:
                events.extend(emulator.call(0x10678, r0=byte))
                emulator.call(self.symbols["ota_rx_feed"],
                              r0=rx_address, r1=byte)
                status = emulator.uc.reg_read(UC_ARM_REG_R0)
            if frame == bytes(bad):
                expected_status = -1
                expected_name = None
            elif frame[1] == 0xE1:
                expected_status = 2
                expected_name = "uart_send"
            elif frame[1] == 0xD0:
                expected_status = -2
                expected_name = None
            else:
                expected_status = 1
                expected_name = "ota_dispatch"
            self.assertEqual(ctypes.c_int32(status).value, expected_status,
                             hex(frame[1]))
            observed = [event[0] for event in events
                        if event[0] in ("uart_send", "ota_dispatch")]
            self.assertEqual(observed,
                             [] if expected_name is None else [expected_name],
                             hex(frame[1]))
            if expected_name is not None:
                self.assertEqual(bytes(emulator.uc.mem_read(
                    rx_address + Rx.frame.offset, len(frame))), frame)
                self.assertEqual(bytes(emulator.uc.mem_read(
                    stock_buffer, len(frame))), frame)

    def test_uart_stream_recovers_after_damaged_frame(self) -> None:
        emulator = self.emulator
        rx_address = 0x20013000
        emulator.uc.mem_write(rx_address, bytes(264))
        emulator.uc.mem_write(0x1FFF8504, b"\x00\x00")
        damaged = bytearray(packet(0xF1))
        damaged[-1] ^= 1
        statuses = []
        stock_dispatches = 0
        for byte in b"\x45" + damaged + packet(0xF1):
            events = emulator.call(0x10678, r0=byte)
            stock_dispatches += sum(event[0] == "ota_dispatch"
                                    for event in events)
            emulator.call(self.symbols["ota_rx_feed"],
                          r0=rx_address, r1=byte)
            status = ctypes.c_int32(
                emulator.uc.reg_read(UC_ARM_REG_R0)).value
            if status:
                statuses.append(status)
        self.assertEqual(statuses, [-1, 1])
        self.assertEqual(stock_dispatches, 1)

    def test_source_parser_handles_maximum_length_without_index_wrap(self) -> None:
        emulator = self.emulator
        rx_address = 0x20013000
        emulator.uc.mem_write(rx_address, bytes(264))
        frame = packet(0xF3, 0, bytes(range(255)))
        for byte in frame[:-1]:
            emulator.call(self.symbols["ota_rx_feed"],
                          r0=rx_address, r1=byte)
            self.assertEqual(emulator.uc.reg_read(UC_ARM_REG_R0), 0)
        emulator.call(self.symbols["ota_rx_feed"],
                      r0=rx_address, r1=frame[-1])
        self.assertEqual(emulator.uc.reg_read(UC_ARM_REG_R0), 1)

    def test_staged_crc_and_boot_record_for_stock_image(self) -> None:
        emulator = self.emulator
        payload = STOCK_IMAGE.read_bytes()[:-16]
        emulator.uc.mem_write(0x28000, payload)
        emulator.call(0xE648, r0=0x28000, r1=len(payload) & 0xFFFF,
                      r2=0x7C)
        stock = emulator.uc.reg_read(UC_ARM_REG_R0) & 0xFFFF
        emulator.call(self.symbols["ota_staged_crc16"],
                      r0=0x28000, r1=len(payload))
        model = emulator.uc.reg_read(UC_ARM_REG_R0) & 0xFFFF
        self.assertEqual(model, stock)
        self.assertEqual(model, staged_image_crc16(payload))

        check_address = 0x20012000
        record_address = 0x20011000
        checksum = sum(payload) & 0xFFFFFFFF
        emulator.uc.mem_write(check_address,
                              struct.pack("<III", len(payload), len(payload),
                                          checksum))
        emulator.uc.mem_write(record_address, bytes((0xAA,)) * 8)
        emulator.call(self.symbols["ota_prepare_boot_record"],
                      r0=record_address, r1=0x28000, r2=check_address,
                      max_instructions=2_000_000)
        self.assertEqual(emulator.uc.reg_read(UC_ARM_REG_R0), 1)
        expected = b"\x5a" + struct.pack("<HI", stock, len(payload)) + b"\x00"
        self.assertEqual(bytes(emulator.uc.mem_read(record_address, 8)),
                         expected)

    def test_bad_checksum_cannot_prepare_boot_record(self) -> None:
        emulator = self.emulator
        payload = STOCK_IMAGE.read_bytes()[:-16]
        emulator.uc.mem_write(0x28000, payload)
        check_address = 0x20012000
        record_address = 0x20011000
        sentinel = bytes((0xAA,)) * 8
        for staged_size, expected_size, checksum in (
            (len(payload), len(payload), (sum(payload) + 1) & 0xFFFFFFFF),
            (len(payload), len(payload) - 1, sum(payload) & 0xFFFFFFFF),
            (0x23001, 0x23001, 0),
        ):
            emulator.uc.mem_write(record_address, sentinel)
            emulator.uc.mem_write(check_address, struct.pack(
                "<III", staged_size, expected_size, checksum))
            emulator.call(self.symbols["ota_prepare_boot_record"],
                          r0=record_address, r1=0x28000, r2=check_address,
                          max_instructions=2_000_000)
            self.assertEqual(emulator.uc.reg_read(UC_ARM_REG_R0), 0)
            self.assertEqual(bytes(emulator.uc.mem_read(record_address, 8)),
                             sentinel)


if __name__ == "__main__":
    unittest.main()
