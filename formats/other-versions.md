# The ST's formats in the other versions of Gato

[All file formats](../FORMATS.md)

Gato came out for MS-DOS and the Macintosh in 1984, the Apple II and Commodore 64 in 1985, the Atari ST in 1986 and the Atari 8-bit computers (on cartridge) in 1987. This page compares the ST's own file formats with the MS-DOS, Macintosh, Commodore 64 and Atari 8-bit versions. The Apple II version was not examined.

**In short:** the ST version is a port of the Macintosh version, data files included. The Mac's `Ship List` is byte for byte the ST's `SHIPLIST`, its `Mission File` holds the ST's 20 missions among 30 in the same 2,200-byte records, and its saved games have the same game-state structure. The MS-DOS original, a compiled BASIC program, keeps the same world (the 89 ships and 12 islands) in text files and BASIC `DRAW` strings, in units ten times smaller and with Y running north. The Atari 8-bit cartridge carries the same ship list; the C64 version keeps its data inside its own programs.

## The copies examined

All from the Internet Archive; they are copies of the commercial game, kept in `other-versions/`.

| Version | Item | File | Contents |
|---|---|---|---|
| MS-DOS | `msdos_GATO_1984` | `GATO_1984.zip`, 132,750 bytes | the files of a `GATO` folder, dated 1996 by the archiver; `Gato.txt` is a French key reference |
| Macintosh v1.3 | `moofaday_GATO` | `GATO v1.3 (moof-a-day collection).zip`, 459,248 bytes | an Applesauce flux image (`.moof`) of a 400K MFS disk named `Gato1.3` |
| Commodore 64 | `Gato_1985_Spectrum_Holobyte_cr_TAN` | `Gato_1985_Spectrum_Holobyte_cr_TAN.d64`, 174,848 bytes | a cracked copy |
| Atari 8-bit | `a8b_cart_Gato_1987_Atari_US` | `Gato_1987_Atari_US.rom`, 131,088 bytes | the 128 KB cartridge with a 16-byte header |

[`tools/moof_extract.py`](../tools/moof_extract.py) decodes the Mac disk: GCR sectors from the bit stream (all 800 blocks read; track 79 was never written), then the MFS directory and both forks of each file. It writes `disk.img` and the files to `other-versions/mac/extracted/`.

## What each version holds

