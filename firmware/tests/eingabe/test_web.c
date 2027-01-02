#include "test.h"
/* Lesefelder der Webkonfiguration (src/protocol.c). Mit KEC_WEB_DUMP=<Datei> landen die Antworten auf „Alles lesen“ dort,
   tests/webseite spielt sie der Seite im Browser vor. */
#define D (&global_state)
static uint8_t antwort[HID_QUEUE_LENGTH][RAW_PACKET_LENGTH]; static unsigned na;
static void alles_lesen(void) {
    hid_generic_pkt_t p; na = 0;
    D->config_mode_active = true;
    handle_api_read_all_msg(NULL, D);
    while (queue_try_remove(&D->hid_queue_out, &p)) { CHECK(p.len == RAW_PACKET_LENGTH); memcpy(antwort[na++], p.data, RAW_PACKET_LENGTH); }
    const char *ziel = getenv("KEC_WEB_DUMP");
    if (ziel) { FILE *f = fopen(ziel, "w"); CHECK(f); for (unsigned i = 0; i < na; i++) { for (int j = 0; j < RAW_PACKET_LENGTH; j++) fprintf(f, "%02x", antwort[i][j]); fputc('\n', f); } fclose(f); }
}
static uint32_t feld(uint8_t nr) { for (unsigned i = 0; i < na; i++) if (antwort[i][3] == nr) { uint32_t w; memcpy(&w, &antwort[i][4], 4); return w; } CHECK(!"Feld fehlt"); return 0; }
static void werte(void) {
    D->_running_fw.version = 941; D->fw.peer_version = 941; D->peer_running = true;
    D->power_own  = (power_diag_t){.sys_mv = 4930, .port_mv = 4900, .flags = 15, .sys_min_mv = 4914, .port_min_mv = 4865, .pc_resets = 3, .temp_c10 = 412, .temp_max_c10 = 478};
    D->power_peer = (power_diag_t){.sys_mv = 4561, .port_mv = 4552, .flags = 4, .sys_min_mv = 4104, .port_min_mv = 4527, .pc_resets = 65535, .temp_c10 = 380, .temp_max_c10 = 396};
    D->board_own = (board_info_t){.number = 1, .chip = 0x0A33, .revision = BOARD_REV_C3_WIRE}; D->board_peer = (board_info_t){.chip = 0xF00D, .known = 1};
    D->link.rx_bad = 70000; D->link.peer_rx_bad = 255; D->link.hid_mounts = 2; D->link.peer_blinks = 1; D->link.kbd_repaired = 6; D->link.peer_kbd_repaired = 300;
}
TEST(web_felder) {
    werte(); D->board_role = 1; D->usb_heal.count = 260; D->peer_usb_heals = 62; D->peer_heal = (heal_diag_t){.reason = 4, .sof_age_ms = 255, .sie_status = 1u << 27};
    alles_lesen();
    CHECK(na == get_field_map_length() && na < HID_QUEUE_LENGTH);
    CHECK(feld(107) == 412 && feld(108) == 478 && feld(109) == 3 && feld(117) == 380 && feld(118) == 396 && feld(119) == 65535);
    CHECK(feld(133) == 1 && feld(134) == 1 && feld(135) == 62 && feld(136) == 4 && feld(137) == 255 && feld(138) == 1u << 27 && feld(139) == 300);
    for (unsigned i = 0; i < na; i++) for (unsigned j = 0; j < i; j++) CHECK(antwort[i][3] != antwort[j][3]); /* keine Nummer doppelt */
}
TEST(web_nur_lesen) { /* Statusfelder lassen sich nicht beschreiben */
    werte(); for (int nr = 90; nr < 147; nr++) { if (nr == 140 || nr == 141) continue; uart_packet_t p = {.type = SET_VAL_MSG, .data = {[0] = nr, [1] = 9, [2] = 9}}; device_t vorher = *D; handle_api_msgs(&p, D); D->config_mode_timer = vorher.config_mode_timer; CHECK(!memcmp(&vorher, D, sizeof(vorher))); }
}
/* Bilder für den Browsertest */
TEST(web_bild_gut) { werte(); D->board_role = 0; alles_lesen(); }
TEST(web_bild_stoerung) { werte(); D->board_role = 1; D->fw.peer_version = 929; D->config.output[0].os = ANDROID; D->usb_heal.count = 2; D->usb_heal.reason = 3; D->peer_usb_heals = 63;
    D->peer_heal = (heal_diag_t){.reason = 4, .sof_age_ms = 255, .sie_status = 1u << 27}; D->power_own.faults = 2; D->power_own.sys_min_mv = 4180; D->power_peer.faults = 1; D->power_peer.port_min_mv = 3100;
    D->fw.last_error = FW_ERR_FOREIGN; D->link.peer_fw_error = FW_ERR_TIMEOUT; alles_lesen(); }
TEST(web_bild_stumm) { werte(); D->board_role = 0; D->peer_running = false; alles_lesen(); }
