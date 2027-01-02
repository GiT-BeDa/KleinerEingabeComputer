#!/bin/bash
# Browsertest der Webkonfiguration mit nachgestelltem KEC. Die Werte kommen aus der echten Firmware (tests/eingabe/test_web.c).
# Aufruf: run.sh [Ordner für Bildschirmfotos]. Braucht Node, Playwright (PLAYWRIGHT=<Modulordner>) und Chromium.
set -euo pipefail
H=$(cd "$(dirname "$0")" && pwd); T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
export PLAYWRIGHT=${PLAYWRIGHT:?path to the playwright module folder}
cmake -S "$H/../eingabe" -B "$T/b" -DCMAKE_BUILD_TYPE=Release >/dev/null; cmake --build "$T/b" --parallel 2>&1 | grep error || true
for b in gut stoerung stumm; do KEC_WEB_DUMP=$T/$b.txt "$T/b/host_tests" web_bild_$b; done
node "$H/test.js" "$T" "$H/../../deskhop/webconfig/config.htm" "${1:-}"
