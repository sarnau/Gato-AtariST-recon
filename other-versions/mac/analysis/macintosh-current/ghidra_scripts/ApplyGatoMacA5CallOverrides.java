// Converts verified A5 Segment Loader calls from CALLIND to named direct-call overrides.
//@category Gato

import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.scalar.Scalar;
import ghidra.program.model.symbol.RefType;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.program.model.symbol.SourceType;

public class ApplyGatoMacA5CallOverrides extends GhidraScript {
    private static final long A5_VALUE = 0x01001600L;
    private static final String DEFAULT_TABLE =
        "/Users/sarnau/Downloads/Gato/other-versions/mac/reconstructed/data/code-resources/CODE0.tsv";
    private final Map<Long, Address> targets = new HashMap<>();

    @Override
    public AnalysisMode getScriptAnalysisMode() {
        return AnalysisMode.DISABLED;
    }

    private void load(Path table) throws Exception {
        List<String> lines = Files.readAllLines(table, StandardCharsets.UTF_8);
        for (int row = 1; row < lines.size(); ++row) {
            String[] fields = lines.get(row).split("\\t", -1);
            if (!fields[2].equals("function")) continue;
            long displacement = Long.decode(fields[1]) + 2;
            targets.put(displacement, toAddr(A5_VALUE + displacement));
        }
    }

    private boolean hasA5(Object[] objects) {
        for (Object object : objects)
            if (object instanceof Register &&
                    ((Register)object).getName().equalsIgnoreCase("A5")) return true;
        return false;
    }

    private Long displacement(Instruction instruction) {
        for (int operand = 0; operand < instruction.getNumOperands(); ++operand) {
            Object[] objects = instruction.getOpObjects(operand);
            if (!hasA5(objects)) continue;
            for (Object object : objects) {
                if (!(object instanceof Scalar)) continue;
                long value = ((Scalar)object).getSignedValue();
                if (targets.containsKey(value)) return value;
            }
        }
        return null;
    }

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        load(Paths.get(args.length == 0 ? DEFAULT_TABLE : args[0]));
        ReferenceManager references = currentProgram.getReferenceManager();
        int count = 0;
        Instruction instruction = currentProgram.getListing().getInstructionAfter(toAddr(0xffff));
        while (instruction != null && instruction.getAddress().getOffset() < 0x01000000L &&
                !monitor.isCancelled()) {
            Long value = displacement(instruction);
            if (value != null && instruction.getFlowType().isCall()) {
                for (Reference old : references.getReferencesFrom(instruction.getAddress())) {
                    if (old.getReferenceType() == RefType.CALL_OVERRIDE_UNCONDITIONAL)
                        references.delete(old);
                }
                Reference reference = references.addMemoryReference(
                    instruction.getAddress(), targets.get(value),
                    RefType.CALL_OVERRIDE_UNCONDITIONAL, SourceType.USER_DEFINED,
                    Reference.MNEMONIC);
                references.setPrimary(reference, true);
                println("A5CALL\t" + currentProgram.getName() + "\t" +
                    instruction.getAddress() + "\t" + targets.get(value));
                count++;
            }
            instruction = currentProgram.getListing().getInstructionAfter(instruction.getAddress());
        }
        println("A5CALLS\t" + currentProgram.getName() + "\t" + count);
    }
}
