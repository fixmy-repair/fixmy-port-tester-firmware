#@category FirmwareRecovery
# Create the missed block-transfer function and decompile it.

from ghidra.app.decompiler import DecompInterface
from java.io import File, FileWriter, BufferedWriter

args = getScriptArgs()
if len(args) != 1:
    raise ValueError("Expected output path")
address = toAddr(0x4aa290)
function = getFunctionAt(address)
if function is None:
    function = createFunction(address, "send_firmware_block")
if function is None:
    raise ValueError("Could not create function at %s" % address)
decompiler = DecompInterface()
decompiler.openProgram(currentProgram)
result = decompiler.decompileFunction(function, 120, monitor)
out = BufferedWriter(FileWriter(File(args[0])))
out.write("/* %s %s */\n" % (address, function.getName()))
if result.decompileCompleted() and result.getDecompiledFunction() is not None:
    out.write(result.getDecompiledFunction().getC())
else:
    out.write("/* %s */\n" % result.getErrorMessage())
out.close()
decompiler.dispose()
