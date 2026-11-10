//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.lang.Register;

public class ProbeRegisterStorage extends GhidraScript {
    @Override
    public void run() throws Exception {
        for (String name : new String[] {"D0", "D0w", "D0b", "D1", "D1w", "D1b", "A0", "A1"}) {
            Register register = currentProgram.getRegister(name);
            println(name + " = " + (register == null ? "null" :
                register.getName() + ", bytes=" + register.getMinimumByteSize() +
                ", base=" + register.getBaseRegister().getName() +
                ", address=" + register.getAddress() +
                ", lsb=" + register.getLeastSignificantBit()));
        }
    }
}
