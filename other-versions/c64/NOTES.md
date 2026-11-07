# Gato for the Commodore 64: the disk and its data

The copy examined is `Gato_1985_Spectrum_Holobyte_cr_TAN.d64` (disk name "THE SWAPIN ZOO"), a cracked copy; its files are in `files/` (PRG files with their 2-byte load address kept). Everything was read as data: none of the C64 code was run. The tools are in `tools/`:

| Tool | What it does |
|---|---|
| [`c64_basic.py`](../../tools/c64_basic.py) | Detokenises Commodore BASIC V2; tokens ≥ 0xCC (the VB-64 extension) are shown as `{tok $xx}` |
| [`c64_6502.py`](../../tools/c64_6502.py) | A small 6502 disassembler (static) |
| [`c64_pcode.py`](../../tools/c64_pcode.py) | Lists the P-code of the compiled main program `DP6` |
| [`c64_speech.py`](../../tools/c64_speech.py) | Decodes the speech files `SP1`–`SP8`; writes `speech/SPn_i.wav` |
| [`c64_gfx.py`](../../tools/c64_gfx.py) | Renders the bitmap pictures to `pictures/*.png` |

Run them with `python3 -I`, e.g. `python3 -I tools/c64_basic.py other-versions/c64/files/MSNS.prg`.

**In short:** the C64 Gato is its own game, not a port of the DOS, Mac or ST data. It is written in Commodore BASIC with a graphics/sound extension (VB-64), the main program compiled to P-code with the "BASIC 64 V1.03" compiler. It has **no ship names, no ship classes and no tonnage table**: a ship sinks after 3 hits and is credited with a random 1,000–3,999 tons. Its **missions are 8 short scripted variants** written into the BASIC loader `MSNS`, each with 2 or 3 enemy ships, chosen at random, each with a spoken radio message (`SP1`–`SP8`, digitised 1-bit speech). Its world is **10,000 × 10,000 units with 3 islands**, drawn on a chart divided into the same 5 × 4 grid of quadrants as the other versions, but the quadrants are never named. The ship names, quadrant texts and orders were not found because they don't exist on this disk.

## The boot chain (confirmed from the programs)

