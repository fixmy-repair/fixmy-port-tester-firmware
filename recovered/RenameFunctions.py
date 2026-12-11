#@category FirmwareRecovery
# Names below are inferred from call sites and embedded strings, not original symbols.

from ghidra.program.model.symbol import SourceType

names = {
    0x115a0: "DDL_DelayMS",
    0x115e0: "DDL_DelayUS",
    0x1309c: "GPIO_StructInit",
    0x106c0: "show_battery_low",
    0x1248c: "dispatch_firmware_command",
    0x15194: "handle_usb_frame",
    0x1573c: "init_button_gpio",
    0x15774: "read_button_event",
    0x15868: "init_lcd_gpio_and_panel",
    0x1593c: "init_lcd_panel",
    0x15c90: "set_lcd_rotation",
    0x1589c: "lcd_set_window",
    0x1591c: "lcd_clear",
    0x15fde: "lcd_fill_rect",
    0x164ec: "lcd_data16",
    0x164fe: "lcd_data8",
    0x1650a: "lcd_command",
    0x1652c: "lcd_spi_send_byte",
    0x166a4: "init_i2c3_bus",
    0x14070: "I2C_StructInit",
    0x17708: "SPI_StructInit",
    0x17736: "SPI_Trans",
    0x17130: "show_remove_fast_charge_cable",
    0x17378: "init_lcd_spi3_dma",
    0x18d00: "draw_splash_screen",
    0x18de0: "draw_lightning_label",
    0x1905c: "draw_supply_monitor",
    0x197a4: "draw_settings_menu",
    0x19ff4: "draw_language_menu",
    0x1a6a4: "draw_factory_reset_dialog",
    0x1abac: "draw_auto_power_menu",
    0x1b2a0: "draw_default_home_menu",
    0x1b7e8: "draw_rotation_menu",
    0x1bd0c: "draw_display_settings_menu",
    0x1d094: "check_packet_bcc",
    0x1d744: "app_main_loop",
    0x1e16c: "init_cdc_interface",
}

for address, name in sorted(names.items()):
    function = getFunctionAt(toAddr(address))
    if function is None:
        print("Could not name 0x%08x as %s" % (address, name))
    else:
        function.setName(name, SourceType.USER_DEFINED)
        print("Named 0x%08x %s" % (address, name))
