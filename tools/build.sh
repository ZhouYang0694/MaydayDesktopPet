#!/usr/bin/env bash
# All media is generated from the checked-in illustrations. No reference photos.
set -euo pipefail
cd "$(dirname "$0")/.."
target=${1:-mac}
case "$target" in
    mac|windows|all|media|test|icon) ;;
    *) echo "usage: $0 mac|windows|all|media|test|icon" >&2; exit 2 ;;
esac
mkdir -p build/generated dist
base=(-std=c++17 -O2 -Wall -Wextra -Werror -Wno-unused-parameter -Ibuild/generated)
native=("${base[@]}" -fobjc-arc -mmacosx-version-min=12.0 -framework AppKit -framework CoreText -framework ImageIO -framework QuartzCore)
shell=(macos/PetView.mm macos/Picker.mm macos/Panels.mm macos/Shelf.mm)
if [[ "$target" == icon ]]; then
    clang++ "${native[@]}" artwork/icon/Icon.mm -o build/iconc
    build/iconc build/icon
    iconutil -c icns build/icon/Mayday.iconset -o build/icon/Mayday.icns
    python3 tools/ico.py build/icon
    exit 0
fi
python3 tools/catalog.py build/generated/Collection.inc
clang++ "${native[@]}" artwork/studio/Compile.mm -o build/artc
build/artc build/media blue artwork/characters/*.png artwork/originals/*.png
clang++ "${native[@]}" tools/Cards.mm -o build/cards
build/cards build/media dist/五月之约-场景名片.pdf
python3 -B tests/Collection.py build/media
clang++ "${base[@]}" tests/Engine.cpp -o build/test-engine
build/test-engine build/media
clang++ "${native[@]}" -framework PDFKit tests/Album.mm -o build/test-album
build/test-album dist/五月之约-场景名片.pdf build/media
if [[ "$target" == test ]]; then
    clang++ "${native[@]}" "${shell[@]}" tests/Mac.mm -o build/test-mac
    build/test-mac "$PWD/build/media" "$PWD/build/review"
fi
if [[ "$target" == test || "$target" == all ]]; then
    clang++ "${native[@]}" tests/Footprint.mm -o build/footprint
    build/footprint build/media --all > build/footprint.csv
fi
if [[ "$target" == mac || "$target" == all ]]; then
    # Use a fresh, isolated staging directory. Never overwrite an installed copy.
    staging=$(mktemp -d "$PWD/build/universal.XXXXXXXX")
    app="$staging/五月之约.app"
    mkdir -p "$app/Contents/MacOS" "$app/Contents/Resources"
    clang++ "${native[@]}" -arch arm64 -arch x86_64 "${shell[@]}" macos/Main.mm -o "$app/Contents/MacOS/Mayday"
    cp macos/Info.plist "$app/Contents/Info.plist"
    cp artwork/icon/Mayday.icns LICENSE ARTWORK.md "$app/Contents/Resources/"
    cp -R build/media "$app/Contents/Resources/"
    plutil -lint "$app/Contents/Info.plist"
    arches=$(lipo -archs "$app/Contents/MacOS/Mayday")
    [[ " $arches " == *" arm64 "* && " $arches " == *" x86_64 "* ]]
    codesign --force --timestamp=none --sign - "$app"
    codesign --verify --all-architectures --strict --verbose=2 "$app"
    ln -s /Applications "$staging/Applications"
    printf '%s\n' "$staging" > build/latest-mac
    echo "$app"
fi
if [[ "$target" == windows || "$target" == all ]]; then
    bash tools/windows.sh
    python3 -B tests/Windows.py build/Mayday.exe
fi
