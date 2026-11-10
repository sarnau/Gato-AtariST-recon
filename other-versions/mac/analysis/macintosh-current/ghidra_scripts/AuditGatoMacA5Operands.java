// Audits representative A5 operands and attached equates.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.symbol.Equate;

public class AuditGatoMacA5Operands extends GhidraScript {
    @Override
    public void run() throws Exception {
        for (long value : new long[] { 0x10276, 0x105f2, 0x11150, 0x123b6 }) {
            Instruction instruction = currentProgram.getListing().getInstructionAt(toAddr(value));
            if (instruction == null) continue;
            for (int operand = 0; operand < instruction.getNumOperands(); operand++) {
                StringBuilder objects = new StringBuilder();
                for (Object object : instruction.getOpObjects(operand)) {
                    if (objects.length() != 0) objects.append(",");
                    objects.append(object.getClass().getSimpleName()).append(":").append(object);
                }
                StringBuilder equates = new StringBuilder();
                for (Equate equate : currentProgram.getEquateTable().getEquates(
                        instruction.getAddress(), operand)) {
                    if (equates.length() != 0) equates.append(",");
                    equates.append(equate.getName());
                }
                println("A5OP\t" + instruction.getAddress() + "\t" + operand + "\t" +
                        instruction.getDefaultOperandRepresentation(operand) + "\t" +
                        objects + "\t" + equates);
            }
        }
    }
}
