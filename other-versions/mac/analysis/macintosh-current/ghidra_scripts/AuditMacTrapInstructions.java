// Reports every decoded A-line instruction, including ones omitted by decompilation.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.listing.Function;

public class AuditMacTrapInstructions extends GhidraScript {
    @Override
    public AnalysisMode getScriptAnalysisMode() {
        return AnalysisMode.DISABLED;
    }

    @Override
    public void run() throws Exception {
        int count = 0;
        InstructionIterator instructions =
            currentProgram.getListing().getInstructions(true);
        while (instructions.hasNext()) {
            Instruction instruction = instructions.next();
            if (instruction.getAddress().getOffset() >= 0x01000000L ||
                instruction.getLength() < 2) continue;
            int word = currentProgram.getMemory().getShort(
                instruction.getAddress()) & 0xffff;
            if ((word & 0xf000) != 0xa000) continue;
            Function function = currentProgram.getFunctionManager().
                getFunctionContaining(instruction.getAddress());
            println("TRAP\t" + currentProgram.getName() + "\t" +
                instruction.getAddress() + "\t0x" +
                Integer.toHexString(word) + "\t" +
                (function == null ? "" : function.getName()));
            count++;
        }
        println("TRAPCOUNT\t" + currentProgram.getName() + "\t" + count);
    }
}
