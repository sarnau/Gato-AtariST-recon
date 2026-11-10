// Types CODE 2's embedded records and absolute hardware targets.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.CodeUnit;
import ghidra.program.model.listing.Data;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.SourceType;

public class DefineCode2Internals extends GhidraScript {
    private DataType named(String name) {
        DataType type = currentProgram.getDataTypeManager().getDataType(
                new CategoryPath("/GatoMac"), name);
        if (type == null) throw new IllegalArgumentException("Missing /GatoMac/" + name);
        return type;
    }

    private DataType pointer(DataType target) {
        return new PointerDataType(target, 4, currentProgram.getDataTypeManager());
    }

    private void ensureBlock(String name, long offset, long length, String comment)
            throws Exception {
        Memory memory = currentProgram.getMemory();
        Address address = toAddr(offset);
        MemoryBlock block = memory.getBlock(address);
        if (block == null) {
            block = memory.createUninitializedBlock(name, address, length, false);
            block.setRead(true);
            block.setWrite(false);
            block.setExecute(false);
            block.setComment(comment);
        }
    }

    private void define(String name, long offset, DataType type, String comment)
            throws Exception {
        Address start = toAddr(offset);
        Address end = start.add(type.getLength() - 1);
        Data data = currentProgram.getListing().getDataAt(start);
        if (data == null || !data.getDataType().isEquivalent(type)) {
            clearListing(start, end);
            createData(start, type);
        }
        createLabel(start, name, true, SourceType.USER_DEFINED);
        currentProgram.getListing().setComment(start, CodeUnit.PLATE_COMMENT, comment);
        println("CODE2DATA\t" + start + "\t" + name + "\t" +
                type.getDisplayName() + "\t" + type.getLength());
    }

    @Override
    public void run() throws Exception {
        if (!currentProgram.getName().equals("CODE2.bin")) return;

        define("saved_key1_trans", 0x10028,
               pointer(VoidDataType.dataType),
               "Saved Key1Trans procedure pointer, restored after the disk check.");
        define("read_parameter_block", 0x10174,
               named("SonyReadParameterBlock"),
               "64-byte synchronous _Read parameter block used to seek to track 78.");
        define("sector_buffer", 0x101b4,
               pointer(ByteDataType.dataType),
               "Pointer returned by _NewPtr for the temporary 600-byte sector buffer.");
        define("seek_attempts", 0x10262,
               UnsignedShortDataType.dataType,
               "Mutable count of read-address attempts; bounded at twenty.");
        define("address_mark", 0x10278,
               UnsignedLongDataType.dataType,
               "Negative wait-request sentinel ($FFFFFFFF) passed in A5 to JRdAddr.");
        define("address_buffer", 0x1027c,
               new ArrayDataType(UnsignedCharDataType.dataType, 6, 1),
               "JRdAddr preamble/trailer bytes: D5 AA 96 DE AA FF.");

        ensureBlock("SOUND_LOW_MODEL", 0x0007fd00, 5,
                    "Original Macintosh low sound buffer; CODE 2 stores three protection markers here.");
        define("SoundLow", 0x0007fd00, UnsignedCharDataType.dataType,
               "Apple SoundLow base and first protection marker ($FE).");
        define("protection_marker_2", 0x0007fd02, UnsignedCharDataType.dataType,
               "Second successful timing-window marker ($FD).");
        define("protection_marker_3", 0x0007fd04, UnsignedCharDataType.dataType,
               "Third successful timing-window marker ($FC).");

        ensureBlock("ROM_VERSION_BYTE_MODEL", 0x00400009, 1,
                    "ROM header version byte used by CODE 2's later-machine escape.");
        define("ROMVersionByte", 0x00400009, UnsignedCharDataType.dataType,
               "Low byte of the original Macintosh ROM version word.");

        ensureBlock("IWM_Q6L_MODEL", 0x00dff9ff, 1,
                    "IWM q6L data-register address used for raw GCR-byte reads.");
        define("IWM_q6L", 0x00dff9ff, UnsignedCharDataType.dataType,
               "IWM q6L data register; reads return raw disk bytes with bit 7 indicating validity.");
    }
}
