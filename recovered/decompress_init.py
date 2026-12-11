"""Recover the original application's initialized SRAM from Tail-YCS.bin.

The reset path calls the Thumb decompressor at 0xE304 with the descriptor at
0x39DBC: compressed input 0x39DF8, SRAM destination 0x1FFF8000, 0x4A8 bytes.
The compressed stream ends at the image boundary 0x3A0C8. Nothing here reads
or writes the connected device.
"""

from pathlib import Path
import hashlib
import struct


ROOT = Path(__file__).resolve().parent.parent
IMAGE = ROOT / "resources" / "Tail-YCS.bin"
OUTPUT = ROOT / "recovered" / "initialized_ram.bin"
TABLE_OUTPUT = ROOT / "recovered" / "state_dispatch.tsv"
PIN_LABEL_OUTPUT = ROOT / "recovered" / "type_c_pin_labels.tsv"
BASE = 0xE000
RAM_BASE = 0x1FFF8000
EXPECTED_SHA256 = "0901d3b9d4e3b1c183e06f95b6c55267b4867f0a1583114b585e64f3842c39a0"


def read_word(image: bytes, address: int) -> int:
    return struct.unpack_from("<I", image, address - BASE)[0]


def decompress(image: bytes) -> bytes:
    start = read_word(image, 0x39DBC)
    destination = read_word(image, 0x39DC0)
    size = read_word(image, 0x39DC4)
    entry = read_word(image, 0x39DC8)
    end = read_word(image, 0x39DCC)
    if (start != 0x39DF8 or destination != RAM_BASE or size != 0x4A8 or entry != 0xE304):
        raise ValueError("Unexpected startup decompression descriptor")
    if end != BASE + len(image):
        raise ValueError("Compressed stream does not end at image boundary")
    source = start - BASE
    output = bytearray()
    while len(output) < size:
        if source >= len(image):
            raise ValueError("Compressed stream ended early")
        control = image[source]
        source += 1
        literal_count = control & 7
        if literal_count == 0:
            literal_count = image[source]
            source += 1
        run_count = control >> 4
        if run_count == 0:
            run_count = image[source]
            source += 1
        literal_count -= 1
        if literal_count < 0 or source + literal_count > len(image):
            raise ValueError("Invalid literal count")
        output.extend(image[source : source + literal_count])
        source += literal_count
        if control & 8:
            distance = image[source]
            source += 1
            if distance == 0 or distance > len(output):
                raise ValueError("Invalid back-reference distance")
            for _ in range(run_count + 2):
                output.append(output[-distance])
        else:
            output.extend(bytes(run_count))
        if len(output) > size:
            raise ValueError("Decompressed beyond declared SRAM length")
    if source != len(image):
        raise ValueError(f"{len(image) - source} compressed bytes unconsumed")
    return bytes(output)


def main() -> None:
    image = IMAGE.read_bytes()
    if hashlib.sha256(image).hexdigest() != EXPECTED_SHA256:
        raise SystemExit("Unexpected firmware image SHA256")
    data = decompress(image)
    OUTPUT.write_bytes(data)
    print(f"Recovered {len(data)} initialized SRAM bytes at 0x{RAM_BASE:08X}")
    rows = ["index\tstored_id\tevent_handler\tdraw_handler"]
    for index in range(34):
        state, event = struct.unpack_from("<II", data, 0x64 + index * 8)
        draw_state, draw = struct.unpack_from("<II", data, 0x174 + index * 8)
        if state != draw_state:
            raise ValueError(f"State table pairing mismatch at {index}")
        note = " (stored id differs)" if state != index else ""
        print(f"{index:2d} event=0x{event:08X} draw=0x{draw:08X}{note}")
        rows.append(f"{index}\t{state}\t0x{event:08X}\t0x{draw:08X}")
    TABLE_OUTPUT.write_text("\n".join(rows) + "\n", encoding="ascii")
    # FUN_1C1BC indexes this 24-entry (row ID, flash string pointer) table.
    # It was compressed into initialized SRAM, so raw strings lose row order.
    pin_rows = ["row\tstored_id\tflash_string\tlabel"]
    for row in range(24):
        stored_id, pointer = struct.unpack_from("<II", data, 0x288 + row * 8)
        if stored_id != row or not BASE <= pointer < BASE + len(image):
            raise ValueError(f"Unexpected Type-C label entry {row}")
        raw = image[pointer - BASE : pointer - BASE + 8].split(b"\0", 1)[0]
        label = raw.decode("ascii").strip()
        pin_rows.append(f"{row}\t{stored_id}\t0x{pointer:08X}\t{label}")
    PIN_LABEL_OUTPUT.write_text("\n".join(pin_rows) + "\n", encoding="ascii")
    print(f"Recovered {len(pin_rows) - 1} ordered Type-C pin labels")


if __name__ == "__main__":
    main()
