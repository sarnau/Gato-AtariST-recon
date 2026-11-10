// Verify named and fallback Macintosh A-line decoding in CODE1.
// @category Mac68K

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Instruction;

public class VerifyMacTraps extends GhidraScript {
    private void verify(long offset, String mnemonic) throws Exception {
        Address address = toAddr(offset);
        if (!disassemble(address)) {
            throw new Exception("could not disassemble " + address);
        }
        Instruction instruction = getInstructionAt(address);
        if (instruction == null) {
            throw new Exception("no instruction at " + address);
        }
        if (!mnemonic.equals(instruction.getMnemonicString())) {
            throw new Exception(address + ": expected " + mnemonic + ", got " +
                instruction.getMnemonicString());
        }
        if (instruction.getLength() != 2) {
            throw new Exception(address + ": expected length 2, got " +
                instruction.getLength());
        }
        Address expectedFallthrough = address.add(2);
        if (!expectedFallthrough.equals(instruction.getFallThrough())) {
            throw new Exception(address + ": expected fall-through " +
                expectedFallthrough + ", got " + instruction.getFallThrough());
        }
        println(address + " " + mnemonic + " length=2 fallthrough=" +
            instruction.getFallThrough());
    }

    private void verifyNoReturn(long offset, String mnemonic) throws Exception {
        Address address = toAddr(offset);
        if (!disassemble(address)) {
            throw new Exception("could not disassemble " + address);
        }
        Instruction instruction = getInstructionAt(address);
        if (instruction == null || !mnemonic.equals(instruction.getMnemonicString())) {
            throw new Exception(address + ": expected " + mnemonic);
        }
        if (instruction.getLength() != 2 || instruction.getFallThrough() != null) {
            throw new Exception(address + ": non-returning trap has fall-through " +
                instruction.getFallThrough());
        }
        println(address + " " + mnemonic + " length=2 non-returning");
    }

    @Override
    public void run() throws Exception {
        verify(0x10016, "_InitGraf");
        verify(0x10018, "_InitFonts");
        verify(0x1001a, "_InitWindows");
        verifyNoReturn(0x10028, "_ExitToShell");
        verify(0x10356, "MacTrap");
        println("Mac68K A-line verification passed");
    }
}

