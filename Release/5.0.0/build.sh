#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT"
CXX_BIN="${CXX:-g++}"

if ! command -v "$CXX_BIN" >/dev/null 2>&1; then
    echo "Error: g++ was not found. Install the C++ compiler first."
    case "$(uname -s)" in
        Darwin) echo "macOS: xcode-select --install" ;;
        *) echo "Debian/Ubuntu/Linux Mint: sudo apt install g++" ;;
    esac
    exit 1
fi

mkdir -p build
SOURCES=(main.cpp mini/*.cpp)
if [[ "$(uname -s)" == "Darwin" ]]; then
    "$CXX_BIN" -std=c++17 -O2 -Wall -Wextra "${SOURCES[@]}" -o build/mini
else
    "$CXX_BIN" -std=c++17 -O2 -Wall -Wextra "${SOURCES[@]}" -o build/mini -ldl
fi

echo "Build successful: $ROOT/build/mini"
