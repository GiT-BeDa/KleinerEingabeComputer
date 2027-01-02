#include "test.h"
/* 0.817: Seite direkt wählen, relative Maus für Android, keine hängende Taste nach einem USB-Reset */
#define D (&global_state)
#define RC KEYBOARD_MODIFIER_RIGHTCTRL
extern bool switch_ok;
void tud_hid_report_complete_cb(uint8_t, uint8_t const *, uint16_t);
static void abgeholt(void) { tud_hid_report_complete_cb(ITF_NUM_HID, NULL, 0); }
static void ticks(int n) { while (n--) { unsigned v = io.nkeys; keyboard_tick(); if (io.nkeys != v) abgeholt(); } }
static bool leer(unsigned i) { return !memcmp(&io.keys[i], &(hid_keyboard_report_t){0}, 8); }
static bool getippt(uint8_t k) { for (unsigned i = 0; i < io.nkeys; i++) if (key_in_report(k, &io.keys[i])) return true; return false; }
static unsigned uart(uint8_t typ, uint8_t taste) { uart_packet_t p; unsigned n = 0; /* leert die Leitung */
    while (queue_try_remove(&D->uart_tx_queue, &p)) n += p.type == typ && (!taste || memchr(p.data + 2, taste, 6));
    return n; }

/* --- Seitenwahl --- */
TEST(wahl_direkt) {
    for (int start = 0; start < 2; start++) for (int ziel = 0; ziel < 2; ziel++) {
        D->active_output = start; key_input(1, 0, RC, 0); key_input(1, 0, RC, ziel ? HID_KEY_2 : HID_KEY_1); CHECK(D->active_output == ziel);
        key_input(1, 0, RC, 0); key_input(1, 0, 0, 0); CHECK(D->active_output == ziel); }
}
TEST(wahl_mit_strg_links_nicht) { D->active_output = 0; key_input(1, 0, KEYBOARD_MODIFIER_LEFTCTRL, HID_KEY_2); CHECK(D->active_output == 0); ticks(3); CHECK(getippt(HID_KEY_2)); }
TEST(wahl_sperre) { D->active_output = 0; D->switch_lock = true; key_input(1, 0, RC, HID_KEY_2); CHECK(D->active_output == 0); }
TEST(wahl_kein_pc) { D->active_output = 0; switch_ok = false; key_input(1, 0, RC, HID_KEY_2); CHECK(D->active_output == 0); }
/* Strg zuerst losgelassen: auf keiner Seite darf eine Ziffer erscheinen, danach geht die Taste wieder */
TEST(wahl_ohne_ziffer) {
    D->board_role = 0; D->active_output = 0; key_input(1, 0, RC, 0); key_input(1, 0, RC, HID_KEY_2); CHECK(D->active_output == 1); uart(0, 0);
    key_input(1, 0, 0, HID_KEY_2); key_input(1, 0, 0, HID_KEY_2); CHECK(uart(KEYBOARD_REPORT_MSG, HID_KEY_2) == 0);
    key_input(1, 0, 0, 0); key_input(1, 0, 0, HID_KEY_2); CHECK(uart(KEYBOARD_REPORT_MSG, HID_KEY_2) == 1);
    key_input(1, 0, 0, 0); key_input(1, 0, RC, HID_KEY_1); CHECK(D->active_output == 0); key_input(1, 0, 0, HID_KEY_1); ticks(20); CHECK(!getippt(HID_KEY_1));
}
/* Strg halten und zwischen 1 und 2 wechseln, auch überlappend */
TEST(wahl_hin_und_her) {
    D->active_output = 0; key_input(1, 0, RC, HID_KEY_2); CHECK(D->active_output == 1);
    hid_keyboard_report_t r = {.modifier = RC, .keycode = {HID_KEY_2, HID_KEY_1}}; tuh_hid_report_received_cb(1, 0, (uint8_t *)&r, 8); CHECK(D->active_output == 0);
}

/* --- Android --- */
static void android_b(void) { D->board_role = D->active_output = 1; D->config.output[1].os = ANDROID; }
TEST(android_relativ) { android_b(); mouse_input(1, 5); mouse_tick(); CHECK(io.nmice == 1 && io.mice[0].mode == RELATIVE && io.mice[0].x == 5 && io.mice[0].buttons == 1);
    mouse_input(0, 0); mouse_tick(); CHECK(io.nmice == 2 && io.mice[1].mode == RELATIVE && io.mice[1].buttons == 0); }
