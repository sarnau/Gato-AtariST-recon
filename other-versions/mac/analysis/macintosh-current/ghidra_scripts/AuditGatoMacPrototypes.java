// Reports exact custom register storage for every function in the program.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.Parameter;

public class AuditGatoMacPrototypes extends GhidraScript {
    @Override
    public void run() throws Exception {
        FunctionIterator functions = currentProgram.getFunctionManager().getFunctions(true);
        while (functions.hasNext()) {
            Function function = functions.next();
            StringBuilder parameters = new StringBuilder();
            for (Parameter parameter : function.getParameters()) {
                if (parameters.length() != 0) parameters.append(';');
                parameters.append(parameter.getName()).append(':')
                    .append(parameter.getDataType().getDisplayName()).append('@')
                    .append(parameter.getVariableStorage());
            }
            println("PROTO\t" + currentProgram.getName() + "\t" +
                function.getEntryPoint() + "\t" + function.getName() + "\t" +
                function.hasCustomVariableStorage() + "\t" +
                function.getReturnType().getDisplayName() + "@" +
                function.getReturn().getVariableStorage() + "\t" + parameters);
        }
    }
}
