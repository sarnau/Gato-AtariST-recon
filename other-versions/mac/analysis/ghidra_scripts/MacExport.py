# Export one C-like decompilation file per CODE segment.
#@category Gato

from ghidra.app.decompiler import DecompInterface

import os


args = getScriptArgs()
output = os.path.join(args[0], currentProgram.getName().replace(".bin", ".c"))
if not os.path.isdir(args[0]):
    os.makedirs(args[0])

decompiler = DecompInterface()
decompiler.openProgram(currentProgram)
functions = currentProgram.getFunctionManager().getFunctions(True)
parts = []
count = 0

while functions.hasNext():
    function = functions.next()
    result = decompiler.decompileFunction(function, 120, monitor)
    parts.append("/* CODE segment address %s */\n" % function.getEntryPoint())
    if result.decompileCompleted():
        parts.append(result.getDecompiledFunction().getC())
    else:
        parts.append("/* decompilation failed: %s */\n" % result.getErrorMessage())
    parts.append("\n")
    count += 1

destination = open(output, "w")
try:
    destination.write("".join(parts))
finally:
    destination.close()

println("Exported %d functions to %s" % (count, output))
