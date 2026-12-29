#!/bin/bash
# Hosttests für Tastatur, Maus und Verbindung (Gerüst aus hrvach/deskhop#396)
set -euo pipefail
H=$(cd "$(dirname "$0")" && pwd); T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
cmake -S "$H" -B "$T" -DCMAKE_BUILD_TYPE=Release >/dev/null
cmake --build "$T" --parallel 2>&1 | grep -E "warning|error" || true
cd "$T" && ctest --output-on-failure --parallel 8 | tail -${1:-45}
