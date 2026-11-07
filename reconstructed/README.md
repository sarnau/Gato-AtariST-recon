# Gato C source reconstruction

This directory is a complete, address-audited first-pass C reconstruction of
the Atari ST `GATO.PRG`. It contains every function recognized by the current
Ghidra project (397) plus the five known empty `rts` stubs that Ghidra does not
represent as functions.

## Contents

- `src/game/` — the game, in 15 files by topic:

  | File | What it holds |
  |---|---|
  | `main.c` | `main`, the game loop, the mission clock, event dispatch |
  | `sub.c` | the submarine: speed, motion, depth, oxygen, power, damage, torpedoes, mines |
  | `ships.c` | enemy ships and the tender: movement, detection, attacks, hits, resupply |
  | `math.c` | sine table, square root, distances, courses, small helpers |
  | `panel.c` | the control room: dials, gauges, readouts, buttons, damage panel |
  | `radar.c` | the radar scope and its echoes |
  | `periscope.c` | the periscope and bridge view: sky, sea, targets, islands, view mask |
  | `screens.c` | screen redraws, the patrol chart and the quadrant chart |
  | `input.c` | clicks on the control panel, keys, menu commands |
  | `reports.c` | the Reports menu: target book, history, log, flag, XO, sonar |
  | `dialogs.c` | About, level, date, submarine and ship settings, loadout, quit, sub lost |
  | `savegame.c` | saving and loading games |
  | `missions.c` | choosing and loading missions, ship names, time limit, completion |
  | `radio.c` | radio messages in Morse code, the call for help, sound |
  | `init.c` | start-up: game and interface state, menus, ship and island pictures |

- `src/toolbox/` — the game's Macintosh Toolbox-like layer, in 7 files: `screen.c`
  (workstation, resolution, palette, NEO pictures), `quickdraw.c` (ports,
  rectangles, lines, fills, text), `pictures.c` (GEX metafiles), `menus.c`,
  `events.c` (events, pointer, `TickCount`), `files.c` and `dialogs.c`
- `src/globals.c` — the program's global variables. The 38 that only one
  function uses are `static` variables in that function instead, with their
  address in the original as a comment
- `src/gato.h` — canonical types, prototypes, globals, and compatibility definitions
- `source_groups.py` — which file holds which function

In the original, the functions are in an order that mixes topics. Each file in
`src/` keeps its functions in address order, and every function still starts
with its `/* Ghidra address ... */` comment. For the Lattice build,
`prepare_lc304.py` joins each module's files back into the original's address
order, so the grouping does not change the rebuilt `GATO.PRG` at all.
- `raw/*.json` — lossless MCP responses, one per function
- `raw/manifest.json` — address, name, prototype, and raw-file index
- `export_ghidra.py` — resumable exporter from Ghidra MCP HTTP
- `build_sources.py` — deterministic JSON-to-module generator
- `funcpairs.py` — pairs the original's and the rebuild's functions: sizes, calls
- `measure_delays.py` — times `delay_loop` in a `GATO_TIMED_DELAYS` build
- `build_lc304_timed.sh` — that build, into `lc304-timed/`, without changing `src/`
- `coverage_report.py` — adds up which functions the lock-step suite ran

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

`build_sources.py` writes the files of `source_groups.py` from Ghidra's export
into `regenerated/` (not tracked), to compare with `src/`; `--in-place` writes
into `src/` instead, which starts over without the hand edits made there since.
It renames functions renamed in `src/` after the export (matched by address),
takes each function's heading from `src/`, and copies in the static variables
that `src/` keeps inside functions, so the output compiles against
`src/gato.h`. With the export of 6 November every file compiles; a file that
does not means the export predates fixes made in Ghidra since, and the script
says which.

### What `src/` adds to Ghidra's output

On 6 November, 77 of the 214 functions in `src/` differ from `regenerated/`
(about 1,160 changed lines, most of them in `draw_metafile`), down from 81 and
1,480 before the changes to the Ghidra project below. The hand edits are of
four kinds:

