# Gato data file formats

The formats of the data files in `extracted/GATO/`. [`tools/gato_dump.py`](tools/gato_dump.py) decodes them into `decoded/`:

```
python3 tools/gato_dump.py extracted/GATO decoded
```

All multi-byte values are big-endian (68000), **except the vector graphics files, which are little-endian**.

Many files are raw dumps of in-memory C structures. They contain stale pointers (`0x0007xxxx`, `0x0040xxxx`) and leftover bytes from earlier strings. These carry no meaning and are marked *junk* on the pages.

Status labels:

- **confirmed**: checked against the data in several independent ways.
- **inferred**: consistent with the data, but not proven.
- **unused**: the game never reads it, so its meaning can't be recovered.
- **unknown**: not decoded.

Field names in `code` are those of the Ghidra project ([`tools/ghidra_types.py`](tools/ghidra_types.py), exported to [`reconstructed/src/gato.h`](reconstructed/src/gato.h)). The data files are read through small Mac-style wrappers: `FSOpen` is `open(name, O_RAW|O_RDWR)`, `FSRead`/`FSWrite` are `read`/`write`, and `SetFPos(fd, fsFromStart, n)` is `lseek(fd, n, SEEK_SET)`.

## The formats

One page per format:

| File | Format | Page |
|---|---|---|
| `SHIPLIST` | 89 records of 38 bytes: the enemy ship names and tonnages | [formats/SHIPLIST.md](formats/SHIPLIST.md) |
| `M` | 20 missions of 2,200 bytes: orders, header and 8 ship slots with routes | [formats/M.md](formats/M.md) |
| `SHIPS.GEP`, `C1.GEX`, `C2.GEX` | GEM VDI metafile streams, little-endian: ship and island pictures, cracked glass | [formats/GEM-metafiles.md](formats/GEM-metafiles.md) |
| `T.0`, `1.1`, `P.1` | NEOchrome pictures with a trailer: title, control room, map (also the terrain map) | [formats/NEOchrome-screens.md](formats/NEOchrome-screens.md) |
| `GAME0`–`GAME5` | Saved games: seven memory blocks, 3,982 bytes | [formats/GAMEn.md](formats/GAMEn.md) |

How these formats look in the MS-DOS, Macintosh, Commodore 64 and Atari 8-bit versions: [formats/other-versions.md](formats/other-versions.md). In short, the ST's data files are the Macintosh version's.

## Other files

These are standard formats and are not documented here:

| File | Format |
|---|---|
| `GATORSC.RSC` | Standard GEM resource file: menus, dialogs, settings. Loaded with `rsrc_load` (`load_resource_file`, 0x21E0) |
| `H` | Plain ASCII text with CR LF line endings: Gato-class history (Special menu, `show_history`). The game reads the first 3,786 bytes, one less than the file |
| `DESKTOP.INF` | Standard GEM desktop settings |
| `GATO.PRG` | GEMDOS executable, see [ANALYSIS.md](ANALYSIS.md) |
