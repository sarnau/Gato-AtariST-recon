// Clears stale CALL_RETURN overrides from calls to LMULS.
// @category GatoMac

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.FlowOverride;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;

public class ClearSignedLongMultiplyFlowOverrides extends GhidraScript {
    private static final long SIGNED_LONG_MULTIPLY = 0x10138;

    @Override
    public void run() throws Exception {
        Address target = currentProgram.getAddressFactory()
            .getDefaultAddressSpace().getAddress(SIGNED_LONG_MULTIPLY);
        InstructionIterator instructions = currentProgram.getListing().getInstructions(true);
        int cleared = 0;

        while (instructions.hasNext()) {
            Instruction instruction = instructions.next();
            if (instruction.getFlowOverride() != FlowOverride.CALL_RETURN) {
                continue;
            }
            for (Address flow : instruction.getDefaultFlows()) {
                if (target.equals(flow)) {
                    instruction.setFlowOverride(FlowOverride.NONE);
                    println("Cleared LMULS flow override at " +
                        instruction.getAddress());
                    cleared++;
                    break;
                }
            }
        }

        println("Cleared " + cleared + " LMULS CALL_RETURN overrides");
    }
}
