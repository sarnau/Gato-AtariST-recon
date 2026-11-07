# SHIPLIST: enemy ship roster

[All file formats](../FORMATS.md)

All multi-byte values are big-endian (68000), unless the page says otherwise. Many files are raw dumps of in-memory C structures; stale pointers and leftover bytes in them are marked *junk*. Status labels and naming conventions are explained in [the index](../FORMATS.md).

3,382 bytes, **89 records of 38 bytes** (`ShipListEntry`), exactly 89 × 38. The file was written straight from memory.

| Offset | Size | Field | Status |
|---:|---:|---|---|
| +0 | u32 | **Tonnage** (`tonnage`) | confirmed (PT boats 15–20 t, destroyers 820–2,701 t, merchants 2,746–10,090 t; summed by the Captain's Log) |
| +4 | u16 | 0 | |
| +6 | char[12] | **Name** (`name`), NUL-terminated | confirmed |
| +18 | u32 | Pointer, *junk*. Names of 12 or more characters overwrite it (`Fujikawa Maru` → `...Mar` + `u\0`) | confirmed |
| +22 | u32 ×2 | 0 | |
| +30 | u32 | Pointer, *junk* | |
| +34 | u16 | 0x0007 in all 89 records; never read | unused |
| +36 | u8 | **Ship type** (`type`) | confirmed |
| +37 | u8 | 0x08 in all 89 records; never read | unused |

The constant bytes at +34 and +37, like the stale pointers, are left over from whatever program wrote the file. `GATO.PRG` reads only +0 and +6 (below), so their meaning can't be recovered from the game.

The 12-byte name field is too short for the longer names. In memory the overflow spills into the next field, and the game only ever shows the first 12 characters.

**How the game reads it.** Only the Captain's Log (`show_captains_log`, 0x10774) opens the file, as `ShipList`. For every name that has a sinking date in the name-used table (see GAMEn) it seeks to index × 38, reads one 38-byte record and prints the name (+6) with a class suffix (` - PT`, ` - DS`, ` - FR`, ` - TC`, ` - TK`) worked out from the index, the tonnage (+0), which it adds to "Total tonnage sunk", and the date. No other byte of the record is read.

Type codes, in file order:

| Code | Records | Meaning |
|---:|---|---|
| 6 | 0–24 (25 × *Maru*) | **Freighter** |
| 5 | 25–34 (10 × *Maru*) | **Tanker** |
| 4 | 35–44 | **Troop Carrier** |
| 2 | 45–64 (`T14 #538` …) | **PT Boat** |
| 3 | 65–88 (`Akigumo` …) | **Destroyer** |

The game itself doesn't read this byte. It names ships by **index range**: `ship_class_from_name_index` (0x127B4) maps 0–24 to `FREIGHTER`, 25–34 to `TANKER`, 35–44 to `TROOP_CARRIER`, 45–64 to `PT_BOAT` and 65–88 to `DESTROYER`. The type bytes agree with those ranges. In Ghidra the index is the enum `ShipName` (`FR_AIYO_MARU` = 0 … `DD_UMIKAZE` = 88).

When a mission starts, `assign_ship_name` (0x126D4) starts at the first name of the ship's class (`FR_AIYO_MARU`, `TK_GENYO_MARU`, `TC_AYATOSAN`, `PT_T14_538` or `DD_AKIGUMO`) and takes the first name whose entry in the 89-word "name used" table (saved in GAMEn, below) is 0, marking it −1. If the class's names are all used it runs on into the next class's names, wrapping from 88 to 0, and then resets the ship's class from the index it landed on, so such a ship changes class. Every mission therefore starts with the same names: `T14 #538`, `Akigumo`, `Genyo Maru`, and so on.

Output: `decoded/ships.csv`.
