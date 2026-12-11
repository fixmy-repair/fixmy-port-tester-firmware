import unittest

from protocol.frame import Frame, HOST_MARKER, decode_exact
from protocol.transfer import build_block_frame, build_enter_boot_frame, build_size_frame


class FrameTests(unittest.TestCase):
    def test_enter_boot_command_vector(self):
        # mAi.exe 0x4A23A0: one zero byte, model 4, command 2.
        packet = build_enter_boot_frame()
        self.assertEqual(packet.encode().hex(), "da0100040200000000")
        self.assertEqual(decode_exact(packet.encode()), packet)

    def test_firmware_size_command_vector(self):
        # mAi.exe 0x4A23E0 sends command 8, model 4, four LE size bytes.
        size = 180424
        packet = Frame(HOST_MARKER, 4, 8, 0, 0, size.to_bytes(4, "little"))
        self.assertEqual(packet.encode().hex(), "da0400040800000ac8c00200")
        self.assertEqual(decode_exact(packet.encode()), packet)

    def test_bad_xor_is_rejected(self):
        packet = bytearray(Frame(HOST_MARKER, 4, 8, 0, 0, b"ABCD").encode())
        packet[-1] ^= 1
        with self.assertRaisesRegex(ValueError, "XOR"):
            decode_exact(bytes(packet))

    def test_extra_bytes_are_rejected(self):
        packet = Frame(HOST_MARKER, 4, 8, 0, 0, b"X").encode()
        with self.assertRaisesRegex(ValueError, "length"):
            decode_exact(packet + b"Y")

    def test_block_slicing_round_trip(self):
        image = bytes(range(256)) * 704 + bytes(range(200))
        self.assertEqual(len(image), 180424)
        self.assertEqual(build_size_frame(image).encode().hex(), "da0400040800000ac8c00200")
        frames = [build_block_frame(image, index) for index in range(177)]
        self.assertEqual([len(frame.payload) for frame in frames], [1024] * 176 + [200])
        self.assertEqual([frame.arg0 for frame in frames], list(range(177)))
        self.assertTrue(all(frame.command == 3 and frame.arg1 == 0 for frame in frames))
        self.assertEqual(b"".join(decode_exact(frame.encode()).payload for frame in frames), image)

    def test_block_index_bounds(self):
        with self.assertRaises(IndexError):
            build_block_frame(b"A" * 1025, 2)

    def test_device_block_ack_frame(self):
        packet = Frame(HOST_MARKER, 4, 3, 176, 1, b"Y")
        self.assertEqual(packet.encode().hex(), "da01000403b0015959")
        self.assertEqual(decode_exact(packet.encode()), packet)


if __name__ == "__main__":
    unittest.main()
