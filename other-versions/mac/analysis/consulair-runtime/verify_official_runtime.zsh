#!/bin/zsh
set -eu

here=${0:a:h}
mac_root=${here:h:h}
source_file="$here/source/extracted/Mac C Toolkit/text/Math.asm"
code1="$mac_root/analysis/segments/CODE1.bin"
out_dir="$here/comparison"
assembler=${VASM:-vasmm68k_mot}

mkdir -p "$out_dir"

# Translate only MDS assembler dialect choices. The instructions and labels
# remain those in the recovered official Math.asm source:
# - MDS @ labels become vasm local labels;
# - the TEMP1 register equate is expanded to D7;
# - unsuffixed external BRA uses MDS's PC-relative JMP encoding;
# - MDS chooses word conditional branches and quick +/-1 encodings.
"$assembler" -no-opt -m68000 -Fbin -quiet \
  -o "$out_dir/Math-multiply.bin" \
  <(sed -n '1,65p' "$source_file" | sed \
    -e '/^XDEF/d' \
    -e '/^TEMP1/d' \
    -e 's/TEMP1/D7/g' \
    -e 's/@\([0-9]\)/.L\1/g' \
    -e 's/^\([[:space:]]*\)BRA[[:space:]]\(\.L[0-9]\)/\1JMP \2(PC)/' \
    -e 's/^\([[:space:]]*B[A-Z]*\)[[:space:]]\(\.L[0-9]\)/\1.W \2/')

"$assembler" -no-opt -m68000 -Fbin -quiet \
  -o "$out_dir/Math-divide.bin" \
  <(sed -n '66,$p' "$source_file" | sed \
    -e '/^XDEF/d' \
    -e '/^TEMP1/d' \
    -e 's/TEMP1/D7/g' \
    -e 's/@\([0-9]\)/.L\1/g' \
    -e 's/^\([[:space:]]*\)BRA[[:space:]]\(\.L[0-9]\)/\1JMP \2(PC)/' \
    -e 's/^\([[:space:]]*B[A-Z]*\)[[:space:]]\(\.L[0-9]\)/\1.W \2/' \
    -e 's/ADD #1,/ADDQ #1,/' \
    -e 's/SUB #1,/SUBQ #1,/')

cmp -s <(dd if="$code1" bs=1 skip=$((0x138)) count=64 2>/dev/null) \
  "$out_dir/Math-multiply.bin"
cmp -s <(dd if="$code1" bs=1 skip=$((0x178)) count=118 2>/dev/null) \
  "$out_dir/Math-divide.bin"

echo 'official Math.asm matches CODE1 bytes $0138-$01ed exactly'
shasum -a 256 "$out_dir/Math-multiply.bin" "$out_dir/Math-divide.bin"
