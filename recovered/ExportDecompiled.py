#@category FirmwareRecovery
# Ghidra post-analysis script. Argument: absolute output directory.

from ghidra.app.decompiler import DecompInterface
from java.io import File, FileWriter, BufferedWriter

args = getScriptArgs()
if len(args) != 1:
    raise ValueError("Expected one absolute output directory")
out_dir = File(args[0])
out_dir.mkdirs()
decompiler = DecompInterface()
decompiler.openProgram(currentProgram)
source = BufferedWriter(FileWriter(File(out_dir, "Tail-YCS.decompiled.c")))
index = BufferedWriter(FileWriter(File(out_dir, "functions.tsv")))
source.write("/* Decompiled pseudocode from Tail-YCS.bin. Not a compilable source tree.\n")
source.write(" * Image base: 0xE000. Original SHA-256: 0901d3b9d4e3b1c183e06f95b6c55267b4867f0a1583114b585e64f3842c39a0.\n")
source.write(" * HDSC driver names were matched by embedded __FILE__/__LINE__ values; other names and types are inferred.\n */\n\n")
index.write("address\tname\tstatus\n")
count = 0
ok = 0
for function in currentProgram.getFunctionManager().getFunctions(True):
    if monitor.isCancelled():
        break
    addr = function.getEntryPoint()
    result = decompiler.decompileFunction(function, 15, monitor)
    status = "failed"
    if result.decompileCompleted() and result.getDecompiledFunction() is not None:
        c = result.getDecompiledFunction().getC()
        source.write("/* %s */\n" % addr)
        source.write(c)
        source.write("\n\n")
        status = "ok"
        ok += 1
    else:
        source.write("/* %s %s: %s */\n\n" % (addr, function.getName(), result.getErrorMessage()))
    index.write("%s\t%s\t%s\n" % (addr, function.getName(), status))
    count += 1
source.close()
index.close()
decompiler.dispose()
print("Exported %d functions, %d decompiled" % (count, ok))
