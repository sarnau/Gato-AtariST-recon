#!/bin/sh
# The Lattice build with GATO_TIMED_DELAYS (see gato.h), into lc304-timed/. src/ is left alone: the define
# goes into the generated lc304/HEADERS/GATO.H, and _MNEED in lc304/GLOBALS.C is lowered by the 150 bytes
# delay_loop adds, so that GATORSC.RSC still loads at $74472 (difftest.py checks it). The generated files
# have CRLF line ends, so the patterns are not anchored at the end. Then lc304/ is built again as it was.
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
python3 "$HERE/prepare_lc304.py"
sed -i '' 's|^/\* #define GATO_TIMED_DELAYS \*/|#define GATO_TIMED_DELAYS|' "$HERE/lc304/HEADERS/GATO.H"
sed -i '' 's|^int _MNEED = 287608;|int _MNEED = 287458;|' "$HERE/lc304/GLOBALS.C"
grep -q '^#define GATO_TIMED_DELAYS' "$HERE/lc304/HEADERS/GATO.H"
grep -q '^int _MNEED = 287458;' "$HERE/lc304/GLOBALS.C"
sh "$HERE/../tools/lcrun.sh" "$HERE/lc304"
grep -q 'TOTAL ERRORS    0' "$HERE/lc304/GATO.MAP"
mkdir -p "$HERE/lc304-timed"
cp "$HERE/lc304/GATO.PRG" "$HERE/lc304/GATO.MAP" "$HERE/lc304/ERR.TXT" "$HERE/lc304-timed/"
sh "$HERE/build_lc304.sh"
echo "timed build: $HERE/lc304-timed/GATO.PRG"
