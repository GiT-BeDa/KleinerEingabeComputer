#!/bin/bash
# Mausabfrage: 1. Intervall an KECs USB-A-Anschluss, 2. Durchsatz zum PC. Aufruf: run.sh [andere hid_host.c]
set -euo pipefail
H=$(cd "$(dirname "$0")" && pwd); D=$H/../../deskhop; S=$D/pico-sdk; U=$S/lib/tinyusb/src; T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
printf '#include "%s"\n#undef CFG_TUSB_OS\n#define CFG_TUSB_OS OPT_OS_NONE\n' "$D/src/include/tusb_config.h" > "$T/host_tusb_config.h"
mkdir -p "$T/pico"; echo '#include <stdint.h>' > "$T/pio_usb.h"; cp "$T/pio_usb.h" "$T/pico.h"
gcc -O2 -w -ffunction-sections -fdata-sections -Wl,--gc-sections -DCFG_TUSB_MCU=OPT_MCU_RP2040 -DCFG_TUSB_CONFIG_FILE='"host_tusb_config.h"' \
    -I"$T" -I"$D/src/include" -I"$U" -I"$U/class/hid" "$H/test_intervall.c" "${1:-$U/class/hid/hid_host.c}" -o "$T/i"
R=$U/portable/raspberrypi/rp2040; E=$H/../usb_e15/stub
gcc -O2 -w -fno-strict-aliasing -I"$E" -I"$R" -I"$U" -I"$S/src/rp2040/hardware_structs/include" -I"$S/src/rp2040/hardware_regs/include" \
    "$H/test_durchsatz.c" "$R/dcd_rp2040.c" "$R/rp2040_usb.c" -o "$T/d"
r=0; "$T/i" || r=1; "$T/d" || r=1; exit $r
