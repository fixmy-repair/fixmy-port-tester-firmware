"""Static invariants for the offline second-generation diagnostic image."""

from __future__ import annotations

import struct
import subprocess
import unittest

from build_probe import BUILD, EXPECTED, IMAGE_BASE, STOCK, SYMBOLS, build, read_elf


class ProbeImageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.output = build()

    def test_stock_boot_vectors_and_updater_code_are_unchanged(self) -> None:
        stock = STOCK.read_bytes()[:-16]
        candidate = self.output.read_bytes()[:-16]
        self.assertEqual(candidate[:0x294], stock[:0x294])
        changed = {
            IMAGE_BASE + offset for offset, (old, new) in enumerate(
                zip(stock, candidate)
            ) if old != new
        }
        allowed = {
            address + byte for address, expected in EXPECTED.items()
            for byte in range(len(expected))
        }
        self.assertTrue(changed)
        self.assertTrue(changed <= allowed, changed - allowed)
        self.assertEqual(candidate[0], stock[0])

    def test_extension_and_descriptor_fit_application_region(self) -> None:
        candidate = self.output.read_bytes()
        payload = candidate[:-16]
        address, code, _ = read_elf(BUILD / "hdmi-probe.elf")
        self.assertEqual(payload[address - IMAGE_BASE:address - IMAGE_BASE + len(code)], code)
        self.assertEqual(payload[len(STOCK.read_bytes()) - 16:address - IMAGE_BASE],
                         b"\xff" * (address - IMAGE_BASE - (len(STOCK.read_bytes()) - 16)))
        self.assertLessEqual(IMAGE_BASE + len(payload), 0x28000)
        kind, version, hardware, reserved, size, crc, checksum = struct.unpack(
            "<BBBBIII", candidate[-16:]
        )
        self.assertEqual((kind, version, hardware, reserved), (21, 47, 0, 0))
        self.assertEqual(size, len(payload))
        self.assertEqual(checksum, sum(payload) & 0xffffffff)
        from pathlib import Path
        import sys
        sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "protocol"))
        from ota_protocol import image_crc32
        self.assertEqual(crc, image_crc32(payload))

    def test_patched_calls_reach_the_extension(self) -> None:
        from capstone import CS_ARCH_ARM, CS_MODE_LITTLE_ENDIAN, CS_MODE_THUMB, Cs

        candidate = self.output.read_bytes()[:-16]
        _, _, symbols = read_elf(BUILD / "hdmi-probe.elf")
        disassembler = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_LITTLE_ENDIAN)
        for source, symbol in SYMBOLS.items():
            offset = source - IMAGE_BASE
            instruction, = disassembler.disasm(candidate[offset:offset + 4], source)
            self.assertEqual(instruction.mnemonic, "bl")
            self.assertEqual(int(instruction.op_str.removeprefix("#"), 16),
                             symbols[symbol])

    def test_numeric_renderer_uses_stock_float_calling_convention(self) -> None:
        # A prior soft-float build passed the first value in r0, while the
        # stock renderer consumes it from VFP s0. Keep this binary-level gate.
        attributes = subprocess.check_output(
            ["arm-none-eabi-readelf", "-A", str(BUILD / "hdmi-probe.elf")],
            text=True,
        )
        self.assertIn("Tag_FP_arch: VFPv4-D16", attributes)
        self.assertIn("Tag_ABI_VFP_args: VFP registers", attributes)


if __name__ == "__main__":
    unittest.main()
