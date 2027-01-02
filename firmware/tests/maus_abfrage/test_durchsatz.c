/* 1000 Mausmeldungen je Sekunde durch den echten USB-Treiber (mit E15-Schutz): kommt die KEC-Seite zum PC nach?
   Nachgebildet: Maustask alle 500 us, PC fragt einmal je Takt ab. Nicht nachgebildet: TinyUSB-HID-Klasse, echte Rechenzeit (20 us angenommen). */
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include "tusb_option.h"
#include "device/dcd.h"
#include "rp2040_usb.h"
static uint32_t jetzt; static void (*irq)(void); static bool belegt;
_Noreturn void panic(const char *f, ...) { printf("panic: %s\n", f); exit(1); }
uint32_t time_us_32(void) { return jetzt; }
void irq_add_shared_handler(uint n, void (*h)(void), uint8_t p) { irq = h; }
void irq_remove_handler(uint n, void (*h)(void)) {}
void irq_set_enabled(uint n, bool e) {}
void dcd_event_handler(dcd_event_t const *e, bool isr) { if (e->event_id == DCD_EVENT_XFER_COMPLETE) belegt = false; }
static void alias(void) {
    volatile uint32_t *r = (void *)usb_hw, *s = (void *)hw_set_alias(usb_hw), *c = (void *)hw_clear_alias(usb_hw);
    for (unsigned i = 0; i < sizeof(*usb_hw) / 4; i++) if (s[i] | c[i]) { r[i] = (r[i] | s[i]) & ~c[i]; s[i] = c[i] = 0; }
}
static void interrupt(uint32_t b) { *(volatile uint32_t *)&usb_hw->ints = b; irq(); alias(); *(volatile uint32_t *)&usb_hw->ints = 0; }
int main(void) {
    for (uintptr_t a = 0x50100000; a <= 0x50110000; a += 0x10000)
        if (mmap((void *)a, 0x4000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)a) { perror("mmap"); return 2; }
    dcd_init(0, NULL); alias();
    tusb_desc_endpoint_t d = {.bLength = 7, .bDescriptorType = TUSB_DESC_ENDPOINT, .bEndpointAddress = 0x82, .wMaxPacketSize = 32, .bInterval = 1};
    d.bmAttributes.xfer = TUSB_XFER_INTERRUPT; dcd_edpt_open(0, &d); alias();
    static uint8_t rep[32]; unsigned min = ~0u, maxstau = 0, laeufe = 0, schlecht = 0; uint32_t basis = 5000000;
    for (int poll = 3; poll < 1000; poll += 7) for (int phase = 0; phase < 500; phase += 83) {
        unsigned geholt = 0, stau = 0, spitze = 0;
        for (int ms = 0; ms < 1100; ms++) for (int us = 0; us < 1000; us++) {
            jetzt = basis + ms * 1000 + us; bool messen = ms >= 100;
            if (us == 2 && (usb_hw->inte & USB_INTS_DEV_SOF_BITS)) interrupt(USB_INTS_DEV_SOF_BITS);
            if (us == phase && ms < 1099) stau++;                           /* Maus liefert jede Millisekunde */
            if (us % 500 == (phase + 20) % 500 && stau && !belegt) { dcd_edpt_xfer(0, 0x82, rep, 9, false); alias(); belegt = true; stau--; }
            if (us == poll && (usb_dpram->ep_buf_ctrl[2].in & USB_BUF_CTRL_AVAIL)) {
                usb_dpram->ep_buf_ctrl[2].in &= ~(USB_BUF_CTRL_AVAIL | USB_BUF_CTRL_FULL);
                usb_hw->buf_status = 1u << 4; interrupt(USB_INTS_BUFF_STATUS_BITS); usb_hw->buf_status = 0; if (messen) geholt++;
            }
            if (stau > spitze) spitze = stau;
        }
        basis += 1100000; laeufe++; if (geholt < min) min = geholt; if (spitze > maxstau) maxstau = spitze; if (geholt < 998 || spitze > 3) schlecht++;
    }
    printf("Durchsatz: %u Zeitlagen, mindestens %u Meldungen je Sekunde, höchstens %u in der Warteschlange, %u Fehler\n", laeufe, min, maxstau, schlecht);
    return schlecht != 0;
}