| Version | Program | Data files |
|---|---|---|
| Atari ST | `GATO.PRG`, C (Lattice) | `M`, `SHIPLIST`, `GAME0`–`5`, `SHIPS.GEP`, `C1.GEX`, `C2.GEX`, `T.0`, `1.1`, `P.1`, `GATORSC.RSC`, `H` |
| Macintosh | the application, named `Finder` so that the disk boots straight into it: 17 `CODE` segments and 118 `PICT`, 26 `DLOG`, 8 `MENU` resources | `Mission File` (66,000), `Ship List` (3,382), `Game0`–`Game5` (3,996 each), `StartupScreen` (21,888) |
| MS-DOS | `Gato.exe` and `Gato1.exe`, compiled IBM BASIC (the runtime's "RETURN without GOSUB" and "Out of DATA" messages are in it); `DEMO.EXE`, `History.exe` | `ORDXX1`–`20`, `COURXX1`–`20`, `LOG`, `Log1`, `MXP`, `OBX1`, `OBX3`–`OBX8`, `History`, `DEMORD` |
| Commodore 64 | Commodore BASIC (`MSNS` picks the mission: "MISSION NUMBER & SPEECH") and further programs (`SP1`–`SP8`, `T`, `DP6` and others) | `LOG` (20 bytes of text: `GATO`, 1, 3, 8648) |
| Atari 8-bit | one cartridge image | everything is in the ROM |

## SHIPLIST: the ship roster

| Version | Where | Layout | Against the ST |
|---|---|---|---|
| Macintosh | `Ship List` | 89 × 38 bytes | **identical**, byte for byte, junk included: the ST file is the Mac's |
| MS-DOS | `LOG` (2,944 bytes) | 92 records of 32 bytes: s16 flag (1 free, 0 sunk), 15-character name padded with spaces, **little-endian** u16 tonnage, 3 spaces, the date sunk as the text `MM-DD-YYYY` (`01-01-1980` when not sunk). The last three records are not ships | the same 89 names in the same order; tonnages equal except *Shinko Maru*, 6,480 t against the ST's 6,840 |
| Atari 8-bit | ROM 0xE55C and 0xE8C6 | the names as one list ended by ATASCII EOL (0x9B), then 89 little-endian u16 tonnages | the same 89 names in the same order (*Shikinami* cut to `Shikinam`); *Shinko Maru* 6,480 t as on DOS, and *Fujikawa Maru* 5,938 t against 6,938 on the ST and DOS |
| Commodore 64 | not found | the names are not in any file as plain text or PETSCII | – |

The ST's *Shinko Maru* tonnage, two digits swapped against DOS and the Atari 8-bit, comes from the Mac's file.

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

Every route, class, quadrant and time byte is the Mac's. The ST's missions are therefore easier than the Mac's (five need fewer ships), and the Mac's ten others (11–20: a second rescue in quadrant 10, a rescue in quadrant 18, variants of several Destroy missions) were dropped.

**MS-DOS.** Ten missions, each in two text files with CR LF lines and a closing ^Z; `ORDXX11`–`20` and `COURXX11`–`20` are copies of 1–10.
- `ORDXXn`: the orders as a teletype page ("SECRET / TO: GROWLER / FROM: COMSUBPAC / …").
- `COURXXn`: an ASCII table, one column per ship (7 in mission 1): a row of small numbers, then rows of X and of Y waypoints, alternating with further rows of small numbers, and a last row of three numbers. The coordinates are the ST's **divided by 10** (they run to about 25,000) with **Y running north**.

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
| `SHIPS.GEP`, 66 GEM metafile pictures: 7 views for each of 6 classes, mirrored to 12; 12 island skylines; 12 islands from above | `PICT` 2000–2511: 12 views for each class (PT boat, destroyer, freighter, troop carrier, tanker, tender, one per 30°), `PICT` 402–419 and 502–519 for the islands | `OBX1`, `OBX3`–`OBX8`: GW-BASIC `DRAW` strings (`C0BL24E10F3NG7…`), one per line |
| `C1.GEX` (cracked dial), `C2.GEX` (cracked periscope view) | `PICT` 1112 `pericrack`, and probably the unnamed 1111 (109 × 105) | – |
| `T.0` title, NEOchrome | `PICT` 20–22 (Spectrum HoloByte, Presents…, Gato) and `StartupScreen`, a raw 512 × 342 one-bit screen (21,888 bytes) | – |
| `1.1` control room, `P.1` map and mine panel, NEOchrome | `PICT` 1–7 (radar, damage window, periscope frames, instruments), 32 `that old mine window`, 91–99 (throttle, periscope buttons) | – |

All the Mac's pictures, icons and its startup screen are rendered in [other-versions/mac/artwork/](../other-versions/mac/artwork/README.md) by [`tools/mac_artwork.py`](../tools/mac_artwork.py).

The ST's metafiles are little-endian, like a PC GEM file, but the DOS version itself draws with BASIC `DRAW` strings; the pictures follow the Mac's set (same classes, islands and cracks), reduced to 7 views per class.

## The other files

- **`GATORSC.RSC`.** The Mac has its dialogs as `DLOG`/`DITL` resources (26) and its menus as `MENU` resources (8); the ST keeps the dialogs in a GEM resource file and builds its menu bar in code.
- **`H`.** The DOS `History` (4,083 bytes, 94 lines) is the same text before an edit: the ST's (3,787 bytes, 89 lines) is shorter, drops a remark that the game allows only four forward tubes, and changes punctuation and units ("ft" for "ft."). No history file is on the Mac disk.
