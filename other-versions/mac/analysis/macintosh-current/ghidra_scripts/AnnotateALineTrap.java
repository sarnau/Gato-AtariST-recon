// Documents the official Consulair MacCLib pbCall routine.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.CodeUnit;
import ghidra.program.model.listing.Function;

public class AnnotateALineTrap extends GhidraScript {
    @Override
    public void run() throws Exception {
        Function function = getFunctionAt(toAddr(0x10222));
        if (function == null) throw new IllegalStateException("No function at 0x10222");
        function.setComment(
            "Official Consulair MacCLib pbCall self-modifying A-line parameter-block bridge.\n" +
            "Inputs: D0 = parameter-block pointer (moved to A0), D1.b = asynchronous flag, " +
            "D2.w = base A-line trap word. If D1.b is nonzero, bit $0400 is set. " +
            "The helper writes the resulting opcode at $10232, executes it, and returns with " +
            "the trap's result registers. The only current caller, play_sound, passes $A003 " +
            "(_Write/PBWrite; $A403 for asynchronous execution)."
        );
        setPlateComment(toAddr(0x10222), "MacCLib pbCall; see function comment.");
        setEOLComment(toAddr(0x1022e), "Patch the dynamic instruction at $10232 with D2.w.");
        setEOLComment(toAddr(0x10232), "Dynamically patched A-line opcode; currently $A003/$A403 from play_sound.");
        setEOLComment(toAddr(0x102c6), "$A003 = _Write/PBWrite; helper adds $0400 when asynchronous.");
        println("Annotated pbCall and its play_sound call setup");
    }
}
