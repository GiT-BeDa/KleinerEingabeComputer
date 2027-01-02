#include "test.h"
/* 0.818: Anbindung der Hänger-Erkennung und Anzeige im Statustext. Die Entscheidung selbst prüft test_usb_heal.c. */
#define D (&global_state)
void tud_hid_report_complete_cb(uint8_t, uint8_t const *, uint16_t);
TEST(heal_abgeholt_gemeldet) { tud_hid_report_complete_cb(ITF_NUM_HID, NULL, 9); tud_hid_report_complete_cb(ITF_NUM_HID_REL_M, NULL, 9); CHECK(io.delivered == 2); }
TEST(heal_aufwecken_verweigert) { D->active_output = D->board_role; io.sleeping = io.no_wakeup = true; key_input(1, 0, 0, HID_KEY_A); keyboard_tick(); CHECK(io.wake_refused == 1);
    mouse_input(0, 5); mouse_tick(); CHECK(io.wake_refused == 2); io.no_wakeup = false; keyboard_tick(); CHECK(io.wake_refused == 2 && io.nkeys == 0); }
/* tud_deinit() meldet seit TinyUSB 0.22 „abgesteckt“. In der Selbstheilung darf KEC deshalb nicht auf den anderen PC umschalten */
extern bool heilt;
TEST(heal_gilt_nicht_als_abgesteckt) { D->tud_connected = true; heilt = true; tud_umount_cb(); CHECK(D->tud_connected); heilt = false; tud_umount_cb(); CHECK(!D->tud_connected); }
/* Neustart des USB-Teils mitten im Tippen: nichts fehlt, nichts hängt, nichts doppelt */
TEST(heal_tasten_bleiben_erhalten) {
    D->active_output = D->board_role; key_input(1, 0, 0, HID_KEY_A); keyboard_tick(); io.busy[ITF_NUM_HID] = true; /* A nicht abgeholt, Controller klemmt */
    key_input(1, 0, 0, 0); key_input(1, 0, 0, HID_KEY_B); key_input(1, 0, 0, 0); for (int i = 0; i < 500; i++) keyboard_tick(); CHECK(io.nkeys == 1);
    io.busy[ITF_NUM_HID] = false; tud_mount_cb(); for (int i = 0; i < 20; i++) keyboard_tick();
    CHECK(io.nkeys == 5 && io.keys[1].keycode[0] == HID_KEY_A && !io.keys[2].keycode[0] && io.keys[3].keycode[0] == HID_KEY_B && !io.keys[4].keycode[0]);
}
