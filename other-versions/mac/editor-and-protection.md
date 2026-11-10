# Macintosh Gato: the mission editor and the copy protection

[Other versions](../../formats/other-versions.md) · [Mac code against ST code](code-comparison.md)

The Macintosh version (v1.3) has two things the ST port doesn't: a mission
editor and a copy-protection check. The original behavior was established from
the current Ghidra analysis and the retained
[`analysis/disassembly/`](analysis/disassembly/) listings, the readable Rez
sources under [`reconstructed/rsrc/`](reconstructed/rsrc/), and, for the
protection, the bit stream of the original disk under `files/`. The clean editor
and protection model are now compiled and exercised by the reconstruction's
host-side tests; the original application itself has not been run in an
emulator. The protection's ROM calls were identified from Macintosh ROM images.
Statements that come from code alone are marked *(code)*; statements also
confirmed by resources or disk data are marked *(code + data)*.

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

`DLOG`/`DITL` 5010, titled "Mission Creator" (`CODE9:05DE`, button handling
`CODE9:0882`). The clean implementation is `edit_mission_dialog`, with
`update_mission_editor_controls` and the typed dialog text/control helpers in
[`mission_editor_dialog.c`](reconstructed/src/game/mission_editor_dialog.c).
It reads the slot's 264-byte header (`CODE9:0CE8`: offset (n − 1) × 2,200 in
`Mission File`), shows it and writes it back on OK or Edit Ships
(`CODE9:0E42`). Each control sets one header field of the
[`M` record layout](../../formats/M.md#mission-header-264-bytes-missionheader)
*(code)*:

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

`DLOG`/`DITL` 5710, "Ship Editor" (`CODE9:1250`, chart clicks `CODE9:1418`,
dialog items `CODE9:15BC`). These boundaries are reconstructed as
`edit_mission_ships`, `handle_ship_route_click`, and
`handle_ship_editor_dialog_event` in
[`ship_route_editor.c`](reconstructed/src/game/ship_route_editor.c). It is a
small modeless window ("Now Editing…", the current ship and point, a "Loop back
to here." check box, the five class buttons and Next Ship) beside the
patrol-area chart. The ships are edited in order, 1 to the number of ships, and
each starts as a PT boat with no points *(code)*.

- **A click on the chart adds a waypoint** and draws the leg to it. The click's local position (h, v) becomes X = (h − 18) × 909 and Y = v × 909 map units. A click inside the land region is ignored. A click left of h = 18 or right of h = 291 beeps, and so does a 21st point: a route holds at most 20 waypoints, the same as the ST's 21-entry arrays with entry 0 unused.
- **Loop back to here.** sets the ship's `loop_waypoint` to the point just added, the waypoint the ship returns to after its last one.
- **PT Boat, Destroyer, Freighter, Troop Carrier, Tanker** set `ship_class` (0–4).
- **Next Ship** writes the ship's 242-byte slot to `Mission File` (`CODE9:11D0`: (n − 1) × 2,200 + 264 + (ship − 1) × 242), **but only if the ship has at least one point**. It then starts the next ship, or closes the editor after the last one.

The editor has no Back, Cancel or delete. A misplaced point can only be fixed by going through the whole mission again.

**How Mac mission 11 got a ship with no route.** Its header asks for 8 ships and has 8 slots, but slot 8 has a waypoint count of 0 and junk in its first waypoint. That is what the editor leaves when Next Ship is pressed on a ship without a click on the chart: the slot isn't written and keeps its old bytes. In the game, `ship_init` still puts that ship at waypoint 1, far off the map, so the mission can't be finished by sinking all 8 ([missions/mac/mission11.md](../../missions/mac/mission11.md)) *(code + data)*.

## Morse code tutorial

Not an editor, but also Mac-only: Special › Morse code tutorial (`DLOG` 2300 "Morse code message:", `CODE9:03F0`) takes a line of text, and Send plays it as Morse code (`CODE9:048E`, with the letter tables in `CODE9:0EA8` and `0EE2`). The ST's Special menu has no such item.

## The copy protection

`CODE2` is a hand-written assembly routine (no `LINK` frames) that drives the floppy hardware itself. It checks that the original disk has a **specially written track 79 in a fixed position against track 78**. On the disk image, track 79 holds no sectors at all: 5,208 self-sync `FF` bytes of 10 bits each and a single `$AA`, once per revolution.

The complete segment is reconstructed as Motorola 68000 source in
[`copy_protection.s`](reconstructed/src/mac/copy_protection.s). It uses real
instructions for the three A-line traps and for all length-sensitive address
operations; opcodes are not hidden in `dc.w` directives. Assembling it with
vasm optimization disabled reproduces all 766 bytes of the original `CODE2`
resource exactly. A separate host-only model under `reconstructed/tests/`
keeps the hardware command and acceptance-window tests runnable off-target.

The ROM routines it calls were identified in Mac 128K, 512K and Plus ROM images
(version bytes $69 and $75, read from a local emulator checkout; they are not
in this repository). Apple's recovered `SysEqu.Txt` supplies the public system
global names, and the Sony driver hook table supplies `JRdAddr` and `JAdrDisk`.
All 18 referenced CODE2 low-memory locations are typed and named in Ghidra.
The common Apple system model is also installed in every executable segment,
including the canonical `KeyTime` and `KeyRepTime` longs and the separate
descriptive label for Gato's deliberately misaligned long read at `$188`.
The complete tables and evidence are in
[`mac-system-globals.md`](analysis/macintosh-current/mac-system-globals.md) and
[`code2-low-memory.md`](analysis/macintosh-current/code2-low-memory.md).

### Low-memory addresses it uses

| Address | What it is | How it was identified |
|---|---|---|
| $22A | `JRdAddr`, the Sony driver's **read-address** routine: finds an address mark (the bytes A2 points to), returns track, sector and side in D1, D2 and D3, or an error in D0 (−66 to −70) | the Sony driver low-memory hook table begins at $222; `JRdAddr` is its third pointer |
| $252 | `JAdrDisk`, the Sony driver's **address disk** routine: puts the 4 bits of D0 on the IWM's CA2, SEL, CA0 and CA1 lines | the Sony driver low-memory hook table; the Plus ROM's entry is at $4185C4, and the 64K System patch points it at $401B5C |
| $29E | **Key1Trans**, the keyboard translation hook the keyboard interrupt calls | the ROM's keyboard handler jumps through it (64K ROM $401652) |
| $186, $18A | **KeyTime** and **KeyRepTime**, longs set to `Ticks` on a key press (and KeyRepTime on every auto-repeat) | 64K ROM $401628–$40162E, Plus $402684 |

Drive commands are sent as a set-address call followed by a pulse on the strobe line (`CODE2:01BE`), as the ROM's seek routine does. The ROM's seek ($401CAC) shows what the game's three commands mean: **0** sets the step direction towards higher tracks, **1** towards lower tracks, **4** steps one track.

### What the check does

`CODE2:0000` wraps the check. For the duration of the check it points Key1Trans at an `RTS`, so a key pressed during the check goes untranslated. It returns 0 for a pass and 15 for a fail, and `CODE2:02CA`, the entry the game calls, turns that into 0 or 25 *(code)*. The check itself (`CODE2:002C`) runs with interrupts masked:

1. **Debugger trap** (`CODE2:0282`, called three times). If the bus-error vector at $8 doesn't point into ROM (bit 6 of its high word clear, so not $40xxxx), a debugger has taken it over. The routine then overwrites the address-error, illegal-instruction, divide, CHK, TRAPV, trace and Line-F vectors and the level 4–7 interrupt autovectors (the NMI, the programmer's switch, included) with $31000A. The machine crashes on the next exception instead of breaking into the debugger *(code)*.
2. **A ROM escape.** If the byte at $400009 (the low byte of the ROM version word) has its top bit set, the check passes without reading the disk. The 64K and Plus ROMs hold $69 and $75 there, so this was probably a way out for later machines *(code + ROM)*.
3. **Seek.** A normal `_Read` of 512 bytes at byte 404,480 (block 790, on track 78) from driver −5 (`.Sony`) moves the head to track 78. The data is thrown away *(code)*.
4. **Find sector 0** (`CODE2:023A`). It sets the step direction to lower tracks (no step) and reads address fields on track 78, up to 20, until one has sector number 0. This puts the program at a known point of the revolution: just past sector 0's address mark *(code + ROM)*.
5. **Step to track 79.** Direction towards higher tracks, one step, then two waits on VIA timer 2: 9,360 and 23,400 ticks of 1.28 µs, 12 ms and 30 ms (`CODE2:01F6`) *(code)*.
6. **Measure** (`CODE2:01CC`). It reads the IWM's `q6L` data register directly
   (at $DFF9FF) and counts the disk bytes until the next `$AA`, three times in a row:
   - the first count must be 400–799;
   - the second and third must each be 4,900–5,299 *(code)*.

   The second and third counts are one revolution of track 79. On an ordinary track `$AA` comes in every address and data mark, never more than 707 bytes apart on these tracks. On the original's track 79 it comes once per revolution, **5,214 bytes apart on the image**. A copy that writes the sync bytes as plain 8-bit `FF`s gets about 6,250 bytes to a revolution, too many *(code + data)*.

   The first count checks **where** the `$AA` sits: it has to come 400–799 bytes after the wait, so at a fixed angle behind sector 0 of track 78. With a revolution of about 100 ms on these tracks (50,035 bit cells of 2 µs) and the 42 ms of waits, that is 0.50–0.58 of a revolution after sector 0's address mark. On the image the `$AA` lies **0.535 of a revolution** after it. That would be a count of about 575, in the middle of the window, assuming the image keeps the two tracks' relative position *(code + data)*. A copier that writes each track on its own, without lining it up with the one before, fails this test even if it gets track 79 itself right.
7. **Footprints.** Each count that passes writes a marker byte to RAM: `$FE` to $7FD00, `$FD` to $7FD02 and `$FC` to $7FD04. On a 512K Mac that is the start of the sound buffer, and a 128K Mac mirrors it there too. The check then sets the direction to lower tracks, steps back to track 78, waits 12 ms and returns *(code)*.

### What the game does with the result

`main` (`CODE1:053E`) calls the check twice, unloads its segment after the
first call, and later validates its three RAM footprints *(code)*:

| Where | What |
|---|---|
| `CODE1:0560` | First call. The result becomes a Boolean passed to the window and intro initialization (`CODE3:0000` and `CODE3:00E6`), which store it in the global flag at `-$258(a5)` |
| `CODE1:0572` | `_UnloadSeg` receives the protection entry-point address. This unloads `CODE2`; it is not another protection call |
| `CODE1:05C6` | Second call. On a failure it sets the global flag to 255 |
| `CODE1:0702`–`073C` | **The footprint test.** If none of the three marker bytes is at $7FD00, $7FD02 or $7FD04, the flag becomes 255. A copy cracked by making `CODE2` return 0 without running it is still caught here |

The flag acts later, through the long word at $188 (a pointer, `-$254(a5)`, set to $160 + 40 at `CODE1:0544`–`0558`). The two tests are *(code)*:

- **`handle_event` stops taking events** (`CODE1:260C`). With the flag non-zero and the value at $188 at or above 5,283, every event from `_GetNextEvent` is dropped, so the game no longer reacts to the mouse or the keyboard.
- **The enemy ships stop** (`CODE1:38FC`, in `ship_move`). With the flag exactly 255 and the value at $188 above 5,025, the mission's `ship_count` byte (GameState + 1,474) is set to 132. As a signed byte that is −124, so every loop over the ships ends at once.

**What $188 holds.** It lies in the middle of two keyboard variables: the long at $188 is the low half of KeyTime followed by the high half of KeyRepTime, that is (KeyTime mod 65,536) × 65,536 + KeyRepTime ÷ 65,536. Both comparisons are signed. The consequences:

- **Before the first key press** since the Mac was switched on, both variables are 0, so the value is 0 and **nothing happens**. A copy works for as long as it is played with the mouse alone.
- **After a key press**, the value is huge: positive if the press came while `Ticks` mod 65,536 was 1–32,767, negative if it was 32,768–65,535. `Ticks` counts 60ths of a second, so that is the first or the second 9.1 minutes of every 18.2 minutes since start-up.
  - If the value is positive, **both penalties start at once**: the game ignores the mouse and keyboard, and the ships stop.
  - If it is negative, nothing happens until a later key press lands in a positive half.

  Gato takes keyboard shortcuts, so a copy freezes, at random, soon after the player starts typing.

The two thresholds look like tick counts: 5,283 and 5,025 ticks are 88 and 84 seconds. They fit a counter like `Ticks` ($16A, 10 bytes after $160) better than the keyboard variables the code actually reads. This is a guess.

### What the ST has instead

Nothing. The ST program has no counterpart to `CODE2` ([code-comparison.md](code-comparison.md)). The reconstructed source names the XBIOS `Floprd` and the BIOS `Rwabs` calls in `gato.h` but never uses them, and it reads its files only through GEMDOS.

## Reconstructed-source verification

The editor and protection conclusions are no longer based only on decompiler
output:

- `test_mission_editor_dialog.c` checks DLOG 5010 field selection, control
  state, save, cancel and Edit Ships behavior.
- `test_ship_route_editor.c` checks the 909-unit coordinate conversion,
  waypoint limit, class selection, looping, slot writes and completion path.
- `test_copy_protection.c` checks pass/fail boundaries, drive commands, VIA
  delays and all three footprint bytes.
- `verify_code2_assembly.py` assembles `copy_protection.s` and compares every
  byte with the extracted original segment.
- `test_main_startup.c`, `test_event.c`, and `test_ship_move.c` check the
  start-up calls, footprint fallback and the two delayed failure penalties.
- `reconstructed/rsrc/verify_resources.sh` rebuilds and compares all 190
  non-code `MENU`, `DLOG`, `DITL`, `ICON`, and `PICT` resources.

All of these are run by [`reconstructed/test.sh`](reconstructed/test.sh).