- **Readability, the bulk of it.** Named constants where Ghidra shows
  numbers (`SYS_RADAR` for a `damaged_systems` index, `VIEW_DESTROYER_090`
  for a picture, `PANEL_ZONE_*`, `SHIP_NAME_COUNT`, `DAMAGE_SYSTEM_COUNT`),
  named locals for `bVar1` and `iVar3` (all of `draw_metafile`'s), tests
  written as `== SYSTEM_DAMAGED` instead of `!= SYSTEM_INTACT` and `!x`
  instead of `x == false`, `0` for `'\0'`, `sizeof` for sizes, and narrowing
  casts dropped where the value fits (`(short)(width / 4)`, `(int)` on
  `Setscreen`'s addresses). Half of the 81 functions differ only in these.
- **The original's structure, in C that compiles to it.** `init_toolbox`
  copies one `Rect`, `track_menu_bar` keeps its last highlighted title,
  `pull_down_menu` reads the mouse into `pt`, `mission_tick` and
  `handle_periscope_control_click` have their branches in the original's
  order, `handle_event` passes `MenuSelect`'s result straight on,
  `radio_message_page` keeps the Morse flag apart from the result, and
  `sub_settings_dialog` declares its locals in the original's frame order,
  which its array overflow depends on.
- **Decompiler output fixed by hand.** `level_passthrough_stub` returns
  `g_status.level` where Ghidra shows an unset `in_D0`;
  `assign_ship_name` compares with `SHIP_NAME_COUNT` where Ghidra reads 89
  as two ship-name flags or'ed together; `sort_periscope_targets_by_distance`
  passes element addresses to the swap stub.
- **For Lattice C only.** The casts on `malloc`'s result and on seven
  `return` values, which silence Lattice's warnings 30 and 85.

(`about_dialog` also passed the dialog to `do_dialog` where Ghidra shows a
null pointer. The original does pass 0, and `do_dialog` ignores it, so
`src/` now passes 0 too.) The local names that line up one to one between
the two are now in the Ghidra project too (20 in 10 functions, 9 of them in
`draw_metafile`); where Ghidra merges two of `src/`'s locals into one, as in
`handle_torpedo_panel_click`, they stay in `src/`. Named counts are equates in the Ghidra project now:
`DAMAGE_SYSTEM_COUNT` on the instructions with 14 and `SHIP_NAME_COUNT` on
those with 89, wherever `src/` names them, and the decompiler prints the names.
Equates cannot do the rest. A constant array index, as in
`damaged_systems[SYS_RADAR]` or `view_pictures[VIEW_DESTROYER_090]`, is folded
into the instruction's address, so no operand is left to carry the name; and
in `assign_ship_name`, where `name` is a `ShipName`, the decompiler shows the
enum's members instead of the equate (and the MCP bridge cannot add a
`SHIP_NAME_COUNT` member to an existing enum). The structural edits belong in
`src/`, since they are about how the C compiles.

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

The `pad_0x…` members in `gato.h` are bytes no code reads or writes: Ghidra's
decompiles show no access to them, and no instruction uses their offsets
(checked on 6 November). Inside `GameState` some of them hold data in the
saved games: the 242 bytes before `sub`, 72 bytes after `sub.next_mine_slot`
that look like nine rectangles, two ranges in every ship slot and two in
every tube slot. They come from the whole blocks the game saves and loads,
from the mission file for the ship slots, and otherwise from whatever the
`malloc`'d memory held before (some look like addresses). The one exception
was the four bytes after the mission header, whose address the game passes to
`show_captains_log`; they are `Sub.captains_log` now.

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
why the rebuild asks for 287,608 bytes where the original asks for 275,000.
Fixed Atari addresses
(`CONTERM`, `SHIFTMD`, and `_VBCLOCK`) are emitted as literal lvalues rather than
relocatable linker symbols.

`HELLO.PRG` is a smaller official-runtime smoke test and has also executed
successfully under Hatari.

### Delay loops

The game times its Morse code, sound effects and some pauses with 14 empty
`for` loops. Both the original and the rebuild compile them to the same four
instructions on a counter in the stack frame, `cmpi.l #N,-x(a6)`, `bge.b`,
`addq.l #1,-x(a6)` and `bra.b`, so one pass takes 66 cycles on a 68000, or 68 on
the ST, which aligns its bus cycles to 4 (`bra.b` takes 12 instead of 10). At
the PAL ST's 8.0107 MHz, and without the time TOS's interrupts take on top:

| Function | Passes | Time on an ST | What it times |
|---|---:|---:|---|
| `show_sub_lost` | 2,000 | 17.0 ms | each of the 200 lines of the "sub lost" wipe (3.4 s in all) |
| `morse_char` | 6,000 | 50.9 ms | the gap after a dot or dash |
| `ship_move` | 6,000 | 50.9 ms | the pause before the four depth-charge explosions |
| `morse_dot` | 9,000 | 76.4 ms | a Morse dot (the tone is on) |
| `morse_char` | 10,000 | 84.9 ms | the gap between letters |
| `tender_resupply` (3) | 12,000 | 101.9 ms | after each pump sound, per refill step |
| `ship_hit` (2) | 16,000 | 135.8 ms | between the two parts of the explosion sound |
| `morse_dash` | 18,000 | 152.8 ms | a Morse dash |
| `start_mission`, `save_game`, `load_game` | 400,000 | 3.40 s | before the orders, after saving, after loading |

In `src/` each of them is `DELAY_LOOP(counter, passes)` (`gato.h`), which is
that same empty loop. With `#define GATO_TIMED_DELAYS` uncommented in `gato.h`,
it calls `delay_loop(passes)` instead (in `toolbox/events.c`), which waits as
long as the loop takes on an 8 MHz ST, on the 200 Hz system timer `_hz200`
rather than the CPU, so that a faster machine keeps the game's timing. A tick
is 5 ms. Waiting for n ticks to go by, from wherever in a tick the call starts,
takes n − ½ ticks on average, so each call waits half a tick more, rounded to
whole ticks, and carries the difference (at most half a tick either way) into
the next one. The default build does not contain the function and is
byte-identical to the build without the macro.

`measure_delays.py` boots such a build, starts a new mission (its orders come
in Morse code) and logs `_hz200` at every call's entry and return. In one run
of 514 calls, the waits less the half tick the method adds were 10.20 ticks
for 6,000 passes (the loop: 10.19), 15.25 for 9,000 (15.28), 17.01 for 10,000
(16.98), 30.54 for 18,000 (30.56) and 678.5 for the one call of 400,000
(679.1).

`build_lc304_timed.sh` makes that build in `lc304-timed/`. It puts the
`#define` into the generated `lc304/HEADERS/GATO.H` instead of `src/gato.h`,
lowers `_MNEED` by the 150 bytes `delay_loop` adds so that `GATORSC.RSC` still
loads at $74472, and then builds `lc304/` again as it was. With
`GATO_BUILD=lc304-timed`, `difftest.py` runs that build instead of
`lc304/GATO.PRG`. The whole suite on it, on 7 November, matched in all 29
cases (`lc304-timed/suite.log`): the waits take a different number of
instructions, but the game's state after every pass is the same.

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
- resets the clock, `g_last_tick`, `radar_update`'s static `radar_last_tick`
  and `mission_tick`'s local `last_tick`, and sets `g_ship_dt` to 0 (a static
  has no symbol in `GATO.MAP`: the harness takes the rebuild's address from
  the `sub.l` that reads it in `radar_update`);
