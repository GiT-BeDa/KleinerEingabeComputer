/* RP2040-E15: Tastatur- und Mausmeldungen dürfen in den letzten 200 us eines USB-Takts nicht freigegeben werden.
   Übersetzt den echten TinyUSB-Treiber. Gegenprobe: ./run.sh <Ordner mit altem Treiber> muss Fehler melden. */
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include "tusb_option.h"
#include "device/dcd.h"
#include "rp2040_usb.h"

static unsigned pruefungen, fehler, paniken, fertig[3], zeitig;
static uint32_t jetzt = 5000000, takt; static void (*irq)(void); static jmp_buf raus;
#define CHECK(x) do { pruefungen++; if (!(x)) { if (fehler++ < 8) printf("FEHLER Zeile %d: %s (Takt %u, +%u us)\n", __LINE__, #x, takt, jetzt - takt); } } while (0)
void panic(const char *f, ...) { paniken++; printf("panic: %s\n", f); longjmp(raus, 1); }
uint32_t time_us_32(void) { return jetzt; }
void irq_add_shared_handler(uint n, void (*h)(void), uint8_t p) { (void)n; (void)p; irq = h; }
void irq_remove_handler(uint n, void (*h)(void)) { (void)n; (void)h; }
void irq_set_enabled(uint n, bool e) { (void)n; (void)e; }
void dcd_event_handler(dcd_event_t const *e, bool isr) { (void)isr; if (e->event_id == DCD_EVENT_XFER_COMPLETE) fertig[e->xfer_complete.ep_addr & 0xf]++; }

/* Setzen und Löschen über die Alias-Adressen nachbilden */
static void alias(void) {
    volatile uint32_t *r = (void *)usb_hw, *s = (void *)hw_set_alias(usb_hw), *c = (void *)hw_clear_alias(usb_hw);
    for (unsigned i = 0; i < sizeof(*usb_hw) / 4; i++) { r[i] = (r[i] | s[i]) & ~c[i]; s[i] = c[i] = 0; }
}
static void interrupt(uint32_t bits) { *(volatile uint32_t *)&usb_hw->ints = bits; irq(); alias(); *(volatile uint32_t *)&usb_hw->ints = 0; }
static bool frei(int ep) { return usb_dpram->ep_buf_ctrl[ep].in & USB_BUF_CTRL_AVAIL; }
static bool sof_an(void) { return usb_hw->inte & USB_INTS_DEV_SOF_BITS; }
static void oeffnen(void) {
    for (int ep = 1; ep <= 2; ep++) {
        tusb_desc_endpoint_t d = {.bLength = 7, .bDescriptorType = TUSB_DESC_ENDPOINT, .bEndpointAddress = 0x80 | ep, .wMaxPacketSize = 32, .bInterval = 1};
        d.bmAttributes.xfer = TUSB_XFER_INTERRUPT; dcd_edpt_open(0, &d);
    }
    alias();
}
static void abholen(int ep) { usb_dpram->ep_buf_ctrl[ep].in &= ~(USB_BUF_CTRL_AVAIL | USB_BUF_CTRL_FULL); usb_hw->buf_status = 1u << (2 * ep); interrupt(USB_INTS_BUFF_STATUS_BITS); usb_hw->buf_status = 0; }

int main(void) {
    for (uintptr_t a = 0x50100000; a <= 0x50110000; a += 0x10000)
        if (mmap((void *)a, 0x4000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)a) { perror("mmap"); return 2; }
    if (setjmp(raus)) { printf("%u Prüfungen, %u Fehler (abgebrochen)\n", pruefungen, fehler + 1); return 1; }
    srand(1); dcd_init(0, NULL); alias(); oeffnen();
    static uint8_t rep[32]; bool laeuft[3] = {0}; uint32_t seit[3] = {0}, start[3] = {0}, laengste = 0, gehalten = 0;
    for (unsigned n = 0; n < 300000; n++) {
        takt = jetzt = 5000000 + n * 1000;
        jetzt = takt + rand() % 6;                                  /* Interrupt kommt etwas verspätet */
        if (sof_an()) interrupt(USB_INTS_DEV_SOF_BITS);
        for (int ep = 1; ep <= 2; ep++) if (laeuft[ep]) CHECK(frei(ep));  /* spätestens jetzt freigegeben, nichts bleibt liegen */
        if (n % 5000 == 4999) {                                     /* der PC setzt den Bus zurück, oft mit wartender Meldung */
            if (rand() % 2 && !laeuft[1]) { jetzt = takt + 900; dcd_edpt_xfer(0, 0x81, rep, 8, false); alias(); }
            interrupt(USB_INTS_BUS_RESET_BITS); laeuft[1] = laeuft[2] = false;
            oeffnen(); CHECK(!frei(1) && !frei(2)); continue;
        }
        uint32_t poll = 20 + rand() % 975, t[2] = {10 + rand() % 985, 10 + rand() % 985}; bool geholt = false;
        for (uint32_t us = 10; us < 999; us++) {
            jetzt = takt + us;
            for (int ep = 1; ep <= 2; ep++) if (us == t[ep - 1] && !laeuft[ep] && rand() % 3 == 0) {
                bool sof_vorher = sof_an();
                dcd_edpt_xfer(0, 0x80 | ep, rep, 8, false); alias(); laeuft[ep] = true; seit[ep] = jetzt; start[ep]++; CHECK(sof_an());
                if (us >= 806 && us <= 998 && sof_vorher) { CHECK(!frei(ep)); gehalten++; }   /* geschützter Bereich */
                if (us < 800) { CHECK(frei(ep)); zeitig++; }                                   /* sonst keine Verzögerung */
            }
            if (us >= poll && !geholt) { geholt = true;
                for (int ep = 1; ep <= 2; ep++) if (laeuft[ep] && frei(ep)) { unsigned v = fertig[ep]; abholen(ep); CHECK(fertig[ep] == v + 1); laeuft[ep] = false; if (jetzt - seit[ep] > laengste) laengste = jetzt - seit[ep]; }
            }
        }
    }
    CHECK(gehalten > 5000); CHECK(laengste < 2000);
    dcd_edpt_close_all(0); alias(); interrupt(USB_INTS_DEV_SOF_BITS); CHECK(!sof_an());   /* ohne offene Endpunkte ruht der Takt-Interrupt */
    printf("  %u Meldungen, %u zurückgehalten, längste Wartezeit %u us (Abfrage zufällig je Takt)\n", start[1] + start[2], gehalten, laengste);
    printf("%u Prüfungen, %u Fehler\n", pruefungen, fehler); return fehler != 0;
}
