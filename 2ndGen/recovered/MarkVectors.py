#@category FirmwareRecovery
# Ghidra pre-analysis script for USBFIX_V0.4.6 payload at flash address 0x5000.

from java.math import BigInteger

base = toAddr(0x5000)
context = currentProgram.getProgramContext()
tmode = context.getRegister("TMode")
marked = 0
for index in range(1, 160):
    word = getInt(base.add(index * 4)) & 0xffffffff
    address = word & ~1
    if word & 1 and 0x5280 <= address < 0x5000 + 66404:
        target = toAddr(address)
        if tmode is not None and getInstructionAt(target) is None:
            try:
                context.setValue(tmode, target, target, BigInteger.ONE)
            except Exception as error:
                print("TMode already fixed at %s: %s" % (target, error))
        disassemble(target)
        if getFunctionAt(target) is None:
            createFunction(target, "Vector_%03d" % index)
        marked += 1
print("Marked %d application vector targets" % marked)

# The app's compressed startup data initializes a seven-entry scheduler table
# at 0x1FFF8098. Each table item points to a 20-byte task record. Its +12
# and +16 words are Thumb init/poll callbacks. Ghidra does not otherwise see
# the references because the task records only exist after decompression.
task_entries = (
    (0x10158, "task0_init"), (0x10154, "task0_poll"),
    (0x0fb74, "task1_init"), (0x0fb70, "task1_poll"),
    (0x0fd12, "task2_init"), (0x0fd08, "task2_poll"),
    (0x0f9da, "task3_init"), (0x0f9d0, "task3_poll"),
    (0x10250, "task4_init"), (0x10244, "task4_poll"),
    (0x0ffb4, "task5_init"), (0x0fd68, "task5_poll"),
    (0x0fb20, "task6_init"), (0x0f9e8, "task6_poll"),
)
for address, name in task_entries:
    target = toAddr(address)
    if tmode is not None and getInstructionAt(target) is None:
        try:
            context.setValue(tmode, target, target, BigInteger.ONE)
        except Exception as error:
            print("TMode already fixed at %s: %s" % (target, error))
    disassemble(target)
    if getFunctionAt(target) is None:
        createFunction(target, name)
print("Marked %d scheduler callbacks" % len(task_entries))
