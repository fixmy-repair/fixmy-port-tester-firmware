"""Extract the original firmware's bitmap tables and GBK menu text.

The literal pool of the text routines at 0x16028-0x16464 contains these
addresses.  The output is committed so an offline build need not transform
the supplied binary.  Re-run after checking that the input is the same image.
"""

from pathlib import Path
import hashlib
import struct


ROOT = Path(__file__).resolve().parent.parent
IMAGE = ROOT / "resources" / "Tail-YCS.bin"
OUTPUT = ROOT / "firmware" / "src" / "ycs_fonts.inc"
ICON_OUTPUT = ROOT / "firmware" / "src" / "ycs_settings_icons.inc"
MONITOR_OUTPUT = ROOT / "firmware" / "src" / "ycs_monitor_icons.inc"
CONNECTOR_OUTPUT = ROOT / "firmware" / "src" / "ycs_connector_art.inc"
ABOUT_OUTPUT = ROOT / "firmware" / "src" / "ycs_about_art.inc"
MENU_TEXT_OUTPUT = ROOT / "firmware" / "src" / "ycs_menu_text.inc"
BASE = 0xE000
EXPECTED_SHA256 = "0901d3b9d4e3b1c183e06f95b6c55267b4867f0a1583114b585e64f3842c39a0"

TABLES = (
    ("font_8x16", 0x161E0, 95 * 16),
    ("font_6x12", 0x1615C, 95 * 12),
    ("font_12x24", 0x160D4, 95 * 48),
    ("font_24x48", 0x164E8, 95 * 144),
    ("han_16x16", 0x1629C, 70 * 34),
    ("han_24x24", 0x16374, 54 * 74),
)

SETTINGS_ICONS = (
    ("settings_display_icon", 0x19BBC, 17 * 20 * 2),
    ("settings_language_icon", 0x19BC0, 22 * 22 * 2),
    ("settings_reset_icon", 0x19BC4, 18 * 18 * 2),
    ("settings_about_icon", 0x19BC8, 19 * 19 * 2),
)

MONITOR_ICONS = (("monitor_thermometer_icon", 0x19788, 12 * 14 * 2),)
CONNECTOR_ART = (
    ("lightning_diagram", 0x18F00, 70 * 230 * 2),
    ("type_c_diagram", 0x1C2FC, 63 * 233 * 2),
)
ABOUT_ART = (("about_logo", 0x19E6C, 111 * 106 * 2),)
MENU_TEXT = (
    ("menu_battery_low", 0x107C8),
    ("menu_settings_title", 0x19BD0),
    ("menu_settings_display", 0x19BD8),
    ("menu_settings_language", 0x19BE0),
    ("menu_settings_reset", 0x19BE8),
    ("menu_settings_about", 0x19BF4),
    ("menu_back", 0x19BFC),
    ("menu_display_title", 0x1C000),
    ("menu_display_shutdown", 0x1C00C),
    ("menu_display_rotation", 0x1C01C),
    ("menu_display_home", 0x1C028),
    ("menu_shutdown_title", 0x1AFB0),
    ("menu_shutdown_never", 0x1AFD8),
    ("menu_rotation_title", 0x1BBE4),
    ("menu_rotation_fixed_degree", 0x1BBF4),
    ("menu_rotation_degree", 0x1BC20),
    ("menu_home_title", 0x1B6B8),
    ("menu_home_tail", 0x1B6C8),
    ("menu_home_power", 0x1B6D4),
    ("menu_home_curve", 0x1B6E4),
    ("menu_home_recovery", 0x1B6F0),
    ("menu_language_title", 0x1A28C),
    ("menu_language_chinese", 0x1A2B8),
    ("menu_reset_title", 0x1A8E4),
    ("menu_reset_confirm", 0x1A8F0),
    ("menu_reset_cancel", 0x1A8F8),
)


