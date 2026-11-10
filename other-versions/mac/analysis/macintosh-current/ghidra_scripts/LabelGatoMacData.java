// Labels verified embedded Macintosh data records.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.ArrayDataType;
import ghidra.program.model.data.ByteDataType;
import ghidra.program.model.data.CharDataType;
import ghidra.program.model.data.DataType;
import ghidra.program.model.data.Undefined;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.address.Address;
import ghidra.program.model.symbol.SourceType;

public class LabelGatoMacData extends GhidraScript {
    private void define(String name, long offset, int length, DataType element)
            throws Exception {
        Address address = toAddr(0x10000 + offset);
        Data existing = currentProgram.getListing().getDataAt(address);
        Instruction instruction = currentProgram.getListing().getInstructionAt(address);
        if ((existing == null || Undefined.isUndefined(existing.getDataType())) &&
                instruction == null) {
            createData(address, new ArrayDataType(element, length, element.getLength()));
        }
        else if (existing != null && !Undefined.isUndefined(existing.getDataType())) {
            println("Preserved existing " + existing.getDataType().getDisplayName() +
                    " at " + address + " while applying label " + name);
        }
        else {
            println("WARNING: instruction at " + address +
                    " prevents data typing for " + name);
        }
        createLabel(address, name, true, SourceType.USER_DEFINED);
    }

    @Override
    public void run() throws Exception {
        if (currentProgram.getName().equals("CODE1.bin")) {
            define("snd_depth_charge", 0x32a, 264, ByteDataType.dataType);
            define("snd_gunfire", 0x434, 264, ByteDataType.dataType);
            define("snd_radar_echo", 0x2d6, 16, ByteDataType.dataType);
            define("snd_alarm", 0x2e8, 22, ByteDataType.dataType);
            define("snd_damage", 0x519e, 16, ByteDataType.dataType);
            println("Labeled the five verified CODE1 sound records.");
        }
        else if (currentProgram.getName().equals("CODE12.bin")) {
            define("snd_pump", 0x224, 16, ByteDataType.dataType);
            println("Typed the verified 16-byte CODE12 pump sound record.");
        }
        else if (currentProgram.getName().equals("CODE9.bin")) {
            define("snd_morse_dash", 0xf46, 16, ByteDataType.dataType);
            define("snd_morse_dot", 0xf58, 16, ByteDataType.dataType);
            define("morse_table", 0x19da, 43, ByteDataType.dataType);
            println("Typed the two Morse sounds and 43-byte Morse table.");
        }
        else if (currentProgram.getName().equals("CODE13.bin")) {
            define("snd_torpedo_door", 0xc4e, 16, ByteDataType.dataType);
            define("snd_torpedo_launch", 0xc60, 264, ByteDataType.dataType);
            define("snd_dive_warning", 0xb6a, 226, ByteDataType.dataType);
            println("Typed the three verified CODE13 sound records.");
        }
        else if (currentProgram.getName().equals("CODE14.bin")) {
            define("snd_sub_lost", 0x3d4, 16, ByteDataType.dataType);
            define("snd_ship_explosion", 0xd5a, 520, ByteDataType.dataType);
            define("msg_required_ships_sunk", 0xf64, 103, CharDataType.dataType);
            define("msg_sub_tender_hit", 0xfcb, 53, CharDataType.dataType);
            println("Typed the two CODE14 sounds and two messages.");
        }
        else {
            println("No verified embedded data labels for " +
                    currentProgram.getName());
        }
    }
}
