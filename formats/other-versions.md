# The ST's formats in the other versions of Gato

[All file formats](../FORMATS.md)

Gato came out for MS-DOS and the Macintosh in 1984, the Apple II and Commodore 64 in 1985, the Atari ST in 1986 and the Atari 8-bit computers (on cartridge) in 1987. This page compares the ST's own file formats with the MS-DOS, Macintosh, Apple II, Commodore 64 and Atari 8-bit versions.

**In short:** the ST version is a port of the Macintosh version, data files included. The Mac's `Ship List` is byte for byte the ST's `SHIPLIST`, its `Mission File` holds the ST's 20 missions among 30 in the same 2,200-byte records, and its saved games have the same game-state structure. The MS-DOS original, a compiled BASIC program, keeps the same world (the 89 ships and 12 islands) in text files and BASIC `DRAW` strings, in units ten times smaller and with Y running north. The Apple II version (Apple Pascal) takes its data from the DOS version, not the Mac: the same 89 ships and the DOS missions, in the ST's units and orientation. The Atari 8-bit cartridge carries the same ship list. The Commodore 64 version is a different game: 3 islands, nameless ships, 8 missions of its own and digitised speech. In the code, the ST program is a line-by-line port of the Mac's game logic; some of the ST's bugs were already in the Mac, others are the ST's own ([below](#the-program-macintosh-code-against-st-code)).

## The copies examined

All from the Internet Archive; they are copies of the commercial game, kept in `other-versions/`.

| Version | Item | File | Contents |
|---|---|---|---|
| MS-DOS | `msdos_GATO_1984` | `GATO_1984.zip`, 132,750 bytes | the files of a `GATO` folder, dated 1996 by the archiver; `Gato.txt` is a French key reference |
| Macintosh v1.3 | `moofaday_GATO` | `GATO v1.3 (moof-a-day collection).zip`, 459,248 bytes | an Applesauce flux image (`.moof`) of a 400K MFS disk named `Gato1.3` |
| Commodore 64 | `Gato_1985_Spectrum_Holobyte_cr_TAN` | `Gato_1985_Spectrum_Holobyte_cr_TAN.d64`, 174,848 bytes | a cracked copy |
| Apple II v1.2 | `GATO_v12_4amCrack` | `00playable.dsk`, 143,360 bytes | a cracked copy (4am): an Apple Pascal 1.2 disk named `GATO`, 43 files |
| Atari 8-bit | `a8b_cart_Gato_1987_Atari_US` | `Gato_1987_Atari_US.rom`, 131,088 bytes | the 128 KB cartridge with a 16-byte header |

[`tools/moof_extract.py`](../tools/moof_extract.py) decodes the Mac disk: GCR sectors from the bit stream (all 800 blocks read; track 79 was never written), then the MFS directory and both forks of each file. It writes `disk.img` and the files to `other-versions/mac/extracted/`.

## What each version holds

