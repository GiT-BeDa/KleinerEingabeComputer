#include "test.h"
/* 0.856: Maustasten beim Umschalten und mit Paketverlust, CRC-16 auf der Verbindung, Löschen nach 3 s, Gerätenummer */
#define D (&global_state)
void rx_bytes(const uint8_t *, unsigned);
static void leeren(void) { mouse_report_t r; while (queue_try_remove(&D->mouse_queue, &r)); uart_packet_t p; while (queue_try_remove(&D->uart_tx_queue, &p)); }
static unsigned holen(mouse_report_t *r) { unsigned n = 0; while (queue_try_remove(&D->mouse_queue, &r[n])) n++; return n; }
static unsigned senden(uint8_t typ, uart_packet_t *z) { uart_packet_t p; unsigned n = 0; while (queue_try_remove(&D->uart_tx_queue, &p)) if (p.type == typ) z[n++] = p; return n; }

/* ---------- Umschalten mit gedrückter Taste ---------- */
TEST(maus_umschalten_laesst_los) { /* Maus am eigenen, aktiven PC */
    mouse_report_t r[40]; uart_packet_t p[40]; D->active_output = D->board_role; mouse_input(1, 5); CHECK(holen(r) == 1 && r[0].buttons == 1); int16_t x = r[0].x, y = r[0].y; leeren();
    set_active_output(D, !D->board_role); CHECK(holen(r) == 1 && r[0].buttons == 0 && r[0].x == x && r[0].y == y && r[0].mode == ABSOLUTE); leeren();
    mouse_input(1, 5); mouse_input(1, 5); CHECK(senden(MOUSE_REPORT_MSG, p) == 2); CHECK(p[0].data[0] == 0 && p[1].data[0] == 0);          /* weiter gehalten: am neuen PC kein Klick */
    mouse_input(3, 5); CHECK(senden(MOUSE_REPORT_MSG, p) == 1 && p[0].data[0] == 2);                                                     /* eine andere Taste zählt */
    mouse_input(0, 5); leeren(); mouse_input(1, 0); CHECK(senden(MOUSE_REPORT_MSG, p) == 1 && p[0].data[0] == 1);                         /* nach dem Loslassen wieder normal */
    CHECK(holen(r) == 0);
}
TEST(maus_umschalten_gegenseite) { /* Maus an der anderen Seite, hier hängt der PC */
    mouse_report_t m = {.buttons = 1, .x = 300, .y = 400}, r[9]; uint8_t ziel[8] = {!D->board_role}; D->active_output = D->board_role;
    receive_packet(MOUSE_REPORT_MSG, &m, 8); CHECK(holen(r) == 1 && r[0].buttons == 1);
    receive_packet(OUTPUT_SELECT_MSG, ziel, 8); CHECK(holen(r) == 1 && r[0].buttons == 0 && r[0].x == 300 && r[0].y == 400);
    receive_packet(MOUSE_REPORT_MSG, &m, 8); CHECK(holen(r) == 1 && r[0].buttons == 0);                                                  /* war noch unterwegs */
    receive_packet(MOUSE_REPEAT_MSG, &m, 8); CHECK(holen(r) == 0);
    receive_packet(OUTPUT_SELECT_MSG, ziel, 8); CHECK(holen(r) == 0);
}
TEST(maus_umschalten_ohne_taste_still) { mouse_report_t r[9]; D->active_output = D->board_role; mouse_input(0, 5); leeren(); set_active_output(D, !D->board_role); CHECK(holen(r) == 0); }
TEST(maus_spielmodus_wechsel) { /* gedrückt als absolute Maus, losgelassen als relative */
    mouse_report_t r[9]; D->active_output = D->board_role; mouse_input(1, 5); leeren(); toggle_gaming_mode_handler(D, NULL); CHECK(holen(r) == 1 && r[0].buttons == 0 && r[0].mode == ABSOLUTE);
    mouse_input(1, 5); CHECK(holen(r) == 1 && r[0].mode == RELATIVE && r[0].buttons == 0); mouse_input(0, 5); mouse_input(1, 0); CHECK(holen(r) == 2 && r[1].buttons == 1);
    toggle_gaming_mode_handler(D, NULL); CHECK(holen(r) == 1 && r[0].mode == RELATIVE && !r[0].buttons && !r[0].x && !r[0].y);
}
TEST(maus_abziehen_laesst_los) { mouse_report_t r[9]; uart_packet_t p[9]; D->active_output = D->board_role; mouse_input(1, 5); leeren(); unplug(2, 1); CHECK(holen(r) == 1 && r[0].buttons == 0);
    mount_hid(2, 1, HID_ITF_PROTOCOL_MOUSE); D->active_output = !D->board_role; mouse_input(1, 5); leeren(); unplug(2, 1); CHECK(senden(MOUSE_REPORT_MSG, p) == 1 && p[0].data[0] == 0);
    mount_hid(2, 1, HID_ITF_PROTOCOL_MOUSE); leeren(); unplug(2, 1); CHECK(senden(MOUSE_REPORT_MSG, p) == 0); }