def main() -> None:
    image = IMAGE.read_bytes()
    digest = hashlib.sha256(image).hexdigest()
    if EXPECTED_SHA256 and digest != EXPECTED_SHA256:
        raise SystemExit(f"Unexpected firmware SHA256: {digest}")
    lightning_start = struct.unpack_from("<I", image, 0x18F00 - BASE)[0]
    type_c_start = struct.unpack_from("<I", image, 0x1C2FC - BASE)[0]
    if lightning_start + 70 * 230 * 2 != type_c_start:
        raise SystemExit("Connector art pointer boundary does not match")
    lines = [
        "/* Extracted byte-for-byte from resources/Tail-YCS.bin.",
        f" * Image SHA256: {digest}",
        " * See extract_fonts.py for original pointer locations and lengths. */",
        "",
    ]
    def append_tables(destination: list[str], tables: tuple) -> None:
        for name, literal, size in tables:
            address = struct.unpack_from("<I", image, literal - BASE)[0]
            offset = address - BASE
            if offset < 0 or offset + size > len(image):
                raise SystemExit(f"{name}: invalid image pointer 0x{address:X}")
            data = image[offset : offset + size]
            destination.append(f"/* {name}: flash 0x{address:05X}, {size} bytes. */")
            destination.append(f"static const uint8_t {name}[{size}] = {{")
            for start in range(0, size, 16):
                row = data[start : start + 16]
                destination.append("    " + ", ".join(f"0x{byte:02X}" for byte in row) + ",")
            destination.append("};")
            destination.append("")

    append_tables(lines, TABLES)
    OUTPUT.write_text("\n".join(lines), encoding="ascii")
    icon_lines = [
        "/* Original settings menu RGB565 icons from resources/Tail-YCS.bin.",
        f" * Image SHA256: {digest} */",
        "",
    ]
    append_tables(icon_lines, SETTINGS_ICONS)
    ICON_OUTPUT.write_text("\n".join(icon_lines), encoding="ascii")
    monitor_lines = [
        "/* Original Supply Monitor RGB565 icon from resources/Tail-YCS.bin.",
        f" * Image SHA256: {digest} */",
        "",
    ]
    append_tables(monitor_lines, MONITOR_ICONS)
    MONITOR_OUTPUT.write_text("\n".join(monitor_lines), encoding="ascii")
    connector_lines = [
        "/* Original connector RGB565 diagrams from resources/Tail-YCS.bin.",
        f" * Image SHA256: {digest} */",
        "",
    ]
    append_tables(connector_lines, CONNECTOR_ART)
    CONNECTOR_OUTPUT.write_text("\n".join(connector_lines), encoding="ascii")
    about_lines = [
        "/* Original About screen RGB565 logo from resources/Tail-YCS.bin.",
        f" * Image SHA256: {digest} */",
        "",
    ]
    append_tables(about_lines, ABOUT_ART)
    ABOUT_OUTPUT.write_text("\n".join(about_lines), encoding="ascii")
    menu_lines = [
        "/* Original NUL-terminated GBK menu strings from resources/Tail-YCS.bin.",
        f" * Image SHA256: {digest} */",
        "",
    ]
    for name, address in MENU_TEXT:
        offset = address - BASE
        end = image.find(b"\0", offset, offset + 64)
        if offset < 0 or end < 0:
            raise SystemExit(f"{name}: missing NUL at 0x{address:X}")
        data = image[offset:end]
        data.decode("gbk")
        menu_lines.append(f"/* {name}: flash 0x{address:05X}. */")
        menu_lines.append(f"static const uint8_t {name}[] = {{")
        menu_lines.append("    " + ", ".join(f"0x{byte:02X}" for byte in data + b"\0") + ",")
        menu_lines.append("};")
        menu_lines.append("")
    MENU_TEXT_OUTPUT.write_text("\n".join(menu_lines), encoding="ascii")
    print(f"Wrote font, image, and menu text includes from SHA256 {digest}")


if __name__ == "__main__":
    main()
