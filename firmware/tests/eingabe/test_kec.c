#include "test.h"
unsigned boots;
bool switch_ok = true;
bool power_may_switch_to(device_t *s, uint8_t t) { return switch_ok; }
bool peer_da = true;
bool power_peer_running(void) { return peer_da; }
void handle_power_status_msg(uart_packet_t *p, device_t *s) {}
#define SH (KEYBOARD_MODIFIER_LEFTSHIFT | KEYBOARD_MODIFIER_RIGHTSHIFT)
static void keys(uint8_t mod, uint8_t a, uint8_t b) {
    hid_keyboard_report_t r = {.modifier = mod, .keycode = {a, b}};
    tuh_hid_report_received_cb(1, 0, (uint8_t *)&r, sizeof(r));
}
static unsigned sent(uint8_t type) {
    uart_packet_t p; unsigned n = 0;
    while (queue_try_remove(&global_state.uart_tx_queue, &p)) n += p.type == type;
    return n;
}
/* Beide Umschalttasten + A/B allein darf keinen Bootloader mehr ausloesen, die Taste geht an den PC */
TEST(boot_a_ohne_f12) { keys(SH, HID_KEY_A, 0); CHECK(boots == 0); keyboard_tick(); CHECK(io.nkeys == 1 && io.keys[0].keycode[0] == HID_KEY_A); }
TEST(boot_b_ohne_f12) { keys(SH, HID_KEY_B, 0); CHECK(sent(FIRMWARE_UPGRADE_MSG) == 0); }
TEST(boot_a_mit_f12) { keys(SH, HID_KEY_F12, HID_KEY_A); CHECK(boots == 1); }
TEST(boot_a_reihenfolge) { keys(SH, HID_KEY_F12, 0); CHECK(boots == 0); keys(SH, HID_KEY_F12, HID_KEY_A); CHECK(boots == 1); }
TEST(boot_b_mit_f12) { keys(SH, HID_KEY_B, HID_KEY_F12); CHECK(boots == 0 && sent(FIRMWARE_UPGRADE_MSG) == 1); }
TEST(umschalten_geht_weiter) { uint8_t o = global_state.active_output; keys(KEYBOARD_MODIFIER_LEFTCTRL, HID_KEY_CAPS_LOCK, 0); CHECK(global_state.active_output != o); }
/* Sleep-Taste, die von der Gegenseite kommt, landet beim eigenen PC */
TEST(sondertaste_von_gegenseite) {
    uint8_t d[1] = {2}; hid_generic_pkt_t p;
    receive_packet(SYSTEM_CONTROL_MSG, d, 1);
    CHECK(queue_try_remove(&global_state.hid_queue_out, &p));
    CHECK(p.report_id == REPORT_ID_SYSTEM && p.len == 1 && p.data[0] == 2 && p.instance == ITF_NUM_HID);
}
/* Leere Meldungen wecken nicht, eine Taste schon; Loslassen wird nach dem Aufwachen nachgeholt */
TEST(standby_leer_weckt_nicht) {
    io.sleeping = true;
    for (int i = 0; i < 37; i++) { keys(0, 0, 0); keyboard_tick(); }
    CHECK(io.wakes == 0 && io.nkeys == 0);
    io.sleeping = false; keyboard_tick(); keyboard_tick(); CHECK(io.nkeys == 1);
}
TEST(standby_taste_weckt) {
    io.sleeping = true; keys(0, 0, 0); keyboard_tick(); keys(0, HID_KEY_A, 0); keyboard_tick(); CHECK(io.wakes >= 1);
    io.sleeping = false; keyboard_tick(); keyboard_tick(); CHECK(io.nkeys == 2 && io.keys[1].keycode[0] == HID_KEY_A);
}
/* Tastatur mit geteilter Tastenbelegung, Deskriptoren aus hrvach/deskhop#385 (Keyed Up Labs ES-87) */
static const uint8_t es0[] = {0x05,1,9,6,0xa1,1,5,7,0x19,0xe0,0x29,0xe7,0x15,0,0x25,1,0x75,1,0x95,8,0x81,2,0x95,1,0x75,8,0x81,1,
 0x95,3,0x75,1,5,8,0x19,1,0x29,3,0x91,2,0x95,5,0x75,1,0x91,1,5,7,0x19,4,0x29,0x33,0x15,0,0x25,1,0x75,1,0x95,0x30,0x81,2,0xc0};
static const uint8_t es1[] = {5,1,9,6,0xa1,1,0x85,1,5,7,0x19,0x34,0x29,0x63,0x15,0,0x25,1,0x75,1,0x95,0x30,0x81,2,5,7,0x19,0x65,
 0x29,0x6c,0x15,0,0x25,1,0x75,1,0x95,8,0x81,2,0xc0,5,0xc,9,1,0xa1,1,0x85,2,0x15,0,0x25,1,9,0xe9,9,0xea,9,0xe2,9,0xcd,0x19,0xb5,0x29,0xb8,0x75,1,0x95,8,0x81,2,0xc0};
void mount_raw(uint8_t, uint8_t, uint8_t, const uint8_t *, uint16_t);
static void es_mount(void) {
    unplug(1, 0);
    mount_raw(1, 0, HID_ITF_PROTOCOL_KEYBOARD, es0, sizeof es0);
    mount_raw(1, 1, HID_ITF_PROTOCOL_NONE, es1, sizeof es1);
}
static void es_b(uint8_t usage) { uint8_t r[8] = {1}; if (usage) r[1 + (usage - 0x34) / 8] = 1u << ((usage - 0x34) % 8); tuh_hid_report_received_cb(1, 1, r, sizeof r); }
static void es_a(uint8_t mod, uint8_t usage) { uint8_t r[8] = {mod}; if (usage) r[2 + (usage - 4) / 8] = 1u << ((usage - 4) % 8); tuh_hid_report_received_cb(1, 0, r, sizeof r); }
TEST(geteilt_punkt) { es_mount(); es_b(HID_KEY_PERIOD); keyboard_tick(); CHECK(io.nkeys == 1 && io.keys[0].modifier == 0 && io.keys[0].keycode[0] == HID_KEY_PERIOD); }
TEST(geteilt_umschalt_punkt) { es_mount(); es_a(KEYBOARD_MODIFIER_LEFTSHIFT, 0); es_b(HID_KEY_PERIOD); keyboard_tick(); keyboard_tick();
    CHECK(io.nkeys == 2 && io.keys[1].modifier == KEYBOARD_MODIFIER_LEFTSHIFT && io.keys[1].keycode[0] == HID_KEY_PERIOD); }
TEST(geteilt_f12_bootloader) { es_mount(); es_b(HID_KEY_F12); es_a(SH, HID_KEY_A); CHECK(boots == 1); }
