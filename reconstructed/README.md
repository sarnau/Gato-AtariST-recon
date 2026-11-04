# Gato C source reconstruction

This directory is a complete, address-audited first-pass C reconstruction of
the Atari ST `GATO.PRG`. It contains every function recognized by the current
Ghidra project (397) plus the five known empty `rts` stubs that Ghidra does not
represent as functions.

## Contents

- `src/game.c` — the game, simulation, menus, reports, missions, sound, and drawing
- `src/toolbox.c` — the game's Macintosh Toolbox-like portability layer
- `src/gato.h` — canonical types, prototypes, globals, and compatibility definitions
- `raw/*.json` — lossless MCP responses, one per function
- `raw/manifest.json` — address, name, prototype, and raw-file index
- `export_ghidra.py` — resumable exporter from Ghidra MCP HTTP
- `build_sources.py` — deterministic JSON-to-module generator

Startup, the standard C runtime, and GEM bindings are intentionally not
duplicated under `src/`: the Lattice build links their official implementations
from `STARTUP.BIN`, `CLIB.BIN`, and `GEMLIB.BIN`. Their disassemblies remain in
`raw/` for auditing the original executable.

## Rebuild

With `GATO.PRG` open in Ghidra and GhidraMCP HTTP listening on port 8089:

```sh
python3 reconstructed/export_ghidra.py
python3 reconstructed/build_sources.py
```

Syntax-check the generated translation units with a modern Clang installation:

```sh
python3 reconstructed/verify.py
```

## Fidelity and limitations

Function headings record their Ghidra load addresses. Project-supplied names,
types, local names, comments, Lattice arithmetic call fixups, and computed-jump
overrides are preserved. The raw JSON makes every emitted function traceable to
the decompiler response.

This is recovered source, not the lost authorial source. Ghidra sometimes emits
partial-register notation (`x._2_2_`), `CONCATxx`, synthetic temporaries, casts
that expose the 16/32-bit ABI, and control flow less idiomatic than handwritten
C. Those sites require hand-cleaning. Host compilation also cannot validate the
original ABI directly: Lattice C used 32-bit `int` and pointers, with 16-bit
`short`, whereas a modern 64-bit host compiler has a different data model.

The original compiler appears older than Lattice C 3.04, so a byte-identical
rebuild is not presently possible with the compiler preserved in this folder.

## Lattice C 3.04 port

`prepare_lc304.py` generates exact-width K&R-dialect headers and sources in
`lc304/`. That directory is a self-contained Atari build drive containing the
official Lattice C 3.04 `LC1.TTP`, `LC2.TTP`, and `LINK.TTP`, plus the preserved
official `STARTUP.BIN`, `CLIB.BIN`, and `GEMLIB.BIN` runtime components.

Build the game with the original compiler and runtime:

```sh
sh reconstructed/build_lc304.sh
```

The build script rejects LC1 errors and non-zero linker error counts. Its output
is `lc304/GATO.PRG`; `lc304/GATO.MAP` records the linked symbols and reports zero
linker errors and warnings.

Run the boot test (date prompt) and the longer test (enter a date, dismiss the
loadout dialog, and execute the simulation loop for 300 frames):

```sh
python3 reconstructed/smoke_lc304.py
python3 reconstructed/smoke_lc304.py --enter-game
```

Both tests boot the rebuilt PRG with the extracted game data under Hatari,
require the GATO text base to remain active, reject CPU address/bus faults, and
save `lc304/lc304-smoke.png`.

The reconstructed game is split into six generated translation units. Lattice
C 3.04 emits 16-bit PC-relative calls within one object, so the split prevents
out-of-range local calls; LINK resolves cross-module calls as absolute calls.
The original executable's 275,000-byte `_MNEED` heap setting is also restored so
AES retains enough memory to load `GATORSC.RSC`. Fixed Atari addresses
(`CONTERM`, `SHIFTMD`, and `_VBCLOCK`) are emitted as literal lvalues rather than
relocatable linker symbols.

`HELLO.PRG` is a smaller official-runtime smoke test and has also executed
successfully under Hatari.

## Lock-step comparison with the original

`difftest.py` runs the original `GATO.PRG` and the rebuild side by side under
Hatari and compares their game state after every pass of the main loop:

```sh
python3 reconstructed/difftest.py --passes 400
```

To take speed out of the comparison, it patches `TickCount()` in RAM in both
programs into a counter that advances by `--step` (default 1) per call. Game
time then depends only on how often the code asks for the time.

The start state comes from the original: Mission › New Mission, then battery,
flank speed and rudder right (`--keys`; `.` waits 300 frames). At the first
`sub_update`, a one-shot breakpoint does the following in both programs:

- loads the seven saved-game blocks;
- resets the clock, `g_last_tick` and `mission_tick`'s local `last_tick`;
- sets TOS 1.04's XBIOS `Random` seed (`$0EB0`).

From then on, each `game_tick` dumps the seven blocks and the time-step
globals. `--set BLOCK+OFFSET:SIZE=VALUE` and `--near N` edit the start state,
and alerts are answered with Return. Output goes to `lc304/difftest/`.

Results, 4 November 2026. Every scenario matched byte for byte, pass by pass:

| Scenario | Passes | Result |
|---|---:|---|
| Cruise: battery, flank, rudder right; ships on their routes | 382 | identical |
| Detected at level 5, surfaced, 15,000 units from ship 1: gunfire hits, then rammed | 48 | identical |
| Same, submerged at 90 ft: the ships hunt the sub | 171 | identical |
| Two torpedoes running (doors open, tubes 1 and 2 fired) | 302 | identical |
| Rapid Sub, level 9, at 320 ft: pressure damage with `Random` until the sub is lost | 15 | identical |

Both programs call `TickCount` the same number of times per pass (42 in the
cruise), so they also take the same paths through the time-dependent code.

### Why the rebuild plays faster in real time

The rebuild runs the main loop about a third faster: 57 passes in 1,800 frames,
against 43 for the original. Each step counts at most 20 frames (MECHANICS.md,
Timing), so the original loses more game time.

Sampled once per frame over the same voyage, with time inside TOS charged to
the game function that called it:

| Long arithmetic | Share of frames |
|---|---:|
| Original: `ldiv` 23.7%, `lmul` 5.3% | 29.0% |
| Rebuild: Lattice 3.04 `CXD22`, `CXM33`, `CXD33` | 7.8% |

The original's `ldiv` is a shift-and-subtract loop that always goes round 32
times. The game divides constantly (positions ÷ 10, `isqrt`, distances), so
this one library routine accounts for most of the speed difference.

### Size

| | Original | Rebuild |
|---|---:|---|
| Game code (206 functions paired by address) | 84,728 bytes | 85,008 bytes (+0.3%) |
| Startup, C library and GEM bindings | 39,032 bytes | 26,116 bytes |
| Text segment | 123,760 bytes | 111,124 bytes |

56 functions have the same size in both, 69 are smaller in the rebuild and 81
are larger. Three functions could not be paired by name, because their names
are cut short in `GATO.MAP`:
- `draw_periscope_direction_indicator`
- `init_ship_avoidance_island_rects`
- `sort_periscope_targets_by_distance`
