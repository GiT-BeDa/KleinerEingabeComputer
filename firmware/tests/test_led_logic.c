/* Hosttests der LED-Anzeige */
#include <stdio.h>
#include "led_logic.h"
static int fails, checks;
#define CHECK(c, m) do { checks++; if (!(c)) { fails++; printf("FEHLER: %s (Zeile %d)\n", m, __LINE__); } } while (0)
static uint16_t at(led_inputs_t in, uint32_t ms) { in.now_ms = ms; return led_level(&in); }
/* Blitze je Zeitraum, abgetastet wie in der Firmware mit 30 Hz */
static int blitze(led_inputs_t in, uint32_t von, uint32_t bis, uint32_t versatz) {
    int n = 0; uint16_t alt = 0;
    for (uint32_t t = von + versatz; t < bis; t += 33) { uint16_t l = at(in, t); if (l && !alt) n++; alt = l; }
    return n;
}
int main(void) {
    led_inputs_t aktiv = {.own_pc = true, .active_on = true}, ruhig = {.own_pc = true}, fremd = {0};
    led_inputs_t fehler = {.own_pc = true, .active_on = true, .fault = true}, fehler_fremd = {.fault = true};
    bool an = true, aus = true; for (uint32_t t = 0; t < 10000; t += 7) { an &= at(aktiv, t) == LED_FULL; aus &= at(ruhig, t) == 0; }
    CHECK(an, "aktiv: dauerhaft voll an"); CHECK(aus, "eigener PC, nicht aktiv: dauerhaft aus");
    CHECK(at(fremd, 0) == 0 && at(fremd, 3000) == LED_BREATH_MAX && at(fremd, 6000) == 0, "Atmen: 6 s von dunkel über gedämpft hell nach dunkel");
    int sprung = 0, hoechst = 0, wechsel = 0, richtung = 1;
    for (uint32_t t = 0; t < 6000; t += 33) {
        int l = at(fremd, t), d = at(fremd, t + 33) - l;
        if (l > hoechst) hoechst = l;
        if (d * richtung < 0) { richtung = -richtung; wechsel++; }
        if (d < 0) d = -d;
        if (d > sprung) sprung = d;
    }
    CHECK(hoechst <= (int)LED_FULL / 3, "Atmen: höchstens ein Drittel der vollen Helligkeit");
    CHECK(sprung <= (int)LED_BREATH_MAX / 30, "Atmen: keine sichtbaren Sprünge bei 30 Hz");
    CHECK(wechsel <= 2, "Atmen: steigt einmal, fällt einmal, kein Zittern");
    bool zwei = true; for (uint32_t v = 0; v < 33; v++) { zwei &= blitze(fehler, 0, 2000, v) == 2 && blitze(fehler_fremd, 4000, 6000, v) == 2; }
    CHECK(zwei, "Störung: genau zwei Blitze je 2 s, auch auf der fremdversorgten Seite");
    CHECK(at(fehler, 1000) == 0, "Störung: Pause dunkel, nicht mit „aktiv“ verwechselbar");
    led_inputs_t s = fremd; s.status_only = true; CHECK(at(s, 3000) == 0, "nur Status: kein Atmen");
    s.fault = true; CHECK(at(s, 50) == LED_FULL, "nur Status: Störung sichtbar");
    led_inputs_t u = fehler_fremd; u.updating = true; bool gleich = true;
    for (uint32_t v = 0; v < 33; v++) gleich &= blitze(u, 0, 5000, v) == 25;
    CHECK(gleich, "Update: aufgeregt, fünfmal je Sekunde ohne Pause, auch bei Störung oder ohne eigenen PC");
    u.disabled = true; CHECK(at(u, 0) == 0, "LED aus: bleibt auch beim Update aus");
    led_inputs_t d = fehler; d.disabled = true; bool dunkel = true; for (uint32_t t = 0; t < 4000; t += 10) dunkel &= at(d, t) == 0;
    CHECK(dunkel, "LED aus: bleibt aus, auch bei Störung");
    CHECK(at(fremd, 0xFFFFFFFFu) <= LED_BREATH_MAX && at(aktiv, 0xFFFFFFFFu) == LED_FULL, "Zählerüberlauf nach 49 Tagen");
    printf("%d Prüfungen, %d Fehler\n", checks, fails); return fails != 0;
}
