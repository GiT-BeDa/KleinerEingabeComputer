/* Hosttests des Firmware-Updates (src/fw_update.c). Aufruf: test <alt.bin> <neu.bin> [<0.802.uf2> [<Original-DeskHop.uf2> ...]] */
#include "main.h"
#include "fw_update.h"
#include <setjmp.h>
#include <stdio.h>
#include <sys/mman.h>

static uint8_t *const FL = (uint8_t *)0x10000000;
static uint8_t alt[STAGING_IMAGE_SIZE], neu[STAGING_IMAGE_SIZE];
static uint64_t now;
static device_t st;
static jmp_buf ende;
enum { WEITER, NEUSTART, BOOTLOADER, STROMWEG };
static const uint8_t *quelle = neu;                 /* was die Gegenseite ausliefert */
static bool ohne_kennung;                           /* Gegenseite antwortet wie das Original, ohne CRC in der Adresse */
static int locked, ops, cut_at, defekt, fails, checks;
static uint64_t last_kick;
#define CHECK(c) do { checks++; if (!(c)) { fails++; printf("FEHLER %s:%d %s\n", __func__, __LINE__, #c); } } while (0)

void critical_section_init(critical_section_t *c) { c->held = false; }
void critical_section_enter_blocking(critical_section_t *c) { if (c->held) abort(); c->held = true; }
void critical_section_exit(critical_section_t *c) { c->held = false; }
void multicore_lockout_start_blocking(void) { if (locked) abort(); locked = 1; }
void multicore_lockout_end_blocking(void) { if (!locked) abort(); locked = 0; }
uint32_t save_and_disable_interrupts(void) { return 0; }
void restore_interrupts(uint32_t x) { (void)x; }
void watchdog_update(void) { last_kick = now; }
uint64_t time_us_64(void) { return now; }
uint8_t toggle_led(void) { return 0; }
void fw_restart(void) { longjmp(ende, NEUSTART); }
void reset_usb_boot(uint32_t a, uint32_t b) { (void)a; (void)b; longjmp(ende, BOOTLOADER); }
static void vor_op(uint64_t dauer) {
    if (!locked) { printf("Flash ohne Kernsperre\n"); abort(); }
    if (cut_at && ++ops == cut_at) longjmp(ende, STROMWEG);
    now += dauer;
    if (now - last_kick > 500000) { printf("Watchdog abgelaufen\n"); abort(); }
}
void flash_range_erase(uint32_t o, size_t n) {
    if (o % 4096 || n % 4096 || o + n > 0x80000) abort();
    memset(FL + o, 0xFF, n / 2);              /* halb gelöscht, falls hier der Strom wegfällt */
    vor_op(400000);
    memset(FL + o, 0xFF, n);
}
void flash_range_program(uint32_t o, const uint8_t *d, size_t n) {
    if (o % 256 || n % 256 || (d >= FL && d < FL + 0x200000)) abort();   /* Quelle muss im RAM liegen */
    for (size_t i = 0; i < n / 2; i++) FL[o + i] &= d[i];
    vor_op(1000 * n / 256);
    for (size_t i = 0; i < n; i++) FL[o + i] &= d[i];
    if (defekt && o < 0x40000) FL[o + 5] &= 0x0F;
}
/* aus utils.c */
uint32_t calc_crc32(const uint8_t *s, size_t n) {
    uint32_t c = 0xffffffff;
    for (size_t i = 0; i < n; i++) c = crc32_lookup_table[(s[i] ^ c) & 0xff] ^ (c >> 8);
    return ~c;
}

static void start(void) {                       /* wie nach dem Einschalten, Flash bleibt */
    memset(&st, 0, sizeof st); locked = 0; last_kick = now;
    memcpy(&st._running_fw, FL + 0x3F000, sizeof st._running_fw);
    queue_init(&st.uart_tx_queue, sizeof(uart_packet_t), UART_QUEUE_LENGTH);
    fw_init(&st);
}
static void frisch(void) { memset(FL, 0xFF, 0x200000); memcpy(FL, alt, sizeof alt); cut_at = ops = defekt = 0; now += 1000000; start(); }
static uint16_t ver(const uint8_t *b) { uint16_t v; memcpy(&v, b + 0x3F004, 2); return v; }

/* Gegenseite: verlust/doppelt in Promille, kaputt = beschädigte Antworten in Promille,
   kipp = Datenwort, das die Gegenseite schon falsch liefert, stumm_ab = Adresse */
