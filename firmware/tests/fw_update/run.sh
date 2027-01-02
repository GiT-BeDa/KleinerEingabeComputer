#!/bin/bash
# Hosttests des Firmware-Updates. Aufruf: run.sh <alt.bin> <neu.bin> [<0.802.uf2> [<Original-DeskHop.uf2> ...]]
set -euo pipefail
H=$(cd "$(dirname "$0")" && pwd); D=$H/../../deskhop; P=$D/pico-sdk; T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
for h in pico.h pio_usb.h pico/stdlib.h pico/lock_core.h pico/critical_section.h pico/bootrom.h pico/multicore.h pico/unique_id.h hardware/sync.h \
  hardware/uart.h hardware/dma.h hardware/flash.h hardware/watchdog.h hardware/structs/ioqspi.h hardware/structs/sio.h hardware/structs/bus_ctrl.h hardware/clocks.h; do
  mkdir -p "$T/$(dirname $h)"; echo '#include "shim.h"' > "$T/$h"; done
mkdir -p "$T/pico/util"
cat > "$T/pico/util/queue.h" <<'Q'
#pragma once
#include "shim.h"
#include <string.h>
typedef struct { uint8_t d[8192]; uint e, n, c; } queue_t;
static inline void queue_init(queue_t *q, uint e, uint n) { q->e = e; q->n = n; q->c = 0; if (e * n > sizeof q->d) __builtin_trap(); }
static inline bool queue_try_add(queue_t *q, const void *p) { if (q->c == q->n) return false; memcpy(q->d + q->e * q->c++, p, q->e); return true; }
static inline bool queue_try_remove(queue_t *q, void *p) { if (!q->c) return false; memcpy(p, q->d, q->e); memmove(q->d, q->d + q->e, q->e * --q->c); return true; }
Q
printf '#include "%s"\n#undef CFG_TUSB_OS\n#define CFG_TUSB_OS OPT_OS_NONE\n' "$D/src/include/tusb_config.h" > "$T/host_tusb_config.h"
gcc -std=gnu11 -O2 -g -Wall -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast -Wno-clobbered -fsanitize=undefined -fno-sanitize=alignment -no-pie -fno-pie \
  -DCFG_TUSB_MCU=OPT_MCU_RP2040 -DCFG_TUSB_CONFIG_FILE='"host_tusb_config.h"' -I"$T" -I"$H" -I"$D/src/include" -I"$P/lib/tinyusb/src" \
  "$H/test_fw_update.c" "$D/src/fw_update.c" "$D/src/constants.c" -Wl,--defsym=ADDR_FW_RUNNING=0x10000000 -Wl,--defsym=ADDR_FW_STAGING=0x10040000 -o "$T/t"
time "$T/t" "$@"
