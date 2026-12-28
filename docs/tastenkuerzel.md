# Tastenkürzel (Firmware 0.802)

Alle Kürzel gibst du auf der Tastatur ein, die an KEC angeschlossen ist. Nimmt KEC ein Kürzel an, blinkt die LED kurz
(außer beim Umschalten mit Strg + Feststelltaste).

## Im Alltag

| Kürzel | Wirkung |
|---|---|
| **Strg links + Feststelltaste** | Tastatur und Maus auf den anderen PC umschalten. Geht nicht, wenn dort kein laufender PC angeschlossen ist. |
| **Strg rechts + K** | Umschalten sperren bzw. wieder freigeben (Maus und Kürzel bleiben auf dem aktuellen PC) |
| **Strg rechts + L** | Beide PCs sperren. Vorher in der Web-Konfiguration das Betriebssystem je Seite einstellen: Voreingestellt sind macOS für A und Linux für B. |
| **Strg rechts + Alt rechts (AltGr)** | Langsame Maus für genaues Arbeiten ein/aus |
| **Strg links + Umschalt rechts + G** | Spielmodus ein/aus: Die Maus bleibt auf dem aktuellen PC und arbeitet wie eine normale (relative) Maus |

Ohne Kürzel geht es auch: Maus über den Bildschirmrand zum anderen PC schieben, die Tastatur folgt.

## PC wach halten

| Kürzel | Wirkung |
|---|---|
| **Strg links + Umschalt rechts + S** | „Pong“: Nach 4 Minuten ohne Eingabe wandert der Mauszeiger über den Bildschirm |
| **Strg links + Umschalt rechts + J** | „Jitter“: wie oben, der Zeiger zittert nur leicht |
| **Strg links + Umschalt rechts + X** | Beides ausschalten |

Das gilt für den gerade aktiven PC und nur bis zum nächsten Neustart. Dauerhaft und mit anderen Zeiten geht es in der Web-Konfiguration.

## Einrichten und Firmware

| Kürzel | Wirkung |
|---|---|
| **Strg links + Umschalt rechts + C + O** | Konfigurationsmodus ein/aus. Die Seite mit der Tastatur erscheint als Laufwerk `KEC`: `config.htm` darauf in Chrome, Chromium oder Edge öffnen (WebHID) oder eine neue `kec.uf2` daraufkopieren. Endet nach 5 Minuten ohne Zugriff von selbst. |
| **Umschalt rechts + F12 + Y** | Bildschirmhöhe angleichen: Zeiger auf dem größeren Bildschirm an die Ober- bzw. Unterkante des kleineren stellen, dann drücken. **Deutsche Tastatur: statt Y die Taste Z drücken.** |
| **Umschalt rechts + F12 + D** | Alle Einstellungen auf beiden Seiten löschen (ohne Rückfrage) |
| **Umschalt links + Umschalt rechts + A** | Seite **mit der Tastatur** in den USB-Bootloader (Laufwerk `RPI-RP2`) |
| **Umschalt links + Umschalt rechts + B** | **Andere** Seite in den USB-Bootloader; das Laufwerk erscheint an deren PC |

## Hinweise

- KEC wertet die Lage der Taste aus, nicht die Beschriftung. Auf deutschen Tastaturen sind Y und Z vertauscht, alle anderen
  Buchstaben in dieser Liste liegen gleich.
- Aus dem Bootloader kommst du ohne neue Firmware wieder heraus, indem du **alle** Kabel zu den PCs abziehst und neu steckst.
- Manche Tastaturen melden beide Umschalttasten nicht gleichzeitig. Dann hilft der Konfigurationsmodus.
- Die Kürzel stammen aus der Original-Firmware [hrvach/deskhop](https://github.com/hrvach/deskhop) und sind hier unverändert.
  Quelle: `src/keyboard.c`, `src/handlers.c`. Am Erstmuster ist diese Liste noch nicht Punkt für Punkt durchgetestet.
