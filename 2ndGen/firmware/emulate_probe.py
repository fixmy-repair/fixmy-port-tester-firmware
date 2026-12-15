"""Execute the HDMI diagnostic's Thumb code with stock UI calls stubbed.

This checks the built extension's page state, row layout, and hard-float
numeric arguments. It does not emulate the HC32F46x ADC, GPIO, display, or
resident bootloader and cannot substitute for a hardware flash test.
"""

from __future__ import annotations

import struct
import sys
from pathlib import Path

try:
    from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
    from unicorn.arm_const import (
        UC_ARM_REG_C1_C0_2, UC_ARM_REG_FPEXC, UC_ARM_REG_LR,
        UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
        UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_S0, UC_ARM_REG_SP,
    )
except ModuleNotFoundError:
    # The repository's existing first-generation emulator installs Unicorn
    # into this ignored tooling directory. A normal `pip install unicorn`
    # works too; this fallback only avoids a second local installation.
    sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "build" / "tools"))
    from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
    from unicorn.arm_const import (
        UC_ARM_REG_C1_C0_2, UC_ARM_REG_FPEXC, UC_ARM_REG_LR,
        UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
        UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_S0, UC_ARM_REG_SP,
    )

from build_probe import BUILD, IMAGE_BASE, build, read_elf


PAGE_STATE = 0x1FFF84B4
SCAN_POSITION = 0x1FFF80B4
RESULTS = 0x1FFF81FC
ADC_RECORD = 0x1FFF852C
RETURN_ADDRESS = 0x30000
STOCK_UI = {0x9A40: "fill", 0xA230: "text", 0xA118: "number",
            0xAB6C: "type_c", 0xE8C0: "show_page", 0xEAE0: "key1",
            0xF638: "log", 0xF8C8: "frame", 0xF99C: "mode",
            0xB614: "selector_s", 0xB678: "selector_r",
            0x110C4: "store_sample", 0xF1C4: "finalize_lightning",
            0x10294: "finalize_type_c", 0x11348: "flash_read"}
STOCK_UI.update({0xF874: "uart_send", 0x1079C: "ota_dispatch"})


def c_string(uc: Uc, address: int) -> str:
    chars = bytearray()
    for index in range(40):
        byte = uc.mem_read(address + index, 1)[0]
        if byte == 0:
            break
        chars.append(byte)
    return chars.decode("ascii")


