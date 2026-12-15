#@category FirmwareRecovery
# Names inferred from decompiled call sites and embedded strings.

from ghidra.program.model.symbol import SourceType

names = {
    0xA32C: "draw_lightning_result",
    0xAB6C: "draw_type_c_result",
    0xE54C: "classify_pin_reading",
    0xE608: "ota_crc16",
    0xE648: "staged_image_crc16",
    0xE7D0: "erase_flash_sector_range",
    0xE832: "write_flash_words",
    0xE8C0: "show_page",
    0xF874: "uart_send_packet",
    0xF8A4: "commit_ota_boot_record_if_ready",
    0xF1C4: "finalize_lightning_samples",
    0x10294: "finalize_type_c_samples",
    0x10678: "parse_uart_packet_byte",
    0x1079C: "dispatch_ota_command",
    0x10B60: "scan_next_type_c_position",
    0x110C4: "store_type_c_measurement",
    0x11310: "send_ota_ack",
    0x1135C: "write_flash_with_interrupts_masked",
    0x11394: "reset_ota_session",
    0x113C0: "stage_ota_chunk",
    0x1146C: "stage_final_ota_chunk",
}

for address, name in sorted(names.items()):
    function = getFunctionAt(toAddr(address))
    if function is not None:
        function.setName(name, SourceType.USER_DEFINED)
        print("Named 0x%05x %s" % (address, name))
    else:
        print("No function at 0x%05x for %s" % (address, name))
