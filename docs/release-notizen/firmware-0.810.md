Firmware für KEC-Platinen (Rev. C3).

**Download:** `kec.uf2` (unten unter „Assets“), dieselbe Datei für beide Seiten. Prüfsumme in `kec.uf2.sha256`.

## Neu
- **Mäuse mit 1000 Hz:** KEC fragt Full-Speed-Mäuse jetzt jede Millisekunde ab, egal welches Intervall sie anmelden. Manche Gaming-Mäuse melden für High- und Full-Speed denselben Wert. An KEC liefen sie deshalb nur mit 250 Hz. Beispiel: Corsair M65 RGB ULTRA, gemessen vorher 250 Hz, jetzt 1000 Hz.
- Tastaturen, Low-Speed-Mäuse und Geräte ohne Standard-Mauskennung (Boot-Protokoll) werden abgefragt wie bisher.

**Gut zu wissen:** Durch die schnellere Abfrage kann der Zeiger außerhalb des Spielmodus bei schnellen Bewegungen langsamer wirken, weil die Mausbeschleunigung von KEC je Meldung rechnet. Sie lässt sich in der Web-Konfiguration abschalten („Enable Acceleration“). Im Spielmodus (Strg links + Umschalt rechts + G) wirkt sie nicht.

## Aufspielen
**Von 0.809:** Strg links + Umschalt rechts + C + O, `kec.uf2` auf das Laufwerk `KEC` kopieren und warten, bis die andere Seite nicht mehr aufgeregt blinkt. Der Spielmodus ist nach dem Neustart wieder aus.

**Von 0.802 jede Seite einzeln über den Bootloader bespielen:** Tastatur an die Seite stecken, die dran ist, und deren USB-C-Buchse mit dem PC verbinden. Umschalt links + Umschalt rechts + A drücken (in 0.802 noch **ohne** F12) und `kec.uf2` auf das Laufwerk `RPI-RP2` kopieren. Danach dasselbe an der anderen Seite. Was seit 0.802 dazukam, steht beim [Release 0.809](https://github.com/GiT-BeDa/KleinerEingabeComputer/releases/tag/firmware-v0.809).

Bei leerem Flash erscheint das Laufwerk `RPI-RP2` von selbst.

**Nicht mit der Original-Firmware von hrvach/deskhop mischen:** Die schaltet die USB-A-Anschlüsse von KEC nicht ein, Tastatur und Maus bleiben stromlos.

## Stand der Prüfung
- Am PC simuliert, ohne Fehler: Mausabfrage mit den USB-Angaben der Corsair, 1000 Meldungen pro Sekunde zum PC, Update mit gestörter Leitung und mit Stromausfall an jeder Schreibstelle, Eingabelogik, Stromlogik, LED-Anzeige.
- Auf einem Erstmuster mit einem PC: Update 0.809 → 0.810 per Konfigurationsmodus, automatische Übertragung zur anderen Seite (Versionen beider Seiten ausgelesen), Maus mit 1000 Hz.
- **Offen:** Die Zieltaste der Corsair (senkt die Auflösung, solange sie gedrückt ist) wirkt im Spielmodus, im Normalmodus war davon nichts zu merken. Die Ursache ist noch nicht geklärt.
- **Bekannt:** Hängt der PC beim Erstmuster am Anschluss „PC A“, setzt er die USB-Verbindung ab und zu kurz zurück. An „PC B“ trat das nicht auf. Die Ursache ist noch offen, möglicherweise liegt es an diesem einen Exemplar.
- **Noch nicht getestet:** Betrieb mit zwei PCs.

Lizenz GPL-3.0. Basis: hrvach/deskhop 0.80 (Commit 7c1e7b2) plus `firmware/kec.patch` aus diesem Repo.
