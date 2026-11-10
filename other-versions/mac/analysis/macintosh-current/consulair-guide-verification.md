# Consulair programmer's-guide verification

This audit treats the January 1985 *Mac C and Mac C Toolkit Programmers Guide*
as documentation, not as executable instructions. Claims are accepted only
where the guide and the original Gato bytes agree.

## Results

| Recovered claim | Guide evidence | Binary/replay evidence | Verdict |
|---|---|---|---|
| Ordinary Mac C arguments use registers in source order | Chapter 2 describes register arguments and Appendix B states that the first seven arguments use `D0`-`D6` | All 180 replayed prototypes were mechanically checked; every ordinary C parameter uses sequential `D0`-`D6` storage, while CODE2's hand-written hooks retain their verified hardware-register ABI | confirmed |
| The standard Consulair `int` is 32 bits, with two-byte 68000 alignment | Chapter 3 states that all runtime functions assume the standard 32-bit integer size | Recovered code uses longword argument/local operations where original C `int` values are expected; serialized 16-bit fields are explicit `short` values | confirmed; corrected the Ghidra default compiler specification and source comment |
| Scalar results use `D0`; pointer results use `A0` | Chapter 2, “Register Conventions,” item 3; Chapter 3 repeats the pointer-return warning | Every ordinary scalar result is in `D0`; every pointer result is in `A0` | confirmed |
| `A5`, `A6`, and `A7` are preserved by called assembly | Chapter 2, “Register Conventions,” item 1; Appendix B repeats it | Runtime and reconstructed CODE2 assembly preserve the applicable registers around calls | confirmed |
| `START` is the runtime entry and initializes QuickDraw before `main` | Chapter 3 names `START`, `_InitGraf`, `_InitFonts`, `_InitWindows`, and `QD` | CODE1 `$0000-$002d` performs exactly that sequence and exits through `_ExitToShell` | confirmed; `START` is no-return |
| `MacCLib.ASM` supplies minimum-runtime initialization and arithmetic support | Chapter 3 identifies `MacCLib`/`MacCLib.ASM`; Chapter 4 lists the Toolkit source files | The acquired distribution supplies those sources; its `Math.asm` rebuilds CODE1 `$0138-$01ed` byte-for-byte | confirmed, including exact arithmetic source identity |
| `__GetGlobals.Asm` is a genuine Consulair module name | Chapter 4's standard-library source composition lists `__GetGlobals.Asm` inside `StdCLib.Asm` | The acquired source matches CODE1 `$002e` loading CODE 255, clearing the global area, and applying initialization records | confirmed |
| `CatchSignal` takes no arguments and initially returns zero | Chapter 3, “Signals” | CODE1 `$0112` saves the context, clears `D0`, mirrors it to `A0`, and resumes the caller | confirmed |
| `Signal` takes one nonzero argument and transfers to the last active catcher | Chapter 3, “Signals” | CODE1 `$0122` walks `A6` frames, restores the saved stack, mirrors `D0` to `A0`, and jumps to the catcher | confirmed; corrected to `void`/no-return |
| Toolbox traps use Pascal calling rules, while register traps name `D0`, `A0`, and `A1` explicitly | Chapter 3, “Mac C Toolbox Traps,” and Appendix C | The A-line audit classifies stack/Toolbox and OS-register calls separately; 1,121 decoded A-line instructions are annotated | confirmed |
| Parameter-block calls take a Boolean synchronous/asynchronous argument | Chapter 3 explains `PB*` routines and the zero/nonzero Boolean | Official `pbCall` consumes its Boolean in `D1.b` and conditionally sets trap bit `$0400` | confirmed |

## Deliberate ABI exceptions

The guide's `D0` scalar-result rule describes normal C-callable functions. Five
hand-written/compiler-support routines have instruction-proven exceptions:

| Routine | Recovered result |
|---|---|
| `LMULS` | 32-bit product in `D1` |
| `LMULU` | 32-bit product in `D1` |
| `LDIVS` | quotient in `D1`, remainder in `D0` |
| `LDIVU` | quotient in `D1`, remainder in `D0` |
| CODE2 `measure_bytes_to_sync` | measured count in `D2.w` |

These are not normal Mac C function-return conventions. Their custom Ghidra
storage is retained because callers consume those exact registers.

## Corrections made by this audit

- `Signal` now has a `void` result and remains marked no-return. Its one signal
  argument remains in `D0`; the mirrored `A0` value is the value observed by a
  pointer-typed `CatchSignal` use, not a return from `Signal`.
- `START` is marked no-return because the recovered sequence ends in
  `_ExitToShell`.
- Runtime provenance now includes the preserved distribution itself. The
  official arithmetic source is byte-proved; the other runtime sources are
  identified by their matching instruction sequences and boundaries.
- The custom Macintosh Ghidra language now defaults to the two-byte-aligned,
  32-bit-`int` compiler specification. Its former 16-bit default contradicted
  the Consulair guide. CODE 0/255 typing now uses explicit four-byte `long`
  fields and audits structure/array byte lengths so it is independent of the
  selected compiler's `int` size.
- The reconstructed source now uses ordinary `int` for declarations supported
  by a documented signature or source-level semantics in addition to the
  longword instructions. Ambiguous `int`/`long` spellings remain unchanged;
  see `integer-type-audit.md`.

The rendered evidence pages and extracted searchable text are stored beside
the supplied PDF under `verification/`, as requested for user-provided files.
