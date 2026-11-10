# Mac68K Ghidra language

This extension derives from Ghidra's Motorola 68000 SLEIGH model and adds
classic Macintosh `$Axxx` OS and Toolbox traps as valid two-byte instructions.
It prevents A-line traps from terminating disassembly as bad opcodes.

The language ID is `68000:BE:32:Macintosh`. Its default compiler specification
uses two-byte alignment and a 32-bit `int`, as documented for Consulair Mac C.
The alternate 16-bit-`int` specification remains available for binaries built
by other classic Macintosh compilers.

## Build

Run:

```sh
./build.sh
```

Set `GHIDRA_INSTALL_DIR` first if Ghidra is not installed at
`/Applications/Ghidra.app/Contents/Resources/ghidra`.

The build compiles `data/languages/mac68000.sla` and creates the installable
archive `Mac68K-1.0.0.zip` in this directory.

## Install and use

1. In Ghidra, open **File > Install Extensions...**.
2. Press the green plus button and select `Mac68K-1.0.0.zip`.
3. Enable **Mac68K** and restart Ghidra.
4. Import each original CODE resource using language
   **68000 / big / 32 / Macintosh** and compiler
   **Consulair Mac C (32-bit int)**.
5. Re-run analysis. Re-importing is recommended because existing programs may
   already contain bad-instruction boundaries created by the stock language.

`mac_traps.sinc` contains names for trap encodings observed in Gato and a
generic `MacTrap` fallback for every other `$A000`-`$AFFF` word. Ordinary
A-line traps remain fall-through instructions; `_ExitToShell` is explicitly
non-returning. Other manager-specific parameter, result, and register-clobber
semantics must still be established while reconstructing individual calls.

## Provenance

The copied base files come from the Ghidra 12.3 development installation at
`/Applications/Ghidra.app`. They retain Ghidra's Apache 2.0 licensing. Named
trap encodings are generated only from Gato's existing Mac disassembly.

