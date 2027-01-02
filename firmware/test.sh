#!/bin/bash
# Host tests: power logic, LED, USB restart and protection, mouse polling, input and link (run on the development PC, no RP2040 needed).
# The firmware update test needs two built images: tests/fw_update/run.sh <old.bin> <new.bin>
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
[ -d "$HERE/deskhop" ] || "$HERE/get_upstream.sh"
mkdir -p "$HERE/build"
for T in power led; do
    gcc -O2 -Wall -I "$HERE/deskhop/src/include" -o "$HERE/build/test_${T}_logic" \
        "$HERE/tests/test_${T}_logic.c" "$HERE/deskhop/src/${T}_logic.c"
    "$HERE/build/test_${T}_logic"
done
gcc -O2 -Wall -DHEAL_LOGIC_ONLY -I "$HERE/deskhop/src/include" -o "$HERE/build/test_usb_heal" \
    "$HERE/tests/test_usb_heal.c" "$HERE/deskhop/src/usb_heal_logic.c"
"$HERE/build/test_usb_heal"
"$HERE/tests/usb_setup/run.sh"
"$HERE/tests/usb_e15/run.sh"
"$HERE/tests/maus_abfrage/run.sh"
"$HERE/tests/eingabe/run.sh" 5
