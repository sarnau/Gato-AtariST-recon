// Labels verified embedded Macintosh data records.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.ArrayDataType;
import ghidra.program.model.data.ByteDataType;
import ghidra.program.model.data.CharDataType;
import ghidra.program.model.data.CategoryPath;
import ghidra.program.model.data.DataType;
import ghidra.program.model.data.Undefined;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.address.Address;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.symbol.Symbol;

public class LabelGatoMacData extends GhidraScript {
    @Override
    public AnalysisMode getScriptAnalysisMode() {
        return AnalysisMode.DISABLED;
    }
    private void defineRecord(String name, long offset, String typeName)
            throws Exception {
        Address address = toAddr(0x10000 + offset);
        DataType type = currentProgram.getDataTypeManager().getDataType(
            new CategoryPath("/GatoMac"), typeName);
        if (type == null)
            throw new IllegalArgumentException("Missing /GatoMac/" + typeName);
        Data existing = currentProgram.getListing().getDataAt(address);
        if (existing == null || !existing.getDataType().isEquivalent(type)) {
            if (currentProgram.getListing().getInstructionAt(address) != null)
                throw new IllegalStateException("Instruction prevents " + typeName +
                    " at " + address);
            clearListing(address, address.add(type.getLength() - 1));
            createData(address, type);
        }
        Symbol symbol = getSymbolAt(address);
        if (symbol == null)
            createLabel(address, name, true, SourceType.USER_DEFINED);
        else if (!symbol.getName().equals(name))
            symbol.setName(name, SourceType.USER_DEFINED);
        println("Typed " + name + " as " + typeName + " (" +
            type.getLength() + " bytes) at " + address);
    }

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
            // play_sound polls io_result, fills io_buffer/io_req_count, then
            // invokes the Device Manager _Write trap through pbCall.
            defineRecord("sound_write_parameter_block", 0x236, "IOParam");
            defineRecord("snd_depth_charge", 0x32a, "SoundRecord264");
            defineRecord("snd_gunfire", 0x434, "SoundRecord264");
            defineRecord("snd_radar_echo", 0x2d6, "SoundRecord16");
            defineRecord("snd_alarm", 0x2e8, "SoundRecord22");
            defineRecord("snd_damage", 0x519e, "SoundRecord16");
            println("Typed the sound _Write parameter block and labeled the five verified CODE1 sound records.");
        }
        else if (currentProgram.getName().equals("CODE12.bin")) {
            defineRecord("snd_pump", 0x224, "SoundRecord16");
            println("Typed the verified 16-byte CODE12 pump sound record.");
        }
        else if (currentProgram.getName().equals("CODE9.bin")) {
            defineRecord("snd_morse_dash", 0xf46, "SoundRecord16");
            defineRecord("snd_morse_dot", 0xf58, "SoundRecord16");
            define("morse_table", 0x19da, 43, ByteDataType.dataType);
            println("Typed the two Morse sounds and 43-byte Morse table.");
        }
        else if (currentProgram.getName().equals("CODE13.bin")) {
            defineRecord("snd_torpedo_door", 0xc4e, "SoundRecord16");
            defineRecord("snd_torpedo_launch", 0xc60, "SoundRecord264");
            defineRecord("snd_dive_warning", 0xb6a, "SoundRecord226");
            println("Typed the three verified CODE13 sound records.");
        }
        else if (currentProgram.getName().equals("CODE14.bin")) {
            defineRecord("snd_sub_lost", 0x3d4, "SoundRecord16");
            defineRecord("snd_ship_explosion", 0xd5a, "SoundRecord520");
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