typedef struct { int verlust, doppelt, kaputt; int64_t kipp; uint32_t stumm_ab; uint64_t max_us; } gegen_t;
static int lauf(gegen_t g) {
    uint64_t bis = now + g.max_us, hb = 0; bool gekippt = false;
    int r = setjmp(ende);
    if (r) return r;
    while (now < bis) {
        now += 250; if (now - last_kick > 30000) last_kick = now;
        if (now >= hb) { hb = now + 1000000; if (g.stumm_ab) fw_heartbeat(&st, ver(quelle)); }
        firmware_upgrade_task(&st);
        uart_packet_t p;
        while (queue_try_remove(&st.uart_tx_queue, &p)) {
            CHECK(p.type == REQUEST_BYTE_MSG);
            uint32_t a; memcpy(&a, p.data, 4);
            if (a >= g.stumm_ab || rand() % 1000 < g.verlust) continue;
            uint8_t w[4]; memcpy(w, quelle + a, 4);
            if ((int64_t)a == g.kipp && !gekippt) { w[1] ^= 0x10; gekippt = true; }
            uint32_t m = ohne_kennung ? a : fw_tag_address(a, w);
            if (rand() % 1000 < g.kaputt) {                      /* zwei Fehler, die sich in der XOR-Summe aufheben */
                uint8_t b = 1 << rand() % 8; w[rand() % 2] ^= b; w[2 + rand() % 2] ^= b;
                if (rand() % 2) m = a;                            /* oder die CRC fehlt ganz */
            }
            fw_response(&st, m, w);
            if (rand() % 1000 < g.doppelt) fw_response(&st, m, w);
            if (rand() % 1000 < g.doppelt && a >= 4) fw_response(&st, fw_tag_address(a - 4, quelle + a - 4), quelle + a - 4);
        }
    }
    return WEITER;
}
#define OK ((gegen_t){0, 0, 0, -1, 0xFFFFFFFF, 60000000})
static bool laeuft(const uint8_t *b) { return !memcmp(FL, b, STAGING_IMAGE_SIZE); }

