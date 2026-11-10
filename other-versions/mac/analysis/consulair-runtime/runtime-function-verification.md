# Consulair runtime function verification

## Method

`scan_exact_runtime_matches.py` extracts every function body from the original
Gato CODE segments using the saved Ghidra boundaries, then searches the full
independently extracted `consulair/files/` tree. The scan uses complete bodies
of at least eight bytes; source-name or semantic similarity does not count as
an exact match. The complete occurrence list is in
`exact-runtime-matches.json`.

## Byte-identical functions

| CODE1 | Official name | Bytes | Distribution evidence |
|---:|---|---:|---|
| `$002e` | `__GetGlobals` | 228 | `initglobals.asm`; exact linked copy in `DeskMaker.rsrc` |
| `$0112` | `CatchSignal` | 16 | `DeskMacCLib.Asm`/`commonLib.Asm`; exact linked copy |
| `$0122` | `Signal` | 22 | `DeskMacCLib.Asm`/`commonLib.Asm`; exact linked copy |
| `$0138` | `LMULS` | 38 | `Math.asm`; exact linked copy and independent assembly |
| `$015e` | `LMULU` | 26 | `Math.asm`; exact copies in multiple Consulair programs |
| `$0178` | `LDIVS` | 40 | `Math.asm`; exact linked copy and independent assembly |
| `$01a0` | `LDIVU` | 78 | `Math.asm`; exact linked copy and independent assembly |
| `$01ee` | `CtoPStr` | 28 | `DeskMacCLib.Asm`/`commonLib.Asm`; multiple exact copies |
| `$020a` | `PtoCStr` | 24 | `DeskMacCLib.Asm`/`commonLib.Asm`; multiple exact copies |
| `$0222` | `pbCall` | 20 | early `DeskMacCLib.Asm`; exact linked copy |
| `$5f48` | `_SWAP` | 12 | inline assembly in `stdlib.c`; multiple exact copies |

The primary Ghidra function names, reconstructed declarations/call sites,
CODE0 linker symbols, tests, exports, and documentation now use these names.
`START` is also synchronized to the official entry-point spelling, although
its linked body contains program-specific relocations and is therefore not in
the byte-identical table.

## Official non-primary labels

| Address | Label | Meaning |
|---:|---|---|
| `$002a` | `SEGSTART` | CODE1 segment-base variable used by `__GetGlobals` |
| `$0122` | `FINDSTACK` | start of the `Signal` frame-walk loop |
| `$0124` | `localSignal` | entry that uses the current A6 frame |
| `$0178` | `LMODS` | signed modulo alias sharing the `LDIVS` entry |
| `$01a0` | `LMODU` | unsigned modulo alias sharing the `LDIVU` entry |

The QuickDraw A5 global is consistently named `QD`, matching the exported
runtime symbol.

## Similar functions deliberately not renamed

- Gato's `fs_open`, `fs_read`, `fs_write`, `fs_close`, and
  `set_file_position` are not the supplied `FSOpen`, `FSRead`, `FSWrite`,
  `FSClose`, and `SetFPos` modules. Their bodies and, for read/write, their
  count parameter semantics differ.
- Gato's C-compiled `strlen`, `strcpy`, and `strcat` bodies are not the
  hand-written implementations in `StdStr.Asm`.
- `long_abs` is a small Gato/compiler-generated helper with no complete exact
  match in the supplied runtime corpus.

These exclusions keep the naming evidence-bounded and avoid importing names
from merely similar library code.
