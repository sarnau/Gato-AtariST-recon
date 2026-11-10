// Creates persistent stack locals only where offset, width, and role are proven.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.StackFrame;
import ghidra.program.model.listing.Variable;
import ghidra.program.model.symbol.SourceType;

public class ApplyVerifiedLocalVariables extends GhidraScript {
    private DataTypeManager dtm;

    @Override
    public AnalysisMode getScriptAnalysisMode() {
        return AnalysisMode.DISABLED;
    }

    private DataType named(String name) {
        DataType type = dtm.getDataType(new CategoryPath("/GatoMac"), name);
        if (type == null) throw new IllegalArgumentException("Missing /GatoMac/" + name);
        return type;
    }

    private DataType ptr(DataType type) {
        return new PointerDataType(type, 4, dtm);
    }

    private DataType array(DataType type, int count) {
        return new ArrayDataType(type, count, type.getLength());
    }

    private void local(long address, int offset, String name, DataType type) throws Exception {
        Function function = getFunctionAt(toAddr(address));
        if (function == null) throw new IllegalStateException("No function at " + Long.toHexString(address));
        StackFrame frame = function.getStackFrame();
        Variable old = frame.getVariableContaining(offset);
        if (old != null && old.getStackOffset() == offset) {
            old.setName(name, SourceType.USER_DEFINED);
            old.setDataType(type, SourceType.USER_DEFINED);
            println("LOCAL\t" + currentProgram.getName() + "\t" + function.getName() +
                "\t" + offset + "\t" + name + "\tupdated\t" +
                old.getDataType().getDisplayName());
            return;
        }
        frame.createVariable(name, offset, type, SourceType.USER_DEFINED);
        println("LOCAL\t" + currentProgram.getName() + "\t" + function.getName() +
            "\t" + offset + "\t" + name + "\tcreated\t" +
            type.getDisplayName());
    }

    @Override
    public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager();
        DataType chr = CharDataType.dataType;
        DataType sint = IntegerDataType.dataType;
        DataType sshort = ShortDataType.dataType;
        DataType bool = BooleanDataType.dataType;
        DataType grafPortPointer = ptr(named("GrafPort"));
        String program = currentProgram.getName();

        if (program.equals("CODE1.bin")) {
            local(0x15e70, -44, "parameters", named("IOOpenParam"));
            local(0x15eb4, -54, "parameters", named("IOParam"));
            local(0x15ee0, -54, "parameters", named("IOParam"));
            local(0x15f08, -26, "parameters", named("IOParamHeader"));
            local(0x15f20, -54, "parameters", named("IOParam"));
        }
        else if (program.equals("CODE5.bin")) {
            local(0x10000, -0x22, "index", sint);
            local(0x10000, -0x1e, "settings_bytes", array(chr, 12));
            local(0x10000, -0x12, "item", sshort);
            local(0x10000, -0x10, "dialog", grafPortPointer);
        }
        else if (program.equals("CODE6.bin")) {
            local(0x10000, -0x1e, "loaded", bool);
            local(0x10000, -0x1c, "item", sshort);
            local(0x10000, -0x16, "slot_text", array(chr, 2));
            local(0x10000, -0x10, "slot_copy", sshort);
            local(0x1052e, -50, "parameters", named("CntrlParam"));
        }
        else if (program.equals("CODE9.bin")) {
            local(0x105de, -0x122, "mission", named("MissionHeader"));
            local(0x105de, -0x1a, "item", sshort);
            local(0x105de, -0x18, "dialog", grafPortPointer);
            local(0x105de, -0x10, "mission_number_copy", sshort);
            local(0x11418, -0x26, "number", array(chr, 10));
            local(0x11418, -0x1c, "ship_copy", ptr(named("ShipSlot")));
            local(0x11418, -0x18, "event_copy", ptr(named("EventRecord")));
            local(0x115bc, -0x64, "dialog_selected", bool);
            local(0x115bc, -0x42, "number", array(chr, 20));
            local(0x115bc, -0x2e, "class_item", sshort);
            local(0x115bc, -0x24, "ship_copy", ptr(named("ShipSlot")));
            local(0x115bc, -0x20, "event_copy", ptr(named("EventRecord")));
        }
        else {
            println("No verified local-variable set for " + program);
        }
    }
}
