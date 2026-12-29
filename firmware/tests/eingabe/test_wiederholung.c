#include "test.h"
/* Tastenstand wiederholen (kbd_repeat.c). Eine Seite sendet, die Pakete werden aufgezeichnet, danach spielt dasselbe
   Programm die Gegenseite und bekommt sie mit Verlusten. */
#define D (&global_state)
static uart_packet_t strom[60000]; static unsigned n;
static void sender(void)    { D->active_output = !D->board_role; n = 0; }
static void empfaenger(void){ D->active_output = D->board_role; memset(&D->remote_kbd_state, 0, 8); io.nkeys = 0; }
static void holen(void) { while (queue_try_remove(&D->uart_tx_queue, &strom[n])) n++; }
static void warte(unsigned ms) { for (unsigned i = 0; i < ms; i += 5) { kbd_repeat_task(D); holen(); } }
static void taste(uint8_t k) { key_input(1, 0, 0, k); holen(); }
static unsigned zahl(uint8_t typ) { unsigned c = 0; for (unsigned i = 0; i < n; i++) c += strom[i].type == typ; return c; }

/* gibt die Zeichen zurück, die am PC ankommen (Taste neu gedrückt); prozent = Paketverlust */
static unsigned abspielen(const unsigned prozent, bool wiederholung, uint8_t *aus) {
    hid_keyboard_report_t alt = {0}, r; unsigned c = 0;
    empfaenger();
    for (unsigned i = 0; i < n; i++) {
        if (strom[i].type == KEYBOARD_REPEAT_MSG && !wiederholung) continue;
        if ((unsigned)rand() % 100 < prozent) continue;
        receive_packet(strom[i].type, strom[i].data, 8);
        while (queue_try_remove(&D->kbd_queue, &r)) {
            for (int k = 0; k < 6; k++) if (r.keycode[k] && !key_in_report(r.keycode[k], &alt)) aus[c++] = r.keycode[k];
            alt = r;
        }
    }
    CHECK(!memcmp(&alt, &(hid_keyboard_report_t){0}, 8)); /* am Ende ist nichts gedrückt */
    return c;
}
static uint8_t soll[4000], ist[8000];
static void tippen(unsigned z) { sender(); for (unsigned i = 0; i < z; i++) { soll[i] = HID_KEY_1 + i % 10; taste(soll[i]); warte(40); taste(0); warte(40); } warte(100); }

