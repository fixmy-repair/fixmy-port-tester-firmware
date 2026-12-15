"""Extract selected Python 3.8 bytecode from the supplied PyInstaller updater.

This reads the archive only. It does not execute the updater or contact a port.
"""

from pathlib import Path

from PyInstaller.archive.readers import CArchiveReader


ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "尾插板串口升级工具.exe"
OUTPUT = ROOT / "recovered" / "updater"


def main() -> None:
    archive = CArchiveReader(str(SOURCE))
    pyz = archive.open_embedded_archive("PYZ-00.pyz")
    with SOURCE.open("rb") as handle:
        handle.seek(pyz._start_offset)
        header = handle.read(8)
    if header[:4] != b"PYZ\x00":
        raise ValueError(f"unexpected embedded archive header: {header!r}")
    magic = header[4:8]
    pyc_header = magic + bytes(12)
    OUTPUT.mkdir(parents=True, exist_ok=True)
    for name in ("main", "Ota_Handlers", "Uart_Handlers", "ConfigJson"):
        if name == "main":
            body = archive.extract(name)
        else:
            body = pyz.extract(name, raw=True)
        destination = OUTPUT / f"{name}.pyc"
        destination.write_bytes(pyc_header + body)
        print(f"{destination.relative_to(ROOT)}: {len(body)} bytes, Python magic {magic.hex()}")


if __name__ == "__main__":
    main()