1. **`GATO BOOT`** (BASIC, `$0801`): prints a cracker greeting, `LOAD "GATO 1",8,1` (the program restarts; variable `A` steers it), shows that picture (VIC bank 1, `$D018 = $78`) for a while, then `LOAD "DP",8,1`.
2. **`DP`** (`$0100`–`$0251`): a stack autostart. 256 × `$02` fill the stack so the load returns to `$0203`, which loads `ST` to `$0801` and puts `RUN` + CR in the keyboard buffer.
3. **`ST`** (BASIC, 3 lines): prints `LOAD"LD",8,1` and `RUN` on the screen and presses Return twice through the keyboard buffer (`POKE 631,13:POKE 632,13:POKE 198,2`), the usual trick for chaining BASIC programs.
4. **`LD`** (BASIC): `IF PEEK(669)<>3 THEN 63000` counts its own restarts in `$029D` and loads `"VBPR"+STR$(1)` (hence the space in `VBPR 1`), then `VBXXXX`, then `SYS 30467` (`$7703`) to start VB-64 and runs from line 1: the title (the crack's "THE ABUSIVE NETWORK PRESENTS" in lines 0–1; then "SPECTRUM HOLOBYTE", "PRESENTS", `T` as picture, "REAL-TIME SUBMARINE SIMULATION", "1985 MARK OF THE FALCON", "PUBLISHED BY SPECTRUM HOLOBYTE", "PROGRAM BY SCOTT C. BAGGS", bell sounds). It pokes the two periscope arrow characters (16 bytes) to `$CC11` and `$CC10 = 0`, then chains `LOAD "MSNS",8`.
5. **`MSNS`** (BASIC): picks a mission, loads `PLAY/FIND` (`$C000`) and the matching `SPn` (`$4000`), shows and speaks the orders, then chains `LOAD "DP6",8` with the top of BASIC lowered to `$7400` (`POKE 55,0:POKE 56,116`).
6. **`DP6`** (compiled): the game. It loads `SCREEN5` (the control room) with VB-64's picture load, reads `LOG`, and on **M** (mission request) saves the sub's state and chains back to `MSNS`.

## Each file

| File | Load address | Bytes | Role | Status |
|---|---|---:|---|---|
| `GATO BOOT` | `$0801` | 223 | BASIC boot (crack): greeting, crack picture, `DP` | confirmed |
| `GATO 1` | `$5C00`–`$7FFF` | 9,216 | Hi-res picture: screen RAM `$5C00`, bitmap `$6000`. The cracker group's intro screen ("THE ABUSIVE NETWORK PROUDLY PRESENTS GATO", BBS list). `pictures/GATO_1.png` | confirmed |
| `DP` | `$0100`–`$0251` | 338 | Stack autostart loader for `ST` | confirmed |
| `ST` | `$0801` | 91 | BASIC: chains `LD` | confirmed |
| `LD` | `$0801` | 2,711 | BASIC + VB-64: loader of VB-64, title sequence, chains `MSNS`. Lines 0–1 (crack intro) and `GOTO 240` in line 200 (skipping the `L1` logo) are not in `LD.BAK` | confirmed |
| `LD.BAK` | `$0801` | 2,149 | An older version of `LD`: no crack lines, debugging `STOP`s ("REMOVE LATER"), still loads `L1`. Not loaded by anything; a developer's backup left on the disk | role inferred |
| `VBPR 1` | `$7400`–`$7701` | 770 | Part of VB-64: a printer routine (sends `ESC K`, `ESC @`, `ESC A` 8 to device 4: an Epson-style bitmap hardcopy) | inferred from code |
| `VBXXXX` | `$7700`–`$9FFF` | 10,496 | VB-64, the BASIC extension (graphics, text on the bitmap, SID sound) that `LD`, `MSNS` and `DP6` use. Its keyword table at `$798C` has been blanked to `" T"` except `NORM`, `GRAPH`, `DUMP`, `GREAD`; its header text reads "public domain program … modified by Eastern House Software … MAE support". `SYS 30467` starts it | confirmed (name from the REMs "INIT VB-64") |
| `T` | `$A000`–`$C42F` | 9,264 | Title picture "GATO" (ship silhouette in a circle). Bitmap `$A000`, screen RAM `$C000`. `pictures/T.png` | confirmed |
| `L1` | `$E000`–`$EEF8` | 3,833 | The Mark of the Falcon logo (a falcon), the top 12 character rows of a bitmap loaded straight to VB-64's bitmap at `$E000`; no colours of its own. Only `LD.BAK` loads it. `pictures/L1.png` | confirmed |
| `MSNS` | `$0801` | 3,722 | BASIC: the missions (below) | confirmed |
| `PLAY/FIND` | `$C000`–`$C222` | 547 | Speech player (`SYS 49152`) and a loader (`$C003`) that loads a speech file to `$4000` and relocates the player's addresses | confirmed |
| `SP1`–`SP8` | `$4000` | 6,234–9,583 | Digitised speech, one mission briefing each (below) | format confirmed; words not transcribed |
| `DP6` | `$0801`–`$65A5` | 23,973 | The game, compiled: `SYS 2078` ("BASIC 64 V1.03") | confirmed |
| `SCREEN5` | `$A000`–`$CBFF` | 11,264 | Control-room picture: depth, speed and heading dials, the periscope circle, FUEL, BATT, TORPEDOES, SCOPE. Bitmap `$A000`, screen RAM `$C000`; `$C430`–`$C82F` is VB-64's saved copy of the colour RAM (the runtime copies `$D800` there). `pictures/SCREEN5.png` | confirmed |
| `FB` | `$6ACE`–`$7202` | 1,845 | A fast loader: "FAST BOOT ENABLED", "(C)1985 MIKE J. HENRY"; it hooks the LOAD vector `$0330`. No file on the disk loads it | text confirmed; role inferred |
| `LOG` | SEQ | 20 | The ship's log (below) | confirmed |
| `GATO DOXS` | SEQ | 935 | The crack's key reference, one quoted line per row ("HI FELLOWS PIRATES …", "KEYBOARD COTROLS ARE AS FOLLOWS", speeds 0–4 and `_`, rudder `,` `.` `L`, depth `+` `-` `@`, periscope, `T`/`A` fire forward/aft, CTRL/D diesel, CTRL/E electric, C chart, R radar, D damage, P parameters, E enemy ranges, CTRL/L log, M mission, Q quit) | confirmed |

The game's own keys in `DP6` agree with `GATO DOXS` (R, T, A, C, D, P, E, the cursor keys for the periscope directions, CTRL keys).

## VB-64, the BASIC extension

`LD`, `MSNS` and `DP6` call the extension through tokens 0xCC and up. The keyword names are blanked in `VBXXXX`, so the meanings below come from how the programs use them (inferred):

| Token | Arguments in use | Meaning (inferred) |
|---|---|---|
| `$D8` | font, x, y, colour, text | text on the bitmap (`"MARK OF"`, `"CONTROL ROOM"` …) |
| `$CD` | x1, y1, x2, y2, colour | line (the chart grid) |
| `$CE` | x1, y1, x2, y2, colour | rectangle |
| `$E2` | x1, y1, x2, y2, colour [, 2, 8 pattern bytes] | filled block, optionally with an 8 × 8 pattern (the © sign, "TM") |
| `$E1` | x, y, rx, ry, colour, … | ellipse (the islands on the chart) |
| `$E0` | x, y, colour | fill |
| `$CC` | x, y, colour | plot a point (ships on the chart) |
| `$D7` | name, device | load a picture (`"T",8`, `"SCREEN5",8`) |
| `$DB` | mode … | graphics mode / STOP key (`$DB 99,2 :REM DISABL STOP`) |
| `$E4` | volume | SID volume |
| `$E5` | voice, 8 values | SID envelope/waveform |
| `$EB` | voice, frequency, duration | play a note |

The graphics origin is at the **bottom left**, Y up: the title's lines are drawn at y = 95, 85, 75 from top to bottom (inferred from those coordinates). The bitmap is at `$E000` with its colours at `$C000` (VIC bank 3, `$D018 & $F8 = $08` in the runtime).

## MSNS: the missions (confirmed from the listing)

`MSNS` runs three times (each `LOAD` inside a program restarts it, variable `A` says where it is): it loads `PLAY/FIND`, then `"SP"+RIGHT$(STR$(SNUM),1)`, then sets the top of BASIC to `$4000` to protect the speech and shows the orders under "PREPARE TO RECEIVE RADIO TRANSMISSION…" / "ATTENTION COMMANDER:". It speaks phrases 0–3 and then phrase 2 again (`POKE 151,phrase:SYS 49152`, volume reduction `POKE 253,6`). Keys: **R** repeats, **M** draws a new mission, any other key goes on to the game.

The mission is **random**: with probability 0.7 type 1 (`SNUM` 1–5, uniform), otherwise type 2 (`SNUM` 6–8). There is no mission number and no file of missions; the 8 variants are written into the program:

| `SNUM` | Type | Ships | Orders (the text on screen) | Position (map units) | Heading, speed |
|---:|---:|---:|---|---|---|
| 1 | 1 | 3 | ENEMY SUPPLY SHIPS HEADING FOR THE MAINLAND. THE SUPPLIES MUST NOT GET THROUGH. COORDINATES … HEADING … | random, X 5,700–7,999, Y 5,000–9,999 | random 0–224°, speed 8 |
| 2 | 1 | 3 | ENEMY VESSELS ENTERING PATROLLING AREA FROM THE NORTH. SINK ALL ENEMY SHIPS. COORDINATES … | as 1 | as 1 |
| 3 | 1 | 3 | ENEMY CONVOY SIGHTED. DESTINATION: UNKNOWN. SINK ANY SUPPLY SHIPS. COORDINATES … | as 1 | as 1 |
| 4 | 1 | 3 | CONVOY LEAVING SOUTH ISLAND. DESTINATION: UNKNOWN. SINK ANY SUPPLY SHIPS. | (6,000, 3,600), "SOUTH ISLAND" | random 0–59°, speed 4–7 |
| 5 | 1 | 3 | ENEMY CONVOY SIGHTED NEAR EAST ISLAND. LOCATE AND DESTROY. | (7,900, 6,000), "EAST ISLAND" | random 180–249°, speed 4–7 |
| 6 | 2 | 2 | PILOT DOWN. MUST RESCUE. ENEMY ALERTED TO YOUR PRESENCE. PILOT'S COORDINATES: … | random, as 1 | 180°, stopped |
| 7 | 2 | 2 | LAND COMMANDO FORCE FOR RAID ON SOUTH ISLAND. ENEMY PATROLLING THE AREA. | (5,000, 3,600) "ISLE2" | 0°, stopped |
| 8 | 2 | 2 | DELIVER TOP SECRET SUPPLIES TO EAST ISLAND. ENEMY PATROLLING THE AREA. | (8,500, 6,200) "ISLE3" | 180°, stopped |

Type 1 puts the three ships on a diagonal 400 units apart: (X − 400, Y − 400), (X, Y), (X + 400, Y + 400), all with the same course and speed. Type 2 puts two stationary ships 500 units either side of the destination, (X ± 500, Y), and the destination itself in `$CC0E`/`$CC0F`. (Line 1191 of `MSNS`, `IF SNUM = 8 THEN 1193`, falls through to 1193 either way; it does no harm because only 8 is left.)

### The mission block at `$CC00` (the hand-over from `MSNS` to `DP6`)

`MSNS` pokes it; `DP6` reads it (confirmed from both sides).

| Address | Size | Field | How `DP6` uses it |
|---|---|---|---|
| `$CC00` | u8 | mission type, 1 or 2 | branches on it |
| `$CC01` | u8 | number of enemy ships, 3 or 2 | ships go into object slots 6 … 5 + n |
| `$CC02 + 4i` | u8 ×4, i = 0–2 | X ÷ 100, Y ÷ 100, speed, heading in degrees | X × 100, Y × 100, speed × 28, heading × π/180 |
| `$CC0E` | u8 | destination X ÷ 100 (type 2) | × 100 |
| `$CC0F` | u8 | destination Y ÷ 100 (type 2) | × 100 |
| `$CC10` | u8 | 0 on a new game (set by `LD`); `DP6` sets 1 | 1 = restore the sub from the state block |
| `$CC11`–`$CC20` | 16 | two 8 × 8 periscope arrows (`DATA 0,4,6,255,255,6,4,0` and `24,24,24,24,24,126,60,24`), poked by `LD` | used by the periscope display (inferred) |

The sub's state survives the reload of `MSNS` and `DP6` in **`$71DE`–`$71F6`** (just below VB-64), written by `DP6` before it chains to `MSNS` and read back when `$CC10 = 1` (about 25 bytes of the sub's variables; the individual fields were not decoded). `$71FF` is a further flag: `LD` clears it; `DP6` loads `SCREEN5` only while it is not 1 and then sets it to 1, so the control-room picture is loaded once per session.

