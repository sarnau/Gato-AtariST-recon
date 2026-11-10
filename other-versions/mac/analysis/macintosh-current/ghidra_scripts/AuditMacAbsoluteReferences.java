// Inventories direct references to Macintosh low memory and absolute hardware globals.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.Symbol;

public class AuditMacAbsoluteReferences extends GhidraScript {
    private boolean relevant(long offset) {
        return offset < 0x1000 ||
            (offset >= 0x7fd00 && offset <= 0x7fdff) ||
            (offset >= 0x400000 && offset <= 0x4000ff) ||
            (offset >= 0xdff000 && offset <= 0xdfffff);
    }

    @Override
    public void run() throws Exception {
        Instruction instruction = currentProgram.getListing().getInstructionAt(
            currentProgram.getMinAddress());
        if (instruction == null)
            instruction = currentProgram.getListing().getInstructionAfter(currentProgram.getMinAddress());
        while (instruction != null && !monitor.isCancelled()) {
            for (Reference reference : instruction.getReferencesFrom()) {
                Address target = reference.getToAddress();
                if (!target.isMemoryAddress() || !relevant(target.getOffset())) continue;
                Symbol symbol = getSymbolAt(target);
                println("ABSREF\t" + currentProgram.getName() + "\t" +
                    instruction.getAddress() + "\t" + target + "\t" +
                    reference.getReferenceType() + "\t" +
                    (symbol == null ? "" : symbol.getName()));
            }
            instruction = currentProgram.getListing().getInstructionAfter(instruction.getAddress());
        }
    }
}
