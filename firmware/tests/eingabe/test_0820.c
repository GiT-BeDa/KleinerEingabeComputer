#include "test.h"
/* 0.820: Strg rechts + F12 startet beide Seiten neu */
#define D (&global_state)
#define RC KEYBOARD_MODIFIER_RIGHTCTRL
static unsigned neustart_pakete(void) { uart_packet_t p; unsigned n = 0; while (queue_try_remove(&D->uart_tx_queue, &p)) n += p.type == REBOOT_MSG; return n; }
static bool f12_getippt(void) { hid_keyboard_report_t r; bool ja = false; while (queue_try_remove(&D->kbd_queue, &r)) ja |= key_in_report(HID_KEY_F12, &r); return ja; }
TEST(neustart_beide_seiten) { for (int aktiv = 0; aktiv < 2; aktiv++) { D->reboot_requested = false; D->active_output = aktiv; io.now = 10000000;
    key_input(1, 0, RC, 0); key_input(1, 0, RC, HID_KEY_F12); CHECK(D->reboot_requested && neustart_pakete() == 3 && !f12_getippt()); key_input(1, 0, 0, 0); } }
TEST(neustart_festgehalten) { io.now = 2900000; key_input(1, 0, RC, HID_KEY_F12); CHECK(!D->reboot_requested && neustart_pakete() == 0); }
TEST(neustart_nur_strg_rechts) { io.now = 10000000; key_input(1, 0, KEYBOARD_MODIFIER_LEFTCTRL, HID_KEY_F12); key_input(1, 0, 0, HID_KEY_F12); CHECK(!D->reboot_requested && neustart_pakete() == 0); }
TEST(neustart_von_gegenseite) { uint8_t e[8] = {1}; receive_packet(REBOOT_MSG, e, 8); CHECK(D->reboot_requested); }
