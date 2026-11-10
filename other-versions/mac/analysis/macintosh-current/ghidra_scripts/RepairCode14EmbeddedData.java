// Remove a false function inside the verified CODE14 explosion sound record.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.ArrayDataType;
import ghidra.program.model.data.ByteDataType;
import ghidra.program.model.listing.Function;

public class RepairCode14EmbeddedData extends GhidraScript {
    @Override
    public void run() throws Exception {
        if (!currentProgram.getName().equals("CODE14.bin")) {
            println("Open CODE14.bin before running this script.");
            return;
        }

        Function falseFunction = getFunctionAt(toAddr(0x10f4c));
        if (falseFunction != null)
            currentProgram.getFunctionManager().removeFunction(falseFunction.getEntryPoint());

        clearListing(toAddr(0x10d5a), toAddr(0x10f61));
        createData(toAddr(0x10d5a),
                   new ArrayDataType(ByteDataType.dataType, 0x208, 1));
        println("Repaired CODE14 0x10d5a as the 0x208-byte explosion sound record.");
    }
}
