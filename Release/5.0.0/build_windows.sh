#!/usr/bin/env bash
# Cross-compile Mini for 64-bit Windows from Linux (no Windows g++ required).
set -Eeuo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT"

TARGET="${MINGW_TARGET:-x86_64-w64-mingw32}"
CXX_BIN="${MINGW_CXX:-${TARGET}-g++}"
OUT_DIR="${WINDOWS_BUILD_DIR:-build/windows}"
OUT_EXE="$OUT_DIR/mini.exe"

say_error() {
    printf '\n[build_windows] ERROR: %s\n' "$*" >&2
}

if ! command -v "$CXX_BIN" >/dev/null 2>&1; then
    say_error "MinGW-w64 cross-compiler was not found: $CXX_BIN"
    cat >&2 <<'HELP'
Install a Windows cross-compiler on this Linux machine (one-time setup):

  Ubuntu / Debian / Linux Mint:
    sudo apt update
    sudo apt install g++-mingw-w64-x86-64

  Fedora:
    sudo dnf install mingw64-gcc-c++

  Arch Linux:
    sudo pacman -S mingw-w64-gcc

Then run this script again. You do NOT need to install or update g++ on Windows.
HELP
    exit 127
fi

TRIPLE="$($CXX_BIN -dumpmachine 2>/dev/null || true)"
if [[ "$TRIPLE" != *mingw* && "$TRIPLE" != *windows* ]]; then
    say_error "'$CXX_BIN' does not appear to target Windows (compiler target: ${TRIPLE:-unknown})."
    say_error "Set MINGW_CXX to a MinGW-w64 compiler, for example: MINGW_CXX=x86_64-w64-mingw32-g++ ./build_windows.sh"
    exit 2
fi

mkdir -p "$OUT_DIR"
PROBE_DIR="$(mktemp -d "$OUT_DIR/.filesystem-check.XXXXXX")"
trap 'rm -rf "$PROBE_DIR"' EXIT
PROBE_SRC="$PROBE_DIR/filesystem_probe.cpp"
PROBE_EXE="$PROBE_DIR/filesystem_probe.exe"
cat > "$PROBE_SRC" <<'CPP'
#include <filesystem>
#include <system_error>
int main() {
    std::error_code ec;
    const auto here = std::filesystem::current_path(ec);
    if (ec) return 1;
    return std::filesystem::exists(here, ec) && !ec ? 0 : 1;
}
CPP

COMMON_FLAGS=(
    -std=c++17
    -O2
    -Wall
    -Wextra
    -DNOMINMAX
    -DWIN32_LEAN_AND_MEAN
)
# Statically link MinGW's C/C++ runtime so the resulting EXE normally does not
# need libstdc++-6.dll, libgcc_s_seh-1.dll or libwinpthread-1.dll beside it.
RUNTIME_FLAGS=(-static -static-libgcc -static-libstdc++)
FILESYSTEM_FLAGS=()

printf '[build_windows] Compiler: %s (%s)\n' "$CXX_BIN" "$TRIPLE"
printf '[build_windows] Checking C++17 std::filesystem...\n'
if ! "$CXX_BIN" "${COMMON_FLAGS[@]}" "$PROBE_SRC" "${RUNTIME_FLAGS[@]}" -o "$PROBE_EXE" >"$PROBE_DIR/probe.log" 2>&1; then
    # Some older GCC distributions still ship filesystem in libstdc++fs.
    if "$CXX_BIN" "${COMMON_FLAGS[@]}" "$PROBE_SRC" "${RUNTIME_FLAGS[@]}" -lstdc++fs -o "$PROBE_EXE" >"$PROBE_DIR/probe.log" 2>&1; then
        FILESYSTEM_FLAGS=(-lstdc++fs)
    else
        say_error "The selected MinGW-w64 compiler cannot link a C++17 std::filesystem test."
        printf '\nCompiler details:\n' >&2
        "$CXX_BIN" --version 2>&1 | head -n 2 >&2 || true
        printf '\nFilesystem probe log:\n' >&2
        cat "$PROBE_DIR/probe.log" >&2
        printf '\nUse a recent MinGW-w64 GCC (GCC 10 or newer is recommended).\n' >&2
        exit 3
    fi
fi
printf '[build_windows] std::filesystem check passed.\n'

SOURCES=(main.cpp mini/*.cpp)
BUILD_LOG="$OUT_DIR/build_windows.log"
printf '[build_windows] Building %s...\n' "$OUT_EXE"
if ! "$CXX_BIN" "${COMMON_FLAGS[@]}" "${SOURCES[@]}" \
    "${RUNTIME_FLAGS[@]}" "${FILESYSTEM_FLAGS[@]}" \
    -Wl,--subsystem,console -o "$OUT_EXE" >"$BUILD_LOG" 2>&1; then
    say_error "Compilation failed. The last part of the build log follows:"
    tail -n 80 "$BUILD_LOG" >&2 || true
    printf '\nFull log: %s/%s\n' "$ROOT" "$BUILD_LOG" >&2
    exit 4
fi

# MZ is the DOS/Windows executable signature. This catches accidental output
# of a Linux ELF binary if a misconfigured compiler wrapper was used.
SIGNATURE="$(od -An -tx1 -N2 "$OUT_EXE" | tr -d ' \n')"
if [[ "$SIGNATURE" != "4d5a" ]]; then
    say_error "The output does not have a Windows PE (MZ) signature."
    exit 5
fi

printf '\n[build_windows] SUCCESS\n'
printf 'Windows EXE: %s/%s\n' "$ROOT" "$OUT_EXE"
printf 'File size:   %s bytes\n' "$(wc -c < "$OUT_EXE" | tr -d ' ')"
printf 'Build log:   %s/%s\n' "$ROOT" "$BUILD_LOG"
printf '\nCopy mini.exe to Windows and run it from Command Prompt.\n'
