// Models the Macintosh low-memory globals referenced by CODE 2.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.DataType;
import ghidra.program.model.data.CategoryPath;
import ghidra.program.model.data.PointerDataType;
import ghidra.program.model.data.Undefined;
import ghidra.program.model.data.VoidDataType;
import ghidra.program.model.listing.CodeUnit;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.SourceType;

public class DefineCode2LowMemoryGlobals extends GhidraScript {
    private DataType named(String name) {
        DataType type = currentProgram.getDataTypeManager().getDataType(
                new CategoryPath("/GatoMac"), name);
        if (type == null) throw new IllegalArgumentException("Missing /GatoMac/" + name);
        return type;
    }

    private DataType pointer(DataType target) {
        return new PointerDataType(target, 4, currentProgram.getDataTypeManager());
    }

    private void definePointer(String name, long offset, DataType target, String comment)
            throws Exception {
        Address address = toAddr(offset);
        DataType desired = pointer(target);
        Data existing = currentProgram.getListing().getDataAt(address);
        Instruction instruction = currentProgram.getListing().getInstructionAt(address);
        if (instruction != null) {
            throw new IllegalStateException("Instruction occupies low-memory global " +
                    name + " at " + address);
        }
        if (existing == null || !existing.getDataType().isEquivalent(desired)) {
            clearListing(address, address.add(3));
            createData(address, desired);
        }
        createLabel(address, name, true, SourceType.USER_DEFINED);
        currentProgram.getListing().setComment(address, CodeUnit.PLATE_COMMENT, comment);
        println("LOWMEM\t" + currentProgram.getName() + "\t" + address +
                "\t" + name + "\t" + desired.getDisplayName());
    }

    private void definePointer(String name, long offset, String comment)
            throws Exception {
        definePointer(name, offset, VoidDataType.dataType, comment);
    }

    @Override
    public void run() throws Exception {
        if (!currentProgram.getName().equals("CODE2.bin")) {
            println("No CODE 2 low-memory globals for " + currentProgram.getName());
            return;
        }

        Memory memory = currentProgram.getMemory();
        Address start = toAddr(0);
        MemoryBlock block = memory.getBlock(start);
        if (block == null) {
            block = memory.createUninitializedBlock(
                    "MAC_LOW_MEMORY", start, 0x400, false);
            block.setRead(true);
            block.setWrite(true);
            block.setExecute(false);
            block.setComment("Macintosh system globals and 68000 vectors used by CODE 2; analysis model only.");
        }

        definePointer("BusErrVct", 0x008, "68000 bus-error exception vector; CODE 2 tests its high word.");
        definePointer("AddrErrVct", 0x00c, "68000 address-error exception vector; CODE 2 replaces it with the poison address $0031000A.");
        definePointer("IllInstVct", 0x010, "68000 illegal-instruction exception vector; CODE 2 replaces it with the poison address $0031000A.");
        definePointer("ZeroDivVct", 0x014, "68000 divide-by-zero exception vector; CODE 2 replaces it with the poison address $0031000A.");
        definePointer("ChkVct", 0x018, "68000 CHK exception vector; CODE 2 replaces it with the poison address $0031000A.");
        definePointer("TrapVVct", 0x01c, "68000 TRAPV exception vector; CODE 2 replaces it with the poison address $0031000A.");
        definePointer("TraceVct", 0x024, "68000 trace exception vector; CODE 2 replaces it with the poison address $0031000A.");
        definePointer("Line1111", 0x02c, "Apple SysEqu: 1111 emulator exception vector; CODE 2 replaces it with the poison address $0031000A.");
        definePointer("AutoInt4", 0x070, "Apple SysEqu: level 4 autovector; CODE 2 replaces it with the poison address $0031000A.");
        definePointer("AutoInt5", 0x074, "Apple SysEqu: level 5 autovector; CODE 2 replaces it with the poison address $0031000A.");
        definePointer("AutoInt6", 0x078, "Apple SysEqu: level 6 autovector; CODE 2 replaces it with the poison address $0031000A.");
        definePointer("AutoInt7", 0x07c, "Apple SysEqu: level 7 autovector; CODE 2 replaces it with the poison address $0031000A.");
        definePointer("SonyVars", 0x134, named("SonyVarsRec"), "Apple SysEqu: pointer to the 3.5-inch disk-driver variables. ROM evidence identifies +$12 as current_drive.");
        definePointer("VIA", 0x1d4, "Apple SysEqu: VIA base-address pointer.");
        definePointer("SCCRd", 0x1d8, "Apple SysEqu: SCC base read-address pointer.");
        definePointer("JRdAddr", 0x22a, named("JRdAddrProc"), "Sony driver hook: read an address header. Inputs include A1/D1 drive state and A2/A5/A6 scratch hardware pointers; outputs are D0 error, D1 track/head, D2 sector, and D3 format.");
        definePointer("JAdrDisk", 0x252, named("JAdrDiskProc"), "Sony driver hook: D0.w selects a disk register. Outputs include A0=IWM base, A1=SonyVars, A2=VIA base, and D1=drive-state offset.");
        definePointer("Key1Trans", 0x29e, "Apple SysEqu: keyboard translator procedure pointer.");
    }
}
