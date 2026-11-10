// Annotates every Macintosh A-line trap with its recovered C prototype and ABI class.
//@category Gato

import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;

public class AnnotateMacToolboxTraps extends GhidraScript {
    private static final String DEFAULT_HEADER =
        "/Users/sarnau/Downloads/Gato/other-versions/mac/reconstructed/src/mac_toolbox.h";
    private static final Pattern PROTOTYPE = Pattern.compile(
        "^\\s*(?:[A-Za-z_][A-Za-z0-9_]*\\s+)+(\\**)([A-Za-z_][A-Za-z0-9_]*)\\s*\\((.*)\\);\\s*$");

    private Map<String, String> prototypes(Path header) throws Exception {
        Map<String, String> result = new HashMap<>();
        StringBuilder logical = new StringBuilder();
        for (String physical : Files.readAllLines(header, StandardCharsets.UTF_8)) {
            String line = physical.trim();
            if (line.startsWith("/*") || line.startsWith("//") || line.startsWith("#")) continue;
            if (logical.length() != 0) logical.append(' ');
            logical.append(line);
            if (!line.endsWith(";")) continue;
            String declaration = logical.toString();
            logical.setLength(0);
            Matcher matcher = PROTOTYPE.matcher(declaration);
            if (matcher.matches()) result.put(matcher.group(2), declaration);
        }
        return result;
    }

    private String abi(String mnemonic) {
        if (mnemonic.equals("_LoadSeg"))
            return "Segment Loader dispatch; stack contains the segment number.";
        if (mnemonic.equals("_ExitToShell"))
            return "Non-returning Toolbox trap.";
        int word = 0;
        try {
            word = currentProgram.getMemory().getShort(currentAddress) & 0xffff;
        }
        catch (Exception ignored) {
        }
        if (word < 0xa800)
            return "OS trap: parameter block/register ABI; D0 normally carries OSErr and A0 the parameter block.";
        return "Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by the caller.";
    }

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        Path header = Paths.get(args.length == 0 ? DEFAULT_HEADER : args[0]);
        Map<String, String> signatures = prototypes(header);
        int annotated = 0;
        int unmatched = 0;
        InstructionIterator instructions = currentProgram.getListing().getInstructions(true);
        while (instructions.hasNext()) {
            Instruction instruction = instructions.next();
            String mnemonic = instruction.getMnemonicString();
            if (!mnemonic.startsWith("_") && !mnemonic.equals("MacTrap")) continue;
            currentAddress = instruction.getAddress();
            String name = mnemonic.startsWith("_") ? mnemonic.substring(1) : mnemonic;
            String signature = signatures.get(name);
            String comment = signature == null
                ? "Macintosh A-line trap. " + abi(mnemonic)
                : signature + " " + abi(mnemonic);
            setEOLComment(instruction.getAddress(), comment);
            createBookmark(instruction.getAddress(), "Mac trap semantics", mnemonic + ": " + comment);
            ++annotated;
            if (signature == null) ++unmatched;
        }
        println("Annotated " + annotated + " A-line trap instructions; " + unmatched +
            " have no direct C wrapper prototype (resource/runtime-only traps).");
    }
}