/* ---------- Paketverlust ---------- */
static uart_packet_t strom[90000]; static unsigned ns;
static void sammeln(void) { while (queue_try_remove(&D->uart_tx_queue, &strom[ns])) ns++; }
static void warte(unsigned ms) { for (unsigned i = 0; i < ms; i += 5) { mouse_repeat_task(D); sammeln(); } }
static void klicken(unsigned n, bool relativ) { D->active_output = !D->board_role; D->gaming_mode = relativ; ns = 0;
    for (unsigned i = 0; i < n; i++) { mouse_input(1, 0); sammeln(); warte(60); if (i % 4 == 0) for (int k = 0; k < 5; k++) { mouse_input(1, 3); sammeln(); } mouse_input(0, 0); sammeln(); warte(60); } }
/* Klicks, die am PC ankommen; am Ende darf nichts gedrückt sein */
static unsigned abspielen(unsigned prozent, bool wiederholung, uint8_t modus, bool *haengt) { mouse_report_t r; uint8_t alt = 0; unsigned c = 0; D->active_output = D->board_role; mouse_buttons_drop(D); leeren();
    for (unsigned i = 0; i < ns; i++) { if ((strom[i].type == MOUSE_REPEAT_MSG && !wiederholung) || (unsigned)rand() % 100 < prozent) continue;
        receive_packet(strom[i].type, strom[i].data, 8); while (queue_try_remove(&D->mouse_queue, &r)) { CHECK(r.mode == modus); c += r.buttons && !alt; alt = r.buttons; } }
    *haengt = alt; return c; }
TEST(mausverlust_gleicht_aus) { bool h; for (int m = ABSOLUTE; m <= RELATIVE; m++) { srand(3); klicken(1500, m == RELATIVE);
        D->link.kbd_repaired = 0; CHECK(abspielen(0, true, m, &h) == 1500 && !h && D->link.kbd_repaired == 0); /* ohne Verlust nie doppelt */
        CHECK(abspielen(5, true, m, &h) == 1500 && !h && D->link.kbd_repaired > 50); CHECK(abspielen(20, true, m, &h) == 1500 && !h); } }
TEST(mausverlust_gegenprobe) { bool h; srand(3); klicken(1500, false); CHECK(abspielen(5, false, ABSOLUTE, &h) < 1480); }
TEST(maus_wiederholung_endet) { D->active_output = !D->board_role; mouse_input(1, 0); ns = 0; sammeln(); ns = 0; warte(1000); CHECK(ns == 200); mouse_input(0, 0); sammeln(); ns = 0; warte(1000); CHECK(ns == MOUSE_REPEAT_RELEASES);
    mouse_input(0, 5); sammeln(); ns = 0; warte(1000); CHECK(ns == 0); } /* reine Bewegung wiederholt nichts */
TEST(maus_wiederholung_nicht_lokal) { D->active_output = D->board_role; mouse_input(1, 0); ns = 0; warte(500); CHECK(ns == 0); }

