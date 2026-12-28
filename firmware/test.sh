#!/bin/bash
# Hosttests von Stromlogik, LED-Anzeige, USB-Schutz und Mausabfrage (laufen auf dem Entwicklungsrechner, kein RP2040 nötig).
# Der Test des Firmware-Updates braucht zwei gebaute Abbilder: tests/fw_update/run.sh <alt.bin> <neu.bin>
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
[ -d "$HERE/deskhop" ] || "$HERE/get_upstream.sh"
mkdir -p "$HERE/build"
for T in power led; do
    gcc -O2 -Wall -I "$HERE/deskhop/src/include" -o "$HERE/build/test_${T}_logic" \
        "$HERE/tests/test_${T}_logic.c" "$HERE/deskhop/src/${T}_logic.c"
    "$HERE/build/test_${T}_logic"
done
"$HERE/tests/usb_e15/run.sh"
"$HERE/tests/maus_abfrage/run.sh"
