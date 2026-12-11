#@category FirmwareRecovery
# Ghidra post-analysis script. Arguments: output path, then function addresses.

from ghidra.app.decompiler import DecompInterface
from java.io import File, FileWriter, BufferedWriter

args = getScriptArgs()
if len(args) < 2:
    raise ValueError("Expected output path and at least one address")
decompiler = DecompInterface()
decompiler.openProgram(currentProgram)
source = BufferedWriter(FileWriter(File(args[0])))
for token in args[1:]:
    address = toAddr(int(token, 16))
    function = getFunctionAt(address)
    if function is None:
        source.write("/* No function at %s */\n" % token)
        continue
    result = decompiler.decompileFunction(function, 60, monitor)
    source.write("/* %s %s */\n" % (address, function.getName()))
    if result.decompileCompleted() and result.getDecompiledFunction() is not None:
        source.write(result.getDecompiledFunction().getC())
    else:
        source.write("/* %s */\n" % result.getErrorMessage())
    source.write("\n\n")
source.close()
decompiler.dispose()
