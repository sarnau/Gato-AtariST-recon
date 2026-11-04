#!/bin/sh
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
python3 "$HERE/prepare_lc304.py"
sh "$HERE/../tools/lcrun.sh" "$HERE/lc304"
if grep -Eq ' Error [0-9]+:' "$HERE/lc304/ERR.TXT"; then
    echo "Lattice compilation failed; see $HERE/lc304/ERR.TXT" >&2
    exit 1
fi
grep -q 'TOTAL ERRORS    0' "$HERE/lc304/GATO.MAP"
test -s "$HERE/lc304/GATO.PRG"
echo "Lattice C 3.04 build passed: $HERE/lc304/GATO.PRG"
