"""Execute the original soft-float subtraction used by Type-C slot 18."""

from pathlib import Path
import struct
import sys


ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_CPSR, UC_ARM_REG_LR, UC_ARM_REG_R0, UC_ARM_REG_R1,
    UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_SP,
)

image = (ROOT / "resources" / "Tail-YCS.bin").read_bytes()
threshold = struct.unpack_from("<d", image, 0x1D738 - 0xE000)[0]
assert threshold == 0.2
uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
uc.mem_map(0, 0x80000)
uc.mem_write(0xE000, image)
uc.mem_map(0x1FFF8000, 0x10000)


def operands(value: float) -> None:
    left_lo, left_hi = struct.unpack("<II", struct.pack("<d", value))
    right_lo, right_hi = struct.unpack("<II", struct.pack("<d", threshold))
    uc.reg_write(UC_ARM_REG_R0, left_lo)
    uc.reg_write(UC_ARM_REG_R1, left_hi)
    uc.reg_write(UC_ARM_REG_R2, right_lo)
    uc.reg_write(UC_ARM_REG_R3, right_hi)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)


def subtract(value: float) -> float:
    operands(value)
    uc.emu_start(0x202DC | 1, 0x70000, count=100000)
    return struct.unpack("<d", struct.pack(
        "<II", uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R1)))[0]


for sample in (0.2001, 0.3, 1.0, 2.5):
    result = subtract(sample)
    assert abs(result - (sample - threshold)) < 1e-12, (sample, result)
    print(f"{sample:.4f} - {threshold:.4f} = {result:.4f}")


def less_or_equal(value: float) -> bool:
    operands(value)
    uc.emu_start(0x20270 | 1, 0x70000, count=100000)
    return bool(uc.reg_read(UC_ARM_REG_CPSR) & (1 << 29))


assert less_or_equal(0.1)
assert less_or_equal(0.2)
assert not less_or_equal(0.3)
float_point_two = struct.unpack("<f", struct.pack("<f", 0.2))[0]
assert not less_or_equal(float_point_two)
print("Comparator treats float32 0.2 promoted to double as above literal double 0.2")
