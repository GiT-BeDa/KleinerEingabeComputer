/* Echte Registerliste, aber Schreiben über die Setz- und Löschadressen wirkt beim nächsten Zugriff, wie auf dem Chip.
   Der Treiber wartet seit TinyUSB 0.22 in Schleifen darauf. */
#pragma once
#include_next "hardware/structs/usb.h"
static inline usb_hw_t *usb_hw_nachbau(void) {
    usb_hw_t *r = (usb_hw_t *)USBCTRL_REGS_BASE, *s = hw_set_alias(r), *c = hw_clear_alias(r);
#define REG(x) do { volatile uint32_t *a = (volatile uint32_t *)&r->x, *b = (volatile uint32_t *)&s->x, *d = (volatile uint32_t *)&c->x; \
        if (*b | *d) { *a = (*a | *b) & ~*d; *b = *d = 0; } } while (0)
    REG(inte); REG(buf_status); REG(sie_ctrl); REG(sie_status); REG(abort); REG(abort_done);
#undef REG
    *(volatile uint32_t *)&r->abort_done = r->abort; /* Abbruch gilt sofort als erledigt */
    return r;
}
#undef usb_hw
#define usb_hw usb_hw_nachbau()
