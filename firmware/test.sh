#!/bin/bash
# Host tests: power logic, LED, USB restart and protection, mouse polling, input and link (run on the development PC, no RP2040 needed).
# The firmware update test needs two built images: tests/fw_update/run.sh <old.bin> <new.bin>
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
[ -d "$HERE/deskhop" ] || "$HERE/get_upstream.sh"
# not firmware/build: after build.sh it belongs to root
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
for L in power led; do
    gcc -O2 -Wall -I "$HERE/deskhop/src/include" -o "$T/test_${L}_logic" \
        "$HERE/tests/test_${L}_logic.c" "$HERE/deskhop/src/${L}_logic.c"
    "$T/test_${L}_logic"
done
gcc -O2 -Wall -DHEAL_LOGIC_ONLY -I "$HERE/deskhop/src/include" -o "$T/test_usb_heal" \
    "$HERE/tests/test_usb_heal.c" "$HERE/deskhop/src/usb_heal_logic.c"
"$T/test_usb_heal"
"$HERE/tests/usb_setup/run.sh"
"$HERE/tests/usb_e15/run.sh"
"$HERE/tests/maus_abfrage/run.sh"
"$HERE/tests/eingabe/run.sh" 5