class ProbeEmulator:
    def __init__(self) -> None:
        image = build().read_bytes()[:-16]
        _, _, self.symbols = read_elf(BUILD / "hdmi-probe.elf")
        self.uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
        self.uc.mem_map(0, 0x40000)
        self.uc.mem_write(IMAGE_BASE, image)
        self.uc.mem_map(0x1FFF8000, 0x30000)
        self.uc.mem_map(0xE000E000, 0x2000)
        self.uc.mem_write(0xE000ED88, struct.pack("<I", 0x00F00000))
        self.uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
        self.uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
        self.events: list[tuple] = []
        self.execute_store = False
        self.execute_finalize = False
        self.execute_dispatch = False
        self.adc_counts: tuple[int, ...] | None = None
        self.uc.hook_add(UC_HOOK_CODE, self._hook)

    def _hook(self, uc: Uc, address: int, size: int, user_data: object) -> None:
        if address == RETURN_ADDRESS:
            uc.emu_stop()
            return
        if address == 0x5D04 and self.adc_counts is not None:
            destination = uc.reg_read(UC_ARM_REG_R1)
            count = uc.reg_read(UC_ARM_REG_R2)
            if count != 6 or len(self.adc_counts) != 6:
                raise ValueError("stock ADC scan did not request six samples")
            uc.mem_write(destination, struct.pack("<6H", *self.adc_counts))
            self.events.append(("adc_scan", destination, count))
            uc.reg_write(UC_ARM_REG_R0, 0)
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
            return
        name = STOCK_UI.get(address)
        if name is None:
            return
        r0 = uc.reg_read(UC_ARM_REG_R0)
        r1 = uc.reg_read(UC_ARM_REG_R1)
        r2 = uc.reg_read(UC_ARM_REG_R2)
        r3 = uc.reg_read(UC_ARM_REG_R3)
        if name == "text":
            self.events.append((name, r0, r1, c_string(uc, r2), r3))
        elif name == "number":
            bits = uc.reg_read(UC_ARM_REG_S0)
            value = struct.unpack("<f", struct.pack("<I", bits))[0]
            self.events.append((name, r0, r1, value, r3))
        elif name == "flash_read":
            uc.mem_write(r2, bytes(uc.mem_read(r0, r1)))
            self.events.append((name, r0, r1, r2))
        else:
            self.events.append((name, r0, r1, r2, r3))
        execute = (name == "show_page" or
                   (name == "store_sample" and self.execute_store) or
                   (name == "finalize_type_c" and self.execute_finalize) or
                   (name == "ota_dispatch" and self.execute_dispatch))
        if not execute:
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def set_result(self, scan_position: int, state: int, voltage: float) -> None:
        slot = scan_position + 9 if scan_position <= 10 else scan_position - 11
        record = RESULTS + slot * 0x20
        self.uc.mem_write(record + 0x1C, struct.pack("<f", voltage))
        self.uc.mem_write(record + 0x20, bytes((state,)))

    def set_adc_record(self, *, primary: float, offset_a: float,
                       offset_b: float, lightning: float = 0.0) -> None:
        for offset, value in ((0x10, primary), (0x04, offset_a),
                              (0x08, offset_b), (0x14, lightning)):
            self.uc.mem_write(ADC_RECORD + offset, struct.pack("<f", value))

    def read_latest_sample(self, scan_position: int) -> float:
        slot = scan_position + 9 if scan_position <= 10 else scan_position - 11
        data = self.uc.mem_read(RESULTS + slot * 0x20 + 4, 4)
        return struct.unpack("<f", data)[0]

    def call(self, name: str | int, *, r0: int = 0, r1: int = 0,
             r2: int = 0, r3: int = 0, r4: int = 0,
             stack_args: tuple[int, ...] = (),
             execute_store: bool = False,
             execute_finalize: bool = False,
             execute_dispatch: bool = False,
             max_instructions: int = 100000) -> list[tuple]:
        self.events.clear()
        uc = self.uc
        # Match the stock reset vector. A lower synthetic stack overlaps the
        # updater's 512-byte flash-read scratch buffer near 0x2001BDEC.
        uc.reg_write(UC_ARM_REG_SP, 0x2001C3F0)
        for index, value in enumerate(stack_args):
            uc.mem_write(0x2001C3F0 + index * 4,
                         struct.pack("<I", value))
        uc.reg_write(UC_ARM_REG_LR, RETURN_ADDRESS | 1)
        uc.reg_write(UC_ARM_REG_R0, r0)
        uc.reg_write(UC_ARM_REG_R1, r1)
        uc.reg_write(UC_ARM_REG_R2, r2)
        uc.reg_write(UC_ARM_REG_R3, r3)
        uc.reg_write(UC_ARM_REG_R4, r4)
        entry = self.symbols[name] if isinstance(name, str) else name
        self.execute_store = execute_store
        self.execute_finalize = execute_finalize
        self.execute_dispatch = execute_dispatch
        try:
            uc.emu_start(entry | 1, 0, count=max_instructions)
        finally:
            self.execute_store = False
            self.execute_finalize = False
            self.execute_dispatch = False
        if uc.reg_read(UC_ARM_REG_PC) & ~1 != RETURN_ADDRESS:
            raise RuntimeError(f"{name} did not return to the caller")
        return list(self.events)

    @property
    def page_state(self) -> int:
        return self.uc.mem_read(PAGE_STATE, 1)[0]

    @page_state.setter
    def page_state(self, value: int) -> None:
        self.uc.mem_write(PAGE_STATE, bytes((value,)))

    @property
    def scan_position(self) -> int:
        return self.uc.mem_read(SCAN_POSITION, 1)[0]

    @scan_position.setter
    def scan_position(self, value: int) -> None:
        self.uc.mem_write(SCAN_POSITION, bytes((value,)))


if __name__ == "__main__":
    emulator = ProbeEmulator()
    emulator.page_state = 0x83
    for position in range(1, 21):
        emulator.set_result(position, 0, 0.840)
    for event in emulator.call("draw_type_c_or_hdmi"):
        print(event)
