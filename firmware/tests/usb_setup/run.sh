#!/bin/bash
# Steueranfragen nach Bus-Reset und Selbstheilung. Aufruf: run.sh [andere usbd.c]
set -euo pipefail
H=$(cd "$(dirname "$0")" && pwd); U=$H/../../deskhop/pico-sdk/lib/tinyusb/src; X=$(mktemp); trap 'rm -f "$X"' EXIT
gcc -O2 -w -include pico.h -DCFG_TUSB_CONFIG_FILE='"host_tusb_config.h"' -I"$H" -I"$H/stub" -I"$U" -I"$U/device" \
    "$H/test_usb_setup.c" "${1:-$U/device/usbd.c}" "$U/tusb.c" "$U/common/tusb_fifo.c" -o "$X"
"$X"
