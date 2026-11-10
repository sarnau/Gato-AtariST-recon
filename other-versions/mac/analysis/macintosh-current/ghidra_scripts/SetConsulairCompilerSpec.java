// Selects the two-byte-aligned, 32-bit-int Consulair Mac C compiler model.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.lang.CompilerSpecID;

public class SetConsulairCompilerSpec extends GhidraScript {
    @Override
    public void run() throws Exception {
        CompilerSpecID target = new CompilerSpecID("align2_int32");
        CompilerSpecID current = currentProgram.getCompilerSpec().getCompilerSpecID();
        if (!current.equals(target))
            currentProgram.setLanguage(currentProgram.getLanguage(), target, false, monitor);
        int integerSize = currentProgram.getDataTypeManager().getDataOrganization().getIntegerSize();
        if (integerSize != 4)
            throw new IllegalStateException("Consulair int must be four bytes, got " + integerSize);
        println("CONSULAIR_COMPILER\t" + currentProgram.getName() + "\t" +
            currentProgram.getCompilerSpec().getCompilerSpecID() + "\tint=" + integerSize + "\tPASS");
    }
}
