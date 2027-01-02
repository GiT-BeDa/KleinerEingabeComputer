#include "test.h"
/* Status als Text (Strg rechts + I). Quelldatei direkt eingebunden, damit der SollText vergleichbar ist. */
#include "../../deskhop/src/info_text.c"
#define D (&global_state)
extern bool peer_da;
static char aus[INFO_TEXT_MAX * 2]; static unsigned na;
/* wie ein PC mit deutscher Belegung */
static char zeichen(const hid_keyboard_report_t *r) {
    uint8_t k = r->keycode[0]; bool up = r->modifier & KEYBOARD_MODIFIER_LEFTSHIFT;
    CHECK(!(r->modifier & ~KEYBOARD_MODIFIER_LEFTSHIFT));
    if (k >= HID_KEY_A && k <= HID_KEY_Z) { char c = 'a' + k - HID_KEY_A; if (c == 'y') c = 'z'; else if (c == 'z') c = 'y'; return up ? c - 32 : c; }
    if (k == HID_KEY_ENTER) { CHECK(up); return '\n'; }
    CHECK(!up);
    if (k >= HID_KEY_1 && k <= HID_KEY_9) return '1' + k - HID_KEY_1;
    switch (k) { case HID_KEY_0: return '0'; case HID_KEY_SPACE: return ' '; case HID_KEY_PERIOD: return '.'; case HID_KEY_COMMA: return ','; }
    CHECK(!"unerwartete Taste"); return 0;
}
static void leeren(void) { hid_keyboard_report_t r; while (queue_try_remove(&D->kbd_queue, &r)) if (r.keycode[0]) aus[na++] = zeichen(&r); aus[na] = 0; }
static void lauf(unsigned n) { while (n--) { info_text_task(D); leeren(); } }
static void strg_i(void) { hid_keyboard_report_t r; key_input(1, 0, KEYBOARD_MODIFIER_RIGHTCTRL, 0); key_input(1, 0, KEYBOARD_MODIFIER_RIGHTCTRL, HID_KEY_I);
    key_input(1, 0, KEYBOARD_MODIFIER_RIGHTCTRL, 0); while (queue_try_remove(&D->kbd_queue, &r)) CHECK(!r.keycode[0]); }
static void los(void) { key_input(1, 0, 0, 0); leeren(); }
static void werte(void) {
    D->_running_fw.version = 915; D->fw.peer_version = 1003;
    D->power_own  = (power_diag_t){.sys_mv = 4930, .port_mv = 4900, .flags = 15, .sys_min_mv = 4914, .port_min_mv = 4865, .pc_resets = 65535, .temp_c10 = 412, .temp_max_c10 = 478};
    D->power_peer = (power_diag_t){.sys_mv = 4761, .port_mv = 4762, .flags = 4, .faults = 255, .sys_min_mv = 4004, .port_min_mv = 4727, .temp_c10 = 380, .temp_max_c10 = 396};
    D->board_own = (board_info_t){.number = 1, .chip = 0x0A33, .revision = BOARD_REV_C3_WIRE}; D->board_peer = (board_info_t){.chip = 0xF00D, .known = 1};
    D->link.rx_ok = D->link.rx_bad = 4294967295u; D->link.kbd_repaired = 6; D->link.peer_kbd_repaired = 65535;
}
TEST(info_text_vollstaendig) {
    CHECK(D->config.output[0].os == WINDOWS && D->config.output[1].os == WINDOWS); /* Voreinstellung */
    werte(); D->active_output = D->board_role; strg_i(); lauf(50); CHECK(na == 0); /* wartet auf das Loslassen */
    los(); lauf(8000); CHECK(!typing && !strcmp(aus, text)); CHECK(text_len < INFO_TEXT_MAX - 100);
    printf("%u Zeichen\n%s", text_len, aus);
    for (char *c = aus; *c; c++) CHECK(!strchr("yzYZ", *c)); /* auf deutscher und englischer Belegung verschieden */
    for (char *z = strtok(aus, "\n"); z; z = strtok(NULL, "\n")) { CHECK(*z != ' ' && strlen(z) < 46); if (strlen(z) > 32) CHECK(z[19] == ' ' && z[20] != ' ' && z[31] == ' ' && z[32] != ' '); }
    CHECK(strstr(text, "Firmware            0.815       0.903\n") && strstr(text, "Temperature max     48 C        40 C\n") && strstr(text, "Voltage             4.93 V      4.76 V\n"));
    CHECK(strstr(text, "USB resets          65535       0\n") && strstr(text, "Bad packets         4294967295  0\n") && strstr(text, "Rescued inputs      6           65535\n"));
    CHECK(strstr(text, "Device number       1           not set\nBoard               C3 wire     not set\nChip ID             0A33        F00D\n"));
    D->board_own.revision = 77; D->board_peer.known = 0; build_text(D); CHECK(strstr(text, "Board               not set     unknown\nChip ID             0A33        unknown\n"));
    na = 0; lauf(100); CHECK(na == 0);
}
TEST(info_taste_bricht_ab) {
    D->active_output = D->board_role; strg_i(); los(); lauf(101); CHECK(typing && na > 10); key_input(1, 0, 0, HID_KEY_A); CHECK(!typing);
    hid_keyboard_report_t r, letzte = {0}; while (queue_try_remove(&D->kbd_queue, &r)) letzte = r; CHECK(letzte.keycode[0] == HID_KEY_A); los(); na = 0; lauf(100); CHECK(na == 0);
}
TEST(info_andere_taste_verwirft) { D->active_output = D->board_role; strg_i(); key_input(1, 0, 0, HID_KEY_A); los(); na = 0; lauf(100); CHECK(!typing && na == 0); }
/* I, dann L ohne loszulassen: nichts darf in den Sperrbildschirm getippt werden */
TEST(info_sperren_verwirft) { D->config.output[0].os = D->config.output[1].os = LINUX; D->active_output = D->board_role; strg_i(); key_input(1, 0, KEYBOARD_MODIFIER_RIGHTCTRL, HID_KEY_L); CHECK(!pending);
    hid_keyboard_report_t r; while (queue_try_remove(&D->kbd_queue, &r)); key_input(1, 0, 0, 0); lauf(100); CHECK(!typing && na == 0); }
