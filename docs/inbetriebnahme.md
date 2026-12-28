# KEC – Flashen, Inbetriebnahme und Prüfplan (Erstmuster)

Status dieses Dokuments: **Anleitung und Prüfplan, noch nicht an Hardware durchgeführt.** Alle Werte in der Spalte „Soll“ sind berechnet oder aus Datenblättern; die Spalte „Ist“ ist beim Erstmuster auszufüllen.

## 0. Lage der Anschlüsse und Prüfpunkte

Die Platine (60 × 54 mm) ist weitgehend spiegelsymmetrisch: Domäne B ist das Spiegelbild von Domäne A an der Mittelachse, nur der RP2040-Block (Chip, Flash, Quarz, USB-C-Buchse, Prüfpunkte) ist auf B verschoben statt gespiegelt. Beide PC-Anschlüsse (USB-C) liegen an der Oberkante (hinten), beide Anschlüsse für Tastatur und Maus (USB-A) an der Unterkante (vorne). Blick auf die Bestückungsseite, Beschriftung „PC A“ oben links:

| Element | Domäne A (linke Hälfte) | Domäne B (rechte Hälfte) |
|---|---|---|
| USB-C zum PC (Beschriftung „PC A“/„PC B“) | J101, Oberkante links | J201, Oberkante rechts |
| USB-A für Tastatur/Maus (Beschriftung „Tastatur/Maus“) | J102, Unterkante links | J202, Unterkante rechts |
| SWCLK / SWDIO / GND / BOOT | TP101 / TP102 / TP104 / TP105, linker Rand Mitte | TP201 / TP202 / TP204 senkrecht untereinander links unterhalb von U204, TP205 rechts daneben |
| RUN (Reset) | TP103, rechts neben R108 | TP203, unter TP205 |
| Status-LED | D101, unten links | D201, unten rechts |

Trennstreifen (4 mm, Beschriftung „Trennung 4 mm“) senkrecht in der Mitte. U301 (ISO7721) und die Module PS301/PS302 überbrücken ihn.

## 1. Sichtprüfung (unbestückte/bestückte Platine)

1. Bestückung gegen `release/fertigung/bom_jlc.csv` und Bestückungsansicht prüfen (Polarität LED D101/D201, Pin 1 von U104/U204, U105/U205, U301, Lage der Module PS301/PS302).
2. Trennstreifen in der Mitte (4 mm breit) frei von Lötzinn, Flussmittelresten und Bauteilen; nur U301 und die beiden Module überbrücken ihn.
3. Widerstand zwischen GND_A (z. B. TP104) und GND_B (TP204) mit Isolationsmessgerät/Ohmmeter: Soll „offen“ (> 100 MΩ bei 500 V DC, falls Isolationsprüfer vorhanden). Hochspannungsprüfung über 500 V nur mit geeigneter Ausrüstung; Modul-Datenblatt: 3 kV DC/1 min.

## 2. Erste Spannung ohne Firmware (Strombegrenzung)

Labornetzteil 5,0 V, Strombegrenzung 150 mA, über USB-C-Breakout an J101 (VBUS/GND). J201 offen, keine USB-A-Geräte.

| Nr. | Messpunkt | Soll | Ist |
|---|---|---|---|
| M1 | Strom ohne Firmware (Flash leer, RP2040 im USB-Boot) | ca. 20–40 mA (Annahme) | |
| M2 | A_3V3 (C104) | 3,3 V ± 2 % | |
| M3 | A_SYS (C102) | VBUS − < 50 mV | |
| M4 | B_MODOUT (C228/C128 je Seite) | 0 V (Wandler aus, EN-Pulldown) | |
| M5 | A_VPORT (USB-A) | 0 V (Port aus) | |
| M6 | LOCAL_PWR A (Pin 36 bzw. R107) | 3,3 V (VIN1 aktiv) | |

## 3. Firmware aufspielen

> **Nie die Original-Firmware von hrvach/deskhop aufspielen**, auch nicht als „Update“. Sie kennt die Schalter für die
> USB-A-Anschlüsse nicht: Tastatur und Maus bleiben stromlos, damit fallen auch die Tastenkürzel für ein Update aus.
> Rückweg dann nur über die BOOT-Prüfpunkte (Schritt 2). Immer `release/firmware/kec.uf2` aus diesem Projekt verwenden.

Jede Domäne hat einen eigenen RP2040 mit eigenem Flash. Beide erhalten **dasselbe** Abbild `release/firmware/kec.uf2`; die Rolle (A/B) erkennt die Firmware selbst (Upstream-Verfahren `board_autoprobe`: A sieht an GP13 den Ausgang des ISO7721, bei B ist GP13 offen).

1. **Erstes Flashen (Flash leer, so liefert JLC):** Der RP2040 findet kein gültiges Programm und startet laut Datenblatt von selbst den USB-Bootloader. USB-C-Kabel von J101 zum PC stecken, es erscheint das Laufwerk `RPI-RP2` (an KEC noch nicht beobachtet).
2. Nur falls kein Laufwerk erscheint oder für eine Notfall-Wiederherstellung: TP105 (BOOT) mit TP104 (GND) verbinden, Kabel stecken, Brücke lösen.
3. `kec.uf2` auf das Laufwerk kopieren; der RP2040 startet neu.
4. Dasselbe für Domäne B über TP205/TP204 und J201.
5. Alternativ SWD über TP101 (SWCLK), TP102 (SWDIO), TP103 (RUN), TP104 (GND) mit Debugprobe und `openocd -f interface/cmsis-dap.cfg -f target/rp2040.cfg -c "program kec.elf verify reset exit"`.

Spätere Updates:

