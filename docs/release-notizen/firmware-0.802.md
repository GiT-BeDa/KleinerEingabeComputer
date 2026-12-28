Erste Firmware unter dem Namen **KEC – KleinerEingabeComputer** und die erste, die auf echter Hardware läuft (Platine Rev. C3).

**Download:** `kec.uf2` (unten unter „Assets“), dieselbe Datei für beide Seiten. Prüfsumme in `kec.uf2.sha256`.

## Aufspielen
1. Tastatur und Maus abziehen, nur „PC A“ mit einem PC verbinden. Bei leerem Flash erscheint von selbst das Laufwerk `RPI-RP2`.
2. `kec.uf2` daraufkopieren. Das Laufwerk verschwindet, das Gerät meldet sich als „KEC“.
3. Kabel in „PC B“ umstecken und dieselbe Datei noch einmal kopieren.

Läuft schon eine Firmware: [Tastenkürzel](https://github.com/GiT-BeDa/KleinerEingabeComputer/blob/main/docs/tastenkuerzel.md) für Konfigurationsmodus oder Bootloader benutzen.

**Nicht mit der Original-Firmware von hrvach/deskhop mischen:** Die schaltet die USB-A-Anschlüsse von KEC nicht ein, Tastatur und Maus bleiben stromlos. Umgekehrt ist diese Firmware nur für KEC-Platinen gedacht.

## Neu
- USB-Gerät, Laufwerk und Konfigurationsseite heißen „KEC“, die Funktion ist gleich wie in 0.801.
- Liste aller Tastenkürzel auf Deutsch.

## Stand der Prüfung
- Auf einem Erstmuster getestet: Aufspielen auf beide Seiten, Tastatur und Maus im Betrieb mit **einem** PC.
- Noch nicht getestet: Umschalten zwischen zwei PCs, Update über die Verbindung zur Gegenseite, Spannungen und Ströme unter Last.

*English: First KEC firmware, for KEC boards only. Copy `kec.uf2` to the `RPI-RP2` drive on side A, then on side B. Tested so far with one PC only.*

Lizenz GPL-3.0. Basis: hrvach/deskhop 0.80 (Commit 7c1e7b2) plus `firmware/kec.patch` aus diesem Repo.