/* Tastatur an der anderen Seite: nur anstoßen, nicht selbst tippen */
TEST(info_gegenseite_anstossen) { D->active_output = !D->board_role; strg_i(); los(); lauf(100); CHECK(na == 0 && !typing);
    uart_packet_t p; unsigned c = 0; while (queue_try_remove(&D->uart_tx_queue, &p)) c += p.type == INFO_TEXT_MSG; CHECK(c == 3); }
TEST(info_von_gegenseite) { uint8_t e[8] = {1}, k[8] = {0, 0, HID_KEY_A}, l[8] = {0}; D->active_output = D->board_role;
    receive_packet(KEYBOARD_REPORT_MSG, l, 8); for (int i = 0; i < 3; i++) receive_packet(INFO_TEXT_MSG, e, 8); leeren(); lauf(8000); CHECK(!strcmp(aus, text)); CHECK(na > 500);
    receive_packet(INFO_TEXT_MSG, e, 8); lauf(51); CHECK(typing); receive_packet(KEYBOARD_REPORT_MSG, k, 8); CHECK(!typing); }
TEST(info_inaktive_seite_schweigt) { uint8_t e[8] = {1}; D->active_output = !D->board_role; receive_packet(INFO_TEXT_MSG, e, 8); CHECK(!typing); }
TEST(info_umschalten_beendet) { D->active_output = D->board_role; strg_i(); los(); lauf(51); D->active_output = !D->board_role; lauf(1); CHECK(!typing); }
TEST(info_werte_uebertragen) { uart_packet_t p; D->link.kbd_repaired = 6; tud_event_hook_cb(0, DCD_EVENT_BUS_RESET, true); D->tud_connected = false; tud_event_hook_cb(0, DCD_EVENT_BUS_RESET, true);
    send_side_info(D, 480); send_side_info(D, 400); CHECK(queue_try_remove(&D->uart_tx_queue, &p) && queue_try_remove(&D->uart_tx_queue, &p) && p.type == HEAL_INFO_MSG && queue_try_remove(&D->uart_tx_queue, &p) && p.type == BOARD_INFO_MSG && queue_try_remove(&D->uart_tx_queue, &p) && p.type == SIDE_INFO_MSG);
    D->link.kbd_repaired = 0; receive_packet(SIDE_INFO_MSG, p.data, 8); CHECK(D->power_peer.temp_c10 == 400 && D->power_peer.temp_max_c10 == 480 && D->power_peer.pc_resets == 1 && D->link.peer_kbd_repaired == 6); }
TEST(info_gegenseite_stumm) { werte(); peer_da = false; build_text(D); CHECK(strstr(text, "Firmware            0.815       no answer\n")); CHECK(strstr(text, "PC OS               Windows     Windows\n")); }
TEST(info_gegenseite_alt) { werte(); D->power_peer.temp_c10 = 0; build_text(D); CHECK(strstr(text, "Temperature         41 C        unknown\n") && strstr(text, "USB resets          65535       unknown\n")); }
TEST(info_usb_neustarts) { werte(); build_text(D); CHECK(strstr(text, "USB restarts        0           0\n") && !strstr(text, "Last restart"));
    D->usb_heal = (heal_diag_t){65535, 3, 4294967295u, 0xffffffffu, 0xffffffffu, 0x40050409u, 0}; D->peer_usb_heals = 63;
    D->peer_heal = D->usb_heal; build_text(D);
    CHECK(strstr(text, "USB restarts        65535       63\n") && strstr(text, "Last restart A      PC did not reconnect\nLast restart B      PC did not reconnect\n"));
    CHECK(text_len < INFO_TEXT_MAX - 100); for (char *c = text; *c; c++) CHECK(!strchr("yzYZ", *c)); }
