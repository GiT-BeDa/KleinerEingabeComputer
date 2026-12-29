Firmware für KEC-Platinen (Rev. C3). Enthält auch alles aus 0.803 bis 0.808, die nicht als Release erschienen sind.

**Download:** `kec.uf2` (unten unter „Assets“), dieselbe Datei für beide Seiten. Prüfsumme in `kec.uf2.sha256`.

## Neu
- **LED zeigt mehr an:** Ruhiges, gedämpftes Hell und Dunkel heißt, der andere PC versorgt diese Hälfte mit. Ein Doppelblitz alle 2 Sekunden meldet ein Stromproblem. Aufgeregtes Blinken heißt, ein Update läuft. [Alle Anzeigen](https://github.com/GiT-BeDa/KleinerEingabeComputer/blob/main/docs/tastenkuerzel.md#was-die-led-anzeigt)
- **Sicheres Firmware-Update:** Die neue Firmware wird erst vollständig geladen und geprüft und dann übernommen. Bricht die Übertragung ab, läuft die alte weiter.
- **Die andere Seite aktualisiert sich selbst:** `kec.uf2` nur noch auf die Seite mit der Tastatur kopieren. Verlorene oder beschädigte Daten werden einzeln neu angefordert.
- **Web-Konfiguration** zeigt auch die Version der anderen Seite.
- **Bootloader-Kürzel nur noch mit F12:** Umschalt links + Umschalt rechts + **F12** + A bzw. B.
- **Power-, Sleep- und Wake-Tasten** wirken auch, wenn der PC an der anderen Seite aktiv ist.
- **Standby:** Leere Meldungen mancher Tastaturen wecken einen schlafenden PC nicht mehr.
- **Mehr Tastaturen:** Modelle, die ihre Tasten auf mehrere USB-Schnittstellen verteilen.

## Aufspielen
**Beim Wechsel von 0.802 auf 0.809 jede Seite einzeln über den Bootloader bespielen:** Tastatur an die Seite stecken, die dran ist, und deren USB-C-Buchse mit dem PC verbinden. Umschalt links + Umschalt rechts + A drücken (in 0.802 noch **ohne** F12) und `kec.uf2` auf das Laufwerk `RPI-RP2` kopieren. Danach dasselbe an der anderen Seite.

**Spätere Updates** gehen einfacher: Strg links + Umschalt rechts + C + O, `kec.uf2` auf das Laufwerk `KEC` kopieren und warten, bis die andere Seite nicht mehr aufgeregt blinkt.

Bei leerem Flash erscheint das Laufwerk `RPI-RP2` von selbst.

**Nicht mit der Original-Firmware von hrvach/deskhop mischen:** Die schaltet die USB-A-Anschlüsse von KEC nicht ein, Tastatur und Maus bleiben stromlos.

## Stand der Prüfung
- Am PC simuliert, ohne Fehler: Update mit gestörter Leitung und mit Stromausfall an jeder Schreibstelle, Eingabelogik, Stromlogik, LED-Anzeige.
- Auf einem Erstmuster mit einem PC: Update per Konfigurationsmodus, automatische Übertragung zur anderen Seite (zuletzt 0.808 → 0.809 in unter einer Minute, Versionen beider Seiten ausgelesen), Tastatur und Maus.
- **Bekannt:** Hängt der PC beim Erstmuster am Anschluss „PC A“, setzt er die USB-Verbindung ab und zu kurz zurück. An „PC B“ trat das nicht auf. Die Ursache ist noch offen, möglicherweise liegt es an diesem einen Exemplar.
- **Noch nicht getestet:** Betrieb mit zwei PCs.

Lizenz GPL-3.0. Basis: hrvach/deskhop 0.80 (Commit 7c1e7b2) plus `firmware/kec.patch` aus diesem Repo.