TEST(wdh_ohne_verlust_nichts_doppelt) {
    tippen(1000); CHECK(abspielen(0, true, ist) == 1000 && !memcmp(soll, ist, 1000)); CHECK(D->link.kbd_repaired == 0);
}
TEST(wdh_gleicht_verlust_aus) {
    srand(1); tippen(2000);
    CHECK(abspielen(5, true, ist) == 2000 && !memcmp(soll, ist, 2000)); CHECK(D->link.kbd_repaired > 100);
    CHECK(abspielen(20, true, ist) == 2000 && !memcmp(soll, ist, 2000));
}
/* Gegenprobe: ohne Wiederholung fehlen Zeichen */
TEST(wdh_gegenprobe_ohne) {
    srand(1); tippen(2000); empfaenger(); unsigned c = 0; hid_keyboard_report_t r, alt = {0};
    for (unsigned i = 0; i < n; i++) { if (strom[i].type != KEYBOARD_REPORT_MSG || rand() % 100 < 5) continue;
        receive_packet(strom[i].type, strom[i].data, 8);
        while (queue_try_remove(&D->kbd_queue, &r)) { if (r.keycode[0] && r.keycode[0] != alt.keycode[0]) c++; alt = r; } }
    CHECK(c < 1950);
}
/* schnelles Tippen mit überlappenden Tasten */
TEST(wdh_ueberlappend) {
    srand(2); sender(); unsigned z = 0; uint8_t a = 0;
    for (int i = 0; i < 1000; i++) { uint8_t b = HID_KEY_A + i % 20; hid_keyboard_report_t r = {.keycode = {a, b}};
        tuh_hid_report_received_cb(1, 0, (uint8_t *)&r, 8); holen(); soll[z++] = b; warte(20);
        key_input(1, 0, 0, b); holen(); warte(20); a = b; }
    taste(0); warte(100); CHECK(abspielen(5, true, ist) == z && !memcmp(soll, ist, z));
}
TEST(wdh_endet_nach_loslassen) { sender(); taste(HID_KEY_A); warte(50); taste(0); n = 0; warte(1000); CHECK(n == KBD_REPEAT_RELEASES); }
TEST(wdh_haelt_solange_gedrueckt) { sender(); taste(HID_KEY_A); n = 0; warte(1000); CHECK(zahl(KEYBOARD_REPEAT_MSG) == 200); }
TEST(wdh_nicht_am_eigenen_pc) { D->active_output = D->board_role; taste(HID_KEY_A); warte(100); CHECK(zahl(KEYBOARD_REPEAT_MSG) == 0); }
/* Umschalten mit gehaltener Taste: verspätete Wiederholung darf auf dem verlassenen PC nichts drücken */
TEST(wdh_spaet_nach_umschalten) {
    uint8_t d[8] = {0, 0, HID_KEY_A}; empfaenger(); receive_packet(KEYBOARD_REPEAT_MSG, d, 8); keyboard_tick(); CHECK(io.nkeys == 1);
    set_active_output(D, !D->board_role); keyboard_tick(); unsigned v = io.nkeys;
    receive_packet(KEYBOARD_REPEAT_MSG, d, 8); keyboard_tick(); CHECK(io.nkeys == v && !io.keys[v - 1].keycode[0]);
}
/* Umschalten zurück auf die eigene Seite beendet die Wiederholung */
TEST(wdh_stopp_bei_umschalten) { sender(); taste(HID_KEY_A); D->active_output = D->board_role; warte(5); D->active_output = !D->board_role; n = 0; warte(100); CHECK(n == 0); }
/* Beide PCs sperren: danach wiederholt sich nur das Loslassen, nie die vorher gehaltene Taste */
TEST(wdh_sperren) {
    D->config.output[0].os = D->config.output[1].os = LINUX; sender(); key_input(1, 0, KEYBOARD_MODIFIER_RIGHTCTRL, 0); holen(); warte(20);
    key_input(1, 0, KEYBOARD_MODIFIER_RIGHTCTRL, HID_KEY_L); holen(); n = 0; warte(200);
    CHECK(n == KBD_REPEAT_RELEASES); for (unsigned i = 0; i < n; i++) CHECK(!strom[i].data[0] && !strom[i].data[2]);
}
/* Tastatur mit gehaltener Taste abziehen: die andere Seite lässt los */
TEST(wdh_abziehen) { sender(); taste(HID_KEY_A); warte(20); n = 0; unplug(1, 0); holen(); warte(200);
    CHECK(zahl(KEYBOARD_REPORT_MSG) == 1 && zahl(KEYBOARD_REPEAT_MSG) == KBD_REPEAT_RELEASES); for (unsigned i = 0; i < n; i++) CHECK(!strom[i].data[2]); }
/* Zähler übersteht den Neustart, Zufallswerte nach dem Einschalten nicht */
TEST(wdh_zaehler) { uint8_t d[8] = {0, 0, HID_KEY_A}; kbd_repeat_init(D); CHECK(D->link.kbd_repaired == 0); empfaenger(); receive_packet(KEYBOARD_REPEAT_MSG, d, 8); receive_packet(KEYBOARD_REPEAT_MSG, d, 8);
    CHECK(D->link.kbd_repaired == 1); D->link.kbd_repaired = 0; kbd_repeat_init(D); CHECK(D->link.kbd_repaired == 1); }
