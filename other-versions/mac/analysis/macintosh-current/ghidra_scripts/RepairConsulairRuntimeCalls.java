// Repair callers after Consulair long arithmetic was misclassified no-return.
// @category Mac68K

import java.util.*;

import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;

public class RepairConsulairRuntimeCalls extends GhidraScript {
    private final Set<Address> callSites = new HashSet<>();

    private void collectCallsTo(long offset) {
        Address target = toAddr(offset);
        ReferenceIterator references = currentProgram.getReferenceManager().getReferencesTo(target);
        while (references.hasNext()) {
            Reference reference = references.next();
            if (reference.getReferenceType().isCall()) {
                callSites.add(reference.getFromAddress());
            }
        }
    }

    @Override
    public void run() throws Exception {
        FunctionManager functions = currentProgram.getFunctionManager();
        Listing listing = currentProgram.getListing();

        Function multiply = functions.getFunctionAt(toAddr(0x10138));
        Function divide = functions.getFunctionAt(toAddr(0x10178));
        multiply.setNoReturn(false);
        divide.setNoReturn(false);

        collectCallsTo(0x10138);
        collectCallsTo(0x10178);
        for (String argument : getScriptArgs()) {
            callSites.add(toAddr(Long.decode(argument)));
        }

        int restored = 0;
        for (Address address : callSites) {
            Instruction instruction = listing.getInstructionAt(address);
            if (instruction == null) {
                DisassembleCommand command = new DisassembleCommand(address, null, true);
                if (!command.applyTo(currentProgram, monitor)) {
                    printerr("Could not restore call at " + address);
                    continue;
                }
                instruction = listing.getInstructionAt(address);
            }
            if (instruction == null || !instruction.getFlowType().isCall()) {
                printerr("Not a call instruction at " + address);
                continue;
            }
            instruction.setFallThrough(instruction.getMaxAddress().next());
            restored++;
        }

        int repaired = 0;
        List<Function> snapshot = new ArrayList<>();
        FunctionIterator iterator = functions.getFunctions(true);
        while (iterator.hasNext()) {
            snapshot.add(iterator.next());
        }
        for (Function function : snapshot) {
            monitor.checkCancelled();
            if (function.getEntryPoint().equals(multiply.getEntryPoint()) ||
                function.getEntryPoint().equals(divide.getEntryPoint())) {
                continue;
            }
            if (CreateFunctionCmd.fixupFunctionBody(currentProgram, function, monitor)) {
                repaired++;
            }
        }
        println("Restored returning flow at " + restored + " runtime calls");
        println("Recomputed " + repaired + " function bodies");
    }
}

