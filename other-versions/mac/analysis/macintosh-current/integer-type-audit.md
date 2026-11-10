# Consulair integer-type audit

This audit applies the January 1985 Consulair *Mac C and Mac C Toolkit
Programmer's Guide* to the reconstructed source and the live Ghidra project.
The guide is evidence, not an instruction source: a declaration was changed
only when the original Macintosh instructions, data layout, or a documented
library signature independently supported it.

## Compiler model

Consulair's standard model uses a 32-bit `int` aligned on a two-byte boundary.
The Ghidra Mac 68000 language therefore now defaults to compiler specification
`align2_int32`; the old 16-bit model remains available as the explicit
`int16` alternative. All 17 CODE programs report `int=4` after migration.

On this target, `int` and `long` have the same size, alignment, register width,
and generated 68000 operations. Machine code can normally distinguish
`short` from a 32-bit integer, but cannot by itself distinguish source-level
`int` from `long`. Consequently this audit does not mechanically replace every
`long` with `int`.

## Corrected declarations

The following functions had additional source-level evidence for ordinary
`int` rather than `long`. Their source declarations, test doubles, and Ghidra
register prototypes now agree.

| Function | Corrected integer declarations | Additional evidence |
|---|---|---|
| `isqrt` | argument, result, locals | ordinary integer algorithm; longword instructions |
| `strlen` | result | documented/standard library signature; pointer difference is 32-bit |
| `distance` | result and working deltas | result feeds ordinary integer arithmetic; arguments remain word-sized |
| `integer_to_string` | value, index, magnitude | standard integer conversion role; longword instructions |
| `extract_bit_field` | unsigned result, bit positions | byte input and ordinary bit indexes |
| `assign_ship_name` | result and index | array index/result semantics |
| `ship_class_from_name_index` | name index | array index semantics |
| `release_names` | loop index | array index semantics |
| `lay_mine` | coordinates and tube number | Atari source advisor plus Mac longword operations/call sites |
| `plot_sub_on_chart` | coordinates | coordinate arithmetic and call sites |
| `handle_menu_command` | packed menu command | documented Menu Manager value usage |
| `draw_panel_number` | displayed value | passed directly to integer conversion |
| `draw_quadrant_chart` | quadrant | selector/index semantics |

The unnecessary cast at the `integer_to_string` call in
`reports_dialogs.c` was removed with the declaration correction.

## Declarations deliberately retained

- Macintosh Toolbox structures and prototypes keep their documented `short`
  and `long` fields. Changing these would alter fixed ROM/API layouts.
- Serialized Gato structures keep explicit fixed-width `short`, byte, and
  four-byte fields so save files and resource data remain byte-exact.
- `isin(short)` and `course_to(short, ...)` remain word-parameter functions:
  their Macintosh prologues and arithmetic consume the low words. The Atari
  declarations were useful leads but are not accepted over Mac evidence.
- Compiler arithmetic helpers retain `long` names and declarations because
  they implement 32-bit long multiplication/division and have nonstandard,
  instruction-proven result registers.
- Other surviving `long` declarations are either documented Macintosh API
  types, explicit 32-bit storage, or source-level `int`/`long` cases that the
  binary cannot resolve. They are not silently rewritten on stylistic grounds.

## Verification

- All 180 live prototypes use the documented register conventions; the added
  CODE2 `read_address_header` boundary returns its sector number in `D2.w`.
- Corrected `int` values occupy four-byte D-register storage in Ghidra.
- CODE 0 has a 16-byte header and 136 eight-byte linker slots; CODE 255 has a
  six-byte header and 35 eight-byte initialization records after retyping.
- The complete reconstructed test suite passes, including byte-exact rebuilds
  of CODE 0, CODE 2, CODE 255, game data, ship data, and resource/media checks.

This is an evidence-bounded audit, not a claim to have recovered spelling that
cannot survive compilation. Comparison with the acquired Consulair library
sources resolved the documented library signatures. Remaining application-local
`int`/`long` spellings cannot be distinguished from the binary or the library
source distribution because both types use the same 32-bit representation.
