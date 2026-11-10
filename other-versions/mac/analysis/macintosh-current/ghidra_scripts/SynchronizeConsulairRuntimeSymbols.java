// Applies the original names proven by the preserved Consulair sources/binaries.
//@category Gato

import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.symbol.Symbol;

public class SynchronizeConsulairRuntimeSymbols extends GhidraScript {
    private void rename(long address, String name) throws Exception {
        Function function = getFunctionAt(toAddr(address));
        if (function == null) {
            throw new IllegalStateException("No function at " + toAddr(address));
        }
        function.setName(name, SourceType.USER_DEFINED);
    }

    private void alias(long address, String name) throws Exception {
        Symbol existing = currentProgram.getSymbolTable().getSymbol(
            name, toAddr(address), null);
        if (existing == null) {
            createLabel(toAddr(address), name, false, SourceType.USER_DEFINED);
        }
    }

    @Override
    public void run() throws Exception {
        if (!currentProgram.getName().equals("CODE1.bin")) {
            printerr("Open CODE1.bin before running this script.");
            return;
        }

        rename(0x10000, "START");
        rename(0x1002e, "__GetGlobals");
        rename(0x10112, "CatchSignal");
        rename(0x10122, "Signal");
        rename(0x10138, "LMULS");
        rename(0x1015e, "LMULU");
        rename(0x10178, "LDIVS");
        rename(0x101a0, "LDIVU");
        rename(0x101ee, "CtoPStr");
        rename(0x1020a, "PtoCStr");
        rename(0x10222, "pbCall");
        rename(0x15f48, "_SWAP");

        alias(0x1002a, "SEGSTART");
        alias(0x10122, "FINDSTACK");
        alias(0x10124, "localSignal");
        alias(0x10178, "LMODS");
        alias(0x101a0, "LMODU");

        println("Synchronized 12 Consulair runtime function names and five " +
            "official variable/entry aliases.");
    }
}
