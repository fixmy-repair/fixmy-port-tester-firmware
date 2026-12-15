"""IDA batch script for the ELF wrapper of the supplied application payload.

Run with idat64 -A -S<absolute path to this file> <wrapper.elf>.
This writes only a function inventory under 2ndGen/build.
"""

from pathlib import Path

import ida_auto
import ida_funcs
import ida_kernwin
import ida_pro
import idautils
import idc


ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build" / "ida-functions.tsv"
FLASH_BASE = 0x5000
IMAGE_END = FLASH_BASE + 66404


def main():
    for index in range(160):
        target = idc.get_wide_dword(FLASH_BASE + index * 4)
        address = target & ~1
        if target & 1 and FLASH_BASE + 0x280 <= address < IMAGE_END:
            idc.create_insn(address)
            ida_funcs.add_func(address)
    ida_auto.auto_wait()
    with OUT.open("w", encoding="utf-8") as handle:
        handle.write("address\tend\tsize\tname\n")
        for address in idautils.Functions(FLASH_BASE, IMAGE_END):
            function = ida_funcs.get_func(address)
            handle.write(
                f"0x{address:05x}\t0x{function.end_ea:05x}\t"
                f"{function.end_ea - address}\t{idc.get_func_name(address)}\n"
            )
    print(f"Wrote {OUT}")
    ida_pro.qexit(0)


main()
