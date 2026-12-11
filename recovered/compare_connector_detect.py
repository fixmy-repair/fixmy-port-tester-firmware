"""Run original and rebuilt connector classifiers on identical ADC samples.

GPIO, ADC, and delays are intercepted. This does not access the device.
"""

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_SP)


def trace(original: bool, state: int, adc: list[int]) -> tuple[int, list[tuple]]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    if original:
        uc.mem_write(0x1FFF8000,
                     (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        uc.mem_write(0x1FFF8529, bytes((state,)))
        start = 0x11870
        funcs = {0x12E2C: "low", 0x12F94: "high", 0x100E0: "start",
                 0x10134: "stop", 0x115A0: "delay", 0x130BC: "adc"}
    else:
        start = symbols["ycs_connector_detect"]
        funcs = {symbols[name]: label for name, label in
                 (("GPIO_ResetPins", "low"), ("GPIO_SetPins", "high"),
                  ("ADC_Start", "start"), ("ADC_Stop", "stop"),
                  ("DDL_DelayMS", "delay"), ("ycs_adc_read", "adc"))}
    remaining = list(adc)
    calls: list[tuple] = []

    def hook(_uc: Uc, pc: int, _size: int, _user: object) -> None:
        label = funcs.get(pc)
        if label is None:
            return
        r0 = uc.reg_read(UC_ARM_REG_R0)
        if label in ("low", "high"):
            calls.append((label, r0, uc.reg_read(UC_ARM_REG_R1)))
        elif label in ("adc", "delay"):
            calls.append((label, r0))
        else:
            calls.append((label,))
        if label == "adc":
            assert remaining
            uc.reg_write(UC_ARM_REG_R0, remaining.pop(0))
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    if not original:
        uc.reg_write(UC_ARM_REG_R0, state)
    uc.emu_start(start | 1, 0x70000, count=100000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    assert not remaining or state >= 3, len(remaining)
    return uc.reg_read(UC_ARM_REG_R0), calls


def samples(lightning: int, type_c: int) -> list[int]:
    return ([3000] * lightning + [4095] * (7 - lightning) +
            [3000] * type_c + [4095] * (14 - type_c))


if __name__ == "__main__":
    cases = [(0, 0), (3, 8), (4, 0), (4, 1), (4, 2),
             (7, 1), (3, 7), (3, 8), (0, 14)]
    for state in (1, 2, 3, 4):
        for lightning, type_c in (cases if state < 3 else [(0, 0)]):
            adc = samples(lightning, type_c)
            old = trace(True, state, adc)
            new = trace(False, state, adc)
            assert old == new, (state, lightning, type_c, old, new)
    print("20 original/rebuilt connector classifications and GPIO traces matched")
