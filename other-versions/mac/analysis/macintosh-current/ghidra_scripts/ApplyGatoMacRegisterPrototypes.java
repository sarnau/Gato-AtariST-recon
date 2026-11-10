// Applies verified Consulair register calling conventions.
//@category Gato

import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.pcode.Varnode;
import ghidra.program.model.symbol.SourceType;

public class ApplyGatoMacRegisterPrototypes extends GhidraScript {
    private static final long A5_VALUE = 0x01001600L;
    private boolean a5Mode;
    private int sourceSegment;
    private final Map<String, Long> jumpEntries = new HashMap<>();

    @Override
    public AnalysisMode getScriptAnalysisMode() {
        // These are explicit, evidence-backed register signatures. Re-running
        // generic analyzers for every synthetic A5 entry cannot improve them
        // and makes project saves wait on 92 artificial functions per segment.
        return AnalysisMode.DISABLED;
    }
    private static class Arg {
        String name;
        DataType type;
        String register;
        Arg(String name, DataType type, String register) {
            this.name = name;
            this.type = type;
            this.register = register;
        }
    }

    private VariableStorage storage(String... registers) throws Exception {
        Varnode[] values = new Varnode[registers.length];
        for (int i = 0; i < registers.length; ++i) {
            ghidra.program.model.lang.Register register = currentProgram.getRegister(registers[i]);
            if (register == null) throw new IllegalArgumentException("Unknown register " + registers[i]);
            values[i] = new Varnode(
                currentProgram.getAddressFactory().getRegisterSpace().getAddress(
                    register.getAddress().getOffset()),
                register.getMinimumByteSize());
        }
        return new VariableStorage(currentProgram, values);
    }

    private Arg arg(String name, DataType type, String register) {
        return new Arg(name, type, register);
    }

    private DataType named(String name) {
        DataType type = currentProgram.getDataTypeManager().getDataType(new CategoryPath("/GatoMac"), name);
        if (type == null) throw new IllegalArgumentException("Missing /GatoMac/" + name);
        return type;
    }

    private DataType pointer(DataType target) {
        return new PointerDataType(target, 4, currentProgram.getDataTypeManager());
    }

    private String jumpKey(int segment, long target) {
        return segment + ":" + Long.toHexString(target & 0xffff);
    }

    private boolean section(String program) {
        if (!a5Mode && !currentProgram.getName().equals(program)) return false;
        sourceSegment = Integer.parseInt(program.substring(4, program.indexOf('.')));
        return true;
    }

    private Function function(long address) {
        if (!a5Mode) return getFunctionAt(toAddr(address));
        Long entry = jumpEntries.get(jumpKey(sourceSegment, address - 0x10000));
        return entry == null ? null : getFunctionAt(toAddr(entry));
    }

    private void loadJumpEntries(Path table) throws Exception {
        List<String> lines = Files.readAllLines(table, StandardCharsets.UTF_8);
        for (int row = 1; row < lines.size(); ++row) {
            String[] fields = lines.get(row).split("\\t", -1);
            if (!fields[2].equals("function")) continue;
            int segment = Integer.parseInt(fields[3]);
            long target = Long.parseLong(fields[4], 16);
            long offset = Long.decode(fields[1]);
            jumpEntries.put(jumpKey(segment, target), A5_VALUE + offset + 2);
        }
    }

    private void prototype(long address, DataType returnType, String returnRegister, Arg... args)
            throws Exception {
        Function function = function(address);
        if (function == null) {
            if (a5Mode) return; // Internal function: no CODE 0 linker slot.
            throw new IllegalStateException("No function at " + Long.toHexString(address));
        }
        ReturnParameterImpl result = returnRegister == null
            ? new ReturnParameterImpl(VoidDataType.dataType, VariableStorage.VOID_STORAGE, currentProgram)
            : new ReturnParameterImpl(returnType, storage(returnRegister), currentProgram);
        List<Variable> parameters = new ArrayList<>();
        for (Arg value : args) {
            parameters.add(new ParameterImpl(
                value.name, value.type, storage(value.register), currentProgram));
        }
        function.updateFunction(
            Function.UNKNOWN_CALLING_CONVENTION_STRING,
            result,
            parameters,
            Function.FunctionUpdateType.CUSTOM_STORAGE,
            true,
            SourceType.USER_DEFINED);
        println(function.getName() + ": " + function.getSignature());
    }

