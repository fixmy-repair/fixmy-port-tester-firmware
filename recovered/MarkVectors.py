#@category FirmwareRecovery
# Ghidra pre-analysis script for Tail-YCS.bin, mapped at flash address 0xE000.

from java.math import BigInteger

base = toAddr(0xE000)
context = currentProgram.getProgramContext()
tmode = context.getRegister("TMode")
marked = 0
for index in range(1, 128):
    word = getInt(base.add(index * 4)) & 0xffffffff
    address = word & ~1
    if word & 1 and 0xE000 <= address < 0xE000 + 180424:
        target = toAddr(address)
        if tmode is not None:
            context.setValue(tmode, target, target, BigInteger.ONE)
        disassemble(target)
        if getFunctionAt(target) is None:
            createFunction(target, "Vector_%03d" % index)
        marked += 1
print("Marked %d vector targets" % marked)
