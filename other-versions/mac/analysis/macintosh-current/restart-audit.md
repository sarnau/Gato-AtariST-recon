# Macintosh analysis restart audit

## Authoritative baseline

- Project: `Gato_mac`
- Programs: typed data resources `CODE0.bin` and `CODE255.bin`, plus original
  executable `CODE1.bin` through `CODE15.bin`
- Image base: `0x10000` for every CODE resource
- Language: `68000:BE:32:Macintosh`
- Compiler model: Consulair Mac C, 32-bit two-byte-aligned `int`
- Current function total: **180**

All current exports came from Ghidra MCP HTTP after the Macintosh SLEIGH
language was loaded. NOP-patched segment files and their decompilations are no
longer analysis inputs.

## Function inventory reconciliation

The earlier linear-disassembly inventory contained 183 candidate boundaries.
The current verification establishes 180 code functions:

| Program | Current functions |
| --- | ---: |
| CODE1 | 89 |
| CODE2 | 11 |
| CODE3 | 11 |
| CODE4 | 6 |
| CODE5 | 3 |
| CODE6 | 6 |
| CODE7 | 2 |
| CODE8 | 2 |
| CODE9 | 29 |
| CODE10 | 4 |
| CODE11 | 3 |
| CODE12 | 2 |
| CODE13 | 8 |
| CODE14 | 2 |
| CODE15 | 2 |

Five real CODE1 functions initially lacked Ghidra entries because their caller
instructions had not been traversed. Direct disassembly restored their call
references and functions:

- `CODE1:1ECC`
- `CODE1:2E5A`
- `CODE1:3882`
- `CODE1:41F2`
- `CODE1:5DA6`

Five former candidates are data at the ends of CODE resources, not functions:

- `CODE8:09FC`
- `CODE9:1A80`
- `CODE9:1A84`
- `CODE9:1B24`
- `CODE14:0F4C` (ship-hit result strings and adjacent trailing data)

## Decoder correction found during restart

`_ExitToShell` (`A9F4`) is now modeled as a non-returning A-line trap. Before
this correction, Ghidra flowed from startup into the next routine and produced
a falsely merged decompilation. The corrected startup ends at `CODE1:002A`.
The remaining ordinary A-line traps retain two-byte fall-through behavior.

## Reconstruction policy

The files under `reconstructed/` remain provisional until checked against this
baseline. For every function promotion:

1. establish the exact Mac entry and extent;
2. inspect Mac instructions, calls, constants, and A5-relative accesses;
3. use Atari code only to propose names and types;
4. record every Mac/Atari difference;
5. update Ghidra names and prototypes only after the Mac evidence agrees;
6. compile and test the clean C independently.

The generated `CODE*.c` files in this directory are evidence snapshots, not
clean reconstructed source.

## First verified naming and type pass

The first pass assigned 85 names.  The complete machine-readable source of the
batch, including a short Mac-side evidence statement for every name, is
`apply_verified_names.py`.  These are not blind copies of Atari symbols.  In
particular, the Mac-only implementations are named for what they actually do:

- `CODE1:5164` is `delay_ticks`, not the Atari empty resupply hook;
- `CODE1:51BA` is one `draw_periscope_view` routine, not the four routines into
  which the Atari port split it;
- `CODE1:5F48` is `_SWAP`, not the Atari empty swap stub.

The `/GatoMac` category is installed in every CODE program.  It contains 17
packed structures and 13 one-byte enums.  The important independently checked
layout facts are:

| Type | Size | Mac checks |
| --- | ---: | --- |
| `MissionHeader` | 264 | mission file record arithmetic |
| `ShipSlot` | 242 | ship loop stride and fields at `+0xDA` through `+0xEE` |
| `TubeSlot` | 38 | eleven-slot tube loop and field accesses |
| `Sub` | 3416 | subsystem offsets from simulation and UI code |
| `GameState` | 3658 | `Sub` at 242; ships at 1480 |

`ShipName` is a 32-bit index rather than an imported enum. The separate Mac
`Ship List.data` file has now been decoded entry-by-entry: all 89 names,
tonnages, zero reserved words, and class ranges are in
`reconstructed/data/ship-list.tsv`. The table losslessly rebuilds all 3,382
original bytes, including stale non-displayed bytes after NUL terminators.

## Consulair runtime-call correction

`CODE1:0138` and `CODE1:0178` are returning signed-long multiply/divide
helpers.  Treating them as non-returning truncated many callers.  Their
fallthrough is now restored and the affected bodies decompile through their
real returns.  `CODE1:481A` (`draw_damage_panel`) was restored explicitly after
that repair. The later rejection of the false `CODE14:0F4C` function leaves
178 verified functions before the later `Signal` entry split. That split raised
the total to 179; restoring CODE2's independently verified
`read_address_header` trampoline raises the current total to 180.

## Second verified naming and type pass

The name ledger now contains **137** entries. The second pass added direct Mac
UI/input matches, compiler helpers, string primitives, Morse helpers, and the
eight CODE13 click handlers. It also adds the native packed `EventRecord`
(16 bytes) and `DateTimeRec` (14 bytes), plus `EventWhat`, `DamageSystem`, and
`DamageState`. `/GatoMac` now contains 24 structures and 18 enums, including
the Mac-verified `HitResult` values used by `ship_hit`, the `$FF` true-state
values, and the independently checked saved-global layouts `SubSettings`,
`ShipSettings`, `MissionProgress`, `SubCondition`, and `GameStatus`.

