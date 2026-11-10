// Restores verified CODE3 function bodies split by Macintosh Toolbox traps.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.Function;

public class RepairGatoMacFunctionBodies extends GhidraScript {
    @Override
    public void run() throws Exception {
        if (!currentProgram.getName().equals("CODE3.bin")) {
            printerr("Open CODE3.bin before running this script.");
            return;
        }

        long[] starts = {
            0x10000, 0x100e6, 0x101fc, 0x1034e, 0x1038e, 0x103ce,
            0x10474, 0x10494, 0x104f8, 0x1066c, 0x10bda
        };
        long[] ends = {
            0x100e5, 0x101fb, 0x1034d, 0x1038d, 0x103cd, 0x10473,
            0x10493, 0x104f7, 0x1066b, 0x10bd9, 0x10c45
        };

        for (int index = 0; index < starts.length; ++index) {
            Function function = getFunctionAt(toAddr(starts[index]));
            if (function == null) {
                printerr("No function at " + Long.toHexString(starts[index]));
                continue;
            }
            function.setBody(new AddressSet(toAddr(starts[index]), toAddr(ends[index])));
            println(function.getName() + ": " + function.getBody().getNumAddresses() + " bytes");
        }
    }
}
