// Restores instruction-proven Consulair runtime function bodies.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.SourceType;

public class RepairConsulairRuntimeBodies extends GhidraScript {
    @Override
    public void run() throws Exception {
        if (!currentProgram.getName().equals("CODE1.bin")) {
            printerr("Open CODE1.bin before running this script.");
            return;
        }

        Function function = getFunctionAt(toAddr(0x10222));
        if (function == null) {
            throw new IllegalStateException("No pbCall function at 0x10222");
        }

        function.setName("pbCall", SourceType.USER_DEFINED);
        function.setBody(new AddressSet(toAddr(0x10222), toAddr(0x10235)));
        println("pbCall: restored official 20-byte MacCLib body; " +
                "0x10236 onward remains Gato static parameter-block data");
    }
}
