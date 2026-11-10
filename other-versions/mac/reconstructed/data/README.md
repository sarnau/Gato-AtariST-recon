# Decoded Macintosh game data

These files are readable, lossless views of the original external data files
under `../../extracted/`:

- `ship-list.tsv`: 89 fixed 38-byte ship-name records.
- `missions/mission-01.json` through `mission-30.json`: the 30 fixed 2,200-byte
  mission records, each containing a 264-byte header and eight 242-byte ships.
- `saves/game-0.json` through `game-5.json`: all six 3,996-byte save templates,
  including the 3,658-byte game state and the exact 13-byte file trailer.
- `mission-summary.tsv` and `save-summary.tsv`: compact indexes for browsing.
- `media-validation.json`: exact original CODE matches for all recovered sound
  records and totals for the pixel-validated graphics.

Run `../tools/decode_ship_list.py --verify` and
`../tools/decode_game_data.py --verify` from any directory to rebuild the
original byte streams in memory and require exact equality.