| Version | Program | Data files |
|---|---|---|
| Atari ST | `GATO.PRG`, C (Lattice) | `M`, `SHIPLIST`, `GAME0`–`5`, `SHIPS.GEP`, `C1.GEX`, `C2.GEX`, `T.0`, `1.1`, `P.1`, `GATORSC.RSC`, `H` |
| Macintosh | the application, written in Consulair Mac C (About box), named `Finder` so that the disk boots straight into it: 17 `CODE` resources (the jump table, 15 code segments, 286 bytes of data) and 118 `PICT`, 26 `DLOG`, 8 `MENU` resources | `Mission File` (66,000), `Ship List` (3,382), `Game0`–`Game5` (3,996 each), `StartupScreen` (21,888) |
| MS-DOS | `Gato.exe` and `Gato1.exe`, compiled IBM BASIC (the runtime's "RETURN without GOSUB" and "Out of DATA" messages are in it); `DEMO.EXE`, `History.exe` | `ORDXX1`–`20`, `COURXX1`–`20`, `LOG`, `Log1`, `MXP`, `OBX1`, `OBX3`–`OBX8`, `History`, `DEMORD` |
| Apple II | `SYSTEM.STARTUP`, Apple Pascal p-code ("v 032685"), with units in `SYSTEM.LIBRARY` | `SHIPNAME.DATA`, `SHIPTON.DATA`, `ORD0`–`9.DATA`, `COUR0`–`9.DATA`, `ALLCOUR.DATA`, `LOG1`–`4.DATA`, `SHIP0`–`5.DATA`, `INTRO.DATA`, `MISC.DATA`, `QUAD.DATA`, `HISTORY.TEXT`, `GATO.CHARSET` |
| Commodore 64 | `MSNS`, Commodore BASIC, writes the mission; `DP6`, BASIC compiled to P-code ("BASIC 64 V1.03"), is the game | `LOG` (submarine name, missions completed, ships sunk, tonnage: `GATO`, 1, 3, 8648); `SP1`–`SP8`, digitised speech; pictures `T`, `SCREEN5` |
| Atari 8-bit | one cartridge image | everything is in the ROM |

## SHIPLIST: the ship roster

| Version | Where | Layout | Against the ST |
|---|---|---|---|
| Macintosh | `Ship List` | 89 × 38 bytes | **identical**, byte for byte, junk included: the ST file is the Mac's |
| MS-DOS | `LOG` (2,944 bytes) | 92 records of 32 bytes: s16 flag (1 free, 0 sunk), 15-character name padded with spaces, **little-endian** u16 tonnage, 3 spaces, the date sunk as the text `MM-DD-YYYY` (`01-01-1980` when not sunk). The last three records are not ships | the same 89 names in the same order; tonnages equal except *Shinko Maru*, 6,480 t against the ST's 6,840 |
| Atari 8-bit | ROM 0xE55C and 0xE8C6 | the names as one list ended by ATASCII EOL (0x9B), then 89 little-endian u16 tonnages | the same 89 names in the same order (*Shikinami* cut to `Shikinam`); *Shinko Maru* 6,480 t as on DOS, and *Fujikawa Maru* 5,938 t against 6,938 on the ST and DOS |
| Apple II | `SHIPNAME.DATA`, `SHIPTON.DATA` | 89 records of 82 bytes (a Pascal string, then junk); 89 little-endian u16 tonnages | the same 89 names in the same order, none cut short; the same tonnages as DOS, so *Shinko Maru* 6,480 t |
| Commodore 64 | none | the ships have no names or classes; a sunk ship adds a random 1,000–3,999 t | – |

The ST's *Shinko Maru* tonnage, two digits swapped against DOS, the Apple II and the Atari 8-bit, comes from the Mac's file.

On the ST the date sunk lives in the saved game's name-used table, as the number MMDD; on DOS it is part of the roster file `LOG` itself, with the year (`Log1` is a second copy with more ships sunk).

## M: the missions

**Macintosh.** `Mission File` is 30 records of 2,200 bytes in exactly the layout of `M`: 264-byte header, 8 ship slots of 242 bytes. The ST's 20 missions are the Mac's 1–10 and 21–30, in that order. Leaving out spaces (the Mac pads its orders with spaces to place its line breaks), the records match apart from these changes:

| ST | Mac | Change on the ST |
|---:|---:|---|
| 4 | 4 | orders: a space added in "ENEMYATTACK" |
| 7 | 7 | ships required 5 → 4 |
| 8 | 8 | category Rescue → **Destroy**, although the orders still ask to rescue survivors; orders: "USS SUBMARINE" → "US SUBMARINE", a space added in "ANYSURVIVORS" |
| 9 | 9 | ships required 8 → 4 |
| 10 | 10 | ships required 7 → 4 |
| 13 | 23 | orders: a space added in "OR14"; "ALLIED QUADRANT" → "ALLIED QUADRANTS" |
| 16 | 26 | orders: "UNDER CONSTRUCTION ISLAND QUADRANT 9" → "UNDER CONSTRUCTIONON ISLAND IN QUADRANT 9"; "OFF OF EAST COAST" → "OFF EAST COAST" |
| 17 | 27 | orders: the Mac's "LEAVING FORM" corrected to "FROM"; a space added in "BETWEENQUADRANTS" |
| 18 | 28 | orders: "DAMAGED" misspelt "DAMAGRF" |
| 19 | 29 | ships required 8 → 7 |
| 20 | 30 | ships required 5 → 2 |
| 6 | 6 | one junk byte in an unused waypoint entry (ship 4's `waypoint_y[0]`) |

The Mac pads its orders with spaces so that its lines break between words, and in places runs two words together where a line break falls; the ST, which wraps the text differently, mostly puts those spaces back.

Every route, class, quadrant and time byte is the Mac's. The ST's missions are therefore easier than the Mac's (five need fewer ships), and the Mac's records 11–20 were left out. Those ten are not built-in missions but the player's slots for the Mac's Mission Creator (Mission › Mission 1–10 edits them, Play my mission… plays them, and Radio new can pick them too). The disk ships with ten missions in them: a second rescue in quadrant 10, a rescue in quadrant 18 and variants of several Destroy missions ([the editor](../other-versions/mac/editor-and-protection.md)). They have pages of their own in [missions/](../missions/README.md#the-macintosh-versions-other-ten-missions). One of them, Mac mission 11, could hardly have been kept: its eighth ship was never drawn in the Ship Editor, so it keeps a waypoint count of 0 and junk for waypoint 1 and starts far off the map, yet the mission requires all 8 ships sunk. All 30 records were made with that editor: every route point is on its grid of 909 map units.

**MS-DOS.** Ten missions, each in two text files with CR LF lines and a closing ^Z; `ORDXX11`–`20` and `COURXX11`–`20` are copies of 1–10.
- `ORDXXn`: the orders as a teletype page ("SECRET / TO: GROWLER / FROM: COMSUBPAC / …").
- `COURXXn`: an ASCII table of 25 rows by 7 columns. Column 0 is the sub tender, columns 1–6 the six enemy ships. Each route has up to 8 waypoints: rows 1–2 and 3–4 are the X and Y of the first two, and rows 0, 5, 8, 11, 14, 17, 20 and 23 each hold a speed per ship (in knots, "8 KNOTS" in the orders; some have a decimal point) followed by the X and Y rows of the next waypoint; 0, 0 marks an unused one. Row 24 holds three numbers of unknown meaning. The files give no ship classes. The coordinates are the ST's **divided by 10** (they run to about 25,000) with **Y running north**: converted, mission 1's convoy leaves the island in quadrant 5 heading north towards quadrants 13, 14 and 19, as its orders say, and the tender circles the allied corner.

The DOS missions are not the ST's: different orders and routes (a freighter with "advanced SJ radar", *Flasher*'s convoy report, a spotter in quadrant 18). A few phrases ("SJ RADAR", "AIRSTRIP") return in the Mac's rewritten missions.

## The map

The DOS `MXP` has one line per quadrant, 20 lines of six numbers: −1 −1 … for a quadrant without an island, otherwise X, Y, two sizes and two more numbers for its island. The 12 islands are in quadrants 2, 4, 5, 6, 9, 10, 11, 13, 14, 16, 18 and 19, the ST's 12. Multiplied by 10 and with Y turned over (ST Y = 200,000 − 10 × DOS Y), each DOS island lands on the ST island of the same quadrant, mostly within a few thousand map units (quadrant 2: DOS (75,000, 175,000), ST terrain centre (72,053, 177,428)).

That explains two things in the ST code:
- **Map units ÷ 10.** The ST's distance and course code works in map units ÷ 10 (`x10`, `y10`, ranges such as 200, 2,000 and 5,000): those are the DOS version's units.
- **The quadrant formula.** The ST numbers quadrants (3 − ⌊Y ÷ 50,000⌋) × 5 + ⌊X ÷ 50,000⌋ + 1, quadrant 1 in the south-west, because Y runs south on the Mac and the ST while the numbering, from DOS, starts at the bottom.

The Mac draws the islands as `PICT` resources named `Q2` … `Q19` (chart) and `Day Island 2` … `Day Island 19` (skyline), the same quadrants. On the ST the terrain is the colour of the map picture `P.1`.

## GAME0–GAME5: saved games

The Mac's `Game0`–`Game5` are 3,996 bytes, 14 more than the ST's, with the same seven blocks in the same order:

| Block | ST offset, size | Mac offset, size |
|---|---|---|
| Game state | 0x000, 3,658 | 0x000, 3,658: the same structure; the Mac files decode with the ST's layout (sub position, mission header at 0x4BC with its orders, tender in slot 0, enemy slots with class, name index and hit points) |
| Status, condition | 0xE4A, 52 + 40 | 0xE4A, the same |
| Submarine settings | 0xEA6, 11 | 0xEA6, 11 |
| Ship settings | 0xEB1, 17 | 0xEB1, 17 |
| — | | 0xEC2, **1 pad byte** (the name table starts at an even offset) |
| Name-used table | 0xEC2, 178 | 0xEC3, 178 |
| Mission progress | 0xF74, 26 | 0xF75, **39**: the ST's 26 bytes, then 13 bytes that are the same in all six saves (`00 00 85 97 93 A0 52 7A 9B 9E 9E 00 00`) |

What differs in the content:
- **The tanker bytes.** In all six Mac saves the Ship Settings hold Battle Speed 15 and hull hardness 2 (1 in one save) for tankers. In all six ST saves both are 0. So the ST's tankers take more damage per hit (hull hardness 0, [MECHANICS.md](../MECHANICS.md#hits)) and report a battle speed of 0 because of the ST's own data, not because of anything the Mac shipped.
- **Screen records.** The dials, gauges and button Rects inside the game state hold the Mac's coordinates (a 512 × 342 screen) in the Mac files and the ST's in the ST files; `GAME0` differs in 1,750 bytes of its game state, nearly all in those records and in the stale memory between fields.
- **The start.** The Mac's `Game0` puts the sub at (75,000, 155,000), quadrant 2; the ST's at (91,500, 114,000), quadrant 7.

DOS has no saved-game file in this copy; its `LOG` keeps the sinkings.

## Pictures

| ST file | Mac | MS-DOS |
|---|---|---|
| `SHIPS.GEP`, 66 GEM metafile pictures: 7 views for each of 6 classes, mirrored to 12; 12 island skylines; 12 islands from above | `PICT` 2000–2511: 12 views for each class (PT boat, destroyer, freighter, troop carrier, tanker, tender, one per 30°), `PICT` 402–419 and 502–519 for the islands | `OBX1`, `OBX3`–`OBX8`: 16 GW-BASIC `DRAW` strings each (`C0BL24E10F3NG7…`), one object seen from 16 directions 22.5° apart; `OBX1` is an island skyline, `OBX3`–`OBX8` six ships |
| `C1.GEX` (cracked dial), `C2.GEX` (cracked periscope view) | `PICT` 1112 `pericrack`, and probably the unnamed 1111 (109 × 105) | – |
| `T.0` title, NEOchrome | `PICT` 20–22 (Spectrum HoloByte, Presents…, Gato) and `StartupScreen`, a raw 512 × 342 one-bit screen (21,888 bytes) | – |
| `1.1` control room, `P.1` map and mine panel, NEOchrome | `PICT` 1–7 (radar, damage window, periscope frames, instruments), 32 `that old mine window`, 91–99 (throttle, periscope buttons) | – |

All the Mac's pictures, icons and its startup screen are rendered in [other-versions/mac/artwork/](../other-versions/mac/artwork/README.md) by [`tools/mac_artwork.py`](../tools/mac_artwork.py).

The DOS pictures and the ten DOS missions on the shared map are in [other-versions/dos/artwork/](../other-versions/dos/artwork/README.md), drawn by [`tools/dos_graphics.py`](../tools/dos_graphics.py).

The ST's metafiles are little-endian, like a PC GEM file, but the DOS version itself draws with BASIC `DRAW` strings; the pictures follow the Mac's set (same classes, islands and cracks), reduced to 7 views per class.

## The other files

- **`GATORSC.RSC`.** The Mac has its dialogs as `DLOG`/`DITL` resources (26) and its menus as `MENU` resources (8); the ST keeps the dialogs in a GEM resource file and builds its menu bar in code.
- **`H`.** The DOS `History` (4,083 bytes, 94 lines) is the same text before an edit: the ST's (3,787 bytes, 89 lines) is shorter, drops a remark that the game allows only four forward tubes, and changes punctuation and units ("ft" for "ft."). No history file is on the Mac disk.

## The program: Macintosh code against ST code

[other-versions/mac/code-comparison.md](../other-versions/mac/code-comparison.md) maps about 100 routines of the Mac application's 68000 code onto the ST's functions, with [`tools/mac_code.py`](../tools/mac_code.py) (a Capstone-based disassembler that names the Toolbox traps and resolves the jump table). `ship_move`, `resolve_ship_contacts`, `sub_update`, `sub_power`, `assign_ship_name`, `tender_resupply` and many others have the same statements in the same order, with the same constants and structure offsets.

The Mac's mission editor and its copy protection, which the ST doesn't have, are described in [other-versions/mac/editor-and-protection.md](../other-versions/mac/editor-and-protection.md).

| ST behaviour ([BUGS.md](../BUGS.md)) | In the Mac code |
|---|---|
| Torpedo hit radius reads the course of `ships[tube]` | **the same** (CODE1 0x4DEE–0x4E3E) |
| Resupply heading check mixes degrees and hundredths | **the same** |
| Ship zigzag, time step capped at 20, free reversing on the battery, oxygen stopping at exactly 0, the name pools changing a ship's class, the loadout forgetting mines in the tubes, the shoal-steering island table | **the same** |
| Turn Rate in Ship Settings is never read | **the same** |
| Ship Settings: the Tanker row writes the PT boat byte; Cancel clears every Aggressive box | not there: the Mac dialog has one set of controls and a class selector, works on a copy, and only OK writes it back |
| Submarine Settings: Turn Rate Medium and Fast swapped | not there: every row stores item mod 3 + 1 |
| The periscope list is never sorted (the swap is a bare `rts`) | not there: a working swap routine |
| The square root is often one short | not there: a correct assembly routine |
| Delays depend on the CPU | not there: the Mac waits on `TickCount` |
| Captain's Log dates, three map scales, dialogs not showing the settings | not there |

The Mac also does things the ST doesn't: Battle Speed sets the speed of every ship at sea when the dialog is closed with OK, torpedoes stop on land (with a sign slip in the test), and it has a mission and route editor (`DLOG` 5010 and 5710) that writes `Mission File`. `CODE` 2 is a copy protection: it reads the original disk's specially written track 79 straight from the floppy hardware, and a failed check later freezes the game ([editor-and-protection.md](../other-versions/mac/editor-and-protection.md)). Its collision rules use other distances and depths.

## Apple II

[other-versions/apple2/NOTES.md](../other-versions/apple2/NOTES.md) describes the disk, read with [`tools/a2_extract.py`](../tools/a2_extract.py). It is an Apple Pascal 1.2 disk; the game is Pascal p-code dated 26 March 1985, with its graphics unit's declarations still readable in `SYSTEM.LIBRARY`.
- **Data from DOS.** The ship list, the tonnages (*Shinko Maru* 6,480 t) and the 10 missions are the DOS version's: Apple missions 1–9 are DOS 1–9 and Apple 0 is DOS 10, with small edits to the orders ("AIRSHIP" for "AIRSTRIP") and to a few start points. Each `COURn.DATA` holds X, Y and speed as 16-bit arrays, 8 waypoints for each of 6 ships (DOS has 7 columns). `ALLCOUR.DATA` gives the ship classes the DOS files lack.
- **The ST's units.** Every Apple waypoint has Y = 20,000 − the DOS Y, X unchanged: a 25,000 × 20,000 world with Y running south, exactly the ST's map ÷ 10 (its `x10`, `y10`). So the turn of the Y axis is already in the Apple II version.
- **No saved games.** `LOG1`–`LOG4.DATA` are captain's logs, one per player number. Pictures are compiled `DRAW` commands (`SHIP0`–`5.DATA`, one per class); `HISTORY.TEXT` is the DOS history text.

## Commodore 64

[other-versions/c64/NOTES.md](../other-versions/c64/NOTES.md) describes the disk, with tools for its BASIC, 6502 code, compiled BASIC, speech and graphics (`tools/c64_*.py`). It is a separate game sharing only the theme:
- **Missions** are written into the BASIC program `MSNS`: 8 variants of 2 types (a convoy of 3 supply ships; 2 stopped ships at a destination: a downed pilot, commandos for "South Island", supplies for "East Island"). `MSNS` passes the mission to the game in a byte block at `$CC00`.
- **The world** is 10,000 × 10,000 with Y running north, drawn on a 5 × 4 chart without quadrant numbers, with 3 islands. Ships have no names or classes.
- **Speech:** `SP1`–`SP8` are 1-bit digitised speech, 4 phrases each, played through the SID at about 10.5 kHz; rendered to WAV in `other-versions/c64/speech/`.

