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
| Every type, function and global as C declarations | [gato.h](gato.h) |
| A shareable summary | [docs/gato-teardown.html](docs/gato-teardown.html) |
| The pictures, labelled | [decoded/gallery.html](decoded/gallery.html) (local only: it contains the game's art) |
| A manual | [manual/Gato_Manual_MS-DOS.pdf](manual/Gato_Manual_MS-DOS.pdf), for the PC version. No ST manual is freely available |

## What's in the folder

| Path | Contents |
|---|---|
| `Gato - WWII Submarine Simulator (1986)(Spectrum Holobyte).st` | The original disk image |
| `extracted/GATO/` | The 18 files from the disk's `GATO` folder; `extracted/*.txt` are the text ones as plain text |
| `images/` | The three NEOchrome screens as PNG |
| `screenshots/` | The running game in Hatari (TOS 1.04): main and map screens, every menu, the settings and loadout dialogs, a mission's orders |
| `decoded/` | Ship list and missions as CSV, every vector picture as SVG, mission route maps, the GEM resource listing (`gatorsc.txt`), the picture gallery |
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
| `tools/gato_save.py` | Show a save game, or change named fields into a new file |
| `tools/gato_mission.py` | List missions, export one as JSON, write an edited one into a copy of `M` |
| `tools/rsc_dump.py` | List every dialog object in `GATORSC.RSC` (the menus are built in code, not in the resource) |
| `tools/build_gallery.py` | Build `decoded/gallery.html` |
| `tools/build_page.py` | Build `docs/gato-teardown.html` from `docs/page.template.html` |
| `tools/hatari_check.py` | Boot the game in Hatari and check the editors and the documented bugs in the running program (needs a Hatari build with the MCP control socket and TOS 1.04; the paths are options) |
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

`gato_dump.py` writes `ships.csv`, `missions.csv` and `shapes/`; `build_gallery.py` needs `shapes/` and `images/`; `build_page.py` needs `missions.csv` and `maps/`. The Ghidra project and `gato.h` come from the scripts below.

### Ghidra

These talk to a running Ghidra with the GhidraMCP plugin (HTTP on port 8089, inline scripts enabled) and the `Gato` project open. Run them in this order to rebuild all names and types:

1. `tools/ghidra_labels.py`: names and comments for the game's functions (and its Mac Toolbox look-alike layer) and globals, plus hand-chosen local variable names.
2. `tools/ghidra_types.py`: structs and enums (GEM, Lattice C, game), names for the library code (AES/VDI bindings, Lattice C runtime), every prototype, the official GEMDOS/XBIOS call names, the call fixups that turn the arithmetic helpers into `*` `/` `%`, and the calling convention of the AES/VDI trap stubs.
3. `tools/ghidra_autolocals.py`: pattern-based names for the remaining locals (writes `tools/ghidra_locals.json`).
4. `tools/ghidra_decimal.py`: show screen coordinates, sizes, menu item numbers and the game's quantities (depths, distances, timers, scores, resource levels) in decimal in the decompiler.
5. `tools/ghidra_header.py`: export `gato.h`.

Ghidra loads the program's TEXT segment at 0x10000. The documents use offsets into TEXT, so add 0x10000 to find an address in Ghidra.

## Still open

- **Editor fields not tried in the game:** `tools/hatari_check.py` loads a save edited with `gato_save.py` (torpedoes, fuel, battery, heading, depth, propulsion) and missions rewritten with `gato_mission.py`, and checks them in the running game. The other fields are confirmed from the code only.
- **Bugs known only from the code:** the torpedo hit radius, the unsorted periscope view, ship names changing class, View Current, the periscope islands' 721/720 scales, `dcreat`, `SetFPos`, the key click and the CPU-speed delays have not been reproduced in the game. [BUGS.md](BUGS.md) marks the ones that have with **Seen in Hatari**.
- **Inferred details:** a few statements are marked *inferred* where the code or data suggests them but doesn't prove them: what the throttle's "A" stands for, the menu font width, the Battery lamp's offset, the origin of `island_chart_rects`, and how a grounded sub gets free.