- **Konfigurationsmodus:** Linke Strg + rechte Umschalt + C + O. Die Seite mit der Tastatur (A) meldet sich als Laufwerk `KEC`; `kec.uf2` daraufkopieren. A lädt das Abbild in den Zwischenspeicher, prüft es, übernimmt es und startet neu; danach holt B es über die Verbindung durch den ISO7721 ab (dauert etwa eine Minute, bei gestörter Verbindung länger, die LED blinkt so lange aufgeregt) und startet ebenfalls neu. Bricht die Übertragung ab, läuft die alte Firmware weiter. Beide Versionen stehen in der Webkonfiguration unter „Running FW version“ und „Other side FW version“. B übernimmt das Abbild nur, wenn dessen Versionsnummer **höher** ist als die eigene; deshalb bei jeder Firmwareänderung `KEC_REV` in `firmware/deskhop/CMakeLists.txt` erhöhen. Nur während der eigentlichen Übernahme (wenige Sekunden vor dem Neustart) darf der Strom nicht wegfallen; sonst startet die Seite in den Bootloader und wird neu bespielt.
- **Bootloader per Tastenkombination:** Linke + rechte Umschalt + F12 + A startet A in den USB-Bootloader (Laufwerk `RPI-RP2` an PC A), linke + rechte Umschalt + F12 + B entsprechend B (Laufwerk an PC B).
- Notweg ohne funktionierende Firmware: BOOT-Prüfpunkt (siehe oben).

Firmware selbst bauen: `firmware/build.sh` (Docker, Debian trixie, arm-none-eabi-gcc 14.2). Hosttests der Stromlogik: siehe `docs/pruefbericht.md`.

## 4. Inbetriebnahme mit Firmware

| Nr. | Schritt | Erwartung | Ist |
|---|---|---|---|
| M7 | Nur PC A an J101 | A enumeriert; nach ≥ 1,5 s MOD_EN A = 1; B startet über PS301 | |
| M8 | B_MODOUT unter Last (Gerät an J202) | 4,25–5,75 V (Modultoleranz); **Streuung dokumentieren** | |
| M8a | B_MODOUT (bzw. A_MODOUT) im Umschaltfall: PC B zusätzlich anstecken, Oszilloskop an MODOUT, Spitzenwert bis MOD_EN A = 0 | **< 6,0 V** (ME6211C50 abs. max. 6,5 V); bei Überschreitung vor Serie Klemmung nachrüsten | |
| M9 | B_AUX / B_SYS | ≤ 5,1 V, ≥ 4,4 V wünschenswert | |
| M10 | Spannung an J202 (Gerät gesteckt) | ≥ 4,4 V wünschenswert (siehe Leistungsbilanz) | |
| M11 | Strom aus PC A (USB-Messadapter), Tastatur an A, Maus an B | typ. ~220 mA, ungünstig ≤ 455 mA (berechnet) | |
| M12 | Maus an B bewegt Zeiger auf PC A, Tastatur an A tippt auf PC A | funktioniert | |
| M13 | Umschalten auf B (Hotkey/Bildschirmrand) ohne PC B | wird verhindert (Umschaltsperre) | |
| M14 | PC B zusätzlich an J201 | B wechselt auf VIN1 (LOCAL_PWR B = 1); MOD_EN A geht nach ≤ ~0,7 s auf 0 | |
| M15 | PC A abziehen, PC B bleibt | A kurz stromlos, nach ~1 s speist B (MOD_EN B = 1), A startet neu; aktiver Ausgang wird B | |
| M16 | Rückspeisung: nur PC B, Spannung an J101-VBUS messen (offen) | < 0,5 V (die Firmware schaltet den D+-Pullup ohne eigenen PC ab; vorher wären rechnerisch ca. 2,6 V über den ESD-Schutz möglich gewesen) | |
| M16a | PC B ausschalten, 5 V bleiben an J201 (Standby), KEC neu einstecken, nur PC A läuft, Maus an J202 | Maus arbeitet an PC A länger als 3 s weiter | |
| M17 | Kurzschluss an J102 (über 1-Ω-Last, kurz) | Port begrenzt/abgeschaltet, MCU läuft weiter, Wiederversuch nach 2 s | |
| M18 | Temperatur PS301/PS302 und LDO U109/U209 nach 30 min Ein-PC-Betrieb | < 60 °C Oberfläche (Annahme) |  **vorläufig 28.12.2026:** höchstens 47,9 °C an PS301, PS302 deutlich kühler (drei Wärmebilder 12:53, 12:55 und 13:05 Uhr, nur PC A, Gehäuse offen; Laufzeit unter 30 min nicht ausgeschlossen, Emissionsgrad nicht geprüft), [Bild](bilder/waermebild.jpg). Offen: geschlossenes Gehäuse, 30 min |
| M19 | EMV-Vorprüfung: Ein-PC-Betrieb, Mittelwellen-/UKW-Radio bzw. SDR neben dem Gerät, Wandler ein/aus (MOD_EN) vergleichen; Brummen/Pfeifen an USB-Audio des PCs prüfen | kein deutlicher Unterschied; sonst C303 (Y1, 1 nF, Raster 7,5 mm) bestücken und wiederholen | |

## 5. Bekannte offene Punkte

- Spannung an den USB-A-Geräten der gespeisten Domäne hängt von der Modulstreuung ab (Leistungsbilanz, ungünstig ~4,1 V).
- Verhalten bei PCs, die im Ruhezustand VBUS abschalten oder strombegrenzen: nicht untersucht.
- USB-Konformität (Einschaltstrom) nicht geprüft: Direkt an VBUS liegt nur C01; C02 (22 µF) liegt hinter dem TPS2116, dessen Sanftanlauf den Einschaltstrom begrenzt (Datenblatt). VBUS-Einbruch beim Anstecken bei M7 mit Oszilloskop messen.
