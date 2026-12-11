#@category FirmwareRecovery
# Apply source-proven HDSC DDL symbols from vendor_symbol_map.tsv.

from ghidra.program.model.symbol import SourceType

args = getScriptArgs()
if len(args) != 1:
    raise ValueError("Expected absolute vendor_symbol_map.tsv path")

applied = 0
for line in open(args[0]):
    fields = line.rstrip("\r\n").split("\t")
    if len(fields) != 5 or fields[4] not in ("assert-line-match", "near-assert-line-match"):
        continue
    function = getFunctionAt(toAddr(int(fields[0], 16)))
    if function is None:
        print("No function at %s for %s" % (fields[0], fields[1]))
        continue
    function.setName(fields[1], SourceType.USER_DEFINED)
    applied += 1
print("Applied %d HDSC source-proven names" % applied)
