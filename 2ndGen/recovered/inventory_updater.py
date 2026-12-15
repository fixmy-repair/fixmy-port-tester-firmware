"""Inventory the supplied updater without running it or opening a serial port."""

from pathlib import Path
from tempfile import TemporaryDirectory

from PyInstaller.archive.readers import CArchiveReader
from xdis.load import load_module


ROOT = Path(__file__).resolve().parents[1]
ARCHIVE = ROOT / "尾插板串口升级工具.exe"
IMAGE_SUFFIXES = (".bin", ".hex", ".dfu", ".img", ".elf", ".s19", ".mot")


def literals(code):
    pending = [code]
    while pending:
        current = pending.pop()
        for value in current.co_consts:
            if hasattr(value, "co_consts"):
                pending.append(value)
            elif isinstance(value, (bytes, str)):
                yield current.co_name, value


def main():
    archive = CArchiveReader(str(ARCHIVE))
    candidates = [
        (name, item[2])
        for name, item in archive.toc.items()
        if name.lower().endswith(IMAGE_SUFFIXES)
    ]
    print(f"Archive entries: {len(archive.toc)}")
    print(f"Named firmware image resources: {candidates}")
    pyz = archive.open_embedded_archive("PYZ-00.pyz")
    with ARCHIVE.open("rb") as source:
        source.seek(pyz._start_offset)
        header = source.read(8)
    if header[:4] != b"PYZ\x00":
        raise ValueError("invalid embedded PYZ header")
    with TemporaryDirectory() as directory:
        bytecode = Path(directory) / "Ota_Handlers.pyc"
        bytecode.write_bytes(header[4:8] + bytes(12) + pyz.extract("Ota_Handlers", raw=True))
        code = load_module(str(bytecode))[3]
    entries = list(literals(code))
    largest = sorted(
        ((len(value), owner, type(value).__name__) for owner, value in entries),
        reverse=True,
    )[:5]
    print(f"OTA bytecode string/bytes literals: {len(entries)}")
    print(f"Largest OTA literals (length, function, type): {largest}")


if __name__ == "__main__":
    main()