    private void comment(long address, String text) {
        Function function = function(address);
        if (function != null) function.setComment(text);
    }

    private void noReturn(long address) {
        Function function = function(address);
        if (function != null) function.setNoReturn(true);
    }

    private void rename(long address, String name) throws Exception {
        Function function = function(address);
        if (function == null) {
            if (a5Mode) return;
            throw new IllegalStateException("No function at " + Long.toHexString(address));
        }
        function.setName(name, SourceType.USER_DEFINED);
    }

    @Override
    public void run() throws Exception {
        String[] scriptArgs = getScriptArgs();
        a5Mode = scriptArgs.length > 0 && scriptArgs[0].equals("A5");
        if (a5Mode) {
            if (scriptArgs.length < 2) throw new IllegalArgumentException("A5 mode requires CODE0.tsv");
            loadJumpEntries(Paths.get(scriptArgs[1]));
        }
        DataType slong = LongDataType.dataType;
        DataType ulong = UnsignedLongDataType.dataType;
        DataType sint = IntegerDataType.dataType;
        DataType uint = UnsignedIntegerDataType.dataType;
        DataType sshort = ShortDataType.dataType;
        DataType ushort = UnsignedShortDataType.dataType;
        DataType schar = SignedCharDataType.dataType;
        DataType uchar = UnsignedCharDataType.dataType;
        DataType bool = BooleanDataType.dataType;
        DataType chr = CharDataType.dataType;
        DataType charPointer = pointer(chr);
        DataType constCharPointer = charPointer;

        boolean applied = false;
        if (section("CODE1.bin")) {
            applied = true;
            DataType rectPointer = pointer(named("Rect"));
            DataType pointPointer = pointer(named("Point"));
            DataType gameStatePointer = pointer(named("GameState"));
            DataType subPointer = pointer(named("Sub"));
            DataType shipSlotPointer = pointer(named("ShipSlot"));
            DataType tubePanelPointer = pointer(named("TubePanel"));
            DataType missionPointer = pointer(named("MissionHeader"));
            DataType voidPointer = pointer(VoidDataType.dataType);
            DataType grafPortPointer = pointer(named("GrafPort"));
            DataType longPointer = pointer(slong);
            DataType oxygenGaugePointer = pointer(named("OxygenGauge"));
            DataType dialPointer = pointer(named("Dial"));
            DataType periscopePointer = pointer(named("Periscope"));
            DataType flashPointer = pointer(named("Flash"));
            DataType powerPanelPointer = pointer(named("PowerPanel"));
            DataType levelGaugePointer = pointer(named("LevelGauge"));

            prototype(0x10000, VoidDataType.dataType, null);
            noReturn(0x10000);
            comment(0x10000, "MacCLib START entry. Calls __GetGlobals, installs QD, initializes QuickDraw, establishes CatchSignal, calls main only on the initial zero result, and terminates with ExitToShell.");
            prototype(0x1002e, VoidDataType.dataType, null);
            comment(0x1002e, "MacCLib __GetGlobals. CODE 255 header supplies the QuickDraw/application global sizes; each eight-byte record encodes destination, width, relocation base, and value.");
            prototype(0x10112, slong, "D0");
            comment(0x10112, "Mac C CatchSignal. Saves the caller stack/return context and initially returns zero in both D0 and A0. The internal entry at 0x10122 performs the Signal stack unwind.");
            prototype(0x10122, VoidDataType.dataType, null, arg("signal", slong, "D0"));
            noReturn(0x10122);
            comment(0x10122, "Mac C Signal. Walks A6 frames to the latest CatchSignal continuation, restores its saved SP, mirrors D0 to A0, and jumps to the catcher rather than returning to the immediate caller.");

            prototype(0x10138, slong, "D1",
                arg("left", slong, "D0"), arg("right", slong, "D1"));
            prototype(0x1015e, ulong, "D1",
                arg("left", ulong, "D0"), arg("right", ulong, "D1"));
            prototype(0x10178, slong, "D1",
                arg("divisor", slong, "D0"), arg("dividend", slong, "D1"));
            prototype(0x101a0, ulong, "D1",
                arg("divisor", ulong, "D0"), arg("dividend", ulong, "D1"));
            prototype(0x101ee, charPointer, "A0",
                arg("text", charPointer, "D0"));
            prototype(0x1020a, charPointer, "A0",
                arg("text", charPointer, "D0"));
            prototype(0x10222, sshort, "D0w",
                arg("parameter_block", voidPointer, "D0"),
                arg("asynchronous", bool, "D1b"), arg("trap_word", ushort, "D2w"));
            prototype(0x1026a, VoidDataType.dataType, null,
                arg("sound_record", pointer(named("SoundRecordHeader")), "D0"),
                arg("asynchronous", bool, "D1b"));

            rename(0x10300, "invert_gauge_panel");
            prototype(0x10300, VoidDataType.dataType, null);

            prototype(0x1053e, VoidDataType.dataType, null);

            prototype(0x10776, VoidDataType.dataType, null, arg("game", gameStatePointer, "D0"));
            prototype(0x10890, VoidDataType.dataType, null, arg("game", gameStatePointer, "D0"));
            prototype(0x10ab4, VoidDataType.dataType, null, arg("sub", subPointer, "D0"));
            prototype(0x10cae, VoidDataType.dataType, null, arg("game", gameStatePointer, "D0"));
            prototype(0x10f5c, VoidDataType.dataType, null, arg("sub", subPointer, "D0"));
            prototype(0x10fd0, VoidDataType.dataType, null, arg("sub", subPointer, "D0"));
            prototype(0x11064, VoidDataType.dataType, null,
                arg("oxygen", oxygenGaugePointer, "D0"));
            prototype(0x110d6, VoidDataType.dataType, null,
                arg("oxygen", oxygenGaugePointer, "D0"));
            prototype(0x1116e, VoidDataType.dataType, null, arg("sub", subPointer, "D0"));
            prototype(0x1132c, VoidDataType.dataType, null,
                arg("sub", subPointer, "D0"));
            prototype(0x115a8, VoidDataType.dataType, null, arg("tube_panel", tubePanelPointer, "D0"));
            prototype(0x1171e, VoidDataType.dataType, null,
                arg("sub", subPointer, "D0"), arg("mission", missionPointer, "D1"));
            prototype(0x11b74, VoidDataType.dataType, null,
                arg("sub", subPointer, "D0"), arg("tube", sshort, "D1w"));
            prototype(0x11a84, grafPortPointer, "A0",
                arg("bounds", rectPointer, "D0"), arg("id", sshort, "D1w"),
                arg("kind", sshort, "D2w"));
            prototype(0x11af0, VoidDataType.dataType, null, arg("dial", dialPointer, "D0"));
            prototype(0x11b50, VoidDataType.dataType, null);
            prototype(0x11c68, VoidDataType.dataType, null,
                arg("tube_panel", tubePanelPointer, "D0"));
            prototype(0x11cc6, VoidDataType.dataType, null,
                arg("periscope", periscopePointer, "D0"));
            prototype(0x11d10, VoidDataType.dataType, null,
                arg("tube_panel", tubePanelPointer, "D0"));
            prototype(0x11e86, VoidDataType.dataType, null,
                arg("periscope", periscopePointer, "D0"));
            prototype(0x11ecc, VoidDataType.dataType, null, arg("flash", flashPointer, "D0"));
            prototype(0x11f42, VoidDataType.dataType, null,
                arg("power", powerPanelPointer, "D0"));
            prototype(0x11fb4, VoidDataType.dataType, null,
                arg("x", sshort, "D0w"), arg("y", sshort, "D1w"),
                arg("length", sshort, "D2w"), arg("degrees", sshort, "D3w"));
            prototype(0x12020, sshort, "D0w", arg("degrees", sshort, "D0w"));
            prototype(0x120de, VoidDataType.dataType, null, arg("game", gameStatePointer, "D0"));
            prototype(0x122b2, VoidDataType.dataType, null, arg("game", gameStatePointer, "D0"));
            prototype(0x123ec, VoidDataType.dataType, null,
                arg("ship", shipSlotPointer, "D0"), arg("sub", subPointer, "D1"));
            prototype(0x125f0, VoidDataType.dataType, null, arg("game", gameStatePointer, "D0"));
            prototype(0x127b4, VoidDataType.dataType, null, arg("game", gameStatePointer, "D0"));
            prototype(0x12b3a, VoidDataType.dataType, null, arg("sub", subPointer, "D0"));
            prototype(0x12b32, slong, "D0", arg("value", slong, "D0"));
            prototype(0x12bf2, VoidDataType.dataType, null, arg("dial", dialPointer, "D0"));
            prototype(0x12c5a, VoidDataType.dataType, null, arg("dial", dialPointer, "D0"));
            prototype(0x12d1e, VoidDataType.dataType, null,
                arg("gauge", levelGaugePointer, "D0"));
            prototype(0x12d82, VoidDataType.dataType, null, arg("dial", dialPointer, "D0"));
            prototype(0x12dd2, VoidDataType.dataType, null,
                arg("gauge", levelGaugePointer, "D0"));
            prototype(0x12e5a, VoidDataType.dataType, null, arg("text", charPointer, "D0"));
            prototype(0x12ed8, VoidDataType.dataType, null,
                arg("value", sint, "D0"), arg("buffer", charPointer, "D1"));
            prototype(0x12f72, VoidDataType.dataType, null, arg("game", gameStatePointer, "D0"));
            prototype(0x1300e, VoidDataType.dataType, null, arg("sub", subPointer, "D0"));
            prototype(0x1312c, sint, "D0",
                arg("x1", sshort, "D0w"), arg("y1", sshort, "D1w"),
                arg("x2", sshort, "D2w"), arg("y2", sshort, "D3w"));
            prototype(0x13168, VoidDataType.dataType, null,
                arg("helm", pointer(named("Helm")), "D0"));
            prototype(0x132ac, VoidDataType.dataType, null,
                arg("throttle", pointer(named("Throttle")), "D0"));
            prototype(0x13302, VoidDataType.dataType, null);
            prototype(0x13332, VoidDataType.dataType, null,
                arg("tube", pointer(named("TubeSlot")), "D0"), arg("sub", subPointer, "D1"),
                arg("x10", sint, "D2"), arg("y10", sint, "D3"),
                arg("tube_number", sint, "D4"));
            prototype(0x13464, VoidDataType.dataType, null,
                arg("tube_panel", tubePanelPointer, "D0"), arg("tube", sshort, "D1w"));
            prototype(0x1354c, VoidDataType.dataType, null, arg("sub", subPointer, "D0"));
            prototype(0x135a0, VoidDataType.dataType, null, arg("sub", subPointer, "D0"));
            prototype(0x13690, VoidDataType.dataType, null,
                arg("rect", rectPointer, "D0"), arg("position", pointPointer, "D1"),
                arg("value", sint, "D2"));
            prototype(0x136d0, VoidDataType.dataType, null, arg("ship", shipSlotPointer, "D0"));
            prototype(0x13882, VoidDataType.dataType, null,
                arg("ship", shipSlotPointer, "D0"), arg("game", gameStatePointer, "D1"));
            prototype(0x14158, sshort, "D0w",
                arg("x1", sshort, "D0w"), arg("y1", sshort, "D1w"),
                arg("x2", sshort, "D2w"), arg("y2", sshort, "D3w"));
            prototype(0x141aa, sint, "D0", arg("value", sint, "D0"));
            prototype(0x141f2, VoidDataType.dataType, null,
                arg("ship", shipSlotPointer, "D0"), arg("sub", subPointer, "D1"),
                arg("game", gameStatePointer, "D2"));
            prototype(0x1462c, VoidDataType.dataType, null,
                arg("h", sshort, "D0w"), arg("v", sshort, "D1w"));
            prototype(0x14652, VoidDataType.dataType, null, arg("text", constCharPointer, "D0"));
            prototype(0x14668, VoidDataType.dataType, null,
                arg("sub", subPointer, "D0"), arg("system", named("DamageSystem"), "D1b"));
            prototype(0x1481a, VoidDataType.dataType, null,
                arg("sub", subPointer, "D0"), arg("system", named("DamageSystem"), "D1b"));
            prototype(0x14b62, VoidDataType.dataType, null,
                arg("ship", shipSlotPointer, "D0"), arg("game", gameStatePointer, "D1"));
            prototype(0x15164, VoidDataType.dataType, null, arg("ticks", slong, "D0"));
            prototype(0x151b0, VoidDataType.dataType, null,
                arg("source", rectPointer, "D0"), arg("destination", rectPointer, "D1"));
            prototype(0x151ba, VoidDataType.dataType, null, arg("game", gameStatePointer, "D0"));
            prototype(0x15bd4, VoidDataType.dataType, null,
                arg("sub", subPointer, "D0"), arg("index", sshort, "D1w"));
            prototype(0x15cac, VoidDataType.dataType, null);
            prototype(0x15d58, VoidDataType.dataType, null, arg("text", charPointer, "D0"));
            prototype(0x15da6, sint, "D0", arg("text", constCharPointer, "D0"));
            prototype(0x15dda, VoidDataType.dataType, null,
                arg("destination", charPointer, "D0"), arg("source", constCharPointer, "D1"));
            prototype(0x15e0e, VoidDataType.dataType, null,
                arg("destination", charPointer, "D0"), arg("source", constCharPointer, "D1"));
            prototype(0x15e70, sshort, "D0w",
                arg("name", charPointer, "D0"), arg("volume_ref", sshort, "D1w"),
                arg("file_ref", pointer(sshort), "D2"));
            prototype(0x15eb4, sshort, "D0w",
                arg("file_ref", sshort, "D0w"), arg("count", ulong, "D1"),
                arg("buffer", voidPointer, "D2"));
            prototype(0x15ee0, sshort, "D0w",
                arg("file_ref", sshort, "D0w"), arg("count", ulong, "D1"),
                arg("buffer", voidPointer, "D2"));
            prototype(0x15f08, sshort, "D0w",
                arg("file_ref", sshort, "D0w"));
            prototype(0x15f20, sshort, "D0w",
                arg("file_ref", sshort, "D0w"), arg("position_mode", sshort, "D1w"),
                arg("offset", slong, "D2"));
            prototype(0x15f48, VoidDataType.dataType, null,
                arg("left", longPointer, "D0"), arg("right", longPointer, "D1"));
            prototype(0x1600a, bool, "D0b");

            comment(0x10138, "Consulair signed-long multiply: inputs D0/D1; product returned in D1.");
            comment(0x1015e, "Consulair unsigned-long multiply core: inputs D0/D1; product returned in D1.");
            comment(0x10178, "Consulair signed-long divide: D1 dividend / D0 divisor; quotient returned in D1 and remainder in D0. The prototype models the primary quotient result; D0 is an additional result register.");
            comment(0x101a0, "Consulair unsigned-long divide core: D1 dividend / D0 divisor; quotient returned in D1 and remainder in D0. The prototype models the primary quotient result; D0 is an additional result register.");
            comment(0x12b32, "Register helper: signed value enters D0 and its absolute value returns in D0.");
        }
        if (section("CODE2.bin")) {
            applied = true;
            DataType voidPointer = pointer(VoidDataType.dataType);
            prototype(0x10000, sshort, "D0w");
            prototype(0x1002c, sshort, "D0w");
            prototype(0x1014c, VoidDataType.dataType, null);
            prototype(0x101b8, voidPointer, "A0",
                arg("disk_register", sshort, "D0w"));
            prototype(0x101be, voidPointer, "A0",
                arg("command", sshort, "D0w"));
            prototype(0x101cc, sshort, "D2w");
            prototype(0x101f6, VoidDataType.dataType, null,
                arg("ticks", ushort, "D0w"));
            prototype(0x1023a, VoidDataType.dataType, null);
            prototype(0x10264, ushort, "D2w");
            prototype(0x10282, VoidDataType.dataType, null);
            prototype(0x102ca, slong, "D0");

            comment(0x101b8, "Return-stack trampoline through JAdrDisk. Input D0.w selects the disk register. The primary modeled output is A0=IWM base; additional outputs are A1=SonyVars, A2=VIA base, and D1=the per-drive SonyVars offset.");
            comment(0x101be, "Issues a Sony disk command through JAdrDisk and pulses LSTRB. Input D0.w is the command. A0/A1/A2 and D1 retain the JAdrDisk hardware and drive-state outputs used by the following JRdAddr call.");
            comment(0x101cc, "Counts IWM bytes in D2.w until the $AA sync byte or 12000 reads.");
            comment(0x10264, "Tail trampoline through JRdAddr. It sets A2 to the D5 AA 96 DE AA FF match bytes, A5 to a negative wait-request sentinel, and A6 to SCCRd+aData. The primary modeled result is D2.w=sector because the caller tests it; JRdAddr also returns D0.w=error, D1.w=track/head, and D3.w=format.");
            comment(0x10282, "If the bus-error vector does not point into ROM, replace debugger-relevant exception/autovectors with $0031000A. This is a deliberately unsafe poison address, not a ROM routine: it is unmapped on 128K/512K Macs and uncontrolled RAM on expanded machines.");
        }
        if (section("CODE9.bin")) {
            applied = true;
            DataType gameStatePointer = pointer(named("GameState"));
            DataType missionPointer = pointer(named("MissionHeader"));
            DataType shipSlotPointer = pointer(named("ShipSlot"));
            DataType eventPointer = pointer(named("EventRecord"));
            DataType signedCharPointer = pointer(schar);
            DataType voidPointer = pointer(VoidDataType.dataType);
            DataType dialogPointer = pointer(named("GrafPort"));
            prototype(0x10000, VoidDataType.dataType, null,
                arg("game", gameStatePointer, "D0"), arg("mission_number", sshort, "D1w"));
            prototype(0x101a2, bool, "D0b",
                arg("text", charPointer, "D0"), arg("wrap", bool, "D1b"),
                arg("send_morse", bool, "D2b"));
            prototype(0x10246, VoidDataType.dataType, null,
                arg("text", charPointer, "D0"), arg("wrap", bool, "D1b"),
                arg("send_morse", bool, "D2b"));
            prototype(0x10346, VoidDataType.dataType, null,
                arg("text", charPointer, "D0"), arg("send_morse", bool, "D1b"));
            prototype(0x103f0, VoidDataType.dataType, null);
            prototype(0x1048e, VoidDataType.dataType, null,
                arg("character", chr, "D0b"));
            prototype(0x105a6, uint, "D0",
                arg("value", uchar, "D0b"), arg("end_bit", sint, "D1"),
                arg("width", sint, "D2"));
            prototype(0x105de, schar, "D0b",
                arg("game", gameStatePointer, "D0"),
                arg("mission_number", sshort, "D1w"));
            prototype(0x10882, VoidDataType.dataType, null,
                arg("mission", missionPointer, "D0"), arg("dialog", dialogPointer, "D1"));
            prototype(0x10c22, VoidDataType.dataType, null,
                arg("dialog", dialogPointer, "D0"), arg("item", sshort, "D1w"),
                arg("text", charPointer, "D2"));
            prototype(0x10c62, VoidDataType.dataType, null,
                arg("dialog", dialogPointer, "D0"), arg("item", sshort, "D1w"),
                arg("text", charPointer, "D2"));
            prototype(0x10cb6, VoidDataType.dataType, null,
                arg("dialog", dialogPointer, "D0"), arg("item", sshort, "D1w"),
                arg("hilite_state", sshort, "D2w"));
            prototype(0x10ce8, VoidDataType.dataType, null,
                arg("header", missionPointer, "D0"), arg("mission_number", sshort, "D1w"));
            prototype(0x10d4e, VoidDataType.dataType, null,
                arg("header", missionPointer, "D0"), arg("ships", shipSlotPointer, "D1"),
                arg("mission_number", sshort, "D2w"));
            prototype(0x10dc8, VoidDataType.dataType, null,
                arg("header", missionPointer, "D0"), arg("ships", shipSlotPointer, "D1"),
                arg("mission_number", sshort, "D2w"));
            prototype(0x10e42, VoidDataType.dataType, null,
                arg("header", missionPointer, "D0"), arg("mission_number", sshort, "D1w"));
            prototype(0x10ea8, chr, "D0b", arg("character", chr, "D0b"));
            prototype(0x10ee2, bool, "D0b", arg("character", chr, "D0b"));
            prototype(0x10f6a, sint, "D0", arg("ship", shipSlotPointer, "D0"));
            prototype(0x1103e, VoidDataType.dataType, null);
            prototype(0x11092, named("ShipClass"), "D0b", arg("name_index", sint, "D0"));
            prototype(0x11150, VoidDataType.dataType, null,
                arg("ship", shipSlotPointer, "D0"), arg("mission_number", sshort, "D1w"),
                arg("slot", sshort, "D2w"));
            prototype(0x111d0, VoidDataType.dataType, null,
                arg("ship", shipSlotPointer, "D0"), arg("mission_number", sshort, "D1w"),
                arg("slot", sshort, "D2w"));
            prototype(0x11250, VoidDataType.dataType, null,
                arg("game", gameStatePointer, "D0"), arg("ship_count", schar, "D1b"),
                arg("mission_number", sshort, "D2w"));
            prototype(0x11418, VoidDataType.dataType, null,
                arg("ship", shipSlotPointer, "D0"), arg("event", eventPointer, "D1"),
                arg("current_ship", signedCharPointer, "D2"),
                arg("dialog", dialogPointer, "D3"));
            prototype(0x115bc, bool, "D0b",
                arg("ship", shipSlotPointer, "D0"), arg("event", eventPointer, "D1"),
                arg("current_ship", signedCharPointer, "D2"),
                arg("dialog", dialogPointer, "D3"), arg("ship_count", schar, "D4b"),
                arg("mission_number", sshort, "D5w"));
            prototype(0x11784, bool, "D0b", arg("game", gameStatePointer, "D0"));
            prototype(0x118ea, VoidDataType.dataType, null, arg("game", gameStatePointer, "D0"));
            prototype(0x1193e, VoidDataType.dataType, null, arg("game", gameStatePointer, "D0"));
        }
        if (section("CODE6.bin")) {
            applied = true;
            DataType gameStatePointer = pointer(named("GameState"));
            prototype(0x10000, bool, "D0b",
                arg("game", gameStatePointer, "D0"), arg("slot", sshort, "D1w"));
            prototype(0x100ae, VoidDataType.dataType, null);
            prototype(0x10104, bool, "D0b", arg("game", gameStatePointer, "D0"));
            prototype(0x10180, VoidDataType.dataType, null,
                arg("game", gameStatePointer, "D0"), arg("slot", sshort, "D1w"));
            prototype(0x1025c, VoidDataType.dataType, null,
                arg("game", gameStatePointer, "D0"), arg("slot", sshort, "D1w"));
            prototype(0x1052e, VoidDataType.dataType, null);
        }
        if (section("CODE7.bin")) {
            applied = true;
            prototype(0x10000, VoidDataType.dataType, null,
                arg("dialog", pointer(named("GrafPort")), "D0"),
                arg("item", sshort, "D1w"), arg("value", sshort, "D2w"));
            prototype(0x10032, VoidDataType.dataType, null,
                arg("menu_hit", sint, "D0"), arg("game", pointer(named("GameState")), "D1"));
        }
        if (section("CODE3.bin")) {
            applied = true;
            prototype(0x10000, VoidDataType.dataType, null,
                arg("protection_failed", bool, "D0b"));
            prototype(0x100e6, VoidDataType.dataType, null,
                arg("protection_failed", bool, "D0b"));
            prototype(0x101fc, VoidDataType.dataType, null);
            prototype(0x1034e, VoidDataType.dataType, null);
            prototype(0x1038e, VoidDataType.dataType, null);
            prototype(0x103ce, VoidDataType.dataType, null);
            prototype(0x10474, VoidDataType.dataType, null);
            prototype(0x10494, VoidDataType.dataType, null);
            prototype(0x104f8, VoidDataType.dataType, null);
            prototype(0x1066c, VoidDataType.dataType, null);
            prototype(0x10bda, VoidDataType.dataType, null);
        }
        if (section("CODE4.bin")) {
            applied = true;
            prototype(0x10000, VoidDataType.dataType, null);
            prototype(0x1003c, bool, "D0b");
            prototype(0x10156, VoidDataType.dataType, null);
            prototype(0x10332, VoidDataType.dataType, null);
            prototype(0x103cc, VoidDataType.dataType, null);
            prototype(0x1044c, VoidDataType.dataType, null,
                arg("game", pointer(named("GameState")), "D0"));
        }
        if (section("CODE5.bin")) {
            applied = true;
            DataType gameStatePointer = pointer(named("GameState"));
            DataType dialogPointer = pointer(named("GrafPort"));
            prototype(0x10000, bool, "D0b");
            prototype(0x101e0, bool, "D0b", arg("game", gameStatePointer, "D0"));
            prototype(0x10602, VoidDataType.dataType, null,
                arg("dialog", dialogPointer, "D0"),
                arg("selected_ship", sshort, "D1w"),
                arg("settings", pointer(named("ShipSettings")), "D2"));
        }
        if (section("CODE8.bin")) {
            applied = true;
            DataType gameStatePointer = pointer(named("GameState"));
            prototype(0x10000, VoidDataType.dataType, null, arg("game", gameStatePointer, "D0"));
            prototype(0x103f0, VoidDataType.dataType, null, arg("game", gameStatePointer, "D0"));
        }
        if (section("CODE10.bin")) {
            applied = true;
            DataType gameStatePointer = pointer(named("GameState"));
            prototype(0x10000, VoidDataType.dataType, null);
            prototype(0x1016a, VoidDataType.dataType, null,
                arg("quadrant", sint, "D0"));
            prototype(0x1035e, VoidDataType.dataType, null, arg("game", gameStatePointer, "D0"));
            prototype(0x10414, VoidDataType.dataType, null,
                arg("port", pointer(named("GrafPort")), "D0"),
                arg("game", gameStatePointer, "D1"));
        }
        if (section("CODE11.bin")) {
            applied = true;
            prototype(0x10000, VoidDataType.dataType, null,
                arg("captains_log", pointer(uchar), "D0"));
            prototype(0x102b4, VoidDataType.dataType, null);
            prototype(0x10378, VoidDataType.dataType, null);
        }
        if (section("CODE12.bin")) {
            applied = true;
            DataType gameStatePointer = pointer(named("GameState"));
            prototype(0x10000, VoidDataType.dataType, null, arg("game", gameStatePointer, "D0"));
            prototype(0x10236, bool, "D0b", arg("game", gameStatePointer, "D0"));
        }
        if (section("CODE13.bin")) {
            applied = true;
            DataType pointPointer = pointer(named("Point"));
            DataType gameStatePointer = pointer(named("GameState"));
            DataType subPointer = pointer(named("Sub"));
            prototype(0x10000, VoidDataType.dataType, null,
                arg("window", pointer(named("GrafPort")), "D0"),
                arg("game", gameStatePointer, "D1"),
                arg("event", pointer(named("EventRecord")), "D2"));
            prototype(0x10124, VoidDataType.dataType, null,
                arg("game", gameStatePointer, "D0"), arg("point", pointPointer, "D1"));
            prototype(0x10234, VoidDataType.dataType, null,
                arg("sub", subPointer, "D0"), arg("point", pointPointer, "D1"));
            prototype(0x1049c, VoidDataType.dataType, null,
                arg("game", gameStatePointer, "D0"), arg("point", pointPointer, "D1"));
            prototype(0x105b4, VoidDataType.dataType, null,
                arg("sub", subPointer, "D0"), arg("point", pointPointer, "D1"));
            prototype(0x10702, VoidDataType.dataType, null,
                arg("sub", subPointer, "D0"), arg("point", pointPointer, "D1"));
            prototype(0x10960, VoidDataType.dataType, null,
                arg("sub", subPointer, "D0"), arg("point", pointPointer, "D1"));
            prototype(0x10ace, VoidDataType.dataType, null,
                arg("throttle", pointer(named("Throttle")), "D0"),
                arg("point", pointPointer, "D1"));
        }
        if (section("CODE14.bin")) {
            applied = true;
            DataType gameStatePointer = pointer(named("GameState"));
            prototype(0x10000, VoidDataType.dataType, null, arg("game", gameStatePointer, "D0"));
            prototype(0x103e6, VoidDataType.dataType, null,
                arg("ship", pointer(named("ShipSlot")), "D0"),
                arg("mission", pointer(named("MissionHeader")), "D1"),
                arg("game", gameStatePointer, "D2"), arg("kind", named("HitResult"), "D3b"));
        }
        if (section("CODE15.bin")) {
            applied = true;
            prototype(0x10000, VoidDataType.dataType, null,
                arg("game", pointer(named("GameState")), "D0"), arg("key", chr, "D1b"));
            prototype(0x10778, VoidDataType.dataType, null,
                arg("x", sint, "D0"), arg("y", sint, "D1"));
        }
        if (!applied) {
            throw new IllegalStateException("No verified prototype batch for " + currentProgram.getName());
        }
    }
}