`CODE1:0222` is the official MacCLib `pbCall`. It writes the trap word from
`D2.w` over the instruction at `CODE1:0232`, moves `D0` to `A0`, executes the
patched A-line opcode, and returns. A nonzero `D1.b` sets bit `$0400` for
asynchronous parameter-block execution. Its only current caller, `play_sound`,
supplies `$A003`, making that use `_Write`/`PBWrite` (`$A403`
asynchronously). Ghidra contains comments on the function, patch instruction,
dynamic opcode, and caller setup.

## Register-aware prototype pass

All **138 named functions** now have explicit prototypes; none of their
signatures contains an `undefined` type. The replayable
`ghidra_scripts/ApplyGatoMacRegisterPrototypes.java` script uses Ghidra custom
storage so the signature records the actual Consulair register ABI instead of
pretending that arguments are stack based. Important checked cases include:

- `long_abs`: signed long in `D0`, result in `D0`;
- signed/unsigned long multiply: operands in `D0` and `D1`, product in `D1`;
- signed/unsigned long divide: divisor in `D0`, dividend in `D1`, quotient in
  `D1`, with the additional remainder in `D0` documented on the function;
- `CtoPStr` and `PtoCStr`: buffer in `D0`, returned pointer in `A0`;
- `create_and_set_port`: arguments in `D0`, `D1.w`, and `D2.w`, returned port
  pointer in `A0`;
- `pbCall`: parameter block in `D0`, asynchronous flag in `D1.b`,
  trap word in `D2.w`, status result in `D0.w`;
- byte-sized Boolean results use `D0.b`, including `level_dialog`,
  `sub_settings_dialog`, `ship_settings_dialog`, `save_load_dialog`, and
  `radio_message`.

The file-wrapper instructions additionally establish that `fs_open`,
`fs_read`, `fs_write`, `fs_close`, and `set_file_position` return `OSErr` in
`D0.w`. `fs_open` takes a volume reference in `D1.w` and hard-codes Macintosh
read/write permission 3; its earlier `permission` parameter name was wrong.

The pass also removes false returns that were only residual Toolbox trap
values (`show_history` and `send_radio_message_dialog`) and supplies the
missing register parameters for the dialog-control helpers. A fresh MCP export
after applying the pass contained 178 verified functions. The later explicit
`Signal` entry at CODE1 `$0122` raises that pass to 179 without adding
application source. CODE2's restored `$0264` trampoline raises the live total
to 180 and already existed as a label in the byte-exact assembly source.

## Current complete replay and flow audit

The current replay ledger contains **180** names and custom register-storage
prototypes: all 169 C/runtime entries plus all eleven hand-written CODE2
boundaries. `replay_ghidra_metadata.py` applied and then read back every one
from the live `Gato_mac` project without missing entries, name mismatches, or
non-custom parameter storage. The machine-readable result is
`ghidra-replay-report.json`.

The flow-override audit found seven stale `CALL_RETURN` overrides on ordinary
JSRs to `LDIVS`; these were cleared along with the already-fixed
13 multiply calls. Two overrides remain deliberately:

- `CODE1:014e`, the tail `BRA` from signed to unsigned long multiply;
- `CODE1:018e`, the tail `BRA` from signed to unsigned long divide.

Those branches do not return to the signed wrapper and therefore correctly
use `CALL_RETURN`. `flow-override-audit.json` records the complete remaining
set.

CODE2 is no longer represented as pseudo-C in the clean source. Its eleven Ghidra
functions map to labels in `reconstructed/src/mac/copy_protection.s`; vasm
with optimization disabled produces a byte-for-byte match for all 766 bytes.

## A5, confidence, and structure-gap closure

The final replay installs `A5GameGlobals` and binds 914 verified A5-relative
references on 913 instructions. Equates and listing comments preserve the raw
relocatable evidence. A separate block explicitly marked as an analysis model
uses a synthetic high address and sets A5 to its end, allowing the decompiler to emit typed
`a5_globals_model.<field>` expressions without claiming a runtime absolute
address. The machine-readable totals are in `a5-binding-audit.json`; all 16
embedded data units are independently recorded in `data-model-audit.json`.

CODE 0 and CODE 255 are now completely decoded and rebuild byte-for-byte. The
three formerly anonymous runtime functions are identified as `START`,
`__GetGlobals`, and `CatchSignal`. Both resources are also present in Ghidra as
typed data programs: CODE 0 has a typed header and 136 linker slots, while
CODE 255 has a typed header and 35 initializer records. See
`code-resource-audit.md`.

The 24 former medium-confidence comparison rows and the sole low-confidence
`draw_crosshair` row have been checked directly against Macintosh statements,
constants, traps, and field accesses. No medium or low row remains; details
are in `medium-confidence-audit.md`.

The structure-gap audit identifies `GameState+0` as an unreferenced legacy
`ShipSlot` record and classifies every other gap without inventing semantics.
It also found two erroneous duplicate globals in the C model: mine timers use
the mission delta at `-$250(a5)`, and `load_game` clears the periscope dirty
flag at `-$217(a5)`. Both are corrected and covered by the passing tests. See
`reserved-field-audit.md`.

