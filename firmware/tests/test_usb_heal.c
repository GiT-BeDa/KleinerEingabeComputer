/* Hosttests: wann startet KEC seinen USB-Geräteteil neu? Bau:
   gcc -Wall -Wextra -Werror -DHEAL_LOGIC_ONLY -I deskhop/src/include tests/test_usb_heal.c deskhop/src/usb_heal_logic.c */
#include <stdio.h>
#include <string.h>
#include "usb_heal.h"
static int fails, checks;
#define CHECK(c) do { checks++; if (!(c)) { fails++; printf("FEHLER Zeile %d: %s\n", __LINE__, #c); } } while (0)
static heal_state_t st; static heal_inputs_t in; static int neu, an, auf; static uint32_t t_neu, t_an;
static void start(void) { memset(&st, 0, sizeof st); in = (heal_inputs_t){.now_ms = 4294967000u, .own_pc = true, .connected = true, .mounted = true}; neu = an = auf = 0; } /* Zeitüberlauf im Test */
static void lauf(unsigned ms) { while (ms--) { in.now_ms++; switch (heal_step(&st, &in)) {
    case HEAL_DO_RESTART: neu++; t_neu = in.now_ms; in.mounted = in.suspended = in.wake_refused = in.busy[0] = in.busy[1] = in.unasked[0] = in.unasked[1] = false; break;
    case HEAL_DO_CONNECT: an++; t_an = in.now_ms; break; case HEAL_DO_GIVE_UP: auf++; break; default: break; } } }
