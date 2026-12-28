#!/bin/bash
# Test des USB-Schutzes (RP2040-E15). Aufruf: run.sh [Treiberordner], Standard ist der Treiber aus diesem Projekt.
set -e
cd "$(dirname "$0")"; S=$PWD/../../deskhop/pico-sdk; T=$S/lib/tinyusb/src; R=${1:-$T/portable/raspberrypi/rp2040}; X=$(mktemp)
gcc -O2 -w -fno-strict-aliasing -Istub -I"$R" -I$T -I$S/src/rp2040/hardware_structs/include -I$S/src/rp2040/hardware_regs/include \
    -o $X test_usb_e15.c "$R/dcd_rp2040.c" "$R/rp2040_usb.c"
$X; r=$?; rm -f $X; exit $r