## DP6: the game (compiled BASIC)

`DP6` starts with a BASIC line `1984 SYS2078 BASIC 64 V1.03`: the "BASIC 64" compiler's runtime (`$081D`–`$1D98`) and its P-code (`$1E44`–`$65A5`); its variables follow from `$66DD`. The runtime fetches opcode *n* and calls the handler from the word table at `$0824` (*n* < `$80`) or `$0924`; the P-code pointer is `$39`/`$3A`. Operand sizes were read from the handlers (one byte through `$0C3A`, two through `$0C46`; strings as length + text, floats as 5-byte CBM floats), and with them `c64_pcode.py` lists all 9,074 P-code instructions without losing step (one native stretch at `$27F3`). VB-64 commands are compiled as a small tokenised BASIC fragment, `:{token}A,B,C…:SYS2081:`, after the arguments have been stored in the variables `A`–`I`; `SYS 2081` (`$0821`) returns to the compiled code. That is why `A,B,C,D,E:` and `2081:` appear all through the file.

What the listing shows (confirmed; variable names are not in the file):

- **Objects.** Arrays indexed by object number hold X, Y, speed, heading, hits and state. Slot 5 is the submarine, which starts a new game at **(2,500, 2,500)**; slots 6–8 are the enemy ships from `$CC00`; slots 9–11 are the **three islands, fixed at (938, 8,750), (5,000, 3,600) and (8,562, 6,250)**. A ship that is gone is moved to X = Y = 55,536 (off the map).
- **The map.** The chart (key C) draws X × 0.0319 and Y × 0.0199 on the 320 × 200 bitmap, i.e. a world of **10,000 × 10,000 units**, and divides it with lines at x = 63, 127, 191, 255 and y = 49, 99, 149 into **5 × 4 quadrants**, as on the other versions. The islands are ellipses at (30, 175), (160, 72) and (274, 125), the three island objects. With VB-64's Y running up, Y runs **north**, as on DOS: the south island is in the lower half, the east island at the right, the third island in the north-west.
- **Sinking.** Each ship has a counter that the hit routine (`$4876`) increments (the condition that triggers it, presumably a torpedo reaching the ship, was not fully decoded); at **3** the ship is removed, the "vessels sunk" count goes up by 1 and the tonnage by **`INT(RND(0)*3000+1000)`**, 1,000–3,999 t. Ships have no name, no class and no fixed tonnage.
- **The log.** `LOG` is a sequential file opened as `"0:LOG,S,R"`. `DP6` reads it with `INPUT#2` as a string and three numbers and writes it with `PRINT#2` after scratching it (`S0:LOG`): the **submarine's name** (asked as "NAME OF SUBMARINE" when **N** starts a new log), **missions completed**, **vessels sunk**, **total tonnage**, each followed by CR. Numbers are printed BASIC-style with a leading and trailing space. The file on the disk is `GATO`, 1 mission, 3 vessels, 8,648 t. The "SHIP'S LOG" screen shows one line: SUBMARINE / MISSIONS COMPLETED / VESSELS SUNK / TOTAL TONNAGE. A mission completed ("MISSION COMPLETE. WELL DONE, COMMANDER.") adds 1 to the missions.
- **Other texts:** the damage report lists CONTROL ROOM, RADIO ROOM, CONNING TOWER, FORWARD TORPEDO ROOM, AFTER TORPEDO ROOM, PERISCOPES, BATTERIES, ENGINES, RADAR, FUEL TANKS; "YOU HAVE RUN OUT OXYGEN.", "YOUR SUB HAS BEEN DESTROYED.", "RADAR DAMAGED, COMMANDER.", "DETECTED BY ENEMY.", "CHANGE PARAMETERS" with DIFFICULTY LEVEL (1–5) and COORDINATES, "RANGES:", the quit question. These are all the strings in `DP6`.
- **One DATA list** (`$1DD6`): 12 x, y pairs ending in −1, −1 (x 10–319, y 108–157), a closed outline the width of the screen; probably the submarine's side view for the damage report (inferred).

