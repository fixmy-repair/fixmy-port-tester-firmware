"""Compare original 0x130BC and rebuilt ADC reads under simulated status bits.

Both Thumb routines call intercepted ADC driver functions. No peripheral or
connected device is accessed.
"""

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_SP)


def trace(original: bool, statuses: tuple[int, ...], raw: int = 0xA5C) -> tuple:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    if original:
        uc.mem_write(0x1FFF8000,
                     (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        start = 0x130BC
        calls = {0x100E0: "start", 0x10134: "stop", 0xFEC4: "status",
                 0xFD48: "clear", 0xFF3C: "value"}
    else:
        start = symbols["ycs_adc_try_read"]
        calls = {symbols[name]: label for name, label in (
            ("ADC_Start", "start"), ("ADC_Stop", "stop"),
            ("ADC_GetStatus", "status"),
            ("ADC_ClearStatus", "clear"), ("ADC_GetValue", "value"))}
    output = 0x1FFFA000
    uc.mem_write(output, b"\xEF\xBE")
    events: list[tuple[str, int]] = []
    reads = 0

    def hook(_uc: Uc, pc: int, _size: int, _user: object) -> None:
        nonlocal reads
        label = calls.get(pc)
        if label is None:
            return
        arg = uc.reg_read(UC_ARM_REG_R1)
        events.append((label, arg if label in ("status", "clear", "value") else 0))
        if label == "status":
            uc.reg_write(UC_ARM_REG_R0,
                         statuses[reads] if reads < len(statuses) else 0)
            reads += 1
        elif label == "value":
            uc.reg_write(UC_ARM_REG_R0, raw)
        else:
            uc.reg_write(UC_ARM_REG_R0, 0)
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_R0, 6)
    if not original:
        uc.reg_write(UC_ARM_REG_R1, output)
    uc.emu_start(start | 1, 0x70000, count=200000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    result = uc.reg_read(UC_ARM_REG_R0)
    if not original:
        result = int.from_bytes(uc.mem_read(output, 2), "little") if result else 0
    return result, events, reads


if __name__ == "__main__":
    scenarios = {
        "both immediate": (1, 1),
        "first late, second immediate": (0,) * 7 + (1, 1),
        "first timeout, second succeeds": (0,) * 1001 + (1,),
        "second timeout": (1,) + (0,) * 1002,
        "both timeout": (),
    }
    for label, statuses in scenarios.items():
        old = trace(True, statuses)
        new = trace(False, statuses)
        assert old == new, (label, old, new)
        print(f"{label}: result={new[0]:#x}, status reads={new[2]}")