/* ---------- CRC-16 ---------- */
static unsigned empfangen(void) { for (int i = 0; i < 3000; i++) packet_receiver_task(D); return D->link.rx_ok; }
TEST(crc_rechenprobe) { CHECK(calc_crc16((const uint8_t *)"123456789", 9) == 0x29B1); }
TEST(crc_format_nach_gegenseite) { uart_packet_t p = {.type = SWITCH_LOCK_MSG, .data = {1}}; uint8_t alt[16], neu[16];
    write_raw_packet(alt, &p);
    for (int v = 0; v < 1100; v += 5) { D->fw.peer_version = v; int n = write_link_packet(neu, &p, D); CHECK(n == (v >= 956 ? 13 : 12)); if (n == 12) CHECK(!memcmp(alt, neu, 12)); else CHECK(neu[1] == 0xC3); } 
    D->fw.peer_version = 955; send_value(1, SWITCH_LOCK_MSG); process_uart_tx_task(D); CHECK(io.wire_len == 12); D->fw.peer_version = 956; send_value(1, SWITCH_LOCK_MSG); process_uart_tx_task(D); CHECK(io.wire_len == 13); }
TEST(crc_empfang_beider_formate) { uart_packet_t p = {.type = SWITCH_LOCK_MSG, .data = {1, 0xAA, 0x55, 0xAA, 0xC3, 3, 2, 1}}; uint8_t b[16]; unsigned gut = 0;
    for (int i = 0; i < 2000; i++) { D->switch_lock = false; D->fw.peer_version = rand() % 2 ? 956 : 855; int n = write_link_packet(b, &p, D);
        int k = rand() % n; rx_bytes(b, k); empfangen(); CHECK(!D->switch_lock); rx_bytes(b + k, n - k); CHECK(empfangen() == ++gut && D->switch_lock && D->link.rx_bad == 0); } } /* auch in zwei Stücken */
/* Jeder Fehler mit bis zu drei Bit wird erkannt, auch im Typ; die XOR-Summe übersieht beides */
TEST(crc_bitfehler) { uart_packet_t p = {.type = SWITCH_LOCK_MSG, .data = {1, 2, 3, 4, 5, 6, 7, 8}}, q; uint8_t b[16], a[16]; D->fw.peer_version = 956; write_link_packet(b, &p, D); D->dma_ptr = 0; const int N = 11 * 8; unsigned n = 0;
    for (int i = 0; i < N; i++) for (int j = i; j < N; j++) for (int k = j; k < N; k++) { if (i == j && j == k) ; else if (i == j || j == k) continue;
        memcpy(a, b, 13); a[2 + i / 8] ^= 1 << i % 8; if (j != i) a[2 + j / 8] ^= 1 << j % 8; if (k != j) a[2 + k / 8] ^= 1 << k % 8; memcpy(uart_rxbuf, a, 13); CHECK(!peek_packet(D, &q, 13)); n++; }
    for (int i = 0; i < N; i++) for (int j = i + 1; j < N; j++) { memcpy(a, b, 13); a[2 + i / 8] ^= 1 << i % 8; a[2 + j / 8] ^= 1 << j % 8; memcpy(uart_rxbuf, a, 13); CHECK(!peek_packet(D, &q, 13)); n++; }
    memcpy(uart_rxbuf, b, 13); CHECK(peek_packet(D, &q, 13) && q.type == p.type && !memcmp(q.data, p.data, 8) && verify_checksum(&q)); CHECK(n == 88 + 109736 + 3828);
    write_raw_packet(a, &p); a[2] ^= 1; memcpy(uart_rxbuf, a, 12); CHECK(peek_packet(D, &q, 12)); } /* Gegenprobe: altes Format, falscher Typ, geht durch */
/* Rauschen und gekürzte Pakete: das nächste heile Paket kommt an */
TEST(crc_fehlerstrom) { uart_packet_t p = {.type = SWITCH_LOCK_MSG}; uint8_t b[16]; unsigned gut = 0; srand(5); D->fw.peer_version = 956;
    for (int i = 0; i < 20000; i++) { for (int k = 0; k < 8; k++) p.data[k] = rand(); int n = write_link_packet(b, &p, D); int art = i % 5;
        if (art == 1) b[2 + rand() % 11] ^= 1 + rand() % 255; if (art == 2) { rx_bytes(b, 1 + rand() % 11); continue; } if (art == 3) for (int k = 0; k < 12; k++) b[k] = rand();
        gut += art == 0 || art == 4;
        rx_bytes(b, n); empfangen(); }
    memset(b, 0, 16); rx_bytes(b, 13); empfangen(); CHECK(D->link.rx_ok >= gut && D->link.rx_ok <= gut + 1); }

