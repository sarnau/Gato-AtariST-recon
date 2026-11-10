# Macintosh Gato 1.3 reconstruction

This directory contains only source recovered from the Macintosh application
in `extracted/Finder.rsrc`. It deliberately does **not** use the Atari ST
reconstruction as a source-code baseline.

An earlier attempt copied the Atari `reconstructed/src` tree here and patched a
few constants. That was invalid: it introduced GEM, AES, VDI, XBIOS, NEO screen
and Atari runtime code which does not exist in the Mac binary. Those files have
been removed.

## Recovered source

- `src/`: the clean C89 reconstruction of all 160 application functions that
  originated in C, with native Macintosh Toolbox types, packed data layouts,
  resource IDs, and the register-derived public prototypes.
- `src/mac/copy_protection.s`: instruction-level Motorola 68000 source for the
  complete hand-written CODE2 track-79 verification segment. Assembled with
  optimization disabled, it matches all 766 original bytes exactly; A-line
  traps use `linea` mnemonics rather than data directives.
- `data/ship-list.tsv`: all 89 decoded `Ship List` records, including class,
  tonnage, reserved word, displayed name, and the exact bytes after the name's
  NUL terminator. `tools/decode_ship_list.py` rebuilds the original data file
  losslessly.
- `data/missions/` and `data/saves/`: readable JSON for all 30 fixed-size
  mission records and all six save templates. `tools/decode_game_data.py`
  round-trips every byte, including reserved fields and each save file's
  13-byte trailer; the adjacent TSV files provide compact indexes.
- `data/code-resources/`: complete readable decodes of CODE 0's 136-slot A5
  jump/external-symbol table and CODE 255's 35 initialized-global records.
  `tools/decode_code_resources.py` rebuilds both resources byte-for-byte.
- `data/sounds/`: semantic JSON decodes and playable WAV/AIFF previews for all
  13 original Sound Driver command buffers. The nine `swMode` records preserve
  their count/amplitude/duration triplets; the four `ffMode` records preserve
  their original FreeWave bytes and 16.16 sampling counts.
- `data/resource-manifest.json`, `.tsv`, and `.md`: a generated C/Rez ID audit
  covering all 190 resources, their symbolic IDs, source references, duplicate
  checks, and DLOG/DITL pairing.
- `data/media-validation.json`: original-segment locations and formats for all
  13 recovered sound records, plus the graphics-validation totals.
- `src/gato.h`: all 24 packed structures and 24 enums whose Macintosh offsets
  or values have been established, including the complete 3,416-byte `Sub` and
  3,658-byte `GameState` layouts.
- `src/mac_toolbox.h`: direct classic Macintosh Toolbox types and calls seen in
  the application. There are no GEM/VDI compatibility declarations.
- `rsrc/`: readable Rez sources for all 190 non-code resources in
  `extracted/Finder.rsrc`.

The nine non-application boundaries are supplied from the official Consulair
runtime sources through `src/mac/consulair_runtime.asm`, not duplicated as
invented application C. See `reconstruction-status.md` for the exact ledger.

## Binary evidence

The sibling `analysis/` directory contains exact extracted CODE payloads,
annotated 68000 listings and Ghidra exports for all 15 segments. The listings
resolve Consulair jump-table calls and name Macintosh A-line traps. The
`*_nop.c` files are analysis aids only: decoded Toolbox trap words were replaced
by same-size NOPs in derivative binaries so Ghidra could follow the surrounding
control flow. Canonical segment binaries were not modified.

## Tests

Run `./test.sh`. It checks:

- startup sequencing, simulation, rendering, input, menus, dialogs, mission
  editing, save files, sound, and copy-protection behavior;
- integer square roots and the four-byte swap;
- 264-byte `MissionHeader` and 242-byte `ShipSlot` layouts and key offsets;
- mission/ship editor transformations;
- copy-protection pass and failure thresholds, plus a byte-exact assembly
  comparison against the original CODE2 resource;
- lossless decoding and rebuilding of all 89 `Ship List` records;
- lossless decoding and rebuilding of all 30 missions and all six complete
  3,996-byte save templates;
- integration of the nine CODE1 runtime boundaries from the official
  Consulair `DeskMacCLib.Asm`, `initglobals.asm`, and `Math.asm` sources;
- semantic decoding of all 13 Sound Driver records into JSON and playable
  WAV/AIFF previews;
- one-to-one C/Rez resource-ID checks, duplicate detection, and DLOG/DITL
  pairing across all 190 resources;
- C/Pascal strings, rectangle copying and TickCount delay;
- the CODE14 loss/hit animations, the distinct 16-byte submarine-loss command,
  and 520-byte sampled ship explosion;
- QuickDraw collision and click-region construction;
- a Rez round trip of all 190 `DITL`, `DLOG`, `ICON`, `MENU`, and `PICT`
  resources;
- pixel-exact rendering of all 118 `PICT`s, all 10 `ICON`s, and the startup
  screen from both the original and rebuilt resource forks, plus exact matches
  for all 13 embedded sound records against their original CODE segments;
- C89 syntax; and
- absence of Atari APIs and artifacts in `src/`.

Shared Atari/Mac logic was used only as corroborating evidence for names and
semantics; the promoted code follows the Macintosh instructions, constants,
field offsets, resources, register ABI, and Toolbox traps.

The save layout now identifies its leading 242 bytes as an unreferenced legacy
`ShipSlot` record rather than generic reserved data. Other gaps are explicitly
named padding, unused storage, or opaque legacy storage according to the Mac
access and file-value audit.
