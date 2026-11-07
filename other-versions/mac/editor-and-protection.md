# Macintosh Gato: the mission editor and the copy protection

[Other versions](../../formats/other-versions.md) · [Mac code against ST code](code-comparison.md)

The Macintosh version (v1.3) has two things the ST port doesn't: a mission editor and a copy-protection check. Both were read from the disassembly that `tools/mac_code.py` writes (segment:offset references below are to its `CODE<n>.s` listings), from the `DLOG`/`DITL`/`MENU` resources in `other-versions/mac/extracted/Finder.rsrc` and, for the protection, from the bit stream of the original disk in `other-versions/mac/files/`. Nothing was run on a Macintosh or an emulator. Statements that come from reading the code alone are marked *(code)*; statements that the data also confirms are marked *(code + data)*.

## The Mission menu

The Mac's Mission menu (`MENU` 206) differs from the ST's:

| Item | What it does |
|---|---|
| Radio new | Starts a random mission: `TickCount` mod 25 + 1 below level 6, mod 30 + 1 from level 6 (`CODE7:0406`). Mission records 1–25 or 1–30, so the player's own slots 11–20 are in the draw too *(code)* |
| View current | Shows the current orders (`CODE9:0246`) |
| Mission 1 … Mission 10 | **Open the Mission Creator** on record 10 + n, that is records 11–20 (`CODE7:048C`) *(code)* |
| Play my mission… | `DLOG` 5610 "Select a mission to play:", 1–10, then starts record 10 + n (`CODE9:1784`) *(code)* |

