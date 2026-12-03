#!/usr/bin/env bash
# Backward-compatible name; the maintained cross-build script is build_windows.sh.
set -Eeuo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
exec "$ROOT/build_windows.sh" "$@"
