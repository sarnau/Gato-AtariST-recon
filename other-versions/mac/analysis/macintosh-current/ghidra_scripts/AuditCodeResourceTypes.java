// Verifies the typed CODE 0 and CODE 255 data models.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Data;
import ghidra.program.model.symbol.SymbolIterator;

public class AuditCodeResourceTypes extends GhidraScript {
    @Override
    public void run() throws Exception {
        Address base = currentProgram.getMinAddress();
        Data header = getDataAt(base);
        if (header == null) throw new IllegalStateException("Missing typed header at " + base);
        int expectedLabels;
        String expectedHeader;
        if (currentProgram.getName().equals("CODE0.bin")) {
            expectedHeader = "Code0Header";
            expectedLabels = 138; // header, array, and 136 slot labels
            if (header.getLength() != 16)
                throw new IllegalStateException("CODE0 header must be 16 bytes, got " + header.getLength());
            Data slots = getDataAt(base.add(16));
            if (slots == null || slots.getLength() != 136 * 8)
                throw new IllegalStateException("CODE0 linker slots must occupy 1088 bytes");
        }
        else if (currentProgram.getName().equals("CODE255.bin")) {
            expectedHeader = "Code255Header";
            expectedLabels = 37; // header, array, and 35 record labels
            if (header.getLength() != 6)
                throw new IllegalStateException("CODE255 header must be 6 bytes, got " + header.getLength());
            Data records = getDataAt(base.add(6));
            if (records == null || records.getLength() != 35 * 8)
                throw new IllegalStateException("CODE255 initializer records must occupy 280 bytes");
        }
        else throw new IllegalStateException("Unexpected program " + currentProgram.getName());
        if (!header.getDataType().getName().equals(expectedHeader))
            throw new IllegalStateException("Expected " + expectedHeader + ", got " + header.getDataType());
        int labels = 0;
        SymbolIterator symbols = currentProgram.getSymbolTable().getAllSymbols(true);
        while (symbols.hasNext()) {
            if (symbols.next().getSource() == ghidra.program.model.symbol.SourceType.USER_DEFINED) ++labels;
        }
        if (labels < expectedLabels)
            throw new IllegalStateException("Expected at least " + expectedLabels + " labels, got " + labels);
        println("CODE_RESOURCE_AUDIT\t" + currentProgram.getName() + "\t" +
            header.getDataType().getName() + "\tlabels=" + labels + "\tPASS");
    }
}