/* Auf Android ein Viertel des Tempos, Text gleich */
TEST(info_android_langsamer) { D->active_output = D->board_role; D->config.output[D->board_role].os = LINUX; strg_i(); los(); lauf(400); unsigned schnell = na; CHECK(schnell > 190); key_input(1, 0, 0, HID_KEY_A); los();
    na = 0; D->config.output[D->board_role].os = ANDROID; strg_i(); los(); lauf(400); CHECK(na >= schnell / 4 - 2 && na <= schnell / 4 + 2); lauf(20000); CHECK(!typing && !strcmp(aus, text)); }
/* Windows: halbes Tempo, Enter mindestens 30 ms gedrückt, davor 50 und danach 100 ms Ruhe; Text gleich, unter 30 s */
TEST(info_windows_enter_mit_pause) { D->active_output = D->board_role; D->config.output[D->board_role].os = WINDOWS; werte(); strg_i(); los();
    hid_keyboard_report_t r; unsigned t = 0, letzte = 0, enter = 0, n = 0; bool unten = false, war_enter = false; na = 0;
    for (; typing && t < 6000; t++) { info_text_task(D); while (queue_try_remove(&D->kbd_queue, &r)) { unsigned d = t - letzte; bool k = r.keycode[0] != 0, e = r.keycode[0] == HID_KEY_ENTER;
            CHECK(k != unten); if (n++) CHECK(d >= 2); if (k) { if (e) { if (!war_enter) CHECK(d >= 10); enter++; } if (war_enter) CHECK(d >= 20); aus[na++] = zeichen(&r); war_enter = e; } else if (war_enter) CHECK(d >= 6);
            letzte = t; unten = k; } }
    aus[na] = 0; CHECK(!typing && !unten && enter > 25 && !strcmp(aus, text)); printf("%u Zeilen in %u ms\n", enter, t * 5); }
TEST(info_neustart_uebertragen) { uart_packet_t p; D->peer_heal.reason = 4; send_side_info(D, 400); queue_try_remove(&D->uart_tx_queue, &p); CHECK(queue_try_remove(&D->uart_tx_queue, &p) && p.type == HEAL_INFO_MSG);
    receive_packet(HEAL_INFO_MSG, p.data, 8); CHECK(D->peer_heal.reason == 0); build_text(D); CHECK(!strstr(text, "Last restart")); /* Gegenseite war stromlos: alte Anzeige weg */
    D->usb_heal = (heal_diag_t){1, 2, 4000, 0x40050005u, 0, 0xd409u, 0}; while (queue_try_remove(&D->uart_tx_queue, &p)); send_side_info(D, 400); queue_try_remove(&D->uart_tx_queue, &p); CHECK(queue_try_remove(&D->uart_tx_queue, &p) && p.type == HEAL_INFO_MSG);
    receive_packet(HEAL_INFO_MSG, p.data, 8); CHECK(D->peer_heal.reason == 2 && D->peer_heal.sof_age_ms == 255 && D->peer_heal.sie_status == 0x40050005u && D->peer_heal.buf_ctrl == 0xd409u); }
TEST(info_neustart_in_worten) { struct { heal_diag_t d; const char *s; } f[] = {
        {{2, 1, 200, 0x48050005u, 0x3d010, 0xd409, 25}, "PC signal lost, no answer"},  /* Seite A, 30.12. 22:44 */
        {{8, 1, 0, 0x40050005u, 0x3d010, 0xd409, 25}, "input not fetched"},            /* Fehlalarm 0.818 */
        {{1, 1, 200, 0x40050005u, 0, 0, 0}, "PC signal lost"}, {{3, 4, 100, 0x40050005u, 0, 0, 0}, "PC signal lost"}, {{1, 2, 0, 0, 0, 0, 0}, "PC asleep, wake refused"}, {{1, 3, 0, 0, 0, 0, 0}, "PC did not reconnect"}};
    for (unsigned i = 0; i < sizeof f / sizeof *f; i++) { char soll[60]; werte(); D->usb_heal = f[i].d; D->peer_heal.reason = 0; build_text(D);
        snprintf(soll, sizeof soll, "Last restart %c      %s\n", D->board_role ? 'B' : 'A', f[i].s); CHECK(strstr(text, soll) && strstr(text, "Last restart") == strstr(text, soll));
        for (char *c = text; *c; c++) CHECK(!strchr("yzYZ", *c));
        for (const char *c = f[i].s; *c; c++) { hid_keyboard_report_t r; CHECK(char_to_report(*c, &r)); } } }