So records 1–10 and 21–30 of `Mission File` are the built-in missions (the ST's 20, [formats/other-versions.md](../../formats/other-versions.md#m-the-missions)), and records 11–20 are **the player's ten slots**. The disk ships with ten missions in those slots; they have pages in [missions/mac/](../../missions/README.md#the-macintosh-versions-other-ten-missions).

**All 30 records were made with this editor.** The Ship Editor turns a click into map units on a grid of 909 (below), and every one of the 2,861 route points of the ships in use in the 30 records is a multiple of 909 in both X and Y *(code + data)*. That also explains the ST's largest route coordinates, 248,157 and 199,071: they are 273 × 909 and 219 × 909, the right and bottom edges of the editor's chart.

## The Mission Creator

`DLOG`/`DITL` 5010, titled "Mission Creator" (`CODE9:05DE`, button handling `CODE9:0882`). It reads the slot's 264-byte header (`CODE9:0CE8`: offset (n − 1) × 2,200 in `Mission File`), shows it and writes it back on OK or Edit Ships (`CODE9:0E42`). Each control sets one header field of the [`M` record layout](../../formats/M.md#mission-header-264-bytes-missionheader) *(code)*:

| Control | Choices | Header field |
|---|---|---|
| Mission text (edit field) | free text | `orders` at 0x000 |
| Mission type | Destroy, Rescue, Mine | `category` at 0x102 (1–3) |
| Number of ships | 1–8 | `ship_count` at 0x106 |
| Quadrant to reach | 1–20 | `target_quadrant` at 0x104 |
| Time limit | No, 15, 30, 45, 60, 75 | `hours` at 0x105: 0 for No, else the minutes |
| Ships-sink/Mines-lay | 1–8 | `required` at 0x100 |

Buttons: **OK** saves the header and closes, **Cancel** closes without saving, **Edit Ships** saves the header and goes on to the Ship Editor for the number of ships chosen.

Two details:

- The editor writes 0 for "no time limit". The 30 shipped records hold 1, 2 or 3 there instead. The game treats every value below 15 as no limit, so both work. The 1–3 values probably come from an earlier version of the editor or were typed in by hand.
- Nothing checks the combination. A Destroy mission can ask for more ships than it has, or a Rescue can name a quadrant without a shoal. Mac mission 11 (below) is the shipped example.

## The Ship Editor

`DLOG`/`DITL` 5710, "Ship Editor" (`CODE9:1250`, chart clicks `CODE9:1418`, dialog items `CODE9:15BC`). It is a small modeless window ("Now Editing…", the current ship and point, a "Loop back to here." check box, the five class buttons and Next Ship) beside the patrol-area chart. The ships are edited in order, 1 to the number of ships, and each starts as a PT boat with no points *(code)*.

- **A click on the chart adds a waypoint** and draws the leg to it. The click's local position (h, v) becomes X = (h − 18) × 909 and Y = v × 909 map units. A click left of h = 18 or right of h = 291 beeps, and so does a 21st point: a route holds at most 20 waypoints, the same as the ST's 21-entry arrays with entry 0 unused.
- **Loop back to here.** sets the ship's `loop_waypoint` to the point just added, the waypoint the ship returns to after its last one.
- **PT Boat, Destroyer, Freighter, Troop Carrier, Tanker** set `ship_class` (0–4).
- **Next Ship** writes the ship's 242-byte slot to `Mission File` (`CODE9:11D0`: (n − 1) × 2,200 + 264 + (ship − 1) × 242), **but only if the ship has at least one point**. It then starts the next ship, or closes the editor after the last one.

The editor has no Back, Cancel or delete. A misplaced point can only be fixed by going through the whole mission again.

**How Mac mission 11 got a ship with no route.** Its header asks for 8 ships and has 8 slots, but slot 8 has a waypoint count of 0 and junk in its first waypoint. That is what the editor leaves when Next Ship is pressed on a ship without a click on the chart: the slot isn't written and keeps its old bytes. In the game, `ship_init` still puts that ship at waypoint 1, far off the map, so the mission can't be finished by sinking all 8 ([missions/mac/mission11.md](../../missions/mac/mission11.md)) *(code + data)*.

## Morse code tutorial

Not an editor, but also Mac-only: Special › Morse code tutorial (`DLOG` 2300 "Morse code message:", `CODE9:03F0`) takes a line of text, and Send plays it as Morse code (`CODE9:048E`, with the letter tables in `CODE9:0EA8` and `0EE2`). The ST's Special menu has no such item.

## The copy protection

`CODE2` is a hand-written assembly routine (no `LINK` frames) that talks to the floppy hardware directly. It checks for a **specially written track 79** on the original disk. On the disk image, track 79 holds no sectors at all: 5,208 self-sync `FF` bytes of 10 bits each and a single `$AA`, one per revolution.

### What the check does

`CODE2:0000` wraps the check. For the duration of the check it points the low-memory vector at $29E at an `RTS`. It returns 0 for a pass and 15 for a fail, and `CODE2:02CA`, the entry the game calls, turns that into 0 or 25 *(code)*. The check itself (`CODE2:002C`) runs with interrupts masked:

1. **Debugger trap** (`CODE2:0282`, called three times). If the bus-error vector at $8 doesn't point into ROM (bit 6 of its high word clear, so not $40xxxx), a debugger has taken it over. The routine then overwrites the address-error, illegal-instruction, divide, CHK, TRAPV, trace and Line-F vectors and the level 4–7 interrupt autovectors (the NMI, the programmer's switch, included) with $31000A. The machine crashes on the next exception instead of breaking into the debugger *(code)*.
2. **A ROM escape.** If the byte at $400009 (the low byte of the ROM version word) has its top bit set, the check passes without reading the disk. No ROM of the time had such a version number, so this was probably a way out for later machines *(code)*.
3. **Seek.** A normal `_Read` of 512 bytes at byte 404,480 (block 790, on track 78) from driver −5 (`.Sony`) moves the head near the end of the disk. The data is thrown away *(code)*.
4. **Step.** `CODE2:023A` steps the head one track at a time, up to 20 times, calling a ROM disk routine through the low-memory vector at $22A with the address-mark bytes `D5 AA 96` / `DE AA` until it returns 0. The routine itself is in ROM, so what its result means wasn't established. The two delays that follow use VIA timer 2: 9,360 ticks (12 ms) and 23,400 ticks (30 ms), at 1.28 µs a tick (`CODE2:01F6`) *(code)*.
5. **Measure.** After one more step the routine reads the IWM's data register directly (`CODE2:01CC`, at $DFF9FF). It counts the disk bytes until the next `$AA`, three times in a row:
   - the first count must be 400–799;
   - the second and third must each be 4,900–5,299 *(code)*.

   On an ordinary track `$AA` comes in every address and data mark, never more than 707 bytes apart on these tracks. On the original's track 79 it comes once per revolution, **5,214 bytes apart on the image**, which falls in the window *(code + data)*. The window also catches a copy that writes the sync bytes as plain 8-bit `FF`s: a revolution then holds about 6,250 bytes, too many. Why the first count has to be 400–799 is not clear. It may cover the head settling after the step.
6. **Footprints.** Each count that passes writes a marker byte to RAM: `$FE` to $7FD00, `$FD` to $7FD02 and `$FC` to $7FD04. On a 512K Mac that is the start of the sound buffer, and a 128K Mac mirrors it there too. The check then steps the head once more, waits 12 ms and returns *(code)*.

### What the game does with the result

`main` (`CODE1:053E`) acts on the check four times *(code)*:

| Where | What |
|---|---|
| `CODE1:0560` | First call. The result goes, as 0 or 255, to two start-up routines (`CODE3:0000` and `CODE3:00E6`). They copy it into the top byte of the global flag `-$258(a5)` |
| `CODE1:0572` | A second call whose result is passed to `_UnloadSeg`, which looks like a slip for unloading `CODE2` |
| `CODE1:05C6` | Third call. On a fail it sets the flag to 255 |
| `CODE1:0702`–`073C` | **The footprint test.** If none of the three marker bytes is at $7FD00, $7FD02 or $7FD04, the flag becomes 255. A copy cracked by making `CODE2` return 0 without running it is still caught here |

The flag stays silent at first; it acts later, through a long word read at low-memory $188 (a pointer, `-$254(a5)`, set to $160 + 40 at `CODE1:0544`–`0558`). The two tests are *(code)*:

- **`handle_event` stops taking events** (`CODE1:260C`). With the flag non-zero and the value at $188 at or above 5,283, every event from `_GetNextEvent` is dropped, so the game no longer reacts to the mouse or the keyboard.
- **The enemy ships stop** (`CODE1:38FC`, in `ship_move`). With the flag exactly 255 and the value at $188 above 5,025, the mission's `ship_count` byte (GameState + 1,474) is set to 132. As a signed byte that is −124, so every loop over the ships ends at once.

The penalties come into force some time into play rather than at start-up, so the copy seems to work at first. Which low-memory variable sits at $188 was not established. It is not `Ticks` ($16A). Inside Macintosh lists the keyboard globals in that area, but the address wasn't checked against a reference.

### What the ST has instead

Nothing. The ST program has no counterpart to `CODE2` ([code-comparison.md](code-comparison.md)). The reconstructed source names the XBIOS `Floprd` and the BIOS `Rwabs` calls in `gato.h` but never uses them, and it reads its files only through GEMDOS.
