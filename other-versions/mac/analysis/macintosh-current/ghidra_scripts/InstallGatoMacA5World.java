// Gives the decompiler a typed, relocatable analysis model for the A5 globals.
//@category Gato

import java.math.BigInteger;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.CategoryPath;
import ghidra.program.model.data.DataType;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.ProgramContext;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.SourceType;

public class InstallGatoMacA5World extends GhidraScript {
    private static final long MODEL_BASE = 0x01000000;
    private static final long A5_VALUE = MODEL_BASE + 0x1600;

    @Override
    public void run() throws Exception {
        Memory memory = currentProgram.getMemory();
        Address globalsAddress = toAddr(MODEL_BASE);
        MemoryBlock block = memory.getBlock("A5_GLOBALS_MODEL");
        if (block != null && !block.getStart().equals(globalsAddress)) {
            memory.removeBlock(block, monitor);
            block = null;
        }
        if (block == null) {
            block = memory.createUninitializedBlock(
                "A5_GLOBALS_MODEL", globalsAddress, A5_VALUE, false);
            block.setRead(true);
            block.setWrite(true);
            block.setExecute(false);
            block.setComment("Relocatable analysis model at a synthetic address; not a runtime absolute address.");
        }

        DataType globals = currentProgram.getDataTypeManager().getDataType(
            new CategoryPath("/GatoMac"), "A5GameGlobals");
        if (globals == null) throw new IllegalStateException("Missing /GatoMac/A5GameGlobals");
        if (getDataAt(globalsAddress) == null) createData(globalsAddress, globals);
        if (getSymbolAt(globalsAddress) == null) {
            createLabel(globalsAddress, "a5_globals_model", true, SourceType.USER_DEFINED);
        }

        Register a5 = currentProgram.getRegister("A5");
        if (a5 == null) throw new IllegalStateException("A5 register is unavailable");
        ProgramContext context = currentProgram.getProgramContext();
        context.setValue(a5, currentProgram.getMinAddress(), currentProgram.getMaxAddress(),
                         BigInteger.valueOf(A5_VALUE));
        println("A5WORLD\t" + currentProgram.getName() + "\t" +
                block.getStart() + "\t" + block.getEnd() + "\tA5=" +
                Long.toHexString(A5_VALUE));
    }
}
