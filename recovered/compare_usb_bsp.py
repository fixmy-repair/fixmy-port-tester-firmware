"""Compare original and rebuilt USB board clock/pin setup offline."""

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_HOOK_MEM_WRITE, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_SP)


def trace(original: bool) -> list[tuple]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    uc.mem_map(0x40000000, 0x100000)
    calls: list[tuple] = []
    if original:
        uc.mem_write(0x1FFF8000,
                     (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        start = 0x1D96E
        ignored = {0x16544, 0x10490, 0x10688}
        funcs = {0x10D88: "pll", 0x10EC8: "usb_clock",
                 0x12BB0: "gpio", 0x12EAC: "pin_function",
                 0x12318: "gate"}
    else:
        start = symbols["usb_bsp_init"]
        ignored = set()
        funcs = {symbols[name]: label for name, label in
                 (("CLK_PLLxInit", "pll"),
                  ("CLK_SetUSBClockSrc", "usb_clock"),
                  ("GPIO_Init", "gpio"),
                  ("GPIO_SetFunc", "pin_function"),
                  ("FCG_Fcg1PeriphClockCmd", "gate"))}

    def hook(_uc: Uc, pc: int, _size: int, _user: object) -> None:
        if pc in ignored:
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
            return
        label = funcs.get(pc)
        if label is None:
            return
        r0 = uc.reg_read(UC_ARM_REG_R0)
        r1 = uc.reg_read(UC_ARM_REG_R1)
        r2 = uc.reg_read(UC_ARM_REG_R2)
        if label == "pll":
            calls.append((label, bytes(uc.mem_read(r0, 8))))
        elif label == "gpio":
            calls.append((label, r0, r1, bytes(uc.mem_read(r2, 18))))
        elif label == "pin_function":
            calls.append((label, r0, r1, r2))
        elif label == "gate":
            calls.append((label, r0, r1))
        else:
            calls.append((label, r0))
        uc.reg_write(UC_ARM_REG_R0, 0)
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.emu_start(start | 1, 0x70000, count=100000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    return calls


def irq_trace(original: bool) -> list[tuple]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    uc.mem_map(0xE000E000, 0x2000)
    calls: list[tuple] = []
    signup = 0x14644 if original else symbols["INTC_IrqSignIn"]
    start = 0x1D9C4 if original else symbols["usb_bsp_nvicconfig"]

    def code(_uc: Uc, pc: int, _size: int, _user: object) -> None:
        if pc != signup:
            return
        pointer = uc.reg_read(UC_ARM_REG_R0)
        if original:
            source = int.from_bytes(uc.mem_read(pointer, 4), "little")
            irqn = int.from_bytes(uc.mem_read(pointer + 4, 4), "little")
            callback = int.from_bytes(uc.mem_read(pointer + 8, 4), "little")
        else:
            # The bundled vendor header packs the source and IRQ enums into
            # two 16-bit fields; the original compiler used three 32-bit
            # words. Compare the values consumed by each linked driver.
            source = int.from_bytes(uc.mem_read(pointer, 2), "little")
            irqn = int.from_bytes(uc.mem_read(pointer + 2, 2), "little")
            callback = int.from_bytes(uc.mem_read(pointer + 4, 4), "little")
        calls.append(("signup", source, irqn, callback != 0))
        uc.reg_write(UC_ARM_REG_R0, 0)
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def write(_uc: Uc, _access: int, address: int, size: int,
              value: int, _user: object) -> None:
        calls.append(("nvic", address, size, value))

    uc.hook_add(UC_HOOK_CODE, code)
    uc.hook_add(UC_HOOK_MEM_WRITE, write, begin=0xE000E000, end=0xE000FFFF)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.emu_start(start | 1, 0x70000, count=100000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    return calls


if __name__ == "__main__":
    old, new = trace(True), trace(False)
    assert old == new, (old, new)
    print("Original/rebuilt USB PLL, clock, pins, and gate calls matched")
    old, new = irq_trace(True), irq_trace(False)
    assert old == new, (old, new)
    print("Original/rebuilt USB IRQ source and NVIC writes matched")
