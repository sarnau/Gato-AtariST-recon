# Gato (Atari ST, 1986): a teardown

A full analysis of *Gato – WWII Submarine Simulator* by Spectrum HoloByte, Atari ST version by Digital Illusions (1986). It covers the disk image, the program, its data files and the game's rules. Every one of the program's 402 functions is named and typed in a Ghidra project.

The game itself is not reproduced here. These files describe how it works and contain tools to read and edit its data.

## Where to look

| Question | Read |
|---|---|
| What is on the disk, which compiler built it, how the program is organised | [ANALYSIS.md](ANALYSIS.md) |
| The layout of every data file and save game, byte by byte | [FORMATS.md](FORMATS.md) |
| How the game plays: map, missions, detection, combat, damage, resupply | [MECHANICS.md](MECHANICS.md) |
| Every menu item and key | [CONTROLS.md](CONTROLS.md) |
| Every window and control on screen, with its coordinates and the code that draws it | [SCREEN.md](SCREEN.md) |
| Every bug found in the program and its data | [BUGS.md](BUGS.md) |
| How to play well, from the rules in the code | [STRATEGY.md](STRATEGY.md) |
| Each of the 20 missions: orders, goal, a map of the routes and islands, and how to win it | [missions/README.md](missions/README.md) |
| How to play the ST version, as a player's manual | [MANUAL.md](MANUAL.md) |
| Where the PC manual is wrong for the ST version | [PC_MANUAL.md](PC_MANUAL.md) |
| Every type, function and global as C declarations | [reconstructed/src/gato.h](reconstructed/src/gato.h) |
| A shareable summary | [docs/gato-teardown.html](docs/gato-teardown.html) |
| The pictures, labelled | [decoded/gallery.html](decoded/gallery.html) (local only: it contains the game's art) |
| A manual | [manual/Gato_Manual_MS-DOS.pdf](manual/Gato_Manual_MS-DOS.pdf), for the PC version. No ST manual is freely available |

## What's in the folder

| Path | Contents |
|---|---|
| `Gato - WWII Submarine Simulator (1986)(Spectrum Holobyte).st` | The original disk image |
| `extracted/GATO/` | The 18 files from the disk's `GATO` folder; `extracted/*.txt` are the text ones as plain text |
| `images/` | The three NEOchrome screens as PNG |
| `screenshots/` | The running game in Hatari (TOS 1.04): main and map screens, every menu, the settings and loadout dialogs, a mission's orders, and a mission played through: a torpedo hit, the ships-sunk alert, mission complete, Growler's Flag and the Captain's Log; a rescue, the mine-control panel and mines laid in a Mine mission, a resupply's loadout dialog, the time limit expiring and oxygen running out |
| `decoded/` | Ship list and missions as CSV, every vector picture as SVG, mission route maps, the GEM resource listing (`gatorsc.txt`), the picture gallery, the terrain map laid over the map screen |
| `Gato.gpr`, `Gato.rep/` | The Ghidra project with `GATO.PRG` fully named and typed |
| `lattice304/`, `build/` | Lattice C 3.04 and the Hatari work folder used to identify the compiler |
| `tools/` | The scripts below |

## Tools

All are Python 3 with no extra packages (except the shell script `lcrun.sh`), run from this folder.

| Script | Does |
|---|---|
| `tools/fat.py` | List or extract a FAT12 disk image |
| `tools/neo.py` | NEOchrome pictures to PNG |
| `tools/gato_dump.py` | Ship list and missions to CSV, vector pictures to SVG, save-game summaries |
| `tools/gato_maps.py` | Every mission's enemy routes on the quadrant grid, as SVG |
| `tools/gato_mission_docs.py` | The mission pages in `missions/`: a Markdown page and a map with islands and shallows for each |
| `tools/moof_extract.py` | Reads an Applesauce `.moof` image of a 400K Macintosh disk: sectors, then the MFS files with both forks (used for the Mac version in [formats/other-versions.md](formats/other-versions.md)) |
| `tools/mac_artwork.py` | Renders the Mac version's PICT and ICON resources and its startup screen as PNGs, with a gallery page, in `other-versions/mac/artwork/` |
| `tools/dos_graphics.py` | Draws the MS-DOS version's `DRAW`-string pictures and its ten missions on the map, in `other-versions/dos/artwork/` |
| `tools/mac_code.py` | Disassembles the Mac version's `CODE` resources with Capstone, naming Toolbox traps and jump-table calls |
| `tools/a2_extract.py` | Lists and extracts the files of the Apple II version's Apple Pascal disk |
| `tools/c64_basic.py`, `c64_6502.py`, `c64_pcode.py`, `c64_speech.py`, `c64_gfx.py` | The C64 version: BASIC lister, 6502 disassembler, compiled-BASIC lister, speech to WAV, pictures to PNG |
| `tools/gato_save.py` | Show a save game, or change named fields into a new file |
| `tools/gato_mission.py` | List missions, export one as JSON, write an edited one into a copy of `M` |
| `tools/rsc_dump.py` | List every dialog object in `GATORSC.RSC` (the menus are built in code, not in the resource) |
| `tools/build_gallery.py` | Build `decoded/gallery.html` |
| `tools/build_page.py` | Build `docs/gato-teardown.html` from `docs/page.template.html` |
| `tools/hatari_play.py` | Play-throughs and measurements in Hatari, each with PASS/FAIL lines: a Rescue and a Mine mission, gunfire and depth charges, torpedo damage and gunfire range by level, the shoal-steering bug, the detection scores against their formulas, save/load, resupply, Radio for help, a time limit and oxygen running out, and the speed under Rapid Sub. It boots one emulator, saves its state (Hatari's `statesave`, as the Hatari MCP server's `save_state` does) and restores it for each experiment, all in turbo with `--frameskips 8` (the host draws one frame in nine, about three times faster, and the ST sees no difference); `--jobs N` runs N emulators at once (same requirements as `hatari_check.py`, which runs them with `--play`) |
| `tools/terrain_overlay.py` | Lay the hidden terrain map from `P.1` over the map-screen screenshot, write `decoded/terrain-overlay.png` and print how the two agree |
| `tools/hatari_check.py` | Boot the game in Hatari and check the editors, the documented bugs and the game-loop timing in the running program (needs a Hatari build with the MCP control socket and TOS 1.04; the paths are options) |
| `tools/lcrun.sh` | Run an Atari compiler under Hatari (compiler fingerprinting); the Hatari, config and TOS paths are hard-coded |

For example:

```bash
python3 tools/gato_save.py extracted/GATO/GAME4
python3 tools/gato_mission.py extracted/GATO/M --mission 6 --export m6.json
```

### Rebuilding from the disk image

Every generated file in the folder comes from the disk image with these commands, run from this folder in this order. Each one reproduces the committed files byte for byte. Only `extracted/*.txt` was written by hand.

```bash
python3 tools/fat.py "Gato - WWII Submarine Simulator (1986)(Spectrum Holobyte).st" extracted
```

```bash
python3 tools/neo.py images extracted/GATO/T.0 extracted/GATO/1.1 extracted/GATO/P.1
```

```bash
python3 tools/gato_dump.py extracted/GATO decoded
```

```bash
python3 tools/gato_maps.py extracted/GATO decoded/maps
python3 tools/gato_mission_docs.py extracted/GATO missions
```

```bash
python3 tools/rsc_dump.py extracted/GATO/GATORSC.RSC > decoded/gatorsc.txt
```

```bash
python3 tools/build_gallery.py
```

```bash
python3 tools/build_page.py
```

```bash
python3 tools/terrain_overlay.py
```

`gato_dump.py` writes `ships.csv`, `missions.csv` and `shapes/`; `build_gallery.py` needs `shapes/` and `images/`; `build_page.py` needs `missions.csv` and `maps/`; `terrain_overlay.py` also reads `screenshots/map-screen.png`, which comes from Hatari, not the disk. The Ghidra project and `reconstructed/src/gato.h` come from the scripts below.

### Ghidra

These talk to a running Ghidra with the GhidraMCP plugin (HTTP on port 8089, inline scripts enabled) and the `Gato` project open. Run them in this order to rebuild all names and types:

1. `tools/ghidra_labels.py`: names and comments for the game's functions (and its Mac Toolbox look-alike layer) and globals, plus hand-chosen local variable names.
2. `tools/ghidra_types.py`: structs and enums (GEM, Lattice C, game), names for the library code (AES/VDI bindings, Lattice C runtime), every prototype, the official GEMDOS/XBIOS call names, the call fixups that turn the arithmetic helpers into `*` `/` `%`, and the calling convention of the AES/VDI trap stubs.
3. `tools/ghidra_autolocals.py`: pattern-based names for the remaining locals (writes `tools/ghidra_locals.json`).
4. `tools/ghidra_decimal.py`: show screen coordinates, sizes, menu item numbers and the game's quantities (depths, distances, timers, scores, resource levels) in decimal in the decompiler.
5. `tools/ghidra_header.py`: export `reconstructed/src/gato.h`.

Ghidra loads the program's TEXT segment at 0x10000. The documents use offsets into TEXT, so add 0x10000 to find an address in Ghidra.

## Still open

- **Editor fields not tried in the game:** `tools/hatari_check.py` loads a save edited with `gato_save.py` (torpedoes, fuel, battery, heading, depth, propulsion) and missions rewritten with `gato_mission.py`, and checks them in the running game. The other fields are confirmed from the code only.
- **Bugs known only from the code:** `dcreat` and `SetFPos` can't be reached by the game, the Captain's Log counter depends on stack leftovers, and the nine-port overrun has no visible effect. Every other bug in [BUGS.md](BUGS.md) is marked **Seen in Hatari** or **Measured in Hatari**.
- **Played in Hatari:** one mission of each kind (Destroy, Rescue, Mine), gunfire and depth charges, detection, save/load, resupply, Special › Radio for help, a time limit running out and oxygen running out (`hatari_check.py`, `hatari_play.py`; `hatari_check.py --play --jobs 4` runs all 35 checks in about 4 minutes). Torpedo damage and the gunfire range were measured at levels 0–9.
- **Inferred details:** two statements remain *inferred*. The throttle's "A" is most likely "All ahead flank" (the Atari 8-bit manual lists that order first, and F is Full), but no manual says so. Whether `island_chart_rects` is the Mac version's map would need a Mac copy of Gato, which isn't online; the 8-bit manual's chart has the ST's island quadrants but is too schematic to tell. SCREEN.md also infers how TOS's `vro_cpyfm` places the Battery lamp.
- **Timing on other machines:** the real-time figures in [MECHANICS.md](MECHANICS.md#timing) were measured on an emulated 8 MHz ST at 60 Hz (TOS 1.04) and 50 Hz (TOS 2.06 UK). An accelerated ST would give other numbers. The whole check suite also passes at 50 Hz under TOS 2.06 UK, except that Ship Settings › OK crashes the game there ([BUGS.md](BUGS.md#ship-settings--ok-crashes-the-game-on-tos-206)), so `hatari_check.py` skips that step on TOS 2.x.
- **Ghidra rebuild:** `ghidra_labels.py` and `ghidra_types.py` print "NO FUNCTION" / "prototype failed" for the five `unused_empty_*` stubs (0x19F6, 0x2266, 0x226E, 0x2276, 0x227E), which are not defined as functions in the project. That is harmless: they are empty and never called.
- **Addresses in Hatari:** the program and its GameState load at different addresses under each TOS (text at $12596 and GameState at $734C6 with TOS 1.04 US; $18872 and $797A2 with TOS 2.06 UK). The scripts find both at run time, from the basepage and from the GameState's two 50,000 warning levels.
- **Hatari MCP:** the Hatari MCP server (`/Users/sarnau/Downloads/Hatari/hatari-mcp`) is registered for this folder (`claude mcp add hatari …`), so a Claude Code session here can drive the emulator directly. The scripts use the same socket and its `statesave`/`stateload`.