- sets TOS 1.04's XBIOS `Random` seed (`$0EB0`).

From then on, each `game_tick` dumps the seven blocks and the time-step
globals. Output goes to `lc304/difftest/`, and `lc304/difftest/suite.sh` runs
every case below; a case that matched keeps its last 15 lines in the log, one
that did not keeps all of its output:

```bash
HATARI_TURBO=1 sh reconstructed/lc304/difftest/suite.sh > reconstructed/lc304/difftest/suite.log
```

Each pass also dumps what the view window last drew (`view_distance`,
`view_bearing`, `view_object`, `view_count`), so the periscope's target list
and its sorting are compared too.

**Start-state edits:**
- `--set BLOCK+OFFSET:SIZE=VALUE` changes one field.
- `--near N` puts the sub N units east of a ship.
- `--scenario` places the sub using the terrain map and the start state:
  - `rescue`, `complete`, `resupply` and `minefield`, as below;
  - `approach`: 30 ft, with every ship at least `--near` units away (default
    26,000), heading for the nearest one;
  - `charges`: a destroyer about to pass over a quiet sub at 58 ft that it
    last heard at 45 ft;
  - `oxygen`: 50 ft, power off, 1,501 units of oxygen left;
  - `timeout`: 300 frames before the mission's time limit;
  - `land`: surfaced on the diesels, heading west onto the target island.

