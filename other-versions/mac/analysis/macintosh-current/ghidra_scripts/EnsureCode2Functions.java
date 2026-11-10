// Restores the verified CODE 2 read-address trampoline boundary.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.SourceType;

public class EnsureCode2Functions extends GhidraScript {
    @Override
    public void run() throws Exception {
        if (!currentProgram.getName().equals("CODE2.bin")) return;
        Address entry = toAddr(0x10264);
        Address end = toAddr(0x10277);
        Function function = getFunctionAt(entry);
        if (function == null) {
            function = currentProgram.getFunctionManager().createFunction(
                "read_address_header", entry, new AddressSet(entry, end),
                SourceType.USER_DEFINED);
            if (function == null)
                throw new IllegalStateException("Could not create read_address_header");
        }
        else {
            function.setName("read_address_header", SourceType.USER_DEFINED);
            function.setBody(new AddressSet(entry, end));
        }
        println("CODE2FUNC\t" + entry + "\t" + function.getName() +
                "\t" + function.getBody().getNumAddresses());
    }
}
