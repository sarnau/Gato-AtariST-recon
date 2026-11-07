# Gato for the Apple II: the disk and its data formats

The copy examined is `00playable.dsk` from the Internet Archive item `GATO_v12_4amCrack` ("GATO v1.2 (4am crack)"), 143,360 bytes, SHA-1 `27b97930b71445b05cd1b9eab00cd46245f486c8`. It was read as data only; none of its code was run. `tools/a2_extract.py` lists and extracts the files; they are in `files/`, with the catalog in `files/files.txt`.

In short: the Apple II version is a separate program, written in Apple Pascal, but its data is the MS-DOS version's, not the Mac/ST's. Its ship roster is the DOS roster (same 89 names, same order, same tonnages, Shinko Maru 6,480 t). Its 10 missions are the DOS missions, orders and routes, in the DOS units (the ST's ÷ 10) but with Y turned over to run south as on the Mac and ST. None of the ST/Mac missions is on the disk.

## The disk

The image is a standard 140 KB 5.25" disk in DOS 3.3 sector order, but the file system is **Apple Pascal** (UCSD p-System), not DOS 3.3 or ProDOS: there is no VTOC at track 17, and blocks 2–5 hold a Pascal directory. Volume `GATO`, 280 blocks, 43 files. Track 0 holds the Pascal boot loader. Blocks are 512 bytes made of two 256-byte sectors; in the DOS-order image block *b* is on track *b* ÷ 8 in DOS logical sectors (0,14), (13,12), (11,10), (9,8), (7,6), (5,4), (3,2), (1,15) for *b* mod 8 = 0…7. The directory is 26-byte little-endian entries (first block, block after the file, kind, a name of up to 15 characters, bytes used in the last block, date). Files are contiguous. The volume name and the extractor's reading of all 43 entries (sizes add up, no overlaps) confirm the layout.

The runtime is Apple Pascal 1.2 (`SYSTEM.APPLE`, `SYSTEM.PASCAL`; the leftover command line in `QUAD.DATA` reads "[1.2]"). Pascal 1.2 runs in 128K on a //e, which fits the box's requirement. The game is `SYSTEM.STARTUP`, which Pascal runs at boot; its units are in `SYSTEM.LIBRARY`. Its menu carries the version "v 032685" (26 March 1985). The file dates (1980, 1981, one 1985) are not meaningful.

| File | Bytes | What it is |
|---|---:|---|
| `SYSTEM.APPLE`, `SYSTEM.PASCAL`, `SYSTEM.MISCINFO` | 16,384, 14,848, 192 | Apple Pascal 1.2 runtime |
| `SYSTEM.STARTUP` | 15,360 | The game program (p-code). Segments `GATO`, `INITIAL`, `HIST`, `MENU`, `DATE`, `GCDRVR`, `CAPLOG`, `MISSION`, `SPREAD`, `MAINGATO` |
| `SYSTEM.LIBRARY` | 37,376 | Units `GATOGRAF`, `TRANSCEN`, `APPLESTUFF`, `RESDNT`, `MAINSCRN`, `DAMSCRN`, `WORLDSCR`, `QUADSCRN`, `RADSCRN`, `LOOKY`. The `GATOGRAF` interface text, with its type and variable declarations, is in plain text (credited "JOE&TIM&SPECTRUM HOLOBYTE,INC.") |
| `SHIPNAME.DATA` | 7,298 | Ship names, 89 × 82 bytes |
| `SHIPTON.DATA` | 178 | Ship tonnages, 89 × u16 |
| `ORD0`–`ORD9.DATA` | 320 each | Mission orders |
| `COUR0`–`COUR9.DATA` | 288 each | Mission routes |
| `ALLCOUR.DATA` | 720 | Mission headers: ship classes and a few parameters, 10 × 72 bytes |
| `LOG1`–`LOG4.DATA` | 360 each | Captain's log, one per player number |
| `HISTORY.TEXT` | 5,120 | The history text, a Pascal text file (`HISTORY.TEXT.txt` is the decoded copy) |
| `SHIP0`–`SHIP5.DATA` | 2,048 each | Ship pictures, one file per class |
| `INTRO.DATA`, `MISC.DATA` | 2,048 each | Title logos; instrument digits and labels |
| `QUAD.DATA` | 1,616 | Tables of byte coordinate pairs, among them quarter circles |
| `GATO.CHARSET` | 1,024 | The font |

The program opens its files by these names (`GATO:SHIPNAME.DATA`, `GATO:SHIPTON.DATA`, `GATO:ALLCOUR.DATA`, `GATO:COUR` + digit + `.DATA`, `GATO:ORD` + digit + `.DATA`, `GATO:LOG` + digit + `.DATA`, `GATO:SHIP` + digit + `.DATA`, `GATO:INTRO.DATA`, `GATO:MISC.DATA`, `GATO:QUAD.DATA`, `GATO:GATO.CHARSET`, `GATO:HISTORY.TEXT`): confirmed from the strings in `SYSTEM.STARTUP` and `SYSTEM.LIBRARY`.

All numbers are little-endian (6502). Many files are written from Pascal records and carry leftover memory after the used bytes; that is marked *junk*.

## Ship roster: SHIPNAME.DATA and SHIPTON.DATA

`SHIPNAME.DATA` is a Pascal `FILE OF STRING`: 89 records of 82 bytes, each a length byte, the name, and junk to the end of the record (the same 20 bytes of a stale `SYSTEM.WRK.CODE` filename in every record). The longest name has 14 characters (`Kimishima Maru`, `Takchicho Maru`), so unlike the ST no name is cut short. `SHIPTON.DATA` is 89 u16 tonnages in the same order. The Captain's Log code opens both (`CAPLOG` segment, "SHIP / TONNAGE / DATE SUNK", "TOTAL TONNAGE (KT)").

Against the ST's `SHIPLIST` (confirmed by comparing all 89 records):

- **Names:** the same 89 names in the same order, all identical to the ST's full names (reading the ST field through its overflow).
- **Tonnages:** identical except *Shinko Maru*, index 21: **6,480** t on the Apple II against the ST's 6,840. *Fujikawa Maru* is 6,938 t, as on the ST and DOS (the Atari 8-bit has 5,938).
- Against the DOS `LOG`, names and tonnages are identical for all 89 ships. The Apple II roster is the DOS roster, split into two files, without the DOS sunk flag and date (those are in `LOGn.DATA`) and without the three extra non-ship records.

The ST's record layout (tonnage, name, type byte) has no counterpart here; class is implied by index, as on the ST. The class blocks are the same: 25 freighters, 10 tankers, 10 troop carriers, 20 PT boats, 24 destroyers.

## Missions: ORDn, COURn, ALLCOUR

Ten missions, numbered 0–9. The text and routes match DOS missions 1–9 as Apple missions 1–9, and DOS mission 10 as Apple mission 0 (confirmed for all ten). The ST/Mac's 20 missions are not on the disk: none of the 313 distinct Apple waypoints, multiplied by ten, is a waypoint in the ST's `M`.

### ORDn.DATA: orders (320 bytes)

8 lines of 40 bytes. Each line is `10 20` (a Pascal text-file blank-compression code: DLE followed by 32 + number of leading spaces, here 0), 37 characters of text padded with spaces, and a CR (0x0D). A line that holds no text is all zeros, and in three files (`ORD0`, `ORD6`, `ORD7`) the last text line ends in 0x00 instead of CR. The first two lines are "TO: GROWLER" (or "TO: ALL SUBS" in mission 7) and "FROM: COMSUBPAC"; the header "SECRET  DTG XX/1XXX ZULU" is added by the program. Confirmed from the data; the DLE reading is the Pascal text convention, inferred.

The orders are the DOS orders, with the lines broken at the same places and small differences: the Apple adds a full stop at the end of mission 1, writes "PT'S" for "PTS", "ENEMY BUILDING" for "ENEMY IS BUILDING" and, in mission 0 (DOS 10), "REPAIR OF AIRSHIP" where DOS has "AIRSTRIP".

### COURn.DATA: routes (288 bytes)

144 s16 values: three arrays of 8 waypoints × 6 ships, waypoint-major.

| Offset | Size | Field |
|---:|---:|---|
| 0x00 | s16 [8][6] | X of waypoint *w* for ship *s* at (w × 6 + s) × 2 |
| 0x60 | s16 [8][6] | Y |
| 0xC0 | s16 [8][6] | Speed (knots) on arriving at waypoint *w*; 0 for waypoint 0 |

Unused waypoints are (0, 0). Confirmed by matching all ten files value by value against the DOS `COURXXn` tables.

The DOS tables have 7 columns (ships); the Apple II keeps **6**, dropping one escort or merchant per mission (DOS column 4 in mission 1, 3 in 2, 5 in 3, 1 in 4, 5 and 7, 3 in 6, 5 in 8, 4 in 9, 2 in 10). Column 0, the first ship of every mission, is always kept. The `GATOGRAF` declarations agree: the program has 18 objects (`OBJTYP, OBJRAD, OBJX, OBJY: PACKED ARRAY[0..17]`) and `BMP: PACKED ARRAY[12..17]`, which reads as 12 islands plus 6 ships (inferred).

**Coordinates.** X is the DOS X. Y is **20,000 − DOS Y**: Y runs south, as on the Mac and ST (confirmed: all waypoints of the kept ships match under this rule, with the exceptions below). The world is therefore 25,000 × 20,000, which is exactly the ST's map (250,000 × 200,000) divided by 10 in both axes, with the same orientation: Apple × 10 = ST. The program uses the constants 25,000 and 20,000 for the map bounds and 5,000 for a quadrant (confirmed as LDCI constants in `SYSTEM.STARTUP`; their use as bounds is inferred). This is the unit the ST works in internally (`x10`, `y10`).

Speeds are integers; DOS's two fractional speeds (5.4 and 6.3 in mission 2) are truncated to 5 and 6.

Where the Apple and DOS routes differ (beyond the empty waypoints, which stay (0, 0) instead of becoming (0, 20,000)):

- DOS mission 8 has waypoints north of the map (DOS Y 20,500 to 25,000); the Apple clamps them to Y = 0.
- Starting points moved: mission 6, three ships (for example DOS (21,099, 3,099) → Apple (20,899, 16,901), which unflipped is DOS Y 3,099 → 3,099 but X 21,099 → 20,899); mission 8, one ship ((12,000, 13,000) → (10,500, 12,000) in DOS orientation); mission 10, all five escorts (X 20,999 → 20,500, or Y 4,000 → 4,500 in DOS orientation).

All other waypoints and speeds are the DOS values.

### ALLCOUR.DATA: mission parameters (720 bytes)

10 records of 36 s16 (72 bytes), record *n* for mission *n*:

| Word | Field | Status |
|---:|---|---|
| 0–11 | 6 in every record | unknown |
| 12–17 | **Class** of ships 0–5 | confirmed as the DOS class row minus 3 for the kept columns in 59 of the 60 ships; the exception is mission 1, whose ship 4 has the route of DOS column 5 but the class of the dropped column 4 (1, a freighter, instead of 3). Meaning inferred (below) |
| 18–19 | **Rescue quadrant** as column 0–4, row 0–3 counted from the north; 6, 6 when none | inferred: (2, 0) in mission 5, "spotter on island in quadrant 18", and (3, 1) in mission 7, "rescue from island in sector 14"; both match the quadrant numbering used by DOS and the ST. DOS keeps 18 and 14 in the first number of its last route row |
| 20 | 0 or 1 | equals the second number of the DOS last route row in all ten missions; meaning unknown |
| 21 | 13–17 | related to the third DOS number (3–9) but not by a fixed rule; meaning unknown |
| 22–35 | 6 | unknown |

Class codes (inferred from the orders and the roster order): 0 is in ship 0 of every mission, whose route stays in the allied south-west, so it is probably the sub tender, the ship the ST puts in slot 0 itself; 1 freighter, 2 tanker, 3 troop carrier, 4 PT boat, 5 destroyer. Missions 9 ("destroy patrol boats") and 4 ("large number patrol craft") are all or mostly class 4. This order follows the roster blocks; the ST numbers its classes differently (0 PT, 1 destroyer, 2 freighter, 3 troop carrier, 4 tanker, 5 tender).

Compared with the ST's `M`: the ST record is 2,200 bytes with the orders, a category, a required count, a target quadrant and a time limit, then 8 ship slots of 21 s32 waypoints each. The Apple II has none of that structure: 6 ships, 8 waypoints, s16 coordinates ÷ 10, a speed per waypoint (the ST has one speed per class), and no category, required count or time limit in the files.

## Map and islands

No island table was found. The DOS `MXP` positions, in DOS or flipped orientation and at scales 1, 1/10, 1/50 and 1/100, as bytes, words, reals or p-code constants, do not appear on the disk. The islands are probably built in code (the `WORLDSCR` and `QUADSCRN` units) in a form not identified. The 18-object arrays above suggest 12 islands, as on DOS and the ST (inferred).

`QUAD.DATA` holds length-prefixed tables of byte coordinate pairs; several are quarter circles of radius 20, 34, 40, 44, 50, 70 and about 90 (for example 50,0 48,12 44,24 36,36 24,44 12,48 0,50), likely for range rings or rounded outlines on the quadrant and radar screens (inferred). The rest of the file is junk (a Pascal command line and a `CONVERT.CODE` filename).

## Captain's log: LOG1–LOG4.DATA (360 bytes)

`GATOGRAF` declares `RWLOG: FILE OF PACKED ARRAY[0..89,0..2] OF 0..255` and `MONTH, DAY, YEAR: 0..255`; the menu has "PLAYER NUMBER" and "RESET CAPTAIN S LOG", and the code opens `GATO:LOG` + digit + `.DATA`. So each file is one player's log: 90 entries (the 89 ships and one spare), each 3 bytes packed into 4 (Pascal pads each row to a word), most likely month, day and year sunk, 0 when not sunk (field order inferred from the declaration). `LOG2`–`LOG4` are reset: the three bytes are 0 in all 90 entries and the fourth is junk. `LOG1` is mostly junk (stale text with every fourth byte cleared); four entries have a 1 in the first byte.

This corresponds to the date-sunk part of the ST's name-used table in `GAMEn` and to the dates in the DOS `LOG`. There are no saved games on the disk and no `GAMEn` equivalent.

## History: HISTORY.TEXT

A Pascal text file: a 1 KB editor header page, then 1 KB pages of lines ending in CR with DLE blank compression, NUL-padded (decoded by the extractor to `HISTORY.TEXT.txt`, 130 lines). The text is rewrapped to 40 columns, with `*` lines as page breaks. It follows the DOS `History` more closely than the ST's `H` (word-sequence similarity 0.93 against 0.86) and keeps the remark, dropped on the ST, that the game allows only four forward tubes.

## Pictures

There are no bitmap screens. The pictures are vector drawings: `GATOGRAF` declares `DRWDAT = PACKED ARRAY[0..1567] OF 0..255`, `SHIPS = PACKED ARRAY[0..5] OF DRWDAT`, `INTDAT, MISC, QUAD: DRWDAT`, `DRWFIL: FILE OF DRWDAT`, and the procedures `DRAW(DRWADR)`, `QPLOT`, `SETSCAL` and `INDEX(INARRY: DRWDAT; IDXNUM)`. So each of `SHIP0`–`SHIP5`, `INTRO`, `MISC` and `QUAD` is one 1,568-byte record (the rest of the file is junk), and a record holds several indexed drawings (confirmed from the declarations; the per-file use is inferred from the names).

- `SHIP0`–`SHIP5.DATA`: one file per ship class, 0–5 (the program builds the name from a digit). On the ST the ships are GEM metafiles in `SHIPS.GEP` (7 views per class), on the Mac `PICT`s (12 per class).
- `INTRO.DATA`: the title logos. Its junk tail still holds the source DRAW strings, labelled `* SPECTRUM`, `* HOLOBYTE`, `* PRISM`, `* G A T O`, in GW-BASIC `DRAW` syntax like the DOS `OBX` files.
- `MISC.DATA`: instrument labels; its junk tail has DRAW strings for the dial digits "10", "15", "90", "100", "180", "200", "270", "300" and an "O2 BOX".

The compiled form is partly decoded: the start of `INTRO.DATA` (after a first byte 0x9D) is a stream of command bytes, each followed by an X and a Y step. In the first six commands the high nibble 2 means left and 3 right, the low nibble 0 up and 1 down, and the steps are 32/10, 24/10, 20/30, 32/10, 20/10, 20/30, exactly the source `L32U10R24U10L20U30R32D10L20D10R20D30` of the Spectrum logo. Other command bits (blank moves, single-axis moves) were not worked out.

`GATO.CHARSET` is `CHARSET = PACKED ARRAY[0..127] OF CHARIM`, `CHARIM = PACKED ARRAY[0..7] OF 0..255`: 128 characters of 8 bytes, one byte per row, bit 0 leftmost (7 pixels, as on the Apple hi-res screen), with the bottom row first (confirmed by the shapes of `A` and `G`).

## Summary against the ST

| ST file | Apple II | Same as the ST? |
|---|---|---|
| `SHIPLIST` | `SHIPNAME.DATA` + `SHIPTON.DATA` | Same 89 names in the same order, same tonnages except *Shinko Maru* (6,480 vs 6,840); different layout. Identical to DOS `LOG` |
| `M` | `ORDn`, `COURn`, `ALLCOUR` | No: the 10 DOS missions (Apple 0 = DOS 10), 6 of the DOS's 7 ships, a few start points moved |
| Coordinates | s16, 25,000 × 20,000, Y south | The ST's ÷ 10 in both axes, same orientation; DOS's with Y turned over |
| `GAMEn` | none; `LOG1`–`4` keep the sinking dates | – |
| `H` | `HISTORY.TEXT` | Closer to DOS `History` |
| `SHIPS.GEP` and screens | `SHIP0`–`5`, `INTRO`, `MISC`, `QUAD` (compiled DRAW vectors), `GATO.CHARSET` | Different formats; the vector data derives from DOS-style DRAW strings |
