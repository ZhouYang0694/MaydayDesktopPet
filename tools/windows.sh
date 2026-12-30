#!/usr/bin/env bash
# Build an x64 program and an independent smoke test with the same native UI.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build/generated
python3 tools/catalog.py build/generated/Collection.inc
python3 tools/windows_resources.py build/Mayday.res
app=("${ZIG:-zig}" c++ -target x86_64-windows-gnu -std=c++17 -O2 -g0 -Wall -Wextra -Werror
    -Wno-unused-parameter -Wno-missing-field-initializers -Ibuild/generated
    windows/Application.cpp windows/PetWindow.cpp windows/Panels.cpp
    build/Mayday.res -lgdiplus -luser32 -lgdi32 -lshell32 -lole32 -lcomctl32 -lshcore -luuid -s)
"${app[@]}" windows/Main.cpp -Wl,--subsystem,windows -o build/Mayday.exe
"${app[@]}" tests/Windows.cpp -Wl,--subsystem,console -o build/WindowsCheck.exe
