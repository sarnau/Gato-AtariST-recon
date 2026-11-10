// Installs the shared Macintosh low-memory and absolute-hardware model used by Gato.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.CodeUnit;
import ghidra.program.model.listing.Data;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.SourceType;

public class DefineMacSystemGlobals extends GhidraScript {
    @Override
    public AnalysisMode getScriptAnalysisMode() {
        return AnalysisMode.DISABLED;
    }

    private DataType named(String name) {
        DataType type = currentProgram.getDataTypeManager().getDataType(
            new CategoryPath("/GatoMac"), name);
        if (type == null) throw new IllegalArgumentException("Missing /GatoMac/" + name);
        return type;
    }

    private DataType pointer(DataType target) {
        return new PointerDataType(target, 4, currentProgram.getDataTypeManager());
    }

    private MemoryBlock block(String name, long start, long size, boolean write)
            throws Exception {
        Memory memory = currentProgram.getMemory();
        Address address = toAddr(start);
        MemoryBlock result = memory.getBlock(address);
        if (result == null) {
            result = memory.createUninitializedBlock(name, address, size, false);
            result.setRead(true);
            result.setWrite(write);
            result.setExecute(false);
            result.setComment("Analysis-only Macintosh system-address model.");
        }
        return result;
    }

    private void define(String name, long offset, DataType type, String comment)
            throws Exception {
        Address address = toAddr(offset);
        Data existing = getDataAt(address);
        if (existing == null || !existing.getDataType().isEquivalent(type)) {
            clearListing(address, address.add(type.getLength() - 1));
            createData(address, type);
        }
        createLabel(address, name, true, SourceType.USER_DEFINED);
        currentProgram.getListing().setComment(address, CodeUnit.PLATE_COMMENT, comment);
        println("SYSGLOBAL\t" + currentProgram.getName() + "\t" + address +
            "\t" + name + "\t" + type.getDisplayName() + "\t" + type.getLength());
    }

    private void definePointer(String name, long offset, DataType target, String comment)
            throws Exception {
        define(name, offset, pointer(target), comment);
    }

    private void definePointer(String name, long offset, String comment) throws Exception {
        definePointer(name, offset, VoidDataType.dataType, comment);
    }

    @Override
    public void run() throws Exception {
        block("MAC_LOW_MEMORY", 0, 0x400, true);
        block("MAC_SOUND_LOW", 0x7fd00, 5, true);
        block("MAC_ROM_VERSION", 0x400009, 1, false);
        block("MAC_IWM_Q6L", 0xdff9ff, 1, true);

        definePointer("BusErrVct", 0x008, "68000 bus-error exception vector.");
        definePointer("AddrErrVct", 0x00c, "68000 address-error exception vector.");
        definePointer("IllInstVct", 0x010, "68000 illegal-instruction exception vector.");
        definePointer("ZeroDivVct", 0x014, "68000 divide-by-zero exception vector.");
        definePointer("ChkVct", 0x018, "68000 CHK exception vector.");
        definePointer("TrapVVct", 0x01c, "68000 TRAPV exception vector.");
        definePointer("TraceVct", 0x024, "68000 trace exception vector.");
        definePointer("Line1111", 0x02c, "Apple SysEqu: 1111 emulator exception vector.");
        definePointer("AutoInt4", 0x070, "Apple SysEqu: level 4 autovector.");
        definePointer("AutoInt5", 0x074, "Apple SysEqu: level 5 autovector.");
        definePointer("AutoInt6", 0x078, "Apple SysEqu: level 6 autovector.");
        definePointer("AutoInt7", 0x07c, "Apple SysEqu: level 7 autovector.");
        definePointer("SonyVars", 0x134, named("SonyVarsRec"),
            "Apple SysEqu: pointer to the 3.5-inch disk-driver variables.");
        define("KeyLast", 0x184, ShortDataType.dataType,
            "Apple SysEqu: ASCII for the last valid keycode [word].");
        define("KeyTime", 0x186, LongDataType.dataType,
            "Apple SysEqu: tick count when KeyLast was received [long].");
        define("KeyRepTime", 0x18a, LongDataType.dataType,
            "Apple SysEqu: tick count when the key was last repeated [long].");
        createLabel(toAddr(0x188), "copy_protection_keyboard_mix", true,
            SourceType.USER_DEFINED);
        currentProgram.getListing().setComment(toAddr(0x188), CodeUnit.EOL_COMMENT,
            "Gato deliberately reads a long spanning KeyTime[2..3] and KeyRepTime[0..1].");
        define("KeyThresh", 0x18e, ShortDataType.dataType,
            "Apple SysEqu: key-repeat threshold [word].");
        define("KeyRepThresh", 0x190, ShortDataType.dataType,
            "Apple SysEqu: key-repeat speed [word].");
        definePointer("VIA", 0x1d4, "Apple SysEqu: VIA base-address pointer.");
        definePointer("SCCRd", 0x1d8, "Apple SysEqu: SCC base read-address pointer.");
        definePointer("JRdAddr", 0x22a, named("JRdAddrProc"),
            "Apple SysEqu/Sony driver hook for reading an address header.");
        definePointer("JAdrDisk", 0x252, named("JAdrDiskProc"),
            "Apple SysEqu/Sony driver hook for selecting a disk register.");
        definePointer("Key1Trans", 0x29e,
            "Apple SysEqu: keyboard translator procedure pointer.");

        define("SoundLow", 0x7fd00, SignedCharDataType.dataType,
            "Apple SysEqu: low sound-buffer address; Gato also uses this byte as a protection marker.");
        define("protection_marker_2", 0x7fd02, SignedCharDataType.dataType,
            "Gato protection marker in the low sound buffer.");
        define("protection_marker_3", 0x7fd04, SignedCharDataType.dataType,
            "Gato protection marker in the low sound buffer.");
        define("ROMVersionByte", 0x400009, UnsignedCharDataType.dataType,
            "Version byte read from the original Macintosh ROM image.");
        define("IWM_q6L", 0xdff9ff, UnsignedCharDataType.dataType,
            "IWM q6L hardware register selected by the Sony driver trampoline.");
    }
}
