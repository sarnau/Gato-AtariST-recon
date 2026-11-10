# Macintosh resource sources

These Rez sources are a readable decompilation of the non-code resources in
`../../extracted/Finder.rsrc`.

| File | Resource type | Count |
| --- | --- | ---: |
| `Menus.R` | `MENU` | 8 |
| `Dialogs.R` | `DLOG` | 26 |
| `DialogItemsDecoded.R` | `DITL` | 28 |
| `Icons.R` | `ICON` | 10 |
| `Pictures.R` | `PICT` | 118 |

`Gato.r` is the aggregate build input. The game uses the original classic
dialog format, so `DLOG_RezTemplateVersion` must remain 0. Current Apple
templates otherwise assume the System 7 positioning word and cannot decode
these resources.

Several original `DITL` resources have bytes after their standard item arrays.
Apple's typed DeRez output reports these as “Extra bytes follow” comments.
Those nonstandard trailing bytes are intentionally omitted when Rez compiles
the readable `DialogItemsDecoded.R`; the standard dialog items themselves are
verified after normalizing away those comments.

Run `./verify_resources.sh` to compile the files with Apple's Rez and compare
all 190 non-code resources with the extracted fork. The rebuilt fork and
comparison listings are written under `build/`.
