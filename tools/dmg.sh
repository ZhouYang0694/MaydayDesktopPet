#!/usr/bin/env bash
# Run after tools/build.sh mac or tools/build.sh all.
set -euo pipefail
cd "$(dirname "$0")/.."
staging=$(cat build/latest-mac)
[[ "$staging" == "$PWD"/build/universal.* && -L "$staging/Applications" ]]
app="$staging/五月之约.app"
codesign --verify --all-architectures --strict --verbose=2 "$app"
python3 tests/Collection.py "$app/Contents/Resources/media"
output=dist/MaydayDesktopPet-2.0.0-macOS-universal.dmg
hdiutil create -ov -format UDZO -fs HFS+ -volname "五月之约" -srcfolder "$staging" "$output"
hdiutil verify "$output"
echo "$output"
