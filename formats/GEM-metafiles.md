# SHIPS.GEP, C1.GEX, C2.GEX: vector graphics

[All file formats](../FORMATS.md)

All multi-byte values are big-endian (68000), unless the page says otherwise. Many files are raw dumps of in-memory C structures; stale pointers and leftover bytes in them are marked *junk*. Status labels and naming conventions are explained in [the index](../FORMATS.md).

These are headerless **GEM VDI metafile** record streams, stored **little-endian** (probably carried over from a PC version); the loaders byte-swap each 16-bit word after reading (`swap_word_bytes`). Each record is:

| Word | Field |
|---|---|
| 0 | VDI opcode |
| 1 | Number of points (`ptsin` pairs) |
| 2 | Number of integers (`intin`) |
| 3 | Sub-opcode / tag: 1, 99 or 100. For opcode 11 (GDP) it is the GDP function, 1 = `v_bar`. `draw_metafile` (0xE6C) skips every record tagged 100 (the attribute preamble of `C1.GEX`/`C2.GEX`). 1 versus 99 on other opcodes makes no difference |
| … | `ptsin` as signed x,y pairs, then `intin` |

A word of `0xFFFF` ends a picture. In `SHIPS.GEP` each picture ends with two of them (`FF FF FF FF`, which is what `unpack_picture` splits the file on); `C1.GEX` and `C2.GEX` end with one.

Opcodes used:

- **Drawing:** 6 `v_pline`, 9 `v_fillarea`, 11 GDP (bar)
- **Attributes:** 15–25 line, marker and fill style, colour and width; 32 `vswr_mode`; 39 `vst_alignment`; 104 `vsf_perimeter`; 106–108 text effects and line ends
- **Text:** 13 `vst_rotation`

13, 18–20 and 39 occur only in the skipped tag-100 records of `C1.GEX`/`C2.GEX`.

Coordinates are in a virtual space of about 0–12,800 by 0–3,600, with y pointing down. On loading, `metafile_bounds` (0x1E50) scales the points in place (x ÷ 20, y ÷ 40) and works out the frame; `draw_metafile` then scales the picture into the target rectangle.

| File | Pictures | Content |
|---|---:|---|
| `SHIPS.GEP` | 66 | 0–41: ship views for the periscope, 7 per class. 42–53: 12 island skylines (wide, low profiles). 54–65: the same 12 islands seen from above, for the quadrant chart. See below |
| `C1.GEX` | 1 | Cracked glass over a damaged dial (`pic_cracked_gauge`), 85 records |
| `C2.GEX` | 1 | Crack across the periscope view when the sub is lost (`pic_cracked_view`), 180 records |

`load_ship_and_island_pictures` (0xE1CA) reads `ships.gep` in one go (up to 56,050 bytes); `load_gex_picture` (0x18A4) reads `c1.gex` and `c2.gex` (up to 10,000 bytes each).

Output: one SVG per picture in `decoded/shapes/`, numbered like the pictures here: `SHIPS_GEP_00.svg` … `SHIPS_GEP_65.svg`, `C1_GEX_00.svg`, `C2_GEX_00.svg`.

**How the game uses SHIPS.GEP** *(load_ship_and_island_pictures, generate_mirrored_ship_views)*. The pictures go into two tables:
- `view_pictures[84]`: what the periscope draws, indexed by a `ViewPicture`.
- `chart_pictures[18]`: the islands seen from above, for the quadrant chart.

The details:
- **Ships:** the periscope shows `view_pictures[class × 12 + aspect]`. The aspect is the ship's course relative to the line of sight in 30° steps, 0 = heading away, 6 = coming towards you. Classes are 0 PT boat, 1 destroyer, 2 freighter, 3 troop carrier, 4 tanker, 5 subtender.
  - The file holds 7 views per class: aspect 0, then 6–11 (180°–330°).
  - The game builds aspects 1–5 by mirroring aspects 11–7.
  - The destroyer is the exception: its pictures #7–13 are aspects 0, 3, 6, 7, 8, 10 and 11, and the rest are mirrored.
- **Islands:** the 12 islands lie in quadrants 2, 4, 5, 6, 9, 10, 11, 13, 14, 16, 18 and 19, in that order (`island_rects` and `island_quadrants` use the same order). Pictures 42–53 are their skylines, which go to `view_pictures[72..83]`; the periscope lists an island as 72 + its number. Pictures 54–65 are the views from above, in 12 of the 18 `chart_pictures` slots.
- **The periscope list** (`view_object[10]`) holds these `ViewPicture` values, named `VIEW_PT_000` … `VIEW_SUB_TENDER_330` and `VIEW_ISLAND_Q2` … `VIEW_ISLAND_Q19`. It has only 10 entries; nothing in the code stops it overflowing if more than 10 ships and islands are in view at once.

`decoded/gallery.html` labels every picture this way.
