// Applies typed layouts and evidence labels to Gato CODE 0 and CODE 255.
//@category Gato

import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.List;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.CodeUnit;
import ghidra.program.model.listing.Data;
import ghidra.program.model.symbol.SourceType;

public class TypeCodeResource extends GhidraScript {
    private static final String DEFAULT_TABLE_DIR =
        "/Users/sarnau/Downloads/Gato/other-versions/mac/reconstructed/data/code-resources";
    private final CategoryPath category = new CategoryPath("/GatoMac/CodeResources");

    private Address base() {
        return currentProgram.getMinAddress();
    }

    private Structure install(Structure structure) {
        DataTypeManager manager = currentProgram.getDataTypeManager();
        return (Structure) manager.addDataType(structure, DataTypeConflictHandler.REPLACE_HANDLER);
    }

    private void label(Address address, String name, String comment) throws Exception {
        createLabel(address, name, true, SourceType.USER_DEFINED);
        setPlateComment(address, comment);
    }

    private String safe(String symbol) {
        return symbol.replace('.', '_').replace('[', '_').replace(']', '_');
    }

    private Path table(String filename) {
        String[] args = getScriptArgs();
        Path directory = Paths.get(args.length == 0 ? DEFAULT_TABLE_DIR : args[0]);
        return directory.resolve(filename);
    }

    private void typeCode0() throws Exception {
        StructureDataType header = new StructureDataType(category, "Code0Header", 0);
        header.add(UnsignedLongDataType.dataType, "size_above_a5", null);
        header.add(UnsignedLongDataType.dataType, "application_globals_size", null);
        header.add(UnsignedLongDataType.dataType, "jump_table_size", null);
        header.add(UnsignedLongDataType.dataType, "jump_table_a5_offset", null);
        Structure code0Header = install(header);

        StructureDataType slot = new StructureDataType(category, "Code0LinkerSlot", 0);
        slot.add(ShortDataType.dataType, "target_or_a5_offset", null);
        slot.add(UnsignedShortDataType.dataType, "push_immediate_opcode", "Always $3f3c.");
        slot.add(UnsignedShortDataType.dataType, "segment", null);
        slot.add(UnsignedShortDataType.dataType, "load_segment_trap", "Always _LoadSeg ($a9f0).");
        Structure code0Slot = install(slot);

        Address start = base();
        clearListing(start, start.add(currentProgram.getMemory().getSize() - 1));
        createData(start, code0Header);
        label(start, "code0_header", "CODE 0 A5-world and linker-table header.");

        List<String> lines = Files.readAllLines(table("CODE0.tsv"), StandardCharsets.UTF_8);
        Address slots = start.add(16);
        createData(slots, new ArrayDataType(code0Slot, lines.size() - 1, code0Slot.getLength()));
        label(slots, "linker_slots", "136 eight-byte Segment Loader slots; see per-slot labels and comments.");
        for (int row = 1; row < lines.size(); ++row) {
            String[] fields = lines.get(row).split("\\t", -1);
            int index = Integer.parseInt(fields[0]);
            Address address = slots.add(index * 8L);
            String kind = fields[2];
            String symbol = fields[5];
            String name = (kind.equals("function") ? "jump_" : "data_") + safe(symbol);
            createLabel(address, name, true, SourceType.USER_DEFINED);
            setEOLComment(address,
                "A5+$" + fields[1].substring(2) + " " + kind + " slot: segment " +
                fields[3] + ", target $" + fields[4] + " = " + symbol + ".");
        }
        println("Typed CODE0 header and " + (lines.size() - 1) + " linker slots");
    }

    private void typeCode255() throws Exception {
        StructureDataType header = new StructureDataType(category, "Code255Header", 0);
        header.add(UnsignedShortDataType.dataType, "flags", "$ff81: version 1 initializer stream.");
        header.add(UnsignedShortDataType.dataType, "quickdraw_globals_size", null);
        header.add(UnsignedShortDataType.dataType, "application_globals_size", null);
        Structure code255Header = install(header);

        StructureDataType record = new StructureDataType(category, "Code255InitializerRecord", 0);
        record.add(UnsignedCharDataType.dataType, "tag", "Width and relocation selector.");
        record.add(UnsignedCharDataType.dataType, "filler", "Always $ff in this resource.");
        record.add(ShortDataType.dataType, "a5_offset", null);
        record.add(UnsignedLongDataType.dataType, "value", null);
        Structure code255Record = install(record);

        Address start = base();
        clearListing(start, start.add(currentProgram.getMemory().getSize() - 1));
        createData(start, code255Header);
        label(start, "code255_header", "Mac C initialized-global stream consumed by __GetGlobals.");

        List<String> lines = Files.readAllLines(table("CODE255.tsv"), StandardCharsets.UTF_8);
        Address records = start.add(6);
        createData(records, new ArrayDataType(code255Record, lines.size() - 1, code255Record.getLength()));
        label(records, "initializer_records", "35 typed A5-relative global initializer records.");
        for (int row = 1; row < lines.size(); ++row) {
            String[] fields = lines.get(row).split("\\t", -1);
            int index = Integer.parseInt(fields[0]);
            Address address = records.add(index * 8L);
            String symbol = fields[4];
            createLabel(address, "init_" + safe(symbol), true, SourceType.USER_DEFINED);
            setEOLComment(address,
                fields[1] + "-byte " + fields[2] + " initializer for A5-$" +
                fields[3] + " (" + symbol + ") = " + fields[5] + ".");
        }
        println("Typed CODE255 header and " + (lines.size() - 1) + " initializer records");
    }

    @Override
    public void run() throws Exception {
        if (currentProgram.getName().equals("CODE0.bin")) typeCode0();
        else if (currentProgram.getName().equals("CODE255.bin")) typeCode255();
        else throw new IllegalStateException("Expected CODE0.bin or CODE255.bin, got " + currentProgram.getName());
    }
}
