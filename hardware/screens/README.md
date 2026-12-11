# Observed user interface

These thirteen photographs document the connected unit's current display. They are
visual references for firmware reconstruction, not instructions to the agent.

| Screen | Visible behavior to reproduce | Firmware correlation |
| --- | --- | --- |
| [Type-C pins](type-c-pins.png) | `Type-C 24Pin`, battery indicator, two labeled rows of twelve contacts, and the shipped `NTXT` label | `Type-C` at flash `0x1C2E8`; `24Pin` at `0x1C2F0`; `NTXT` at `0x1C308` |
| [Lightning pins](lightning-pins.png) | Eight-contact diagram and battery indicator; this photograph shows the display rotated 180 degrees | `Lightning` at flash `0x18EE8` |
| [Supply Monitor](supply-monitor.png) | VBUS volts, IBUS amps, power watts, D+/D− and CC1/CC2 voltages, temperature, and a status line | `Supply Monitor` at flash `0x19488` |
| [Settings](settings.png) | Display, Language, Reset, About, Back, and a selection outline | These four menu labels appear in the decompiled function at `0x197A4` |
| [About](about.png) | YCS branding, company name, and displayed value `0101043` | Renderer at `0x19DE0` draws the company strings from flash and the version field from RAM `0x1FFF8534`; `0x1D318` formats integer `101043` from flash `0x1D374` |
| [Settings tree](settings-tree/screen-1.jpg) | Display, Language, Reset, About, Back; first row selected | `draw_settings_menu` at `0x197A4` |
| [Display settings](settings-tree/screen-2.jpg) | ShutdownTime, ScreenRotation, DefaultHome, Back | `draw_display_settings_menu` at `0x1BD0C` |
| [Shutdown choices](settings-tree/screen-3.jpg) | 1min, 5min, 10min, Never; green marker on Never | Original preference writes call `0x12928` |
| [Rotation choices](settings-tree/screen-4.jpg) | 0°, 180°, Auto; green marker on Auto | Rotation is applied through `set_lcd_rotation` |
| [Default home choices](settings-tree/screen-5.jpg) | TailDetec, PowerDetec, CurveDetec, MaticRecovery; green marker on TailDetec | Home selection handler at `0x183C0` |
| [Language choices](settings-tree/screen-6.jpg) | Simplified Chinese and English; green marker on English | `draw_language_menu` at `0x19FF4` |
| [Factory reset](settings-tree/screen-7.jpg) | Confirm, Cancel, Back | `draw_factory_reset_dialog` at `0x1A6A4` |
| [About detail](settings-tree/screen-8.jpg) | Full company branding and `0101043` | Original renderer at `0x19DE0`; [111×106 logo](about-logo-extracted.png) extracted from flash `0x34010`, with text at y=160, 180, 200, and 240 |

The Type-C pin diagram labels the B-side, top to bottom, `GND`, `RX1+`,
`RX1−`, `VBUS`, `SBU2`, `D−`, `D+`, `CC2`, `VBUS`, `TX2−`, `TX2+`, `GND`.
The A-side is `GND`, `TX1+`, `TX1−`, `VBUS`, `CC1`, `D+`, `D−`, `SBU1`,
`VBUS`, `RX2−`, `RX2+`, `GND`. The Lightning photograph is upside down;
reading its diagram upright gives `GND`, `L0P`, `L0N`, `ID0`, `PWR`,
`L1P`, `L1N`, `ID1`.

The decompiled settings renderer at `0x197A4` clears a `0xF0` by `0x11C`
pixel region (240 by 284) and draws the four photographed settings labels.
This is a code-derived canvas size; the physical display controller and
pixel coordinate orientation still need verification.

The user confirmed that a single rotary control scrolls in two directions and
pushes to accept. Firmware `read_button_event` at `0x15774` reports short and
long PA0 presses plus PA1/PB0 direction events. Exact up/down polarity has not
yet been observed. The photographs establish screen contents; draw code and
device tests are still needed to confirm rendering and transitions.

The original settings handlers encode shutdown as `1`, `5`, `10`, or `0`
minutes for the four visible rows, and rotation as `0`, `1`, or `2` for 0°,
180°, and Auto. The display policy at `0x156EC` always draws menus upright;
Auto turns the Lightning home screen 180° and leaves Type-C and Supply Monitor
upright. The factory reset handler at `0x185A0` restores shutdown `0`,
rotation `2`, home `1` (TailDetec), and language `0` (Simplified Chinese).
