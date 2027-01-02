/* Öffnet Schnittstellen mit der echten hid_host.c und prüft, welches Intervall beim USB-Host ankommt. */
#include <stdio.h>
#include <string.h>
#include "tusb_option.h"
#include "host/usbh.h"
#include "host/usbh_pvt.h"
#include "class/hid/hid_host.h"
static unsigned pruefungen, fehler; static tusb_speed_t tempo; static tusb_desc_endpoint_t ep[2]; static int n;
tusb_speed_t tuh_speed_get(uint8_t a) { (void)a; return tempo; }
bool tuh_edpt_open(uint8_t a, tusb_desc_endpoint_t const *d) { (void)a; ep[n++] = *d; return true; }
static void fall(const char *name, tusb_speed_t t, uint8_t sub, uint8_t proto, uint8_t neps, uint8_t ivl, uint8_t soll_in, uint8_t soll_out) {
    static uint8_t adr; adr++;
    uint8_t d[] = {9, 4, 0, 0, neps, 3, sub, proto, 0,  9, 0x21, 0x11, 1, 0, 1, 0x22, 90, 0,  7, 5, 0x82, 3, 64, 0, ivl,  7, 5, 0x04, 3, 64, 0, ivl};
    uint8_t vorher[sizeof d]; memcpy(vorher, d, sizeof d); n = 0; tempo = t;
    bool ok = hidh_open(1, adr, (void *)d, sizeof d) == 18 + 7 * neps && n == neps && ep[0].bInterval == soll_in && ep[0].bEndpointAddress == 0x82
        && tu_edpt_packet_size(&ep[0]) == 64 && (neps < 2 || ep[1].bInterval == soll_out) && !memcmp(d, vorher, sizeof d);
    pruefungen++; if (!ok) fehler++;
    printf("  %-44s meldet %2u, abgefragt alle %2u ms  %s\n", name, ivl, ep[0].bInterval, ok ? "ok" : "FEHLER");
}
void tuh_hid_umount_cb(uint8_t a, uint8_t i) { (void)a; (void)i; }
int main(void) {
    fall("Corsair M65 RGB Ultra, Maus, Full-Speed", TUSB_SPEED_FULL, 1, 2, 1, 4, 1, 0); hidh_close(1);
    fall("Maus mit 1 ms", TUSB_SPEED_FULL, 1, 2, 1, 1, 1, 0); hidh_close(2);
    fall("Büromaus, Full-Speed", TUSB_SPEED_FULL, 1, 2, 1, 10, 1, 0); hidh_close(3);
    fall("Maus mit Ausgang: Ausgang unverändert", TUSB_SPEED_FULL, 1, 2, 2, 8, 1, 8); hidh_close(4);
    fall("Low-Speed-Maus unverändert", TUSB_SPEED_LOW, 1, 2, 1, 10, 10, 0); hidh_close(5);
    fall("Tastatur unverändert", TUSB_SPEED_FULL, 1, 1, 1, 4, 4, 0); hidh_close(6);
    fall("Corsair, Zusatzschnittstelle unverändert", TUSB_SPEED_FULL, 0, 0, 2, 2, 2, 2); hidh_close(7);
    printf("Intervall: %u Prüfungen, %u Fehler\n", pruefungen, fehler); return fehler != 0;
}
