#@category FirmwareRecovery
# Ghidra post-analysis script. Argument: absolute 2ndGen/recovered directory.

from ghidra.app.decompiler import DecompInterface
from java.io import File, FileWriter, BufferedWriter

args = getScriptArgs()
if len(args) != 1:
    raise ValueError("Expected one absolute output directory")
out_dir = File(args[0])
out_dir.mkdirs()
decompiler = DecompInterface()
decompiler.openProgram(currentProgram)
source = BufferedWriter(FileWriter(File(out_dir, "USBFIX_V0.4.6.decompiled.c")))
index = BufferedWriter(FileWriter(File(out_dir, "functions.tsv")))
source.write("/* Ghidra pseudocode from stock USBFIX_V0.4.6 application.\n")
source.write(" * This is not a compilable source tree. Image base: 0x5000.\n")
source.write(" * Original updater BIN SHA-256: ea1465b623be5e1831f4957b96b317403850b6a27d6f250d7e91c597137e64e7.\n */\n\n")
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
        source.write("/* %s */\n" % addr)
        source.write(result.getDecompiledFunction().getC())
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