/* ---------- Einstellungen löschen ---------- */
static void tasten(uint8_t mod, uint8_t a, uint8_t b) { hid_keyboard_report_t r = {.modifier = mod, .keycode = {a, b}}; tuh_hid_report_received_cb(1, 0, (uint8_t *)&r, sizeof(r)); }
static void halten(unsigned ms) { for (unsigned i = 0; i < ms; i += 33) { io.now += 33000; wipe_config_task(D); } }
#define RS KEYBOARD_MODIFIER_RIGHTSHIFT
static void kuerzel(void) { tasten(RS, 0, 0); tasten(RS, HID_KEY_F12, 0); tasten(RS, HID_KEY_F12, HID_KEY_D); }
TEST(loeschen_erst_nach_3s) { uart_packet_t p[9]; leeren(); D->config.jump_threshold = 777; kuerzel(); halten(2900); CHECK(config_erased == 0 && D->config.jump_threshold == 777);
    halten(200); CHECK(config_erased == 1 && D->config.jump_threshold != 777 && senden(WIPE_CONFIG_MSG, p) == 1); halten(20000); CHECK(config_erased == 1); /* weiter gehalten: nur einmal */
    tasten(0, 0, 0); halten(100); kuerzel(); halten(3100); CHECK(config_erased == 2); }
TEST(loeschen_losgelassen) { kuerzel(); halten(1500); tasten(RS, HID_KEY_F12, 0); halten(100); tasten(RS, HID_KEY_F12, HID_KEY_D); halten(2000); CHECK(config_erased == 0); tasten(0, 0, 0); halten(9000); CHECK(config_erased == 0); }
TEST(loeschen_gleiche_meldungen) { for (int i = 0; i < 100; i++) { kuerzel(); halten(33); } CHECK(config_erased == 1); }
TEST(loeschen_abgezogen) { kuerzel(); halten(1000); unplug(1, 0); halten(9000); CHECK(config_erased == 0); }
/* Der PC sieht während des Haltens keine Taste mehr */
TEST(loeschen_pc_sieht_nichts) { uart_packet_t p[9]; D->active_output = D->board_role; keyboard_tick(); /* Abgleich nach dem Anmelden */ kuerzel(); for (int i = 0; i < 9; i++) keyboard_tick(); CHECK(io.nkeys && !io.keys[io.nkeys - 1].modifier && !io.keys[io.nkeys - 1].keycode[0]); tasten(0, 0, 0); halten(100);
    D->active_output = !D->board_role; leeren(); kuerzel(); unsigned n = senden(KEYBOARD_REPORT_MSG, p); CHECK(n && !p[n - 1].data[0] && !p[n - 1].data[2]); }

/* ---------- Gerätenummer ---------- */
static void setzen(uint8_t nr, uint16_t w) { uart_packet_t p = {.type = SET_VAL_MSG, .data = {nr, w & 255, w >> 8}}; handle_api_msgs(&p, D); }
TEST(geraet_speichern) { uint8_t leer[8] = {0}; memset(flash_board, 0xff, sizeof(flash_board)); board_info_init(D); CHECK(!D->board_own.number && !D->board_own.revision && D->board_own.chip == 0x0A33);
    setzen(140, 513); setzen(141, 2); setzen(142, 1); board_info_save(D); CHECK(board_written == 1); board_info_save(D); CHECK(board_written == 1); /* ohne Änderung kein Schreiben */
    handle_wipe_config_msg(NULL, D); CHECK(config_erased == 1); D->board_own = (board_info_t){0}; board_info_init(D); CHECK(D->board_own.number == 513 && D->board_own.revision == 2 && D->board_own.chip == 0x0A33);
    flash_board[4] ^= 1; board_info_init(D); CHECK(!D->board_own.number && !D->board_own.revision); receive_packet(BOARD_INFO_MSG, leer, 8); CHECK(!D->board_peer.known); }
TEST(geraet_uebertragen) { uart_packet_t p[9]; leeren(); D->board_own = (board_info_t){.number = 65535, .chip = 0x6133, .revision = 2}; send_board_info(D); CHECK(senden(BOARD_INFO_MSG, p) == 1); receive_packet(BOARD_INFO_MSG, p[0].data, 8);
    CHECK(D->board_peer.number == 65535 && D->board_peer.chip == 0x6133 && D->board_peer.revision == 2 && D->board_peer.known); }