**Answering the game:** a modal alert or dialog stops the loop in both
programs on the same pass. Alerts are answered with Return. If Return doesn't
close it, the dialog's OK is clicked; that is how the loadout dialog closes.
Any other key would reach the game on a pass that differs between the two
programs. An earlier version also pressed space, and that alone caused a
divergence. Where Return can't answer, `--answers` gives the answers in
order: `ret`, or `X:Y` for a click. "Start a New Game?" needs a click on its
OK at (271,112), and the loadout dialog after it a click at (267,128).

**Menus, keys and clicks** (`--action save|load|reports|radio|mines|periscope|screens|settings|rapid|panel|ctrlkeys|mission`) can't land on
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
and screens, apart from the dial that shows real time, the radar scope (an
echo fades on a timer that counts raw frames) and the parked mouse
pointer. Every screen grab parks the pointer first: left where the last click
was, whether it is in screen memory depends on when each program last hid and
showed it.

A freeze only holds if nothing in the game resets the time scale:
- **A ship spotting the sub** switches Rapid Sub off and sets the time scale
  to 1. Detection is tried on every pass with a random number, and the two
  programs run different numbers of passes while frozen. So a sub that a
  ship could spot must not be frozen near it, which is why `approach` keeps
  every ship out of earshot during the action.
- **Special › Rapid Sub** sets the time scale to 11 − scale, so 11 while
  frozen. A one-shot breakpoint puts it back to 0 at the next pass's
  `game_tick`, before anything moves.
- **The radar sweep** turns with raw frames, and as it passes a ship it starts
  the ship's echo timer. The resync clears all nine timers.

A key or menu click can be lost while the game redraws the screen, in either
program. So every action checks that each step has taken and repeats it until
it has, or stops the case with an error:
- in memory, where the step changes something: the periscope keys, the
  Settings toggles and the level, the clicks on the control panel, the map,
  periscope and bridge keys, the mine tubes and doors, the saved level after
  a load, the tender's waypoint after Radio for help;
- on disk for File › Save, which must write `GAME1`;
- on the screen for a menu item that opens a report, page or dialog: every
  tenth line from 30 to 190 must change. The item is only chosen again while
  nothing has opened, so a retry cannot open it twice. After the Submarine
  and Ship Settings dialogs their settings must differ from before.

A Ctrl key is retried until its report's box is on the screen. The
game reads the Ctrl modifier only when it gets to the key, which can be more
than a pass later, and without Ctrl the letter is a game command (E and R set
the throttle, S plots the tender, L turns the periscope). So Ctrl stays down
until a one-shot breakpoint shows that `handle_ctrl_key` has run; a fixed 200
frames was too short about one run in five.

**New Mission** picks the mission from `TickCount` and places its ships with
`Random`, and the two programs reach the menu with different clocks. So
`--action mission` sets the clock and the XBIOS seed while the menu is down
(the game waits in the menu loop). The clock is set only a little ahead,
since the mission clock adds the ticks since the last pass: a large jump
expires the mission at once.

Results on 7 November 2026 (`lc304/difftest/suite.log`, the last of three
runs in a row): every case matched byte for byte in all three. In two of the
runs one step of the mines case took a second try (the bow doors key once,
tube 3 once), which the step's check caught and repeated. "Passes" is how many passes both programs dumped and were
compared; it differs by a few from run to run, since the harness counts them
every 250 frames and stops a little past `--passes` (cases where the sub is
lost or a dialog waits stop earlier). The suite ran with `HATARI_TURBO=1`
(`tools/hatari_check.py`), which keeps every Hatari at maximum speed
throughout: emulated time is the same, and the 29 cases take 40 to 47 minutes
instead of about two hours.

