// Reports the Macintosh low-memory globals referenced by CODE 2.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Data;
import ghidra.program.model.symbol.Symbol;

public class AuditCode2LowMemoryGlobals extends GhidraScript {
    private void report(long offset) {
        Address address = toAddr(offset);
        Data data = currentProgram.getListing().getDataAt(address);
        Symbol symbol = currentProgram.getSymbolTable().getPrimarySymbol(address);
        println("LOWMEM\t" + currentProgram.getName() + "\t" + address + "\t" +
                (symbol == null ? "" : symbol.getName()) + "\t" +
                (data == null ? "" : data.getDataType().getDisplayName()) + "\t" +
                (data == null ? "" : Integer.toString(data.getLength())));
    }

    @Override
    public void run() {
        if (!currentProgram.getName().equals("CODE2.bin")) return;
        for (long offset : new long[] {
                0x008, 0x00c, 0x010, 0x014, 0x018, 0x01c, 0x024, 0x02c,
                0x070, 0x074, 0x078, 0x07c, 0x134, 0x1d4, 0x1d8,
                0x22a, 0x252, 0x29e }) {
            report(offset);
        }
    }
}