## SP1–SP8: speech (format confirmed from PLAY/FIND)

Each file loads at `$4000`:

| Address | Size | Field |
|---|---|---|
| `$4000 + 4i` | u16, u16 | start and end of phrase *i* (end = last byte + 1) |
| `$4010`–`$40FF` | | stale buffer, unused |
| `$4100` | u16 | end of the sample data (= end of the file in all eight) |
| `$4103` | u8 | number of phrases *n* (4 in all files) |
| `$4108` | u8 | 0 = blank the screen while playing (to avoid bad lines); 1 in all files |
| `$410A` | u8 | rate: the player waits until CIA 2 timer A, restarted from `$FFFF`, has its low byte below this value. `$B0` (≈ 90 cycles per bit, ≈ 10.5–11 kHz) in all but `SP3`, `$80` (≈ 7 kHz) |
| `$410B` | u8 × n | phrase ids (0, 1, 2, 3), compared with `$97`; an unknown id gives a beep |
| `$414B` | | the samples |

The samples are **1-bit audio in 17-byte frames**: one control byte, then 16 bytes of bits, most significant first. For each bit the player writes `$49` or `$41` to SID voice 1's control register (pulse waveform with the test bit set or clear), so the voice's output switches between high and low: a 1-bit DAC. The control byte was meant to set the SID volume (`$D418`), but as coded every value below 16 is replaced by 15 before `$FD` (6, from `MSNS`) is subtracted, so playback is at a constant volume 9. All control bytes in the eight files are 0–15 (at exactly every 17th byte, which confirms the framing); they look like the recorded loudness envelope (a `bcs` where `bcc` was meant, inferred).

