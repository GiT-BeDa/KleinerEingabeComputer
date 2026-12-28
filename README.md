# KEC – KleinerEingabeComputer (Rev. C3)

![KEC: bestückte Platine in der unteren Gehäusehälfte, vorne die beiden USB-A-Buchsen, hinten die beiden USB-C-Buchsen](docs/bilder/gehaeuse-offen.jpg)

Tastatur-/Maus-Umschalter für zwei PCs auf Basis von [hrvach/deskhop](https://github.com/hrvach/deskhop) –
neu entworfen als eine Platine mit **USB-C**, **galvanischer Trennung** und **Betrieb mit nur einem PC**.

> *English:* **KEC** (German *KleinerEingabeComputer*, "little input computer") is a redesign of the DeskHop keyboard/mouse switch as a single 2-layer board with USB-C,
> two discrete RP2040s, galvanic isolation (3 kV) and the ability to run both sides from just one PC.
> Firmware is upstream DeskHop 0.80 plus a small patch. Documentation is in German.

> **Status: Rev. C3, das erste Erstmuster läuft (28.12.2026).** Firmware auf beiden Seiten aufgespielt, Tastatur und Maus arbeiten im
> Betrieb mit einem PC, ein Firmware-Update holt sich die andere Seite selbst. Erste Wärmebilder bei offenem Gehäuse: höchstens 47,9 °C.
> Umschalten zwischen zwei PCs, Spannungen und Ströme sind
> noch **nicht gemessen**; die Zahlen in der Doku sind berechnet. Vor einer Serie den Prüfplan [`docs/inbetriebnahme.md`](docs/inbetriebnahme.md) abarbeiten.

**[⬇ Firmware herunterladen (`kec.uf2`)](https://github.com/GiT-BeDa/KleinerEingabeComputer/releases/latest/download/kec.uf2)** ·
[alle Releases](https://github.com/GiT-BeDa/KleinerEingabeComputer/releases) ·
**[Tastenkürzel](docs/tastenkuerzel.md)** ·
**[Blogbeitrag](https://www.bk99.de/blog/2026/kec/)** ([English](https://www.bk99.de/en/blog/2026/kec/), [Español](https://www.bk99.de/es/blog/2026/kec/))

| Im Gehäuse | Blick hinein: ein PC versorgt beide Seiten |
|---|---|
| ![KEC im weißen 3D-Druck-Gehäuse mit angeschlossenem PC, Tastatur und Maus](docs/bilder/gehaeuse-zu.jpg) | ![Offenes KEC: nur PC A ist angeschlossen, Tastatur und Maus stecken auf beiden Seiten](docs/bilder/im-betrieb.jpg) |

![Foto und Wärmebild derselben Ansicht: Nur der Wandler von A nach B ist warm, höchstens 47,8 °C](docs/bilder/waermebild.jpg)

*Foto und Wärmebild derselben Ansicht: Nur der Wandler, der die Seite B aus PC A versorgt, arbeitet.*

Dies ist ein eigenständiges Projekt und nicht mit dem DeskHop-Autor verbunden.

Bis Dezember 2026 hieß das Projekt „DeskHop-C“; die ersten Erstmuster (Rev. C3) und ihre Fertigungsdateien tragen noch diesen Namen.

## Funktion

Wie beim DeskHop: Maus über den Bildschirmrand schieben wechselt den PC, die Tastatur folgt; Tastenkürzel,
Bildschirmschoner, Spielmodus und Web-Konfiguration bleiben unverändert, weil die Original-Firmware läuft.

| | Original-DeskHop | KEC |
|---|---|---|
| Anschluss zum PC | Micro-USB (Pico) | USB-C (5,1 kΩ an CC1/CC2) |
| Aufbau | zwei Raspberry Pi Pico auf Träger | eine Platine, zwei RP2040 + Flash |
| Nur ein PC an | andere Seite stromlos, ihr Gerät fällt aus | isolierter Wandler versorgt die andere Seite mit |
| Wechsel auf ausgeschalteten PC | möglich (Zeiger „verschwindet“) | gesperrt, solange der PC nicht enumeriert ist |
| Abfrage der Maus | so oft, wie die Maus es anmeldet | jede Millisekunde (1000 Hz), auch wenn sie an KEC weniger anmeldet; Low-Speed-Mäuse unverändert |
| USB-A-Anschlüsse | ungeschaltet | Schalter mit Strombegrenzung 0,45 A, 2 × 22 µF |
| Trennabstand | ≈ 1,6 mm | ≥ 3,5 mm Kupfer (4-mm-Trennstreifen) |
| Status-LED | Pico-LED an GP25 | rote LED an GP25 (470 Ω) je Seite |

### Die wichtigsten Tastenkürzel

| Kürzel | Wirkung |
|---|---|
| Strg links + Feststelltaste | auf den anderen PC umschalten |
| Strg rechts + K | Umschalten sperren/freigeben |
| Strg rechts + L | beide PCs sperren |
| Strg rechts + AltGr | langsame Maus ein/aus |
| Strg links + Umschalt rechts + G | Spielmodus ein/aus |
| Strg links + Umschalt rechts + C + O | Konfigurationsmodus (Laufwerk `KEC`) |

Vollständige Liste mit Hinweisen für deutsche Tastaturen: [`docs/tastenkuerzel.md`](docs/tastenkuerzel.md)

### Was die LED anzeigt

| LED (je Hälfte eine) | Bedeutung |
|---|---|
| leuchtet dauerhaft | Tastatur und Maus sind auf diesem PC |
| aus | der andere PC ist dran |
| blinkt kurz und schnell | Kürzel angenommen |
| wird langsam heller und dunkler | der andere PC versorgt diese Hälfte mit |
| blinkt aufgeregt, fünfmal pro Sekunde | Update läuft, Kabel stecken lassen |
| blitzt alle 2 Sekunden doppelt | Stromproblem |

Alle Anzeigen und was bei einem Stromproblem hilft: [`docs/tastenkuerzel.md`](docs/tastenkuerzel.md#was-die-led-anzeigt)

## Architektur

| Oberseite | Unterseite |
|---|---|
| ![Oberseite](release/doku/ansicht_oben.png) | ![Unterseite](release/doku/ansicht_unten.png) |

- Zwei Domänen A und B auf einer Leiterplatte (60 × 54 mm, 2 Lagen). Beide PC-Anschlüsse (USB-C, „PC A“/„PC B“)
  liegen an der Oberkante, beide USB-A für Tastatur/Maus an der Unterkante. B ist das Spiegelbild von A; nur der
  RP2040-Block (Chip, Flash, Quarz, USB-C-Eingang) ist auf B verschoben statt gespiegelt, weil sich der Chip auf
  derselben Lage nicht spiegeln lässt.
- Je Domäne: USB-C zum PC, RP2040 + W25Q16JV, USB-A als PIO-USB-Host (GP14/15), LED an GP25,
  Prüfpunkte SWD/RUN/BOOT/GND.
- Verbindung der Domänen: Digitalisolator ISO7721, UART wie Upstream (A: GP12/13, B: GP16/17).
- Versorgung: TPS2116 wählt den VBUS des eigenen PCs (Vorrang) oder AUX aus der anderen Domäne. AUX kommt über
  einen isolierten 1-W-Wandler F0505S-1WR3 (3 kV DC, Grundlast 2 × 470 Ω für die Mindestlast) und einen
  5-V-Klemmregler ME6211C50. Jeder Wandler wird nur aus dem VBUS **seiner** Domäne gespeist und per SY6280
  zugeschaltet → keine Rückspeisung in einen PC, keine Schleife.
- Firmware: Upstream 0.80 + [`firmware/kec.patch`](firmware/UPSTREAM.txt): Stromsteuerung (Wandler nur,
  wenn eigener PC enumeriert und die Gegenseite keinen hat; Port-Freigabe mit Spannungsfenster), Umschaltsperre,
  TinyUSB-Fix aus hrvach/deskhop#373.

Grenzen: Versorgt ein PC beide Seiten, reicht das Budget rechnerisch für Tastatur und Maus mit je ≤ 100 mA
(ungünstig ≈ 4,1 V am mitversorgten Gerät). Details: [`docs/leistungsbilanz.md`](docs/leistungsbilanz.md).

## Verzeichnisse

| Pfad | Inhalt |
|---|---|
| `hw/design.py` | Entwurfsquelle: Teile (MPN, LCSC-Nummer), Netzliste |
| `hw/placement.py` | Bauteilplatzierung |
| `hw/kec.kicad_*` | KiCad-9-Projekt (Schaltplan, Leiterplatte, Regeln) |
| `hw/lib/` | eigene Symbole/Footprints (SY6280, F0505S, SOIC-8 mit 4 mm Isolationsabstand) |
| `tools/` | Generatoren: Schaltplan, Leiterplatte, Router, Export, Preise, Leistungsbilanz, Prüfbericht |
| `firmware/` | Patch gegen Upstream, `get_upstream.sh`, `build.sh`, Hosttests |
| `release/fertigung/` | Gerber/Bohr-ZIP, BOM und CPL im JLCPCB-Format, Drehlagen-Prüfliste |
| `release/doku/` | Schaltplan, Kupferlagen, Bestückung (PDF), 3D-Ansichten, STEP |
| `release/firmware/` | `kec.uf2` (zum Flashen), `.bin`, `.elf` |
| `docs/` | Bestellanleitung, Inbetriebnahme/Prüfplan, Prüfbericht, Leistungsbilanz, Kosten, 2 vs. 4 Lagen |

## Dokumentation

- [`docs/bestellung_jlc.md`](docs/bestellung_jlc.md) – Bestellung bei JLCPCB Schritt für Schritt (bestückt)
- [`docs/tastenkuerzel.md`](docs/tastenkuerzel.md) – alle Tastenkürzel und LED-Anzeigen
- [`docs/inbetriebnahme.md`](docs/inbetriebnahme.md) – Lage der Anschlüsse, Flashen, Prüfplan M1–M19
- [`gehaeuse/LIESMICH.md`](gehaeuse/LIESMICH.md) – 3D-druckbares Gehäuse (OpenSCAD, STL), Ports und LED-Fenster
- [`docs/pruefbericht.md`](docs/pruefbericht.md) – ERC/DRC, Netzvergleich, Firmware-Build, Teileverfügbarkeit
- [`docs/leistungsbilanz.md`](docs/leistungsbilanz.md) – Strom- und Spannungsbudget
- [`docs/kosten.md`](docs/kosten.md) – Bauteilkosten je Stückzahl (Abrufstand)
- [`docs/lagen.md`](docs/lagen.md) – Begründung 2 statt 4 Lagen
- [`release/doku/schaltplan.pdf`](release/doku/schaltplan.pdf) – Schaltplan

## Bestellen

Die Dateien in `release/fertigung/` (`gerber_jlc.zip`, `bom_jlc.csv`, `cpl_jlc.csv`) sind für JLCPCB
(2 Lagen, 1,6 mm, Standard-PCBA, alle Teile mit LCSC-Nummer). Einige Drehlagen sind nicht belegt –
in der Bestückungsvorschau prüfen bzw. „Confirm Parts Placement“ wählen
([`drehlagen_pruefliste.md`](release/fertigung/drehlagen_pruefliste.md)). Empfehlung: erst wenige Erstmuster.

## Firmware

```
firmware/get_upstream.sh   # holt Upstream 7c1e7b2 und wendet den Patch an (zuerst)
firmware/build.sh     # baut im Container debian:trixie
firmware/test.sh      # Hosttests: Stromlogik, LED-Anzeige, USB-Schutz
```

Der Build ist reproduzierbar; `release/firmware/kec.uf2` hat SHA256
`0a77448e1ef537a75550153ffde14d4f1a673298c87e98eed5840aaebf9fd296`. Flashen: Bei leerem Flash
erscheint beim Einstecken von selbst das Laufwerk `RPI-RP2`; UF2 daraufkopieren – beide Seiten bekommen dieselbe Datei. Nur als Notweg
den BOOT-Prüfpunkt beim Einstecken gegen GND halten.

**Nie die Original-Firmware von hrvach/deskhop aufspielen:** Sie lässt die USB-A-Anschlüsse stromlos, Tastatur und Maus
bleiben tot. Bei eigenen Firmwareänderungen `KEC_REV` in `CMakeLists.txt` erhöhen, sonst übernimmt die
Gegenseite das Update nicht.

Neues Release: Abbild nach `release/firmware/`, Text nach `docs/release-notizen/firmware-<Version>.md`, dann Tag `firmware-v<Version>`
pushen; `.github/workflows/release.yml` prüft die Prüfsumme und legt das Release an.

## Hardware neu erzeugen

Benötigt Docker (Container `kicad/kicad:9.0`, `debian:trixie`) und gcc für den Router-Kern.

```
tools/build_pcb.sh                                  # Schaltplan, ERC, Netzliste, Platzierung, Routing, Masse, DRC
PF_VARIANTS=7 GND_ROUNDS=6 PF_ITERS2=60 tools/route_parallel.sh   # mehrere Routing-Varianten, beste wird übernommen
tools/export.sh                                     # Gerber, Bohrdaten, BOM, CPL, PDFs, 3D
firmware/build.sh > build/firmware_build.log 2>&1   # Firmware, Protokoll für den Prüfbericht
python3 tools/pruefbericht.py && python3 tools/paket.py
```

Die Entflechtung hängt von der Netzreihenfolge ab (`PF_SEED`); die veröffentlichte Platine ist Variante v4 des letzten Laufs
(siehe `docs/pruefbericht.md`).
Wer neu routet, muss die DRC wieder auf 0 Fehler / 0 offene Verbindungen bringen. Für reine Änderungen ist das
KiCad-Projekt in `hw/` direkt editierbar.

## Lizenz

GPL-3.0 wie das Upstream-Projekt (siehe [`LICENSE`](LICENSE)). Die Firmware ist ein Patch gegen
[hrvach/deskhop](https://github.com/hrvach/deskhop) (GPL-3.0, © Hrvoje Cavrak).