static void anmelden(void) { in.mounted = true; heal_mounted(&st); }
int main(void) {
    /* Normalbetrieb: jede Meldung wird nach 1 ms abgeholt */
    start(); for (int i = 0; i < 20000; i++) { in.busy[0] = i & 1; lauf(1); if (!in.busy[0]) heal_delivered(&st, 0); } CHECK(neu == 0);
    in.busy[0] = false; lauf(1); /* letzte Meldung abgeholt */
    /* Maus mit 1000 Hz: jede Meldung wird abgeholt, die nächste liegt aber sofort wieder bereit, also immer belegt (Fehlalarme in 0.818) */
    for (int e = 0; e < 2; e++) { start(); heal_delivered(&st, e); in.busy[e] = true; for (int i = 0; i < 20000; i++) { lauf(1); heal_delivered(&st, e); } CHECK(neu == 0); }
    start(); in.busy[0] = false; heal_delivered(&st, 0);
    /* knapp unter der Grenze */
    in.busy[0] = true; lauf(HEAL_STUCK_MS); in.busy[0] = false; lauf(1); in.busy[0] = true; lauf(HEAL_STUCK_MS); CHECK(neu == 0);
    /* Hänger: Neustart, Pause, Anmelden, danach wieder normal */
    lauf(1); CHECK(neu == 1 && st.reason == HEAL_IN_FLIGHT); lauf(HEAL_OFF_MS); CHECK(an == 1 && t_an - t_neu == HEAL_OFF_MS);
    lauf(300); anmelden(); lauf(10); CHECK(st.phase == HEAL_WATCH && neu == 1); heal_delivered(&st, 0); CHECK(st.series == 0); lauf(10000); CHECK(neu == 1);
    /* klemmt schon vor der ersten Meldung (Seite A, 30.12. 22:35, von 0.819 übersehen): nach 3 s eingreifen */
    start(); in.busy[0] = true; lauf(HEAL_REOPEN_MS); CHECK(neu == 0); lauf(1); CHECK(neu == 1 && st.reason == HEAL_IN_FLIGHT); lauf(900); anmelden(); heal_delivered(&st, 0); lauf(10000); CHECK(neu == 1);
    start(); in.suspended = in.wake_refused = true; lauf(HEAL_WAKE_MS + 1); CHECK(neu == 1 && st.reason == HEAL_NO_WAKEUP);
    /* PC öffnet die Geräte erst nach 2,9 s */
    start(); in.busy[0] = true; lauf(2900); heal_delivered(&st, 0); in.busy[0] = false; lauf(10000); CHECK(neu == 0);
    /* PC fragt nie ab (denkbar im BIOS): höchstens 3 Versuche, dann Ruhe */
    start(); for (int i = 0; i < 20; i++) { in.busy[0] = true; lauf(5000); if (!in.mounted) anmelden(); } CHECK(neu == HEAL_MAX_SERIES);
    /* relative Maus ungenutzt: nie */
    start(); in.busy[1] = true; lauf(60000); CHECK(neu == 0);
    /* nach Neuanmeldung durch den PC gilt das wieder */
    start(); heal_delivered(&st, 0); heal_delivered(&st, 1); heal_mounted(&st); in.busy[0] = in.busy[1] = true; lauf(HEAL_REOPEN_MS); CHECK(neu == 0); lauf(1); CHECK(neu == 1);
    /* bleibt es klemmen: höchstens 3 Versuche, dann Ruhe, nach einer Abholung wieder scharf */
    start(); heal_delivered(&st, 0); for (int i = 0; i < 20; i++) { in.busy[0] = true; lauf(5000); if (!in.mounted) anmelden(); } CHECK(neu == HEAL_MAX_SERIES);
    heal_delivered(&st, 0); in.busy[0] = false; lauf(1); in.busy[0] = true; lauf(1000); CHECK(neu == HEAL_MAX_SERIES + 1);
    /* relative Maus: nur ein Versuch ohne neue Abholung (Schnittstelle kann am PC ungenutzt sein) */
    start(); heal_delivered(&st, 1); in.busy[1] = true; lauf(1000); CHECK(neu == 1); anmelden(); in.busy[1] = true; lauf(60000); CHECK(neu == 1);
    /* PC schläft und darf geweckt werden, oder es wartet nichts */
    start(); heal_delivered(&st, 0); in.suspended = in.busy[0] = true; lauf(60000); CHECK(neu == 0);
    /* gilt als schlafend, Aufwecken verweigert */
    in.wake_refused = true; lauf(HEAL_WAKE_MS); CHECK(neu == 0); lauf(1); CHECK(neu == 1 && st.reason == HEAL_NO_WAKEUP);
    /* schläft der PC wirklich und lässt sich nicht wecken, bleibt es bei diesem einen Versuch */
    anmelden(); for (int i = 0; i < 10; i++) { in.suspended = in.wake_refused = true; lauf(10000); } CHECK(neu == 1);
    /* nach einem Neustart öffnet der PC die Geräte erst nach und nach: kein zweiter Neustart (0.818: 4 in 5 s) */
    start(); heal_delivered(&st, 0); in.busy[0] = true; lauf(HEAL_STUCK_MS + 1); CHECK(neu == 1); lauf(900); anmelden(); in.busy[0] = true; lauf(2500); CHECK(neu == 1);
    heal_delivered(&st, 0); lauf(HEAL_STUCK_MS); CHECK(neu == 1);
    /* nach einem Reset nicht wieder eingerichtet; der PC antwortet nie: 3 Versuche, dann Ruhe */
    start(); in.mounted = false; lauf(HEAL_UNMOUNTED_MS); CHECK(neu == 0); lauf(1); CHECK(neu == 1 && st.reason == HEAL_UNMOUNTED);
    /* Anmeldung scheitert dauerhaft (Seite A, 31.12. 00:05, PC wach): 3 schnelle Versuche, dann alle 10 s weiter */
    lauf(600000); CHECK(neu >= 60 && neu <= 64 && an - neu <= 0 && an - neu >= -1);
    { int vor = neu; lauf(HEAL_RETRY_MS); anmelden(); lauf(60000); CHECK(neu - vor <= 1); vor = neu; lauf(60000); CHECK(neu == vor); }
    /* PC aus oder schläft: nach den schnellen Versuchen Ruhe */
    start(); in.mounted = false; for (int i = 0; i < 100000; i++) { in.suspended = true; lauf(1); } CHECK(neu == HEAL_MAX_SERIES);
    /* normale Neuanmeldung durch den PC dauert höchstens etwa 1 s */
    start(); in.mounted = false; lauf(1000); anmelden(); lauf(5000); CHECK(neu == 0);
    /* nie angemeldet, kein eigener PC, Update läuft */
    start(); in.connected = in.mounted = false; lauf(60000); CHECK(neu == 0);
    start(); heal_delivered(&st, 0); in.busy[0] = true; in.own_pc = false; lauf(60000); CHECK(neu == 0);
    start(); heal_delivered(&st, 0); in.busy[0] = in.blocked = true; lauf(60000); CHECK(neu == 0); in.blocked = false; lauf(HEAL_STUCK_MS); CHECK(neu == 0); lauf(1); CHECK(neu == 1);
    /* Controller taub, keine Eingabe wartet (Seite A, 30.12. 22:56, Pixel war aktiv): sofort eingreifen */
    start(); in.sof_age_ms = HEAL_DEAF_MS - 1; lauf(60000); CHECK(neu == 0); in.sof_age_ms = HEAL_DEAF_MS; lauf(1); CHECK(neu == 1 && st.reason == HEAL_DEAF);
    /* PC schläft wirklich: kein Rahmenanfang, aber suspended. Beim Aufwachen auch nicht */
    start(); in.suspended = true; in.sof_age_ms = 3600000; lauf(60000); CHECK(neu == 0); in.suspended = false; in.sof_age_ms = 0; lauf(60000); CHECK(neu == 0);
    /* Hänger in Serie, jeweils gleich nach der Anmeldung (Seite A, 30.12. 23:01): 3 schnelle Versuche, dann alle 10 s weiter */
    start(); in.sof_age_ms = 5000; for (int i = 0; i < 3; i++) { lauf(1000); anmelden(); } CHECK(neu == HEAL_MAX_SERIES);
    uint32_t dritter = t_neu; lauf(HEAL_RETRY_MS - (in.now_ms - dritter) - 1); CHECK(neu == HEAL_MAX_SERIES); lauf(1); CHECK(neu == HEAL_MAX_SERIES + 1);
    for (int i = 0; i < 600; i++) { lauf(1000); if (!in.mounted) anmelden(); } CHECK(neu >= 62 && neu <= 64);
    /* danach gesund: nach 10 s gelten wieder 3 schnelle Versuche */
    in.sof_age_ms = 0; lauf(HEAL_HEALTHY_MS + 1000); if (!in.mounted) anmelden(); lauf(HEAL_HEALTHY_MS + 1000); neu = 0; in.sof_age_ms = 5000; for (int i = 0; i < 3; i++) { lauf(1000); anmelden(); } CHECK(neu == 3);
    /* abstecken macht sofort wieder scharf */
    lauf(1000); CHECK(neu == 3); in.own_pc = false; lauf(10); in.own_pc = true; lauf(1); CHECK(neu == 4);
    /* unbenutzte Seite, jede Minute ein Hänger, nie eine Eingabe: jedes Mal heilen */
    start(); for (int i = 0; i < 20; i++) { in.sof_age_ms = 5000; lauf(1000); in.sof_age_ms = 0; anmelden(); lauf(60000); } CHECK(neu == 20);
    /* Update läuft */
    start(); in.blocked = true; in.sof_age_ms = 5000; lauf(60000); CHECK(neu == 0); in.blocked = false; heal_delivered(&st, 0); in.sof_age_ms = 0; in.busy[0] = true; lauf(HEAL_STUCK_MS + 1); CHECK(neu == 1); lauf(2);
    /* Fehlalarm vom 02.01.2027, 13:22, Seite B: Beim Hochfahren holt der PC eine Meldung ab und fragt dann nicht mehr */
    for (int e = 0; e < 2; e++) { start(); heal_delivered(&st, e); in.busy[e] = in.unasked[e] = true; lauf(HEAL_UNASKED_MS); CHECK(neu == 0);
        /* meldet er sich wieder, ist alles gut */ heal_delivered(&st, e); in.busy[e] = in.unasked[e] = false; lauf(60000); CHECK(neu == 0);
        /* fragt er und bekommt nichts, gilt weiter die kurze Frist, auch wenn die Meldung vorher lange lag */
        heal_delivered(&st, e); in.busy[e] = in.unasked[e] = true; lauf(20000); in.unasked[e] = false; lauf(HEAL_STUCK_MS); CHECK(neu == 0); lauf(1); CHECK(neu == 1); }
    /* Sicherheitsnetz: fragt er gar nicht mehr, genau ein Versuch */
    for (int e = 0; e < 2; e++) { start(); heal_delivered(&st, e); in.busy[e] = in.unasked[e] = true; lauf(HEAL_UNASKED_MS); CHECK(neu == 0); lauf(1); CHECK(neu == 1);
        lauf(900); anmelden(); in.busy[e] = in.unasked[e] = true; lauf(3600000); CHECK(neu == 1); }
    /* noch nie etwas abgeholt (BIOS, Startmenü): nie */
    start(); in.busy[0] = in.busy[1] = in.unasked[0] = in.unasked[1] = true; lauf(3600000); CHECK(neu == 0);
    /* taub bleibt taub, auch wenn die Meldung abholbereit liegt */
    start(); heal_delivered(&st, 0); in.busy[0] = in.unasked[0] = true; in.sof_age_ms = HEAL_DEAF_MS; lauf(1); CHECK(neu == 1 && st.reason == HEAL_DEAF);
    /* PC während der Pause abgesteckt: KEC schaltet den Pullup nicht selbst ein */
    in.own_pc = false; lauf(5000); CHECK(an == 0 && st.phase == HEAL_WATCH);
    printf("%d Prüfungen, %d Fehler\n", checks, fails); return fails != 0;
}
