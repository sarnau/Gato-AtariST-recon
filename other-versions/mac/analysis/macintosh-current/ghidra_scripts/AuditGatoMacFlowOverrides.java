// Reports every non-default instruction flow override in the current program.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.FlowOverride;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;

public class AuditGatoMacFlowOverrides extends GhidraScript {
    @Override
    public void run() throws Exception {
        InstructionIterator instructions = currentProgram.getListing().getInstructions(true);
        int count = 0;
        while (instructions.hasNext()) {
            Instruction instruction = instructions.next();
            FlowOverride override = instruction.getFlowOverride();
            if (override == FlowOverride.NONE) continue;
            StringBuilder flows = new StringBuilder();
            for (Address target : instruction.getDefaultFlows()) {
                if (flows.length() != 0) flows.append(',');
                flows.append(target);
            }
            println("FLOW\t" + currentProgram.getName() + "\t" +
                instruction.getAddress() + "\t" + override + "\t" +
                instruction.toString() + "\t" + flows);
            count++;
        }
        println("FLOW_TOTAL\t" + currentProgram.getName() + "\t" + count);
    }
}
