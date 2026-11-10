// Clears stale CALL_RETURN overrides from JSRs to returning arithmetic helpers.
// Tail BRA overrides inside the helpers are intentionally retained.
//@category Gato

import java.util.HashSet;
import java.util.Set;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.FlowOverride;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;

public class ClearReturningRuntimeCallFlowOverrides extends GhidraScript {
    @Override
    public void run() throws Exception {
        Set<Address> returningHelpers = new HashSet<>();
        returningHelpers.add(toAddr(0x10138)); // LMULS
        returningHelpers.add(toAddr(0x10178)); // LDIVS

        InstructionIterator instructions = currentProgram.getListing().getInstructions(true);
        int cleared = 0;
        while (instructions.hasNext()) {
            Instruction instruction = instructions.next();
            if (instruction.getFlowOverride() != FlowOverride.CALL_RETURN ||
                !instruction.getMnemonicString().equalsIgnoreCase("jsr")) {
                continue;
            }
            for (Address target : instruction.getDefaultFlows()) {
                if (returningHelpers.contains(target)) {
                    instruction.setFlowOverride(FlowOverride.NONE);
                    println("Cleared stale arithmetic CALL_RETURN at " +
                        instruction.getAddress() + " -> " + target);
                    cleared++;
                    break;
                }
            }
        }
        println("Cleared " + cleared + " stale arithmetic CALL_RETURN overrides");
    }
}
