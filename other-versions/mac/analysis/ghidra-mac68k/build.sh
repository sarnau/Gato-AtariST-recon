#!/usr/bin/env bash
set -euo pipefail

here="$(cd "$(dirname "$0")" && pwd)"
ghidra_dir="${GHIDRA_INSTALL_DIR:-/Applications/Ghidra.app/Contents/Resources/ghidra}"
languages="$here/data/languages"
dist="$here/dist"

python3 "$here/generate_traps.py"
"$ghidra_dir/support/sleigh" "$languages/mac68000.slaspec"

rm -rf "$dist"
mkdir -p "$dist/Mac68K"
cp "$here/Module.manifest" "$dist/Mac68K/"
cp "$here/extension.properties" "$dist/Mac68K/"
cp -R "$here/data" "$dist/Mac68K/"
cp "$here/README.md" "$dist/Mac68K/"

(
    cd "$dist"
    zip -qr "$here/Mac68K-1.0.0.zip" Mac68K
)

echo "built $languages/mac68000.sla"
echo "packaged $here/Mac68K-1.0.0.zip"

