#include "test.h"
void rx_bytes(const uint8_t *, unsigned);
static void raw(uint8_t *d, uint8_t type, const uint8_t *data) { uart_packet_t p = {.type = type}; memcpy(p.data, data, 8); write_raw_packet(d, &p); }
static void rx(void) { for (int i = 0; i < 40; i++) packet_receiver_task(&global_state); }
static uint32_t letzte[2];
static unsigned answers(void) { uart_packet_t p; unsigned n = 0; while (queue_try_remove(&global_state.uart_tx_queue, &p)) if (p.type == RESPONSE_BYTE_MSG) { n++; memcpy(letzte, p.data, 8); } return n; }
/* Ein verlorenes Byte kostet nur ein Paket, nicht das folgende; auch über das Ende des Ringpuffers hinweg */
TEST(leitung_resync) {
    uint8_t a[12], z[8] = {0}; unsigned good = 0;
    for (int i = 0; i < 200; i++) {
        z[0] = i; z[2] = 0xAA; z[3] = 0x55; raw(a, SWITCH_LOCK_MSG, z);
        if (i % 10 == 5) rx_bytes(a + 0, 7), rx_bytes(a + 8, 4); else rx_bytes(a, 12), good++;
        rx();
    }
    for (int i = 0; i < 2; i++) { raw(a, SWITCH_LOCK_MSG, z); rx_bytes(a, 12); rx(); good++; }
    CHECK(global_state.link.rx_ok == good); CHECK(global_state.link.rx_bad >= 20);
}
/* Alte Gegenseite (unsicheres Update) bekommt keine Firmware, ab 904 schon */
TEST(alte_gegenseite_bekommt_nichts) {
    uint32_t a[2] = {0};
    receive_packet(REQUEST_BYTE_MSG, a, 8); CHECK(answers() == 0);
    uint16_t v[4] = {903}; receive_packet(HEARTBEAT_MSG, v, 8); receive_packet(REQUEST_BYTE_MSG, a, 8); CHECK(answers() == 0);
    v[0] = 904; receive_packet(HEARTBEAT_MSG, v, 8); receive_packet(REQUEST_BYTE_MSG, a, 8); CHECK(answers() == 1);
    a[0] = 2; receive_packet(REQUEST_BYTE_MSG, a, 8); a[0] = STAGING_IMAGE_SIZE; receive_packet(REQUEST_BYTE_MSG, a, 8); CHECK(answers() == 0);
}
/* Heartbeat läuft auch während eines Updates weiter */
TEST(lebenszeichen_waehrend_update) {
    global_state.fw.source = FW_UART; global_state.config.output[0].os = LINUX; heartbeat_output_task(&global_state);
    uart_packet_t p; bool seen = false; while (queue_try_remove(&global_state.uart_tx_queue, &p)) seen |= p.type == HEARTBEAT_MSG; CHECK(seen);
}
/* 0.804 bis 0.807 erwarten die reine Adresse, ab 0.808 mit CRC in den oberen Bits */
TEST(antwort_mit_crc_ab_908) {
    uint32_t a[2] = {0x1234, 0}; uint16_t v[4] = {907};
    receive_packet(HEARTBEAT_MSG, v, 8); receive_packet(REQUEST_BYTE_MSG, a, 8); CHECK(answers() == 1); CHECK(letzte[0] == 0x1234);
    v[0] = 908; receive_packet(HEARTBEAT_MSG, v, 8); receive_packet(REQUEST_BYTE_MSG, a, 8); CHECK(answers() == 1);
    CHECK((letzte[0] & 0x3FFFF) == 0x1234); CHECK(letzte[0] == fw_tag_address(0x1234, (uint8_t *)&letzte[1])); CHECK(letzte[0] >> 18);
}
