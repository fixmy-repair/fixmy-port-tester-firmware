"""Build updater commands without opening or writing to a serial port.

The desktop updater sends a 1 KiB slice per block at 0x4AA290, using the
frame writer at 0x4A20C0. Scheduling and acknowledgements are separate.
"""

from .frame import Frame, HOST_MARKER


BLOCK_SIZE = 1024


def build_enter_boot_frame(model: int = 4) -> Frame:
    """Build command 2 from mAi.exe 0x4A23A0, without serial I/O.

    Sending the result changes a flash boot flag and enters the bootloader.
    """
    return Frame(HOST_MARKER, model, 2, 0, 0, b"\x00")


def build_size_frame(image: bytes, model: int = 4) -> Frame:
    """The model-4, command-8 file-size announcement at mAi.exe 0x4A23E0."""
    if not image or len(image) > 0xFFFFFFFF:
        raise ValueError("Firmware image size must fit in a nonzero uint32")
    return Frame(HOST_MARKER, model, 8, 0, 0, len(image).to_bytes(4, "little"))


def build_block_frame(image: bytes, index: int, model: int = 4) -> Frame:
    """The model-4, command-3 block frame at mAi.exe 0x4AA290."""
    if not image:
        raise ValueError("Firmware image is empty")
    count = (len(image) + BLOCK_SIZE - 1) // BLOCK_SIZE
    if count > 256:
        raise ValueError("Observed block index is only one byte")
    if not 0 <= index < count:
        raise IndexError("Block index is outside the image")
    start = index * BLOCK_SIZE
    return Frame(HOST_MARKER, model, 3, index, 0, image[start:start + BLOCK_SIZE])
