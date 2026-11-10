// Audits CODE 2's restored function, embedded data, and absolute targets.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Symbol;

public class AuditCode2Model extends GhidraScript {
    private void data(long offset) {
        Address address = toAddr(offset);
        Data value = currentProgram.getListing().getDataAt(address);
        Symbol symbol = currentProgram.getSymbolTable().getPrimarySymbol(address);
        println("CODE2MODEL\tdata\t" + address + "\t" +
                (symbol == null ? "" : symbol.getName()) + "\t" +
                (value == null ? "" : value.getDataType().getDisplayName()) + "\t" +
                (value == null ? "" : value.getLength()));
    }

    @Override
    public void run() {
        if (!currentProgram.getName().equals("CODE2.bin")) return;
        Function function = getFunctionAt(toAddr(0x10264));
        println("CODE2MODEL\tfunction\t00010264\t" +
                (function == null ? "" : function.getName()) + "\t" +
                (function == null ? "" : function.getSignature().toString()) + "\t" +
                (function == null ? "" : function.getBody().getNumAddresses()));
        for (long offset : new long[] {
                0x10028, 0x10174, 0x101b4, 0x10262, 0x10278, 0x1027c,
                0x7fd00, 0x7fd02, 0x7fd04, 0x400009, 0xdff9ff }) data(offset);
    }
}
