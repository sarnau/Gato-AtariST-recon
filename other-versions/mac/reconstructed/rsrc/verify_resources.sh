#!/bin/sh
set -eu

source_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
fork="$source_dir/../../extracted/Finder.rsrc"
build="$source_dir/build"
sdk=$(xcrun --show-sdk-path)
carbon="$sdk/System/Library/Frameworks/Carbon.framework/Versions/A/Headers/Carbon.r"

mkdir -p "$build"
rm -f "$build/Gato.rsrc"
Rez -useDF -isysroot "$sdk" -i "$source_dir" \
  "$source_dir/Gato.r" -o "$build/Gato.rsrc"

for type in MENU DLOG ICON PICT; do
  DeRez -useDF -e -d DLOG_RezTemplateVersion=0 -isysroot "$sdk" \
    "$fork" "$carbon" -only "$type" > "$build/original-$type.R"
  DeRez -useDF -e -d DLOG_RezTemplateVersion=0 -isysroot "$sdk" \
    "$build/Gato.rsrc" "$carbon" -only "$type" > "$build/rebuilt-$type.R"
  cmp "$build/original-$type.R" "$build/rebuilt-$type.R"
done

DeRez -useDF -e -d DLOG_RezTemplateVersion=0 -isysroot "$sdk" \
  "$fork" "$carbon" -only DITL > "$build/original-DITL.R"
DeRez -useDF -e -d DLOG_RezTemplateVersion=0 -isysroot "$sdk" \
  "$build/Gato.rsrc" "$carbon" -only DITL > "$build/rebuilt-DITL.R"
LC_ALL=C awk '
  /\/\*\*\*\*\*\* Extra bytes follow\.\.\. \*\*\*\*\*\*\// { skip = 1; next }
  skip && /^};/ { skip = 0; print; next }
  !skip { print }
' "$build/original-DITL.R" > "$build/original-DITL-standard.R"
cmp "$build/original-DITL-standard.R" "$build/rebuilt-DITL.R"

original_count=$(DeRez -useDF "$fork" | LC_ALL=C awk '/^data / { count++ } END { print count }')
rebuilt_count=$(DeRez -useDF "$build/Gato.rsrc" | LC_ALL=C awk '/^data / { count++ } END { print count }')
test "$original_count" -eq 207
test "$rebuilt_count" -eq 190
echo "Verified $rebuilt_count non-code Macintosh resources."