TEST(android_andere_seite_absolut) { android_b(); D->board_role = D->active_output = 0; mouse_input(0, 5); mouse_tick(); CHECK(io.nmice == 1 && io.mice[0].mode == ABSOLUTE); }
TEST(windows_bleibt_absolut) { D->board_role = D->active_output = 1; mouse_input(0, 5); mouse_tick(); CHECK(io.nmice == 1 && io.mice[0].mode == ABSOLUTE); }
TEST(android_kein_randwechsel) {
    android_b(); D->config.output[0].speed_x = D->config.output[1].speed_x = 100; int16_t x = D->pointer_x;
    for (int i = 0; i < 400; i++) { mouse_input(0, i < 200 ? 127 : -127); mouse_tick(); io.nmice = 0; }
    CHECK(D->active_output == 1 && D->pointer_x == x);
}
/* von Seite A am Rand zu Android, zurück nur per Kürzel */
TEST(android_hin_am_rand) {
    D->board_role = D->active_output = 0; D->config.output[1].os = ANDROID; D->config.output[0].speed_x = 100;
    int8_t dx = D->config.output[0].pos == LEFT ? 127 : -127;
    for (int i = 0; i < 400 && D->active_output == 0; i++) { mouse_input(0, dx); mouse_tick(); io.nmice = 0; }
    CHECK(D->active_output == 1); for (int i = 0; i < 400; i++) mouse_input(0, -dx);
    CHECK(D->active_output == 1); key_input(1, 0, RC, HID_KEY_1); CHECK(D->active_output == 0);
}
TEST(android_sperren) { android_b(); D->config.output[0].os = MACOS; key_input(1, 0, RC, HID_KEY_L); keyboard_tick(); CHECK(io.keys[0].modifier == KEYBOARD_MODIFIER_LEFTGUI && io.keys[0].keycode[0] == HID_KEY_L); }

/* --- USB-Reset --- */
static void eigene(void) { D->active_output = D->board_role; }
static void usb_reset(void) { tud_mount_cb(); }
TEST(reset_loslassen_verloren) {
    eigene(); key_input(1, 0, 0, HID_KEY_PERIOD); ticks(1); key_input(1, 0, 0, 0); keyboard_tick(); CHECK(io.nkeys == 2); /* abgeschickt, nicht abgeholt */
    usb_reset(); ticks(5); CHECK(io.nkeys == 3 && leer(2));
}
/* Drücken ging verloren, Loslassen wartet schon: das Zeichen kommt trotzdem, in der richtigen Reihenfolge */
TEST(reset_druecken_verloren) {
    eigene(); key_input(1, 0, 0, HID_KEY_PERIOD); keyboard_tick(); io.busy[ITF_NUM_HID] = true; key_input(1, 0, 0, 0); keyboard_tick(); key_input(1, 0, 0, HID_KEY_8);
    CHECK(io.nkeys == 1); io.busy[ITF_NUM_HID] = false; usb_reset(); ticks(8);
    CHECK(io.nkeys == 4 && io.keys[1].keycode[0] == HID_KEY_PERIOD && leer(2) && io.keys[3].keycode[0] == HID_KEY_8);
}
TEST(reset_ohne_verlust_nichts) { eigene(); key_input(1, 0, 0, HID_KEY_A); ticks(1); key_input(1, 0, 0, 0); ticks(1); usb_reset(); ticks(5); CHECK(io.nkeys == 2); }
TEST(reset_zweimal) { eigene(); key_input(1, 0, 0, HID_KEY_A); ticks(1); key_input(1, 0, 0, 0); keyboard_tick(); usb_reset(); keyboard_tick(); usb_reset(); ticks(5); CHECK(io.nkeys == 4 && leer(2) && leer(3)); }
/* Loslassen passte nicht mehr in die Warteschlange */
TEST(reset_schlange_voll) {
    eigene(); hid_keyboard_report_t r = {.keycode = {HID_KEY_A}}; io.busy[ITF_NUM_HID] = true; while (queue_try_add(&D->kbd_queue, &r)) ; key_input(1, 0, 0, 0);
    io.busy[ITF_NUM_HID] = false; usb_reset(); ticks(KBD_QUEUE_LENGTH + 5); CHECK(io.nkeys == KBD_QUEUE_LENGTH + 1 && leer(io.nkeys - 1));
}
/* Taste vom PC an der anderen Seite darf nach dem Reset hier nicht erscheinen */
TEST(reset_inaktive_seite) { D->active_output = !D->board_role; key_input(1, 0, 0, HID_KEY_A); usb_reset(); ticks(5); CHECK(io.nkeys == 0); }
TEST(reset_im_standby) { eigene(); key_input(1, 0, 0, HID_KEY_A); ticks(1); key_input(1, 0, 0, 0); keyboard_tick(); io.sleeping = true; usb_reset(); ticks(5); CHECK(io.nkeys == 2 && io.wakes == 0); io.sleeping = false; ticks(5); CHECK(io.nkeys == 3 && leer(2)); }
