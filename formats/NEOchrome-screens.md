# T.0, 1.1, P.1: screens (NEOchrome + trailer)

[All file formats](../FORMATS.md)

All multi-byte values are big-endian (68000), unless the page says otherwise. Many files are raw dumps of in-memory C structures; stale pointers and leftover bytes in them are marked *junk*. Status labels and naming conventions are explained in [the index](../FORMATS.md).

Each file is a standard **NEOchrome** image followed by extra data:

- **NEOchrome body (32,128 bytes):**
  - flag (u16)
  - resolution (u16): `T.0` is low (0); `1.1` and `P.1` are medium (1)
  - palette: 16 × u16
  - filename `"        .   "`
  - colour-cycle fields
  - the string `ANvision` at 0x36
  - pixel data at 128
- **Trailer:** a list of chunks, each `[u32 length][payload]`:
  1. **Palette** (length 32): a copy of the 16 colours.
  2. **Palette animation**: u16 frame count (`T.0` 14, `1.1`/`P.1` 2), u16 mode (always 5, meaning unknown), then frames of 40 bytes. Each frame is a u16 delay (20, probably VBLs), 4 × u16 zero, and 15 colours. Every frame of the title screen uses the same 15 colours, rearranged in a different order (not a simple rotation). The result is a colour-cycling shimmer.

The game reads only the palette (32 bytes at offset 4) and the 32,000 pixel bytes at 128; it never reads the trailer. `load_neo_to_screen` (0x2C52) puts `T.0` straight onto the screen; `load_neo` (0x2D04) loads `1.1` (the control room) and `P.1` (the map) into 32 KB buffers as 640 × 200, 2 planes. The colours of `P.1` double as the terrain map: `island_at` (0xA5B8) looks up the pixel at (X ÷ 727 + 22, Y ÷ 1,590), where colour 3 is `TERRAIN_SHOAL`, 0 `TERRAIN_LAND` and 1 or 2 `TERRAIN_WATER`.

`images/` has PNGs of the three screens (low res as is, medium res doubled vertically).
