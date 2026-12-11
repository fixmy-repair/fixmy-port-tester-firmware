"""Compare original and rebuilt rotary-button polling under pin waveforms.

GPIO reads and 10 ms delays are intercepted in Thumb emulation. This does not
operate the connected Tail Plug.
"""

from collections import deque

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_SP)


def trace(original: bool, sequence: list[dict[str, list[int]]]) -> list[tuple]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    if original:
        uc.mem_write(0x1FFF8000,
                     (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        start, gpio, delay = 0x15774, 0x12DA8, 0x115A0
    else:
        start = symbols["ycs_buttons_poll"]
        gpio, delay = symbols["GPIO_ReadInputPins"], symbols["DDL_DelayMS"]
    samples: dict[str, deque[int]] = {}
    events: list[tuple] = []
    results: list[tuple] = []

    def hook(_uc: Uc, pc: int, _size: int, _user: object) -> None:
        if pc == gpio:
            port, pin = uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R1)
            key = "PA0" if (port, pin) == (0, 1) else \
                  "PA1" if (port, pin) == (0, 2) else \
                  "PB0" if port == 1 else None
            assert key is not None, (port, pin)
            value = samples[key].popleft() if samples[key] else 1
            events.append((key, value))
            uc.reg_write(UC_ARM_REG_R0, value)
        elif pc == delay:
            assert uc.reg_read(UC_ARM_REG_R0) == 10
            events.append(("delay", 10))
        else:
            return
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    for pattern in sequence:
        samples = {name: deque(pattern.get(name, [])) for name in
                   ("PA0", "PA1", "PB0")}
        events.clear()
        uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
        uc.reg_write(UC_ARM_REG_LR, 0x70001)
        uc.emu_start(start | 1, 0x70000, count=100000)
        assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
        results.append((uc.reg_read(UC_ARM_REG_R0), tuple(events)))
    return results


if __name__ == "__main__":
    cases = {
        "idle": [{}],
        "PA0 bounce": [{"PA0": [0, 0, 1]}],
        "PA0 short": [{"PA0": [0] * 6 + [1]}],
        "PA0 long": [{"PA0": [0] * 83}],
        "PA1 bounce": [{"PA1": [0, 0, 1]}],
        "PA1 short": [{"PA1": [0] * 6 + [1]}],
        "PB0 short": [{"PB0": [0] * 6 + [1]}],
        "PA1 long hold/release": [
            {"PA1": [0] * 83}, {"PA1": [0] * 3}, {},
            {"PA1": [0] * 6 + [1]},
        ],
    }
    for label, sequence in cases.items():
        old, new = trace(True, sequence), trace(False, sequence)
        assert old == new, (label, old, new)
        print(f"{label}: {[step[0] for step in new]}")