A case counts a stall, where an alert or a report waits for the player, after
1,000 frames without a new pass. With 500, a pass with a long animation (a
torpedo's plume, depth charges) could be taken for one, and the Return that
answers it is then a key event in a program that was not waiting: one more
`TickCount`, and the clocks one tick apart from the first pass on. That is
what the plume case did in turbo, and what an earlier run of depth charges at
level 9 did once. The plume case's first pass takes some 550 to 600 frames,
about two checks. Without turbo the run started at frame 3,351 and the second
check (3,917) already saw the next pass; in turbo it started at 3,380, 29
frames later, since the commands before the resync took a few more emulated
frames, and its checks at 3,663 and 3,946 both fell inside the long pass.

| Case | What ran | Passes | Result |
|---|---|---:|---|
| Cruise | battery, flank, rudder right; ships on their routes | 403 | identical |
| Detected | level 5, surfaced, 15,000 units from ship 1: gunfire hits, then rammed | 48 | identical |
| Hunted | the same, submerged at 90 ft | 279 | identical |
| Pressure | Rapid Sub, level 9, 320 ft: pressure damage with `Random` until the sub is lost | 15 | identical |
| Torpedoes | doors open, tubes 1 and 2 fired | 303 | identical |
| `--scenario rescue` | heading west onto a shoal of the target quadrant: "Rescue successful." | 246 | identical |
| `--scenario complete` | rescue done, crossing into quadrant 7: "Congratulations, mission complete" | 253 | identical |
| `--scenario resupply` | 90° off the tender's course, low on everything and damaged; loadout dialog | 252 | identical |
| `--action save` | File › Game 1 › Save: `GAME1`, 3,982 bytes | 123 | identical, file too |
| `--action load` | File › Game 2 › Load of a changed save: sub moved, fuel, torpedoes, radar damage, level | 126 | identical |
| `--action reports` | Radar, Exec, TargetBook, TimeLeft, Captain's Log, Growler's Flag, View Current, History | 124 | identical, 9 screens too |
| `--action radio` | Special › Radio for help: MAYDAY, then the tender's run at double speed | 403 | identical |
| `--action mines` | map screen, tubes 1–3 to mines, doors, tubes fired, Rapid Sub; ships run into the minefield and are sunk | 303 | identical |
| `--action periscope` | approaching a ship 26,000 units off: periscope lowered, raised, turned starboard, astern, port, ahead; sorted target list | 503 | identical, 6 screens too |
| `--action screens` | control room, periscope, map; grid and ship plots on the map | 404 | identical, 5 screens too |
| `--action settings` | Settings › Level 7, Night, Sound off, Submarine and Ships dialogs with options changed | 604 | identical, 5 screens too |
| `--action rapid` | Special › Rapid Sub at time scale 10, run until the battery is flat | 703 | identical, 2 screens too |
| `--scenario charges`, level 0 | a destroyer 3,000 units off attacks with depth charges; sub lost, new game | 403 | identical |
| `--scenario charges`, level 5 | the same at level 5 | 406 | identical |
| `--scenario charges`, level 9 | the same at level 9; the sub survives | 407 | identical |
| `--scenario oxygen` | submerged with power off, oxygen run out; sub lost, new game | 306 | identical |
| `--scenario timeout` | mission clock 5 minutes from the time limit | 303 | identical |
| `--scenario land` | full speed on diesels into an island: rescue, then run aground; sub lost, new game | 602 | identical |
| `--action panel` | helm: planes up and down, rudder left, centre, right; throttle 1 and 4; power off, diesels, battery; bow and stern doors; tubes 1 and 7 fired | 204 | identical, 4 screens too |
| `--action ctrlkeys` | Ctrl+S sound off and on, Ctrl+E Exec, Ctrl+R Radar, Ctrl+L level dialog | 154 | identical, 4 screens too |
| `--action mission` | Mission › New Mission (orders in Morse), View Current, TimeLeft, Extra Missions, About, Quit › Cancel | 303 | identical, 6 screens too |
| `--action mission`, level 8 | the same at level 8, where the orders go through `level_passthrough_stub` | 303 | identical, 6 screens too |
| `--start torp --scenario plume` | a ship at 127 hit points just ahead of torpedo 1: damaged, not sunk; its water plume in the periscope view | 302 | identical |
| `--scenario charges`, new game cancelled | sub lost to depth charges, "Start a New Game?" › Cancel: the game quits | 259 | identical up to the exit |

Every mission in `M`, on 7 November (`lc304/difftest/missions.sh`, log in
`lc304/difftest/missions.log`): at level 6 or more, New Mission picks one of
all 20 with `TickCount() % 20 + 1`, so `--action newmission --mission N` sets
the clock for mission N and checks that the header in `GameState` (+0x4BC) is
record N of `M`. All 20 matched byte for byte, 185 to 204 passes each,
including the three mine missions (1, 14, 16) with their loadout dialog; in
mission 15 a convoy ship finds the sub and attacks, and both programs answer
the same 7 alerts. Each case loads its ships, names them and runs the first
200 passes of their routes.

Two harness effects showed up on the way:
- The first run differed in mission 17. Its ship 1 starts on its first
  waypoint, and `next_waypoint` flips between 1 and 2 every pass until the
  ship moves. The action waited a number of frames after the orders, and the
  rebuild, being faster, ran one more frozen pass in them. Now the last key
  (the space that closes the orders, or the loadout OK) is pressed only once
  the resync breakpoint is armed, so the first pass of the new mission is the
  resync in both programs.
- The snapshot at the resync then differed in the ships' `x10` and `y10`. The
  menu click is handled by whichever of `game_tick`'s per-slot `handle_event`
  calls sees it, and the rest of that pass runs `ship_move` for the later
  slots, which recomputes `x10` and `y10` from the position (`M` holds stale
  values). The resync's pass recomputes all of them, so that comparison
  leaves them out (`ACTION_MASKS`).

Both programs call `TickCount` the same number of times per pass (42 in the
cruise), so they also take the same paths through the time-dependent code.

`--action rapid` used to match in only one run in three. The cause was the
harness, not the rebuild:
- Rapid Sub sets the time scale at once, and the harness froze time again only
  at the start of the next pass.
- In the meantime, the rest of that pass moved the sub at scale 11.
- How much of the pass was left depended on which of the pass's many
  `handle_event` calls saw the click, so the two programs reached the resync
  with the sub in slightly different places.

`act_rapid` now freezes time again on the instruction after the write, with a
breakpoint on the time scale itself. `TRACE_TICKS=1` found this: it logs the
caller of every `TickCount` in the first passes after the resync, so it shows
where two passes part.

The faults this found were all about memory layout, not the recovered logic:
- With the original's `_MNEED`, Special › History crashed the rebuild.
- With the first fix for that, Settings › Ships › OK crashed it.
- Submarine Settings stored other values, because an overflow in the
  original hit other locals.

See "Heap and stack" and "Submarine Settings and the order of locals".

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
|---|---:|---:|
| Game code (209 functions paired by name) | 85,774 bytes | 86,106 bytes (+0.4%) |
| Startup, C library and GEM bindings | 37,986 bytes | 25,036 bytes |
| Text segment | 123,760 bytes | 111,152 bytes |

56 functions have the same size in both, 71 are smaller in the rebuild and 82
are larger. `funcpairs.py` pairs them by the "Ghidra address" comment in front
of each function in `src/`, with the sizes from Ghidra's function list and from
`lc304/GATO.MAP`, and lists the largest differences (`--all` for every pair):

```bash
python3 reconstructed/funcpairs.py
```

A size difference alone does not say whether the logic differs. So
`funcpairs.py --calls` disassembles both programs (with capstone) and compares
which game functions each pair calls, and how often:

```bash
python3 reconstructed/funcpairs.py --calls
```

All 209 pairs call the same functions the same number of times. In 187 the
calls also come in the same order in the code. The other 22 were checked one
by one against `src/`: the two compilers lay out branches differently (the
original's puts an `else` arm before its `then` arm, orders switch cases
differently and places loop exits elsewhere), and the straight-line code
between branches makes its calls in the same order. `funcpairs.py` keeps that
list and names any other pair whose calls come in another order.
Most of the remaining differences in constants are the same comparison written
another way (`< 1401` against `<= 1400`) or addresses.

The check found three functions where the reconstruction had rewritten the
original's code in an equivalent way. They now have the original's structure:
- `init_toolbox` fills one `Rect` with `SetRect` and copies it into the screen
  port's `portRect` and `clipRect`; the reconstruction called `SetRect` twice.
- `track_menu_bar` keeps the last highlighted title and un-highlights it if
  there is one. It is reset after every `pull_down_menu`, so that never
  happens; Ghidra dropped the branch as unreachable and the reconstruction
  had a constant in place of the variable.
- `pull_down_menu` loops while `PtInRect` finds the mouse in the menu or its
  title, with `graf_mkstate` writing straight into the `Point`; the
  reconstruction had the eight comparisons written out.

### Coverage

With `--coverage NAME`, `difftest.py` also records which of the rebuild's
functions ran: before the program loads, it sets a one-shot breakpoint on
every function entry from `GATO.MAP` (also checking the entry's first word),
and whatever has gone at the end ran. `COVERAGE=1` gives every case of
`suite.sh` a name, and `coverage_report.py` adds them up into
`lc304/difftest/coverage.txt`:

```bash
COVERAGE=1 sh reconstructed/lc304/difftest/suite.sh > reconstructed/lc304/difftest/suite.log
python3 reconstructed/coverage_report.py > reconstructed/lc304/difftest/coverage.txt
```

(Hatari's own profiler starts afresh at every debugger command, and the
lock-step runs give many, so it cannot add up a whole case.)

The breakpoints are set only in the rebuild, which can change its timing. In
the coverage run, `--scenario complete` was one tick off at its last pass,
though it matched in both runs without `--coverage`. So the results above come
from a run without it, and a coverage run only answers what ran.

The 29 cases ran 201 of the rebuild's 214 game functions (85,602 of its
86,116 bytes). The 13 that never ran cannot run, since nothing in either
program calls them:
- the five `unused_empty_*` stubs;
- `read_mission_header` and `read_ship_slot`, since `load_mission` reads the
  mission file itself;
- `copy_mfdb_rects`, `Line`, `set_write_mode`, `set_line_width`, `swap16` and
  `draw_string_at_pen` in the toolbox.

Two cases exist only to reach the last two functions that can run:
- `--start torp --scenario plume` puts a ship at 127 hit points just ahead of
  the first running torpedo, 2,700 units in front of the surfaced sub. The hit
  damages it without sinking it, and a damaged ship's water plume in the
  periscope view is the only call of `InsetRect`.
- `--scenario charges --answers 367:112` cancels "Start a New Game?" after the
  sub is lost, and the game quits through `restore_palette`. Both programs
  match up to their exit.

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
at `show_text_page`+0x18).

