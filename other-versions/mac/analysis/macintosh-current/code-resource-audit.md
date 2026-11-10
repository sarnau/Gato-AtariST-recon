# CODE 0, CODE 255, and MacCLib startup audit

## CODE 255: global initializers

`CODE255.bin` is the Mac C initialized-global stream loaded by
`CODE1:__GetGlobals`. Its 286 bytes decode without residue:

- header `$ff81, $0100, $1500`: initializer version 1, 256 bytes of
  QuickDraw globals, and 5,376 bytes of application globals;
- 35 eight-byte records;
- 34 absolute word stores at A5 offsets `$ea24` through `$ea66`; and
- one absolute byte store at `$eb71`.

The word stores initialize the bottom/right of `view_rect` and every member of
`panel_bounds`, `view_bounds`, `chart_bounds`, `gauge_bounds`,
`periscope_bounds`, `damage_bounds`, `mini_chart_bounds`, and
`gauge_text_bounds`. The final byte sets `periscope_mode` to `$ff`. The
unmentioned A5 bytes are zeroed by `__GetGlobals` before these records are
applied.

The record tag is interpreted directly from the runtime instructions: its low
two bits select byte/word/long storage, while the remaining bits select an
absolute, A5-relative, or CODE1-relative value. All records in this resource
use absolute values. The second tag byte is the constant `$ff`.

Readable JSON and TSV are under
`reconstructed/data/code-resources/`. `decode_code_resources.py` rebuilds all
286 original bytes from the JSON.

## CODE 0: A5 jump and external-symbol table

The 16-byte header is:

| Field | Value |
|---|---:|
| size above A5 | `$0460` (1,120) |
| application globals | `$1600` (5,632) |
| table size | `$0440` (1,088) |
| table offset from A5 | `$0020` |

The remaining 1,088 bytes are exactly 136 eight-byte linker slots. Every slot
has the unloaded Segment Loader template `target, $3f3c, segment, $a9f0`.
Ninety-two nonnegative targets identify callable functions. Forty-four
negative targets identify external data symbols by their signed A5 offset;
these slots retain the standard template bytes but are read as linker values,
not called. Every target now resolves to a verified function or A5 symbol.

The JSON and TSV list table index, A5 slot, kind, defining segment, target, and
symbol. The decoder reconstructs the 1,104-byte resource exactly.

## The three formerly anonymous runtime boundaries

| Boundary | Name | Verified behavior |
|---|---|---|
| `CODE1:0000` | `START` | Documented MacCLib entry. Calls `__GetGlobals`, installs the `QD` pointer, invokes `_InitGraf`, `_InitFonts`, and `_InitWindows`, establishes a signal catcher, calls `main` only on its initial zero result, then calls `_ExitToShell`. |
| `CODE1:002e` | `__GetGlobals` | Loads `CODE` 255, clears the configured A5 global range, applies each typed/relocated initializer record, unlocks and releases the resource. |
| `CODE1:0112` | `CatchSignal` | Saves the caller stack and return context and returns zero in D0/A0. Its internal entry at `CODE1:0122` is the documented Mac C `Signal` unwinder, walking A6 frames to the latest catcher. |

The names `START` and `CatchSignal` and their roles are documented by the
official Consulair *Mac C and Mac C Toolkit Programmer's Guide*. The same
manual identifies the runtime source module as `__GetGlobals.Asm`; the function
name follows that module and the independently decoded behavior. These
boundaries remain official runtime support rather than invented application C.

The runtime-source provenance and byte fingerprints are recorded in
`analysis/consulair-runtime/README.md`. The preserved compiler archive has been
identified, but its host did not provide the archive during the current audit;
therefore module provenance is established while exact source-text/byte
identity remains explicitly unclaimed.