Each file holds four phrases, 0.6–3.1 s each. Phrase 0 and phrase 3 of `SP1` and `SP2` are byte-identical (the same opening and closing words); every other phrase is different. `c64_speech.py` writes all 32 phrases to `speech/SPn_i.wav` (8-bit mono, at the estimated PAL rate; `--envelope` applies the control bytes as amplitude). The words were not transcribed: presumably the radio message with the orders on screen, but that was not verified by listening.

The "PLAY/FIND" name and the header layout (ids, rate byte, screen flag, relocation by the loader) suggest a commercial speech-digitising package rather than a synthesizer; no speech synthesizer code (phoneme tables, SAM-style data) is on the disk.

## Against the ST (and the Mac, DOS, Apple II, Atari 8-bit)

| | ST / Mac | MS-DOS / Apple II | Commodore 64 |
|---|---|---|---|
| Ships | 89 named ships with tonnages (`SHIPLIST`) | the same 89 names | **none**: anonymous ships, random 1,000–3,999 t when sunk |
| Classes | PT boat, destroyer, freighter, troop carrier, tanker (+ tender) | the same | **none found**: no class names or class data in any file |
| Missions | 20 (Mac 30) records with orders, 8 ship slots, routes | 10 missions with routes | **8 variants in 2 types**, 2–3 ships, start point and course only, no routes; chosen at random |
| Orders | teletype orders, quadrant numbers | teletype orders ("TO: GROWLER / FROM: COMSUBPAC") | two to three lines of its own text, spoken; no quadrant numbers, no "GROWLER" or "COMSUBPAC" |
| World | 250,000 × 200,000, Y south | ÷ 10, Y north | **10,000 × 10,000**, Y north |
| Quadrants | 5 × 4, numbered | 5 × 4, numbered | 5 × 4 grid drawn on the chart, never numbered |
| Islands | 12, in quadrants 2, 4, 5, 6, 9, 10, 11, 13, 14, 16, 18, 19 | the same 12 | **3**: north-west (938, 8,750), "South Island" (5,000, 3,600), "East Island" (8,562, 6,250), in the grid cells that the bottom-left numbering would call 16, 8 and 15 |
| Log | Captain's Log: each sunk ship with name, tonnage, date | DOS `LOG`: the roster with sunk flags and dates | one line per submarine: name, missions, vessels, total tonnage |

So the C64 version shares nothing in its data with the ST/Mac or with DOS: not the ships, not the missions, not the map. Only the general design is common (a 5 × 4 chart, islands, convoys, a downed pilot, supplies to an island: themes that also appear in the DOS orders, e.g. DOS mission 7's pilot rescue and mission 5's resupply of an island spotter). Even the coordinate system differs (a 10,000-unit square). Where it agrees with one side, it agrees with DOS: Y runs north.

## Not decoded

- The words of the 32 speech phrases (not listened to or transcribed).
- The individual fields of the state block `$71DE`–`$71F6`, the meaning of most `DP6` arrays beyond position, speed, heading, hits and state, the enemy's behaviour, damage and detection rules, and how the periscope view draws a ship (whether the shape depends on anything).
- The names of the VB-64 keywords (blanked in `VBXXXX`); the meanings above are inferred from use. `VBXXXX`'s origin beyond its own header text was not looked up.
- `FB`: what (if anything) used the fast loader.
