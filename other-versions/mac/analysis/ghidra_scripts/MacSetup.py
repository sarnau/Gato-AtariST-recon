# Create known Consulair C routine entry points before auto-analysis.
#@category Gato

from ghidra.app.cmd.disassemble import DisassembleCommand
from ghidra.app.cmd.function import CreateFunctionCmd
from ghidra.program.model.symbol import SourceType

import re


args = getScriptArgs()
segment = int(re.sub(r"[^0-9]", "", currentProgram.getName()))
row = re.compile(r"CODE(\d+):([0-9a-fA-F]+)-([0-9a-fA-F]+).*?")
count = 0

source = open(args[0], "r")
try:
    for line in source:
        match = row.match(line.rstrip("\n"))
        if match is None or int(match.group(1)) != segment:
            continue

        offset = int(match.group(2), 16)
        entry = toAddr(0x10000 + offset)
        DisassembleCommand(entry, None, True).applyTo(currentProgram, monitor)
        if getFunctionAt(entry) is None:
            name = "mac_CODE%d_%04x" % (segment, offset)
            CreateFunctionCmd(name, entry, None, SourceType.USER_DEFINED).applyTo(
                currentProgram, monitor)
        count += 1
finally:
    source.close()

println("Created %d CODE%d routine entries" % (count, segment))
