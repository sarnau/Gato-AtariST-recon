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
`_MNEED` sets the size of `malloc`'s pool. The rest of the TPA goes back
to TOS, which AES needs to load `GATORSC.RSC`. See "Heap and stack" below for
why the rebuild asks for 303,300 bytes where the original asks for 275,000.
Fixed Atari addresses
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
flank speed and rudder right (`--keys`; `.` waits 300 frames). The run uses a
breakpoint on `game_tick`'s second instruction, a fixed point before any ship
slot runs. When that one-shot breakpoint fires, it does the following in both
programs:

- loads the seven saved-game blocks;
- resets the clock, `g_last_tick`, `radar_last_tick` and `mission_tick`'s
  local `last_tick`, and sets `g_ship_dt` to 0;
- sets TOS 1.04's XBIOS `Random` seed (`$0EB0`).

From then on, each `game_tick` dumps the seven blocks and the time-step
globals. Output goes to `lc304/difftest/`, and `lc304/difftest/suite.sh` runs
every case below.

**Start-state edits:**
- `--set BLOCK+OFFSET:SIZE=VALUE` changes one field.
- `--near N` puts the sub N units east of a ship.
- `--scenario rescue|complete|resupply|minefield` places the sub using the
  terrain map and the start state.

**Answering the game:** a modal alert or dialog stops the loop in both
programs on the same pass. Alerts are answered with Return. If Return doesn't
close it, the dialog's OK is clicked; that is how the loadout dialog closes.
Any other key would reach the game on a pass that differs between the two
programs. An earlier version also pressed space, and that alone caused a
divergence.

**Menus and keys** (`--action save|load|reports|radio|mines`) can't land on
the same pass in both programs. So an action runs with time frozen: the start
state has a time scale of 0, which makes `g_dt` and `g_ship_dt` 0. A second
one-shot breakpoint on `game_tick`'s second instruction then does three
things:
1. It dumps the state and saves the screen, as a snapshot.
2. It resets the counters that ran on during the freeze: the clock and tick
   baselines, detection, the mission clock and the radar angles.
3. It restores the time scale (`--time-scale`), after which the pass-by-pass
   comparison starts.

The snapshot is compared with those counters left out. So are saved files,
and screens, apart from the dial that shows real time.

Results on 5 November 2026, with the `_MNEED` fix below. Every case matched
byte for byte:

| Case | What ran | Passes | Result |
|---|---|---:|---|
| Cruise | battery, flank, rudder right; ships on their routes | 402 | identical |
| Detected | level 5, surfaced, 15,000 units from ship 1: gunfire hits, then rammed | 48 | identical |
| Hunted | the same, submerged at 90 ft | 279 | identical |
| Pressure | Rapid Sub, level 9, 320 ft: pressure damage with `Random` until the sub is lost | 15 | identical |
| Torpedoes | doors open, tubes 1 and 2 fired | 302 | identical |
| `--scenario rescue` | heading west onto a shoal of the target quadrant: "Rescue successful." | 246 | identical |
| `--scenario complete` | rescue done, crossing into quadrant 7: "Congratulations, mission complete" | 253 | identical |
| `--scenario resupply` | 90° off the tender's course, low on everything and damaged; loadout dialog | 252 | identical |
| `--action save` | File › Game 1 › Save: `GAME1`, 3,982 bytes | 123 | identical, file too |
| `--action load` | File › Game 2 › Load of a changed save: sub moved, fuel, torpedoes, radar damage, level | 126 | identical |
| `--action reports` | Radar, Exec, TargetBook, TimeLeft, Captain's Log, Growler's Flag, View Current, History | 123 | identical, 9 screens too |
| `--action radio` | Special › Radio for help: MAYDAY, then the tender's run at double speed | 404 | identical |
| `--action mines` | map screen, tubes 1–3 to mines, doors, tubes fired, Rapid Sub; ships run into the minefield and are sunk | 303 | identical |

Both programs call `TickCount` the same number of times per pass (42 in the
cruise), so they also take the same paths through the time-dependent code.

The one fault this found was in the build, not in the recovered code. With the
original's `_MNEED`, Special › History crashed the rebuild; see "Heap and
stack".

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

### Heap and stack

The original's start-up code (Ghidra 0x10000) and Lattice C 3.04's `c.o`
set up memory the same way:

| | Original | Lattice 3.04 | Default |
|---|---|---|---|
| Heap size for `malloc` | `_heap_size` (0x29A6C) | `_MNEED` | 275,000 in the original |
| Stack size | `_stack_size` (0x2A8E2) | `_STACK` | 2,048 in both |
| Command-line override | `%N` heap (at least 2 KB), `=N` stack (at least 1 KB) | the same | |

Both programs then do the following:
1. Work out the free memory: the stack pointer, minus the stack size, minus
   the end of the program.
2. Choose the heap size: 0 means all free memory minus 4 KB, a negative value
   means all free memory minus that much, and any other value is used exactly.
3. `Mshrink` the program to its code, the heap and the stack, so the rest of
   the TPA goes back to TOS for AES.
4. Set `_heap_start` and `_brk` to the end of the program, set `_brk_left` to
   the heap size, and put the stack directly above the heap.

So the setup is not what differs. The difference is in the libraries' `malloc`
and `free`. At start-up the game makes the same requests in both programs,
288,526 bytes in all:

| | Taken from the pool | `lsbrk` calls | Free afterwards (275,000 pool) |
|---|---:|---:|---:|
| Original (`getml`/`rlsml`) | 242,960 | 443 | 32,040 |
| Lattice 3.04 (`malloc`/`getmem`/`rlsmem`) | 271,260 | 466 | 3,740 |

`load_gex_picture` frees two 10,000-byte buffers at start-up. The original
fits the next 30 or so picture blocks into that freed space. Lattice 3.04
re-uses only a few of them and takes new pool memory for the rest.

With 3,740 bytes left, Special › History crashed the rebuild. Its
`malloc(0xECA)` returned NULL and `show_text_page` read address 0 (bus error
at `show_text_page`+0x18). `src/globals.c` therefore sets `_MNEED` to
303,300, which is 275,000 + 28,300. That leaves the same 32,040 bytes free as
the original; measured in Hatari, History then opens and the game carries on.

The free top of the heap matters for a second reason. In both programs the
stack runs about 1,800 bytes past its 2,048-byte allowance, into that free
space: in Hatari, the stack pointer in the game sits about 3,800 bytes below
the stack's top.
