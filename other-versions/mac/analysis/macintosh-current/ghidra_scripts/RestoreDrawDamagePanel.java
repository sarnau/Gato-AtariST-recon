// Restores a Mac routine whose entry was temporarily lost while repairing
// returning Consulair runtime-call fallthrough.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.SourceType;

public class RestoreDrawDamagePanel extends GhidraScript {
    @Override
    public void run() throws Exception {
        Address entry = toAddr(0x1481a);
        Address end = toAddr(0x14b61);
        Function existing = getFunctionAt(entry);
        if (existing != null) {
            existing.setName("draw_damage_panel", SourceType.USER_DEFINED);
            println("Already present: " + existing.getName());
            return;
        }
        Function created = currentProgram.getFunctionManager().createFunction(
            "draw_damage_panel", entry, new AddressSet(entry, end), SourceType.USER_DEFINED);
        if (created == null) throw new IllegalStateException("createFunction returned null");
        println("Restored draw_damage_panel at " + entry + " through " + end);
    }
}
