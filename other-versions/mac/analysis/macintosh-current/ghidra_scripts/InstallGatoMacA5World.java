// Gives the decompiler a typed, relocatable analysis model for the A5 globals.
//@category Gato

import java.math.BigInteger;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.List;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.CategoryPath;
import ghidra.program.model.data.DataType;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.ProgramContext;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Data;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.SourceType;

public class InstallGatoMacA5World extends GhidraScript {
    private static final long MODEL_BASE = 0x01000000;
    private static final long A5_VALUE = MODEL_BASE + 0x1600;
    private static final long GLOBALS_SIZE = 0x1600;
    private static final long ABOVE_A5_SIZE = 0x0460;
    private static final String DEFAULT_TABLE =
        "/Users/sarnau/Downloads/Gato/other-versions/mac/reconstructed/data/code-resources/CODE0.tsv";

    @Override
    public AnalysisMode getScriptAnalysisMode() {
        // The synthetic globals and linker stubs exist only to improve data-flow
        // and call rendering. Running analyzers over 92 artificial RTS bodies per
        // segment adds no evidence and can keep project saves waiting indefinitely.
        return AnalysisMode.DISABLED;
    }

    private String safe(String symbol) {
        return symbol.replace('.', '_').replace('[', '_').replace(']', '_');
    }

    private MemoryBlock exactBlock(Memory memory, String name, Address start,
            long size, boolean initialized, boolean execute) throws Exception {
        MemoryBlock block = memory.getBlock(name);
        if (block != null && (!block.getStart().equals(start) || block.getSize() != size)) {
            memory.removeBlock(block, monitor);
            block = null;
        }
        if (block == null) {
            block = initialized
                ? memory.createInitializedBlock(name, start, size, (byte)0, monitor, false)
                : memory.createUninitializedBlock(name, start, size, false);
        }
        block.setRead(true);
        block.setWrite(true);
        block.setExecute(execute);
        block.setComment("Relocatable analysis model at a synthetic address; not a runtime absolute address.");
        return block;
    }

    private int installJumpTable(Memory memory, Path table) throws Exception {
        List<String> lines = Files.readAllLines(table, StandardCharsets.UTF_8);
        int functions = 0;
        for (int row = 1; row < lines.size(); ++row) {
            String[] fields = lines.get(row).split("\\t", -1);
            long offset = Long.decode(fields[1]);
            String kind = fields[2];
            String symbol = safe(fields[5]);
            Address slot = toAddr(A5_VALUE + offset);
            if (!kind.equals("function")) {
                if (getSymbolAt(slot) == null)
                    createLabel(slot, symbol, true, SourceType.USER_DEFINED);
                continue;
            }

            // A CODE 0 call targets two bytes into the eight-byte linker slot:
            // MOVE.W #segment,-(SP); _LoadSeg.  An RTS is an analysis-only
            // stand-in that gives Ghidra a returning body without pretending
            // that the pre-load bytes are the runtime-patched jump address.
            Address entry = slot.add(2);
            byte[] bytes = new byte[2];
            memory.getBytes(entry, bytes);
            if (bytes[0] != 0x4e || bytes[1] != 0x75) {
                clearListing(entry, entry.add(1));
                memory.setBytes(entry, new byte[] { 0x4e, 0x75 });
            }
            if (getInstructionAt(entry) == null) disassemble(entry);
            Function function = getFunctionAt(entry);
            if (function == null) function = createFunction(entry, symbol);
            else function.setName(symbol, SourceType.USER_DEFINED);
            function.setComment("Synthetic A5 jump-table entry for CODE 0 slot A5+$" +
                fields[1].substring(2) + "; segment " + fields[3] +
                ", target $" + fields[4] + ".");
            println("A5JUMP\t" + currentProgram.getName() + "\t" + entry +
                "\t" + symbol + "\t" + fields[3] + "\t" + fields[4]);
            functions++;
        }
        return functions;
    }

    @Override
    public void run() throws Exception {
        Memory memory = currentProgram.getMemory();
        Address globalsAddress = toAddr(MODEL_BASE);
        MemoryBlock block = exactBlock(memory, "A5_GLOBALS_MODEL", globalsAddress,
            GLOBALS_SIZE, false, false);
        MemoryBlock jumpBlock = exactBlock(memory, "A5_JUMP_TABLE_MODEL", toAddr(A5_VALUE),
            ABOVE_A5_SIZE, true, true);

        DataType globals = currentProgram.getDataTypeManager().getDataType(
            new CategoryPath("/GatoMac"), "A5GameGlobals");
        if (globals == null) throw new IllegalStateException("Missing /GatoMac/A5GameGlobals");
        Data existingGlobals = getDataAt(globalsAddress);
        if (existingGlobals == null ||
                !existingGlobals.getDataType().isEquivalent(globals)) {
            clearListing(globalsAddress, globalsAddress.add(GLOBALS_SIZE - 1));
            createData(globalsAddress, globals);
        }
        if (getSymbolAt(globalsAddress) == null) {
            createLabel(globalsAddress, "a5_globals_model", true, SourceType.USER_DEFINED);
        }
        Path table = Paths.get(getScriptArgs().length == 0 ? DEFAULT_TABLE : getScriptArgs()[0]);
        int jumpFunctions = installJumpTable(memory, table);

        Register a5 = currentProgram.getRegister("A5");
        if (a5 == null) throw new IllegalStateException("A5 register is unavailable");
        ProgramContext context = currentProgram.getProgramContext();
        context.setValue(a5, currentProgram.getMinAddress(), currentProgram.getMaxAddress(),
                         BigInteger.valueOf(A5_VALUE));
        println("A5WORLD\t" + currentProgram.getName() + "\t" +
                block.getStart() + "\t" + block.getEnd() + "\tA5=" +
                Long.toHexString(A5_VALUE) + "\tjump=" + jumpBlock.getStart() +
                "-" + jumpBlock.getEnd() + "\tfunctions=" + jumpFunctions);
    }
}
