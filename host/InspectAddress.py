#@category FirmwareRecovery
# Ghidra post-analysis script. Arguments: output path, then addresses.

from java.io import File, FileWriter, BufferedWriter

args = getScriptArgs()
if len(args) < 2:
    raise ValueError("Expected output path and at least one address")
listing = currentProgram.getListing()
out = BufferedWriter(FileWriter(File(args[0])))
for token in args[1:]:
    address = toAddr(int(token, 16))
    out.write("ADDRESS %s\n" % address)
    function = listing.getFunctionContaining(address)
    out.write("FUNCTION %s\n" % function)
    instruction = listing.getInstructionContaining(address)
    if instruction is None:
        out.write("No instruction\n\n")
        continue
    for i in range(100):
        previous = instruction.getPrevious()
        if previous is None:
            break
        instruction = previous
    for i in range(170):
        if instruction is None:
            break
        out.write("%s %s\n" % (instruction.getAddress(), instruction))
        instruction = instruction.getNext()
    out.write("\n")
out.close()
