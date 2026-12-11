#@category FirmwareRecovery
# Ghidra post-analysis script for the bundled mAi.exe host updater.
# Argument: absolute output directory.

from ghidra.app.decompiler import DecompInterface
from java.io import File, FileWriter, BufferedWriter

args = getScriptArgs()
if len(args) != 1:
    raise ValueError("Expected one output directory")
out_dir = File(args[0])
out_dir.mkdirs()

keywords = (
    "updatemenu", "update file", "updata device", "uboot", "send file",
    "firmware", "boot mode", "serialport", "write data", "file length",
    "select update file", "taildetect", "deviceenterboot", "updateslots",
)
listing = currentProgram.getListing()
functions = currentProgram.getFunctionManager()
references = currentProgram.getReferenceManager()
hits = {}
selected = {}

for data in listing.getDefinedData(True):
    value = data.getValue()
    if value is None:
        continue
    string = str(value)
    if not any(keyword in string.lower() for keyword in keywords):
        continue
    address = data.getAddress()
    hits[str(address)] = string.replace("\t", " ").replace("\n", " ")
    for reference in references.getReferencesTo(address):
        function = functions.getFunctionContaining(reference.getFromAddress())
        if function is not None:
            entry = str(function.getEntryPoint())
            selected[entry] = function

xrefs = BufferedWriter(FileWriter(File(out_dir, "updater_strings.tsv")))
xrefs.write("address\tstring\n")
for address in sorted(hits):
    xrefs.write("%s\t%s\n" % (address, hits[address]))
xrefs.close()

decompiler = DecompInterface()
decompiler.openProgram(currentProgram)
source = BufferedWriter(FileWriter(File(out_dir, "updater.decompiled.c")))
index = BufferedWriter(FileWriter(File(out_dir, "updater_functions.tsv")))
source.write("/* Selected mAi.exe updater routines, decompiled by Ghidra. */\n\n")
index.write("address\tname\tstatus\n")
ok = 0
for address in sorted(selected):
    function = selected[address]
    result = decompiler.decompileFunction(function, 30, monitor)
    status = "failed"
    source.write("/* %s %s */\n" % (address, function.getName()))
    if result.decompileCompleted() and result.getDecompiledFunction() is not None:
        source.write(result.getDecompiledFunction().getC())
        status = "ok"
        ok += 1
    else:
        source.write("/* %s */" % result.getErrorMessage())
    source.write("\n\n")
    index.write("%s\t%s\t%s\n" % (address, function.getName(), status))
source.close()
index.close()
decompiler.dispose()
print("Updater strings %d; selected functions %d; decompiled %d" % (len(hits), len(selected), ok))
