// Repairs and documents the non-standard Consulair runtime control flows in CODE1.
//@category Gato

import java.util.ArrayList;
import java.util.List;

import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.pcode.Varnode;
import ghidra.program.model.symbol.SourceType;

public class ModelConsulairRuntimeFlows extends GhidraScript {
    private VariableStorage storage(String registerName) throws Exception {
        ghidra.program.model.lang.Register register = currentProgram.getRegister(registerName);
        Varnode value = new Varnode(
            currentProgram.getAddressFactory().getRegisterSpace().getAddress(
                register.getAddress().getOffset()), register.getMinimumByteSize());
        return new VariableStorage(currentProgram, value);
    }

    private void createSignalEntry() throws Exception {
        Address entry = toAddr(0x10122);
        if (getInstructionAt(entry) == null) {
            DisassembleCommand command = new DisassembleCommand(entry, null, true);
            if (!command.applyTo(currentProgram))
                throw new IllegalStateException("Could not disassemble Signal at 0x10122: " + command.getStatusMsg());
        }
        createLabel(entry, "Signal", true, SourceType.USER_DEFINED);
        Function signal = getFunctionAt(entry);
        if (signal == null) signal = createFunction(entry, "Signal");
        if (signal != null) {
            ReturnParameterImpl result = new ReturnParameterImpl(
                VoidDataType.dataType, VariableStorage.VOID_STORAGE, currentProgram);
            List<Variable> parameters = new ArrayList<>();
            parameters.add(new ParameterImpl(
                "signal", LongDataType.dataType, storage("D0"), currentProgram));
            signal.updateFunction(Function.UNKNOWN_CALLING_CONVENTION_STRING, result, parameters,
                Function.FunctionUpdateType.CUSTOM_STORAGE, true, SourceType.USER_DEFINED);
            signal.setNoReturn(true);
            signal.setComment(
                "Consulair Mac C Signal unwinder. D0 carries the single nonzero signal value. " +
                "The routine walks A6 frames until it finds the CatchSignal continuation, " +
                "restores the saved SP, mirrors D0 to A0, and jumps to the catcher; it does " +
                "not return to its immediate caller and therefore has a void/no-return prototype.");
        }
        setPlateComment(entry, "Signal: internal non-local return entry paired with CatchSignal.");
        setEOLComment(toAddr(0x10130), "Restore the SP saved by CatchSignal in the selected A6 frame.");
        setEOLComment(toAddr(0x10136), "Jump to CatchSignal's saved continuation; no sequential return.");
    }

    private void annotateDivision(long address, String signedness) {
        Function function = getFunctionAt(toAddr(address));
        if (function == null) return;
        function.setComment(
            "Consulair " + signedness + " 32-bit divide. Input D1 = dividend, D0 = divisor. " +
            "Output D1 = quotient (the primary C result) and D0 = remainder (a secondary ABI result). " +
            "Ghidra's function model permits one source-level return value, so D0 is intentionally " +
            "documented as a side result rather than misrepresented as extraout_D0.");
        setEOLComment(toAddr(address + (address == 0x10178 ? 0x1c : 0x38)),
            "Runtime divide returns quotient in D1 and remainder in D0.");
    }

    private void annotateTrapBridge() {
        Function function = getFunctionAt(toAddr(0x10222));
        if (function != null) function.setComment(
            "Consulair self-modifying A-line parameter-block trap bridge. D0 supplies the " +
            "parameter block (copied to A0), D1.b selects asynchronous execution, and D2.w " +
            "supplies the trap word. The bridge ORs $0400 for asynchronous calls, writes the " +
            "word at 0x10232, executes it, and returns the trap result in D0. The instruction " +
            "write is intentional code generation, not an invalid read-only-memory access.");
        setPlateComment(toAddr(0x10222), "Dynamic A-line trap bridge; intentionally self-modifying.");
        setEOLComment(toAddr(0x1022e), "Write the selected A-line opcode into the next instruction.");
        setEOLComment(toAddr(0x10232), "Execution point for the dynamically generated trap opcode.");
    }

    @Override
    public void run() throws Exception {
        if (!currentProgram.getName().equals("CODE1.bin"))
            throw new IllegalStateException("This script applies only to CODE1.bin");
        createSignalEntry();
        annotateDivision(0x10178, "signed");
        annotateDivision(0x101a0, "unsigned");
        annotateTrapBridge();
        println("Modeled Signal, dual-result divide ABI, and the dynamic A-line trap bridge");
    }
}