static void t_sauber(void) { frisch(); CHECK(!fw_taking_over(&st)); fw_heartbeat(&st, ver(neu)); CHECK(fw_taking_over(&st)); start(); uint64_t t = now; CHECK(lauf(OK) == NEUSTART); CHECK(laeuft(neu)); CHECK(st.fw.retries == 0); printf("  Übernahme in %.1f s (simuliert, Löschen mit 400 ms)\n", (now - t) / 1e6); start(); CHECK(lauf((gegen_t){0, 0, 0, -1, 0xFFFFFFFF, 5000000}) == WEITER); CHECK(!fw_busy(&st)); }
static void t_verlust(void) { frisch(); gegen_t g = OK; g.verlust = 50; g.doppelt = 50; g.max_us = 600000000; CHECK(lauf(g) == NEUSTART); CHECK(laeuft(neu)); CHECK(st.fw.retries > 1000); }
/* Wie am Erstmuster: 4 % der Antworten beschädigt, das Abbild muss trotzdem im ersten Durchgang stimmen */
static void t_beschaedigt(void) { frisch(); uint64_t t = now; gegen_t g = OK; g.kaputt = 40; g.max_us = 200000000; CHECK(lauf(g) == NEUSTART); CHECK(laeuft(neu)); CHECK(st.fw.attempts == 0); CHECK(st.fw.retries > 2000); printf("  4 %% beschädigt: %.1f s, %u Wiederholungen, erster Durchgang gültig\n", (now - t) / 1e6, (unsigned)st.fw.retries); }
static void t_verfaelscht(void) { frisch(); gegen_t g = OK; g.kipp = 0x5000; g.max_us = 50000000; int r = lauf(g); CHECK(r == WEITER); CHECK(laeuft(alt)); CHECK(st.fw.last_error == FW_ERR_CHECKSUM); CHECK(lauf(OK) == NEUSTART); CHECK(laeuft(neu)); }
static void t_stumm(void) {
    frisch(); gegen_t g = OK; g.stumm_ab = 0x8000; g.max_us = 12000000; CHECK(lauf(g) == WEITER);
    CHECK(laeuft(alt)); CHECK(!fw_busy(&st) && !fw_taking_over(&st)); CHECK(st.fw.last_error == FW_ERR_TIMEOUT); CHECK(st.fw.attempts == 1);
    g.max_us = 300000000; CHECK(lauf(g) == WEITER); CHECK(st.fw.attempts == FW_MAX_ATTEMPTS); CHECK(laeuft(alt)); CHECK(!fw_busy(&st));
    start(); CHECK(lauf(OK) == NEUSTART); CHECK(laeuft(neu));
}
static void t_kein_start(void) {
    frisch(); fw_heartbeat(&st, ver(alt)); CHECK(!fw_busy(&st)); fw_heartbeat(&st, 180); CHECK(!fw_busy(&st));
    st.config_mode_active = true; fw_heartbeat(&st, ver(neu)); CHECK(!fw_busy(&st)); CHECK(st.fw.peer_version == ver(neu));
    st.config_mode_active = false; st.reboot_requested = true; fw_heartbeat(&st, ver(neu)); CHECK(!fw_busy(&st));
}
static int kopieren(const uint8_t *b, bool verkehrt) {
    int r = setjmp(ende); if (r) return r;
    for (volatile uint32_t i = 0; i < 1024; i++) {
        uint32_t s = verkehrt ? (i ^ 7) : i; uint8_t ram[256]; memcpy(ram, b + s * 256, 256);
        now += 1000; last_kick = now;
        if (!fw_msc_block(&st, s, 1024, ram)) return -(int)i - 1;
        firmware_upgrade_task(&st);
    }
    for (int i = 0; i < 100; i++) { now += 10000; last_kick = now; firmware_upgrade_task(&st); }
    return WEITER;
}
static void t_laufwerk(void) {
    frisch(); CHECK(kopieren(neu, false) == NEUSTART); CHECK(laeuft(neu));
    frisch(); CHECK(kopieren(neu, true) == NEUSTART); CHECK(laeuft(neu));               /* andere Blockreihenfolge */
    static uint8_t kaputt[STAGING_IMAGE_SIZE]; memcpy(kaputt, neu, sizeof kaputt); kaputt[0x9000] ^= 1;
    frisch(); CHECK(kopieren(kaputt, false) == -1024); CHECK(laeuft(alt)); CHECK(!fw_busy(&st)); CHECK(st.fw.last_error == FW_ERR_CHECKSUM);
    CHECK(kopieren(neu, false) == NEUSTART); CHECK(laeuft(neu));
    uint8_t b[256] = {0}; frisch(); CHECK(!fw_msc_block(&st, 0, 500, b)); CHECK(!fw_msc_block(&st, 1024, 1024, b)); CHECK(!fw_busy(&st));
}
/* Metadaten setzen, das Abbild selbst bleibt unversehrt (die Prüfsumme deckt die Metadaten nicht ab) */
static const uint8_t *mit(uint16_t version, uint16_t kennung) {
    static uint8_t b[STAGING_IMAGE_SIZE]; memcpy(b, neu, sizeof b); memcpy(b + 0x3F004, &version, 2); memcpy(b + 0x3F006, &kennung, 2); return b;
}
static void t_herkunft(void) {
    uint16_t k; memcpy(&k, neu + 0x3F006, 2); CHECK(k == FW_KEC_MARK);                  /* der Build trägt sie ein */
    static const struct { uint16_t v, k; bool gut; } f[] = {{181, 0, 0}, {180, 0x859a, 0}, {900, 0, 0}, {901, 0, 1}, {916, 0, 1}, {941, 0, 1}, {942, 0, 0},
        {1100, 0, 0}, {942, FW_KEC_MARK, 1}, {1101, FW_KEC_MARK, 1}, {181, FW_KEC_MARK, 1}};
    for (unsigned i = 0; i < sizeof f / sizeof *f; i++) {
        const uint8_t *b = mit(f[i].v, f[i].k); frisch(); int r = kopieren(b, false);
        if (f[i].gut) { CHECK(r == NEUSTART); CHECK(laeuft(b)); } else { CHECK(r == -1024); CHECK(laeuft(alt)); CHECK(st.fw.last_error == FW_ERR_FOREIGN); CHECK(!fw_busy(&st)); }
    }
    /* Grund bleibt stehen, auch wenn der PC Blöcke wiederholt; danach geht ein gültiges Abbild */
    frisch(); CHECK(kopieren(mit(181, 0), false) == -1024); uint8_t ram[256]; memcpy(ram, neu + 1023 * 256, 256);
    now += 1000; last_kick = now; CHECK(fw_msc_block(&st, 1023, 1024, ram)); now += 11000000; last_kick = now; firmware_upgrade_task(&st);
    CHECK(!fw_busy(&st)); CHECK(st.fw.last_error == FW_ERR_FOREIGN);
    memcpy(ram, neu, 256); CHECK(fw_msc_block(&st, 0, 1024, ram)); CHECK(st.fw.last_error == FW_ERR_NONE);
    CHECK(kopieren(neu, false) == NEUSTART); CHECK(laeuft(neu));
    /* Gegenseite mit höherer Nummer, aber ohne Kennung: begrenzt oft versucht, nie übernommen */
    quelle = mit(1100, 0); frisch(); gegen_t g = OK; g.max_us = 400000000; CHECK(lauf(g) == WEITER);
    CHECK(laeuft(alt)); CHECK(st.fw.last_error == FW_ERR_FOREIGN); CHECK(st.fw.attempts == FW_MAX_ATTEMPTS);
    /* Echtes Original antwortet ohne CRC in der Adresse: kommt gar nicht erst durch */
    ohne_kennung = true; frisch(); ops = 0; CHECK(lauf(g) == WEITER); CHECK(laeuft(alt)); CHECK(st.fw.last_error == FW_ERR_TIMEOUT); CHECK(ops == 0);
    ohne_kennung = false; quelle = neu;
}
static void t_laufwerk_abbruch(void) {
    frisch(); uint8_t ram[256];
    for (uint32_t i = 0; i < 300; i++) { memcpy(ram, neu + i * 256, 256); now += 1000; last_kick = now; CHECK(fw_msc_block(&st, i, 1024, ram)); }
    CHECK(kopieren(neu, false) == NEUSTART); CHECK(laeuft(neu));                        /* gleich noch einmal von vorn */
    frisch(); for (uint32_t i = 0; i < 300; i++) { memcpy(ram, neu + i * 256, 256); now += 1000; last_kick = now; fw_msc_block(&st, i, 1024, ram); }
    now += 11000000; last_kick = now; firmware_upgrade_task(&st); CHECK(!fw_busy(&st)); CHECK(laeuft(alt));
}
static void t_laufwerk_verdraengt(void) {
    frisch(); gegen_t g = OK; g.max_us = 3000000; CHECK(lauf(g) == WEITER); CHECK(st.fw.source == FW_UART);
    CHECK(kopieren(neu, false) == NEUSTART); CHECK(laeuft(neu)); CHECK(st.fw.attempts == 0);
}
/* Strom weg vor jeder einzelnen Flash-Operation: alte Firmware ganz, neue ganz oder Startblock ungültig (Bootloader) */
static void t_stromausfall(void) {
    int alt_n = 0, neu_n = 0, boot_n = 0, n;
    for (n = 1;; n++) {
        frisch(); cut_at = n; int r = kopieren(neu, false);
        if (r == NEUSTART) break;
        CHECK(r == STROMWEG);
        if (laeuft(alt)) alt_n++; else if (laeuft(neu)) neu_n++; else { boot_n++; CHECK(memcmp(FL, neu, 256) != 0); CHECK(memcmp(FL, alt, 256) != 0); }   /* Startcode ungültig */
    }
    CHECK(alt_n >= 1024 + 64);
    printf("  Stromausfall an %d Stellen: %d alte Firmware intakt, %d neue vollständig, %d USB-Bootloader\n", n - 1, alt_n, neu_n, boot_n);
}
static void t_flash_defekt(void) { frisch(); defekt = 1; CHECK(kopieren(neu, false) == BOOTLOADER); for (int i = 0; i < 4096; i++) if (FL[i] != 0xFF) { CHECK(0); break; } }

