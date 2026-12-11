"""USB serial frame codec reconstructed from both shipped binaries.

The desktop encoder is at mAi.exe 0x4A0B30. The device parser is at firmware
0x1D094, and its XOR helper is at 0x102EC. This module does not open a port.
"""

from dataclasses import dataclass


FRAME_MARKER = 0xDA
HOST_MARKER = FRAME_MARKER
DEVICE_MARKER = FRAME_MARKER
HEADER_SIZE = 8
MAX_PAYLOAD = 0xFFFF


def payload_xor(payload: bytes) -> int:
    """Return the XOR of a nonempty payload, matching firmware 0x102EC."""
    if not payload:
        raise ValueError("The observed encoder and decoder require a payload")
    value = 0
    for item in payload:
        value ^= item
    return value


@dataclass(frozen=True)
class Frame:
    marker: int
    model: int
    command: int
    arg0: int
    arg1: int
    payload: bytes

    def encode(self) -> bytes:
        if self.marker != FRAME_MARKER:
            raise ValueError("Unknown marker")
        for field in (self.model, self.command, self.arg0, self.arg1):
            if not 0 <= field <= 0xFF:
                raise ValueError("Header fields must fit in one byte")
        if not 1 <= len(self.payload) <= MAX_PAYLOAD:
            raise ValueError("Payload length must be 1..65535")
        return bytes(
            (
                self.marker,
                len(self.payload) & 0xFF,
                len(self.payload) >> 8,
                self.model,
                self.command,
                self.arg0,
                self.arg1,
                payload_xor(self.payload),
            )
        ) + self.payload


def decode_exact(data: bytes) -> Frame:
    """Decode one complete frame. Reject prefixes, trailing bytes, and bad XOR."""
    if len(data) < HEADER_SIZE:
        raise ValueError("Frame is shorter than its header")
    if data[0] != FRAME_MARKER:
        raise ValueError("Unknown frame marker")
    length = data[1] | data[2] << 8
    if length == 0:
        raise ValueError("Empty payload is not supported by the observed code")
    if len(data) != HEADER_SIZE + length:
        raise ValueError("Frame length does not match header")
    payload = data[HEADER_SIZE:]
    if data[7] != payload_xor(payload):
        raise ValueError("Payload XOR check failed")
    return Frame(data[0], data[3], data[4], data[5], data[6], payload)