`_MNEED` must also not move what comes after the program. AES loads
`GATORSC.RSC` into the memory that `Mshrink` gives back, so the resource
starts where the program's memory ends, and Settings › Ships depends on that
address. After OK, the dialog walks past the end of its tree into
`tree[-1]`, whose first word is the high word of the resource's own load
address, and from there reads the low word as an object number (see
BUGS.md, "Ship Settings › OK crashes the game on TOS 2.06"). In the original
under TOS 1.04 with 1 MB, the resource is at $74472: $4472 is positive and
nothing happens. With `_MNEED` at 303,300 (275,000 + 28,300, enough for the
original's 32,040 free bytes), the rebuild's resource was at $781A2; $81A2 is
negative, and OK was a bus error reading `$ffff0008`, back to the desktop.

So `src/globals.c` sets `_MNEED` to **287,608**, the value at which the
rebuild's memory ends at exactly the original's address (found by searching
both programs' memory for the resource's header; it moves whenever the
rebuild's program changes size): the resource and AES's tree pointers are at the same
addresses as in the original ($74472 and $7581E), and Settings › Ships › OK
works as it does there. That leaves 16,348 bytes free after start-up
(12,556 after History), with the same allocations as the 16,376 measured in
Hatari with an earlier build's 287,636. (The value moves with the code: moving the single-use
globals into their functions and dropping a duplicate label took it to
287,620, and the argument that `show_captains_log` now gets brought it
back to 287,608.)

The free top of the heap matters for a second reason. In both programs the
stack runs about 1,800 bytes past its 2,048-byte allowance, into that free
space: in Hatari, the stack pointer in the game sits about 3,800 bytes below
the stack's top.

### Submarine Settings and the order of locals

Submarine Settings › OK collects the selected buttons into `int selected[40]`,
walking past the end of its tree the same way. With all eight rows set it
collects 43, so three entries go past the array. In the original's stack
frame, the next words up are `last_obj`, a copy of the first child, and the
walk counter `i`: the overflow ends the walk, and the first 12 entries (all
the second loop reads, `cmpi.l #12`) hold the eight rows. Lattice 3.04 lays
out locals in declaration order, from −4(A6) down. With the decompiler's
order, the overflow hit `child` and `selected_count` instead; the walk went
another way, and Battery and Acceleration were never applied (Battery Slow
stayed Medium). `sub_settings_dialog` now declares its locals in the
original's frame order, from `x` at −2(A6) to `selected_count` at
−0xCA(A6), so the overflow hits the same variables.
