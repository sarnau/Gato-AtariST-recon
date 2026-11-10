// Reports the live data units at the verified embedded-data addresses.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.symbol.Symbol;

public class AuditGatoMacData extends GhidraScript {
    private void report(long offset) {
        Address address = toAddr(0x10000 + offset);
        Data data = currentProgram.getListing().getDataAt(address);
        Data containing = currentProgram.getListing().getDataContaining(address);
        Instruction instruction = currentProgram.getListing().getInstructionAt(address);
        Symbol symbol = currentProgram.getSymbolTable().getPrimarySymbol(address);
        println("DATA\t" + currentProgram.getName() + "\t" + address + "\t" +
            (symbol == null ? "" : symbol.getName()) + "\t" +
            (data == null ? "" : data.getDataType().getDisplayName()) + "\t" +
            (data == null ? "" : Integer.toString(data.getLength())) + "\t" +
            (containing == null ? "" : containing.getAddress().toString()) + "\t" +
            (instruction == null ? "" : instruction.toString()));
    }

    @Override
    public void run() {
        String name = currentProgram.getName();
        if (name.equals("CODE1.bin")) {
            for (long offset : new long[] { 0x236, 0x2d6, 0x2e8, 0x32a, 0x434, 0x519e }) report(offset);
        }
        else if (name.equals("CODE9.bin")) {
            for (long offset : new long[] { 0xf46, 0xf58, 0x19da }) report(offset);
        }
        else if (name.equals("CODE12.bin")) report(0x224);
        else if (name.equals("CODE13.bin")) {
            for (long offset : new long[] { 0xb6a, 0xc4e, 0xc60 }) report(offset);
        }
        else if (name.equals("CODE14.bin")) {
            for (long offset : new long[] { 0x3d4, 0xd5a, 0xf64, 0xfcb }) report(offset);
        }
    }
}
