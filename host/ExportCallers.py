#@category FirmwareRecovery
# Ghidra post-analysis script. Arguments: output path, then target addresses.

from java.io import File, FileWriter, BufferedWriter

args = getScriptArgs()
if len(args) < 2:
    raise ValueError("Expected output path and at least one address")

listing = currentProgram.getListing()
references = currentProgram.getReferenceManager()
out = BufferedWriter(FileWriter(File(args[0])))
for token in args[1:]:
    address = toAddr(int(token, 16))
    out.write("Target %s\n" % address)
    seen = set()
    for reference in references.getReferencesTo(address):
        origin = reference.getFromAddress()
        function = listing.getFunctionContaining(origin)
        name = function.getName() if function is not None else "<none>"
        entry = str(function.getEntryPoint()) if function is not None else "<none>"
        row = "%s %s %s %s\n" % (origin, entry, name, reference.getReferenceType())
        if row not in seen:
            out.write(row)
            seen.add(row)
    out.write("\n")
out.close()