int main(int c, char **v) {
    if (c < 3 || mmap(FL, 0x200000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) != FL) return 2;
    FILE *f = fopen(v[1], "rb"); if (!f || fread(alt, 1, sizeof alt, f) != sizeof alt) return 2; fclose(f);
    f = fopen(v[2], "rb"); if (!f || fread(neu, 1, sizeof neu, f) != sizeof neu) return 2; fclose(f);
    CHECK(fw_image_valid(alt)); CHECK(fw_image_valid(neu)); CHECK(ver(neu) > ver(alt));
#define T(x) do { printf("%s\n", #x); t_##x(); } while (0)
    T(sauber); T(verlust); T(beschaedigt); T(verfaelscht); T(stumm); T(kein_start); T(laufwerk); T(herkunft); T(laufwerk_abbruch); T(laufwerk_verdraengt); T(stromausfall); T(flash_defekt);
    if (c > 3) { static uint8_t u[1024 * 512], b[STAGING_IMAGE_SIZE]; f = fopen(v[3], "rb"); CHECK(f && fread(u, 1, sizeof u, f) == sizeof u); for (int i = 0; i < 1024; i++) memcpy(b + i * 256, u + i * 512 + 32, 256);
        printf("0.802 über Laufwerk (Prüfsumme an alter Stelle)\n"); frisch(); CHECK(ver(b) == 902); CHECK(kopieren(b, false) == NEUSTART); CHECK(laeuft(b)); }
    for (int i = 4; i < c; i++) { static uint8_t u[1024 * 512], b[STAGING_IMAGE_SIZE]; f = fopen(v[i], "rb"); CHECK(f && fread(u, 1, sizeof u, f) == sizeof u); if (f) fclose(f); for (int j = 0; j < 1024; j++) memcpy(b + j * 256, u + j * 512 + 32, 256);
        printf("Original-DeskHop %d über Laufwerk\n", ver(b)); CHECK(fw_image_valid(b)); frisch(); CHECK(kopieren(b, false) == -1024); CHECK(laeuft(alt)); CHECK(st.fw.last_error == FW_ERR_FOREIGN); }
    printf("%d Prüfungen, %d Fehler\n", checks, fails); return fails != 0;
}
